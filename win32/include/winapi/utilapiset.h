/**
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER within this package.
 */
#ifndef _APISETUTIL_
#define _APISETUTIL_
#include <apiset.h>
#include <apisetcconv.h>
#include <minwindef.h>
WINBASEAPI PVOID WINAPI EncodePointer (PVOID Ptr);
WINBASEAPI PVOID WINAPI DecodePointer (PVOID Ptr);
WINBASEAPI PVOID WINAPI EncodeSystemPointer (PVOID Ptr);
WINBASEAPI PVOID WINAPI DecodeSystemPointer (PVOID Ptr);
WINBASEAPI WINBOOL WINAPI Beep (DWORD dwFreq, DWORD dwDuration);
#endif
