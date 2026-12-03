#ifndef GLOBALS_H
#define GLOBALS_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

                         
extern const char LETTERS[];
extern const char LETTERS2[];
extern const char LETTERS3[];


                                         
extern char* cout();

                            
void CSR_encrypt(char *msg);
void CSR_decrypt(char *msg);
void CSR_dec_math(char *msg);
void CSR_enc_math(char *msg);

                            
void encrypt_caesar_keyword(char *msg);
void decrypt_caesar_keyword(char *msg);

                            
void VGN_encript(char *msg);
void VGN_decript(char *msg);
void VGN_enc_seed(char *msg);

                            
long long DIFFI_HELLMAN();
void DIFFI_HELLMAN_xor();

                            
long long DH_ELP_CURV();

             
                                                               
int hex_to_bytes(const char *hex_str, uint8_t *out_buf, size_t out_max_len);
                                                                                 
int RC2_encrypt(const char *msg, long long key, uint8_t *out, size_t out_max);
                                                                             
int RC2_decrypt(const uint8_t *in, size_t len, long long key, char *out, size_t out_max);

int rc2_encrypt_cmd(const char *text);
int rc2_decrypt_cmd(const char *prog, const char *key_str, const char *hex_str);


                                                                             


                                                                                 
extern const uint8_t gost_sbox[8][16];
extern const uint32_t GOST_C1;
extern const uint32_t GOST_C2;

                                       
extern const uint8_t idea_default_key[16];
extern const uint8_t gost_default_key[32];
extern const uint8_t kuznyechik_default_key[32];

                                                 
extern const uint8_t kuznyechik_sbox[256];

void print_hex(const uint8_t *buf, size_t len);
void print_hex_lower(const uint8_t *buf, size_t len);


                                                                             


                                                                             
size_t pkcs7_pad(uint8_t *buf, size_t len, size_t block, size_t max_len);
                                                
size_t padding(uint8_t *buf, size_t len, size_t block, size_t max_len);
                                                          
int pkcs7_unpad(uint8_t *buf, size_t len, size_t block);


                                                                             


uint16_t mul65537(uint16_t a, uint16_t b);
uint16_t mulinv(uint16_t a);
uint16_t addinv(uint16_t a);
void keyrot25(uint16_t w[8]);
void load16be(const uint8_t *src, uint16_t *dst, int count);
void store16be(uint8_t *dst, const uint16_t *src, int count);

void IDEA_keyexp(const uint8_t key[16], uint16_t Z[52]);
void IDEA_invkeys(const uint16_t EK[52], uint16_t DK[52]);
void IDEA_encrypt(const uint16_t Z[52], uint8_t data[8]);
void IDEA_decrypt(const uint16_t DK[52], uint8_t data[8]);

int idea_encrypt_msg(const uint8_t key[16], const char *msg,
                     uint8_t *out, size_t out_max);
int idea_decrypt_msg(const uint8_t key[16], const uint8_t *in, size_t len,
                     char *out, size_t out_max);
void idea_ctr_crypt(const uint8_t key[16], const uint8_t iv[8],
                    const uint8_t *in, uint8_t *out, size_t len);

int IDEA_encrypt_cmd(const char *msg, const uint8_t key[16]);
int IDEA_decrypt_cmd(const char *prog, const uint8_t key[16], const char *hex);
int IDEA_ctr_encrypt_cmd(const char *msg, const uint8_t key[16]);
int IDEA_ctr_decrypt_cmd(const char *prog, const uint8_t key[16],
                         const char *iv_hex, const char *hex);


                                                                             


uint32_t ROL32(uint32_t x, int n);
uint32_t T(uint32_t a);
void load32be(const uint8_t *src, uint32_t *dst, int count);
void store32be(uint8_t *dst, const uint32_t *src, int count);

void GOST_keyexp(const uint8_t key[32], uint32_t K[8]);
void GOST_encrypt(const uint32_t K[8], uint8_t data[8]);
void GOST_decrypt(const uint32_t K[8], uint8_t data[8]);

int gost_encrypt_msg(const uint8_t key[32], const char *msg,
                     uint8_t *out, size_t out_max);
int gost_decrypt_msg(const uint8_t key[32], const uint8_t *in, size_t len,
                     char *out, size_t out_max);
void gost_ctr_crypt(const uint8_t key[32], const uint8_t iv[8],
                    const uint8_t *in, uint8_t *out, size_t len);
uint32_t gost_mac(const uint8_t key[32], const uint8_t *data, size_t len);

int GOST_encrypt_cmd(const char *msg, const uint8_t key[32]);
int GOST_decrypt_cmd(const char *prog, const uint8_t key[32], const char *hex);
int GOST_ctr_encrypt_cmd(const char *msg, const uint8_t key[32]);
int GOST_ctr_decrypt_cmd(const char *prog, const uint8_t key[32],
                         const char *iv_hex, const char *hex);
int GOST_mac_cmd(const char *msg, const uint8_t key[32]);


                                                                             


void kuznyechik_keyexp(const uint8_t key[32], uint8_t rk[10][16]);
void kuznyechik_encrypt(const uint8_t rk[10][16], uint8_t block[16]);
void kuznyechik_decrypt(const uint8_t rk[10][16], uint8_t block[16]);

int kuznyechik_encrypt_msg(const uint8_t key[32], const char *msg,
                           uint8_t *out, size_t out_max);
int kuznyechik_decrypt_msg(const uint8_t key[32], const uint8_t *in, size_t len,
                           char *out, size_t out_max);
int kuznyechik_encrypt_cmd(const char *msg, const uint8_t key[32]);
int kuznyechik_decrypt_cmd(const char *prog, const uint8_t key[32],
                           const char *hex);


                                                                             


void avalanche_test(void);


                                                                             


int lab4_main(int argc, char *argv[]);


                                                                              
                                                                            
                                                                              

                            
 
                                                 
                                             
                                                    
  

#ifndef SLH_CBMC_H
#define SLH_CBMC_H
 
                                                 
  

#ifndef CBMC

#define __contract__(x)
#define __loop__(x)

#else          

#define __contract__(x) x
#define __loop__(x) x

                                                          
#define assigns(...) __CPROVER_assigns(__VA_ARGS__)

                                                                   
#define requires(...) __CPROVER_requires(__VA_ARGS__)
#define ensures(...) __CPROVER_ensures(__VA_ARGS__)
                                                        
#define invariant(...) __CPROVER_loop_invariant(__VA_ARGS__)
#define decreases(...) __CPROVER_decreases(__VA_ARGS__)
                                                   
#define cassert(x) __CPROVER_assert(x, "cbmc assertion failed")
#define assume(...) __CPROVER_assume(__VA_ARGS__)

 
                                                
                                
  

 
                                                
                                                           
  
#define return_value (__CPROVER_return_value)

 
                          
                                                         
  
#define object_whole(...) __CPROVER_object_whole(__VA_ARGS__)
#define memory_slice(...) __CPROVER_object_upto(__VA_ARGS__)
#define same_object(...) __CPROVER_same_object(__VA_ARGS__)

 
                             
                                                                   
  
#define memory_no_alias(...) __CPROVER_is_fresh(__VA_ARGS__)
#define readable(...) __CPROVER_r_ok(__VA_ARGS__)
#define writeable(...) __CPROVER_w_ok(__VA_ARGS__)

 
                    
                                                                   
  
#define old(...) __CPROVER_old(__VA_ARGS__)
#define loop_entry(...) __CPROVER_loop_entry(__VA_ARGS__)

 
              
                                                                        
                                                             
  

 
                                                                   
  
                    
#define forall(qvar, qvar_lb, qvar_ub, predicate)                 \
  __CPROVER_forall                                                \
  {                                                               \
    unsigned qvar;                                                \
    ((qvar_lb) <= (qvar) && (qvar) < (qvar_ub)) ==> (predicate)   \
  }

#define EXISTS(qvar, qvar_lb, qvar_ub, predicate)         \
  __CPROVER_exists                                              \
  {                                                             \
    unsigned qvar;                                              \
    ((qvar_lb) <= (qvar) && (qvar) < (qvar_ub)) && (predicate)  \
  }
                   

 
                                                  
  

 
                                                                            
                                                      
           
                                                  
             
                                                              
                                                    
  

 
                                                                   
  
                    
#define CBMC_CONCAT_(left, right) left##right
#define CBMC_CONCAT(left, right) CBMC_CONCAT_(left, right)

#define array_bound_core(qvar, qvar_lb, qvar_ub, array_var,            \
                         value_lb, value_ub)                           \
  __CPROVER_forall                                                     \
  {                                                                    \
    unsigned qvar;                                                     \
    ((qvar_lb) <= (qvar) && (qvar) < (qvar_ub)) ==>                    \
        (((int)(value_lb) <= ((array_var)[(qvar)])) &&		       \
         (((array_var)[(qvar)]) < (int)(value_ub)))		       \
  }

#define array_bound(array_var, qvar_lb, qvar_ub, value_lb, value_ub) \
  array_bound_core(CBMC_CONCAT(_cbmc_idx, __LINE__), (qvar_lb),      \
      (qvar_ub), (array_var), (value_lb), (value_ub))
                   

                                                          
  
                                             
  
                                                                          
                      
  
#define array_abs_bound(arr, lb, ub, k) \
  array_bound((arr), (lb), (ub), -((int)(k)) + 1, (k))

#define VALID_SLH_VAR_T(var) \
  (memory_no_alias(var, sizeof(slh_var_t)) && memory_no_alias(var->prm, sizeof(slh_param_t)) && \
   memory_no_alias(var->adrs, sizeof(adrs_t)))

#endif         

#endif                

                               
 
                                                 
                                             
                                                    
  

#ifndef SLH_SYS_H
#define SLH_SYS_H

                                                                
#if !defined(SLH_SYS_LITTLE_ENDIAN) && !defined(SLH_SYS_BIG_ENDIAN)
#if defined(__BYTE_ORDER__)
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
#define SLH_SYS_LITTLE_ENDIAN
#elif __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#define SLH_SYS_BIG_ENDIAN
#else
#error "__BYTE_ORDER__ defined, but don't recognize value."
#endif
#endif                   

                                                                  
                                                                       
                   
#if defined(_MSC_VER) && (defined(_M_X64) || defined(_M_AMD64) || \
                          defined(_M_IX86) || defined(_M_ARM64))
#define SLH_SYS_LITTLE_ENDIAN
#endif

#endif                                                  

 
                                                       
                                 
                                                                          
                                                                           
                                                                       
                           
  

                                   
#if !defined(SLH_INLINE)
#if !defined(inline)
#if defined(_MSC_VER)
#define SLH_INLINE __inline
                                            
#define SLH_ALWAYS_INLINE __forceinline
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L
#define SLH_INLINE inline
#define SLH_ALWAYS_INLINE SLH_INLINE __attribute__((always_inline))
#else
#define SLH_INLINE __attribute__((unused))
#define SLH_ALWAYS_INLINE SLH_INLINE
#endif

#else            
#define SLH_INLINE inline
#define SLH_ALWAYS_INLINE SLH_INLINE __attribute__((always_inline))
#endif           
#endif                

 
                                                                           
                                                                        
                                                                            
  
#if defined(SLH_CONFIG_CT_TESTING_ENABLED)
#include <valgrind/memcheck.h>
#define SLH_CT_TESTING_SECRET(ptr, len) \
  VALGRIND_MAKE_MEM_UNDEFINED((ptr), (len))
#define SLH_CT_TESTING_DECLASSIFY(ptr, len) \
  VALGRIND_MAKE_MEM_DEFINED((ptr), (len))
#else                                  
#define SLH_CT_TESTING_SECRET(ptr, len) \
  do                                    \
  {                                     \
  } while (0)
#define SLH_CT_TESTING_DECLASSIFY(ptr, len) \
  do                                        \
  {                                         \
  } while (0)
#endif                                   

#endif              

                                  
 
                                             
                                                    
  

                                                                        

#ifndef _PLAT_LOCAL_H_
#define _PLAT_LOCAL_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stddef.h>
#include <stdint.h>

#ifndef PLAT_VERS_STR
#define PLAT_VERS_STR "dev version"
#define PLAT_VERS_MAJ 0
#define PLAT_VERS_MIN 0
#endif

                                  

#ifndef PLAT_XLEN

#if defined(__riscv)

#define PLAT_XLEN __riscv_xlen
#if defined(__riscv_vector)
#define PLAT_ARCH_RVV
#define PLAT_ARCH_STR "PLAT_ARCH_RVV"
#elif (__riscv_xlen == 32)
#define PLAT_ARCH_RV32
#define PLAT_ARCH_STR "PLAT_ARCH_RV32"
#else
#define PLAT_ARCH_RV64
#define PLAT_ARCH_STR "PLAT_ARCH_RV64"
#endif

#elif defined(__arm__)
#define PLAT_XLEN 32
#define PLAT_ARCH_STR "PLAT_ARCH_ARM32"
#define PLAT_ARCH_ARM32

#elif defined(__aarch64__)
#define PLAT_XLEN 64
#define PLAT_ARCH_STR "PLAT_ARCH_ARM64"
#define PLAT_ARCH_ARM64

#elif defined(__i386__)
#define PLAT_XLEN 32
#define PLAT_ARCH_STR "PLAT_ARCH_IA32"
#define PLAT_ARCH_IA32

#elif defined(__x86_64__)
#define PLAT_XLEN 64
#define PLAT_ARCH_STR "PLAT_ARCH_X64"
#define PLAT_ARCH_X64

#elif (__WORDSIZE == 32)
#define PLAT_XLEN 32
#define PLAT_ARCH_STR "PLAT_ARCH_GEN32"
#define PLAT_ARCH_GEN32

#else
                           
#define PLAT_XLEN 64
#define PLAT_ARCH_STR "PLAT_ARCH_GEN64"
#define PLAT_ARCH_GEN64
#endif

                                                                 
#endif

                            

                        
#ifndef __CPROVER__

