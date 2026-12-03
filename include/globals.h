#ifndef GLOBALS_H
#define GLOBALS_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

// Общий глобальный массив
extern const char LETTERS[];
extern const char LETTERS2[];
extern const char LETTERS3[];


// функция для вывода с цыклом из c_halp.c
extern char* cout();

// Прототипы функций из CSR.c
void CSR_encrypt(char *msg);
void CSR_decrypt(char *msg);
void CSR_dec_math(char *msg);
void CSR_enc_math(char *msg);

// Прототипы функций из CSK.c
void encrypt_caesar_keyword(char *msg);
void decrypt_caesar_keyword(char *msg);

// Прототипы функций из VGN.c
void VGN_encript(char *msg);
void VGN_decript(char *msg);
void VGN_enc_seed(char *msg);

// Прототипы функций из DFH.c
long long DIFFI_HELLMAN();
void DIFFI_HELLMAN_xor();

// Прототип функции из DFHC.c
long long DH_ELP_CURV();

// RC2 (RC2.c)
// Строка hex -> байты. Возвращает число байт или -1 при ошибке.
int hex_to_bytes(const char *hex_str, uint8_t *out_buf, size_t out_max_len);
// Шифрование строки (ECB, PKCS#7). Возвращает длину шифртекста (кратна 8) или -1.
int RC2_encrypt(const char *msg, long long key, uint8_t *out, size_t out_max);
// Расшифровка. Возвращает длину текста или -1 (неверный ключ / битые данные).
int RC2_decrypt(const uint8_t *in, size_t len, long long key, char *out, size_t out_max);

int rc2_encrypt_cmd(const char *text);
int rc2_decrypt_cmd(const char *prog, const char *key_str, const char *hex_str);


/* Общие таблицы и константы лабораторной работы 03                          */


// Таблица замен ГОСТ 28147-89 (id-tc26-gost-28147-param-Z), определяется в gost.c
extern const uint8_t gost_sbox[8][16];
extern const uint32_t GOST_C1;
extern const uint32_t GOST_C2;

// Ключи по умолчанию (тестовые векторы)
extern const uint8_t idea_default_key[16];
extern const uint8_t gost_default_key[32];
extern const uint8_t kuznyechik_default_key[32];

// S-блок «Кузнечика», определяется в kuznyechik.c
extern const uint8_t kuznyechik_sbox[256];

void print_hex(const uint8_t *buf, size_t len);
void print_hex_lower(const uint8_t *buf, size_t len);


/* Общие вспомогательные функции (gost.c)                                    */


// PKCS#7: дополнить буфер до размера, кратного block. Возвращает новую длину.
size_t pkcs7_pad(uint8_t *buf, size_t len, size_t block, size_t max_len);
// Имя из методички для функции дополнения блока.
size_t padding(uint8_t *buf, size_t len, size_t block, size_t max_len);
// Снять PKCS#7. Возвращает длину текста или -1 при ошибке.
int pkcs7_unpad(uint8_t *buf, size_t len, size_t block);


/* IDEA (idea.c)                                                             */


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


/* ГОСТ 28147-89 / «Магма» (gost.c)                                          */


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


/* «Кузнечик» ГОСТ Р 34.12-2015 (kuznyechik.c)                               */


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


/* Лавинный эффект (avalanche.c)                                             */


void avalanche_test(void);


/* Лабораторная работа 04 (lab4.c)                                           */


int lab4_main(int argc, char *argv[]);


/* ========================================================================== */
/* Заголовки алгоритмов, перенесённые сюда из отдельных .h-файлов.          */
/* ========================================================================== */

/* ---- include/cbmc.h ---- */
/*
 * Copyright (c) The mlkem-native project authors
 * Copyright (c) The slhdsa-c project authors
 * SPDX-License-Identifier: Apache-2.0 OR ISC OR MIT
 */

#ifndef SLH_CBMC_H
#define SLH_CBMC_H
/***************************************************
 * Basic replacements for __CPROVER_XXX contracts
 ***************************************************/

#ifndef CBMC

#define __contract__(x)
#define __loop__(x)

#else /* !CBMC */

#define __contract__(x) x
#define __loop__(x) x

/* https://diffblue.github.io/cbmc/contracts-assigns.html */
#define assigns(...) __CPROVER_assigns(__VA_ARGS__)

/* https://diffblue.github.io/cbmc/contracts-requires-ensures.html */
#define requires(...) __CPROVER_requires(__VA_ARGS__)
#define ensures(...) __CPROVER_ensures(__VA_ARGS__)
/* https://diffblue.github.io/cbmc/contracts-loops.html */
#define invariant(...) __CPROVER_loop_invariant(__VA_ARGS__)
#define decreases(...) __CPROVER_decreases(__VA_ARGS__)
/* cassert to avoid confusion with in-built assert */
#define cassert(x) __CPROVER_assert(x, "cbmc assertion failed")
#define assume(...) __CPROVER_assume(__VA_ARGS__)

/***************************************************
 * Macros for "expression" forms that may appear
 * _inside_ top-level contracts.
 ***************************************************/

/*
 * function return value - useful inside ensures
 * https://diffblue.github.io/cbmc/contracts-functions.html
 */
#define return_value (__CPROVER_return_value)

/*
 * assigns l-value targets
 * https://diffblue.github.io/cbmc/contracts-assigns.html
 */
#define object_whole(...) __CPROVER_object_whole(__VA_ARGS__)
#define memory_slice(...) __CPROVER_object_upto(__VA_ARGS__)
#define same_object(...) __CPROVER_same_object(__VA_ARGS__)

/*
 * Pointer-related predicates
 * https://diffblue.github.io/cbmc/contracts-memory-predicates.html
 */
#define memory_no_alias(...) __CPROVER_is_fresh(__VA_ARGS__)
#define readable(...) __CPROVER_r_ok(__VA_ARGS__)
#define writeable(...) __CPROVER_w_ok(__VA_ARGS__)

/*
 * History variables
 * https://diffblue.github.io/cbmc/contracts-history-variables.html
 */
#define old(...) __CPROVER_old(__VA_ARGS__)
#define loop_entry(...) __CPROVER_loop_entry(__VA_ARGS__)

/*
 * Quantifiers
 * Note that the range on qvar is _exclusive_ between qvar_lb .. qvar_ub
 * https://diffblue.github.io/cbmc/contracts-quantifiers.html
 */

/*
 * Prevent clang-format from corrupting CBMC's special ==> operator
 */
/* clang-format off */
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
/* clang-format on */

/***************************************************
 * Convenience macros for common contract patterns
 ***************************************************/

/*
 * Boolean-value predidate that asserts that "all values of array_var are in
 * range value_lb (inclusive) .. value_ub (exclusive)"
 * Example:
 *  array_bound(a->coeffs, 0, SLHEM_N, 0, SLHEM_Q)
 * expands to
 *  __CPROVER_forall { int k; (0 <= k && k <= SLHEM_N-1) ==> (
 *  0 <= a->coeffs[k]) && a->coeffs[k] < SLHEM_Q)) }
 */

/*
 * Prevent clang-format from corrupting CBMC's special ==> operator
 */
/* clang-format off */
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
/* clang-format on */

/* Wrapper around array_bound operating on absolute values.
 *
 * The absolute value bound `k` is exclusive.
 *
 * Note that since the lower bound in array_bound is inclusive, we have to
 * raise it by 1 here.
 */
#define array_abs_bound(arr, lb, ub, k) \
  array_bound((arr), (lb), (ub), -((int)(k)) + 1, (k))

#define VALID_SLH_VAR_T(var) \
  (memory_no_alias(var, sizeof(slh_var_t)) && memory_no_alias(var->prm, sizeof(slh_param_t)) && \
   memory_no_alias(var->adrs, sizeof(adrs_t)))

#endif /* CBMC */

#endif /* !SLH_CBMC_H */

/* ---- include/slh_sys.h ---- */
/*
 * Copyright (c) The mlkem-native project authors
 * Copyright (c) The slhdsa-c project authors
 * SPDX-License-Identifier: Apache-2.0 OR ISC OR MIT
 */

#ifndef SLH_SYS_H
#define SLH_SYS_H

/* Try to find endianness, if not forced through CFLAGS already */
#if !defined(SLH_SYS_LITTLE_ENDIAN) && !defined(SLH_SYS_BIG_ENDIAN)
#if defined(__BYTE_ORDER__)
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
#define SLH_SYS_LITTLE_ENDIAN
#elif __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#define SLH_SYS_BIG_ENDIAN
#else
#error "__BYTE_ORDER__ defined, but don't recognize value."
#endif
#endif /* __BYTE_ORDER__ */

/* MSVC does not define __BYTE_ORDER__. However, MSVC only supports
 * little endian x86, x86_64, and AArch64. It is, hence, safe to assume
 * little endian. */
#if defined(_MSC_VER) && (defined(_M_X64) || defined(_M_AMD64) || \
                          defined(_M_IX86) || defined(_M_ARM64))
#define SLH_SYS_LITTLE_ENDIAN
#endif

#endif /* !SLH_SYS_LITTLE_ENDIAN && !SLH_SYS_BIG_ENDIAN */

/*
 * C90 does not have the inline compiler directive yet.
 * We don't use it in C90 builds.
 * However, in that case the compiler warns about some inline functions in
 * header files not being used in every compilation unit that includes that
 * header. To work around it we silence that warning in that case using
 * __attribute__((unused)).
 */

/* Do not use inline for C90 builds*/
#if !defined(SLH_INLINE)
#if !defined(inline)
#if defined(_MSC_VER)
#define SLH_INLINE __inline
/* Don't combine __inline and __forceinline */
#define SLH_ALWAYS_INLINE __forceinline
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L
#define SLH_INLINE inline
#define SLH_ALWAYS_INLINE SLH_INLINE __attribute__((always_inline))
#else
#define SLH_INLINE __attribute__((unused))
#define SLH_ALWAYS_INLINE SLH_INLINE
#endif

#else /* !inline */
#define SLH_INLINE inline
#define SLH_ALWAYS_INLINE SLH_INLINE __attribute__((always_inline))
#endif /* inline */
#endif /* !SLH_INLINE */

/*
 * Constant-time testing with valgrind: secret data is marked as undefined,
 * so that valgrind reports any branch or memory access depending on it.
 * Values that are public by design are declassified when they are computed.
 */
#if defined(SLH_CONFIG_CT_TESTING_ENABLED)
#include <valgrind/memcheck.h>
#define SLH_CT_TESTING_SECRET(ptr, len) \
  VALGRIND_MAKE_MEM_UNDEFINED((ptr), (len))
#define SLH_CT_TESTING_DECLASSIFY(ptr, len) \
  VALGRIND_MAKE_MEM_DEFINED((ptr), (len))
#else /* SLH_CONFIG_CT_TESTING_ENABLED */
#define SLH_CT_TESTING_SECRET(ptr, len) \
  do                                    \
  {                                     \
  } while (0)
#define SLH_CT_TESTING_DECLASSIFY(ptr, len) \
  do                                        \
  {                                         \
  } while (0)
#endif /* !SLH_CONFIG_CT_TESTING_ENABLED */

#endif /* SLH_SYS_H */

/* ---- include/plat_local.h ---- */
/*
 * Copyright (c) The slhdsa-c project authors
 * SPDX-License-Identifier: Apache-2.0 OR ISC OR MIT
 */

/* === Localization affecting all implementations can be inserted here. */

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

  /* === platform detection logic */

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
/* fallback for everything */
#define PLAT_XLEN 64
#define PLAT_ARCH_STR "PLAT_ARCH_GEN64"
#define PLAT_ARCH_GEN64
#endif

/* PLAT_XLEN signals that the rest of the macros are defined too */
#endif

/* === Assume-Assert checks */

/* No-op for production */
#ifndef __CPROVER__

#ifndef XDEBUG
#define XASSERT(x)
#define XASSUME(x)
#define XTMPVAR(x)

/* Runtime checks in debug build */
#else
#include <assert.h>
#define XASSERT(x) assert(x)
#define XASSUME(x) assert(x)
#define XTMPVAR(x) x
/* XDEBUG */
#endif

/* For CBMC (formal checks) */
#else
#include <assert.h>
#include <stdio.h>
#define XASSERT(x) assert(x)
#define XASSUME(x) __CPROVER_assume(x)
#define XTMPVAR(x) x
#define XPROOFS
#endif /* __CPROVER__ */

  /* revert if not big endian */

#if defined(SLH_SYS_LITTLE_ENDIAN)

  /* RISC-V: grev(x, 0x18) or rev8 */
  static SLH_INLINE uint32_t rev8_be32(uint32_t x)
  {
    return ((x & 0xFF000000) >> 24) | ((x & 0x00FF0000) >> 8) |
           ((x & 0x0000FF00) << 8) | ((x & 0x000000FF) << 24);
  }

  /* RISC-V: grev(x, 0x38) or rev8(x) */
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

/* Portable versions that do not depend on the endianness of the host:
 * read the bytes of the argument in memory order and assemble the
 * result in big-endian order. */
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

  /* rotate left */

  static SLH_INLINE uint32_t rol32(uint32_t x, uint32_t n)
  {
    return (x << n) | (x >> (32 - n));
  }

  static SLH_INLINE uint64_t rol64(uint64_t x, uint64_t n)
  {
    return (x << n) | (x >> (64 - n));
  }

  /* rotate right (RISC-V ROR or RORI) */

  static SLH_INLINE uint32_t ror32(uint32_t x, uint32_t n)
  {
    return (x >> n) | (x << (32 - n));
  }

  static SLH_INLINE uint64_t ror64(uint64_t x, uint64_t n)
  {
    return (x >> n) | (x << (64 - n));
  }

  /* and with negate (RISC-V ANDN) */

  static SLH_INLINE uint32_t andn32(uint32_t x, uint32_t y) { return x & ~y; }

  static SLH_INLINE uint64_t andn64(uint64_t x, uint64_t y) { return x & ~y; }

  /* little-endian loads and stores (unaligned) */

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

  /* big-endian loads and stores (unaligned) */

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

/* _PLAT_LOCAL_H_ */
#endif

/* ---- include/slh_param.h ---- */
/*
 * Copyright (c) The slhdsa-c project authors
 * SPDX-License-Identifier: Apache-2.0 OR ISC OR MIT
 */

/* === Internal parameter definition structure. */

#ifndef _SLH_PARAM_H_
#define _SLH_PARAM_H_


/* address */
typedef union
{
  uint8_t u8[32];
  uint32_t u32[8];
} adrs_t;

/* Parameter sets */

#ifndef _SLH_DSA_H_
typedef struct slh_param_s slh_param_t;
#endif
typedef struct slh_var_s slh_var_t;

/* used to indicate _internal mode */
#define SLH_CTX_SZ_NO_CONTEXT 0x100

struct slh_param_s
{
  const char *alg_id; /* Algorithm name */

  /* core parameters */
  uint32_t n;    /* Security level / hash size { 16,24,32 }. */
  uint32_t h;    /* Bits h used to select FORS key. */
  uint32_t d;    /* Number of hypertree layers d. */
  uint32_t hp;   /* Merkle tree height h' (XMSS). */
  uint32_t a;    /* String length t = 2**a (FORS). */
  uint32_t k;    /* Number of indices (FORS). */
  uint32_t lg_w; /* Number of bits in chain index (WOTS+) */
  uint32_t m;    /* Length in bytes of message digest. */

  /* hash function instantation */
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

/* _SLH_PARAM_H_ */
#endif

/* ---- include/sha2_api.h ---- */
/*
 * Copyright (c) The slhdsa-c project authors
 * SPDX-License-Identifier: Apache-2.0 OR ISC OR MIT
 */

/* === FIPS 180-4 (SHA-2) -- traditional "MD" type hash API interface. */

#ifndef _SHA2_API_H_
#define _SHA2_API_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stddef.h>
#include <stdint.h>

  /* === Single-call hash wrappers === */

  /* SHA2-224: Compute 28-byte hash to "md" from "m" which has "m_sz" bytes. */
  void sha2_224(uint8_t *md, const void *m, size_t m_sz);

  /* SHA2-256: Compute 32-byte hash to "md" from "m" which has "m_sz" bytes. */
  void sha2_256(uint8_t *md, const void *m, size_t m_sz);

  /* SHA2-384: Compute 48-byte hash to "md" from "m" which has "m_sz" bytes. */
  void sha2_384(uint8_t *md, const void *m, size_t m_sz);

  /* SHA2-512: Compute 64-byte hash to "md" from "m" which has "m_sz" bytes. */
  void sha2_512(uint8_t *md, const void *m, size_t m_sz);

  /* SHA2-512/224: Compute 64-byte hash to "md" from "m" which has "m_sz" */
  /* bytes. */
  void sha2_512_224(uint8_t *md, const void *m, size_t m_sz);

  /* SHA2-512/256: Compute 64-byte hash to "md" from "m" which has "m_sz" */
  /* bytes. */
  void sha2_512_256(uint8_t *md, const void *m, size_t m_sz);

  /* === incremental interface === */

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

  /* shaNNN_init(var): Initialize context for hashing. */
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

  /* shaNNN_update(var, m, m_sz): Include "m" of "m_sz" bytes in hash. */
  void sha2_256_update(sha2_256_t *sha, const uint8_t *m, size_t m_sz);
#define sha2_224_update(sha, m, m_sz) sha2_256_update(sha, m, m_sz)
  void sha2_512_update(sha2_512_t *sha, const uint8_t *m, size_t m_sz);
#define sha2_384_update(sha, m, m_sz) sha2_512_update(sha, m, m_sz)

  /* shaNNN_final(var, h): Finalize hash to "h", and clear the state. */
  void sha2_256_final_len(sha2_256_t *sha, uint8_t *h, size_t hlen);
#define sha2_256_final(sha, h) sha2_256_final_len(sha, h, 32)
#define sha2_224_final(sha, h) sha2_256_final_len(sha, h, 28)
  void sha2_512_final_len(sha2_512_t *sha, uint8_t *h, size_t hlen);
#define sha2_512_final(sha, h) sha2_512_final_len(sha, h, 64)
#define sha2_384_final(sha, h) sha2_512_final_len(sha, h, 48)

  /* final padding */
  void sha2_256_final_pad(sha2_256_t *sha);
  void sha2_512_final_pad(sha2_512_t *sha);

  /* copy state */
  void sha2_256_copy(sha2_256_t *dst, const sha2_256_t *src);
  void sha2_512_copy(sha2_512_t *dst, const sha2_512_t *src);

  /* compression functions */
  void sha2_256_compress(void *v);
  void sha2_512_compress(void *v);

#ifdef __cplusplus
}
#endif

#endif /* _SHA2_API_H_ */

/* ---- include/sha3_api.h ---- */
/*
 * Copyright (c) The slhdsa-c project authors
 * SPDX-License-Identifier: Apache-2.0 OR ISC OR MIT
 */

/* === FIPS 202: SHA-3 hash and SHAKE eXtensible Output Functions (XOF) */

#ifndef _SHA3_API_H_
#define _SHA3_API_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stddef.h>
#include <stdint.h>

  typedef struct
  { /* state context */
    union
    {
      uint8_t b[200]; /* 8-bit bytes */
      uint64_t d[25]; /* 64-bit words */
    } st;
    size_t pt, r_sz, md_sz;
  } sha3_var_t;

  /* compute a hash "md" of "md_sz" bytes from data in "in" */
  void sha3(uint8_t *md, size_t md_sz, const void *in, size_t in_sz);

  /* incremental interfece */
  void sha3_init(sha3_var_t *c,
                 size_t md_sz) /* md_sz = hash output in bytes */
  __contract__(
    requires(memory_no_alias(c, sizeof(sha3_var_t)))
    requires(md_sz <= 64)
    assigns(object_whole(c))
  );

  void sha3_update(sha3_var_t *c, const void *data, size_t data_sz);
  void sha3_final(sha3_var_t *c, uint8_t *md); /* digest goes to md */

