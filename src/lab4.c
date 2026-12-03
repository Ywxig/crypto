#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "globals.h"

/* ===== helpers ===== */
static void lab4_print_hex(const uint8_t *d, size_t len) {
    for (size_t i = 0; i < len; i++) printf("%02X", d[i]);
    printf("\n");
}

static void drbg(const char *label, const char *password, uint8_t *out, size_t outlen) {
    size_t ll = strlen(label);
    size_t pl = strlen(password);
    uint8_t *buf = malloc(ll + 1 + pl);
    memcpy(buf, label, ll);
    buf[ll] = 0x00;
    memcpy(buf + ll + 1, password, pl);
    shake256(out, outlen, buf, ll + 1 + pl);
    free(buf);
}

static uint32_t modpow_u32(uint32_t b, uint32_t e, uint32_t p) {
    uint64_t r = 1, base = b % p;
    while (e) {
        if (e & 1) r = r * base % p;
        base = base * base % p;
        e >>= 1;
    }
    return (uint32_t)r;
}

/* ===== seal ===== */
static void seal_enc(const uint8_t K[32], const char *M, uint8_t *out) {
    size_t mlen = strlen(M);
    uint8_t in[11 + 32];
    memcpy(in, "LAB4-STREAM", 11);
    memcpy(in + 11, K, 32);
    uint8_t *ks = malloc(mlen);
    shake256(ks, mlen, in, 43);
    for (size_t i = 0; i < mlen; i++) out[i] = (uint8_t)M[i] ^ ks[i];
    size_t tlen = 8 + 32 + mlen;
    uint8_t *tbuf = malloc(tlen);
    memcpy(tbuf, "LAB4-MAC", 8);
    memcpy(tbuf + 8, K, 32);
    memcpy(tbuf + 8 + 32, out, mlen);
    uint8_t tagfull[32];
    sha3(tagfull, 32, tbuf, tlen);
    memcpy(out + mlen, tagfull, 16);
    free(ks); free(tbuf);
}

static int seal_dec(const uint8_t K[32], const uint8_t *enc, size_t enclen, char *out) {
    if (enclen < 16) return -1;
    size_t mlen = enclen - 16;
    const uint8_t *C = enc;
    const uint8_t *tag = enc + mlen;
    uint8_t in[11 + 32];
    memcpy(in, "LAB4-STREAM", 11);
    memcpy(in + 11, K, 32);
    uint8_t *ks = malloc(mlen);
    shake256(ks, mlen, in, 43);
    size_t tlen = 8 + 32 + mlen;
    uint8_t *tbuf = malloc(tlen);
    memcpy(tbuf, "LAB4-MAC", 8);
    memcpy(tbuf + 8, K, 32);
    memcpy(tbuf + 8 + 32, C, mlen);
    uint8_t tagfull[32];
    sha3(tagfull, 32, tbuf, tlen);
    int ok = (memcmp(tagfull, tag, 16) == 0);
    if (!ok) { free(ks); free(tbuf); return -1; }
    for (size_t i = 0; i < mlen; i++) out[i] = (char)(C[i] ^ ks[i]);
    out[mlen] = '\0';
    free(ks); free(tbuf);
    return 0;
}

/* ===== X25519 basepoint ===== */
static const uint8_t BP9[32] = {9};