#ifndef XDEBUG
#define XASSERT(x)
#define XASSUME(x)
#define XTMPVAR(x)

                                 
#else
#include <assert.h>
#define XASSERT(x) assert(x)
#define XASSUME(x) assert(x)
#define XTMPVAR(x) x
          
#endif

                            
#else
#include <assert.h>
#include <stdio.h>
#define XASSERT(x) assert(x)
#define XASSUME(x) __CPROVER_assume(x)
#define XTMPVAR(x) x
#define XPROOFS
#endif                

                              

#if defined(SLH_SYS_LITTLE_ENDIAN)

                                   
  static SLH_INLINE uint32_t rev8_be32(uint32_t x)
  {
    return ((x & 0xFF000000) >> 24) | ((x & 0x00FF0000) >> 8) |
           ((x & 0x0000FF00) << 8) | ((x & 0x000000FF) << 24);
  }

                                      
  static SLH_INLINE uint64_t rev8_be64(uint64_t x)
  {
    return (x << 56) | ((x & 0x000000000000FF00LL) << 40) |
           ((x & 0x0000000000FF0000LL) << 24) |
           ((x & 0x00000000FF000000LL) << 8) |
           ((x & 0x000000FF00000000LL) >> 8) |
           ((x & 0x0000FF0000000000LL) >> 24) |
           ((x & 0x00FF000000000000LL) >> 40) | (x >> 56);
  }

#else

                                                                     
                                                                  
                                
static SLH_INLINE uint32_t rev8_be32(uint32_t x)
{
  const uint8_t *p = (const uint8_t *)&x;
  return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
         ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

static SLH_INLINE uint64_t rev8_be64(uint64_t x)
{
  const uint8_t *p = (const uint8_t *)&x;
  return ((uint64_t)p[0] << 56) | ((uint64_t)p[1] << 48) |
         ((uint64_t)p[2] << 40) | ((uint64_t)p[3] << 32) |
         ((uint64_t)p[4] << 24) | ((uint64_t)p[5] << 16) |
         ((uint64_t)p[6] << 8) | (uint64_t)p[7];
}

#endif

                 

  static SLH_INLINE uint32_t rol32(uint32_t x, uint32_t n)
  {
    return (x << n) | (x >> (32 - n));
  }

  static SLH_INLINE uint64_t rol64(uint64_t x, uint64_t n)
  {
    return (x << n) | (x >> (64 - n));
  }

                                       

  static SLH_INLINE uint32_t ror32(uint32_t x, uint32_t n)
  {
    return (x >> n) | (x << (32 - n));
  }

  static SLH_INLINE uint64_t ror64(uint64_t x, uint64_t n)
  {
    return (x >> n) | (x << (64 - n));
  }

                                   

  static SLH_INLINE uint32_t andn32(uint32_t x, uint32_t y) { return x & ~y; }

  static SLH_INLINE uint64_t andn64(uint64_t x, uint64_t y) { return x & ~y; }

                                                

  static SLH_INLINE uint16_t get16u_le(const uint8_t *v)
  {
    return (((uint16_t)v[1]) << 8) | ((uint16_t)v[0]);
  }

  static SLH_INLINE void put16u_le(uint8_t *v, uint16_t x)
  {
    v[0] = x;
    v[1] = x >> 8;
  }

  static SLH_INLINE uint32_t get32u_le(const uint8_t *v)
  {
    return ((uint32_t)v[0]) | (((uint32_t)v[1]) << 8) |
           (((uint32_t)v[2]) << 16) | (((uint32_t)v[3]) << 24);
  }

  static SLH_INLINE void put32u_le(uint8_t *v, uint32_t x)
  {
    v[0] = x;
    v[1] = x >> 8;
    v[2] = x >> 16;
    v[3] = x >> 24;
  }

  static SLH_INLINE uint64_t get64u_le(const uint8_t *v)
  {
    return ((uint64_t)v[0]) | (((uint64_t)v[1]) << 8) |
           (((uint64_t)v[2]) << 16) | (((uint64_t)v[3]) << 24) |
           (((uint64_t)v[4]) << 32) | (((uint64_t)v[5]) << 40) |
           (((uint64_t)v[6]) << 48) | (((uint64_t)v[7]) << 56);
  }

  static SLH_INLINE void put64u_le(uint8_t *v, uint64_t x)
  {
    v[0] = x;
    v[1] = x >> 8;
    v[2] = x >> 16;
    v[3] = x >> 24;
    v[4] = x >> 32;
    v[5] = x >> 40;
    v[6] = x >> 48;
    v[7] = x >> 56;
  }

                                             

  static SLH_INLINE uint16_t get16u_be(const uint8_t *v)
  {
    return (((uint16_t)v[0]) << 8) | ((uint16_t)v[1]);
  }

  static SLH_INLINE void put16u_be(uint8_t *v, uint16_t x)
  {
    v[0] = x >> 8;
    v[1] = x;
  }

  static SLH_INLINE uint32_t get32u_be(const uint8_t *v)
  {
    return (((uint32_t)v[0]) << 24) | (((uint32_t)v[1]) << 16) |
           (((uint32_t)v[2]) << 8) | ((uint32_t)v[3]);
  }

  static SLH_INLINE void put32u_be(uint8_t *v, uint32_t x)
  {
    v[0] = x >> 24;
    v[1] = x >> 16;
    v[2] = x >> 8;
    v[3] = x;
  }

  static SLH_INLINE uint64_t get64u_be(const uint8_t *v)
  {
    return (((uint64_t)v[0]) << 56) | (((uint64_t)v[1]) << 48) |
           (((uint64_t)v[2]) << 40) | (((uint64_t)v[3]) << 32) |
           (((uint64_t)v[4]) << 24) | (((uint64_t)v[5]) << 16) |
           (((uint64_t)v[6]) << 8) | ((uint64_t)v[7]);
  }

  static SLH_INLINE void put64u_be(uint8_t *v, uint64_t x)
  {
    v[0] = x >> 56;
    v[1] = x >> 48;
    v[2] = x >> 40;
    v[3] = x >> 32;
    v[4] = x >> 24;
    v[5] = x >> 16;
    v[6] = x >> 8;
    v[7] = x;
  }

#ifdef __cplusplus
}
#endif

                  
#endif

                                 
 
                                             
                                                    
  

                                                

#ifndef _SLH_PARAM_H_
#define _SLH_PARAM_H_


           
typedef union
{
  uint8_t u8[32];
  uint32_t u32[8];
} adrs_t;

                  

#ifndef _SLH_DSA_H_
typedef struct slh_param_s slh_param_t;
#endif
typedef struct slh_var_s slh_var_t;

                                   
#define SLH_CTX_SZ_NO_CONTEXT 0x100

struct slh_param_s
{
  const char *alg_id;                   

                     
  uint32_t n;                                                
  uint32_t h;                                       
  uint32_t d;                                     
  uint32_t hp;                                    
  uint32_t a;                                      
  uint32_t k;                                 
  uint32_t lg_w;                                          
  uint32_t m;                                          

                                
  void (*mk_var)(slh_var_t *var, const uint8_t *pk, const uint8_t *sk,
                 const slh_param_t *prm);
  void (*chain)(slh_var_t *var, uint8_t *tmp, const uint8_t *x, uint32_t i,
                uint32_t s);
  void (*wots_chain)(slh_var_t *var, uint8_t *tmp, uint32_t s);
  void (*fors_hash)(slh_var_t *var, uint8_t *tmp, uint32_t s);
  void (*h_msg)(slh_var_t *var, uint8_t *h, const uint8_t *r, const uint8_t *m,
                size_t m_sz, const uint8_t *ctx, size_t ctx_sz);
  void (*prf)(slh_var_t *var, uint8_t *h);
  void (*prf_msg)(slh_var_t *var, uint8_t *h, const uint8_t *opt_rand,
                  const uint8_t *m, size_t m_sz, const uint8_t *ctx,
                  size_t ctx_sz);
  void (*h_f)(slh_var_t *var, uint8_t *h, const uint8_t *m1);
  void (*h_h)(slh_var_t *var, uint8_t *h, const uint8_t *m1, const uint8_t *m2);
  void (*h_t)(slh_var_t *var, uint8_t *h, const uint8_t *m, size_t m_sz);
};

                 
#endif

                                
 
                                             
                                                    
  

                                                                       

#ifndef _SHA2_API_H_
#define _SHA2_API_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stddef.h>
#include <stdint.h>

                                       

                                                                             
  void sha2_224(uint8_t *md, const void *m, size_t m_sz);

                                                                             
  void sha2_256(uint8_t *md, const void *m, size_t m_sz);

                                                                             
  void sha2_384(uint8_t *md, const void *m, size_t m_sz);

                                                                             
  void sha2_512(uint8_t *md, const void *m, size_t m_sz);

                                                                          
            
  void sha2_512_224(uint8_t *md, const void *m, size_t m_sz);

                                                                          
            
  void sha2_512_256(uint8_t *md, const void *m, size_t m_sz);

                                   

  typedef struct
  {
    uint32_t s[8 + 24];
    size_t i, len;
  } sha2_256_t;

  typedef sha2_256_t sha2_224_t;

  typedef struct
  {
    uint64_t s[8 + 24];
    size_t i, len;
  } sha2_512_t;

  typedef sha2_512_t sha2_384_t;

                                                       
  void sha2_256_init(sha2_256_t *sha)
  __contract__(
    requires(memory_no_alias(sha, sizeof(sha2_256_t)))
    assigns(object_whole(sha))
  );
  void sha2_224_init(sha2_256_t *sha);
  void sha2_512_init(sha2_512_t *sha);
  void sha2_384_init(sha2_512_t *sha);
  void sha2_512_224_init(sha2_512_t *sha);
  void sha2_512_256_init(sha2_512_t *sha);

                                                                       
  void sha2_256_update(sha2_256_t *sha, const uint8_t *m, size_t m_sz);
#define sha2_224_update(sha, m, m_sz) sha2_256_update(sha, m, m_sz)
  void sha2_512_update(sha2_512_t *sha, const uint8_t *m, size_t m_sz);
#define sha2_384_update(sha, m, m_sz) sha2_512_update(sha, m, m_sz)

                                                                      
  void sha2_256_final_len(sha2_256_t *sha, uint8_t *h, size_t hlen);
#define sha2_256_final(sha, h) sha2_256_final_len(sha, h, 32)
#define sha2_224_final(sha, h) sha2_256_final_len(sha, h, 28)
  void sha2_512_final_len(sha2_512_t *sha, uint8_t *h, size_t hlen);
#define sha2_512_final(sha, h) sha2_512_final_len(sha, h, 64)
#define sha2_384_final(sha, h) sha2_512_final_len(sha, h, 48)

                   
  void sha2_256_final_pad(sha2_256_t *sha);
  void sha2_512_final_pad(sha2_512_t *sha);

                
  void sha2_256_copy(sha2_256_t *dst, const sha2_256_t *src);
  void sha2_512_copy(sha2_512_t *dst, const sha2_512_t *src);

                           
  void sha2_256_compress(void *v);
  void sha2_512_compress(void *v);

#ifdef __cplusplus
}
#endif

#endif                 

                                
 
                                             
                                                    
  

                                                                        

#ifndef _SHA3_API_H_
#define _SHA3_API_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stddef.h>
#include <stdint.h>

  typedef struct
  {                  
    union
    {
      uint8_t b[200];                
      uint64_t d[25];                 
    } st;
    size_t pt, r_sz, md_sz;
  } sha3_var_t;

                                                            
  void sha3(uint8_t *md, size_t md_sz, const void *in, size_t in_sz);

                           
  void sha3_init(sha3_var_t *c,
                 size_t md_sz)                                 
  __contract__(
    requires(memory_no_alias(c, sizeof(sha3_var_t)))
    requires(md_sz <= 64)
    assigns(object_whole(c))
  );

  void sha3_update(sha3_var_t *c, const void *data, size_t data_sz);
  void sha3_final(sha3_var_t *c, uint8_t *md);                      

                                                     
#define shake128_init(c) sha3_init(c, 16)
#define shake256_init(c) sha3_init(c, 32)
#define shake_update sha3_update

                                                            
  void shake(uint8_t *md, size_t md_sz, const void *in, size_t in_sz,
             size_t r_sz);
#define shake128(md, md_sz, in, in_sz) shake(md, md_sz, in, in_sz, 16)
#define shake256(md, md_sz, in, in_sz) shake(md, md_sz, in, in_sz, 32)

                                      
  void shake_out(sha3_var_t *c, uint8_t *out, size_t out_sz);

                      
  void keccak_f1600(uint64_t x[25]);

                                              
  void keccak_f1600_xor_bytes(uint64_t *state, const uint8_t *data,
                              size_t offset, size_t length);
  void keccak_f1600_extract_bytes(const uint64_t *state, uint8_t *data,
                                  size_t offset, size_t length);

#ifdef __cplusplus
}
#endif

#endif                 

                               
 
                                             
                                                    
  

                                                

#ifndef _SLH_VAR_H_
#define _SLH_VAR_H_


                         

#ifdef SLH_EXPERIMENTAL

                                                               
#define SLH_MAX_N 32
#define SLH_MAX_LEN (2 * SLH_MAX_N + 3)
#define SLH_MAX_K 35
#define SLH_MAX_HP 20
#define SLH_MAX_A 24
#define SLH_MAX_M 49

#else                      

                                                   
#define SLH_MAX_N 32
#define SLH_MAX_LEN (2 * SLH_MAX_N + 3)
#define SLH_MAX_K 35
#define SLH_MAX_HP 9
#define SLH_MAX_A 14
#define SLH_MAX_M 49

#endif

           
struct slh_var_s
{
  const slh_param_t *prm;
  uint8_t sk_seed[SLH_MAX_N];
  uint8_t sk_prf[SLH_MAX_N];
  uint8_t pk_seed[SLH_MAX_N];
  uint8_t pk_root[SLH_MAX_N];

