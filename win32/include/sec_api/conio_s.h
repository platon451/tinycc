/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the w64 mingw-runtime package.
 * No warranty is given; refer to the file DISCLAIMER within this package.
 */

#ifndef _INC_CONIO_S
#define _INC_CONIO_S

#include <conio.h>

#if defined(MINGW_HAS_SECURE_API)

#ifdef __cplusplus
extern "C" {
#endif

  _CRTIMP errno_t __cdecl _cgets_s(char *_Buffer,size_t _Size,size_t *_SizeRead);

  int __cdecl __conio_common_vcprintf_s(unsigned long long _Opt,const char *_Format,_locale_t _Locale,va_list _ArgList);
  __CRT_INLINE int __cdecl _vcprintf_s(const char *_Format,va_list _ArgList) {
    return __conio_common_vcprintf_s(0, _Format, NULL, _ArgList);
  }
  __CRT_INLINE int __cdecl _cprintf_s(const char *_Format,...) {
    int r; va_list a;
    __builtin_va_start(a, _Format); r = _vcprintf_s(_Format, a); __builtin_va_end(a);
    return r;
  }
  __CRT_INLINE int __cdecl _cscanf_s(const char *_Format,...) {
    int r; va_list a;
    __builtin_va_start(a, _Format); r = __conio_common_vcscanf(1, _Format, NULL, a); __builtin_va_end(a);
    return r;
  }

#ifndef _WCONIO_DEFINED_S
#define _WCONIO_DEFINED_S
  int __cdecl __conio_common_vcwprintf_s(unsigned long long _Opt,const wchar_t *_Format,_locale_t _Locale,va_list _ArgList);
  __CRT_INLINE int __cdecl _vcwprintf_s(const wchar_t *_Format,va_list _ArgList) {
    return __conio_common_vcwprintf_s(4, _Format, NULL, _ArgList);
  }
  __CRT_INLINE int __cdecl _cwprintf_s(const wchar_t *_Format,...) {
    int r; va_list a;
    __builtin_va_start(a, _Format); r = _vcwprintf_s(_Format, a); __builtin_va_end(a);
    return r;
  }
  __CRT_INLINE int __cdecl _cwscanf_s(const wchar_t *_Format,...) {
    int r; va_list a;
    __builtin_va_start(a, _Format); r = __conio_common_vcwscanf(3, _Format, NULL, a); __builtin_va_end(a);
    return r;
  }
  _CRTIMP errno_t __cdecl _cgetws_s(wchar_t *_Buffer,size_t _SizeInWords,size_t *_SizeRead);
#endif

#ifdef __cplusplus
}
#endif

#endif
#endif