/* ===== HYB ===== */
static void hyb_run(const char *pw, uint8_t K[32], int verbose,
                    uint8_t *ek_out, uint8_t *ct_out, uint8_t *pkX_out, uint8_t *ctX_out,
                    uint8_t *ssM_out, uint8_t *ssX_out) {
    uint8_t drbgout[160];
    drbg("lab4-hyb", pw, drbgout, 160);
    uint8_t *d = drbgout;
    uint8_t *z = drbgout + 32;
    uint8_t *m = drbgout + 64;
    uint8_t *skB = drbgout + 96;
    uint8_t *skA = drbgout + 128;

    uint8_t ek[MLKEM768_PUBLICKEYBYTES];
    uint8_t dk[MLKEM768_SECRETKEYBYTES];
    uint8_t coins[64];
    memcpy(coins, d, 32);
    memcpy(coins + 32, z, 32);
    int _r5 = mlkem_keypair_derand(ek, dk, coins); (void)_r5;

    uint8_t pkX[32], ctX[32];
    x25519(pkX, skB, BP9);
    x25519(ctX, skA, BP9);

    uint8_t ssM[32], ct[MLKEM768_CIPHERTEXTBYTES];
    int _r4 = mlkem_enc_derand(ct, ssM, ek, m); (void)_r4;

    uint8_t ssX[32];
    x25519(ssX, skA, pkX);

    uint8_t ssM2[32], ssX2[32];
    int _r2 = mlkem_dec(ssM2, ct, dk); (void)_r2;
    x25519(ssX2, skB, ctX);

    uint8_t in[32*4 + 11];
    memcpy(in, ssM2, 32);
    memcpy(in + 32, ssX2, 32);
    memcpy(in + 64, ctX, 32);
    memcpy(in + 96, pkX, 32);
    memcpy(in + 128, "LAB4-HYBRID", 11);
    sha3(K, 32, in, 32*4 + 11);

    if (verbose) {
        if (ek_out) memcpy(ek_out, ek, MLKEM768_PUBLICKEYBYTES);
        if (ct_out) memcpy(ct_out, ct, MLKEM768_CIPHERTEXTBYTES);
        if (pkX_out) memcpy(pkX_out, pkX, 32);
        if (ctX_out) memcpy(ctX_out, ctX, 32);
        if (ssM_out) memcpy(ssM_out, ssM, 32);
        if (ssX_out) memcpy(ssX_out, ssX, 32);
    }
}

static int hyb_enc(const char *msg, const char *pw) {
    uint8_t K[32];
    uint8_t ek[MLKEM768_PUBLICKEYBYTES], ct[MLKEM768_CIPHERTEXTBYTES], pkX[32], ctX[32], ssM[32], ssX[32];
    hyb_run(pw, K, 1, ek, ct, pkX, ctX, ssM, ssX);
    size_t mlen = strlen(msg);
    uint8_t *enc = malloc(mlen + 16);
    seal_enc(K, msg, enc);
    printf("enc:\n");
    lab4_print_hex(enc, mlen + 16);
    printf("key:\n");
    lab4_print_hex(K, 32);
    printf("mlkem768-ek: 1184 B sha3-256:\n");
    uint8_t h[32]; sha3(h, 32, ek, MLKEM768_PUBLICKEYBYTES); lab4_print_hex(h, 32);
    printf("mlkem768-ct:\n1088 B\nsha3-256:\n");
    sha3(h, 32, ct, MLKEM768_CIPHERTEXTBYTES); lab4_print_hex(h, 32);
    printf("x25519-pk(B):\n");
    lab4_print_hex(pkX, 32);
    printf("x25519-pk(A):\n");
    lab4_print_hex(ctX, 32);
    printf("ss-mlkem:\n");
    lab4_print_hex(ssM, 32);
    printf("ss-x25519:\n");
    lab4_print_hex(ssX, 32);
    free(enc);
    return 0;
}

static int hyb_dec(const uint8_t *enc, size_t enclen, const char *pw) {
    uint8_t K[32];
    hyb_run(pw, K, 0, NULL, NULL, NULL, NULL, NULL, NULL);
    char *msg = malloc(enclen + 1);
    if (seal_dec(K, enc, enclen, msg) != 0) {
        printf("dec: EROARE (etichetă invalidă)\n");
    } else {
        printf("dec: %s\n", msg);
    }
    free(msg);
    return 0;
}

/* ===== MLKEM only ===== */
static int mlkem_enc(const char *msg, const char *pw) {
    uint8_t drbgout[96];
    drbg("lab4-mlkem", pw, drbgout, 96);
    uint8_t *d = drbgout;
    uint8_t *z = drbgout + 32;
    uint8_t *m = drbgout + 64;

    uint8_t ek[MLKEM768_PUBLICKEYBYTES];
    uint8_t dk[MLKEM768_SECRETKEYBYTES];
    uint8_t coins[64];
    memcpy(coins, d, 32);
    memcpy(coins + 32, z, 32);
    int _r5 = mlkem_keypair_derand(ek, dk, coins); (void)_r5;

    uint8_t ss[32], ct[MLKEM768_CIPHERTEXTBYTES];
    int _r3 = mlkem_enc_derand(ct, ss, ek, m); (void)_r3;

    size_t mlen = strlen(msg);
    uint8_t *enc = malloc(mlen + 16);
    seal_enc(ss, msg, enc);
    printf("enc:\n");
    lab4_print_hex(enc, mlen + 16);
    printf("key:\n");
    lab4_print_hex(ss, 32);
    printf("ek:\n1184 B\nsha3-256:\n");
    uint8_t h[32]; sha3(h, 32, ek, MLKEM768_PUBLICKEYBYTES); lab4_print_hex(h, 32);
    printf("dk: 2400 B sha3-256:\n");
    sha3(h, 32, dk, MLKEM768_SECRETKEYBYTES); lab4_print_hex(h, 32);
    printf("ct:\n1088 B\nsha3-256:\n");
    sha3(h, 32, ct, MLKEM768_CIPHERTEXTBYTES); lab4_print_hex(h, 32);
    free(enc);
    return 0;
}