  adrs_t *adrs;                     
  adrs_t t_adrs;                      

                        
  sha2_256_t sha2_256_pk_seed;
  sha2_512_t sha2_512_pk_seed;
};

                             

                                                                            
size_t slh_do_sign(slh_var_t *var, uint8_t *sig, const uint8_t *digest);

               
#endif

                                
 
                                             
                                                    
  

                                                                   

#ifndef _SLH_ADRS_H_
#define _SLH_ADRS_H_

#include <string.h>

                       

#define ADRS_WOTS_HASH 0
#define ADRS_WOTS_PK 1
#define ADRS_TREE 2
#define ADRS_FORS_TREE 3
#define ADRS_FORS_ROOTS 4
#define ADRS_WOTS_PRF 5
#define ADRS_FORS_PRF 6

                            

static SLH_INLINE uint64_t slh_toint(const uint8_t *x, unsigned n)
{
  unsigned i;
  uint64_t t;

  if (n == 0)
  {
    return 0;
  }
  t = (uint64_t)x[0];
  for (i = 1; i < n; i++)
  {
    t <<= 8;
    t += (uint64_t)x[i];
  }
  return t;
}

                             

static SLH_INLINE void slh_tobyte(uint8_t *x, uint64_t t, unsigned n)
{
  unsigned i;

  if (n == 0)
  {
    return;
  }
  for (i = n - 1; i > 0; i--)
  {
    x[i] = (uint8_t)(t & 0xFF);
    t >>= 8;
  }
  x[0] = (uint8_t)t;
}

                          
static SLH_INLINE void adrs_zero(slh_var_t *var)
{
  var->adrs->u32[0] = 0;
  var->adrs->u32[1] = 0;
  var->adrs->u32[2] = 0;
  var->adrs->u32[3] = 0;
  var->adrs->u32[4] = 0;
  var->adrs->u32[5] = 0;
  var->adrs->u32[6] = 0;
  var->adrs->u32[7] = 0;
}

                          
static SLH_INLINE void adrs_set_layer_address(slh_var_t *var, uint32_t x)
{
  var->adrs->u32[0] = rev8_be32(x);
}

                          
static SLH_INLINE void adrs_set_tree_address(slh_var_t *var, uint64_t x)
{
                                                  
  var->adrs->u32[2] = rev8_be32(x >> 32);
  var->adrs->u32[3] = rev8_be32(x & 0xFFFFFFFF);
}

                             
static SLH_INLINE void adrs_set_key_pair_address(slh_var_t *var, uint32_t x)
{
  var->adrs->u32[5] = rev8_be32(x);
}

                             
static SLH_INLINE uint32_t adrs_get_key_pair_address(const slh_var_t *var)
{
  return rev8_be32(var->adrs->u32[5]);
}

                             
static SLH_INLINE void adrs_set_tree_height(slh_var_t *var, uint32_t x)
{
  var->adrs->u32[6] = rev8_be32(x);
}

                                
static SLH_INLINE void adrs_set_chain_address(slh_var_t *var, uint32_t x)
{
  var->adrs->u32[6] = rev8_be32(x);
}

                            
static SLH_INLINE void adrs_set_tree_index(slh_var_t *var, uint32_t x)
{
  var->adrs->u32[7] = rev8_be32(x);
}

                            
static SLH_INLINE uint32_t adrs_get_tree_index(const slh_var_t *var)
{
  return rev8_be32(var->adrs->u32[7]);
}

                               
static SLH_INLINE void adrs_set_hash_address(slh_var_t *var, uint32_t x)
__contract__(
  requires(VALID_SLH_VAR_T(var))
  assigns(var->adrs->u32[7])
)
{
  var->adrs->u32[7] = rev8_be32(x);
}

static SLH_INLINE void adrs_set_type(slh_var_t *var, uint32_t y)
{
  var->adrs->u32[4] = rev8_be32(y);
}

static SLH_INLINE uint32_t adrs_get_type(slh_var_t *var)
{
  return rev8_be32(var->adrs->u32[4]);
}

                                                                     
                                                                      
static SLH_INLINE void adrs_set_type_and_clear(slh_var_t *var, uint32_t y)
{
  var->adrs->u32[4] = rev8_be32(y);
  var->adrs->u32[5] = 0;
  var->adrs->u32[6] = 0;
  var->adrs->u32[7] = 0;
}

static SLH_INLINE void adrs_set_type_and_clear_not_kp(slh_var_t *var, uint32_t y)
{
  var->adrs->u32[4] = rev8_be32(y);
  var->adrs->u32[6] = 0;
  var->adrs->u32[7] = 0;
}

                                                         
static SLH_INLINE void adrsc_22(const slh_var_t *var, uint8_t *ac)
{
  int i;
  ac[0] = var->adrs->u8[3];
  for (i = 0; i < 8; i++)
  {
    ac[i + 1] = var->adrs->u8[i + 8];
  }
  for (i = 0; i < 13; i++)
  {
    ac[i + 9] = var->adrs->u8[i + 19];
  }
}

                
#endif

                               
 
                                             
                                                    
  

                                                                 
                                        

#ifndef _SLH_DSA_H_
#define _SLH_DSA_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stddef.h>
#include <stdint.h>

#ifndef _SLH_PARAM_H_
  typedef struct slh_param_s slh_param_t;
#endif

                                
  extern const slh_param_t slh_dsa_sha2_128s;
  extern const slh_param_t slh_dsa_shake_128s;
  extern const slh_param_t slh_dsa_sha2_128f;
  extern const slh_param_t slh_dsa_shake_128f;
  extern const slh_param_t slh_dsa_sha2_192s;
  extern const slh_param_t slh_dsa_shake_192s;
  extern const slh_param_t slh_dsa_sha2_192f;
  extern const slh_param_t slh_dsa_shake_192f;
  extern const slh_param_t slh_dsa_sha2_256s;
  extern const slh_param_t slh_dsa_shake_256s;
  extern const slh_param_t slh_dsa_sha2_256f;
  extern const slh_param_t slh_dsa_shake_256f;

                                                      
                                             

                                                                        
  const char *slh_alg_id(const slh_param_t *prm);

                                                                            
  size_t slh_pk_sz(const slh_param_t *prm);

                                                                        
  size_t slh_sk_sz(const slh_param_t *prm);

                                                            
  size_t slh_sig_sz(const slh_param_t *prm);

                                                                             
                                                                        
                                           
  int slh_keygen(uint8_t *sk, uint8_t *pk, int (*rbg)(uint8_t *x, size_t xlen),
                 const slh_param_t *prm);

  int slh_keygen_internal(uint8_t *sk, uint8_t *pk, const uint8_t *sk_seed,
                          const uint8_t *sk_prf, const uint8_t *pk_seed,
                          const slh_param_t *prm);

                                    
  size_t slh_sign_internal(uint8_t *sig, const uint8_t *m, size_t m_sz,
                           const uint8_t *sk, const uint8_t *addrnd,
                           const slh_param_t *prm);

  size_t slh_sign(uint8_t *sig, const uint8_t *m, size_t m_sz,
                  const uint8_t *ctx, size_t ctx_sz, const uint8_t *sk,
                  const uint8_t *addrnd, const slh_param_t *prm);

                                  
                                                    
  int slh_verify_internal(const uint8_t *m, size_t m_sz, const uint8_t *sig,
                          size_t sig_sz, const uint8_t *pk,
                          const slh_param_t *prm);

  int slh_verify(const uint8_t *m, size_t m_sz, const uint8_t *sig,
                 size_t sig_sz, const uint8_t *ctx, size_t ctx_sz,
                 const uint8_t *pk, const slh_param_t *prm);

#ifdef __cplusplus
}
#endif

               
#endif

                                   
 
                                             
                                                    
  

                                                                 
                     

#ifndef _SLH_PREHASH_H_
#define _SLH_PREHASH_H_

#ifdef __cplusplus
extern "C"
{
#endif


                                                 
                                                              

  size_t hash_slh_sign(uint8_t *sig, const uint8_t *m, size_t m_sz,
                       const uint8_t *ctx, size_t ctx_sz, const char *ph,
                       const uint8_t *sk, const uint8_t *addrnd,
                       const slh_param_t *prm);

                                                
                                                        

  int hash_slh_verify(const uint8_t *m, size_t m_sz, const uint8_t *sig,
                      size_t sig_sz, const uint8_t *ctx, size_t ctx_sz,
                      const char *ph, const uint8_t *pk,
                      const slh_param_t *prm);

#ifdef __cplusplus
}
#endif

                   
#endif

                           
#ifndef LMS_H
#define LMS_H
#include <stdint.h>
#include <stddef.h>
int lms_sign(const uint8_t I[16], const uint8_t SEED[32], const uint8_t C[32],
             const uint8_t *M, size_t Mlen, uint8_t *sig, int *qstate, uint8_t T[64][32]);
int lms_verify(const uint8_t I[16], const uint8_t root[32],
               const uint8_t *M, size_t Mlen, const uint8_t *sig);
void lms_keygen(const uint8_t I[16], const uint8_t SEED[32], uint8_t T[64][32], int *qstate);
#endif

                              
#ifndef X25519_H
#define X25519_H
#include <stdint.h>
void x25519(uint8_t out[32], const uint8_t scalar[32], const uint8_t u[32]);
#endif

                                                
 
                                                 
                                                    
  

            
             
  
                   
                                                                        
                       
                                                   
                                                                                                       
  
              
                                                                       
                                                   
                                              
  

 
                                                            
                                           
                                      
  

 
                                              
  
                                                                             
                        
                                  
                                        
  


#ifndef MLK_CONFIG_H
#define MLK_CONFIG_H

  
                                          
                                                            
                                                            
                                                              
  
                                                                             
                                                                             
                                                        
  
                                     
  
#ifndef MLK_CONFIG_PARAMETER_SET
#define MLK_CONFIG_PARAMETER_SET \
  768                                                 
#endif

  
                  
  
                                                                            
                                                  
  
                                                                        
                                                                             
                  
  
                                                                          
                                                              
                                                 
  
                                                              
                                                   

  
                                                             
  
                                                                       
                                                  
  
                                     
  
#define MLK_CONFIG_NAMESPACE_PREFIX mlkem

  
                              
  
                                                                           
                  
  
                                                            
  
                                                                            
                                                        
                                                                 
                                                  
                                                             
  
                                                
  
                                     
  
                                       

  
                                    
  
                                                                            
                                                
  
                                                                             
                                                                         
                                                                          
            
  
                                             

  
                            
  
                                                                      
                                                                   
                                               
                                       
  
                                     

  
                           
  
                                                                      
                                                           
                                 
                                                    
  
                                                                       
                                                          
  
                                    

  
                           
  
                                                                      
                                                           
                                            
                             
  
                                                                       
                                                          
  
                                    

  
                               
  
                                                                           
                                                     
                                                                         
                                                           
                    
  
                                                                      
                                                   
  
                                        

  
                            
  
                                                                          
                                                        
  
                                                              
                  
  
                                     

  
                        
  
                                                                        
                                                                        
                   
  
                                                                       
                                         
                                      
  
                                                                   
                    
  
                                 

  
                               
  
                                                                     
                                                       
  
                                                      
                                     
  
                                                                     
                                
  
                                        

  
                                    
  
                                                                
                                
  
                                                                
  
                                                   

 
  
                                   
  
                                                                  
                               
  
  

   
                                    
  
                                                                          
                                         
  
                                                                        
                                                                        
        
  
                                                                             
                                              
                                                              
  
                                                                            
                                                        
                                                                 
                                                  
                                                             
  
                                                
  
                                     
  
                                             

  
                                  
  
                                                                          
                                         
  
                                                                       
                         
  
                                                                            
                                                        
                                                                 
                                                  
                                                             
  
                                                
  
                                     
  
                                           

  
                                           
  
                                                                    
                                                                          
                                                                        
                                                            
  
                                                       
  
                                     
  
                                                    

  
                                      
  
                                                                 
  
                                                                           
                                    
  
                                                       
  
                                                                         
                                                                        
                                                                           
                                   
  
                                     
  
#if !defined(MLK_CONFIG_USE_NATIVE_BACKEND_ARITH)
                                               
#endif

  
                                
  
                                 
  
                                                                           
  
                                                                         
                                                                       
                                
  
                                
  
#if defined(MLK_CONFIG_USE_NATIVE_BACKEND_ARITH) && \
    !defined(MLK_CONFIG_ARITH_BACKEND_FILE)
#define MLK_CONFIG_ARITH_BACKEND_FILE "native/meta.h"
#endif

  
                                        
  
                                                              
  
                                                                      
                                            
  
                                                       
  
                                                                         
                                                                       
                                                                       
                                       
  
                                     
  
#if !defined(MLK_CONFIG_USE_NATIVE_BACKEND_FIPS202)
                                                 
#endif

  
                                  
  
                               
  
                                                                           
                                                                           
                        
  
                                
  
#if defined(MLK_CONFIG_USE_NATIVE_BACKEND_FIPS202) && \
    !defined(MLK_CONFIG_FIPS202_BACKEND_FILE)