/* SHAKE128 and SHAKE256 extensible-output functions */
#define shake128_init(c) sha3_init(c, 16)
#define shake256_init(c) sha3_init(c, 32)
#define shake_update sha3_update

  /* compute a hash "md" of "md_sz" bytes from data in "in" */
  void shake(uint8_t *md, size_t md_sz, const void *in, size_t in_sz,
             size_t r_sz);
#define shake128(md, md_sz, in, in_sz) shake(md, md_sz, in, in_sz, 16)
#define shake256(md, md_sz, in, in_sz) shake(md, md_sz, in, in_sz, 32)

  /* squeeze output (can call repeat) */
  void shake_out(sha3_var_t *c, uint8_t *out, size_t out_sz);

  /* core permutation */
  void keccak_f1600(uint64_t x[25]);

  /* byte access to the (native-endian) state */
  void keccak_f1600_xor_bytes(uint64_t *state, const uint8_t *data,
                              size_t offset, size_t length);
  void keccak_f1600_extract_bytes(const uint64_t *state, uint8_t *data,
                                  size_t offset, size_t length);

#ifdef __cplusplus
}
#endif

#endif /* _SHA3_API_H_ */

/* ---- include/slh_var.h ---- */
/*
 * Copyright (c) The slhdsa-c project authors
 * SPDX-License-Identifier: Apache-2.0 OR ISC OR MIT
 */

/* === Internal parameter definition structure. */

#ifndef _SLH_VAR_H_
#define _SLH_VAR_H_


/* some structural sizes */

#ifdef SLH_EXPERIMENTAL

/* a and hp adjusted to facilitate experimental parameter sets */
#define SLH_MAX_N 32
#define SLH_MAX_LEN (2 * SLH_MAX_N + 3)
#define SLH_MAX_K 35
#define SLH_MAX_HP 20
#define SLH_MAX_A 24
#define SLH_MAX_M 49

#else /* !SLH_EXPERIMENTAL */

/* maximum parameter sizes for FIPS 205 parameters */
#define SLH_MAX_N 32
#define SLH_MAX_LEN (2 * SLH_MAX_N + 3)
#define SLH_MAX_K 35
#define SLH_MAX_HP 9
#define SLH_MAX_A 14
#define SLH_MAX_M 49

#endif

/* context */
struct slh_var_s
{
  const slh_param_t *prm;
  uint8_t sk_seed[SLH_MAX_N];
  uint8_t sk_prf[SLH_MAX_N];
  uint8_t pk_seed[SLH_MAX_N];
  uint8_t pk_root[SLH_MAX_N];

  adrs_t *adrs;  /* regular pointer */
  adrs_t t_adrs; /* local ADRS buffer */

  /* precomputed values */
  sha2_256_t sha2_256_pk_seed;
  sha2_512_t sha2_512_pk_seed;
};

/* === Lower-level functions */

/* Core signing function (of a randomized digest) with initialized context. */
size_t slh_do_sign(slh_var_t *var, uint8_t *sig, const uint8_t *digest);

/* _SLH_VAR_H_ */
#endif

/* ---- include/slh_adrs.h ---- */
/*
 * Copyright (c) The slhdsa-c project authors
 * SPDX-License-Identifier: Apache-2.0 OR ISC OR MIT
 */

/* === Internal ADRS manipulation functions (FIPS 205 Section 4.3) */

#ifndef _SLH_ADRS_H_
#define _SLH_ADRS_H_

#include <string.h>

/* ADRS type constants */

#define ADRS_WOTS_HASH 0
#define ADRS_WOTS_PK 1
#define ADRS_TREE 2
#define ADRS_FORS_TREE 3
#define ADRS_FORS_ROOTS 4
#define ADRS_WOTS_PRF 5
#define ADRS_FORS_PRF 6

/* Algorithm 1: toInt(x, n) */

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

/* Algorithm 2: toByte(x, n) */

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

/* === Clear / initialize */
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

/* === Set layer address. */
static SLH_INLINE void adrs_set_layer_address(slh_var_t *var, uint32_t x)
{
  var->adrs->u32[0] = rev8_be32(x);
}

/* === Set tree addresss. */
static SLH_INLINE void adrs_set_tree_address(slh_var_t *var, uint64_t x)
{
  /* bytes a[4:8] of tree address are always zero */
  var->adrs->u32[2] = rev8_be32(x >> 32);
  var->adrs->u32[3] = rev8_be32(x & 0xFFFFFFFF);
}

/* === Set key pair Address. */
static SLH_INLINE void adrs_set_key_pair_address(slh_var_t *var, uint32_t x)
{
  var->adrs->u32[5] = rev8_be32(x);
}

/* === Get key pair Address. */
static SLH_INLINE uint32_t adrs_get_key_pair_address(const slh_var_t *var)
{
  return rev8_be32(var->adrs->u32[5]);
}

/* === Set FORS tree height. */
static SLH_INLINE void adrs_set_tree_height(slh_var_t *var, uint32_t x)
{
  var->adrs->u32[6] = rev8_be32(x);
}

/* === Set WOTS+ chain address. */
static SLH_INLINE void adrs_set_chain_address(slh_var_t *var, uint32_t x)
{
  var->adrs->u32[6] = rev8_be32(x);
}

/* === Set FORS tree index. */
static SLH_INLINE void adrs_set_tree_index(slh_var_t *var, uint32_t x)
{
  var->adrs->u32[7] = rev8_be32(x);
}

/* === Get FORS tree index. */
static SLH_INLINE uint32_t adrs_get_tree_index(const slh_var_t *var)
{
  return rev8_be32(var->adrs->u32[7]);
}

/* === Set WOTS+ hash address. */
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

/* === "Function ADRS.setTypeAndClear(Y) for addresses sets the type */
/* of the ADRS to Y and sets the final 12 bytes of the ADRS to zero." */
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

/* === Compressed 22-byte address ADRSc used with SHA-2. */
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

/* _SLH_ADRS_H_ */
#endif

/* ---- include/slh_dsa.h ---- */
/*
 * Copyright (c) The slhdsa-c project authors
 * SPDX-License-Identifier: Apache-2.0 OR ISC OR MIT
 */

/* === FIPS 205 Stateless Hash-Based Digital Signature Standard. */
/* API fo internal and "pure" variants. */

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

  /* === SLH-DSA parameter sets */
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

  /* === SLH_DSA API (_internal and _pure functions.) */
  /* see slh_prehash.h for HashSLH functions */

  /* Return standard identifier string for parameter set *prm, or NULL. */
  const char *slh_alg_id(const slh_param_t *prm);

  /* Return public (verification) key size in bytes for parameter set *prm. */
  size_t slh_pk_sz(const slh_param_t *prm);

  /* Return private (signing) key size in bytes for parameter set *prm. */
  size_t slh_sk_sz(const slh_param_t *prm);

  /* Return signature size in bytes for parameter set *prm. */
  size_t slh_sig_sz(const slh_param_t *prm);

  /* Generate an SLH-DSA key pair; needs an RBG (a "randombytes()" function) */
  /* that returns 0 on success. Returns 0 on success, and -1 if the RBG */
  /* fails, in which case *sk is zeroized. */
  int slh_keygen(uint8_t *sk, uint8_t *pk, int (*rbg)(uint8_t *x, size_t xlen),
                 const slh_param_t *prm);

  int slh_keygen_internal(uint8_t *sk, uint8_t *pk, const uint8_t *sk_seed,
                          const uint8_t *sk_prf, const uint8_t *pk_seed,
                          const slh_param_t *prm);

  /* Generate an SLH-DSA signature. */
  size_t slh_sign_internal(uint8_t *sig, const uint8_t *m, size_t m_sz,
                           const uint8_t *sk, const uint8_t *addrnd,
                           const slh_param_t *prm);

  size_t slh_sign(uint8_t *sig, const uint8_t *m, size_t m_sz,
                  const uint8_t *ctx, size_t ctx_sz, const uint8_t *sk,
                  const uint8_t *addrnd, const slh_param_t *prm);

  /* Verify an SLH-DSA signature. */
  /* return 0 on verification failure, 1 on success */
  int slh_verify_internal(const uint8_t *m, size_t m_sz, const uint8_t *sig,
                          size_t sig_sz, const uint8_t *pk,
                          const slh_param_t *prm);

  int slh_verify(const uint8_t *m, size_t m_sz, const uint8_t *sig,
                 size_t sig_sz, const uint8_t *ctx, size_t ctx_sz,
                 const uint8_t *pk, const slh_param_t *prm);

#ifdef __cplusplus
}
#endif

/* _SLH_DSA_H_ */
#endif

/* ---- include/slh_prehash.h ---- */
/*
 * Copyright (c) The slhdsa-c project authors
 * SPDX-License-Identifier: Apache-2.0 OR ISC OR MIT
 */

/* === FIPS 205 Stateless Hash-Based Digital Signature Standard. */
/* HashSLH functions */

#ifndef _SLH_PREHASH_H_
#define _SLH_PREHASH_H_

#ifdef __cplusplus
extern "C"
{
#endif


  /* === Generates a pre-hash SLH-DSA signature. */
  /* Algorithm 23: Algorithm 23 hash_slh_sign(M, ctx, PH, SK) */

  size_t hash_slh_sign(uint8_t *sig, const uint8_t *m, size_t m_sz,
                       const uint8_t *ctx, size_t ctx_sz, const char *ph,
                       const uint8_t *sk, const uint8_t *addrnd,
                       const slh_param_t *prm);

  /* === Verifies a pre-hash SLH-DSA signature. */
  /* Algorithm 25: hash_slh_verify(M, SIG, ctx, PH, PK) */

  int hash_slh_verify(const uint8_t *m, size_t m_sz, const uint8_t *sig,
                      size_t sig_sz, const uint8_t *ctx, size_t ctx_sz,
                      const char *ph, const uint8_t *pk,
                      const slh_param_t *prm);

#ifdef __cplusplus
}
#endif

/* _SLH_PREHASH_H_ */
#endif

/* ---- include/lms.h ---- */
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

/* ---- include/x25519.h ---- */
#ifndef X25519_H
#define X25519_H
#include <stdint.h>
void x25519(uint8_t out[32], const uint8_t scalar[32], const uint8_t u[32]);
#endif

/* ---- mlkem_native/mlkem_native_config.h ---- */
/*
 * Copyright (c) The mlkem-native project authors
 * SPDX-License-Identifier: Apache-2.0 OR ISC OR MIT
 */

/* References
 * ==========
 *
 * - [FIPS140_3_IG]
 *   Implementation Guidance for FIPS 140-3 and the Cryptographic Module
 *   Validation Program
 *   National Institute of Standards and Technology
 *   https://csrc.nist.gov/projects/cryptographic-module-validation-program/fips-140-3-ig-announcements
 *
 * - [FIPS203]
 *   FIPS 203 Module-Lattice-Based Key-Encapsulation Mechanism Standard
 *   National Institute of Standards and Technology
 *   https://csrc.nist.gov/pubs/fips/203/final
 */

/*
 * WARNING: This file is auto-generated from scripts/autogen
 *          in the mlkem-native repository.
 *          Do not modify it directly.
 */

/*
 * Test configuration: Monolithic build config
 *
 * This configuration differs from the default mlkem/mlkem_native_config.h in
 * the following places:
 *   - MLK_CONFIG_NAMESPACE_PREFIX
 *   - MLK_CONFIG_INTERNAL_API_QUALIFIER
 */


#ifndef MLK_CONFIG_H
#define MLK_CONFIG_H

/**
 * Specifies the parameter set for ML-KEM:
 *  - MLK_CONFIG_PARAMETER_SET=512 corresponds to ML-KEM-512
 *  - MLK_CONFIG_PARAMETER_SET=768 corresponds to ML-KEM-768
 *  - MLK_CONFIG_PARAMETER_SET=1024 corresponds to ML-KEM-1024
 *
 * If you want to support multiple parameter sets, build the library multiple
 * times and set MLK_CONFIG_MULTILEVEL_BUILD. See MLK_CONFIG_MULTILEVEL_BUILD
 * for how to do this while minimizing code duplication.
 *
 * This can also be set using CFLAGS.
 */
#ifndef MLK_CONFIG_PARAMETER_SET
#define MLK_CONFIG_PARAMETER_SET \
  768 /* Change this for different security strengths */
#endif

/**
 * MLK_CONFIG_FILE
 *
 * If defined, this is a header that will be included instead of the default
 * configuration file mlkem/mlkem_native_config.h.
 *
 * When you need to build mlkem-native in multiple configurations, using
 * varying MLK_CONFIG_FILE can be more convenient than configuring everything
 * through CFLAGS.
 *
 * To use, MLK_CONFIG_FILE _must_ be defined prior to the inclusion of any
 * mlkem-native headers. For example, it can be set by passing
 * `-DMLK_CONFIG_FILE="..."` on the command line.
 */
/* No need to set this -- we _are_ already in a custom config */
/* #define MLK_CONFIG_FILE "mlkem_native_config.h" */

/**
 * The prefix to use to namespace global symbols from mlkem/.
 *
 * In a multi-level build, level-dependent symbols will additionally be
 * prefixed with the parameter set (512/768/1024).
 *
 * This can also be set using CFLAGS.
 */
#define MLK_CONFIG_NAMESPACE_PREFIX mlkem

/**
 * MLK_CONFIG_MULTILEVEL_BUILD
 *
 * Set this if the build is part of a multi-level build supporting multiple
 * parameter sets.
 *
 * If you need only a single parameter set, keep this unset.
 *
 * To build mlkem-native with support for all parameter sets, build it three
 * times -- once per parameter set -- and set the option
 * MLK_CONFIG_MULTILEVEL_WITH_SHARED for exactly one of them, and
 * MLK_CONFIG_MULTILEVEL_NO_SHARED for the others.
 * MLK_CONFIG_MULTILEVEL_BUILD should be set for all of them.
 *
 * See examples/multilevel_build for an example.
 *
 * This can also be set using CFLAGS.
 */
/* #define MLK_CONFIG_MULTILEVEL_BUILD */

/**
 * MLK_CONFIG_EXTERNAL_API_QUALIFIER
 *
 * If set, this option provides an additional function qualifier to be added
 * to declarations of mlkem-native's public API.
 *
 * The primary use case for this option are single-CU builds where the public
 * API exposed by mlkem-native is wrapped by another API in the consuming
 * application. In this case, even mlkem-native's public API can be marked
 * `static`.
 */
/* #define MLK_CONFIG_EXTERNAL_API_QUALIFIER */

/**
 * MLK_CONFIG_NO_KEYPAIR_API
 *
 * By default, mlkem-native includes support for generating key pairs.
 * If you don't need this, set MLK_CONFIG_NO_KEYPAIR_API to exclude
 * keypair and keypair_derand, and all internal
 * APIs only needed by those functions.
 */
/* #define MLK_CONFIG_NO_KEYPAIR_API */

/**
 * MLK_CONFIG_NO_ENCAPS_API
 *
 * By default, mlkem-native includes support for encapsulation. If you
 * don't need this, set MLK_CONFIG_NO_ENCAPS_API to exclude
 * enc, enc_derand, check_pk, and
 * all internal APIs only needed by those functions.
 *
 * @note Setting this option is incompatible with MLK_CONFIG_KEYGEN_PCT
 *       as the current PCT implementation requires enc().
 */
/* #define MLK_CONFIG_NO_ENCAPS_API */

/**
 * MLK_CONFIG_NO_DECAPS_API
 *
 * By default, mlkem-native includes support for decapsulation. If you
 * don't need this, set MLK_CONFIG_NO_DECAPS_API to exclude
 * dec, check_sk, and all internal APIs only
 * needed by those functions.
 *
 * @note Setting this option is incompatible with MLK_CONFIG_KEYGEN_PCT
 *       as the current PCT implementation requires dec().
 */
/* #define MLK_CONFIG_NO_DECAPS_API */

/**
 * MLK_CONFIG_NO_RANDOMIZED_API
 *
 * If this option is set, mlkem-native will be built without the randomized
 * API functions (keypair and enc). This allows users
 * to build mlkem-native without providing a randombytes() implementation
 * if they only need the deterministic API (keypair_derand,
 * enc_derand, dec).
 *
 * @note This option is incompatible with MLK_CONFIG_KEYGEN_PCT as the
 *       current PCT implementation requires enc().
 */
/* #define MLK_CONFIG_NO_RANDOMIZED_API */

/**
 * MLK_CONFIG_CONSTANTS_ONLY
 *
 * If you only need the size constants (MLKEM_PUBLICKEYBYTES, etc.) but no
 * function declarations, set MLK_CONFIG_CONSTANTS_ONLY.
 *
 * This only affects the public header mlkem_native.h, not the
 * implementation.
 */
/* #define MLK_CONFIG_CONSTANTS_ONLY */

/**
 * MLK_CONFIG_KEYGEN_PCT
 *
 * Compliance with @[FIPS140_3_IG, p.87] requires a Pairwise Consistency
 * Test (PCT) to be carried out on a freshly generated keypair before it
 * can be exported.
 *
 * Set this option if such a check should be implemented. In this case,
 * keypair_derand and keypair will return
 * MLK_ERR_PCT_FAIL if the PCT failed.
 *
 * @note This feature will drastically lower the performance of key
 *       generation.
 */
/* #define MLK_CONFIG_KEYGEN_PCT */

/**
 * MLK_CONFIG_CONTEXT_PARAMETER
 *
 * Set this to add a context parameter that is provided to public API
 * functions and is then available in custom callbacks.
 *
 * The type of the context parameter is configured via
 * MLK_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * The context is passed to MLK_CUSTOM_ALLOC and MLK_CUSTOM_FREE; see
 * MLK_CONFIG_CUSTOM_ALLOC_FREE.
 */
/* #define MLK_CONFIG_CONTEXT_PARAMETER */

/**
 * MLK_CONFIG_CONTEXT_PARAMETER_TYPE
 *
 * Set this to define the type for the context parameter used by
 * MLK_CONFIG_CONTEXT_PARAMETER.
 *
 * This is only relevant if MLK_CONFIG_CONTEXT_PARAMETER is set.
 */
/* #define MLK_CONFIG_CONTEXT_PARAMETER_TYPE void* */

/******************************************************************************
 *
 * Build-only configuration options
 *
 * The remaining configurations only affect the build, not the API
 * described in mlkem_native.h.
 *
 *****************************************************************************/

/**
 * MLK_CONFIG_MULTILEVEL_WITH_SHARED
 *
 * This is for multi-level builds of mlkem-native only. If you need only a
 * single parameter set, keep this unset.
 *
 * If this is set, all MLK_CONFIG_PARAMETER_SET-independent code will be
 * included in the build, including code needed only for other parameter
 * sets.
 *
 * Example: mlk_poly_cbd3 is only needed for MLK_CONFIG_PARAMETER_SET == 512.
 * Yet, if this option is set for a build with
 * MLK_CONFIG_PARAMETER_SET == 768/1024, it would be included.
 *
 * To build mlkem-native with support for all parameter sets, build it three
 * times -- once per parameter set -- and set the option
 * MLK_CONFIG_MULTILEVEL_WITH_SHARED for exactly one of them, and
 * MLK_CONFIG_MULTILEVEL_NO_SHARED for the others.
 * MLK_CONFIG_MULTILEVEL_BUILD should be set for all of them.
 *
 * See examples/multilevel_build for an example.
 *
 * This can also be set using CFLAGS.
 */
/* #define MLK_CONFIG_MULTILEVEL_WITH_SHARED */

/**
 * MLK_CONFIG_MULTILEVEL_NO_SHARED
 *
 * This is for multi-level builds of mlkem-native only. If you need only a
 * single parameter set, keep this unset.
 *
 * If this is set, no MLK_CONFIG_PARAMETER_SET-independent code will be
 * included in the build.
 *
 * To build mlkem-native with support for all parameter sets, build it three
 * times -- once per parameter set -- and set the option
 * MLK_CONFIG_MULTILEVEL_WITH_SHARED for exactly one of them, and
 * MLK_CONFIG_MULTILEVEL_NO_SHARED for the others.
 * MLK_CONFIG_MULTILEVEL_BUILD should be set for all of them.
 *
 * See examples/multilevel_build for an example.
 *
 * This can also be set using CFLAGS.
 */
