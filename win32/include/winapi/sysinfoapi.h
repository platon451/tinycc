/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * No warranty is given.
 */
#ifndef _SYSINFOAPI_H_
#define _SYSINFOAPI_H_

#include <windows.h>

#ifdef __cplusplus
extern "C" {
#endif

ULONGLONG WINAPI GetTickCount64(VOID);
WINBOOL WINAPI QueryUnbiasedInterruptTime(PULONGLONG UnbiasedTime);

#ifdef __cplusplus
}
#endif

#endif /* _SYSINFOAPI_H_ */
