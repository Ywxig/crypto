#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "globals.h"

#define TIP_OTS 12
#define TIP_LMS 15

static void H(const uint8_t *in, size_t inlen, uint8_t out[32]) {
    shake256(out, 32, in, inlen);
}

static void store_be32(uint8_t *p, uint32_t v) {
    p[0]=v>>24; p[1]=v>>16; p[2]=v>>8; p[3]=v;
}
static void store_be16(uint8_t *p, uint16_t v) {
    p[0]=v>>8; p[1]=v;
}
static uint32_t load_be32(const uint8_t *p) {
    return ((uint32_t)p[0]<<24)|((uint32_t)p[1]<<16)|((uint32_t)p[2]<<8)|p[3];
}

static void lmots_pubhash(const uint8_t I[16], uint32_t q, const uint8_t SEED[32], uint8_t out[32]) {
    uint8_t y[34][32];
    for (int i = 0; i < 34; i++) {
        uint8_t buf[16+4+2+1+32];
        memcpy(buf, I, 16);
        store_be32(buf+16, q);
        store_be16(buf+20, (uint16_t)i);
        buf[22] = 0xFF;
        memcpy(buf+23, SEED, 32);
        uint8_t tmp[32];
        H(buf, 16+4+2+1+32, tmp);
        for (int j = 0; j < 255; j++) {
            uint8_t buf2[16+4+2+1+32];
            memcpy(buf2, I, 16);
            store_be32(buf2+16, q);
            store_be16(buf2+20, (uint16_t)i);
            buf2[22] = (uint8_t)j;
            memcpy(buf2+23, tmp, 32);
            H(buf2, 16+4+2+1+32, tmp);
        }
        memcpy(y[i], tmp, 32);
    }
    // final
    size_t flen = 16 + 4 + 2 + 34*32;
    uint8_t *fbuf = malloc(flen);
    memcpy(fbuf, I, 16);
    store_be32(fbuf+16, q);
    fbuf[20] = 0x80; fbuf[21] = 0x80;
    for (int i = 0; i < 34; i++) memcpy(fbuf+22 + i*32, y[i], 32);
    H(fbuf, flen, out);
    free(fbuf);
}

static void wots_chain(uint8_t *X, const uint8_t I[16], uint32_t q, int i, int start, int steps) {
    for (int j = start; j < start + steps; j++) {
        uint8_t buf[16+4+2+1+32];
        memcpy(buf, I, 16);
        store_be32(buf+16, q);
        store_be16(buf+20, (uint16_t)i);
        buf[22] = (uint8_t)j;
        memcpy(buf+23, X, 32);
        H(buf, 16+4+2+1+32, X);
    }
}

void lms_keygen(const uint8_t I[16], const uint8_t SEED[32], uint8_t T[64][32], int *qstate) {
    for (int q = 0; q < 32; q++) {
        uint8_t ph[32];
        lmots_pubhash(I, (uint32_t)q, SEED, ph);
        uint8_t buf[16+4+2+32];
        memcpy(buf, I, 16);
        store_be32(buf+16, (uint32_t)(32+q));
        buf[20] = 0x82; buf[21] = 0x82;
        memcpy(buf+22, ph, 32);
        H(buf, 16+4+2+32, T[32+q]);
    }
    for (int r = 31; r >= 1; r--) {
        uint8_t buf[16+4+2+32+32];
        memcpy(buf, I, 16);
        store_be32(buf+16, (uint32_t)r);
        buf[20] = 0x83; buf[21] = 0x83;
        memcpy(buf+22, T[2*r], 32);
        memcpy(buf+54, T[2*r+1], 32);
        H(buf, 16+4+2+32+32, T[r]);
    }
    *qstate = 0;
}