#define MLK_CONFIG_FIPS202_BACKEND_FILE "fips202/native/auto.h"
#endif

  
                                   
  
                                     
  
                                                                 
                                                                    
  
                                                                       
                                                                           
  
                                                          

  
                                     
  
                                        
  
                                                                 
                                                                    
  
                                                                       
                                                                             
  
                                                            

  
                            
  
                                                                    
                                                                         
                                                                              
                                                                               
                                   
  
                                                                             
                                                                        
           
  
                                                                       
                                                     
  
                                                                    
                                                                           
                                                                       
                                                                  
                   
  
           
                                                                             
                                                                             
                                                                          
                                                                          
                                                                          
                                                                       
                                                                           
                                                                          
                                                                                
                                               
  
                                   
                              
                      
                                                            
    
                                  
    
         
 

  
                                
  
                                                                          
                                                        
  
                                                             
                                                                         
                                                                    
                                                             
  
                                                                        
                                                                          
                                      
  
                                       
                              
                      
                                                                  
    
                                  
                
    
         
 

  
                                    
  
                                                                      
                                                                         
                                                                    
                                                                
                                                                        
                                        
  
                                                                       
                                                           
  
                                                                    
                                                 
  
                                                                      
                                                                        
                        
  
                                           
                              
                                                                  
                
                                                    
    
    
                                  
    
         
 

  
                               
  
                                                                         
                                                                           
  
                                                                         
                                                                      
  
                                  
                                      
                                           
                                            
  
                                 
                                                
                                       
                                        
  
                                                                  
                                                                          
                                                                     
                                        
  
                                                                           
                                                                        
                                                                     
                              
  
                                                                        
                                                                        
                                                                          
                                
  
                                      
                              
                      
                                                                   
                                                                   
                                                               
                                           
         
 

  
                           
  
                                                                      
                                                                         
  
                                                                         
                                
                                                          
  
                                  
                              
                      
                                                                            
    
                                  
    
         
 

  
                           
  
                                                                      
                                                                        
  
                                                                         
                                
                                             
  
                                  
                              
                      
                                                               
    
                                  
    
         
 

  
                                    
  
                                                                      
                                                   
  
                                                                           
                                      
  
#define MLK_CONFIG_INTERNAL_API_QUALIFIER static

  
                                
  
                                                                        
                                                                         
                                                               
                                                                      
              
  
                                         

  
                    
  
                                                                          
                           
  
                                                                           
                                                                         
                         
  
                                                                          
                                                                          
                                                                       
                               
  
                                                                   
                                                                     
                         
  
                             

  
                                  
  
                                                                          
                                              
  
                                                                        
                                                                    
                                                
  
                                           

  
                                      
  
                                                                  
                                                                          
                          
  
                                                                  
  
                                             
                              
                                            
    
                                                                   
    
         
 

  
                                 
  
                                                                           
                                                                   
                 
  
                                                                    
                                                                       
                                   
  
                                                                       
                                                                       
                                          
  
                                                                         
                                                                      
                                      
  
                                          

                                                                             

                   
  
                                                                  
                                                                       
  
                                 
  
                                    
  
                                    
  

#if defined(MLK_CONFIG_MULTILEVEL_BUILD)
                                                                         
                                                        
#define MLK_DEFAULT_NAMESPACE_PREFIX PQCP_MLKEM_NATIVE_MLKEM
#elif MLK_CONFIG_PARAMETER_SET == 512
#define MLK_DEFAULT_NAMESPACE_PREFIX PQCP_MLKEM_NATIVE_MLKEM512
#elif MLK_CONFIG_PARAMETER_SET == 768
#define MLK_DEFAULT_NAMESPACE_PREFIX PQCP_MLKEM_NATIVE_MLKEM768
#elif MLK_CONFIG_PARAMETER_SET == 1024
#define MLK_DEFAULT_NAMESPACE_PREFIX PQCP_MLKEM_NATIVE_MLKEM1024
#endif

#endif                  

                                         
 
                                                 
                                                    
  

            
             
  
                   
                                                                        
                       
                                                   
                                                                                                       
  
              
                                                                       
                                                   
                                              
  

#ifndef MLK_H
#define MLK_H

 
                               
  
                                                                        
  
                                                          
                                                                               
  
                    
  
                                                                              
                                                             
                                                                              
               
  
                       
  
                                                                            
                                                                             
                                                                            
                                                                          
                                      
  
                                                     
                                                                             
                                                                            
  

                                                                              

                                                      
                                                                              
                    
#define MLKEM512_SECRETKEYBYTES 1632
#define MLKEM512_PUBLICKEYBYTES 800
#define MLKEM512_CIPHERTEXTBYTES 768

#define MLKEM768_SECRETKEYBYTES 2400
#define MLKEM768_PUBLICKEYBYTES 1184
#define MLKEM768_CIPHERTEXTBYTES 1088

#define MLKEM1024_SECRETKEYBYTES 3168
#define MLKEM1024_PUBLICKEYBYTES 1568
#define MLKEM1024_CIPHERTEXTBYTES 1568
                   

                                                         
#define MLKEM_SYMBYTES 32
#define MLKEM512_SYMBYTES MLKEM_SYMBYTES
#define MLKEM768_SYMBYTES MLKEM_SYMBYTES
#define MLKEM1024_SYMBYTES MLKEM_SYMBYTES
                                                      
#define MLKEM_BYTES 32
#define MLKEM512_BYTES MLKEM_BYTES
#define MLKEM768_BYTES MLKEM_BYTES
#define MLKEM1024_BYTES MLKEM_BYTES

                                                                      
#define MLKEM_SECRETKEYBYTES_(LVL) MLKEM##LVL##_SECRETKEYBYTES
#define MLKEM_PUBLICKEYBYTES_(LVL) MLKEM##LVL##_PUBLICKEYBYTES
#define MLKEM_CIPHERTEXTBYTES_(LVL) MLKEM##LVL##_CIPHERTEXTBYTES
#define MLKEM_SECRETKEYBYTES(LVL) MLKEM_SECRETKEYBYTES_(LVL)
#define MLKEM_PUBLICKEYBYTES(LVL) MLKEM_PUBLICKEYBYTES_(LVL)
#define MLKEM_CIPHERTEXTBYTES(LVL) MLKEM_CIPHERTEXTBYTES_(LVL)

                                                                              

                                                                    
                                                             
#define MLK_ERR_FAIL (-1)
                                                                            
                                                           
#define MLK_ERR_OUT_OF_MEMORY (-2)
                                                                  
                             
#define MLK_ERR_RNG_FAIL (-3)
                                                                            
                                                                       
                       
#define MLK_ERR_INVALID_PK (-4)
                                                                         
                                                                            
                              
#define MLK_ERR_INVALID_SK (-5)
                                                           
                                                                           
                                                                           
                                             
#define MLK_ERR_PCT_FAIL (-6)

                                                                              

                                                                 
#if defined(MLK_CONFIG_FILE)
#include MLK_CONFIG_FILE
#else
#endif

                                                                              

#if !defined(MLK_CONFIG_CONSTANTS_ONLY)

#define MLK_API_CONCAT_(x, y) x##y
#define MLK_API_CONCAT(x, y) MLK_API_CONCAT_(x, y)
#define MLK_API_CONCAT_UNDERSCORE(x, y) MLK_API_CONCAT(MLK_API_CONCAT(x, _), y)

                                                                          
                                                                   
#if defined(MLK_CONFIG_MULTILEVEL_BUILD)
#define MLK_API_NAMESPACE_PREFIX \
  MLK_API_CONCAT(MLK_CONFIG_NAMESPACE_PREFIX, MLK_CONFIG_PARAMETER_SET)
#else
#define MLK_API_NAMESPACE_PREFIX MLK_CONFIG_NAMESPACE_PREFIX
#endif

#define MLK_API_NAMESPACE(sym) \
  MLK_API_CONCAT_UNDERSCORE(MLK_API_NAMESPACE_PREFIX, sym)

#if defined(__GNUC__) || defined(__clang__)
#define MLK_API_MUST_CHECK_RETURN_VALUE __attribute__((warn_unused_result))
#else
#define MLK_API_MUST_CHECK_RETURN_VALUE
#endif

#if defined(MLK_CONFIG_EXTERNAL_API_QUALIFIER)
#define MLK_API_QUALIFIER MLK_CONFIG_EXTERNAL_API_QUALIFIER
#else
#define MLK_API_QUALIFIER
#endif

                                                                              

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

#if !defined(MLK_CONFIG_NO_KEYPAIR_API)
  
                                                                                
  
                                                                          
                                                                          
                                                                             
                                                                      
  
                                                                       
                                                                          
                                                                        
                                                                        
                                                                        
  
                                                     
                                                                
                                                      
                                                                
                                                                               
                                    
                                                             
                                                                           
                                                         
  
                                         
                                                                              
                                                                          
                                                                
                                                                         
                                                                         
  
MLK_API_QUALIFIER
MLK_API_MUST_CHECK_RETURN_VALUE
int MLK_API_NAMESPACE(keypair_derand)(
    uint8_t pk[MLKEM_PUBLICKEYBYTES(MLK_CONFIG_PARAMETER_SET)],
    uint8_t sk[MLKEM_SECRETKEYBYTES(MLK_CONFIG_PARAMETER_SET)],
    const uint8_t coins[2 * MLKEM_SYMBYTES]
#ifdef MLK_CONFIG_CONTEXT_PARAMETER
    ,
    MLK_CONFIG_CONTEXT_PARAMETER_TYPE context
#endif
);


#if !defined(MLK_CONFIG_NO_RANDOMIZED_API)
  
                                                                                
  
                                                                 
                                                                          
                                                                             
                                                                      
  
                                                                       
                                                                          
                                                                        
                                                                        
                                                                        
  
                                                     
                                                                
                                                      
                                                                
                                                             
                                                                           
                                                         
  
                                         
                                                                              
                                                                          
                                                                
                                                                 
  
MLK_API_QUALIFIER
MLK_API_MUST_CHECK_RETURN_VALUE
int MLK_API_NAMESPACE(keypair)(
    uint8_t pk[MLKEM_PUBLICKEYBYTES(MLK_CONFIG_PARAMETER_SET)],
    uint8_t sk[MLKEM_SECRETKEYBYTES(MLK_CONFIG_PARAMETER_SET)]
#ifdef MLK_CONFIG_CONTEXT_PARAMETER
    ,
    MLK_CONFIG_CONTEXT_PARAMETER_TYPE context
#endif
);
#endif                                  
#endif                               

#if !defined(MLK_CONFIG_NO_ENCAPS_API)
  
                                                                
  
                                                                        
                                                    
                                                                          
  
                                                     
                                                                 
                                                                           
                                                    
                                                                
                                                                          
                                                             
                                                                           
                                                         
  
                                         
                                                                            
                                                           
                                                                          
                                                                
  
MLK_API_QUALIFIER
MLK_API_MUST_CHECK_RETURN_VALUE
int MLK_API_NAMESPACE(enc_derand)(
    uint8_t ct[MLKEM_CIPHERTEXTBYTES(MLK_CONFIG_PARAMETER_SET)],
    uint8_t ss[MLKEM_BYTES],
    const uint8_t pk[MLKEM_PUBLICKEYBYTES(MLK_CONFIG_PARAMETER_SET)],
    const uint8_t coins[MLKEM_SYMBYTES]
#ifdef MLK_CONFIG_CONTEXT_PARAMETER
    ,
    MLK_CONFIG_CONTEXT_PARAMETER_TYPE context
#endif
);

#if !defined(MLK_CONFIG_NO_RANDOMIZED_API)
  
                                                                
  
                                                                            
                                       
                                                                          
  
                                                     
                                                                 
                                                                           
                                                    
                                                                
                                                             
                                                                           
                                                         
  
                                         
                                                                            
                                                           
                                                                          
                                                                
                                                                 
  
MLK_API_QUALIFIER
MLK_API_MUST_CHECK_RETURN_VALUE
int MLK_API_NAMESPACE(enc)(
    uint8_t ct[MLKEM_CIPHERTEXTBYTES(MLK_CONFIG_PARAMETER_SET)],
    uint8_t ss[MLKEM_BYTES],
    const uint8_t pk[MLKEM_PUBLICKEYBYTES(MLK_CONFIG_PARAMETER_SET)]
#ifdef MLK_CONFIG_CONTEXT_PARAMETER
    ,
    MLK_CONFIG_CONTEXT_PARAMETER_TYPE context
#endif
);
#endif                                  
#endif                              

#if !defined(MLK_CONFIG_NO_DECAPS_API)
  
                                                                 
  
                                                                            
                                    
                                                                          
  
                                                                           
                                                    
                                                                 
                                                     
                                                                
                                                             
                                                                           
                                                         
  
                                         
                                                                         
                                                           
                                                                          
                                                                
  
MLK_API_QUALIFIER
MLK_API_MUST_CHECK_RETURN_VALUE
int MLK_API_NAMESPACE(dec)(
    uint8_t ss[MLKEM_BYTES],
    const uint8_t ct[MLKEM_CIPHERTEXTBYTES(MLK_CONFIG_PARAMETER_SET)],
    const uint8_t sk[MLKEM_SECRETKEYBYTES(MLK_CONFIG_PARAMETER_SET)]
#ifdef MLK_CONFIG_CONTEXT_PARAMETER
    ,
    MLK_CONFIG_CONTEXT_PARAMETER_TYPE context
#endif
);
#endif                              


  
                                                                    
                               
  
                                                              
  
                                                   
                                                               
                                                            
                                                                          
                                                        
  
                                         
                                                      
                                                                          
                                                                
  
#if !defined(MLK_CONFIG_NO_ENCAPS_API)
MLK_API_QUALIFIER
MLK_API_MUST_CHECK_RETURN_VALUE
int MLK_API_NAMESPACE(check_pk)(
    const uint8_t pk[MLKEM_PUBLICKEYBYTES(MLK_CONFIG_PARAMETER_SET)]
#ifdef MLK_CONFIG_CONTEXT_PARAMETER
    ,
    MLK_CONFIG_CONTEXT_PARAMETER_TYPE context
#endif
);
#endif                              

  
                                                                            
                                                         
  
                                                           
  
                                                    
                                                               
                                                            
                                                                          
                                                        
  
                                         
                                                              
                                                                          
                                                                
  
#if !defined(MLK_CONFIG_NO_DECAPS_API)
MLK_API_QUALIFIER
MLK_API_MUST_CHECK_RETURN_VALUE
int MLK_API_NAMESPACE(check_sk)(
    const uint8_t sk[MLKEM_SECRETKEYBYTES(MLK_CONFIG_PARAMETER_SET)]
#ifdef MLK_CONFIG_CONTEXT_PARAMETER
    ,
    MLK_CONFIG_CONTEXT_PARAMETER_TYPE context
#endif
);
#endif                              

