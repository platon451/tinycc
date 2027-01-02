/* basic functions only, without the COM interfaces */
#ifndef _OBJBASE_H_
#define _OBJBASE_H_

#include <windows.h>

#define COINIT_MULTITHREADED 0x0
#define COINIT_APARTMENTTHREADED 0x2
#define COINIT_DISABLE_OLE1DDE 0x4
#define COINIT_SPEED_OVER_MEMORY 0x8

HRESULT WINAPI CoInitialize(LPVOID reserved);
HRESULT WINAPI CoInitializeEx(LPVOID reserved, DWORD coinit);
void WINAPI CoUninitialize(void);
LPVOID WINAPI CoTaskMemAlloc(SIZE_T size);
LPVOID WINAPI CoTaskMemRealloc(LPVOID p, SIZE_T size);
void WINAPI CoTaskMemFree(LPVOID p);
HRESULT WINAPI CoCreateGuid(GUID *guid);
int WINAPI StringFromGUID2(REFGUID guid, LPWSTR str, int size);
HRESULT WINAPI CLSIDFromString(LPCWSTR str, CLSID *clsid);

#endif