int lms_sign(const uint8_t I[16], const uint8_t SEED[32], const uint8_t C[32],
             const uint8_t *M, size_t Mlen, uint8_t *sig, int *qstate, uint8_t T[64][32]) {
    uint32_t q = (uint32_t)(*qstate);
    // Q hash
    size_t inlen = 16 + 4 + 2 + 32 + Mlen;
    uint8_t *buf = malloc(inlen);
    memcpy(buf, I, 16);
    store_be32(buf+16, q);
    buf[20]=0x81; buf[21]=0x81;
    memcpy(buf+22, C, 32);
    memcpy(buf+54, M, Mlen);
    uint8_t Q[34];
    H(buf, inlen, Q); // first 32 bytes Q[0..31]
    // checksum
    uint16_t sum = 0;
    for (int i = 0; i < 32; i++) sum += (uint16_t)(255 - Q[i]);
    Q[32] = (uint8_t)(sum >> 8);
    Q[33] = (uint8_t)(sum & 0xFF);
    free(buf);

    // x[i], y[i]
    uint8_t y[34][32];
    for (int i = 0; i < 34; i++) {
        uint8_t xbuf[16+4+2+1+32];
        memcpy(xbuf, I, 16);
        store_be32(xbuf+16, q);
        store_be16(xbuf+20, (uint16_t)i);
        xbuf[22] = 0xFF;
        memcpy(xbuf+23, SEED, 32);
        H(xbuf, 16+4+2+1+32, y[i]);
        wots_chain(y[i], I, q, i, 0, Q[i]);
    }

    // write sig
    size_t off = 0;
    store_be32(sig+off, q); off += 4;
    store_be32(sig+off, TIP_OTS); off += 4;
    memcpy(sig+off, C, 32); off += 32;
    for (int i = 0; i < 34; i++) { memcpy(sig+off, y[i], 32); off += 32; }
    store_be32(sig+off, TIP_LMS); off += 4;
    // path
    int idx = 32 + (int)q;
    for (int level = 0; level < 5; level++) {
        int sibling = idx ^ 1;
        memcpy(sig+off, T[sibling], 32); off += 32;
        idx >>= 1;
    }
    *qstate = (int)q + 1;
    return off; // 1292
}

int lms_verify(const uint8_t I[16], const uint8_t root[32],
               const uint8_t *M, size_t Mlen, const uint8_t *sig) {
    uint32_t q = load_be32(sig);
    // tip_OTS = load_be32(sig+4) (ignore)
    const uint8_t *C = sig + 8;
    const uint8_t *y = sig + 8 + 32;
    // tip_LMS = load_be32(sig+8+32+34*32) (ignore)
    const uint8_t *path = sig + 8 + 32 + 34*32 + 4;

    // Q
    size_t inlen = 16 + 4 + 2 + 32 + Mlen;
    uint8_t *buf = malloc(inlen);
    memcpy(buf, I, 16);
    store_be32(buf+16, q);
    buf[20]=0x81; buf[21]=0x81;
    memcpy(buf+22, C, 32);
    memcpy(buf+54, M, Mlen);
    uint8_t Q[34];
    H(buf, inlen, Q);
    uint16_t sum = 0;
    for (int i = 0; i < 32; i++) sum += (uint16_t)(255 - Q[i]);
    Q[32] = (uint8_t)(sum >> 8);
    Q[33] = (uint8_t)(sum & 0xFF);
    free(buf);

    // z[i] = chain(y[i], Q[i], 255-Q[i])
    uint8_t z[34][32];
    for (int i = 0; i < 34; i++) {
        memcpy(z[i], y + i*32, 32);
        wots_chain(z[i], I, q, i, Q[i], 255 - Q[i]);
    }
    // Kc = H(I||u32(q)||0x8080||z...)
    size_t flen = 16 + 4 + 2 + 34*32;
    uint8_t *fbuf = malloc(flen);
    memcpy(fbuf, I, 16);
    store_be32(fbuf+16, q);
    fbuf[20]=0x80; fbuf[21]=0x80;
    for (int i = 0; i < 34; i++) memcpy(fbuf+22 + i*32, z[i], 32);
    uint8_t Kc[32];
    H(fbuf, flen, Kc);
    free(fbuf);

    // node = H(I || u32(32+q) || 0x8282 || Kc)
    uint8_t node[32];
    uint8_t nbuf[16+4+2+32];
    memcpy(nbuf, I, 16);
    store_be32(nbuf+16, 32 + q);
    nbuf[20]=0x82; nbuf[21]=0x82;
    memcpy(nbuf+22, Kc, 32);
    H(nbuf, 16+4+2+32, node);

    int idx = 32 + (int)q;
    for (int level = 0; level < 5; level++) {
        uint8_t pbuf[16+4+2+32+32];
        memcpy(pbuf, I, 16);
        store_be32(pbuf+16, (uint32_t)(idx >> 1));
        pbuf[20]=0x83; pbuf[21]=0x83;
        if (idx % 2 == 0) {
            memcpy(pbuf+22, node, 32);
            memcpy(pbuf+54, path + level*32, 32);
        } else {
            memcpy(pbuf+22, path + level*32, 32);
            memcpy(pbuf+54, node, 32);
        }
        H(pbuf, 16+4+2+32+32, node);
        idx >>= 1;
    }
    return memcmp(node, root, 32) == 0;
}