#ifdef __cplusplus
}
#endif

#undef MLK_API_NAMESPACE_PREFIX

#endif                               


                                                                             

 
                                                                        
                                                                             
                                                                   
                                         
  
                                                                         
                                                                             
                                                                            
                                                                                
                         
  
                                                                      
                                                                    
  
                    
#define MLK_TOTAL_ALLOC_512_KEYPAIR_NO_PCT 5824
#define MLK_TOTAL_ALLOC_512_KEYPAIR_PCT 10048
#define MLK_TOTAL_ALLOC_512_ENCAPS 8384
#define MLK_TOTAL_ALLOC_512_DECAPS 9152
#define MLK_TOTAL_ALLOC_768_KEYPAIR_NO_PCT 10176
#define MLK_TOTAL_ALLOC_768_KEYPAIR_PCT 15552
#define MLK_TOTAL_ALLOC_768_ENCAPS 13248
#define MLK_TOTAL_ALLOC_768_DECAPS 14336
#define MLK_TOTAL_ALLOC_1024_KEYPAIR_NO_PCT 15552
#define MLK_TOTAL_ALLOC_1024_KEYPAIR_PCT 22400
#define MLK_TOTAL_ALLOC_1024_ENCAPS 19136
#define MLK_TOTAL_ALLOC_1024_DECAPS 20704
                   

 
                                                                   
  
#if defined(MLK_CONFIG_KEYGEN_PCT)
#define MLK_TOTAL_ALLOC_512_KEYPAIR MLK_TOTAL_ALLOC_512_KEYPAIR_PCT
#define MLK_TOTAL_ALLOC_768_KEYPAIR MLK_TOTAL_ALLOC_768_KEYPAIR_PCT
#define MLK_TOTAL_ALLOC_1024_KEYPAIR MLK_TOTAL_ALLOC_1024_KEYPAIR_PCT
#else
#define MLK_TOTAL_ALLOC_512_KEYPAIR MLK_TOTAL_ALLOC_512_KEYPAIR_NO_PCT
#define MLK_TOTAL_ALLOC_768_KEYPAIR MLK_TOTAL_ALLOC_768_KEYPAIR_NO_PCT
#define MLK_TOTAL_ALLOC_1024_KEYPAIR MLK_TOTAL_ALLOC_1024_KEYPAIR_NO_PCT
#endif

#define MLK_MAX3_(a, b, c) \
  ((a) > (b) ? ((a) > (c) ? (a) : (c)) : ((b) > (c) ? (b) : (c)))

 
                                                                            
                      
  
#define MLK_TOTAL_ALLOC_512                                          \
  MLK_MAX3_(MLK_TOTAL_ALLOC_512_KEYPAIR, MLK_TOTAL_ALLOC_512_ENCAPS, \
            MLK_TOTAL_ALLOC_512_DECAPS)
#define MLK_TOTAL_ALLOC_768                                          \
  MLK_MAX3_(MLK_TOTAL_ALLOC_768_KEYPAIR, MLK_TOTAL_ALLOC_768_ENCAPS, \
            MLK_TOTAL_ALLOC_768_DECAPS)
#define MLK_TOTAL_ALLOC_1024                                           \
  MLK_MAX3_(MLK_TOTAL_ALLOC_1024_KEYPAIR, MLK_TOTAL_ALLOC_1024_ENCAPS, \
            MLK_TOTAL_ALLOC_1024_DECAPS)

#endif           

                                                
 
                                                 
                                                    
  

            
             
  
                   
                                                                        
                       
                                                   
                                                                                                       
  
              
                                                             
                                                   
                                              
  
                      
                                        
                                                   
                                                                                         
  

 
                                                            
                                           
                                      
  

 
                                              
  
                                                                             
                        
                                  
                                        
  


#ifndef MLD_CONFIG_H
#define MLD_CONFIG_H

  
                           
  
                                         
                                                         
                                                         
                                                         
  
                                                            
                                                              
                                                           
                               
  
                                     
  
#ifndef MLD_CONFIG_PARAMETER_SET
#define MLD_CONFIG_PARAMETER_SET \
  44                                                 
#endif

  
                  
  
                                                             
                                                                 
  
                                                                  
                                                       
                                              
  
                                                  
                                                             
                                                     
                       
  
                                                              
                                                   

  
                              
  
                                                             
  
                                                       
                                                              
  
                                     
  
#define MLD_CONFIG_NAMESPACE_PREFIX mldsa

  
                              
  
                                                                  
                           
  
                                                            
  
                                                             
                                                                
                                                              
                                                            
                                                             
  
                                                
  
                                     
  
                                       

  
                                    
  
                                                      
                                                          
              
  
                                                            
                                                             
                                                          
                                                         
  
                                             

  
                            
  
                                                               
                                                               
                                        
                                                   
                   
  
                                     

  
                         
  
                                                         
                                                                 
                        
                                       
                               
                                                     
                                  
  
                                  

  
                           
  
                                                          
                                          
                                              
                                 
                            
                                                  
                                  
  
                                    

  
                           
  
                                            
                                        
                       
  
                                    

  
                               
  
                                                                
                                     
                                   
                                                              
                                                     
                             
                                          
  
                                                               
                                             
               
  
                                        

  
                            
  
                                                                   
                                                               
  
                                                          
                      
  
                                     

  
                        
  
                                                   
                                                                 
                                               
  
                                                         
                                     
                                              
              
  
                                                               
                  
  
                                                                
                                                                 
                                     
  
                                 

  
                               
  
                                                                        
                                                                       
                                         
  
                                                                      
            
  
                                              
  
                                                   
                                                                          
                                                                         
                                                                            
                                                                             
                                         
  
                                                                           
                                                    
  
                                                                   
                                                           
                                                                             
                        
  
                                        

  
                                    
  
                                                                
                                                                          
                                                                           
                     
  
                                                                             
                                                                   
  
                                                   

  
                        
  
                                                                    
  
                                                                            
                  
  
                                                                            
                                    
  
  
                                 
 
  
                                   
  
                                                                  
                               
  
  

   
                                    
  
                                                              
                                                     
  
                                                           
                                                                 
                            
  
                                                 
                                                                   
                                                                      
  
                                                             
                                                                
                                                              
                                                            
                                                             
  
                                                
  
                                     
  
                                             

  
                                  
  
                                                              
                                                     
  
                                                               
                                 
  
                                                             
                                                                
                                                              
                                                            
                                                             
  
                                                
  
                                     
  
                                           

  
                                           
  
                                                          
                                                              
                                                                 
                                                            
                               
  
                                                       
  
                                     
  
                                                    

  
                                      
  
                                                                 
  
                                                               
                                                
  
                                                       
  
                                                              
                                                                
                                                          
                                                                  
        
  
                                     
  
#if !defined(MLD_CONFIG_USE_NATIVE_BACKEND_ARITH)
                                               
#endif

  
                                
  
                                 
  
                                                               
              
  
                                                                  
                                                                
                                              
  
                                
  
#if defined(MLD_CONFIG_USE_NATIVE_BACKEND_ARITH) && \
    !defined(MLD_CONFIG_ARITH_BACKEND_FILE)
#define MLD_CONFIG_ARITH_BACKEND_FILE "native/meta.h"
#endif

  
                                        
  
                                                              
  
                                                                  
                                                
  
                                                       
  
                                                           
                                                                  
                                                          
                                                                  
        
  
                                     
  
#if !defined(MLD_CONFIG_USE_NATIVE_BACKEND_FIPS202)
                                                 
#endif

  
                                  
  
                               
  
                                                               
                                                                 
                                              
  
                                
  
#if defined(MLD_CONFIG_USE_NATIVE_BACKEND_FIPS202) && \
    !defined(MLD_CONFIG_FIPS202_BACKEND_FILE)
#define MLD_CONFIG_FIPS202_BACKEND_FILE "fips202/native/auto.h"
#endif

  
                                   
  
                                    
  
                                                        
                                                          
                     
  
                                                       
                                                            
                                 
  
                                                          

  
                                     
  
                                       
  
                                                        
                                                          
                     
  
                                                       
                                                              
                                 
  
                                                            

  
                            
  
                                                                      
                                                                         
                                                                              
                                                                               
                                   
  
                                                                             
                                                                        
           
  
                                                                       
                                                     
  
                                                                    
                                                                           
                                                                       
                                                                  
                   
  
           
                                                                             
                                                                             
                                                                          
                                                                          
                                                                          
                                                                       
                                                                           
                                                                          
                                                                                
                                               
  
                                   
                              
                      
                                                            
    
                                  
    
         
 

  
                                
  
                                                     
                                                               
                
  
                                                             
                                                
  
                                                              
                                                                  
                
  
                                       
                              
                      
                                                                  
    
                                  
                
    
         
 

  
                                    
  
                                                                
                                                                
                                                       
                                                               
                                                          
                                                               
                      
  
                                                               
                                                                   
  
                                                           
                                                               
  
                                                            
                                                         
  
                                                         
                                                                 
                                            
  
                                           
                              
                                                                  
    
                                  
    
         
 

  
                               
  
                                                    
                                                             
                                     
  
                                                                 
                                                            
                    
  
                                  
                                     
                                         
                                           
  
                                 
                                               
                                      
                                       
  
                                                                  
                                                                          
                                                                    
                                       
  
                                                                  
                                                               
                                                             
  
                                                         
                                                           
                                                           
                                                         
  
                                      
                              
                      
                                                                   
                                                                   
                                                               
                                           
         
 

  
                           
  
                                                         
                                                             
                           
  
                                                             
                                            
                                                          
  
                                  
                              
                      
                                                                            
    
                                  
    
         
 

  
                           
  
                                                         
                                                            
                           
  
                                                             
                                            
                                             
  
                                  
                              
                      
                                                               
    
                                  
    
         
 

  
                                    
  
                                                       
                                                                  
  
                                                             
                                                    
  
#define MLD_CONFIG_INTERNAL_API_QUALIFIER static

  
                                
  
                                                               
                                                         
                                                                 
                                                               
                                               
  
                                         

  
                    
  
                                                            
                                         
  
                                                                   
                                                                   
                                   
  
                                                                 
                                                               
                                                   
                                                             
            
  
                                                                   
                                                              
                                
  
                             

  
                                  
  
                                                            
                                                            
  
                                                                  
                  
                                                                   
                                   
  
                                           

  
                                      
  
                                                         
                                                          
                                                
  
                                                                  
  
                                             
                              
                                            
    
                                                                   
    
         
 

  
                                  
  
                                                             
                                                         
  
                                                        
                                                             
                                                       
                                                            
  
                                                            
                                                              
                                                         
  
                                                           
                                                         
  
                                                           
                              
  
                                               

  
                                 
  
                                                             
                                                             
                                     
  
                                                            
                                                           
                     
  
                                                           
                                                             
                                                        
                 
  
                                                     
                                                           
                                     
  
                                          

  
                                                                  
  
                                                                               
                                                                           
                                                                       
                                                                           
                                                                  
                                                                          
  
                                                                      
                                                                           
  
                                                                               
                                                                               
                                                                          
                                                                          
                                                                              
                                                                              
                   
  
                                                                               
                                                                               
                                                                              
                                                                                
                                                                               
                                                                                
               
  
                                                                             
                                                                            
                                                                             
                                                                                
                                                             
  
                                                                       
                                                                               
                                          
  
                                                                            
                                                                 
  
                                                                                
                                  
  
                                                                                
                                     
  
                                                                      
  
                                     
                                       
                                      
                              
                      
                                                        
    
                                                
    
                                                                
    
                                                                       
                
    
                                                                
    
                                                                         
    
         
 

                                                                             

                   
  
                                                                  
                                                                       
  
                                 
  
                                    
  
                                   
  

#if defined(MLD_CONFIG_MULTILEVEL_BUILD)
                                                                         
                                                        
#define MLD_DEFAULT_NAMESPACE_PREFIX PQCP_MLDSA_NATIVE_MLDSA
#elif MLD_CONFIG_PARAMETER_SET == 44
#define MLD_DEFAULT_NAMESPACE_PREFIX PQCP_MLDSA_NATIVE_MLDSA44
#elif MLD_CONFIG_PARAMETER_SET == 65
#define MLD_DEFAULT_NAMESPACE_PREFIX PQCP_MLDSA_NATIVE_MLDSA65
#elif MLD_CONFIG_PARAMETER_SET == 87
#define MLD_DEFAULT_NAMESPACE_PREFIX PQCP_MLDSA_NATIVE_MLDSA87
#endif

#endif                  

                                         
 
                                                 
                                                    
  

            
             
  
              
                                                             
                                                   
                                              
  

#ifndef MLD_H
#define MLD_H

 
                              
  
                                                                        
  
                                                          
                                                                               
  
                    
  
                                                                              
                                                             
                                                                              
               
  
                       
  
                                                                            
                                                                             
                                                                            
                                                                          
                                      
  
                                                     
                                                                             
                                                                            
  

                                                                              

                                                      
                                                                              
                    
#define MLDSA44_SECRETKEYBYTES 2560
#define MLDSA44_PUBLICKEYBYTES 1312
#define MLDSA44_BYTES 2420

#define MLDSA65_SECRETKEYBYTES 4032
#define MLDSA65_PUBLICKEYBYTES 1952
#define MLDSA65_BYTES 3309