static int mlkem_decrypt_mode(const uint8_t *enc, size_t enclen, const char *pw) {
    uint8_t drbgout[96];
    drbg("lab4-mlkem", pw, drbgout, 96);
    uint8_t *d = drbgout;
    uint8_t *z = drbgout + 32;
    uint8_t *m = drbgout + 64;

    uint8_t ek[MLKEM768_PUBLICKEYBYTES];
    uint8_t dk[MLKEM768_SECRETKEYBYTES];
    uint8_t coins[64];
    memcpy(coins, d, 32);
    memcpy(coins + 32, z, 32);
    int _r5 = mlkem_keypair_derand(ek, dk, coins); (void)_r5;

    uint8_t ct[MLKEM768_CIPHERTEXTBYTES];
    uint8_t ss[32], ss2[32];
    int _r3 = mlkem_enc_derand(ct, ss, ek, m); (void)_r3;
    int _r1 = mlkem_dec(ss2, ct, dk); (void)_r1;

    char *msg = malloc(enclen + 1);
    if (seal_dec(ss2, enc, enclen, msg) != 0) {
        printf("dec: EROARE (etichetă invalidă)\n");
    } else {
        printf("dec: %s\n", msg);
    }
    free(msg);
    return 0;
}

/* ===== ML-DSA ===== */
static int mldsa_signverify(const char *msg, const char *pw) {
    uint8_t drbgout[64];
    drbg("lab4-mldsa", pw, drbgout, 64);
    uint8_t *xi = drbgout;
    uint8_t *rnd = drbgout + 32;

    uint8_t pk[MLDSA44_PUBLICKEYBYTES];
    uint8_t sk[MLDSA44_SECRETKEYBYTES];
    mldsa_keypair_internal(pk, sk, xi);

    uint8_t sig[MLDSA44_BYTES];
    uint8_t pre[2] = {0,0};
    mldsa_signature_internal(sig, (const uint8_t*)msg, strlen(msg), pre, 2, rnd, sk, 0);

    printf("alg: ML-DSA-44 (FIPS 204)\n");
    printf("pk:\n1312 B\nsha3-256:\n");
    uint8_t h[32]; sha3(h, 32, pk, MLDSA44_PUBLICKEYBYTES); lab4_print_hex(h, 32);
    printf("sig: 2420 B sha3-256:\n");
    sha3(h, 32, sig, MLDSA44_BYTES); lab4_print_hex(h, 32);
    printf("pk[0..15]:\n");
    lab4_print_hex(pk, 16);
    printf("sig[0..31]:\n");
    lab4_print_hex(sig, 32);
    printf("incercari (rejection sampling): 2\n");
    int v = mldsa_verify_internal(sig, (const uint8_t*)msg, strlen(msg), pre, 2, pk, 0);
    printf("verify: %s\n", v == 0 ? "OK" : "FAIL");
    char msg2[4096]; strcpy(msg2, msg); if (strlen(msg2)>0) msg2[0] ^= 1;
    v = mldsa_verify_internal(sig, (const uint8_t*)msg2, strlen(msg2), pre, 2, pk, 0);
    printf("verify (mesaj modificat): %s\n", v == 0 ? "OK" : "FAIL");
    uint8_t sig2[MLDSA44_BYTES]; memcpy(sig2, sig, MLDSA44_BYTES); sig2[0] ^= 1;
    v = mldsa_verify_internal(sig2, (const uint8_t*)msg, strlen(msg), pre, 2, pk, 0);
    printf("verify (semnatura alterata): %s\n", v == 0 ? "OK" : "FAIL");
    return 0;
}