/* #define MLK_CONFIG_MULTILEVEL_NO_SHARED */

/**
 * MLK_CONFIG_MONOBUILD_KEEP_SHARED_HEADERS
 *
 * This is only relevant for single compilation unit (SCU) builds of
 * mlkem-native. In this case, it determines whether directives defined in
 * parameter-set-independent headers should be #undef'ined or not at the
 * end of the SCU file. This is needed in multilevel builds.
 *
 * See examples/multilevel_build_native for an example.
 *
 * This can also be set using CFLAGS.
 */
/* #define MLK_CONFIG_MONOBUILD_KEEP_SHARED_HEADERS */

/**
 * MLK_CONFIG_USE_NATIVE_BACKEND_ARITH
 *
 * Determines whether a native arithmetic backend should be used.
 *
 * The arithmetic backend covers performance-critical functions such as the
 * number-theoretic transform (NTT).
 *
 * If this option is unset, the C backend will be used.
 *
 * If this option is set, the arithmetic backend to be used is determined
 * by MLK_CONFIG_ARITH_BACKEND_FILE: if the latter is unset, the default
 * backend for the target architecture will be used. If set, it must be the
 * name of a backend metadata file.
 *
 * This can also be set using CFLAGS.
 */
#if !defined(MLK_CONFIG_USE_NATIVE_BACKEND_ARITH)
/* #define MLK_CONFIG_USE_NATIVE_BACKEND_ARITH */
#endif

/**
 * MLK_CONFIG_ARITH_BACKEND_FILE
 *
 * The arithmetic backend to use.
 *
 * If MLK_CONFIG_USE_NATIVE_BACKEND_ARITH is unset, this option is ignored.
 *
 * If MLK_CONFIG_USE_NATIVE_BACKEND_ARITH is set, this option must either
 * be undefined or the filename of an arithmetic backend. If unset, the
 * default backend will be used.
 *
 * This can be set using CFLAGS.
 */
#if defined(MLK_CONFIG_USE_NATIVE_BACKEND_ARITH) && \
    !defined(MLK_CONFIG_ARITH_BACKEND_FILE)
#define MLK_CONFIG_ARITH_BACKEND_FILE "native/meta.h"
#endif

/**
 * MLK_CONFIG_USE_NATIVE_BACKEND_FIPS202
 *
 * Determines whether a native FIPS202 backend should be used.
 *
 * The FIPS202 backend covers 1x/2x/4x-fold Keccak-f1600, which is the
 * performance bottleneck of SHA3 and SHAKE.
 *
 * If this option is unset, the C backend will be used.
 *
 * If this option is set, the FIPS202 backend to be used is determined by
 * MLK_CONFIG_FIPS202_BACKEND_FILE: if the latter is unset, the default
 * backend for the target architecture will be used. If set, it must be
 * the name of a backend metadata file.
 *
 * This can also be set using CFLAGS.
 */
#if !defined(MLK_CONFIG_USE_NATIVE_BACKEND_FIPS202)
/* #define MLK_CONFIG_USE_NATIVE_BACKEND_FIPS202 */
#endif

/**
 * MLK_CONFIG_FIPS202_BACKEND_FILE
 *
 * The FIPS-202 backend to use.
 *
 * If MLK_CONFIG_USE_NATIVE_BACKEND_FIPS202 is set, this option must either
 * be undefined or the filename of a FIPS202 backend. If unset, the default
 * backend will be used.
 *
 * This can be set using CFLAGS.
 */
#if defined(MLK_CONFIG_USE_NATIVE_BACKEND_FIPS202) && \
    !defined(MLK_CONFIG_FIPS202_BACKEND_FILE)
#define MLK_CONFIG_FIPS202_BACKEND_FILE "fips202/native/auto.h"
#endif

/**
 * MLK_CONFIG_FIPS202_CUSTOM_HEADER
 *
 * Custom header to use for FIPS-202.
 *
 * This should only be set if you intend to use a custom FIPS-202
 * implementation, different from the one shipped with mlkem-native.
 *
 * If set, it must be the name of a file serving as the replacement for
 * mlkem/src/fips202/fips202.h, and exposing the same API (see FIPS202.md).
 */
/* #define MLK_CONFIG_FIPS202_CUSTOM_HEADER "SOME_FILE.h" */

/**
 * MLK_CONFIG_FIPS202X4_CUSTOM_HEADER
 *
 * Custom header to use for FIPS-202-X4.
 *
 * This should only be set if you intend to use a custom FIPS-202
 * implementation, different from the one shipped with mlkem-native.
 *
 * If set, it must be the name of a file serving as the replacement for
 * mlkem/src/fips202/fips202x4.h, and exposing the same API (see FIPS202.md).
 */
/* #define MLK_CONFIG_FIPS202X4_CUSTOM_HEADER "SOME_FILE.h" */

/**
 * MLK_CONFIG_CUSTOM_ZEROIZE
 *
 * In compliance with @[FIPS203, Section 3.3], mlkem-native zeroizes
 * intermediate buffers before returning from function calls. By default,
 * those buffers are allocated from the stack; if MLK_CONFIG_CUSTOM_ALLOC_FREE
 * is set, they are (mostly -- few exceptions remain at present) allocated from
 * the configured custom allocator.
 *
 * mlkem-native also zeroizes caller-owned output buffers as needed to uphold
 * the API convention that outputs be either unmodified or zeroized upon
 * failure.
 *
 * Set this option and define `mlk_zeroize` if you want to use a custom
 * method to zeroize intermediate and output buffers.
 *
 * The default implementation uses SecureZeroMemory on Windows and a
 * memset + compiler barrier otherwise. If neither of those is available on
 * the target platform, compilation will fail, and you will need to use
 * MLK_CONFIG_CUSTOM_ZEROIZE to provide a custom implementation of
 * `mlk_zeroize()`.
 *
 * @warning
 *   The zeroization conducted by mlkem-native reduces the likelihood of data
 *   leaking on the stack or custom allocators, but it does not eliminate it.
 *   For example, the C standard makes no guarantee about where a compiler
 *   allocates local structures and whether/where it makes copies of them.
 *   Also, in addition to entire structures, there may also be potentially
 *   exploitable leakage of individual values on the stack. If you need
 *   bullet-proof zeroization of the stack, you need to consider additional
 *   measures instead of what this feature provides. In this case, you can
 *   set mlk_zeroize to a no-op. Note that in this case you are also responsible
 *   for zeroizing output buffers upon failure.
 */
/* #define MLK_CONFIG_CUSTOM_ZEROIZE
   #if !defined(__ASSEMBLER__)
   #include <stdint.h>
   static MLK_INLINE void mlk_zeroize(void *ptr, size_t len)
   {
       ... your implementation ...
   }
   #endif
*/

/**
 * MLK_CONFIG_CUSTOM_RANDOMBYTES
 *
 * mlkem-native does not provide a secure randombytes implementation. Such
 * an implementation has to be provided by the consumer.
 *
 * If this option is not set, mlkem-native expects a function
 * int randombytes(uint8_t *out, size_t outlen). It is expected to return
 * zero on success, and non-zero on failure. In case of failure, the
 * top-level APIs will return an MLK_ERR_RNG_FAIL error code.
 *
 * Set this option and define `mlk_randombytes` (with the same signature
 * and behaviour) if you want to use a custom method to sample randombytes
 * with a different name or signature.
 */
/* #define MLK_CONFIG_CUSTOM_RANDOMBYTES
   #if !defined(__ASSEMBLER__)
   #include <stdint.h>
   static MLK_INLINE int mlk_randombytes(uint8_t *ptr, size_t len)
   {
       ... your implementation ...
       return 0;
   }
   #endif
*/

/**
 * MLK_CONFIG_CUSTOM_CAPABILITY_FUNC
 *
 * mlkem-native backends may rely on specific hardware features. Those
 * backends will only be included in an mlkem-native build if support for
 * the respective features is enabled at compile-time. However, when
 * building for a heterogeneous set of CPUs to run the resulting
 * binary/library on, feature detection at _runtime_ is needed to decide
 * whether a backend can be used or not.
 *
 * Set this option and define `mlk_sys_check_capability` if you want to
 * use a custom method to dispatch between implementations.
 *
 * If this option is not set, mlkem-native uses compile-time feature
 * detection only to decide which backend to use.
 *
 * If you compile mlkem-native on a system with different capabilities
 * than the system that the resulting binary/library will be run on, you
 * must use this option.
 */
/* #define MLK_CONFIG_CUSTOM_CAPABILITY_FUNC
   #if !defined(__ASSEMBLER__)
   static MLK_INLINE int mlk_sys_check_capability(mlk_sys_cap cap)
   __contract__(
     ensures(return_value == 0 || return_value == 1)
   )
   {
       ... your implementation ...
   }
   #endif
*/

/**
 * MLK_CONFIG_CUSTOM_ALLOC_FREE
 *
 * Set this option and define `MLK_CUSTOM_ALLOC` and `MLK_CUSTOM_FREE` if
 * you want to use custom allocation for large local structures or buffers.
 *
 * By default, all buffers/structures are allocated on the stack. If this
 * option is set, most of them will be allocated via MLK_CUSTOM_ALLOC.
 *
 * Parameters to MLK_CUSTOM_ALLOC:
 *  - T* v: Target pointer to declare.
 *  - T: Type of structure to be allocated.
 *  - N: Number of elements to be allocated.
 *
 * Parameters to MLK_CUSTOM_FREE:
 *  - T* v: Target pointer to free. May be NULL.
 *  - T: Type of structure to be freed.
 *  - N: Number of elements to be freed.
 *
 * If MLK_CONFIG_CONTEXT_PARAMETER is set, both macros receive the
 * context as a fourth parameter, e.g. MLK_CUSTOM_ALLOC(v, T, N, context):
 *  - context: The context passed to the public API function, of type
 *    MLK_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @note Even if this option is set, some allocations further down the call
 *       stack will still be made from the stack, consuming up to 3KB of
 *       stack space. Those will likely be added to the scope of this
 *       option in the future.
 *
 * @note MLK_CUSTOM_ALLOC need not guarantee a successful allocation nor
 *       include error handling. Upon failure, the target pointer should
 *       simply be set to NULL. The calling code will handle this case and
 *       invoke MLK_CUSTOM_FREE.
 */
/* #define MLK_CONFIG_CUSTOM_ALLOC_FREE
   #if !defined(__ASSEMBLER__)
   #include <stdlib.h>
   #define MLK_CUSTOM_ALLOC(v, T, N)                              \
     T* (v) = (T *)aligned_alloc(MLK_DEFAULT_ALIGN,               \
                                 MLK_ALIGN_UP(sizeof(T) * (N)))
   #define MLK_CUSTOM_FREE(v, T, N) free(v)
   #endif
*/

/**
 * MLK_CONFIG_CUSTOM_MEMCPY
 *
 * Set this option and define `mlk_memcpy` if you want to use a custom
 * method to copy memory instead of the standard library memcpy function.
 *
 * The custom implementation must have the same signature and behavior as
 * the standard memcpy function:
 * void *mlk_memcpy(void *dest, const void *src, size_t n)
 */
/* #define MLK_CONFIG_CUSTOM_MEMCPY
   #if !defined(__ASSEMBLER__)
   #include <stdint.h>
   static MLK_INLINE void *mlk_memcpy(void *dest, const void *src, size_t n)
   {
       ... your implementation ...
   }
   #endif
*/

/**
 * MLK_CONFIG_CUSTOM_MEMSET
 *
 * Set this option and define `mlk_memset` if you want to use a custom
 * method to set memory instead of the standard library memset function.
 *
 * The custom implementation must have the same signature and behavior as
 * the standard memset function:
 * void *mlk_memset(void *s, int c, size_t n)
 */
/* #define MLK_CONFIG_CUSTOM_MEMSET
   #if !defined(__ASSEMBLER__)
   #include <stdint.h>
   static MLK_INLINE void *mlk_memset(void *s, int c, size_t n)
   {
       ... your implementation ...
   }
   #endif
*/

/**
 * MLK_CONFIG_INTERNAL_API_QUALIFIER
 *
 * If set, this option provides an additional qualifier to be added to
 * declarations of internal API functions and data.
 *
 * The primary use case for this option are single-CU builds, in which case
 * this option can be set to `static`.
 */
#define MLK_CONFIG_INTERNAL_API_QUALIFIER static

/**
 * MLK_CONFIG_CT_TESTING_ENABLED
 *
 * If set, mlkem-native annotates data as secret/public using valgrind's
 * annotations VALGRIND_MAKE_MEM_UNDEFINED and VALGRIND_MAKE_MEM_DEFINED,
 * enabling various checks for secret-dependent control flow or
 * variable-time execution (depending on the exact version of valgrind
 * installed).
 */
/* #define MLK_CONFIG_CT_TESTING_ENABLED */

/**
 * MLK_CONFIG_NO_ASM
 *
 * If this option is set, mlkem-native will be built without use of native
 * code or inline assembly.
 *
 * By default, inline assembly is used to implement value barriers. Without
 * inline assembly, mlkem-native will use a global volatile 'opt blocker'
 * instead; see verify.h.
 *
 * Inline assembly is also used to implement a secure zeroization function
 * on non-Windows platforms. If this option is set and the target platform
 * is not Windows, you MUST set MLK_CONFIG_CUSTOM_ZEROIZE and provide a
 * custom zeroization function.
 *
 * If this option is set, MLK_CONFIG_USE_NATIVE_BACKEND_FIPS202 and
 * MLK_CONFIG_USE_NATIVE_BACKEND_ARITH will be ignored, and no native
 * backends will be used.
 */
/* #define MLK_CONFIG_NO_ASM */

/**
 * MLK_CONFIG_NO_ASM_VALUE_BARRIER
 *
 * If this option is set, mlkem-native will be built without use of native
 * code or inline assembly for value barriers.
 *
 * By default, inline assembly (if available) is used to implement value
 * barriers. Without inline assembly, mlkem-native will use a global
 * volatile 'opt blocker' instead; see verify.h.
 */
/* #define MLK_CONFIG_NO_ASM_VALUE_BARRIER */

/**
 * MLK_CONFIG_KEYGEN_PCT_BREAKAGE_TEST
 *
 * If this option is set, the user must provide a runtime function
 * `static inline int mlk_break_pct() { ... }` to indicate whether the PCT
 * should be made to fail.
 *
 * This option only has an effect if MLK_CONFIG_KEYGEN_PCT is set.
 */
/* #define MLK_CONFIG_KEYGEN_PCT_BREAKAGE_TEST
   #if !defined(__ASSEMBLER__)
   static MLK_INLINE int mlk_break_pct(void)
   {
       ... return 0/1 depending on whether PCT should be broken ...
   }
   #endif
*/

/**
 * MLK_CONFIG_SERIAL_FIPS202_ONLY
 *
 * Set this to use a FIPS202 implementation with global state that supports
 * only one active Keccak computation at a time (e.g. some hardware
 * accelerators).
 *
 * If this option is set, batched Keccak operations are disabled for
 * rejection sampling during matrix generation. Instead, matrix entries
 * will be generated one at a time.
 *
 * This allows offloading Keccak computations to a hardware accelerator
 * that holds only a single Keccak state locally, rather than requiring
 * support for batched (4x) Keccak states.
 *
 * @note Depending on the target CPU, disabling batched Keccak may reduce
 *       performance when using software FIPS202 implementations. Only
 *       enable this when you have to.
 */
/* #define MLK_CONFIG_SERIAL_FIPS202_ONLY */

/*************************  Config internals  ********************************/

/* Default namespace
 *
 * Don't change this. If you need a different namespace, re-define
 * MLK_CONFIG_NAMESPACE_PREFIX above instead, and remove the following.
 *
 * The default MLKEM namespace is
 *
 *   PQCP_MLKEM_NATIVE_MLKEM<LEVEL>_
 *
 * e.g., PQCP_MLKEM_NATIVE_MLKEM512_
 */

#if defined(MLK_CONFIG_MULTILEVEL_BUILD)
/* In a multi-level build the parameter set is appended by the namespacing
 * machinery, so the default prefix must not embed it. */
#define MLK_DEFAULT_NAMESPACE_PREFIX PQCP_MLKEM_NATIVE_MLKEM
#elif MLK_CONFIG_PARAMETER_SET == 512
#define MLK_DEFAULT_NAMESPACE_PREFIX PQCP_MLKEM_NATIVE_MLKEM512
#elif MLK_CONFIG_PARAMETER_SET == 768
#define MLK_DEFAULT_NAMESPACE_PREFIX PQCP_MLKEM_NATIVE_MLKEM768
#elif MLK_CONFIG_PARAMETER_SET == 1024
#define MLK_DEFAULT_NAMESPACE_PREFIX PQCP_MLKEM_NATIVE_MLKEM1024
#endif

#endif /* !MLK_CONFIG_H */

/* ---- mlkem_native/mlkem_native.h ---- */
/*
 * Copyright (c) The mlkem-native project authors
 * SPDX-License-Identifier: Apache-2.0 OR ISC OR MIT
 */

/* References
 * ==========
 *
 * - [FIPS140_3_IG]
 *   Implementation Guidance for FIPS 140-3 and the Cryptographic Module
 *   Validation Program
 *   National Institute of Standards and Technology
 *   https://csrc.nist.gov/projects/cryptographic-module-validation-program/fips-140-3-ig-announcements
 *
 * - [FIPS203]
 *   FIPS 203 Module-Lattice-Based Key-Encapsulation Mechanism Standard
 *   National Institute of Standards and Technology
 *   https://csrc.nist.gov/pubs/fips/203/final
 */

#ifndef MLK_H
#define MLK_H

/*
 * Public API for mlkem-native.
 *
 * This header defines the public API of a single build of mlkem-native.
 *
 * Make sure the configuration file is in the include path
 * (this is "mlkem_native_config.h" by default, or MLK_CONFIG_FILE if defined).
 *
 * # API conventions
 *
 * Conventions shared by all functions below (return values, pointer validity,
 * buffer overlap, output buffers on error) are documented in
 * API-CONVENTIONS.md. In particular, buffers passed to the same function must
 * not overlap.
 *
 * # Multi-level builds
 *
 * This header specifies a build of mlkem-native for a fixed security level.
 * If you need multiple security levels, leave the security level unspecified
 * in the configuration file and include this header multiple times, setting
 * MLK_CONFIG_PARAMETER_SET accordingly for each, and #undef'ing the MLK_H
 * guard to allow multiple inclusions.
 *
 * In this case, the configuration file must also set
 * MLK_CONFIG_MULTILEVEL_BUILD. Without it, the parameter set is not appended
 * to the namespace prefix and all inclusions declare the same symbol names.
 */

/******************************* Key sizes ************************************/

/* Sizes of cryptographic material, per parameter set */
/* See mlkem/src/params.h for the arithmetic expressions giving rise to these */
/* check-magic: off */
#define MLKEM512_SECRETKEYBYTES 1632
#define MLKEM512_PUBLICKEYBYTES 800
#define MLKEM512_CIPHERTEXTBYTES 768

#define MLKEM768_SECRETKEYBYTES 2400
#define MLKEM768_PUBLICKEYBYTES 1184
#define MLKEM768_CIPHERTEXTBYTES 1088

#define MLKEM1024_SECRETKEYBYTES 3168
#define MLKEM1024_PUBLICKEYBYTES 1568
#define MLKEM1024_CIPHERTEXTBYTES 1568
/* check-magic: on */

