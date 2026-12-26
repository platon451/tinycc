/* newer functions of the Windows API */
#include <windows.h>
#include <tlhelp32.h>
#include <psapi.h>
#include <stdio.h>
#include <string.h>

/* these were added to the .def files, check that they exist */
static const char kernel32_names[] =
    "AcquireSRWLockExclusive AcquireSRWLockShared ActivateActCtx "
    "AddConsoleAliasA AddConsoleAliasW AddDllDirectory "
    "AddLocalAlternateComputerNameA AddLocalAlternateComputerNameW "
    "AddRefActCtx AllocateUserPhysicalPages AssignProcessToJobObject "
    "BindIoCompletionCallback CancelIoEx CancelSynchronousIo "
    "CancelTimerQueueTimer ChangeTimerQueueTimer CheckNameLegalDOS8Dot3A "
    "CheckNameLegalDOS8Dot3W CheckRemoteDebuggerPresent "
    "ConvertFiberToThread ConvertThreadToFiberEx CreateActCtxA "
    "CreateActCtxW CreateEventExA CreateEventExW CreateFiberEx "
    "CreateHardLinkA CreateHardLinkW CreateJobObjectA CreateJobObjectW "
    "CreateMemoryResourceNotification CreateMutexExA CreateMutexExW "
    "CreateSemaphoreExA CreateSemaphoreExW CreateSymbolicLinkA "
    "CreateSymbolicLinkW CreateTimerQueue CreateTimerQueueTimer "
    "CreateWaitableTimerExA CreateWaitableTimerExW DeactivateActCtx "
    "DebugActiveProcessStop DebugBreakProcess DebugSetProcessKillOnExit "
    "DecodePointer DecodeSystemPointer DeleteProcThreadAttributeList "
    "DeleteTimerQueue DeleteTimerQueueEx DeleteTimerQueueTimer "
    "DeleteVolumeMountPointA DeleteVolumeMountPointW "
    "DnsHostnameToComputerNameA DnsHostnameToComputerNameW EncodePointer "
    "EncodeSystemPointer EnumSystemFirmwareTables FindActCtxSectionGuid "
    "FindActCtxSectionStringA FindActCtxSectionStringW FindFirstStreamW "
    "FindFirstVolumeA FindFirstVolumeMountPointA "
    "FindFirstVolumeMountPointW FindFirstVolumeW FindNextStreamW "
    "FindNextVolumeA FindNextVolumeMountPointA FindNextVolumeMountPointW "
    "FindNextVolumeW FindVolumeClose FindVolumeMountPointClose FlsAlloc "
    "FlsFree FlsGetValue FlsSetValue FreeUserPhysicalPages "
    "GetComputerNameExA GetComputerNameExW GetConsoleAliasA "
    "GetConsoleAliasesA GetConsoleAliasesLengthA GetConsoleAliasesLengthW "
    "GetConsoleAliasesW GetConsoleAliasExesA GetConsoleAliasExesLengthA "
    "GetConsoleAliasExesLengthW GetConsoleAliasExesW GetConsoleAliasW "
    "GetConsoleDisplayMode GetConsoleFontSize GetConsoleProcessList "
    "GetConsoleSelectionInfo GetConsoleWindow GetCurrentActCtx "
    "GetCurrentConsoleFont GetCurrentProcessorNumber "
    "GetCurrentThreadStackLimits GetDllDirectoryA GetDllDirectoryW "
    "GetFileInformationByHandleEx GetFileSizeEx GetFinalPathNameByHandleA "
    "GetFinalPathNameByHandleW GetFirmwareEnvironmentVariableA "
    "GetFirmwareEnvironmentVariableW GetLargePageMinimum "
    "GetLogicalProcessorInformation GetNativeSystemInfo GetNLSVersion "
    "GetNumaAvailableMemoryNode GetNumaHighestNodeNumber "
    "GetNumaNodeProcessorMask GetNumaProcessorNode GetProcessHandleCount "
    "GetProcessId GetProcessIdOfThread GetProcessIoCounters "
    "GetProcessWorkingSetSizeEx GetQueuedCompletionStatusEx "
    "GetSystemFileCacheSize GetSystemFirmwareTable GetSystemRegistryQuota "
    "GetSystemTimes GetSystemWindowsDirectoryA GetSystemWindowsDirectoryW "
    "GetSystemWow64DirectoryA GetSystemWow64DirectoryW "
    "GetThreadDescription GetThreadId GetThreadIOPendingFlag "
    "GetTickCount64 GetVolumeNameForVolumeMountPointA "
    "GetVolumeNameForVolumeMountPointW GetVolumePathNameA "
    "GetVolumePathNamesForVolumeNameA GetVolumePathNamesForVolumeNameW "
    "GetVolumePathNameW GlobalMemoryStatusEx HeapQueryInformation "
    "HeapSetInformation IdnToAscii IdnToNameprepUnicode IdnToUnicode "
    "InitializeConditionVariable InitializeCriticalSectionEx "
    "InitializeProcThreadAttributeList InitializeSListHead "
    "InitializeSRWLock InitOnceBeginInitialize InitOnceComplete "
    "InitOnceExecuteOnce InitOnceInitialize InterlockedFlushSList "
    "InterlockedPopEntrySList InterlockedPushEntrySList "
    "IsNLSDefinedString IsNormalizedString IsProcessInJob IsWow64Process "
    "K32EmptyWorkingSet K32EnumProcesses K32EnumProcessModules "
    "K32EnumProcessModulesEx K32GetMappedFileNameA K32GetMappedFileNameW "
    "K32GetModuleBaseNameA K32GetModuleBaseNameW K32GetModuleFileNameExA "
    "K32GetModuleFileNameExW K32GetModuleInformation "
    "K32GetProcessImageFileNameA K32GetProcessImageFileNameW "
    "K32GetProcessMemoryInfo MapUserPhysicalPages "
    "MapUserPhysicalPagesScatter Module32FirstW Module32NextW "
    "MoveFileWithProgressA MoveFileWithProgressW "
    "NeedCurrentDirectoryForExePathA NeedCurrentDirectoryForExePathW "
    "NormalizeString OpenJobObjectA OpenJobObjectW Process32FirstW "
    "Process32NextW ProcessIdToSessionId QueryActCtxW QueryDepthSList "
    "QueryFullProcessImageNameA QueryFullProcessImageNameW "
    "QueryInformationJobObject QueryMemoryResourceNotification "
    "QueryUnbiasedInterruptTime QueueUserWorkItem "
    "RegisterWaitForSingleObject RegisterWaitForSingleObjectEx "
    "ReleaseActCtx ReleaseSRWLockExclusive ReleaseSRWLockShared "
    "RemoveDllDirectory RemoveVectoredContinueHandler "
    "RemoveVectoredExceptionHandler ReOpenFile ReplaceFileA ReplaceFileW "
    "RestoreLastError SetComputerNameExA SetComputerNameExW "
    "SetDefaultDllDirectories SetDllDirectoryA SetDllDirectoryW "
    "SetEnvironmentStringsA SetEnvironmentStringsW "
    "SetFileCompletionNotificationModes SetFileInformationByHandle "
    "SetFileShortNameA SetFileShortNameW SetFileValidData "
    "SetFirmwareEnvironmentVariableA SetFirmwareEnvironmentVariableW "
    "SetInformationJobObject SetProcessWorkingSetSizeEx "
    "SetSystemFileCacheSize SetThreadDescription SetThreadStackGuarantee "
    "SetTimerQueueTimer SetVolumeMountPointA SetVolumeMountPointW "
    "SleepConditionVariableCS SleepConditionVariableSRW "
    "TerminateJobObject TryAcquireSRWLockExclusive "
    "TryAcquireSRWLockShared TzSpecificLocalTimeToSystemTime "
    "UnregisterWait UnregisterWaitEx UpdateProcThreadAttribute "
    "WakeAllConditionVariable WakeConditionVariable "
    "Wow64DisableWow64FsRedirection Wow64EnableWow64FsRedirection "
    "WTSGetActiveConsoleSessionId ZombifyActCtx ";

