/* newer functions of the Windows API */
#include <windows.h>
#include <tlhelp32.h>
#include <psapi.h>
#include <stdio.h>
#include <string.h>

/* check that everything in the .def file exists */
static void check(const char *lib)
{
    char name[MAX_PATH];
    int count = 0;
    HMODULE m = LoadLibraryA(lib);
    FILE *f;
    sprintf(name, "../../win32/lib/%s.def", lib);
    f = fopen(name, "r");
    fscanf(f, "LIBRARY %*s EXPORTS");
    while (fscanf(f, "%259s", name) == 1) {
        if (!GetProcAddress(m, name) && strcmp(name, "RtlIsEcCode")) // x64 only
            printf("%s: missing %s\n", lib, name);
        ++count;
    }
    fclose(f);
    printf("%s %d\n", lib, count > 0);
}

static SRWLOCK lock = SRWLOCK_INIT;
static CONDITION_VARIABLE cond = CONDITION_VARIABLE_INIT;
static INIT_ONCE once = INIT_ONCE_STATIC_INIT;
static int counter, ready, inits;
static LONG addr;

static WINBOOL WINAPI init(PINIT_ONCE o, PVOID param, PVOID *ctx)
{
    ++inits;
    *ctx = param;
    return TRUE;
}

static DWORD WINAPI thread(LPVOID arg)
{
    void *ctx = NULL;
    int i;
    InitOnceExecuteOnce(&once, init, &counter, &ctx);
    for (i = 0; i < 1000; i++) {
        AcquireSRWLockExclusive(&lock);
        ++*(int *)ctx;
        ReleaseSRWLockExclusive(&lock);
    }
    AcquireSRWLockExclusive(&lock);
    ++ready;
    ReleaseSRWLockExclusive(&lock);
    WakeAllConditionVariable(&cond);
    return 0;
}

static DWORD WINAPI waker(LPVOID arg)
{
    Sleep(20);
    InterlockedExchange(&addr, 1);
    WakeByAddressAll(&addr);
    return 0;
}

int main(void)
{
    HANDLE th[4], h;
    ULONGLONG t0 = GetTickCount64();
    LONG zero = 0;
    int i, n;
    PWSTR desc = NULL;
    char path[MAX_PATH], self[MAX_PATH];
    DWORD size;
    FILE_STANDARD_INFO std;
    FILE_DISPOSITION_INFO disp = { TRUE };
    LARGE_INTEGER li;
    PROCESSENTRY32 pe;
    PROCESS_MEMORY_COUNTERS pmc = { sizeof pmc };
    MEMORYSTATUSEX ms = { sizeof ms };
    SYSTEM_INFO si;
    MODULEINFO mi;

    check("crypt32");
    check("dbghelp");
    check("winhttp");
    check("winmm");
    check("advapi32");
    check("bcrypt");
    check("gdi32");
    check("kernel32");
    check("mswsock");
    check("rstrtmgr");
    check("secur32");
    check("shell32");
    check("user32");
    check("userenv");
    check("version");
    check("ws2_32");
    check("iphlpapi");
    check("ntdll");
    check("ole32");
    check("psapi");
    check("wldap32");

    for (i = 0; i < 4; i++)
        th[i] = CreateThread(NULL, 0, thread, NULL, 0, NULL);
    AcquireSRWLockExclusive(&lock);
    while (ready < 4)
        SleepConditionVariableSRW(&cond, &lock, INFINITE, 0);
    ReleaseSRWLockExclusive(&lock);
    WaitForMultipleObjects(4, th, TRUE, INFINITE);
    printf("counter %d inits %d\n", counter, inits);

    h = CreateThread(NULL, 0, waker, NULL, 0, NULL);
    while (addr == 0)
        WaitOnAddress(&addr, &zero, sizeof addr, INFINITE);
    WaitForSingleObject(h, INFINITE);
    printf("addr %ld time %d\n", addr, GetTickCount64() - t0 >= 10);

    printf("description %d", SetThreadDescription(GetCurrentThread(), L"tcc") >= 0);
    GetThreadDescription(GetCurrentThread(), &desc);
    printf(" %ls\n", desc);
    LocalFree(desc);

    GetTempPathA(sizeof path, path);
    strcat(path, "tcc174.tmp");
    h = CreateFileA(path, GENERIC_READ | GENERIC_WRITE | DELETE, 0, NULL,
                    CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    WriteFile(h, "12345", 5, &size, NULL);
    GetFileInformationByHandleEx(h, FileStandardInfo, &std, sizeof std);
    GetFileSizeEx(h, &li);
    printf("file %d %d", (int)std.EndOfFile.QuadPart, (int)li.QuadPart);
    n = GetFinalPathNameByHandleA(h, self, sizeof self, FILE_NAME_NORMALIZED);
    printf(" %d", n > 10 && !strncmp(self, "\\\\?\\", 4)
           && !stricmp(self + n - 10, "tcc174.tmp"));
    printf(" %d", SetFileInformationByHandle(h, FileDispositionInfo, &disp,
                                             sizeof disp));
    CloseHandle(h);
    printf(" %d\n", GetFileAttributesA(path) == INVALID_FILE_ATTRIBUTES);

    size = sizeof self;
    printf("image %d\n", QueryFullProcessImageNameA(GetCurrentProcess(), 0,
                                                    self, &size));
    h = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    pe.dwSize = sizeof pe;
    n = 0;
    if (Process32First(h, &pe))
        do
            if (pe.th32ProcessID == GetCurrentProcessId())
                n += size > strlen(pe.szExeFile) && !stricmp(pe.szExeFile,
                        self + size - strlen(pe.szExeFile));
        while (Process32Next(h, &pe));
    CloseHandle(h);
    printf("snapshot %d\n", n);

    GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof pmc);
    GetModuleInformation(GetCurrentProcess(), GetModuleHandle(NULL), &mi,
                         sizeof mi);
    GlobalMemoryStatusEx(&ms);
    GetNativeSystemInfo(&si);
    printf("memory %d %d %d %d\n", pmc.WorkingSetSize > 100000,
           mi.lpBaseOfDll == GetModuleHandle(NULL),
           ms.ullTotalPhys > 1 << 28,
           si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_AMD64
           || si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_ARM64);
    printf("dll dirs %d\n",
           SetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_DEFAULT_DIRS));
    return 0;
}