/* Size of randomness coins in bytes (level-independent) */
#define MLKEM_SYMBYTES 32
#define MLKEM512_SYMBYTES MLKEM_SYMBYTES
#define MLKEM768_SYMBYTES MLKEM_SYMBYTES
#define MLKEM1024_SYMBYTES MLKEM_SYMBYTES
/* Size of shared secret in bytes (level-independent) */
#define MLKEM_BYTES 32
#define MLKEM512_BYTES MLKEM_BYTES
#define MLKEM768_BYTES MLKEM_BYTES
#define MLKEM1024_BYTES MLKEM_BYTES

/* Sizes of cryptographic material, as a function of LVL=512,768,1024 */
#define MLKEM_SECRETKEYBYTES_(LVL) MLKEM##LVL##_SECRETKEYBYTES
#define MLKEM_PUBLICKEYBYTES_(LVL) MLKEM##LVL##_PUBLICKEYBYTES
#define MLKEM_CIPHERTEXTBYTES_(LVL) MLKEM##LVL##_CIPHERTEXTBYTES
#define MLKEM_SECRETKEYBYTES(LVL) MLKEM_SECRETKEYBYTES_(LVL)
#define MLKEM_PUBLICKEYBYTES(LVL) MLKEM_PUBLICKEYBYTES_(LVL)
#define MLKEM_CIPHERTEXTBYTES(LVL) MLKEM_CIPHERTEXTBYTES_(LVL)

/****************************** Error codes ***********************************/

/* Generic failure condition. Currently not returned by any function;
 * reserved for failures that no more specific code covers. */
#define MLK_ERR_FAIL (-1)
/* An allocation failed. This can only happen if MLK_CONFIG_CUSTOM_ALLOC_FREE
 * is defined and the provided MLK_CUSTOM_ALLOC can fail. */
#define MLK_ERR_OUT_OF_MEMORY (-2)
/* An RNG failure occurred. Might be due to insufficient entropy or
 * system misconfiguration. */
#define MLK_ERR_RNG_FAIL (-3)
/* Public key validation failed: the @[FIPS203, Section 7.2, 'modulus check']
 * found a coefficient outside [0,q-1]. Returned by check_pk and by the
 * encapsulation API. */
#define MLK_ERR_INVALID_PK (-4)
/* Secret key validation failed: the @[FIPS203, Section 7.3, 'hash check']
 * found the embedded public key hash inconsistent. Returned by check_sk and
 * by the decapsulation API. */
#define MLK_ERR_INVALID_SK (-5)
/* The 'Pairwise Consistency Test' @[FIPS140_3_IG, p.87] and
 * @[FIPS203, Section 7.1, Pairwise Consistency] failed. Only possible when
 * MLK_CONFIG_KEYGEN_PCT is enabled; signals that the freshly generated key
 * pair failed its encaps/decaps self-test. */
#define MLK_ERR_PCT_FAIL (-6)

/****************************** Configuration *********************************/

/* You need to make sure the config file is in the include path. */
#if defined(MLK_CONFIG_FILE)
#include MLK_CONFIG_FILE
#else
#endif

/********************* Namespacing and Qualifiers *****************************/

#if !defined(MLK_CONFIG_CONSTANTS_ONLY)

#define MLK_API_CONCAT_(x, y) x##y
#define MLK_API_CONCAT(x, y) MLK_API_CONCAT_(x, y)
#define MLK_API_CONCAT_UNDERSCORE(x, y) MLK_API_CONCAT(MLK_API_CONCAT(x, _), y)

/* Namespace prefix for the public API symbols. For multi-level builds, the
 * parameter set is appended to disambiguate the security levels. */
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

/****************************** Function API **********************************/

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

#if !defined(MLK_CONFIG_NO_KEYPAIR_API)
/**
 * Generate a public/private keypair for the ML-KEM key encapsulation mechanism.
 *
 * @spec{Implements @[FIPS203, Algorithm 16, ML-KEM.KeyGen_Internal]. When
 * `MLK_CONFIG_KEYGEN_PCT` is enabled, also performs the encapsulation-key
 * modulus check, decapsulation-key hash check, and pairwise consistency test
 * described in steps 2-4 of @[FIPS203, Section 7.1, Key pair check].}
 *
 * @note If MLK_CONFIG_KEYGEN_PCT is enabled, the keypair is written to
 *       the output buffers before the PCT is run, and zeroized if the PCT
 *       fails. A keypair failing the PCT is thus temporarily present in
 *       the output buffers. If this is a concern, pass buffers that are
 *       not accessible to untrusted parties, and copy out upon success.
 *
 * @param[out] pk      Output public key, an array of
 *                     MLKEM{512,768,1024}_PUBLICKEYBYTES bytes.
 * @param[out] sk      Output private key, an array of
 *                     MLKEM{512,768,1024}_SECRETKEYBYTES bytes.
 * @param[in]  coins   Input randomness, an array of 2*MLKEM_SYMBYTES uniformly
 *                     random bytes.
 * @param      context Application context. Only present when
 *                     MLK_CONFIG_CONTEXT_PARAMETER is defined; type set by
 *                     MLK_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @retval 0                     Success.
 * @retval MLK_ERR_PCT_FAIL      MLK_CONFIG_KEYGEN_PCT enabled and PCT failed.
 * @retval MLK_ERR_OUT_OF_MEMORY MLK_CONFIG_CUSTOM_ALLOC_FREE was used and
 *                               MLK_CUSTOM_ALLOC returned NULL.
 * @retval MLK_ERR_RNG_FAIL      MLK_CONFIG_KEYGEN_PCT enabled and random
 *                               number generation failed within the PCT.
 */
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
/**
 * Generate a public/private keypair for the ML-KEM key encapsulation mechanism.
 *
 * @spec{Implements @[FIPS203, Algorithm 19, ML-KEM.KeyGen]. When
 * `MLK_CONFIG_KEYGEN_PCT` is enabled, also performs the encapsulation-key
 * modulus check, decapsulation-key hash check, and pairwise consistency test
 * described in steps 2-4 of @[FIPS203, Section 7.1, Key pair check].}
 *
 * @note If MLK_CONFIG_KEYGEN_PCT is enabled, the keypair is written to
 *       the output buffers before the PCT is run, and zeroized if the PCT
 *       fails. A keypair failing the PCT is thus temporarily present in
 *       the output buffers. If this is a concern, pass buffers that are
 *       not accessible to untrusted parties, and copy out upon success.
 *
 * @param[out] pk      Output public key, an array of
 *                     MLKEM{512,768,1024}_PUBLICKEYBYTES bytes.
 * @param[out] sk      Output private key, an array of
 *                     MLKEM{512,768,1024}_SECRETKEYBYTES bytes.
 * @param      context Application context. Only present when
 *                     MLK_CONFIG_CONTEXT_PARAMETER is defined; type set by
 *                     MLK_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @retval 0                     Success.
 * @retval MLK_ERR_PCT_FAIL      MLK_CONFIG_KEYGEN_PCT enabled and PCT failed.
 * @retval MLK_ERR_OUT_OF_MEMORY MLK_CONFIG_CUSTOM_ALLOC_FREE was used and
 *                               MLK_CUSTOM_ALLOC returned NULL.
 * @retval MLK_ERR_RNG_FAIL      Random number generation failed.
 */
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
#endif /* !MLK_CONFIG_NO_RANDOMIZED_API */
#endif /* !MLK_CONFIG_NO_KEYPAIR_API */

#if !defined(MLK_CONFIG_NO_ENCAPS_API)
/**
 * Generate ciphertext and shared secret for a given public key.
 *
 * @spec{Implements @[FIPS203, Algorithm 17, ML-KEM.Encaps_Internal] and
 * performs the encapsulation-key modulus check from
 * @[FIPS203, Section 7.2, Encapsulation key check] before using the key.}
 *
 * @param[out] ct      Output ciphertext, an array of
 *                     MLKEM{512,768,1024}_CIPHERTEXTBYTES bytes.
 * @param[out] ss      Output shared secret, an array of MLKEM_BYTES bytes.
 * @param[in]  pk      Input public key, an array of
 *                     MLKEM{512,768,1024}_PUBLICKEYBYTES bytes.
 * @param[in]  coins   Input randomness, an array of MLKEM_SYMBYTES bytes.
 * @param      context Application context. Only present when
 *                     MLK_CONFIG_CONTEXT_PARAMETER is defined; type set by
 *                     MLK_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @retval 0                     Success.
 * @retval MLK_ERR_INVALID_PK    The 'modulus check' @[FIPS203, Section 7.2]
 *                               for the public key failed.
 * @retval MLK_ERR_OUT_OF_MEMORY MLK_CONFIG_CUSTOM_ALLOC_FREE was used and
 *                               MLK_CUSTOM_ALLOC returned NULL.
 */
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
/**
 * Generate ciphertext and shared secret for a given public key.
 *
 * @spec{Implements @[FIPS203, Algorithm 20, ML-KEM.Encaps] and performs the
 * encapsulation-key modulus check from
 * @[FIPS203, Section 7.2, Encapsulation key check] before using the key.}
 *
 * @param[out] ct      Output ciphertext, an array of
 *                     MLKEM{512,768,1024}_CIPHERTEXTBYTES bytes.
 * @param[out] ss      Output shared secret, an array of MLKEM_BYTES bytes.
 * @param[in]  pk      Input public key, an array of
 *                     MLKEM{512,768,1024}_PUBLICKEYBYTES bytes.
 * @param      context Application context. Only present when
 *                     MLK_CONFIG_CONTEXT_PARAMETER is defined; type set by
 *                     MLK_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @retval 0                     Success.
 * @retval MLK_ERR_INVALID_PK    The 'modulus check' @[FIPS203, Section 7.2]
 *                               for the public key failed.
 * @retval MLK_ERR_OUT_OF_MEMORY MLK_CONFIG_CUSTOM_ALLOC_FREE was used and
 *                               MLK_CUSTOM_ALLOC returned NULL.
 * @retval MLK_ERR_RNG_FAIL      Random number generation failed.
 */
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
#endif /* !MLK_CONFIG_NO_RANDOMIZED_API */
#endif /* !MLK_CONFIG_NO_ENCAPS_API */

#if !defined(MLK_CONFIG_NO_DECAPS_API)
/**
 * Generate shared secret for a given ciphertext and private key.
 *
 * @spec{Implements @[FIPS203, Algorithm 21, ML-KEM.Decaps] and performs the
 * decapsulation-key hash check from
 * @[FIPS203, Section 7.3, Decapsulation key check] before using the key.}
 *
 * @param[out] ss      Output shared secret, an array of MLKEM_BYTES bytes.
 * @param[in]  ct      Input ciphertext, an array of
 *                     MLKEM{512,768,1024}_CIPHERTEXTBYTES bytes.
 * @param[in]  sk      Input private key, an array of
 *                     MLKEM{512,768,1024}_SECRETKEYBYTES bytes.
 * @param      context Application context. Only present when
 *                     MLK_CONFIG_CONTEXT_PARAMETER is defined; type set by
 *                     MLK_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @retval 0                     Success.
 * @retval MLK_ERR_INVALID_SK    The 'hash check' @[FIPS203, Section 7.3]
 *                               for the secret key failed.
 * @retval MLK_ERR_OUT_OF_MEMORY MLK_CONFIG_CUSTOM_ALLOC_FREE was used and
 *                               MLK_CUSTOM_ALLOC returned NULL.
 */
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
#endif /* !MLK_CONFIG_NO_DECAPS_API */


/**
 * Implements modulus check mandated by FIPS 203, i.e., ensures that
 * coefficients are in [0,q-1].
 *
 * @spec{Implements @[FIPS203, Section 7.2, 'modulus check'].}
 *
 * @param[in] pk      Input public key, an array of
 *                    MLKEM{512,768,1024}_PUBLICKEYBYTES bytes.
 * @param     context Application context. Only present when
 *                    MLK_CONFIG_CONTEXT_PARAMETER is defined; type set by
 *                    MLK_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @retval 0                     Success.
 * @retval MLK_ERR_INVALID_PK    Modulus check failed.
 * @retval MLK_ERR_OUT_OF_MEMORY MLK_CONFIG_CUSTOM_ALLOC_FREE was used and
 *                               MLK_CUSTOM_ALLOC returned NULL.
 */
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
#endif /* !MLK_CONFIG_NO_ENCAPS_API */

/**
 * Implements public key hash check mandated by FIPS 203, i.e., ensures that
 * sk[768𝑘+32 ∶ 768𝑘+64] = H(pk) = H(sk[384𝑘 : 768𝑘+32]).
 *
 * @spec{Implements @[FIPS203, Section 7.3, 'hash check'].}
 *
 * @param[in] sk      Input private key, an array of
 *                    MLKEM{512,768,1024}_SECRETKEYBYTES bytes.
 * @param     context Application context. Only present when
 *                    MLK_CONFIG_CONTEXT_PARAMETER is defined; type set by
 *                    MLK_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @retval 0                     Success.
 * @retval MLK_ERR_INVALID_SK    Public key hash check failed.
 * @retval MLK_ERR_OUT_OF_MEMORY MLK_CONFIG_CUSTOM_ALLOC_FREE was used and
 *                               MLK_CUSTOM_ALLOC returned NULL.
 */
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
#endif /* !MLK_CONFIG_NO_DECAPS_API */

#ifdef __cplusplus
}
#endif

#undef MLK_API_NAMESPACE_PREFIX

#endif /* !MLK_CONFIG_CONSTANTS_ONLY */


/***************************** Memory Usage **********************************/

/*
 * By default mlkem-native performs all memory allocations on the stack.
 * Alternatively, mlkem-native supports custom allocation of large structures
 * through the `MLK_CONFIG_CUSTOM_ALLOC_FREE` configuration option.
 * See mlkem_native_config.h for details.
 *
 * `MLK_TOTAL_ALLOC_{512,768,1024}_{KEYPAIR,ENCAPS,DECAPS}` indicates the
 * maximum (accumulative) allocation via MLK_ALLOC for each parameter set and
 * operation. Note that some stack allocation remains even when using custom
 * allocators, so these values are lower than total stack usage with the default
 * stack-only allocation.
 *
 * These constants may be used to implement custom allocations using a
 * fixed-sized buffer and a simple allocator (e.g., bump allocator).
 */
/* check-magic: off */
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
/* check-magic: on */

/*
 * MLK_TOTAL_ALLOC_*_KEYPAIR adapts based on MLK_CONFIG_KEYGEN_PCT.
 */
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

/*
 * `MLK_TOTAL_ALLOC_{512,768,1024}` is the maximum across all operations for
 * each parameter set.
 */
#define MLK_TOTAL_ALLOC_512                                          \
  MLK_MAX3_(MLK_TOTAL_ALLOC_512_KEYPAIR, MLK_TOTAL_ALLOC_512_ENCAPS, \
            MLK_TOTAL_ALLOC_512_DECAPS)
#define MLK_TOTAL_ALLOC_768                                          \
  MLK_MAX3_(MLK_TOTAL_ALLOC_768_KEYPAIR, MLK_TOTAL_ALLOC_768_ENCAPS, \
            MLK_TOTAL_ALLOC_768_DECAPS)
#define MLK_TOTAL_ALLOC_1024                                           \
  MLK_MAX3_(MLK_TOTAL_ALLOC_1024_KEYPAIR, MLK_TOTAL_ALLOC_1024_ENCAPS, \
            MLK_TOTAL_ALLOC_1024_DECAPS)

#endif /* !MLK_H */

/* ---- mldsa_native/mldsa_native_config.h ---- */
/*
 * Copyright (c) The mldsa-native project authors
 * SPDX-License-Identifier: Apache-2.0 OR ISC OR MIT
 */

/* References
 * ==========
 *
 * - [FIPS140_3_IG]
 *   Implementation Guidance for FIPS 140-3 and the Cryptographic Module
 *   Validation Program
 *   National Institute of Standards and Technology
 *   https://csrc.nist.gov/projects/cryptographic-module-validation-program/fips-140-3-ig-announcements
 *
 * - [FIPS204]
 *   FIPS 204 Module-Lattice-Based Digital Signature Standard
 *   National Institute of Standards and Technology
 *   https://csrc.nist.gov/pubs/fips/204/final
 *
 * - [FIPS204_UPDATES]
 *   FIPS 204 Potential Updates (Errata)
 *   National Institute of Standards and Technology
 *   https://csrc.nist.gov/files/pubs/fips/204/final/docs/fips-204-potential-updates.xlsx
 */

/*
 * WARNING: This file is auto-generated from scripts/autogen
 *          in the mldsa-native repository.
 *          Do not modify it directly.
 */

/*
 * Test configuration: Monolithic build config
 *
 * This configuration differs from the default mldsa/mldsa_native_config.h in
 * the following places:
 *   - MLD_CONFIG_NAMESPACE_PREFIX
 *   - MLD_CONFIG_INTERNAL_API_QUALIFIER
 */


#ifndef MLD_CONFIG_H
#define MLD_CONFIG_H

/**
 * MLD_CONFIG_PARAMETER_SET
 *
 * Specifies the parameter set for ML-DSA
 * - MLD_CONFIG_PARAMETER_SET=44 corresponds to ML-DSA-44
 * - MLD_CONFIG_PARAMETER_SET=65 corresponds to ML-DSA-65
 * - MLD_CONFIG_PARAMETER_SET=87 corresponds to ML-DSA-87
 *
 * If you want to support multiple parameter sets, build the
 * library multiple times and set MLD_CONFIG_MULTILEVEL_BUILD.
 * See MLD_CONFIG_MULTILEVEL_BUILD for how to do this while
 * minimizing code duplication.
 *
 * This can also be set using CFLAGS.
 */
#ifndef MLD_CONFIG_PARAMETER_SET
#define MLD_CONFIG_PARAMETER_SET \
  44 /* Change this for different security strengths */
#endif

/**
 * MLD_CONFIG_FILE
 *
 * If defined, this is a header that will be included instead
 * of the default configuration file mldsa/mldsa_native_config.h.
 *
 * When you need to build mldsa-native in multiple configurations,
 * using varying MLD_CONFIG_FILE can be more convenient
 * than configuring everything through CFLAGS.
 *
 * To use, MLD_CONFIG_FILE _must_ be defined prior
 * to the inclusion of any mldsa-native headers. For example,
 * it can be set by passing `-DMLD_CONFIG_FILE="..."`
 * on the command line.
 */
/* No need to set this -- we _are_ already in a custom config */
/* #define MLD_CONFIG_FILE "mldsa_native_config.h" */

/**
 * MLD_CONFIG_NAMESPACE_PREFIX
 *
 * The prefix to use to namespace global symbols from mldsa/.
 *
 * In a multi-level build, level-dependent symbols will
 * additionally be prefixed with the parameter set (44/65/87).
 *
 * This can also be set using CFLAGS.
 */
#define MLD_CONFIG_NAMESPACE_PREFIX mldsa

/**
 * MLD_CONFIG_MULTILEVEL_BUILD
 *
 * Set this if the build is part of a multi-level build supporting
 * multiple parameter sets.
 *
 * If you need only a single parameter set, keep this unset.
 *
 * To build mldsa-native with support for all parameter sets,
 * build it three times -- once per parameter set -- and set the
 * option MLD_CONFIG_MULTILEVEL_WITH_SHARED for exactly one of
 * them, and MLD_CONFIG_MULTILEVEL_NO_SHARED for the others.
 * MLD_CONFIG_MULTILEVEL_BUILD should be set for all of them.
 *
 * See examples/multilevel_build for an example.
 *
 * This can also be set using CFLAGS.
 */
/* #define MLD_CONFIG_MULTILEVEL_BUILD */

/**
 * MLD_CONFIG_EXTERNAL_API_QUALIFIER
 *
 * If set, this option provides an additional function
 * qualifier to be added to declarations of mldsa-native's
 * public API.
 *
 * The primary use case for this option are single-CU builds
 * where the public API exposed by mldsa-native is wrapped by
 * another API in the consuming application. In this case,
 * even mldsa-native's public API can be marked `static`.
 */
/* #define MLD_CONFIG_EXTERNAL_API_QUALIFIER */