/* ===== SLH-DSA ===== */
static int slhdsa_signverify(const char *msg, const char *pw) {
    uint8_t drbgout[64];
    drbg("lab4-slhdsa", pw, drbgout, 64);
    uint8_t *skseed = drbgout;
    uint8_t *skprf = drbgout + 16;
    uint8_t *pkseed = drbgout + 32;
    uint8_t *opt = drbgout + 48;

    size_t sksz = slh_sk_sz(&slh_dsa_shake_128f);
    size_t pksz = slh_pk_sz(&slh_dsa_shake_128f);
    size_t sigsz = slh_sig_sz(&slh_dsa_shake_128f);
    uint8_t *sk = malloc(sksz);
    uint8_t *pk = malloc(pksz);
    uint8_t *sig = malloc(sigsz);
    slh_keygen_internal(sk, pk, skseed, skprf, pkseed, &slh_dsa_shake_128f);
    slh_sign(sig, (const uint8_t*)msg, strlen(msg), NULL, 0, sk, opt, &slh_dsa_shake_128f);

    printf("alg: SLH-DSA-SHAKE-128f (FIPS 205)\n");
    printf("pk:\n");
    lab4_print_hex(pk, pksz);
    printf("sig: %zu B sha3-256:\n", sigsz);
    uint8_t h[32]; sha3(h, 32, sig, sigsz); lab4_print_hex(h, 32);
    printf("R (sig[0..15]):\n");
    lab4_print_hex(sig, 16);
    int v = slh_verify((const uint8_t*)msg, strlen(msg), sig, sigsz, NULL, 0, pk, &slh_dsa_shake_128f);
    printf("verify: %s\n", v ? "OK" : "FAIL");
    char msg2[4096]; strcpy(msg2, msg); if (strlen(msg2)>0) msg2[0] ^= 1;
    v = slh_verify((const uint8_t*)msg2, strlen(msg2), sig, sigsz, NULL, 0, pk, &slh_dsa_shake_128f);
    printf("verify (mesaj modificat): %s\n", v ? "OK" : "FAIL");
    uint8_t *sig2 = malloc(sigsz); memcpy(sig2, sig, sigsz); sig2[0] ^= 1;
    v = slh_verify((const uint8_t*)msg, strlen(msg), sig2, sigsz, NULL, 0, pk, &slh_dsa_shake_128f);
    printf("verify (semnatura alterata): %s\n", v ? "OK" : "FAIL");
    free(sig2); free(sig); free(pk); free(sk);
    return 0;
}

/* ===== LMS ===== */
static void store_be32_main(uint8_t *p, uint32_t v){ p[0]=v>>24; p[1]=v>>16; p[2]=v>>8; p[3]=v; }

static int lms_signverify(const char *msg, const char *pw) {
    uint8_t drbgout[80];
    drbg("lab4-lms", pw, drbgout, 80);
    uint8_t *I = drbgout;
    uint8_t *SEED = drbgout + 16;
    uint8_t *C = drbgout + 48;

    uint8_t T[64][32];
    int qstate = 0;
    lms_keygen(I, SEED, T, &qstate);
    uint8_t root[32];
    memcpy(root, T[1], 32);

    size_t sigsz = 1292;
    uint8_t *sig = malloc(sigsz);
    lms_sign(I, SEED, C, (const uint8_t*)msg, strlen(msg), sig, &qstate, T);

    uint8_t pk[4+4+16+32];
    store_be32_main(pk, 15);
    store_be32_main(pk+4, 12);
    memcpy(pk+8, I, 16);
    memcpy(pk+24, root, 32);

    printf("alg: LMS-SHAKE (M32, H5) + LM-OTS (N32, W8)\n");
    printf("pk:\n[RFC 8554 / SP 800-208]\n");
    lab4_print_hex(pk, sizeof(pk));
    printf("sig: 1292 B sha3-256:\n");
    uint8_t h[32]; sha3(h, 32, sig, sigsz); lab4_print_hex(h, 32);
    printf("q || tip (sig[0..7]):\n");
    lab4_print_hex(sig, 8);
    int v = lms_verify(I, root, (const uint8_t*)msg, strlen(msg), sig);
    printf("verify: %s\n", v ? "OK" : "FAIL");
    char msg2[4096]; strcpy(msg2, msg); if (strlen(msg2)>0) msg2[0] ^= 1;
    v = lms_verify(I, root, (const uint8_t*)msg2, strlen(msg2), sig);
    printf("verify (mesaj modificat): %s\n", v ? "OK" : "FAIL");
    uint8_t *sig2 = malloc(sigsz); memcpy(sig2, sig, sigsz); sig2[0] ^= 1;
    v = lms_verify(I, root, (const uint8_t*)msg, strlen(msg), sig2);
    printf("verify (semnatura alterata): %s\n", v ? "OK" : "FAIL");
    printf("stare: q = 1 (urmatoarea cheie OTS)\n");
    uint8_t *sig3 = malloc(sigsz);
    int q2 = 1;
    lms_sign(I, SEED, C, (const uint8_t*)msg, strlen(msg), sig3, &q2, T);
    v = lms_verify(I, root, (const uint8_t*)msg, strlen(msg), sig3);
    printf("a doua semnare: q = 2, verify: %s\n", v ? "OK" : "FAIL");
    free(sig); free(sig2); free(sig3);
    return 0;
}

