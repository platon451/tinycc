/* system random number generators of Windows */
#define _CRT_RAND_S
#include <windows.h>
#include <bcrypt.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    unsigned char a[32] = { 0 }, b[32] = { 0 }, c[32] = { 0 };
    unsigned int r[4] = { 0 };
    BCRYPT_ALG_HANDLE h;
    int i, err = 0;

    printf("%d\n", BCRYPT_SUCCESS(BCryptGenRandom(NULL, a, sizeof a,
                                  BCRYPT_USE_SYSTEM_PREFERRED_RNG)));
    printf("%d\n", BCRYPT_SUCCESS(BCryptGenRandom(BCRYPT_RNG_ALG_HANDLE,
                                                  b, sizeof b, 0)));
    printf("%d\n", BCRYPT_SUCCESS(BCryptOpenAlgorithmProvider(&h,
                                  BCRYPT_RNG_ALGORITHM, NULL, 0)));
    printf("%d\n", BCRYPT_SUCCESS(BCryptGenRandom(h, c, sizeof c, 0)));
    printf("%d\n", BCRYPT_SUCCESS(BCryptCloseAlgorithmProvider(h, 0)));
    printf("different %d %d %d\n", !!memcmp(a, b, sizeof a),
           !!memcmp(a, c, sizeof a), !!memcmp(b, c, sizeof b));
    for (i = 0; i < 4; i++)
        err |= rand_s(&r[i]);
    printf("rand_s %d %d\n", err, (r[0] | r[1] | r[2] | r[3]) != 0);
    return 0;
}