/**
 * MLD_CONFIG_NO_KEYPAIR_API
 *
 * By default, mldsa-native includes support for generating key
 * pairs. If you don't need this, set MLD_CONFIG_NO_KEYPAIR_API
 * to exclude keypair, keypair_internal,
 * pk_from_sk, and all internal APIs only needed by
 * those functions.
 */
/* #define MLD_CONFIG_NO_KEYPAIR_API */

/**
 * MLD_CONFIG_NO_SIGN_API
 *
 * By default, mldsa-native includes support for creating
 * signatures. If you don't need this, set MLD_CONFIG_NO_SIGN_API
 * to exclude signature,
 * signature_extmu, signature_internal,
 * signature_pre_hash_internal,
 * signature_pre_hash_shake256, and all internal APIs
 * only needed by those functions.
 */
/* #define MLD_CONFIG_NO_SIGN_API */

/**
 * MLD_CONFIG_NO_VERIFY_API
 *
 * By default, mldsa-native includes support for verifying
 * signatures. If you don't need this, set
 * MLD_CONFIG_NO_VERIFY_API to exclude verify,
 * verify_extmu, verify_internal,
 * verify_pre_hash_internal,
 * verify_pre_hash_shake256, and all internal APIs
 * only needed by those functions.
 */
/* #define MLD_CONFIG_NO_VERIFY_API */

/**
 * MLD_CONFIG_CORE_API_ONLY
 *
 * Set this to remove all public APIs except
 * keypair_internal, signature_internal,
 * and verify_internal.
 */
/* #define MLD_CONFIG_CORE_API_ONLY */

/**
 * MLD_CONFIG_NO_RANDOMIZED_API
 *
 * If this option is set, mldsa-native will be built without the
 * randomized API functions (keypair,
 * signature, and signature_extmu).
 * This allows users to build mldsa-native without providing a
 * randombytes() implementation if they only need the
 * internal deterministic API
 * (keypair_internal, signature_internal).
 *
 * @note This option is incompatible with MLD_CONFIG_KEYGEN_PCT
 * as the current PCT implementation requires
 * signature().
 */
/* #define MLD_CONFIG_NO_RANDOMIZED_API */

/**
 * MLD_CONFIG_CONSTANTS_ONLY
 *
 * If you only need the size constants (MLDSA_PUBLICKEYBYTES, etc.)
 * but no function declarations, set MLD_CONFIG_CONSTANTS_ONLY.
 *
 * This only affects the public header mldsa_native.h, not
 * the implementation.
 */
/* #define MLD_CONFIG_CONSTANTS_ONLY */

/**
 * MLD_CONFIG_KEYGEN_PCT
 *
 * Compliance with @[FIPS140_3_IG, p.87] requires a
 * Pairwise Consistency Test (PCT) to be carried out on a freshly
 * generated keypair before it can be exported.
 *
 * Set this option if such a check should be implemented.
 * In this case, keypair_internal and
 * keypair will return MLD_ERR_PCT_FAIL if the
 * PCT failed.
 *
 * @note This feature will drastically lower the performance of
 * key generation.
 *
 * @note This option is incompatible with MLD_CONFIG_NO_SIGN_API
 * and MLD_CONFIG_NO_VERIFY_API as the current PCT implementation
 * requires signature() and verify().
 */
/* #define MLD_CONFIG_KEYGEN_PCT */

/**
 * MLD_CONFIG_CONTEXT_PARAMETER
 *
 * Set this to add a caller-supplied context parameter to the public API
 * functions, which is then forwarded unchanged to the custom callbacks
 * (allocation, and signing hooks below).
 *
 * When this option is set, every public API function gains a trailing
 * parameter
 *
 *   MLD_CONFIG_CONTEXT_PARAMETER_TYPE context
 *
 * as its last argument; its type is configured via
 * MLD_CONFIG_CONTEXT_PARAMETER_TYPE (see below). mldsa-native treats this
 * value as opaque: it never dereferences it and only passes it on to the
 * configurable hook macros. It is meant to carry per-caller state -- e.g. a
 * pointer to a memory pool for the allocation hooks, or the resume state for
 * the signing hooks -- into those hooks.
 *
 * When this option is unset (the default), no extra parameter is added and
 * the hook macros never receive a context argument.
 *
 * The hooks that receive the context are the allocation hooks (see
 * MLD_CONFIG_CUSTOM_ALLOC_FREE) and the signing hooks (see
 * MLD_CONFIG_SIGN_HOOK_RESUME / _ATTEMPT / _FINISH); each is documented with
 * its own option below.
 */
/* #define MLD_CONFIG_CONTEXT_PARAMETER */

/**
 * MLD_CONFIG_CONTEXT_PARAMETER_TYPE
 *
 * Set this to define the type of the context parameter added by
 * MLD_CONFIG_CONTEXT_PARAMETER. It can be any C type usable as a function
 * parameter, e.g. `void *` or a pointer to a caller-defined struct such as
 * `struct my_ctx *`.
 *
 * This option must be defined if and only if MLD_CONFIG_CONTEXT_PARAMETER is
 * defined; defining one without the other is a compile-time error.
 */
/* #define MLD_CONFIG_CONTEXT_PARAMETER_TYPE void* */

/**
 * MLD_CONFIG_REDUCE_RAM
 *
 * Set this to reduce RAM usage. This trades memory for performance.
 *
 * For expected memory usage, see the MLD_TOTAL_ALLOC_* constants defined in
 * mldsa_native.h.
 *
 * This option is useful for embedded systems with tight RAM constraints but
 * relaxed performance requirements.
 *
 */
/* #define MLD_CONFIG_REDUCE_RAM */
/******************************************************************************
 *
 * Build-only configuration options
 *
 * The remaining configurations only affect the build, not the API
 * described in mldsa_native.h.
 *
 *****************************************************************************/

/**
 * MLD_CONFIG_MULTILEVEL_WITH_SHARED
 *
 * This is for multi-level builds of mldsa-native only. If you
 * need only a single parameter set, keep this unset.
 *
 * If this is set, all MLD_CONFIG_PARAMETER_SET-independent
 * code will be included in the build, including code needed only
 * for other parameter sets.
 *
 * Example: mld_polyw1_pack_88 is only needed for
 * MLD_CONFIG_PARAMETER_SET == 44. Yet, if this option is set for a
 * build with MLD_CONFIG_PARAMETER_SET == 65/87, it would be included.
 *
 * To build mldsa-native with support for all parameter sets,
 * build it three times -- once per parameter set -- and set the
 * option MLD_CONFIG_MULTILEVEL_WITH_SHARED for exactly one of
 * them, and MLD_CONFIG_MULTILEVEL_NO_SHARED for the others.
 * MLD_CONFIG_MULTILEVEL_BUILD should be set for all of them.
 *
 * See examples/multilevel_build for an example.
 *
 * This can also be set using CFLAGS.
 */
/* #define MLD_CONFIG_MULTILEVEL_WITH_SHARED */

/**
 * MLD_CONFIG_MULTILEVEL_NO_SHARED
 *
 * This is for multi-level builds of mldsa-native only. If you
 * need only a single parameter set, keep this unset.
 *
 * If this is set, no MLD_CONFIG_PARAMETER_SET-independent code
 * will be included in the build.
 *
 * To build mldsa-native with support for all parameter sets,
 * build it three times -- once per parameter set -- and set the
 * option MLD_CONFIG_MULTILEVEL_WITH_SHARED for exactly one of
 * them, and MLD_CONFIG_MULTILEVEL_NO_SHARED for the others.
 * MLD_CONFIG_MULTILEVEL_BUILD should be set for all of them.
 *
 * See examples/multilevel_build for an example.
 *
 * This can also be set using CFLAGS.
 */
/* #define MLD_CONFIG_MULTILEVEL_NO_SHARED */

/**
 * MLD_CONFIG_MONOBUILD_KEEP_SHARED_HEADERS
 *
 * This is only relevant for single compilation unit (SCU)
 * builds of mldsa-native. In this case, it determines whether
 * directives defined in parameter-set-independent headers should
 * be #undef'ined or not at the end of the SCU file. This is
 * needed in multilevel builds.
 *
 * See examples/multilevel_build_native for an example.
 *
 * This can also be set using CFLAGS.
 */
/* #define MLD_CONFIG_MONOBUILD_KEEP_SHARED_HEADERS */

/**
 * MLD_CONFIG_USE_NATIVE_BACKEND_ARITH
 *
 * Determines whether a native arithmetic backend should be used.
 *
 * The arithmetic backend covers performance-critical functions
 * such as the number-theoretic transform (NTT).
 *
 * If this option is unset, the C backend will be used.
 *
 * If this option is set, the arithmetic backend to be used is
 * determined by MLD_CONFIG_ARITH_BACKEND_FILE: If the latter is
 * unset, the default backend for your target architecture
 * will be used. If set, it must be the name of a backend metadata
 * file.
 *
 * This can also be set using CFLAGS.
 */
#if !defined(MLD_CONFIG_USE_NATIVE_BACKEND_ARITH)
/* #define MLD_CONFIG_USE_NATIVE_BACKEND_ARITH */
#endif

/**
 * MLD_CONFIG_ARITH_BACKEND_FILE
 *
 * The arithmetic backend to use.
 *
 * If MLD_CONFIG_USE_NATIVE_BACKEND_ARITH is unset, this option
 * is ignored.
 *
 * If MLD_CONFIG_USE_NATIVE_BACKEND_ARITH is set, this option must
 * either be undefined or the filename of an arithmetic backend.
 * If unset, the default backend will be used.
 *
 * This can be set using CFLAGS.
 */
#if defined(MLD_CONFIG_USE_NATIVE_BACKEND_ARITH) && \
    !defined(MLD_CONFIG_ARITH_BACKEND_FILE)
#define MLD_CONFIG_ARITH_BACKEND_FILE "native/meta.h"
#endif

/**
 * MLD_CONFIG_USE_NATIVE_BACKEND_FIPS202
 *
 * Determines whether a native FIPS202 backend should be used.
 *
 * The FIPS202 backend covers 1x/2x/4x-fold Keccak-f1600, which is
 * the performance bottleneck of SHA3 and SHAKE.
 *
 * If this option is unset, the C backend will be used.
 *
 * If this option is set, the FIPS202 backend to be used is
 * determined by MLD_CONFIG_FIPS202_BACKEND_FILE: If the latter is
 * unset, the default backend for your target architecture
 * will be used. If set, it must be the name of a backend metadata
 * file.
 *
 * This can also be set using CFLAGS.
 */
#if !defined(MLD_CONFIG_USE_NATIVE_BACKEND_FIPS202)
/* #define MLD_CONFIG_USE_NATIVE_BACKEND_FIPS202 */
#endif

/**
 * MLD_CONFIG_FIPS202_BACKEND_FILE
 *
 * The FIPS-202 backend to use.
 *
 * If MLD_CONFIG_USE_NATIVE_BACKEND_FIPS202 is set, this option
 * must either be undefined or the filename of a FIPS202 backend.
 * If unset, the default backend will be used.
 *
 * This can be set using CFLAGS.
 */
#if defined(MLD_CONFIG_USE_NATIVE_BACKEND_FIPS202) && \
    !defined(MLD_CONFIG_FIPS202_BACKEND_FILE)
#define MLD_CONFIG_FIPS202_BACKEND_FILE "fips202/native/auto.h"
#endif

/**
 * MLD_CONFIG_FIPS202_CUSTOM_HEADER
 *
 * Custom header to use for FIPS-202
 *
 * This should only be set if you intend to use a custom
 * FIPS-202 implementation, different from the one shipped
 * with mldsa-native.
 *
 * If set, it must be the name of a file serving as the
 * replacement for mldsa/src/fips202/fips202.h, and exposing
 * the same API (see FIPS202.md).
 */
/* #define MLD_CONFIG_FIPS202_CUSTOM_HEADER "SOME_FILE.h" */

/**
 * MLD_CONFIG_FIPS202X4_CUSTOM_HEADER
 *
 * Custom header to use for FIPS-202-X4
 *
 * This should only be set if you intend to use a custom
 * FIPS-202 implementation, different from the one shipped
 * with mldsa-native.
 *
 * If set, it must be the name of a file serving as the
 * replacement for mldsa/src/fips202/fips202x4.h, and exposing
 * the same API (see FIPS202.md).
 */
/* #define MLD_CONFIG_FIPS202X4_CUSTOM_HEADER "SOME_FILE.h" */

/**
 * MLD_CONFIG_CUSTOM_ZEROIZE
 *
 * In compliance with @[FIPS204, Section 3.6.3], mldsa-native zeroizes
 * intermediate buffers before returning from function calls. By default,
 * those buffers are allocated from the stack; if MLD_CONFIG_CUSTOM_ALLOC_FREE
 * is set, they are (mostly -- few exceptions remain at present) allocated from
 * the configured custom allocator.
 *
 * mldsa-native also zeroizes caller-owned output buffers as needed to uphold
 * the API convention that outputs be either unmodified or zeroized upon
 * failure.
 *
 * Set this option and define `mld_zeroize` if you want to use a custom
 * method to zeroize intermediate and output buffers.
 *
 * The default implementation uses SecureZeroMemory on Windows and a
 * memset + compiler barrier otherwise. If neither of those is available on
 * the target platform, compilation will fail, and you will need to use
 * MLD_CONFIG_CUSTOM_ZEROIZE to provide a custom implementation of
 * `mld_zeroize()`.
 *
 * @warning
 *   The zeroization conducted by mldsa-native reduces the likelihood of data
 *   leaking on the stack or custom allocators, but it does not eliminate it.
 *   For example, the C standard makes no guarantee about where a compiler
 *   allocates local structures and whether/where it makes copies of them.
 *   Also, in addition to entire structures, there may also be potentially
 *   exploitable leakage of individual values on the stack. If you need
 *   bullet-proof zeroization of the stack, you need to consider additional
 *   measures instead of what this feature provides. In this case, you can
 *   set mld_zeroize to a no-op. Note that in this case you are also responsible
 *   for zeroizing output buffers upon failure.
 */
/* #define MLD_CONFIG_CUSTOM_ZEROIZE
   #if !defined(__ASSEMBLER__)
   #include <stdint.h>
   static MLD_INLINE void mld_zeroize(void *ptr, size_t len)
   {
       ... your implementation ...
   }
   #endif
*/

/**
 * MLD_CONFIG_CUSTOM_RANDOMBYTES
 *
 * mldsa-native does not provide a secure randombytes
 * implementation. Such an implementation has to be provided by
 * the consumer.
 *
 * If this option is not set, mldsa-native expects a function
 * int randombytes(uint8_t *out, size_t outlen).
 *
 * Set this option and define `mld_randombytes` if you want to
 * use a custom method to sample randombytes with a different name
 * or signature.
 */
/* #define MLD_CONFIG_CUSTOM_RANDOMBYTES
   #if !defined(__ASSEMBLER__)
   #include <stdint.h>
   static MLD_INLINE int mld_randombytes(uint8_t *ptr, size_t len)
   {
       ... your implementation ...
       return 0;
   }
   #endif
*/

/**
 * MLD_CONFIG_CUSTOM_CAPABILITY_FUNC
 *
 * mldsa-native backends may rely on specific hardware features.
 * Those backends will only be included in an mldsa-native build
 * if support for the respective features is enabled at
 * compile-time. However, when building for a heterogeneous set
 * of CPUs to run the resulting binary/library on, feature
 * detection at _runtime_ is needed to decide whether a backend
 * can be used or not.
 *
 * Set this option and define `mld_sys_check_capability` if you
 * want to use a custom method to dispatch between implementations.
 *
 * Return value 1 indicates that a capability is supported.
 * Return value 0 indicates that a capability is not supported.
 *
 * If this option is not set, mldsa-native uses compile-time
 * feature detection only to decide which backend to use.
 *
 * If you compile mldsa-native on a system with different
 * capabilities than the system that the resulting binary/library
 * will be run on, you must use this option.
 */
/* #define MLD_CONFIG_CUSTOM_CAPABILITY_FUNC
   #if !defined(__ASSEMBLER__)
   static MLD_INLINE int mld_sys_check_capability(mld_sys_cap cap)
   {
       ... your implementation ...
   }
   #endif
*/

/**
 * MLD_CONFIG_CUSTOM_ALLOC_FREE
 *
 * Set this option and define `MLD_CUSTOM_ALLOC` and
 * `MLD_CUSTOM_FREE` if you want to use custom allocation for
 * large local structures or buffers.
 *
 * By default, all buffers/structures are allocated on the stack.
 * If this option is set, most of them will be allocated via
 * MLD_CUSTOM_ALLOC.
 *
 * Parameters to MLD_CUSTOM_ALLOC:
 * - T* v: Target pointer to declare.
 * - T: Type of structure to be allocated
 * - N: Number of elements to be allocated.
 *
 * Parameters to MLD_CUSTOM_FREE:
 * - T* v: Target pointer to free. May be NULL.
 * - T: Type of structure to be freed.
 * - N: Number of elements to be freed.
 *
 * If MLD_CONFIG_CONTEXT_PARAMETER is set, both macros receive the
 * context as a fourth parameter, e.g. MLD_CUSTOM_ALLOC(v, T, N, context):
 * - context: The context passed to the public API function, of type
 *   MLD_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @note Even if this option is set, some allocations further down
 * the call stack will still be made from the stack. Those will
 * likely be added to the scope of this option in the future.
 *
 * @note MLD_CUSTOM_ALLOC need not guarantee a successful
 * allocation nor include error handling. Upon failure, the
 * target pointer should simply be set to NULL. The calling
 * code will handle this case and invoke MLD_CUSTOM_FREE.
 */
/* #define MLD_CONFIG_CUSTOM_ALLOC_FREE
   #if !defined(__ASSEMBLER__)
   #include <stdlib.h>
   #define MLD_CUSTOM_ALLOC(v, T, N)                              \
     T* (v) = (T *)aligned_alloc(MLD_DEFAULT_ALIGN,               \
                                 MLD_ALIGN_UP(sizeof(T) * (N)))
   #define MLD_CUSTOM_FREE(v, T, N) free(v)
   #endif
*/

/**
 * MLD_CONFIG_CUSTOM_MEMCPY
 *
 * Set this option and define `mld_memcpy` if you want to
 * use a custom method to copy memory instead of the standard
 * library memcpy function.
 *
 * The custom implementation must have the same signature and
 * behavior as the standard memcpy function:
 * void *mld_memcpy(void *dest, const void *src, size_t n)
 */
/* #define MLD_CONFIG_CUSTOM_MEMCPY
   #if !defined(__ASSEMBLER__)
   #include <stdint.h>
   static MLD_INLINE void *mld_memcpy(void *dest, const void *src, size_t n)
   {
       ... your implementation ...
   }
   #endif
*/

/**
 * MLD_CONFIG_CUSTOM_MEMSET
 *
 * Set this option and define `mld_memset` if you want to
 * use a custom method to set memory instead of the standard
 * library memset function.
 *
 * The custom implementation must have the same signature and
 * behavior as the standard memset function:
 * void *mld_memset(void *s, int c, size_t n)
 */
/* #define MLD_CONFIG_CUSTOM_MEMSET
   #if !defined(__ASSEMBLER__)
   #include <stdint.h>
   static MLD_INLINE void *mld_memset(void *s, int c, size_t n)
   {
       ... your implementation ...
   }
   #endif
*/

/**
 * MLD_CONFIG_INTERNAL_API_QUALIFIER
 *
 * If set, this option provides an additional qualifier
 * to be added to declarations of internal API functions and data.
 *
 * The primary use case for this option are single-CU builds,
 * in which case this option can be set to `static`.
 */
#define MLD_CONFIG_INTERNAL_API_QUALIFIER static

/**
 * MLD_CONFIG_CT_TESTING_ENABLED
 *
 * If set, mldsa-native annotates data as secret / public using
 * valgrind's annotations VALGRIND_MAKE_MEM_UNDEFINED and
 * VALGRIND_MAKE_MEM_DEFINED, enabling various checks for secret-
 * dependent control flow of variable time execution (depending
 * on the exact version of valgrind installed).
 */