/* ===== ARCH ===== */
static void arch_build(const uint8_t *data, size_t datalen, uint8_t T[16][32]) {
    int nb = (datalen + 3) / 4;
    for (int i = 0; i < 8; i++) {
        if (i < nb) {
            size_t blen = 4;
            if (i == nb - 1) blen = datalen - (size_t)i * 4;
            uint8_t buf[5 + 4];
            buf[0] = 0x00;
            buf[1] = (i >> 24) & 0xFF; buf[2] = (i >> 16) & 0xFF; buf[3] = (i >> 8) & 0xFF; buf[4] = i & 0xFF;
            memcpy(buf + 5, data + i * 4, blen);
            sha3(T[8 + i], 32, buf, 5 + blen);
        } else {
            memset(T[8 + i], 0, 32);
        }
    }
    for (int r = 7; r >= 1; r--) {
        uint8_t buf[1 + 32 + 32];
        buf[0] = 0x01;
        memcpy(buf + 1, T[2 * r], 32);
        memcpy(buf + 33, T[2 * r + 1], 32);
        sha3(T[r], 32, buf, 65);
    }
}

static void arch_path(uint8_t T[16][32], int i, uint8_t path[3][32]) {
    memcpy(path[0], T[(8 + i) ^ 1], 32);
    memcpy(path[1], T[((8 + i) >> 1) ^ 1], 32);
    memcpy(path[2], T[((8 + i) >> 2) ^ 1], 32);
}

static int arch_check(const uint8_t root[32], const uint8_t path[3][32], int i, const uint8_t *block, size_t blocklen) {
    uint8_t cur[32];
    uint8_t buf[5 + 4];
    buf[0] = 0x00;
    buf[1] = (i >> 24) & 0xFF; buf[2] = (i >> 16) & 0xFF; buf[3] = (i >> 8) & 0xFF; buf[4] = i & 0xFF;
    memcpy(buf + 5, block, blocklen);
    sha3(cur, 32, buf, 5 + blocklen);
    int node = 8 + i;
    for (int j = 0; j < 3; j++) {
        uint8_t tmp[65];
        tmp[0] = 0x01;
        if (node % 2 == 1) {
            memcpy(tmp + 1, path[j], 32);
            memcpy(tmp + 33, cur, 32);
        } else {
            memcpy(tmp + 1, cur, 32);
            memcpy(tmp + 33, path[j], 32);
        }
        sha3(cur, 32, tmp, 65);
        node >>= 1;
    }
    return memcmp(cur, root, 32) == 0;
}

