/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * No warranty is given.
 */
#ifndef _LIBLOADERAPI_H_
#define _LIBLOADERAPI_H_

#include <windows.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR
#define LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR 0x100
#endif
#ifndef LOAD_LIBRARY_SEARCH_APPLICATION_DIR
#define LOAD_LIBRARY_SEARCH_APPLICATION_DIR 0x200
#endif
#ifndef LOAD_LIBRARY_SEARCH_USER_DIRS
#define LOAD_LIBRARY_SEARCH_USER_DIRS 0x400
#endif
#ifndef LOAD_LIBRARY_SEARCH_SYSTEM32
#define LOAD_LIBRARY_SEARCH_SYSTEM32 0x800
#endif
#ifndef LOAD_LIBRARY_SEARCH_DEFAULT_DIRS
#define LOAD_LIBRARY_SEARCH_DEFAULT_DIRS 0x1000
#endif

typedef PVOID DLL_DIRECTORY_COOKIE, *PDLL_DIRECTORY_COOKIE;

WINBOOL WINAPI SetDefaultDllDirectories(DWORD DirectoryFlags);
DLL_DIRECTORY_COOKIE WINAPI AddDllDirectory(PCWSTR NewDirectory);
WINBOOL WINAPI RemoveDllDirectory(DLL_DIRECTORY_COOKIE Cookie);

#ifdef __cplusplus
}
#endif

#endif /* _LIBLOADERAPI_H_ */