#define MLDSA87_SECRETKEYBYTES 4896
#define MLDSA87_PUBLICKEYBYTES 2592
#define MLDSA87_BYTES 4627
                   

                                                            
#define MLDSA_SEEDBYTES 32
#define MLDSA44_SEEDBYTES MLDSA_SEEDBYTES
#define MLDSA65_SEEDBYTES MLDSA_SEEDBYTES
#define MLDSA87_SEEDBYTES MLDSA_SEEDBYTES

                                                   
#define MLDSA_CRHBYTES 64
#define MLDSA44_CRHBYTES MLDSA_CRHBYTES
#define MLDSA65_CRHBYTES MLDSA_CRHBYTES
#define MLDSA87_CRHBYTES MLDSA_CRHBYTES

                                         
  
                                                                      
                                                                            
                                                                               
                                                                              
                                              
#define MLDSA_TRBYTES 64
#define MLDSA44_TRBYTES MLDSA_TRBYTES
#define MLDSA65_TRBYTES MLDSA_TRBYTES
#define MLDSA87_TRBYTES MLDSA_TRBYTES

                                                               
#define MLDSA_RNDBYTES 32
#define MLDSA44_RNDBYTES MLDSA_RNDBYTES
#define MLDSA65_RNDBYTES MLDSA_RNDBYTES
#define MLDSA87_RNDBYTES MLDSA_RNDBYTES

                                                                  
#define MLDSA_SECRETKEYBYTES_(LVL) MLDSA##LVL##_SECRETKEYBYTES
#define MLDSA_PUBLICKEYBYTES_(LVL) MLDSA##LVL##_PUBLICKEYBYTES
#define MLDSA_BYTES_(LVL) MLDSA##LVL##_BYTES
#define MLDSA_SECRETKEYBYTES(LVL) MLDSA_SECRETKEYBYTES_(LVL)
#define MLDSA_PUBLICKEYBYTES(LVL) MLDSA_PUBLICKEYBYTES_(LVL)
#define MLDSA_BYTES(LVL) MLDSA_BYTES_(LVL)

                                                                              

                                                                        
                         
#define MLD_ERR_FAIL (-1)
                                                                            
                                                           
#define MLD_ERR_OUT_OF_MEMORY (-2)
                                                                  
                             
#define MLD_ERR_RNG_FAIL (-3)
                                              
                                                                       
                                                                      
                              
#define MLD_ERR_SIGN_ATTEMPTS_EXHAUSTED (-4)
                                                                           
                                                                            
                                                                         
                                                                          
#define MLD_ERR_SIGNING_PAUSED (-5)
                                                                         
                                                              
#define MLD_ERR_INVALID_SIGNATURE (-6)
                                                                         
                                          
#define MLD_ERR_INVALID_KEY (-7)
                                                          
                                                                           
                                           
#define MLD_ERR_PCT_FAIL (-8)
                                                                              
                                  
#define MLD_ERR_INVALID_ARG (-9)

                                                                              

                                                                 
#if defined(MLD_CONFIG_FILE)
#include MLD_CONFIG_FILE
#else
#endif

                                                  
#define MLD_PREHASH_NONE 0
#define MLD_PREHASH_SHA2_224 1
#define MLD_PREHASH_SHA2_256 2
#define MLD_PREHASH_SHA2_384 3
#define MLD_PREHASH_SHA2_512 4
#define MLD_PREHASH_SHA2_512_224 5
#define MLD_PREHASH_SHA2_512_256 6
#define MLD_PREHASH_SHA3_224 7
#define MLD_PREHASH_SHA3_256 8
#define MLD_PREHASH_SHA3_384 9
#define MLD_PREHASH_SHA3_512 10
#define MLD_PREHASH_SHAKE_128 11
#define MLD_PREHASH_SHAKE_256 12

                                                      
#define MLD_DOMAIN_SEPARATION_MAX_BYTES (2 + 255 + 11 + 64)

                                                                              

#if !defined(MLD_CONFIG_CONSTANTS_ONLY)

#define MLD_API_CONCAT_(x, y) x##y
#define MLD_API_CONCAT(x, y) MLD_API_CONCAT_(x, y)
#define MLD_API_CONCAT_UNDERSCORE(x, y) MLD_API_CONCAT(MLD_API_CONCAT(x, _), y)

                                                                          
                                                                   
#if defined(MLD_CONFIG_MULTILEVEL_BUILD)
#define MLD_API_NAMESPACE_PREFIX \
  MLD_API_CONCAT(MLD_CONFIG_NAMESPACE_PREFIX, MLD_CONFIG_PARAMETER_SET)
#else
#define MLD_API_NAMESPACE_PREFIX MLD_CONFIG_NAMESPACE_PREFIX
#endif

#define MLD_API_NAMESPACE(sym) \
  MLD_API_CONCAT_UNDERSCORE(MLD_API_NAMESPACE_PREFIX, sym)

#if defined(__GNUC__) || defined(__clang__)
#define MLD_API_MUST_CHECK_RETURN_VALUE __attribute__((warn_unused_result))
#else
#define MLD_API_MUST_CHECK_RETURN_VALUE
#endif

#if defined(MLD_CONFIG_EXTERNAL_API_QUALIFIER)
#define MLD_API_QUALIFIER MLD_CONFIG_EXTERNAL_API_QUALIFIER
#else
#define MLD_API_QUALIFIER
#endif

                                                                              

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

#if !defined(MLD_CONFIG_NO_KEYPAIR_API)
  
                                                  
  
                                                                          
                                      
  
                                                                           
                             
  
                                                                     
  
                                         
                                          
                                         
                                                             
                                                                           
                                                         
  
                                                   
                                                                           
                                                                     
                                                                          
                                                                          
                                                                             
                                                                            
                                                                               
                                                                               
                                                                              
                                                                
                                                                              
                                                               
                                                                            
                                                                            
                                                                               
                                                                
  
MLD_API_QUALIFIER
MLD_API_MUST_CHECK_RETURN_VALUE
int MLD_API_NAMESPACE(keypair_internal)(
    uint8_t pk[MLDSA_PUBLICKEYBYTES(MLD_CONFIG_PARAMETER_SET)],
    uint8_t sk[MLDSA_SECRETKEYBYTES(MLD_CONFIG_PARAMETER_SET)],
    const uint8_t seed[MLDSA_SEEDBYTES]
#ifdef MLD_CONFIG_CONTEXT_PARAMETER
    ,
    MLD_CONFIG_CONTEXT_PARAMETER_TYPE context
#endif
);

#if !defined(MLD_CONFIG_CORE_API_ONLY)
#if !defined(MLD_CONFIG_NO_RANDOMIZED_API)
  
                                      
  
                                                                          
                                      
  
                                                            
  
                                         
                                          
                                                             
                                                                           
                                                         
  
                                                   
                                                                           
                                                                     
                                                                          
                                                                           
                                                                               
                                                                               
                                                                              
                                                                
                                                                              
                                                               
                                                                            
                                                                            
                                                                               
                                                                
  
MLD_API_QUALIFIER
MLD_API_MUST_CHECK_RETURN_VALUE
int MLD_API_NAMESPACE(keypair)(
    uint8_t pk[MLDSA_PUBLICKEYBYTES(MLD_CONFIG_PARAMETER_SET)],
    uint8_t sk[MLDSA_SECRETKEYBYTES(MLD_CONFIG_PARAMETER_SET)]
#ifdef MLD_CONFIG_CONTEXT_PARAMETER
    ,
    MLD_CONFIG_CONTEXT_PARAMETER_TYPE context
#endif
);
#endif                                  
#endif                              
#endif                               

#if !defined(MLD_CONFIG_NO_SIGN_API)
  
                                                                    
  
                                                                          
  
                                                                   
  
                                                                 
                                                                
                                            
  
                                                                              
                                                                      
                                                               
                                                               
                                                                           
                                                                     
                                          
                                                                  
                                                                    
                                                               
                                          
                                      
                                                                     
                                                                             
                                              
                                                                   
                                                                  
                                                                
                                                                              
                                                            
  
                                                   
                                                                           
                                                                     
                                                                          
                                                                               
                                                                          
                                                      
                                                                              
                                                                               
  
MLD_API_QUALIFIER
MLD_API_MUST_CHECK_RETURN_VALUE
int MLD_API_NAMESPACE(signature_internal)(
    uint8_t sig[MLDSA_BYTES(MLD_CONFIG_PARAMETER_SET)], const uint8_t *m,
    size_t mlen, const uint8_t *pre, size_t prelen,
    const uint8_t rnd[MLDSA_RNDBYTES],
    const uint8_t sk[MLDSA_SECRETKEYBYTES(MLD_CONFIG_PARAMETER_SET)],
    int externalmu
#ifdef MLD_CONFIG_CONTEXT_PARAMETER
    ,
    MLD_CONFIG_CONTEXT_PARAMETER_TYPE context
#endif
);

#if !defined(MLD_CONFIG_CORE_API_ONLY)
#if !defined(MLD_CONFIG_NO_RANDOMIZED_API)
  
                                                                        
                                                        
                               
  
                                                          
  
                                                                 
                                                                
                                            
  
                                                                           
                                                                   
                                                                      
                                 
                                         
                                                                             
                                                                  
                                                                  
                                                             
                                                                           
                                                         
  
                                                   
                                                                           
                                                                     
                                                                          
                                                                           
                                                                               
                                                                          
                                                      
                                                                              
                                                                
                                                                              
                                                                 
                                                                          
                                                 
  
MLD_API_QUALIFIER
MLD_API_MUST_CHECK_RETURN_VALUE
int MLD_API_NAMESPACE(signature)(
    uint8_t sig[MLDSA_BYTES(MLD_CONFIG_PARAMETER_SET)], const uint8_t *m,
    size_t mlen, const uint8_t *ctx, size_t ctxlen,
    const uint8_t sk[MLDSA_SECRETKEYBYTES(MLD_CONFIG_PARAMETER_SET)]
#ifdef MLD_CONFIG_CONTEXT_PARAMETER
    ,
    MLD_CONFIG_CONTEXT_PARAMETER_TYPE context
#endif
);

  
                                                                           
                                                                
                                                                       
                                                                         
                                                             
  
                                                                              
  
                                                                 
                                                                
                                            
  
                                                                           
                                                                   
                                                          
                                                                  
                                                             
                                                                           
                                                         
  
                                                   
                                                                           
                                                                     
                                                                          
                                                                           
                                                                               
                                                                          
                                                      
                                                                              
                                                                
                                                                              
                                                                 
  
MLD_API_QUALIFIER
MLD_API_MUST_CHECK_RETURN_VALUE
int MLD_API_NAMESPACE(signature_extmu)(
    uint8_t sig[MLDSA_BYTES(MLD_CONFIG_PARAMETER_SET)],
    const uint8_t mu[MLDSA_CRHBYTES],
    const uint8_t sk[MLDSA_SECRETKEYBYTES(MLD_CONFIG_PARAMETER_SET)]
#ifdef MLD_CONFIG_CONTEXT_PARAMETER
    ,
    MLD_CONFIG_CONTEXT_PARAMETER_TYPE context
#endif
);

#endif                                  
#endif                              
#endif                            

#if !defined(MLD_CONFIG_NO_VERIFY_API)
  
                                  
  
                                                                     
  
                                                      
                                                                     
                                                                           
                                                                    
                                          
                                                                    
                                         
                                                                              
                                                      
                                                                               
                                               
                                                                               
                                             
                                                                  
                                                                 
                                                               
                                                                             
                                                           
  
                                             
                                                                     
                                                               
                                                                    
                                                                   
  
MLD_API_QUALIFIER
MLD_API_MUST_CHECK_RETURN_VALUE
int MLD_API_NAMESPACE(verify_internal)(
    const uint8_t sig[MLDSA_BYTES(MLD_CONFIG_PARAMETER_SET)], const uint8_t *m,
    size_t mlen, const uint8_t *pre, size_t prelen,
    const uint8_t pk[MLDSA_PUBLICKEYBYTES(MLD_CONFIG_PARAMETER_SET)],
    int externalmu
#ifdef MLD_CONFIG_CONTEXT_PARAMETER
    ,
    MLD_CONFIG_CONTEXT_PARAMETER_TYPE context
#endif
);

#if !defined(MLD_CONFIG_CORE_API_ONLY)
  
                    
  
                                                            
  
                                                   
                                                                  
                                                                   
                                        
                                                                            
                                               
                                            
                                                            
                                                                          
                                                        
  
                                             
                                                                     
                                                               
                                                                    
                                                                   
                                                                           
  
MLD_API_QUALIFIER
MLD_API_MUST_CHECK_RETURN_VALUE
int MLD_API_NAMESPACE(verify)(
    const uint8_t sig[MLDSA_BYTES(MLD_CONFIG_PARAMETER_SET)], const uint8_t *m,
    size_t mlen, const uint8_t *ctx, size_t ctxlen,
    const uint8_t pk[MLDSA_PUBLICKEYBYTES(MLD_CONFIG_PARAMETER_SET)]
#ifdef MLD_CONFIG_CONTEXT_PARAMETER
    ,
    MLD_CONFIG_CONTEXT_PARAMETER_TYPE context
#endif
);

  
                                                                          
                                                                
                                                                       
                                                                       
                             
  
                                                                                
  
                                                   
                                                                  
                                                         
                                            
                                                            
                                                                          
                                                        
  
                                             
                                                                     
                                                               
                                                                    
                                                                   
  
MLD_API_QUALIFIER
MLD_API_MUST_CHECK_RETURN_VALUE
int MLD_API_NAMESPACE(verify_extmu)(
    const uint8_t sig[MLDSA_BYTES(MLD_CONFIG_PARAMETER_SET)],
    const uint8_t mu[MLDSA_CRHBYTES],
    const uint8_t pk[MLDSA_PUBLICKEYBYTES(MLD_CONFIG_PARAMETER_SET)]
#ifdef MLD_CONFIG_CONTEXT_PARAMETER
    ,
    MLD_CONFIG_CONTEXT_PARAMETER_TYPE context
#endif
);

#endif                              
#endif                              

#if !defined(MLD_CONFIG_CORE_API_ONLY)
#if !defined(MLD_CONFIG_NO_SIGN_API)
  
                                             
  
                                                              
  
                                      
                                                                      
                                                                              
                                                                      
                                                                        
  
                                            
  
                                                                              
                                                
  
                                                                 
                                                                
                                            
  
                                                                           
                                                                   
                                                     
                                                                          
                                                                          
                                                                       
                                              
                                                                             
                                                
                                   
                                                                  
                                                                      
                                                             
                                                                           
                                                         
  
                                                   
                                                                           
                                                                     
                                                                          
                                                                               
                                                                          
                                                      
                                                                              
                                                                               
                                                                     
                                                                           
                                                                         
                                                                            
                                                                     
  