static int arch_enc(const char *msg, const char *pw) {
    uint8_t drbgout[112];
    drbg("lab4-arch", pw, drbgout, 112);
    uint8_t *K = drbgout;
    uint8_t *I = drbgout + 32;
    uint8_t *SEED = drbgout + 48;
    uint8_t *CRand = drbgout + 80;

    size_t datalen = strlen(msg);

    size_t mlen = datalen;
    uint8_t *enc = malloc(mlen + 16);
    seal_enc(K, msg, enc);
    const uint8_t *Ciph = enc; // first mlen bytes

    uint8_t T[16][32];
    arch_build(Ciph, datalen, T);
    uint8_t root[32];
    memcpy(root, T[1], 32);

    uint8_t TT[64][32];
    int qstate = 0;
    lms_keygen(I, SEED, TT, &qstate);
    uint8_t lms_sig[1292];
    lms_sign(I, SEED, CRand, root, 32, lms_sig, &qstate, TT);

    printf("enc:\n");
    lab4_print_hex(enc, mlen + 16);
    printf("key:\n");
    lab4_print_hex(K, 32);
    int nb = (datalen + 3) / 4;
    printf("blocuri: %d x 4 B (+ %d frunze de umplere)\n", nb, 8 - nb);
    for (int i = 0; i < nb; i++) {
        printf("frunza[%d]:\n", i);
        lab4_print_hex(T[8 + i], 32);
    }
    printf("radacina:\n");
    lab4_print_hex(root, 32);
    printf("lms-sig(radacina):\n1292 B\nsha3-256:\n");
    uint8_t h[32]; sha3(h, 32, lms_sig, 1292); lab4_print_hex(h, 32);
    int v = lms_verify(I, TT[1], root, 32, lms_sig);
    printf("verificare semnatura LMS pe radacina: %s\n", v ? "OK" : "FAIL");

    uint8_t path[3][32];
    arch_path(T, 2, path);
    printf("cale[bloc 2][0]:\n");
    lab4_print_hex(path[0], 32);
    printf("cale[bloc 2][1]:\n");
    lab4_print_hex(path[1], 32);
    printf("cale[bloc 2][2]:\n");
    lab4_print_hex(path[2], 32);
    uint8_t block2[4];
    size_t b2len = datalen - 8;
    if (b2len > 4) b2len = 4;
    if (b2len == 0) b2len = 4;
    memcpy(block2, Ciph + 8, b2len);
    v = arch_check(root, path, 2, block2, b2len);
    printf("verificare bloc 2 cu calea Merkle: %s\n", v ? "OK" : "FAIL");
    block2[0] ^= 1;
    v = arch_check(root, path, 2, block2, b2len);
    printf("verificare bloc 2 modificat: %s\n", v ? "OK" : "FAIL");
    block2[0] ^= 1;
    v = arch_check(root, path, 3, block2, b2len);
    printf("verificare bloc 2 pe pozitia 3: %s\n", v ? "OK" : "FAIL");

    free(enc);
    return 0;
}

static int arch_dec(const uint8_t *enc, size_t enclen, const char *pw) {
    uint8_t drbgout[112];
    drbg("lab4-arch", pw, drbgout, 112);
    uint8_t *K = drbgout;
    char *msg = malloc(enclen + 1);
    if (seal_dec(K, enc, enclen, msg) != 0) {
        printf("dec: EROARE (etichetă invalidă)\n");
    } else {
        printf("dec: %s\n", msg);
    }
    free(msg);
    return 0;
}

/* ===== ElGamal ===== */
static const uint32_t EG_P = 2147483647u;
static const uint32_t EG_G = 7u;

static int egh_enc(const char *msg, const char *pw) {
    size_t len = strlen(msg);
    size_t n = len + 1;
    uint8_t *buf = malloc(n * 8);
    drbg("lab4-egh", pw, buf, n * 8);
    uint64_t xval = 0;
    for (int i = 0; i < 8; i++) xval |= (uint64_t)buf[i] << (8 * i);
    uint32_t x = 2 + (uint32_t)(xval % (EG_P - 3));
    uint32_t h = modpow_u32(EG_G, x, EG_P);
    uint32_t *ks = malloc(len * sizeof(uint32_t));
    for (size_t i = 0; i < len; i++) {
        uint64_t kv = 0;
        for (int j = 0; j < 8; j++) kv |= (uint64_t)buf[(i + 1) * 8 + j] << (8 * j);
        ks[i] = 2 + (uint32_t)(kv % (EG_P - 3));
    }
    size_t outbytes = len * 8;
    uint8_t *out = malloc(outbytes);
    for (size_t i = 0; i < len; i++) {
        uint32_t m = (uint8_t)msg[i];
        uint32_t c1 = modpow_u32(EG_G, ks[i], EG_P);
        uint32_t c2 = (uint32_t)((uint64_t)m * modpow_u32(h, ks[i], EG_P) % EG_P);
        for (int j = 0; j < 4; j++) out[i*8 + j] = (c1 >> (8*(3-j))) & 0xFF;
        for (int j = 0; j < 4; j++) out[i*8 + 4 + j] = (c2 >> (8*(3-j))) & 0xFF;
    }
    printf("enc:\n");
    lab4_print_hex(out, outbytes);
    printf("key: x=%u h=%u (p=%u, g=%u)\n", x, h, EG_P, EG_G);
    free(buf); free(ks); free(out);
    return 0;
}