/* #define MLD_CONFIG_CT_TESTING_ENABLED */

/**
 * MLD_CONFIG_NO_ASM
 *
 * If this option is set, mldsa-native will be built without
 * use of native code or inline assembly.
 *
 * By default, inline assembly is used to implement value barriers.
 * Without inline assembly, mldsa-native will use a global volatile
 * 'opt blocker' instead; see ct.h.
 *
 * Inline assembly is also used to implement a secure zeroization
 * function on non-Windows platforms. If this option is set and
 * the target platform is not Windows, you MUST set
 * MLD_CONFIG_CUSTOM_ZEROIZE and provide a custom zeroization
 * function.
 *
 * If this option is set, MLD_CONFIG_USE_NATIVE_BACKEND_FIPS202 and
 * MLD_CONFIG_USE_NATIVE_BACKEND_ARITH will be ignored, and no
 * native backends will be used.
 */
/* #define MLD_CONFIG_NO_ASM */

/**
 * MLD_CONFIG_NO_ASM_VALUE_BARRIER
 *
 * If this option is set, mldsa-native will be built without
 * use of native code or inline assembly for value barriers.
 *
 * By default, inline assembly (if available) is used to implement
 * value barriers.
 * Without inline assembly, mldsa-native will use a global volatile
 * 'opt blocker' instead; see ct.h.
 */
/* #define MLD_CONFIG_NO_ASM_VALUE_BARRIER */

/**
 * MLD_CONFIG_KEYGEN_PCT_BREAKAGE_TEST
 *
 * If this option is set, the user must provide a runtime
 * function `static inline int mld_break_pct() { ... }` to
 * indicate whether the PCT should be made fail.
 *
 * This option only has an effect if MLD_CONFIG_KEYGEN_PCT is set.
 */
/* #define MLD_CONFIG_KEYGEN_PCT_BREAKAGE_TEST
   #if !defined(__ASSEMBLER__)
   static MLD_INLINE int mld_break_pct(void)
   {
       ... return 0/1 depending on whether PCT should be broken ...
   }
   #endif
*/

/**
 * MLD_CONFIG_MAX_SIGNING_ATTEMPTS
 *
 * Upper bound on the number of rejection-sampling iterations
 * performed by ML-DSA signing (@[FIPS204, Algorithm 7]).
 *
 * If a valid signature is not produced within this many
 * attempts, signing returns MLD_ERR_SIGN_ATTEMPTS_EXHAUSTED.
 * This is useful in timing-sensitive environments that
 * require a deterministic worst-case bound on signing time.
 *
 * For FIPS 204 compliance, this value MUST be at least 821,
 * cf. @[FIPS204, Appendix C] and @[FIPS204_UPDATES], which is
 * chosen so that the signing failure rate is < 2^{-256}.
 *
 * Default: Largest possible value before internal counters
 * would overflow. This is larger than the FIPS204 bound.
 *
 * In particular, in the default configuration, the signing
 * failure rate is < 2^{-256}.
 */
/* #define MLD_CONFIG_MAX_SIGNING_ATTEMPTS 821 */

/**
 * MLD_CONFIG_SERIAL_FIPS202_ONLY
 *
 * Set this to use a FIPS202 implementation with global state
 * that supports only one active Keccak computation at a time
 * (e.g. some hardware accelerators).
 *
 * If this option is set, ML-DSA will use FIPS202 operations
 * serially, ensuring that only one SHAKE context is active
 * at any given time.
 *
 * This allows offloading Keccak computations to a hardware
 * accelerator that holds only a single Keccak state locally,
 * rather than requiring support for multiple concurrent
 * Keccak states.
 *
 * @note Depending on the target CPU, this may reduce
 * performance when using software FIPS202 implementations.
 * Only enable this when you have to.
 */
/* #define MLD_CONFIG_SERIAL_FIPS202_ONLY */

/**
 * Signing hooks: MLD_CONFIG_SIGN_HOOK_RESUME / _ATTEMPT / _FINISH
 *
 * Three optional, independent hooks into the ML-DSA signing rejection-sampling
 * loop. Each is enabled by defining the matching option, in which case the
 * integration must provide the corresponding function. If a hook needs
 * per-operation state, enable MLD_CONFIG_CONTEXT_PARAMETER; each hook then
 * receives the context passed to the public API function, of type
 * MLD_CONFIG_CONTEXT_PARAMETER_TYPE, as its last argument (`ctxt` below).
 *
 * @warning This feature is experimental. Its scope, configuration and
 *          function signatures may change at any time, including after v2.
 *
 * Enabling any of the hooks requires MLD_CONFIG_NO_RANDOMIZED_API (restricting
 * the public API to deterministic operations). This is because the restartable
 * signing as enabled by the signing hooks only produces the uninterrupted
 * signature when the randomness is fixed across calls. A logging-only use
 * (attempt always returns 0; resume/finish merely observe) would be safe with
 * the randomized API too, but for now the requirement is imposed uniformly on
 * all three hooks.
 *
 * Note: Randomized signing is a shim wrapper around deterministic signing, and
 * all helper functions you need to build it are exposed publicly. Thus, if you
 * need a restartable, randomized signing operation, you can build your own by
 * replicating the logic and adding the RNG seed to the restart context. In this
 * case, please also consider letting the mldsa-native maintainers know of your
 * need for randomized, restartable signing, so the feature can be appropriately
 * prioritized.
 *
 * - MLD_CONFIG_SIGN_HOOK_ATTEMPT: int mld_sign_hook_attempt(attempt[, ctxt])
 *   Called before each attempt. Returns 0 to proceed, or non-zero to pause:
 *   signing then returns MLD_ERR_SIGNING_PAUSED with `attempt` as the resume
 *   point (needs MLD_CONFIG_SIGN_HOOK_RESUME to resume; otherwise just aborts).
 *   Always returning 0 makes it a logging/benchmarking hook.
 *
 * - MLD_CONFIG_SIGN_HOOK_RESUME: uint16_t mld_sign_hook_resume([ctxt])
 *   Returns the attempt to resume from (0 for a fresh operation), i.e. the one
 *   recorded when a previous call paused.
 *
 * - MLD_CONFIG_SIGN_HOOK_FINISH: void mld_sign_hook_finish(attempt[, ctxt])
 *   Called on success with the succeeding attempt. Observe-only.
 *
 * When an option is unset, the hook is a no-op (resume to 0, attempt proceeds),
 * i.e. ordinary one-shot signing.
 *
 * Independent of MLD_CONFIG_MAX_SIGNING_ATTEMPTS, which is a static upper bound
 * on the number of signing attempts.
 *
 * See test/src/test_sign_hook.c for a worked example using all three.
 */
/* #define MLD_CONFIG_SIGN_HOOK_RESUME
   #define MLD_CONFIG_SIGN_HOOK_ATTEMPT
   #define MLD_CONFIG_SIGN_HOOK_FINISH
   #if !defined(__ASSEMBLER__)
   #include <stdint.h>
   static MLD_INLINE uint16_t mld_sign_hook_resume(void)
   {
       ... return the attempt to resume from ...
   }
   static MLD_INLINE int mld_sign_hook_attempt(uint16_t attempt)
   {
       ... return non-zero to pause here; for resume, store attempt ...
       return 0;
   }
   static MLD_INLINE void mld_sign_hook_finish(uint16_t attempt)
   {
       ... mark the operation complete (attempt = successful attempt) ...
   }
   #endif
*/

/*************************  Config internals  ********************************/

/* Default namespace
 *
 * Don't change this. If you need a different namespace, re-define
 * MLD_CONFIG_NAMESPACE_PREFIX above instead, and remove the following.
 *
 * The default MLDSA namespace is
 *
 *   PQCP_MLDSA_NATIVE_MLDSA<LEVEL>_
 *
 * e.g., PQCP_MLDSA_NATIVE_MLDSA44_
 */

#if defined(MLD_CONFIG_MULTILEVEL_BUILD)
/* In a multi-level build the parameter set is appended by the namespacing
 * machinery, so the default prefix must not embed it. */
#define MLD_DEFAULT_NAMESPACE_PREFIX PQCP_MLDSA_NATIVE_MLDSA
#elif MLD_CONFIG_PARAMETER_SET == 44
#define MLD_DEFAULT_NAMESPACE_PREFIX PQCP_MLDSA_NATIVE_MLDSA44
#elif MLD_CONFIG_PARAMETER_SET == 65
#define MLD_DEFAULT_NAMESPACE_PREFIX PQCP_MLDSA_NATIVE_MLDSA65
#elif MLD_CONFIG_PARAMETER_SET == 87
#define MLD_DEFAULT_NAMESPACE_PREFIX PQCP_MLDSA_NATIVE_MLDSA87
#endif

#endif /* !MLD_CONFIG_H */

/* ---- mldsa_native/mldsa_native.h ---- */
/*
 * Copyright (c) The mldsa-native project authors
 * SPDX-License-Identifier: Apache-2.0 OR ISC OR MIT
 */

/* References
 * ==========
 *
 * - [FIPS204]
 *   FIPS 204 Module-Lattice-Based Digital Signature Standard
 *   National Institute of Standards and Technology
 *   https://csrc.nist.gov/pubs/fips/204/final
 */

#ifndef MLD_H
#define MLD_H

/*
 * Public API for mldsa-native
 *
 * This header defines the public API of a single build of mldsa-native.
 *
 * Make sure the configuration file is in the include path
 * (this is "mldsa_native_config.h" by default, or MLD_CONFIG_FILE if defined).
 *
 * # API conventions
 *
 * Conventions shared by all functions below (return values, pointer validity,
 * buffer overlap, output buffers on error) are documented in
 * API-CONVENTIONS.md. In particular, buffers passed to the same function must
 * not overlap.
 *
 * # Multi-level builds
 *
 * This header specifies a build of mldsa-native for a fixed security level.
 * If you need multiple security levels, leave the security level unspecified
 * in the configuration file and include this header multiple times, setting
 * MLD_CONFIG_PARAMETER_SET accordingly for each, and #undef'ing the MLD_H
 * guard to allow multiple inclusions.
 *
 * In this case, the configuration file must also set
 * MLD_CONFIG_MULTILEVEL_BUILD. Without it, the parameter set is not appended
 * to the namespace prefix and all inclusions declare the same symbol names.
 */

/******************************* Key sizes ************************************/

/* Sizes of cryptographic material, per parameter set */
/* See mldsa/src/params.h for the arithmetic expressions giving rise to these */
/* check-magic: off */
#define MLDSA44_SECRETKEYBYTES 2560
#define MLDSA44_PUBLICKEYBYTES 1312
#define MLDSA44_BYTES 2420

#define MLDSA65_SECRETKEYBYTES 4032
#define MLDSA65_PUBLICKEYBYTES 1952
#define MLDSA65_BYTES 3309

#define MLDSA87_SECRETKEYBYTES 4896
#define MLDSA87_PUBLICKEYBYTES 2592
#define MLDSA87_BYTES 4627
/* check-magic: on */

/* Size of seed and randomness in bytes (level-independent) */
#define MLDSA_SEEDBYTES 32
#define MLDSA44_SEEDBYTES MLDSA_SEEDBYTES
#define MLDSA65_SEEDBYTES MLDSA_SEEDBYTES
#define MLDSA87_SEEDBYTES MLDSA_SEEDBYTES

/* Size of CRH output in bytes (level-independent) */
#define MLDSA_CRHBYTES 64
#define MLDSA44_CRHBYTES MLDSA_CRHBYTES
#define MLDSA65_CRHBYTES MLDSA_CRHBYTES
#define MLDSA87_CRHBYTES MLDSA_CRHBYTES

/* Size of TR in bytes (level-independent)
 *
 * TR = SHAKE256(pk, 64) is the hash of the public key. Callers of the
 * external-mu API (signature_extmu / verify_extmu) that compute the message
 * representative mu = SHAKE256(TR || M', MLDSA_CRHBYTES) themselves -- e.g. to
 * sign or verify a message that is too large or streamed to hold in memory --
 * need this constant to size the TR buffer. */
#define MLDSA_TRBYTES 64
#define MLDSA44_TRBYTES MLDSA_TRBYTES
#define MLDSA65_TRBYTES MLDSA_TRBYTES
#define MLDSA87_TRBYTES MLDSA_TRBYTES

/* Size of randomness for signing in bytes (level-independent) */
#define MLDSA_RNDBYTES 32
#define MLDSA44_RNDBYTES MLDSA_RNDBYTES
#define MLDSA65_RNDBYTES MLDSA_RNDBYTES
#define MLDSA87_RNDBYTES MLDSA_RNDBYTES

/* Sizes of cryptographic material, as a function of LVL=44,65,87 */
#define MLDSA_SECRETKEYBYTES_(LVL) MLDSA##LVL##_SECRETKEYBYTES
#define MLDSA_PUBLICKEYBYTES_(LVL) MLDSA##LVL##_PUBLICKEYBYTES
#define MLDSA_BYTES_(LVL) MLDSA##LVL##_BYTES
#define MLDSA_SECRETKEYBYTES(LVL) MLDSA_SECRETKEYBYTES_(LVL)
#define MLDSA_PUBLICKEYBYTES(LVL) MLDSA_PUBLICKEYBYTES_(LVL)
#define MLDSA_BYTES(LVL) MLDSA_BYTES_(LVL)

/****************************** Error codes ***********************************/

/* Generic failure condition, reserved for failures not covered by a more
 * specific error code. */
#define MLD_ERR_FAIL (-1)
/* An allocation failed. This can only happen if MLD_CONFIG_CUSTOM_ALLOC_FREE
 * is defined and the provided MLD_CUSTOM_ALLOC can fail. */
#define MLD_ERR_OUT_OF_MEMORY (-2)
/* An RNG failure occurred. Might be due to insufficient entropy or
 * system misconfiguration. */
#define MLD_ERR_RNG_FAIL (-3)
/* The signing rejection-sampling loop exceeded
 * MLD_CONFIG_MAX_SIGNING_ATTEMPTS iterations without producing a valid
 * signature. With a FIPS 204 Appendix C compliant bound (>= 821) this
 * has probability < 2^-256. */
#define MLD_ERR_SIGN_ATTEMPTS_EXHAUSTED (-4)
/* Signing was paused before completing, at the request of a caller-provided
 * MLD_CONFIG_SIGN_HOOK_ATTEMPT hook (see mldsa_native_config.h). The caller
 * resumes by re-invoking signing with the same inputs; the attempt hook,
 * together with MLD_CONFIG_SIGN_HOOK_RESUME, decides where to continue. */
#define MLD_ERR_SIGNING_PAUSED (-5)
/* Signature verification failed: the signature is not valid for the given
 * message and public key. Returned by the verification API. */
#define MLD_ERR_INVALID_SIGNATURE (-6)
/* Secret key validation failed: the secret key is malformed or internally
 * inconsistent. Returned by pk_from_sk. */
#define MLD_ERR_INVALID_KEY (-7)
/* The Pairwise Consistency Test failed. Only possible when
 * MLD_CONFIG_KEYGEN_PCT is enabled; signals that the freshly generated key
 * pair failed its sign/verify self-test. */
#define MLD_ERR_PCT_FAIL (-8)
/* An argument was invalid, e.g. an unsupported pre-hash algorithm or a context
 * string longer than 255 bytes. */
#define MLD_ERR_INVALID_ARG (-9)

/****************************** Configuration *********************************/

/* You need to make sure the config file is in the include path. */
#if defined(MLD_CONFIG_FILE)
#include MLD_CONFIG_FILE
#else
#endif

/* Hash algorithm constants for domain separation */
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

/* Maximum formatted domain separation message length */
#define MLD_DOMAIN_SEPARATION_MAX_BYTES (2 + 255 + 11 + 64)

/********************* Namespacing and Qualifiers *****************************/

#if !defined(MLD_CONFIG_CONSTANTS_ONLY)

#define MLD_API_CONCAT_(x, y) x##y
#define MLD_API_CONCAT(x, y) MLD_API_CONCAT_(x, y)
#define MLD_API_CONCAT_UNDERSCORE(x, y) MLD_API_CONCAT(MLD_API_CONCAT(x, _), y)

/* Namespace prefix for the public API symbols. For multi-level builds, the
 * parameter set is appended to disambiguate the security levels. */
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

/****************************** Function API **********************************/

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

#if !defined(MLD_CONFIG_NO_KEYPAIR_API)
/**
 * Generate a public-private key pair from a seed.
 *
 * When MLD_CONFIG_KEYGEN_PCT is set, performs a Pairwise Consistency Test
 * (PCT) as required by FIPS 140-3 IG.
 *
 * @warning The seed must be generated by a cryptographically secure random
 *          number generator.
 *
 * @spec{Implements @[FIPS204, Algorithm 6, ML-DSA.KeyGen_internal].}
 *
 * @param[out] pk      Output public key.
 * @param[out] sk      Output private key.
 * @param[in]  seed    Input random seed.
 * @param      context Application context. Only present when
 *                     MLD_CONFIG_CONTEXT_PARAMETER is defined; type set by
 *                     MLD_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @retval 0                               Success.
 * @retval MLD_ERR_OUT_OF_MEMORY           MLD_CONFIG_CUSTOM_ALLOC_FREE was
 *                                         used and an allocation via
 *                                         MLD_CUSTOM_ALLOC returned NULL.
 * @retval MLD_ERR_RNG_FAIL                Random number generation failed
 *                                         during the PCT. Only possible when
 *                                         MLD_CONFIG_KEYGEN_PCT is enabled.
 * @retval MLD_ERR_SIGNING_PAUSED          The PCT's signing step was paused by
 *                                         a MLD_CONFIG_SIGN_HOOK_ATTEMPT hook.
 *                                         This should currently never happen:
 *                                         signing hooks require
 *                                         MLD_CONFIG_NO_RANDOMIZED_API, which
 *                                         is incompatible with
 *                                         MLD_CONFIG_KEYGEN_PCT, so the two
 *                                         cannot be enabled simultaneously.
 * @retval MLD_ERR_PCT_FAIL                MLD_CONFIG_KEYGEN_PCT is enabled and
 *                                         the PCT check failed.
 */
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
/**
 * Generate a public-private key pair.
 *
 * When MLD_CONFIG_KEYGEN_PCT is set, performs a Pairwise Consistency Test
 * (PCT) as required by FIPS 140-3 IG.
 *
 * @spec{Implements @[FIPS204, Algorithm 1, ML-DSA.KeyGen].}
 *
 * @param[out] pk      Output public key.
 * @param[out] sk      Output private key.
 * @param      context Application context. Only present when
 *                     MLD_CONFIG_CONTEXT_PARAMETER is defined; type set by
 *                     MLD_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @retval 0                               Success.
 * @retval MLD_ERR_OUT_OF_MEMORY           MLD_CONFIG_CUSTOM_ALLOC_FREE was
 *                                         used and an allocation via
 *                                         MLD_CUSTOM_ALLOC returned NULL.
 * @retval MLD_ERR_RNG_FAIL                Random number generation failed.
 * @retval MLD_ERR_SIGNING_PAUSED          The PCT's signing step was paused by
 *                                         a MLD_CONFIG_SIGN_HOOK_ATTEMPT hook.
 *                                         This should currently never happen:
 *                                         signing hooks require
 *                                         MLD_CONFIG_NO_RANDOMIZED_API, which
 *                                         is incompatible with
 *                                         MLD_CONFIG_KEYGEN_PCT, so the two
 *                                         cannot be enabled simultaneously.
 * @retval MLD_ERR_PCT_FAIL                MLD_CONFIG_KEYGEN_PCT is enabled and
 *                                         the PCT check failed.
 */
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
#endif /* !MLD_CONFIG_NO_RANDOMIZED_API */
#endif /* !MLD_CONFIG_CORE_API_ONLY */
#endif /* !MLD_CONFIG_NO_KEYPAIR_API */

