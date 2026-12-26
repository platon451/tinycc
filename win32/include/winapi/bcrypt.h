/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * No warranty is given.
 *
 * Cryptography API: Next Generation (CNG), only the random number generator.
 * Link with -lbcrypt.
 */
#ifndef __BCRYPT_H__
#define __BCRYPT_H__

#include <windef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef LONG NTSTATUS;
typedef NTSTATUS *PNTSTATUS;

#ifndef BCRYPT_SUCCESS
#define BCRYPT_SUCCESS(Status) ((NTSTATUS)(Status) >= 0)
#endif

typedef PVOID BCRYPT_HANDLE;
typedef PVOID BCRYPT_ALG_HANDLE;

#define BCRYPT_RNG_ALGORITHM L"RNG"
#define MS_PRIMITIVE_PROVIDER L"Microsoft Primitive Provider"

/* pseudo handle, Windows 10 and later */
#define BCRYPT_RNG_ALG_HANDLE ((BCRYPT_ALG_HANDLE)0x00000081)

/* flag for BCryptGenRandom, hAlgorithm must be NULL */
#define BCRYPT_USE_SYSTEM_PREFERRED_RNG 0x00000002

NTSTATUS WINAPI BCryptOpenAlgorithmProvider(BCRYPT_ALG_HANDLE *phAlgorithm, LPCWSTR pszAlgId, LPCWSTR pszImplementation, ULONG dwFlags);
NTSTATUS WINAPI BCryptCloseAlgorithmProvider(BCRYPT_ALG_HANDLE hAlgorithm, ULONG dwFlags);
NTSTATUS WINAPI BCryptGenRandom(BCRYPT_ALG_HANDLE hAlgorithm, PUCHAR pbBuffer, ULONG cbBuffer, ULONG dwFlags);

#ifdef __cplusplus
}
#endif

#endif /* __BCRYPT_H__ */
