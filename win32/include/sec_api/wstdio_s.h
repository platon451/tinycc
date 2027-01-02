/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * No warranty is given; refer to the file DISCLAIMER within this package.
 */
/* wide *printf_s and *scanf_s, for stdio_s.h and wchar_s.h */
#ifndef _INC_WSTDIO_S
#define _INC_WSTDIO_S

  int __cdecl __stdio_common_vfwprintf_s(unsigned long long _Opt,FILE *_File,const wchar_t *_Format,_locale_t _Locale,va_list _ArgList);
  int __cdecl __stdio_common_vswprintf_s(unsigned long long _Opt,wchar_t *_Dst,size_t _Size,const wchar_t *_Format,_locale_t _Locale,va_list _ArgList);
  int __cdecl __stdio_common_vsnwprintf_s(unsigned long long _Opt,wchar_t *_Dst,size_t _Size,size_t _MaxCount,const wchar_t *_Format,_locale_t _Locale,va_list _ArgList);
  __CRT_INLINE int __cdecl vfwprintf_s(FILE *_File,const wchar_t *_Format,va_list _ArgList) {
    return __stdio_common_vfwprintf_s(4, _File, _Format, NULL, _ArgList);
  }
  __CRT_INLINE int __cdecl vwprintf_s(const wchar_t *_Format,va_list _ArgList) {
    return vfwprintf_s(stdout, _Format, _ArgList);
  }
  __CRT_INLINE int __cdecl vswprintf_s(wchar_t *_Dst,size_t _Size,const wchar_t *_Format,va_list _ArgList) {
    int r = __stdio_common_vswprintf_s(4, _Dst, _Size, _Format, NULL, _ArgList);
    return r < 0 ? -1 : r;
  }
  __CRT_INLINE int __cdecl _vsnwprintf_s(wchar_t *_Dst,size_t _Size,size_t _MaxCount,const wchar_t *_Format,va_list _ArgList) {
    int r = __stdio_common_vsnwprintf_s(4, _Dst, _Size, _MaxCount, _Format, NULL, _ArgList);
    return r < 0 ? -1 : r;
  }
  __CRT_INLINE int __cdecl fwprintf_s(FILE *_File,const wchar_t *_Format,...) {
    int r; va_list a;
    __builtin_va_start(a, _Format); r = vfwprintf_s(_File, _Format, a); __builtin_va_end(a);
    return r;
  }
  __CRT_INLINE int __cdecl wprintf_s(const wchar_t *_Format,...) {
    int r; va_list a;
    __builtin_va_start(a, _Format); r = vfwprintf_s(stdout, _Format, a); __builtin_va_end(a);
    return r;
  }
  __CRT_INLINE int __cdecl swprintf_s(wchar_t *_Dst,size_t _Size,const wchar_t *_Format,...) {
    int r; va_list a;
    __builtin_va_start(a, _Format); r = vswprintf_s(_Dst, _Size, _Format, a); __builtin_va_end(a);
    return r;
  }
  __CRT_INLINE int __cdecl _snwprintf_s(wchar_t *_Dst,size_t _Size,size_t _MaxCount,const wchar_t *_Format,...) {
    int r; va_list a;
    __builtin_va_start(a, _Format); r = _vsnwprintf_s(_Dst, _Size, _MaxCount, _Format, a); __builtin_va_end(a);
    return r;
  }
  __CRT_INLINE int __cdecl fwscanf_s(FILE *_File,const wchar_t *_Format,...) {
    int r; va_list a;
    __builtin_va_start(a, _Format); r = __stdio_common_vfwscanf(3, _File, _Format, NULL, a); __builtin_va_end(a);
    return r;
  }
  __CRT_INLINE int __cdecl wscanf_s(const wchar_t *_Format,...) {
    int r; va_list a;
    __builtin_va_start(a, _Format); r = __stdio_common_vfwscanf(3, stdin, _Format, NULL, a); __builtin_va_end(a);
    return r;
  }
  __CRT_INLINE int __cdecl swscanf_s(const wchar_t *_Src,const wchar_t *_Format,...) {
    int r; va_list a;
    __builtin_va_start(a, _Format); r = __stdio_common_vswscanf(3, _Src, (size_t)-1, _Format, NULL, a); __builtin_va_end(a);
    return r;
  }

#endif
