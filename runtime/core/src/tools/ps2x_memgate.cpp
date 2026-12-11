// sho patch 0063: ps2x_memgate -- a compiler launcher that admits compiles by free memory.
//
// Compiling the recompiled game (~1,200 unity batches of generated code at /O2) takes a few GB per compiler, and
// one compiler per CPU thread needs more RAM than the PC has, while a job count chosen in advance ("one per 4 GB")
// leaves most of the CPU idle. So the build runs with one job per thread and this program in front of every
// compile (CMake's CXX_COMPILER_LAUNCHER): it starts the compiler when memory allows and waits otherwise.
//
// Admission rule (checked under a global mutex, so starts are sequential):
//   available physical memory - sum over compilers started in the last YOUNG seconds of
//                               max(0, RESERVE - that compiler's working set so far)
//   must be at least FREE_PERCENT of the PC's memory. A compiler's memory grows as the optimizer works, so a
//   young one is counted at RESERVE (what a batch typically grows to) less what it already uses; older ones are
//   already in the available figure. With no compiler running at all the compile starts regardless.
// Environment: PS2X_MEMGATE_FREE_PERCENT (20), PS2X_MEMGATE_RESERVE_MB (3072), PS2X_MEMGATE_YOUNG_SECONDS (60),
// PS2X_MEMGATE_LOG=1 prints each wait to stderr.
//
// Usage (by CMake): ps2x_memgate.exe <compiler> <args...>   -- the rest of the command line is run as is, the
// compiler's exit code is returned, and its console output (ninja reads /showIncludes from it) is inherited.

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <psapi.h>
#include <tlhelp32.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>

namespace
{
    unsigned long long envNumber(const char *name, unsigned long long fallback)
    {
        const char *value = std::getenv(name);
        if (!value || !*value)
            return fallback;
        char *end = nullptr;
        const unsigned long long parsed = std::strtoull(value, &end, 10);
        return end && end != value ? parsed : fallback;
    }

    // the command line after our own program name
    const wchar_t *restOfCommandLine()
    {
        const wchar_t *p = GetCommandLineW();
        if (*p == L'"')
        {
            ++p;
            while (*p && *p != L'"')
                ++p;
            if (*p == L'"')
                ++p;
        }
        else
        {
            while (*p && *p != L' ' && *p != L'\t')
                ++p;
        }
        while (*p == L' ' || *p == L'\t')
            ++p;
        return p;
    }

    bool isCompilerName(const wchar_t *exe)
    {
        return _wcsicmp(exe, L"cl.exe") == 0 || _wcsicmp(exe, L"clang-cl.exe") == 0 || _wcsicmp(exe, L"clang++.exe") == 0 ||
               _wcsicmp(exe, L"link.exe") == 0;
    }

    struct Compilers
    {
        unsigned running = 0;
        unsigned young = 0;
        unsigned long long reserve = 0; // bytes still expected from the young ones
    };

    Compilers countCompilers(unsigned long long youngSeconds, unsigned long long reserveBytes)
    {
        Compilers result;
        HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snapshot == INVALID_HANDLE_VALUE)
            return result;
        FILETIME nowFt;
        GetSystemTimeAsFileTime(&nowFt);
        ULARGE_INTEGER now;
        now.LowPart = nowFt.dwLowDateTime;
        now.HighPart = nowFt.dwHighDateTime;
        PROCESSENTRY32W entry;
        entry.dwSize = sizeof entry;
        for (BOOL ok = Process32FirstW(snapshot, &entry); ok; ok = Process32NextW(snapshot, &entry))
        {
            if (!isCompilerName(entry.szExeFile))
                continue;
            ++result.running;
            HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, entry.th32ProcessID);
            if (!process)
                continue;
            FILETIME created, exited, kernel, user;
            if (GetProcessTimes(process, &created, &exited, &kernel, &user))
            {
                ULARGE_INTEGER start;
                start.LowPart = created.dwLowDateTime;
                start.HighPart = created.dwHighDateTime;
                const unsigned long long ageSeconds = now.QuadPart > start.QuadPart ? (now.QuadPart - start.QuadPart) / 10000000ull : 0ull;
                if (ageSeconds < youngSeconds)
                {
                    ++result.young;
                    PROCESS_MEMORY_COUNTERS memory;
                    memory.cb = sizeof memory;
                    unsigned long long used = 0;
                    if (GetProcessMemoryInfo(process, &memory, sizeof memory))
                        used = memory.WorkingSetSize;
                    result.reserve += used < reserveBytes ? reserveBytes - used : 0ull;
                }
            }
            CloseHandle(process);
        }
        CloseHandle(snapshot);
        return result;
    }
}