MLD_API_QUALIFIER
MLD_API_MUST_CHECK_RETURN_VALUE
int MLD_API_NAMESPACE(signature_pre_hash_internal)(
    uint8_t sig[MLDSA_BYTES(MLD_CONFIG_PARAMETER_SET)], const uint8_t *ph,
    size_t phlen, const uint8_t *ctx, size_t ctxlen,
    const uint8_t rnd[MLDSA_RNDBYTES],
    const uint8_t sk[MLDSA_SECRETKEYBYTES(MLD_CONFIG_PARAMETER_SET)],
    int hashalg
#ifdef MLD_CONFIG_CONTEXT_PARAMETER
    ,
    MLD_CONFIG_CONTEXT_PARAMETER_TYPE context
#endif
);
#endif                            

#if !defined(MLD_CONFIG_NO_VERIFY_API)
  
                                              
  
                                                                
  
                                      
                                                                      
                                                                              
                                                                      
                                                                        
  
                                            
  
                                                                              
                                             
  
                                                   
                                                                  
                                                    
                                                                         
                                                                         
                                                                      
                                             
                                                                            
                                               
                                            
                                                                     
                                                            
                                                                          
                                                        
  
                                             
                                                                     
                                                               
                                                                    
                                                                   
                                                               
                                                                           
                                                                       
                                                                            
                                               
  
MLD_API_QUALIFIER
MLD_API_MUST_CHECK_RETURN_VALUE
int MLD_API_NAMESPACE(verify_pre_hash_internal)(
    const uint8_t sig[MLDSA_BYTES(MLD_CONFIG_PARAMETER_SET)], const uint8_t *ph,
    size_t phlen, const uint8_t *ctx, size_t ctxlen,
    const uint8_t pk[MLDSA_PUBLICKEYBYTES(MLD_CONFIG_PARAMETER_SET)],
    int hashalg
#ifdef MLD_CONFIG_CONTEXT_PARAMETER
    ,
    MLD_CONFIG_CONTEXT_PARAMETER_TYPE context
#endif
);
#endif                              

#if !defined(MLD_CONFIG_NO_SIGN_API)
  
                                                                          
                                                        
  
                                                                             
                 
  
                                                                 
                                                                
                                            
  
                                                                           
                                                                   
                                                                         
                                         
                                         
                                                                             
                                                
                                   
                                                                  
                                                             
                                                                           
                                                         
  
                                                   
                                                                           
                                                                     
                                                                          
                                                                               
                                                                          
                                                      
                                                                              
                                                                               
                                                                          
                                                 
  
MLD_API_QUALIFIER
MLD_API_MUST_CHECK_RETURN_VALUE
int MLD_API_NAMESPACE(signature_pre_hash_shake256)(
    uint8_t sig[MLDSA_BYTES(MLD_CONFIG_PARAMETER_SET)], const uint8_t *m,
    size_t mlen, const uint8_t *ctx, size_t ctxlen,
    const uint8_t rnd[MLDSA_RNDBYTES],
    const uint8_t sk[MLDSA_SECRETKEYBYTES(MLD_CONFIG_PARAMETER_SET)]
#ifdef MLD_CONFIG_CONTEXT_PARAMETER
    ,
    MLD_CONFIG_CONTEXT_PARAMETER_TYPE context
#endif
);
#endif                            

#if !defined(MLD_CONFIG_NO_VERIFY_API)
  
                                                                         
                                                        
  
                                                                               
                 
  
                                                   
                                                                  
                                                                          
                                        
                                        
                                                                            
                                               
                                            
                                                            
                                                                          
                                                        
  
                                             
                                                                     
                                                               
                                                                    
                                                                   
                                                                           
  
MLD_API_QUALIFIER
MLD_API_MUST_CHECK_RETURN_VALUE
int MLD_API_NAMESPACE(verify_pre_hash_shake256)(
    const uint8_t sig[MLDSA_BYTES(MLD_CONFIG_PARAMETER_SET)], const uint8_t *m,
    size_t mlen, const uint8_t *ctx, size_t ctxlen,
    const uint8_t pk[MLDSA_PUBLICKEYBYTES(MLD_CONFIG_PARAMETER_SET)]
#ifdef MLD_CONFIG_CONTEXT_PARAMETER
    ,
    MLD_CONFIG_CONTEXT_PARAMETER_TYPE context
#endif
);
#endif                              
#endif                              

#if !defined(MLD_CONFIG_CORE_API_ONLY)
#if !defined(MLD_CONFIG_NO_SIGN_API) || !defined(MLD_CONFIG_NO_VERIFY_API)
  
                                                       
  
                                                 
                                            
  
                                                
                                                                    
  
                                                                 
  
                                                                 
                                                    
                                            
      
                                            
                                        
                   
      
                                                                     
                                                   
  
                                                              
                                                                      
                               
                                                                          
                                                                   
                                                                             
                                                
                                                                         
                                                                
  
                                                                   
                      
                                                   
                                                                            
                                          
  
MLD_API_QUALIFIER
MLD_API_MUST_CHECK_RETURN_VALUE
size_t MLD_API_NAMESPACE(prepare_domain_separation_prefix)(
    uint8_t prefix[MLD_DOMAIN_SEPARATION_MAX_BYTES], const uint8_t *ph,
    size_t phlen, const uint8_t *ctx, size_t ctxlen, int hashalg);
#endif                                                         

#if !defined(MLD_CONFIG_NO_KEYPAIR_API)
  
                                                                      
  
                                                                            
                                                                     
             
                                                                         
                                                                 
  
                                                                       
                                       
  
                                         
                                        
                                                             
                                                                           
                                                         
  
                                        
                                                                             
                                                                               
                                                              
  
MLD_API_QUALIFIER
MLD_API_MUST_CHECK_RETURN_VALUE
int MLD_API_NAMESPACE(pk_from_sk)(
    uint8_t pk[MLDSA_PUBLICKEYBYTES(MLD_CONFIG_PARAMETER_SET)],
    const uint8_t sk[MLDSA_SECRETKEYBYTES(MLD_CONFIG_PARAMETER_SET)]
#ifdef MLD_CONFIG_CONTEXT_PARAMETER
    ,
    MLD_CONFIG_CONTEXT_PARAMETER_TYPE context
#endif
);
#endif                               
#endif                              

#ifdef __cplusplus
}
#endif

#undef MLD_API_NAMESPACE_PREFIX

#endif                               

                                                                             

 
                                                                        
                                                                             
                                                                   
                                         
  
                                                                           
                                                                                
                                               
                                                                           
                                                
  
                                                                      
                                                                    
  
                    
#if !defined(MLD_CONFIG_REDUCE_RAM)
#define MLD_TOTAL_ALLOC_44_KEYPAIR_NO_PCT 22816
#define MLD_TOTAL_ALLOC_44_KEYPAIR_PCT 48224
#define MLD_TOTAL_ALLOC_44_PK_FROM_SK 25408
#define MLD_TOTAL_ALLOC_44_SIGN 44448
#define MLD_TOTAL_ALLOC_44_VERIFY 24448
#define MLD_TOTAL_ALLOC_65_KEYPAIR_NO_PCT 38176
#define MLD_TOTAL_ALLOC_65_KEYPAIR_PCT 73344
#define MLD_TOTAL_ALLOC_65_PK_FROM_SK 41600
#define MLD_TOTAL_ALLOC_65_SIGN 68032
#define MLD_TOTAL_ALLOC_65_VERIFY 39872
#define MLD_TOTAL_ALLOC_87_KEYPAIR_NO_PCT 66848
#define MLD_TOTAL_ALLOC_87_KEYPAIR_PCT 114464
#define MLD_TOTAL_ALLOC_87_PK_FROM_SK 71104
#define MLD_TOTAL_ALLOC_87_SIGN 107200
#define MLD_TOTAL_ALLOC_87_VERIFY 68800
#else                           
#define MLD_TOTAL_ALLOC_44_KEYPAIR_NO_PCT 7488
#define MLD_TOTAL_ALLOC_44_KEYPAIR_PCT 13568
#define MLD_TOTAL_ALLOC_44_PK_FROM_SK 10080
#define MLD_TOTAL_ALLOC_44_SIGN 9792
#define MLD_TOTAL_ALLOC_44_VERIFY 9120
#define MLD_TOTAL_ALLOC_65_KEYPAIR_NO_PCT 8512
#define MLD_TOTAL_ALLOC_65_KEYPAIR_PCT 17184
#define MLD_TOTAL_ALLOC_65_PK_FROM_SK 11936
#define MLD_TOTAL_ALLOC_65_SIGN 11872
#define MLD_TOTAL_ALLOC_65_VERIFY 10208
#define MLD_TOTAL_ALLOC_87_KEYPAIR_NO_PCT 10560
#define MLD_TOTAL_ALLOC_87_KEYPAIR_PCT 21440
#define MLD_TOTAL_ALLOC_87_PK_FROM_SK 14816
#define MLD_TOTAL_ALLOC_87_SIGN 14176
#define MLD_TOTAL_ALLOC_87_VERIFY 12512
#endif                          
                   

 
                                                                   
  
#if defined(MLD_CONFIG_KEYGEN_PCT)
#define MLD_TOTAL_ALLOC_44_KEYPAIR MLD_TOTAL_ALLOC_44_KEYPAIR_PCT
#define MLD_TOTAL_ALLOC_65_KEYPAIR MLD_TOTAL_ALLOC_65_KEYPAIR_PCT
#define MLD_TOTAL_ALLOC_87_KEYPAIR MLD_TOTAL_ALLOC_87_KEYPAIR_PCT
#else
#define MLD_TOTAL_ALLOC_44_KEYPAIR MLD_TOTAL_ALLOC_44_KEYPAIR_NO_PCT
#define MLD_TOTAL_ALLOC_65_KEYPAIR MLD_TOTAL_ALLOC_65_KEYPAIR_NO_PCT
#define MLD_TOTAL_ALLOC_87_KEYPAIR MLD_TOTAL_ALLOC_87_KEYPAIR_NO_PCT
#endif

#define MLD_MAX3_(a, b, c) \
  ((a) > (b) ? ((a) > (c) ? (a) : (c)) : ((b) > (c) ? (b) : (c)))
#define MLD_MAX4_(a, b, c, d) MLD_MAX3_((a), (b), MLD_MAX3_((c), (d), (d)))

 
                                                                             
                                                 
  
#define MLD_TOTAL_ALLOC_44                                             \
  MLD_MAX4_(MLD_TOTAL_ALLOC_44_KEYPAIR, MLD_TOTAL_ALLOC_44_PK_FROM_SK, \
            MLD_TOTAL_ALLOC_44_SIGN, MLD_TOTAL_ALLOC_44_VERIFY)
#define MLD_TOTAL_ALLOC_65                                             \
  MLD_MAX4_(MLD_TOTAL_ALLOC_65_KEYPAIR, MLD_TOTAL_ALLOC_65_PK_FROM_SK, \
            MLD_TOTAL_ALLOC_65_SIGN, MLD_TOTAL_ALLOC_65_VERIFY)
#define MLD_TOTAL_ALLOC_87                                             \
  MLD_MAX4_(MLD_TOTAL_ALLOC_87_KEYPAIR, MLD_TOTAL_ALLOC_87_PK_FROM_SK, \
            MLD_TOTAL_ALLOC_87_SIGN, MLD_TOTAL_ALLOC_87_VERIFY)

#endif           


                                     
 
                                                 
                                                    
  

#ifndef MLK_CBMC_H
#define MLK_CBMC_H
 
                                                 
  
 
                                                          
                                                                     
                                                                             
                                                                             
                                               
  
#ifndef CBMC

                    
#define __contract__(x)                                                                     
#define __loop__(x)                                                                     
                   

#else          


                    
#define __contract__(x) x                                                                     
#define __loop__(x) x                                                                     
                   

                                                          
#define assigns(...) __CPROVER_assigns(__VA_ARGS__)

                                                                   
#define requires(...) __CPROVER_requires(__VA_ARGS__)
#define ensures(...) __CPROVER_ensures(__VA_ARGS__)
                                                        
#define invariant(...) __CPROVER_loop_invariant(__VA_ARGS__)
#define decreases(...) __CPROVER_decreases(__VA_ARGS__)
                                                   
#define cassert(x) __CPROVER_assert(x, "cbmc assertion failed")
#define assume(...) __CPROVER_assume(__VA_ARGS__)

 
                                                
                                
  

 
                                                
                                                           
  
#define return_value (__CPROVER_return_value)

 
                          
                                                         
  
#define object_whole(...) __CPROVER_object_whole(__VA_ARGS__)
#define memory_slice(...) __CPROVER_object_upto(__VA_ARGS__)

 
                             
                                                                   
  
#define memory_no_alias(...) __CPROVER_is_fresh(__VA_ARGS__)
#define readable(...) __CPROVER_r_ok(__VA_ARGS__)
#define writeable(...) __CPROVER_w_ok(__VA_ARGS__)

                               
  
                                                                            
                                                                       
  
                                                                   
                                                                     
                                  
  
#define MLK_MAX_BUFFER_SIZE (SIZE_MAX >> 12)

 
                    
                                                                   
  
#define old(...) __CPROVER_old(__VA_ARGS__)
#define loop_entry(...) __CPROVER_loop_entry(__VA_ARGS__)

 
              
                                                                        
                                                             
  
                                                                   
                                                                    
                                                                      
                                                                      
                                          
  
                                                                  
                                                                     
                                                         
                                
                
  

 
                                                                   
  
                    
#define forall(qvar, qvar_lb, qvar_ub, predicate)                              \
  __CPROVER_forall                                                             \
  {                                                                            \
    uint32_t qvar;                                                             \
    ((uint32_t) (qvar_lb) <= (qvar) && (qvar) < (uint32_t) (qvar_ub)) ==> (predicate) \
  }

