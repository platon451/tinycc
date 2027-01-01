/* newer Windows headers together, and the functions in intrin.h */
#include <stdio.h>
#include <winsock2.h>
#include <windows.h>
#include <ws2tcpip.h>
#include <mswsock.h>
#include <shellapi.h>
#include <userenv.h>
#include <winsafer.h>
#include <restartmanager.h>
#include <bcrypt.h>
#include <psapi.h>
#include <tlhelp32.h>
#include <wincrypt.h>
#include <winsvc.h>
#include <mmsystem.h>
#include <winhttp.h>
#include <dbghelp.h>
#include <ntsecapi.h>
#include <ntdef.h>
#define SECURITY_WIN32
#include <security.h>
#include <subauth.h>
#include <schannel.h>

#define T(x) printf("%s: %lld\n", #x, (long long)(x))

int main(void)
{
    LONG a = 5, bits[2] = {0};
    LONG64 b = 5;
    SHORT s = -1;
    PVOID p = &a;
    unsigned long i = 0;

    T(InterlockedIncrement(&a));
    T(InterlockedDecrement(&a));
    T(InterlockedExchange(&a, 7));
    T(InterlockedExchangeAdd(&a, 3));
    T(InterlockedAdd(&a, 3));
    T(InterlockedCompareExchange(&a, 1, 13));
    T(InterlockedCompareExchange(&a, 2, 13));
    T(InterlockedOr(&a, 6));
    T(InterlockedAnd(&a, 3));
    T(InterlockedXor(&a, 1));
    T(a);
    T(InterlockedIncrement16(&s));
    T(InterlockedAdd64(&b, 1LL << 40));
    T(InterlockedCompareExchange64(&b, -1, (1LL << 40) + 5));
    T(b);
    T(InterlockedExchangePointer(&p, &b) == &a);
    T(InterlockedCompareExchangePointer(&p, NULL, &b) == &b && !p);
    T(InterlockedCompareExchangePointerAcquire(&p, &a, NULL) == NULL && p == &a);
    T(InterlockedCompareExchangePointerRelease(&p, &b, NULL) == &a && p == &a);
    T(((NT_TIB *)NtCurrentTeb())->Self == (void *)NtCurrentTeb());

    T(InterlockedBitTestAndSet(bits, 33));
    T(InterlockedBitTestAndSet(bits, 33));
    T(bits[1]);
    T(BitTestAndSet(bits, 31));
    T(BitTest(bits, 31));
    T(InterlockedBitTestAndReset(bits, 31));
    T(bits[0]);
    T(BitScanForward(&i, 40));
    T(i);
    T(BitScanReverse64(&i, 1ULL << 50));
    T(i);
    T(BitScanForward(&i, 0));

    MemoryBarrier();
    YieldProcessor();

    T(sizeof(MEMORY_BASIC_INFORMATION));
    T(sizeof(PROCESSENTRY32W));
    T(sizeof(STARTUPINFOEXW));
    T(sizeof(SHELLEXECUTEINFOW));
    T(sizeof(WIN32_FIND_DATAW));
    T(sizeof(WSAMSG));
    T(sizeof(IMAGE_NT_HEADERS));
    T(sizeof(RM_PROCESS_INFO));
    T(sizeof(REPARSE_DATA_BUFFER));
    T(NT_SUCCESS((NTSTATUS)0xc0000001));
    return 0;
}