#if !defined(MLD_CONFIG_NO_SIGN_API)
/**
 * Compute signature using a caller-supplied random seed and prefix.
 *
 * On error (non-zero return value), the signature buffer sig is zeroized.
 *
 * @spec{Implements @[FIPS204, Algorithm 7, ML-DSA.Sign_internal].}
 *
 * @warning This function does not perform secret key validation.
 *          Callers importing serialized keys can use pk_from_sk
 *          to validate them before signing.
 *
 * @param[out] sig        Pointer to buffer to hold the generated signature of
 *                        MLDSA_BYTES(MLD_CONFIG_PARAMETER_SET) bytes.
 * @param[in]  m          Pointer to message to be signed (when
 *                        externalmu == 0), or to a precomputed
 *                        message representative mu (when externalmu != 0).
 * @param      mlen       Length of m. Must equal MLDSA_CRHBYTES when
 *                        externalmu != 0.
 * @param[in]  pre        Pointer to prefix string. May be NULL if
 *                        prelen == 0. Ignored when externalmu != 0.
 * @param      prelen     Length of prefix string. Ignored when
 *                        externalmu != 0.
 * @param[in]  rnd        Random seed.
 * @param[in]  sk         Bit-packed secret key; assumed to be valid.
 * @param      externalmu 0: m/mlen is the raw message; mu = H(tr, pre, m) is
 *                        computed internally.
 *                        non-zero: m points to a precomputed mu of
 *                        MLDSA_CRHBYTES bytes; pre/prelen unused.
 * @param      context    Application context. Only present when
 *                        MLD_CONFIG_CONTEXT_PARAMETER is defined; type set by
 *                        MLD_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @retval 0                               Success.
 * @retval MLD_ERR_OUT_OF_MEMORY           MLD_CONFIG_CUSTOM_ALLOC_FREE was
 *                                         used and an allocation via
 *                                         MLD_CUSTOM_ALLOC returned NULL.
 * @retval MLD_ERR_SIGN_ATTEMPTS_EXHAUSTED The rejection-sampling loop exceeded
 *                                         MLD_CONFIG_MAX_SIGNING_ATTEMPTS
 *                                         iterations.
 * @retval MLD_ERR_SIGNING_PAUSED          A MLD_CONFIG_SIGN_HOOK_ATTEMPT hook
 *                                         paused signing; re-invoke to resume.
 */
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
/**
 * Compute signature. This function implements the randomized variant of
 * ML-DSA. If you require the deterministic variant, use
 * signature_internal directly.
 *
 * @spec{Implements @[FIPS204, Algorithm 2, ML-DSA.Sign].}
 *
 * @warning This function does not perform secret key validation.
 *          Callers importing serialized keys can use pk_from_sk
 *          to validate them before signing.
 *
 * @param[out] sig     Pointer to buffer to hold the generated signature of
 *                     MLDSA_BYTES(MLD_CONFIG_PARAMETER_SET) bytes.
 * @param[in]  m       Pointer to message to be signed. May be NULL if
 *                     mlen == 0.
 * @param      mlen    Length of message.
 * @param[in]  ctx     Pointer to context string. May be NULL if ctxlen == 0.
 * @param      ctxlen  Length of context string. Should be <= 255.
 * @param[in]  sk      Bit-packed secret key; assumed to be valid.
 * @param      context Application context. Only present when
 *                     MLD_CONFIG_CONTEXT_PARAMETER is defined; type set by
 *                     MLD_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @retval 0                               Success.
 * @retval MLD_ERR_OUT_OF_MEMORY           MLD_CONFIG_CUSTOM_ALLOC_FREE was
 *                                         used and an allocation via
 *                                         MLD_CUSTOM_ALLOC returned NULL.
 * @retval MLD_ERR_RNG_FAIL                Random number generation failed.
 * @retval MLD_ERR_SIGN_ATTEMPTS_EXHAUSTED The rejection-sampling loop exceeded
 *                                         MLD_CONFIG_MAX_SIGNING_ATTEMPTS
 *                                         iterations.
 * @retval MLD_ERR_SIGNING_PAUSED          This should currently never happen:
 *                                         signing hooks require
 *                                         MLD_CONFIG_NO_RANDOMIZED_API, which
 *                                         removes this function.
 * @retval MLD_ERR_INVALID_ARG             The context string exceeded 255
 *                                         bytes.
 */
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

/**
 * Compute signature in "external mu" mode: the caller has already computed
 * the message representative mu = SHAKE256(tr || M', 64), where
 * tr = SHAKE256(pk, 64) and M' is the FIPS 204 formatted message (e.g.
 * 0x00 || ctxlen || ctx || msg for pure ML-DSA). This is useful when the
 * message is large or streamed and cannot be held in memory.
 *
 * @spec{Implements @[FIPS204, Algorithm 2, ML-DSA.Sign external mu variant].}
 *
 * @warning This function does not perform secret key validation.
 *          Callers importing serialized keys can use pk_from_sk
 *          to validate them before signing.
 *
 * @param[out] sig     Pointer to buffer to hold the generated signature of
 *                     MLDSA_BYTES(MLD_CONFIG_PARAMETER_SET) bytes.
 * @param[in]  mu      Precomputed message representative.
 * @param[in]  sk      Bit-packed secret key; assumed to be valid.
 * @param      context Application context. Only present when
 *                     MLD_CONFIG_CONTEXT_PARAMETER is defined; type set by
 *                     MLD_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @retval 0                               Success.
 * @retval MLD_ERR_OUT_OF_MEMORY           MLD_CONFIG_CUSTOM_ALLOC_FREE was
 *                                         used and an allocation via
 *                                         MLD_CUSTOM_ALLOC returned NULL.
 * @retval MLD_ERR_RNG_FAIL                Random number generation failed.
 * @retval MLD_ERR_SIGN_ATTEMPTS_EXHAUSTED The rejection-sampling loop exceeded
 *                                         MLD_CONFIG_MAX_SIGNING_ATTEMPTS
 *                                         iterations.
 * @retval MLD_ERR_SIGNING_PAUSED          This should currently never happen:
 *                                         signing hooks require
 *                                         MLD_CONFIG_NO_RANDOMIZED_API, which
 *                                         removes this function.
 */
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

#endif /* !MLD_CONFIG_NO_RANDOMIZED_API */
#endif /* !MLD_CONFIG_CORE_API_ONLY */
#endif /* !MLD_CONFIG_NO_SIGN_API */

#if !defined(MLD_CONFIG_NO_VERIFY_API)
/**
 * Verify signature. Internal API.
 *
 * @spec{Implements @[FIPS204, Algorithm 8, ML-DSA.Verify_internal].}
 *
 * @param[in] sig        Pointer to input signature of
 *                       MLDSA_BYTES(MLD_CONFIG_PARAMETER_SET) bytes.
 * @param[in] m          Pointer to message (when externalmu == 0), or to a
 *                       precomputed message representative mu (when
 *                       externalmu != 0).
 * @param     mlen       Length of m. Must equal MLDSA_CRHBYTES when
 *                       externalmu != 0.
 * @param[in] pre        Pointer to prefix string. May be NULL if prelen == 0.
 *                       Ignored when externalmu != 0.
 * @param     prelen     Length of prefix string. Ignored when externalmu != 0.
 * @param[in] pk         Bit-packed public key.
 * @param     externalmu 0: m/mlen is the raw message; mu = H(H(pk), pre, m) is
 *                       computed internally.
 *                       non-zero: m points to a precomputed mu of
 *                       MLDSA_CRHBYTES bytes; pre/prelen unused.
 * @param     context    Application context. Only present when
 *                       MLD_CONFIG_CONTEXT_PARAMETER is defined; type set by
 *                       MLD_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @retval 0                         Success.
 * @retval MLD_ERR_OUT_OF_MEMORY     MLD_CONFIG_CUSTOM_ALLOC_FREE was
 *                                   used and an allocation via
 *                                   MLD_CUSTOM_ALLOC returned NULL.
 * @retval MLD_ERR_INVALID_SIGNATURE Signature verification failed.
 */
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
/**
 * Verify signature.
 *
 * @spec{Implements @[FIPS204, Algorithm 3, ML-DSA.Verify].}
 *
 * @param[in] sig     Pointer to input signature of
 *                    MLDSA_BYTES(MLD_CONFIG_PARAMETER_SET) bytes.
 * @param[in] m       Pointer to message. May be NULL if mlen == 0.
 * @param     mlen    Length of message.
 * @param[in] ctx     Pointer to context string. May be NULL if ctxlen == 0.
 * @param     ctxlen  Length of context string.
 * @param[in] pk      Bit-packed public key.
 * @param     context Application context. Only present when
 *                    MLD_CONFIG_CONTEXT_PARAMETER is defined; type set by
 *                    MLD_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @retval 0                         Success.
 * @retval MLD_ERR_OUT_OF_MEMORY     MLD_CONFIG_CUSTOM_ALLOC_FREE was
 *                                   used and an allocation via
 *                                   MLD_CUSTOM_ALLOC returned NULL.
 * @retval MLD_ERR_INVALID_SIGNATURE Signature verification failed.
 * @retval MLD_ERR_INVALID_ARG       The context string exceeded 255 bytes.
 */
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

/**
 * Verify signature in "external mu" mode: the caller has already computed
 * the message representative mu = SHAKE256(tr || M', 64), where
 * tr = SHAKE256(pk, 64) and M' is the FIPS 204 formatted message (e.g.
 * 0x00 || ctxlen || ctx || msg for pure ML-DSA). The same mu must have
 * been used at signing time.
 *
 * @spec{Implements @[FIPS204, Algorithm 3, ML-DSA.Verify external mu variant].}
 *
 * @param[in] sig     Pointer to input signature of
 *                    MLDSA_BYTES(MLD_CONFIG_PARAMETER_SET) bytes.
 * @param[in] mu      Precomputed message representative.
 * @param[in] pk      Bit-packed public key.
 * @param     context Application context. Only present when
 *                    MLD_CONFIG_CONTEXT_PARAMETER is defined; type set by
 *                    MLD_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @retval 0                         Success.
 * @retval MLD_ERR_OUT_OF_MEMORY     MLD_CONFIG_CUSTOM_ALLOC_FREE was
 *                                   used and an allocation via
 *                                   MLD_CUSTOM_ALLOC returned NULL.
 * @retval MLD_ERR_INVALID_SIGNATURE Signature verification failed.
 */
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

#endif /* !MLD_CONFIG_CORE_API_ONLY */
#endif /* !MLD_CONFIG_NO_VERIFY_API */

#if !defined(MLD_CONFIG_CORE_API_ONLY)
#if !defined(MLD_CONFIG_NO_SIGN_API)
/**
 * Compute signature with pre-hashed message.
 *
 * @spec{Implements @[FIPS204, Algorithm 4, HashML-DSA.Sign].}
 *
 * Supported hash algorithm constants:
 *   MLD_PREHASH_SHA2_224, MLD_PREHASH_SHA2_256, MLD_PREHASH_SHA2_384,
 *   MLD_PREHASH_SHA2_512, MLD_PREHASH_SHA2_512_224, MLD_PREHASH_SHA2_512_256,
 *   MLD_PREHASH_SHA3_224, MLD_PREHASH_SHA3_256, MLD_PREHASH_SHA3_384,
 *   MLD_PREHASH_SHA3_512, MLD_PREHASH_SHAKE_128, MLD_PREHASH_SHAKE_256.
 *
 * MLD_PREHASH_NONE is rejected by this API.
 *
 * @warning This is an unstable API that may change in the future. If you need
 * a stable API use signature_pre_hash_shake256.
 *
 * @warning This function does not perform secret key validation.
 *          Callers importing serialized keys can use pk_from_sk
 *          to validate them before signing.
 *
 * @param[out] sig     Pointer to buffer to hold the generated signature of
 *                     MLDSA_BYTES(MLD_CONFIG_PARAMETER_SET) bytes.
 * @param[in]  ph      Pointer to pre-hashed message.
 * @param      phlen   Length of pre-hashed message. Must match the output
 *                     length of hashalg (the digest size for SHA-2/SHA-3,
 *                     32 bytes for MLD_PREHASH_SHAKE_128, 64 bytes for
 *                     MLD_PREHASH_SHAKE_256).
 * @param[in]  ctx     Pointer to context string. May be NULL if ctxlen == 0.
 * @param      ctxlen  Length of context string.
 * @param[in]  rnd     Random seed.
 * @param[in]  sk      Bit-packed secret key; assumed to be valid.
 * @param      hashalg Hash algorithm constant (one of MLD_PREHASH_*).
 * @param      context Application context. Only present when
 *                     MLD_CONFIG_CONTEXT_PARAMETER is defined; type set by
 *                     MLD_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @retval 0                               Success.
 * @retval MLD_ERR_OUT_OF_MEMORY           MLD_CONFIG_CUSTOM_ALLOC_FREE was
 *                                         used and an allocation via
 *                                         MLD_CUSTOM_ALLOC returned NULL.
 * @retval MLD_ERR_SIGN_ATTEMPTS_EXHAUSTED The rejection-sampling loop exceeded
 *                                         MLD_CONFIG_MAX_SIGNING_ATTEMPTS
 *                                         iterations.
 * @retval MLD_ERR_SIGNING_PAUSED          A MLD_CONFIG_SIGN_HOOK_ATTEMPT hook
 *                                         paused signing; re-invoke to resume.
 * @retval MLD_ERR_INVALID_ARG             The pre-hash algorithm was
 *                                         MLD_PREHASH_NONE or unsupported,
 *                                         phlen did not match the output
 *                                         length of hashalg, or the context
 *                                         string exceeded 255 bytes.
 */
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
#endif /* !MLD_CONFIG_NO_SIGN_API */

#if !defined(MLD_CONFIG_NO_VERIFY_API)
/**
 * Verifies signature with pre-hashed message.
 *
 * @spec{Implements @[FIPS204, Algorithm 5, HashML-DSA.Verify].}
 *
 * Supported hash algorithm constants:
 *   MLD_PREHASH_SHA2_224, MLD_PREHASH_SHA2_256, MLD_PREHASH_SHA2_384,
 *   MLD_PREHASH_SHA2_512, MLD_PREHASH_SHA2_512_224, MLD_PREHASH_SHA2_512_256,
 *   MLD_PREHASH_SHA3_224, MLD_PREHASH_SHA3_256, MLD_PREHASH_SHA3_384,
 *   MLD_PREHASH_SHA3_512, MLD_PREHASH_SHAKE_128, MLD_PREHASH_SHAKE_256.
 *
 * MLD_PREHASH_NONE is rejected by this API.
 *
 * @warning This is an unstable API that may change in the future. If you need
 * a stable API use verify_pre_hash_shake256.
 *
 * @param[in] sig     Pointer to input signature of
 *                    MLDSA_BYTES(MLD_CONFIG_PARAMETER_SET) bytes.
 * @param[in] ph      Pointer to pre-hashed message.
 * @param     phlen   Length of pre-hashed message. Must match the output
 *                    length of hashalg (the digest size for SHA-2/SHA-3,
 *                    32 bytes for MLD_PREHASH_SHAKE_128, 64 bytes for
 *                    MLD_PREHASH_SHAKE_256).
 * @param[in] ctx     Pointer to context string. May be NULL if ctxlen == 0.
 * @param     ctxlen  Length of context string.
 * @param[in] pk      Bit-packed public key.
 * @param     hashalg Hash algorithm constant (one of MLD_PREHASH_*).
 * @param     context Application context. Only present when
 *                    MLD_CONFIG_CONTEXT_PARAMETER is defined; type set by
 *                    MLD_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @retval 0                         Success.
 * @retval MLD_ERR_OUT_OF_MEMORY     MLD_CONFIG_CUSTOM_ALLOC_FREE was
 *                                   used and an allocation via
 *                                   MLD_CUSTOM_ALLOC returned NULL.
 * @retval MLD_ERR_INVALID_SIGNATURE Signature verification failed.
 * @retval MLD_ERR_INVALID_ARG       The pre-hash algorithm was
 *                                   MLD_PREHASH_NONE or unsupported, phlen
 *                                   did not match the output length of
 *                                   hashalg, or the context string exceeded
 *                                   255 bytes.
 */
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
#endif /* !MLD_CONFIG_NO_VERIFY_API */

#if !defined(MLD_CONFIG_NO_SIGN_API)
/**
 * Compute signature with pre-hashed message using SHAKE256. This function
 * computes the SHAKE256 hash of the message internally.
 *
 * @spec{Implements @[FIPS204, Algorithm 4, HashML-DSA.Sign] with SHAKE256 as
 * the pre-hash.}
 *
 * @warning This function does not perform secret key validation.
 *          Callers importing serialized keys can use pk_from_sk
 *          to validate them before signing.
 *
 * @param[out] sig     Pointer to buffer to hold the generated signature of
 *                     MLDSA_BYTES(MLD_CONFIG_PARAMETER_SET) bytes.
 * @param[in]  m       Pointer to message to be hashed and signed. May be
 *                     NULL if mlen == 0.
 * @param      mlen    Length of message.
 * @param[in]  ctx     Pointer to context string. May be NULL if ctxlen == 0.
 * @param      ctxlen  Length of context string.
 * @param[in]  rnd     Random seed.
 * @param[in]  sk      Bit-packed secret key; assumed to be valid.
 * @param      context Application context. Only present when
 *                     MLD_CONFIG_CONTEXT_PARAMETER is defined; type set by
 *                     MLD_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @retval 0                               Success.
 * @retval MLD_ERR_OUT_OF_MEMORY           MLD_CONFIG_CUSTOM_ALLOC_FREE was
 *                                         used and an allocation via
 *                                         MLD_CUSTOM_ALLOC returned NULL.
 * @retval MLD_ERR_SIGN_ATTEMPTS_EXHAUSTED The rejection-sampling loop exceeded
 *                                         MLD_CONFIG_MAX_SIGNING_ATTEMPTS
 *                                         iterations.
 * @retval MLD_ERR_SIGNING_PAUSED          A MLD_CONFIG_SIGN_HOOK_ATTEMPT hook
 *                                         paused signing; re-invoke to resume.
 * @retval MLD_ERR_INVALID_ARG             The context string exceeded 255
 *                                         bytes.
 */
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
#endif /* !MLD_CONFIG_NO_SIGN_API */

#if !defined(MLD_CONFIG_NO_VERIFY_API)
/**
 * Verify signature with pre-hashed message using SHAKE256. This function
 * computes the SHAKE256 hash of the message internally.
 *
 * @spec{Implements @[FIPS204, Algorithm 5, HashML-DSA.Verify] with SHAKE256 as
 * the pre-hash.}
 *
 * @param[in] sig     Pointer to input signature of
 *                    MLDSA_BYTES(MLD_CONFIG_PARAMETER_SET) bytes.
 * @param[in] m       Pointer to message to be hashed and verified. May be
 *                    NULL if mlen == 0.
 * @param     mlen    Length of message.
 * @param[in] ctx     Pointer to context string. May be NULL if ctxlen == 0.
 * @param     ctxlen  Length of context string.
 * @param[in] pk      Bit-packed public key.
 * @param     context Application context. Only present when
 *                    MLD_CONFIG_CONTEXT_PARAMETER is defined; type set by
 *                    MLD_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @retval 0                         Success.
 * @retval MLD_ERR_OUT_OF_MEMORY     MLD_CONFIG_CUSTOM_ALLOC_FREE was
 *                                   used and an allocation via
 *                                   MLD_CUSTOM_ALLOC returned NULL.
 * @retval MLD_ERR_INVALID_SIGNATURE Signature verification failed.
 * @retval MLD_ERR_INVALID_ARG       The context string exceeded 255 bytes.
 */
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
#endif /* !MLD_CONFIG_NO_VERIFY_API */
#endif /* !MLD_CONFIG_CORE_API_ONLY */

