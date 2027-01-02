/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the w64 mingw-runtime package.
 * No warranty is given; refer to the file DISCLAIMER within this package.
 */
#ifndef _INC_STDIO_S
#define _INC_STDIO_S

#include <stdio.h>

#if defined(MINGW_HAS_SECURE_API)

#ifdef __cplusplus
extern "C" {
#endif

#ifndef _STDIO_S_DEFINED
#define _STDIO_S_DEFINED
  int __cdecl __stdio_common_vfprintf_s(unsigned long long _Opt,FILE *_File,const char *_Format,_locale_t _Locale,va_list _ArgList);
  int __cdecl __stdio_common_vsprintf_s(unsigned long long _Opt,char *_Dst,size_t _Size,const char *_Format,_locale_t _Locale,va_list _ArgList);
  int __cdecl __stdio_common_vsnprintf_s(unsigned long long _Opt,char *_Dst,size_t _Size,size_t _MaxCount,const char *_Format,_locale_t _Locale,va_list _ArgList);
  __CRT_INLINE int __cdecl vfprintf_s(FILE *_File,const char *_Format,va_list _ArgList) {
    return __stdio_common_vfprintf_s(0, _File, _Format, NULL, _ArgList);
  }
  __CRT_INLINE int __cdecl vprintf_s(const char *_Format,va_list _ArgList) {
    return vfprintf_s(stdout, _Format, _ArgList);
  }
  __CRT_INLINE int __cdecl vsprintf_s(char *_Dst,size_t _Size,const char *_Format,va_list _ArgList) {
    int r = __stdio_common_vsprintf_s(0, _Dst, _Size, _Format, NULL, _ArgList);
    return r < 0 ? -1 : r;
  }
  __CRT_INLINE int __cdecl _vsnprintf_s(char *_Dst,size_t _Size,size_t _MaxCount,const char *_Format,va_list _ArgList) {
    int r = __stdio_common_vsnprintf_s(0, _Dst, _Size, _MaxCount, _Format, NULL, _ArgList);
    return r < 0 ? -1 : r;
  }
  __CRT_INLINE int __cdecl vsnprintf_s(char *_Dst,size_t _Size,size_t _MaxCount,const char *_Format,va_list _ArgList) {
    return _vsnprintf_s(_Dst, _Size, _MaxCount, _Format, _ArgList);
  }
  __CRT_INLINE int __cdecl fprintf_s(FILE *_File,const char *_Format,...) {
    int r; va_list a;
    __builtin_va_start(a, _Format); r = vfprintf_s(_File, _Format, a); __builtin_va_end(a);
    return r;
  }
  __CRT_INLINE int __cdecl printf_s(const char *_Format,...) {
    int r; va_list a;
    __builtin_va_start(a, _Format); r = vfprintf_s(stdout, _Format, a); __builtin_va_end(a);
    return r;
  }
  __CRT_INLINE int __cdecl sprintf_s(char *_Dst,size_t _Size,const char *_Format,...) {
    int r; va_list a;
    __builtin_va_start(a, _Format); r = vsprintf_s(_Dst, _Size, _Format, a); __builtin_va_end(a);
    return r;
  }
  __CRT_INLINE int __cdecl _snprintf_s(char *_Dst,size_t _Size,size_t _MaxCount,const char *_Format,...) {
    int r; va_list a;
    __builtin_va_start(a, _Format); r = _vsnprintf_s(_Dst, _Size, _MaxCount, _Format, a); __builtin_va_end(a);
    return r;
  }
  __CRT_INLINE int __cdecl fscanf_s(FILE *_File,const char *_Format,...) {
    int r; va_list a;
    __builtin_va_start(a, _Format); r = __stdio_common_vfscanf(1, _File, _Format, NULL, a); __builtin_va_end(a);
    return r;
  }
  __CRT_INLINE int __cdecl scanf_s(const char *_Format,...) {
    int r; va_list a;
    __builtin_va_start(a, _Format); r = __stdio_common_vfscanf(1, stdin, _Format, NULL, a); __builtin_va_end(a);
    return r;
  }
  __CRT_INLINE int __cdecl sscanf_s(const char *_Src,const char *_Format,...) {
    int r; va_list a;
    __builtin_va_start(a, _Format); r = __stdio_common_vsscanf(1, _Src, (size_t)-1, _Format, NULL, a); __builtin_va_end(a);
    return r;
  }
  _CRTIMP errno_t __cdecl clearerr_s(FILE *_File);
  size_t __cdecl fread_s(void *_DstBuf,size_t _DstSize,size_t _ElementSize,size_t _Count,FILE *_File);

#ifndef _WSTDIO_S_DEFINED
#define _WSTDIO_S_DEFINED
#include <sec_api/wstdio_s.h>
  _CRTIMP wchar_t *__cdecl _getws_s(wchar_t *_Str,size_t _SizeInWords);
  _CRTIMP errno_t __cdecl _wfopen_s(FILE **_File,const wchar_t *_Filename,const wchar_t *_Mode);
  _CRTIMP errno_t __cdecl _wfreopen_s(FILE **_File,const wchar_t *_Filename,const wchar_t *_Mode,FILE *_OldFile);
  _CRTIMP errno_t __cdecl _wtmpnam_s(wchar_t *_DstBuf,size_t _SizeInWords);
#endif
#endif

  _CRTIMP size_t __cdecl _fread_nolock_s(void *_DstBuf,size_t _DstSize,size_t _ElementSize,size_t _Count,FILE *_File);

#ifdef __cplusplus
}
#endif
#endif
#endif