static const char user32_names[] =
    "BroadcastSystemMessageExA BroadcastSystemMessageExW DefRawInputProc "
    "DeregisterShellHookWindow DisableProcessWindowsGhosting "
    "GetAltTabInfoA GetAltTabInfoW GetClassLongPtrA GetClassLongPtrW "
    "GetLastInputInfo GetLayeredWindowAttributes GetRawInputBuffer "
    "GetRawInputData GetRawInputDeviceInfoA GetRawInputDeviceInfoW "
    "GetRawInputDeviceList GetRegisteredRawInputDevices GetWindowRgnBox "
    "IsGUIThread IsHungAppWindow IsWinEventHookInstalled IsWow64Message "
    "LockWorkStation PrintWindow PrivateExtractIconsA "
    "PrivateExtractIconsW RealGetWindowClassA RealGetWindowClassW "
    "RegisterRawInputDevices RegisterShellHookWindow SetClassLongPtrA "
    "SetClassLongPtrW SetLayeredWindowAttributes UpdateLayeredWindow "
    "UpdateLayeredWindowIndirect UserHandleGrantAccess ";

static const char gdi32_names[] =
    "AddFontMemResourceEx AddFontResourceExA AddFontResourceExW "
    "CreateFontIndirectExA CreateFontIndirectExW GetCharABCWidthsI "
    "GetCharWidthI GetDCBrushColor GetDCPenColor "
    "GetEnhMetaFilePixelFormat GetFontUnicodeRanges GetGlyphIndicesA "
    "GetGlyphIndicesW GetTextExtentExPointI GetTextExtentPointI "
    "RemoveFontMemResourceEx RemoveFontResourceExA RemoveFontResourceExW "
    "SetDCBrushColor SetDCPenColor ";

static void check(const char *dll, const char *p)
{
    char name[100];
    int n, count = 0;
    HMODULE m = LoadLibraryA(dll);
    while (sscanf(p, "%99s%n", name, &n) == 1) {
        p += n;
        if (!GetProcAddress(m, name))
            printf("%s: missing %s\n", dll, name);
        ++count;
    }
    printf("%s %d\n", dll, count > 0);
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

    check("kernel32.dll", kernel32_names);
    check("user32.dll", user32_names);
    check("gdi32.dll", gdi32_names);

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
           si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_AMD64);
    printf("dll dirs %d\n",
           SetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_DEFAULT_DIRS));
    return 0;
}