int main()
{
    const wchar_t *rest = restOfCommandLine();
    if (!*rest)
    {
        std::fprintf(stderr, "ps2x_memgate: usage: ps2x_memgate <compiler> <args...>\n");
        return 1;
    }

    const unsigned long long freePercent = envNumber("PS2X_MEMGATE_FREE_PERCENT", 20);
    const unsigned long long reserveBytes = envNumber("PS2X_MEMGATE_RESERVE_MB", 3072) << 20;
    const unsigned long long youngSeconds = envNumber("PS2X_MEMGATE_YOUNG_SECONDS", 60);
    const bool log = envNumber("PS2X_MEMGATE_LOG", 0) != 0;

    HANDLE mutex = CreateMutexW(nullptr, FALSE, L"Local\\ps2x_memgate_admission");
    unsigned waited = 0;
    for (;;)
    {
        if (mutex)
            WaitForSingleObject(mutex, INFINITE); // WAIT_ABANDONED counts as acquired
        MEMORYSTATUSEX status;
        status.dwLength = sizeof status;
        bool admit = true;
        if (GlobalMemoryStatusEx(&status))
        {
            const Compilers compilers = countCompilers(youngSeconds, reserveBytes);
            const unsigned long long floor = status.ullTotalPhys / 100ull * freePercent;
            const unsigned long long available = status.ullAvailPhys > compilers.reserve ? status.ullAvailPhys - compilers.reserve : 0ull;
            admit = compilers.running == 0 || available >= floor;
            if (!admit && log && (waited % 15u) == 0u)
                std::fprintf(stderr, "[memgate] waiting: %llu MB free, %u compilers (%u young, %llu MB reserved), need %llu MB\n",
                             status.ullAvailPhys >> 20, compilers.running, compilers.young, compilers.reserve >> 20, floor >> 20);
        }
        if (admit)
        {
            // started while the mutex is held, so the next gate's count includes this compiler
            size_t length = std::wcslen(rest);
            wchar_t *commandLine = static_cast<wchar_t *>(std::malloc((length + 1) * sizeof(wchar_t)));
            if (!commandLine)
            {
                if (mutex)
                    ReleaseMutex(mutex);
                std::fprintf(stderr, "ps2x_memgate: out of memory\n");
                return 1;
            }
            std::memcpy(commandLine, rest, (length + 1) * sizeof(wchar_t));
            STARTUPINFOW startup;
            std::memset(&startup, 0, sizeof startup);
            startup.cb = sizeof startup;
            PROCESS_INFORMATION process;
            std::memset(&process, 0, sizeof process);
            const BOOL started = CreateProcessW(nullptr, commandLine, nullptr, nullptr, TRUE, 0, nullptr, nullptr, &startup, &process);
            const DWORD startError = GetLastError();
            if (mutex)
                ReleaseMutex(mutex);
            if (!started)
            {
                std::fprintf(stderr, "ps2x_memgate: couldn't start the compiler (error %lu): %ls\n", startError, commandLine);
                std::free(commandLine);
                return 1;
            }
            std::free(commandLine);
            CloseHandle(process.hThread);
            WaitForSingleObject(process.hProcess, INFINITE);
            DWORD exitCode = 1;
            GetExitCodeProcess(process.hProcess, &exitCode);
            CloseHandle(process.hProcess);
            return static_cast<int>(exitCode);
        }
        if (mutex)
            ReleaseMutex(mutex);
        ++waited;
        Sleep(700 + static_cast<DWORD>(GetCurrentProcessId() % 600u)); // spread the gates' polls
    }
}
#else
#include <cstdio>
int main()
{
    std::fprintf(stderr, "ps2x_memgate is for Windows builds\n");
    return 1;
}
#endif