#if !defined(MLD_CONFIG_CORE_API_ONLY)
#if !defined(MLD_CONFIG_NO_SIGN_API) || !defined(MLD_CONFIG_NO_VERIFY_API)
/**
 * Prepare domain separation prefix for ML-DSA signing.
 *
 * For pure ML-DSA (hashalg == MLD_PREHASH_NONE):
 *   Format: 0x00 || ctxlen (1 byte) || ctx.
 *
 * For HashML-DSA (hashalg != MLD_PREHASH_NONE):
 *   Format: 0x01 || ctxlen (1 byte) || ctx || oid (11 bytes) || ph.
 *
 * This function is useful for building incremental signing APIs.
 *
 * @spec{For HashML-DSA (hashalg != MLD_PREHASH_NONE), implements
 * @[FIPS204, Algorithm 4, line 23]. For Pure ML-DSA
 * (hashalg == MLD_PREHASH_NONE), implements
 * ```
 *    M' <- BytesToBits(IntegerToBytes(0, 1)
 *           || IntegerToBytes(|ctx|, 1)
 *           || ctx
 * ```
 * which is part of @[FIPS204, Algorithm 2, ML-DSA.Sign, line 10] and
 * @[FIPS204, Algorithm 3, ML-DSA.Verify, line 5].}
 *
 * @param[out] prefix  Output domain separation prefix buffer.
 * @param[in]  ph      Pointer to pre-hashed message (ignored for pure
 *                     ML-DSA).
 * @param      phlen   Length of pre-hashed message; must match the output
 *                     length of hashalg (ignored for pure ML-DSA).
 * @param[in]  ctx     Pointer to context string. May be NULL if ctxlen == 0.
 * @param      ctxlen  Length of context string.
 * @param      hashalg Hash algorithm constant (MLD_PREHASH_NONE for pure
 *                     ML-DSA, or MLD_PREHASH_* for HashML-DSA).
 *
 * @return The total length of the formatted prefix, or 0 on error.
 *         Errors are:
 *         - The context string exceeded 255 bytes.
 *         - For HashML-DSA: hashalg was unsupported, or phlen did not match
 *           the output length of hashalg.
 */
MLD_API_QUALIFIER
MLD_API_MUST_CHECK_RETURN_VALUE
size_t MLD_API_NAMESPACE(prepare_domain_separation_prefix)(
    uint8_t prefix[MLD_DOMAIN_SEPARATION_MAX_BYTES], const uint8_t *ph,
    size_t phlen, const uint8_t *ctx, size_t ctxlen, int hashalg);
#endif /* !MLD_CONFIG_NO_SIGN_API || !MLD_CONFIG_NO_VERIFY_API */

#if !defined(MLD_CONFIG_NO_KEYPAIR_API)
/**
 * Perform basic validity checks on secret key, and derive public key.
 *
 * Referring to the decoding of the secret key `sk=(rho, K, tr, s1, s2, t0)`
 * (cf. @[FIPS204, Algorithm 25, skDecode]), the following checks are
 * performed:
 *   - Check that s1 and s2 have coefficients in [-MLDSA_ETA, MLDSA_ETA].
 *   - Check that t0 and tr stored in sk match recomputed values.
 *
 * @note This function leaks whether the secret key is valid or invalid
 * through its return value and timing.
 *
 * @param[out] pk      Output public key.
 * @param[in]  sk      Input secret key.
 * @param      context Application context. Only present when
 *                     MLD_CONFIG_CONTEXT_PARAMETER is defined; type set by
 *                     MLD_CONFIG_CONTEXT_PARAMETER_TYPE.
 *
 * @retval 0                    Success.
 * @retval MLD_ERR_OUT_OF_MEMORY MLD_CONFIG_CUSTOM_ALLOC_FREE was used and an
 *                               allocation via MLD_CUSTOM_ALLOC returned NULL.
 * @retval MLD_ERR_INVALID_KEY   Secret key validation failed.
 */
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
#endif /* !MLD_CONFIG_NO_KEYPAIR_API */
#endif /* !MLD_CONFIG_CORE_API_ONLY */

#ifdef __cplusplus
}
#endif

#undef MLD_API_NAMESPACE_PREFIX

#endif /* !MLD_CONFIG_CONSTANTS_ONLY */

/***************************** Memory Usage **********************************/

/*
 * By default mldsa-native performs all memory allocations on the stack.
 * Alternatively, mldsa-native supports custom allocation of large structures
 * through the `MLD_CONFIG_CUSTOM_ALLOC_FREE` configuration option.
 * See mldsa_native_config.h for details.
 *
 * `MLD_TOTAL_ALLOC_{44,65,87}_{KEYPAIR,SIGN,VERIFY}` indicates the maximum
 * (accumulative) allocation via MLD_ALLOC for each parameter set and operation.
 * Note that some stack allocation remains even
 * when using custom allocators, so these values are lower than total stack
 * usage with the default stack-only allocation.
 *
 * These constants may be used to implement custom allocations using a
 * fixed-sized buffer and a simple allocator (e.g., bump allocator).
 */
/* check-magic: off */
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
#else /* !MLD_CONFIG_REDUCE_RAM */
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
#endif /* MLD_CONFIG_REDUCE_RAM */
/* check-magic: on */

/*
 * MLD_TOTAL_ALLOC_*_KEYPAIR adapts based on MLD_CONFIG_KEYGEN_PCT.
 */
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

/*
 * `MLD_TOTAL_ALLOC_{44,65,87}` is the maximum across standard API operations
 * (keygen, sign, verify) for each parameter set.
 */
#define MLD_TOTAL_ALLOC_44                                             \
  MLD_MAX4_(MLD_TOTAL_ALLOC_44_KEYPAIR, MLD_TOTAL_ALLOC_44_PK_FROM_SK, \
            MLD_TOTAL_ALLOC_44_SIGN, MLD_TOTAL_ALLOC_44_VERIFY)
#define MLD_TOTAL_ALLOC_65                                             \
  MLD_MAX4_(MLD_TOTAL_ALLOC_65_KEYPAIR, MLD_TOTAL_ALLOC_65_PK_FROM_SK, \
            MLD_TOTAL_ALLOC_65_SIGN, MLD_TOTAL_ALLOC_65_VERIFY)
#define MLD_TOTAL_ALLOC_87                                             \
  MLD_MAX4_(MLD_TOTAL_ALLOC_87_KEYPAIR, MLD_TOTAL_ALLOC_87_PK_FROM_SK, \
            MLD_TOTAL_ALLOC_87_SIGN, MLD_TOTAL_ALLOC_87_VERIFY)

#endif /* !MLD_H */


/* ---- mlkem_native/src/cbmc.h ---- */
/*
 * Copyright (c) The mlkem-native project authors
 * SPDX-License-Identifier: Apache-2.0 OR ISC OR MIT
 */

#ifndef MLK_CBMC_H
#define MLK_CBMC_H
/***************************************************
 * Basic replacements for __CPROVER_XXX contracts
 ***************************************************/
/*
 * The `__contract__` / `__loop__` annotation macros use a
 * leading-double-underscore spelling in line with other CBMC macros.
 * clang-tidy flags these as reserved identifiers; we suppress the diagnostic
 * at each definition site (NOLINT) rather than disabling the check globally,
 * so it stays active for the rest of the tree.
 */
#ifndef CBMC

/* clang-format off */
#define __contract__(x) /* NOLINT(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp) */
#define __loop__(x) /* NOLINT(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp) */
/* clang-format on */

#else /* !CBMC */


/* clang-format off */
#define __contract__(x) x /* NOLINT(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp) */
#define __loop__(x) x /* NOLINT(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp) */
/* clang-format on */

/* https://diffblue.github.io/cbmc/contracts-assigns.html */
#define assigns(...) __CPROVER_assigns(__VA_ARGS__)

/* https://diffblue.github.io/cbmc/contracts-requires-ensures.html */
#define requires(...) __CPROVER_requires(__VA_ARGS__)
#define ensures(...) __CPROVER_ensures(__VA_ARGS__)
/* https://diffblue.github.io/cbmc/contracts-loops.html */
#define invariant(...) __CPROVER_loop_invariant(__VA_ARGS__)
#define decreases(...) __CPROVER_decreases(__VA_ARGS__)
/* cassert to avoid confusion with in-built assert */
#define cassert(x) __CPROVER_assert(x, "cbmc assertion failed")
#define assume(...) __CPROVER_assume(__VA_ARGS__)

/***************************************************
 * Macros for "expression" forms that may appear
 * _inside_ top-level contracts.
 ***************************************************/

/*
 * function return value - useful inside ensures
 * https://diffblue.github.io/cbmc/contracts-functions.html
 */
#define return_value (__CPROVER_return_value)

/*
 * assigns l-value targets
 * https://diffblue.github.io/cbmc/contracts-assigns.html
 */
#define object_whole(...) __CPROVER_object_whole(__VA_ARGS__)
#define memory_slice(...) __CPROVER_object_upto(__VA_ARGS__)

/*
 * Pointer-related predicates
 * https://diffblue.github.io/cbmc/contracts-memory-predicates.html
 */
#define memory_no_alias(...) __CPROVER_is_fresh(__VA_ARGS__)
#define readable(...) __CPROVER_r_ok(__VA_ARGS__)
#define writeable(...) __CPROVER_w_ok(__VA_ARGS__)

/* Maximum supported buffer size
 *
 * Larger buffers may be supported, but due to internal modeling constraints
 * in CBMC, the proofs of memory- and type-safety won't be able to run.
 *
 * If you find yourself in need for a buffer size larger than this,
 * please contact the maintainers, so we can prioritize work to relax
 * this somewhat artificial bound.
 */
#define MLK_MAX_BUFFER_SIZE (SIZE_MAX >> 12)

/*
 * History variables
 * https://diffblue.github.io/cbmc/contracts-history-variables.html
 */
#define old(...) __CPROVER_old(__VA_ARGS__)
#define loop_entry(...) __CPROVER_loop_entry(__VA_ARGS__)

/*
 * Quantifiers
 * Note that the range on qvar is _exclusive_ between qvar_lb .. qvar_ub
 * https://diffblue.github.io/cbmc/contracts-quantifiers.html
 *
 * The quantified variable is declared as uint32_t, so these macros
 * quantify only over indices in [0, UINT32_MAX). Bounds larger than
 * UINT32_MAX (4 GiB) are NOT supported: the explicit (uint32_t) casts
 * on the bounds will trigger CBMC's conversion check if a wider bound
 * (e.g. a size_t > UINT32_MAX) is passed.
 *
 * Quantifying over size_t (64-bit) was found to blow up SMT proof
 * times, so we deliberately keep the index width at 32 bits. Callers
 * dealing with size_t-typed buffers must add an explicit
 *   requires(len <= UINT32_MAX)
 * precondition.
 */

/*
 * Prevent clang-format from corrupting CBMC's special ==> operator
 */
/* clang-format off */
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
/* clang-format on */

/***************************************************
 * Convenience macros for common contract patterns
 ***************************************************/

/*
 * Boolean-value predidate that asserts that "all values of array_var are in
 * range value_lb (inclusive) .. value_ub (exclusive)"
 * Example:
 *  array_bound(a->coeffs, 0, MLKEM_N, 0, MLKEM_Q)
 * expands to
 *  __CPROVER_forall { int k; (0 <= k && k <= MLKEM_N-1) ==> (
 *  0 <= a->coeffs[k]) && a->coeffs[k] < MLKEM_Q)) }
 */

/*
 * Prevent clang-format from corrupting CBMC's special ==> operator
 */
/* clang-format off */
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
/* clang-format on */

/*
 * Output-buffer discipline on failure, as documented in API-CONVENTIONS.md:
 * when a function fails, each caller-owned output buffer is left either
 * fully unchanged or fully zeroized -- never holding partially computed or
 * stale data that could be mistaken for a valid result.
 *
 * Note the disjunction is over the buffer as a whole: it is not enough for
 * each byte to be individually either unchanged or zero.
 */
#define array_unchanged_or_zeroized_u8(array_var, N) \
  (array_unchanged_u8((array_var), (N)) || array_zeroized_u8((array_var), (N)))

/* Wrapper around array_bound operating on absolute values.
 *
 * The absolute value bound `k` is exclusive.
 *
 * Note that since the lower bound in array_bound is inclusive, we have to
 * raise it by 1 here.
 */
#define array_abs_bound(arr, lb, ub, k) \
  array_bound((arr), (lb), (ub), -((int)(k)) + 1, (k))

#endif /* CBMC */

#endif /* !MLK_CBMC_H */

/* ---- mldsa_native/src/cbmc.h ---- */
/*
 * Copyright (c) The mldsa-native project authors
 * SPDX-License-Identifier: Apache-2.0 OR ISC OR MIT
 */

#ifndef MLD_CBMC_H
#define MLD_CBMC_H

/***************************************************
 * Basic replacements for __CPROVER_XXX contracts
 ***************************************************/
/*
 * The `__contract__` / `__loop__` annotation macros use a
 * leading-double-underscore spelling in line with other CBMC macros.
 * clang-tidy flags these as reserved identifiers; we suppress the diagnostic
 * at each definition site (NOLINT) rather than disabling the check globally,
 * so it stays active for the rest of the tree.
 */
#ifndef CBMC

/* clang-format off */
#define __contract__(x) /* NOLINT(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp) */
#define __loop__(x) /* NOLINT(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp) */
/* clang-format on */
#define cassert(x)

#else /* !CBMC */


/* clang-format off */
#define __contract__(x) x /* NOLINT(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp) */
#define __loop__(x) x /* NOLINT(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp) */
/* clang-format on */

/* Conditionally expand to __VA_ARGS__ depending on MLD_CONFIG_REDUCE_RAM. */
#if defined(MLD_CONFIG_REDUCE_RAM)
#define MLD_IF_REDUCE_RAM(...) __VA_ARGS__
#define MLD_IF_NOT_REDUCE_RAM(...)
#else
#define MLD_IF_REDUCE_RAM(...)
#define MLD_IF_NOT_REDUCE_RAM(...) __VA_ARGS__
#endif

/* https://diffblue.github.io/cbmc/contracts-assigns.html */
#define assigns(...) __CPROVER_assigns(__VA_ARGS__)

/* https://diffblue.github.io/cbmc/contracts-requires-ensures.html */
#define requires(...) __CPROVER_requires(__VA_ARGS__)
#define ensures(...) __CPROVER_ensures(__VA_ARGS__)
/* https://diffblue.github.io/cbmc/contracts-loops.html */
#define invariant(...) __CPROVER_loop_invariant(__VA_ARGS__)
#define decreases(...) __CPROVER_decreases(__VA_ARGS__)
/* cassert to avoid confusion with in-built assert */
#define cassert(x) __CPROVER_assert(x, "cbmc assertion failed")
#define assume(...) __CPROVER_assume(__VA_ARGS__)

/***************************************************
 * Macros for "expression" forms that may appear
 * _inside_ top-level contracts.
 ***************************************************/

/*
 * function return value - useful inside ensures
 * https://diffblue.github.io/cbmc/contracts-functions.html
 */
#define return_value (__CPROVER_return_value)

/*
 * assigns l-value targets
 * https://diffblue.github.io/cbmc/contracts-assigns.html
 */
#define object_whole(...) __CPROVER_object_whole(__VA_ARGS__)
#define memory_slice(...) __CPROVER_object_upto(__VA_ARGS__)
#define same_object(...) __CPROVER_same_object(__VA_ARGS__)

/*
 * Pointer-related predicates
 * https://diffblue.github.io/cbmc/contracts-memory-predicates.html
 */
#define memory_no_alias(...) __CPROVER_is_fresh(__VA_ARGS__)
#define readable(...) __CPROVER_r_ok(__VA_ARGS__)
#define writeable(...) __CPROVER_w_ok(__VA_ARGS__)

/* Maximum supported buffer size
 *
 * Larger buffers may be supported, but due to internal modeling constraints
 * in CBMC, the proofs of memory- and type-safety won't be able to run.
 *
 * If you find yourself in need for a buffer size larger than this,
 * please contact the maintainers, so we can prioritize work to relax
 * this somewhat artificial bound.
 */
#define MLD_MAX_BUFFER_SIZE (SIZE_MAX >> 12)


/*
 * History variables
 * https://diffblue.github.io/cbmc/contracts-history-variables.html
 */
#define old(...) __CPROVER_old(__VA_ARGS__)
#define loop_entry(...) __CPROVER_loop_entry(__VA_ARGS__)

/*
 * Quantifiers
 * Note that the range on qvar is _exclusive_ between qvar_lb .. qvar_ub
 * https://diffblue.github.io/cbmc/contracts-quantifiers.html
 *
 * forall(qvar, qvar_lb, qvar_ub, predicate) quantifies directly over
 * [qvar_lb, qvar_ub).
 *
 * forall(qvar, qvar_lb, qvar_ub, qvar_max, predicate) additionally takes a
 * compile-time constant qvar_max. It quantifies over [0, qvar_max) and
 * restricts to [qvar_lb, qvar_ub) via an implication. Use this form when
 * qvar_ub is variable, so the propositional backend can expand a constant
 * range. A variable qvar_lb alone does not require this form.
 *
 * The quantified variable is declared as uint32_t, so these macros
 * quantify only over indices in [0, UINT32_MAX). Bounds larger than
 * UINT32_MAX (4 GiB) are NOT supported: the explicit (uint32_t) casts
 * on the bounds will trigger CBMC's conversion check if a wider bound
 * (e.g. a size_t > UINT32_MAX) is passed.
 *
 * Quantifying over size_t (64-bit) was found to blow up SMT proof
 * times, so we deliberately keep the index width at 32 bits. Callers
 * dealing with size_t-typed buffers must add an explicit
 *   requires(len <= UINT32_MAX)
 * precondition.
 */

/*
 * Prevent clang-format from corrupting CBMC's special ==> operator
 */
/* clang-format off */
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

/* The final argument keeps the selector's variadic tail nonempty in C99. */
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
/* clang-format on */

/***************************************************
 * Convenience macros for common contract patterns
 ***************************************************/
/*
 * Prevent clang-format from corrupting CBMC's special ==> operator
 */
/* clang-format off */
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

/*
 * array_bound(array_var, qvar_lb, qvar_ub, value_lb, value_ub) and
 * array_bound(array_var, qvar_lb, qvar_ub, qvar_max, value_lb, value_ub)
 * mirror the two forms of forall.
 */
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
/* clang-format on */

/*
 * Output-buffer discipline on failure, as documented in API-CONVENTIONS.md:
 * when a function fails, each caller-owned output buffer is left either
 * fully unchanged or fully zeroized -- never holding partially computed or
 * stale data that could be mistaken for a valid result.
 *
 * Note the disjunction is over the buffer as a whole: it is not enough for
 * each byte to be individually either unchanged or zero.
 */
#define array_unchanged_or_zeroized_u8(array_var, N) \
  (array_unchanged_u8((array_var), (N)) || array_zeroized_u8((array_var), (N)))

/* Wrapper around array_bound operating on absolute values.
 *
 * The absolute value bound `k` is exclusive.
 *
 * Note that since the lower bound in array_bound is inclusive, we have to
 * raise it by 1 here.
 */
#define CBMC_ARRAY_ABS_BOUND(arr, lb, ub, k) \
  array_bound((arr), (lb), (ub), -((int)(k)) + 1, (k))

#define CBMC_ARRAY_ABS_BOUND_BOUNDED(arr, lb, ub, max, k) \
  array_bound((arr), (lb), (ub), (max), -((int)(k)) + 1, (k))

/* array_abs_bound takes an optional constant max like array_bound. */
#define array_abs_bound(...)                                    \
  CBMC_FORALL_SELECT(__VA_ARGS__, CBMC_ARRAY_ABS_BOUND_BOUNDED, \
                     CBMC_ARRAY_ABS_BOUND, unused)(__VA_ARGS__)

#endif /* CBMC */

#endif /* !MLD_CBMC_H */

#ifdef __cplusplus
}
#endif

#endif