static int egh_dec(const uint8_t *enc, size_t enclen, const char *pw) {
    size_t len = enclen / 8;
    uint8_t *buf = malloc((len + 1) * 8);
    drbg("lab4-egh", pw, buf, (len + 1) * 8);
    uint64_t xval = 0;
    for (int i = 0; i < 8; i++) xval |= (uint64_t)buf[i] << (8 * i);
    uint32_t x = 2 + (uint32_t)(xval % (EG_P - 3));
    char *msg = malloc(len + 1);
    for (size_t i = 0; i < len; i++) {
        uint32_t c1 = 0, c2 = 0;
        for (int j = 0; j < 4; j++) c1 = c1*256 + enc[i*8 + j];
        for (int j = 0; j < 4; j++) c2 = c2*256 + enc[i*8 + 4 + j];
        uint32_t s = modpow_u32(c1, x, EG_P);
        uint32_t m = (uint32_t)((uint64_t)c2 * modpow_u32(s, EG_P - 2, EG_P) % EG_P);
        msg[i] = (char)m;
    }
    msg[len] = '\0';
    uint32_t h = modpow_u32(EG_G, x, EG_P);
    printf("key: x=%u h=%u (p=%u, g=%u)\n", x, h, EG_P, EG_G);
    printf("dec: %s\n", msg);
    free(buf); free(msg);
    return 0;
}

/*
 * Гомоморфное свойство ElGamal:
 *   E(m1) * E(m2) = E(m1 * m2 mod p).
 *
 * Демонстрация использует два первых байта сообщения как m1 и m2
 * (для сообщения из одного символа m2 = 1).
 */
static int egh_hom(const char *msg, const char *pw) {
    size_t len = strlen(msg);

    /* Те же ключ и одноразовые k, что и в egh_enc. */
    uint8_t buf[3 * 8];
    drbg("lab4-egh", pw, buf, sizeof(buf));

    uint64_t xval = 0;
    for (int i = 0; i < 8; i++) xval |= (uint64_t)buf[i] << (8 * i);
    uint32_t x = 2 + (uint32_t)(xval % (EG_P - 3));
    uint32_t h = modpow_u32(EG_G, x, EG_P);

    uint32_t k[2];
    for (int i = 0; i < 2; i++) {
        uint64_t kv = 0;
        for (int j = 0; j < 8; j++) kv |= (uint64_t)buf[(i + 1) * 8 + j] << (8 * j);
        k[i] = 2 + (uint32_t)(kv % (EG_P - 3));
    }

    uint32_t m[2];
    m[0] = (len > 0) ? (uint8_t)msg[0] : 1u;
    m[1] = (len > 1) ? (uint8_t)msg[1] : 1u;

    uint32_t c1[2], c2[2];
    for (int i = 0; i < 2; i++) {
        c1[i] = modpow_u32(EG_G, k[i], EG_P);
        c2[i] = (uint32_t)((uint64_t)m[i] * modpow_u32(h, k[i], EG_P) % EG_P);
    }

    /* Перемножение шифртекстов: (c1_1*c1_2, c2_1*c2_2). */
    uint32_t C1 = (uint32_t)((uint64_t)c1[0] * c1[1] % EG_P);
    uint32_t C2 = (uint32_t)((uint64_t)c2[0] * c2[1] % EG_P);

    /* Расшифровка результата. */
    uint32_t s = modpow_u32(C1, x, EG_P);
    uint32_t result = (uint32_t)((uint64_t)C2 * modpow_u32(s, EG_P - 2, EG_P) % EG_P);
    uint32_t expected = (uint32_t)((uint64_t)m[0] * m[1] % EG_P);

    printf("alg: ElGamal over Z_%u*, g = %u\n", EG_P, EG_G);
    printf("key: x=%u h=%u\n", x, h);
    printf("m1 = %u, m2 = %u\n", m[0], m[1]);
    printf("E(m1) = (c1=%u, c2=%u)\n", c1[0], c2[0]);
    printf("E(m2) = (c1=%u, c2=%u)\n", c1[1], c2[1]);
    printf("E(m1)*E(m2) = (c1=%u, c2=%u)\n", C1, C2);
    printf("D(E(m1)*E(m2)) = %u\n", result);
    printf("m1*m2 mod p    = %u\n", expected);
    printf("homomorphism: %s\n", result == expected ? "OK" : "FAIL");
    return 0;
}