#define exists(qvar, qvar_lb, qvar_ub, predicate)                              \
  __CPROVER_exists                                                             \
  {                                                                            \
    uint32_t qvar;                                                             \
    ((uint32_t) (qvar_lb) <= (qvar) && (qvar) < (uint32_t) (qvar_ub)) && (predicate) \
  }
                   

 
                                                  
  

 
                                                                            
                                                      
           
                                                  
             
                                                              
                                                    
  

 
                                                                   
  
                    
#define CBMC_CONCAT_(left, right) left##right
#define CBMC_CONCAT(left, right) CBMC_CONCAT_(left, right)

#define array_bound_core(qvar, qvar_lb, qvar_ub, array_var,            \
                         value_lb, value_ub)                           \
  __CPROVER_forall                                                     \
  {                                                                    \
    uint32_t qvar;                                                     \
    ((uint32_t) (qvar_lb) <= (qvar) && (qvar) < (uint32_t) (qvar_ub)) ==> \
        (((int)(value_lb) <= ((array_var)[(qvar)])) &&                 \
         (((array_var)[(qvar)]) < (int)(value_ub)))                    \
  }

#define array_bound(array_var, qvar_lb, qvar_ub, value_lb, value_ub)    \
  array_bound_core(CBMC_CONCAT(_cbmc_idx, __COUNTER__), (qvar_lb),      \
      (qvar_ub), (array_var), (value_lb), (value_ub))

#define array_unchanged_core(qvar, qvar_lb, qvar_ub, array_var)        \
  __CPROVER_forall                                                     \
  {                                                                    \
    uint32_t qvar;                                                     \
    ((uint32_t) (qvar_lb) <= (qvar) && (qvar) < (uint32_t) (qvar_ub)) ==> \
    ((array_var)[(qvar)]) == (old(* (int16_t (*)[(qvar_ub)])(array_var)))[(qvar)] \
  }

#define array_unchanged(array_var, N) \
    array_unchanged_core(CBMC_CONCAT(_cbmc_idx, __COUNTER__), 0, (N), (array_var))

#define array_unchanged_u64_core(qvar, qvar_lb, qvar_ub, array_var)    \
  __CPROVER_forall                                                     \
  {                                                                    \
    uint32_t qvar;                                                     \
    ((uint32_t) (qvar_lb) <= (qvar) && (qvar) < (uint32_t) (qvar_ub)) ==> \
    ((array_var)[(qvar)]) == (old(* (uint64_t (*)[(qvar_ub)])(array_var)))[(qvar)] \
  }

#define array_unchanged_u64(array_var, N) \
    array_unchanged_u64_core(CBMC_CONCAT(_cbmc_idx, __COUNTER__), 0, (N), (array_var))

#define array_unchanged_u8_core(qvar, array_var, N)                     \
  forall(qvar, 0, (N),                                                  \
    ((array_var)[(qvar)]) == (old(* (uint8_t (*)[(N)])(array_var)))[(qvar)])

#define array_unchanged_u8(array_var, N) \
    array_unchanged_u8_core(CBMC_CONCAT(_cbmc_idx, __COUNTER__), (array_var), (N))

#define array_zeroized_u8_core(qvar, array_var, N) \
    forall(qvar, 0, (N), ((array_var)[(qvar)]) == 0)

#define array_zeroized_u8(array_var, N) \
    array_zeroized_u8_core(CBMC_CONCAT(_cbmc_idx, __COUNTER__), (array_var), (N))
                   

 
                                                                            
                                                                        
                                                                           
                                                        
  
                                                                           
                                                         
  
#define array_unchanged_or_zeroized_u8(array_var, N) \
  (array_unchanged_u8((array_var), (N)) || array_zeroized_u8((array_var), (N)))

                                                          
  
                                             
  
                                                                          
                      
  
#define array_abs_bound(arr, lb, ub, k) \
  array_bound((arr), (lb), (ub), -((int)(k)) + 1, (k))

#endif         

#endif                

                                     
 
                                                 
                                                    
  

#ifndef MLD_CBMC_H
#define MLD_CBMC_H

 
                                                 
  
 
                                                          
                                                                     
                                                                             
                                                                             
                                               
  
#ifndef CBMC

                    
#define __contract__(x)                                                                     
#define __loop__(x)                                                                     
                   
#define cassert(x)

#else          


                    
#define __contract__(x) x                                                                     
#define __loop__(x) x                                                                     
                   

                                                                           
#if defined(MLD_CONFIG_REDUCE_RAM)
#define MLD_IF_REDUCE_RAM(...) __VA_ARGS__
#define MLD_IF_NOT_REDUCE_RAM(...)
#else
#define MLD_IF_REDUCE_RAM(...)
#define MLD_IF_NOT_REDUCE_RAM(...) __VA_ARGS__
#endif

                                                          
#define assigns(...) __CPROVER_assigns(__VA_ARGS__)

                                                                   
#define requires(...) __CPROVER_requires(__VA_ARGS__)
#define ensures(...) __CPROVER_ensures(__VA_ARGS__)
                                                        
#define invariant(...) __CPROVER_loop_invariant(__VA_ARGS__)
#define decreases(...) __CPROVER_decreases(__VA_ARGS__)
                                                   
#define cassert(x) __CPROVER_assert(x, "cbmc assertion failed")
#define assume(...) __CPROVER_assume(__VA_ARGS__)

 
                                                
                                
  

 
                                                
                                                           
  
#define return_value (__CPROVER_return_value)

 
                          
                                                         
  
#define object_whole(...) __CPROVER_object_whole(__VA_ARGS__)
#define memory_slice(...) __CPROVER_object_upto(__VA_ARGS__)
#define same_object(...) __CPROVER_same_object(__VA_ARGS__)

 
                             
                                                                   
  
#define memory_no_alias(...) __CPROVER_is_fresh(__VA_ARGS__)
#define readable(...) __CPROVER_r_ok(__VA_ARGS__)
#define writeable(...) __CPROVER_w_ok(__VA_ARGS__)

                               
  
                                                                            
                                                                       
  
                                                                   
                                                                     
                                  
  
#define MLD_MAX_BUFFER_SIZE (SIZE_MAX >> 12)


 
                    
                                                                   
  
#define old(...) __CPROVER_old(__VA_ARGS__)
#define loop_entry(...) __CPROVER_loop_entry(__VA_ARGS__)

 
              
                                                                        
                                                             
  
                                                                     
                      
  
                                                                           
                                                                       
                                                                         
                                                                          
                                                              
  
                                                                   
                                                                    
                                                                      
                                                                      
                                          
  
                                                                  
                                                                     
                                                         
                                
                
  

 
                                                                   
  
                    
#define CBMC_FORALL(qvar, qvar_lb, qvar_ub, predicate)                         \
  __CPROVER_forall                                                             \
  {                                                                            \
    uint32_t qvar;                                                             \
    ((uint32_t) (qvar_lb) <= (qvar) && (qvar) < (uint32_t) (qvar_ub)) ==> (predicate) \
  }

#define CBMC_FORALL_BOUNDED(qvar, qvar_lb, qvar_ub, qvar_max, predicate)       \
  CBMC_FORALL(qvar, 0, qvar_max,                                               \
              ((uint32_t)(qvar_lb) <= (qvar) &&                                \
               (qvar) < (uint32_t)(qvar_ub)) ==> (predicate))

                                                                          
#define CBMC_FORALL_SELECT(_1, _2, _3, _4, _5, NAME, ...) NAME
#define forall(...)                                                        \
  CBMC_FORALL_SELECT(__VA_ARGS__, CBMC_FORALL_BOUNDED, CBMC_FORALL,           \
                     unused)(__VA_ARGS__)

#define exists(qvar, qvar_lb, qvar_ub, predicate)                              \
  __CPROVER_exists                                                             \
  {                                                                            \
    uint32_t qvar;                                                             \
    ((uint32_t) (qvar_lb) <= (qvar) && (qvar) < (uint32_t) (qvar_ub)) && (predicate) \
  }
                   

 
                                                  
  
 
                                                                   
  
                    
#define CBMC_CONCAT_(left, right) left##right
#define CBMC_CONCAT(left, right) CBMC_CONCAT_(left, right)

#define array_bound_core(qvar, qvar_lb, qvar_ub, array_var,            \
                         value_lb, value_ub)                           \
  __CPROVER_forall                                                     \
  {                                                                    \
    uint32_t qvar;                                                     \
    ((uint32_t) (qvar_lb) <= (qvar) && (qvar) < (uint32_t) (qvar_ub)) ==> \
        (((int)(value_lb) <= ((array_var)[(qvar)])) &&                 \
         (((array_var)[(qvar)]) < (int)(value_ub)))                    \
  }

#define array_bound_bounded_core(qvar, qvar_lb, qvar_ub, qvar_max,       \
                                 array_var, value_lb, value_ub)          \
  CBMC_FORALL(qvar, 0, qvar_max,                                         \
              ((uint32_t)(qvar_lb) <= (qvar) &&                          \
               (qvar) < (uint32_t)(qvar_ub)) ==>                         \
                  (((int)(value_lb) <= ((array_var)[(qvar)])) &&         \
                   (((array_var)[(qvar)]) < (int)(value_ub))))

 
                                                                   
                                                                         
                                  
  
#define CBMC_ARRAY_BOUND(array_var, qvar_lb, qvar_ub, value_lb, value_ub) \
  array_bound_core(CBMC_CONCAT(_cbmc_idx, __COUNTER__), (qvar_lb),        \
      (qvar_ub), (array_var), (value_lb), (value_ub))

#define CBMC_ARRAY_BOUND_BOUNDED(array_var, qvar_lb, qvar_ub, qvar_max,       \
                                 value_lb, value_ub)                          \
  array_bound_bounded_core(CBMC_CONCAT(_cbmc_idx, __COUNTER__), (qvar_lb),    \
      (qvar_ub), (qvar_max), (array_var), (value_lb), (value_ub))

#define CBMC_ARRAY_BOUND_SELECT(_1, _2, _3, _4, _5, _6, NAME, ...) NAME
#define array_bound(...)                                                       \
  CBMC_ARRAY_BOUND_SELECT(__VA_ARGS__, CBMC_ARRAY_BOUND_BOUNDED,               \
                          CBMC_ARRAY_BOUND, unused)(__VA_ARGS__)

#define array_unchanged_core(qvar, qvar_lb, qvar_ub, array_var)                   \
  __CPROVER_forall                                                                \
  {                                                                               \
    uint32_t qvar;                                                                \
    ((uint32_t) (qvar_lb) <= (qvar) && (qvar) < (uint32_t) (qvar_ub)) ==>         \
    ((array_var)[(qvar)]) == (old(* (int32_t (*)[(qvar_ub)])(array_var)))[(qvar)] \
  }

#define array_unchanged(array_var, N) \
    array_unchanged_core(CBMC_CONCAT(_cbmc_idx, __COUNTER__), 0, (N), (array_var))

#define array_unchanged_u64_core(qvar, qvar_lb, qvar_ub, array_var)                \
  __CPROVER_forall                                                                 \
  {                                                                                \
    uint32_t qvar;                                                                 \
    ((uint32_t) (qvar_lb) <= (qvar) && (qvar) < (uint32_t) (qvar_ub)) ==>          \
    ((array_var)[(qvar)]) == (old(* (uint64_t (*)[(qvar_ub)])(array_var)))[(qvar)] \
  }

#define array_unchanged_u64(array_var, N) \
    array_unchanged_u64_core(CBMC_CONCAT(_cbmc_idx, __COUNTER__), 0, (N), (array_var))

#define array_unchanged_u8_core(qvar, qvar_lb, qvar_ub, array_var)                \
  __CPROVER_forall                                                                \
  {                                                                               \
    uint32_t qvar;                                                                \
    ((uint32_t) (qvar_lb) <= (qvar) && (qvar) < (uint32_t) (qvar_ub)) ==>         \
    ((array_var)[(qvar)]) == (old(* (uint8_t (*)[(qvar_ub)])(array_var)))[(qvar)] \
  }

#define array_unchanged_u8(array_var, N) \
    array_unchanged_u8_core(CBMC_CONCAT(_cbmc_idx, __COUNTER__), 0, (N), (array_var))

#define array_zeroized_u8_core(qvar, qvar_lb, qvar_ub, array_var)              \
  __CPROVER_forall                                                            \
  {                                                                           \
    uint32_t qvar;                                                            \
    ((uint32_t) (qvar_lb) <= (qvar) && (qvar) < (uint32_t) (qvar_ub)) ==>     \
    ((array_var)[(qvar)]) == 0                                                \
  }

#define array_zeroized_u8(array_var, N) \
    array_zeroized_u8_core(CBMC_CONCAT(_cbmc_idx, __COUNTER__), 0, (N), (array_var))
                   

 
                                                                            
                                                                        
                                                                           
                                                        
  
                                                                           
                                                         
  
#define array_unchanged_or_zeroized_u8(array_var, N) \
  (array_unchanged_u8((array_var), (N)) || array_zeroized_u8((array_var), (N)))

                                                          
  
                                             
  
                                                                          
                      
  
#define CBMC_ARRAY_ABS_BOUND(arr, lb, ub, k) \
  array_bound((arr), (lb), (ub), -((int)(k)) + 1, (k))

#define CBMC_ARRAY_ABS_BOUND_BOUNDED(arr, lb, ub, max, k) \
  array_bound((arr), (lb), (ub), (max), -((int)(k)) + 1, (k))

                                                                    
#define array_abs_bound(...)                                    \
  CBMC_FORALL_SELECT(__VA_ARGS__, CBMC_ARRAY_ABS_BOUND_BOUNDED, \
                     CBMC_ARRAY_ABS_BOUND, unused)(__VA_ARGS__)

#endif         

#endif                

#ifdef __cplusplus
}
#endif

#endif