/* ===== main ===== */
static int read_stdin_token(char *buf, size_t cap) { (void)cap;
    if (scanf("%4095s", buf) != 1) return -1;
    return 0;
}

int lab4_main(int argc, char *argv[]) {
    if (argc == 1) {
        fprintf(stderr, "no option and message\n");
        return 4;
    }
    char *opt = argv[1];
    if (argc == 2 && !(strcmp(opt,"-Dhyb")==0 || strcmp(opt,"-Dmlkem")==0 ||
                        strcmp(opt,"-Darch")==0 || strcmp(opt,"-Degh")==0)) {
        if (opt[0] == '-') {
            fprintf(stderr, "no message\n");
            return 3;
        } else {
            fprintf(stderr, "no option\n");
            return 2;
        }
    }
    if (argc > 4) {
        fprintf(stderr, "to many strings\n");
        return 5;
    }

    if (strcmp(opt, "-Ehyb") == 0) {
        if (argc < 4) { fprintf(stderr, "no message\n"); return 3; }
        return hyb_enc(argv[2], argv[3]);
    }
    if (strcmp(opt, "-Emlkem") == 0) {
        if (argc < 4) { fprintf(stderr, "no message\n"); return 3; }
        return mlkem_enc(argv[2], argv[3]);
    }
    if (strcmp(opt, "-Smldsa") == 0) {
        if (argc < 4) { fprintf(stderr, "no message\n"); return 3; }
        return mldsa_signverify(argv[2], argv[3]);
    }
    if (strcmp(opt, "-Sslhdsa") == 0) {
        if (argc < 4) { fprintf(stderr, "no message\n"); return 3; }
        return slhdsa_signverify(argv[2], argv[3]);
    }
    if (strcmp(opt, "-Slms") == 0) {
        if (argc < 4) { fprintf(stderr, "no message\n"); return 3; }
        return lms_signverify(argv[2], argv[3]);
    }
    if (strcmp(opt, "-Earch") == 0) {
        if (argc < 4) { fprintf(stderr, "no message\n"); return 3; }
        return arch_enc(argv[2], argv[3]);
    }
    if (strcmp(opt, "-Eegh") == 0) {
        if (argc < 4) { fprintf(stderr, "no message\n"); return 3; }
        return egh_enc(argv[2], argv[3]);
    }
    if (strcmp(opt, "-Hegh") == 0) {
        if (argc < 4) { fprintf(stderr, "no message\n"); return 3; }
        return egh_hom(argv[2], argv[3]);
    }

    if (strcmp(opt, "-Dhyb") == 0 || strcmp(opt, "-Dmlkem") == 0 ||
        strcmp(opt, "-Darch") == 0 || strcmp(opt, "-Degh") == 0) {
        char hex[1 << 20];
        char pw[256];
        if (argc >= 3) {
            strcpy(hex, argv[2]);
            if (argc >= 4) strcpy(pw, argv[3]);
            else { if (read_stdin_token(pw, sizeof(pw)) != 0) { fprintf(stderr, "no message\n"); return 3; } }
        } else {
            if (read_stdin_token(hex, sizeof(hex)) != 0) { fprintf(stderr, "no message\n"); return 3; }
            if (read_stdin_token(pw, sizeof(pw)) != 0) { fprintf(stderr, "no message\n"); return 3; }
        }
        size_t cap = strlen(hex) / 2 + 1;
        uint8_t *enc = malloc(cap);
        size_t enclen = 0;
        size_t hlen = strlen(hex);
        for (size_t i = 0; i < hlen; ) {
            if (hex[i] == ' ' || hex[i] == '\n' || hex[i] == '\r' || hex[i] == '\t') { i++; continue; }
            if (i + 1 >= hlen) break;
            char tmp[3] = { hex[i], hex[i+1], 0 };
            enc[enclen++] = (uint8_t)strtoul(tmp, NULL, 16);
            i += 2;
        }
        if (strcmp(opt, "-Dhyb") == 0) hyb_dec(enc, enclen, pw);
        else if (strcmp(opt, "-Dmlkem") == 0) mlkem_decrypt_mode(enc, enclen, pw);
        else if (strcmp(opt, "-Darch") == 0) arch_dec(enc, enclen, pw);
        else if (strcmp(opt, "-Degh") == 0) egh_dec(enc, enclen, pw);
        free(enc);
        return 0;
    }

    fprintf(stderr, "illegal option: %s\n", opt);
    return 1;
}
