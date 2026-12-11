// port 5557 (TEST, 12-04; v3): the start-up quit on the Ally X is a fail-fast in Windows' CoreMessaging.dll on its
// own input-host thread inside our process, with parameter 0xD0000008 = STATUS_INVALID_HANDLE: a handle it owns was
// no longer valid. The usual cause is someone else in the process closing a handle twice: the second close hits a
// number Windows has meanwhile given to CoreMessaging. With PS2X_5557_STRICT_HANDLES=1 the process turns on Windows'
// strict handle checks before main() (a static object in decomp/runtime, linked straight into the exe), so ANY use or
// close of a bad handle raises an exception right there (0xC0000008), in the code that did it; the crash reporter or
// a WER dump then shows who. The result goes to logs\strict_handles_5557.txt beside the exe (stderr is not the log
// yet this early). SetProcessMitigationPolicy is looked up at run time (the build targets Windows 7 headers).
// Off (default): nothing.
#include <cstdio>
#include <cstdlib>
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace
{
struct StrictHandles5557
{
    StrictHandles5557()
    {
        const char *e = std::getenv("PS2X_5557_STRICT_HANDLES");
        if (!(e && e[0] == '1'))
            return;
#if defined(_WIN32)
        struct Policy // PROCESS_MITIGATION_STRICT_HANDLE_CHECK_POLICY: bit 0 raise on invalid handle, bit 1 permanent
        {
            DWORD flags;
        } p{0x3u};
        typedef BOOL(WINAPI * SetPolicy)(int policy, PVOID buffer, SIZE_T length);
        const auto set = reinterpret_cast<SetPolicy>(
            reinterpret_cast<void *>(GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "SetProcessMitigationPolicy")));
        const BOOL ok = set ? set(3 /* ProcessStrictHandleCheckPolicy */, &p, sizeof p) : FALSE;
        const DWORD err = ok ? 0u : GetLastError();
        wchar_t path[MAX_PATH + 64];
        DWORD n = GetModuleFileNameW(nullptr, path, MAX_PATH);
        while (n > 0 && path[n - 1] != L'\\')
            --n;
        path[n] = 0;
        lstrcatW(path, L"logs\\strict_handles_5557.txt");
        if (FILE *f = _wfopen(path, L"a"))
        {
            std::fprintf(f, "[start] port 5557: pid %lu strict handle checks %s (error %lu)\n", GetCurrentProcessId(),
                         ok ? "on: a bad handle raises 0xC0000008 where it is used" : "could not be turned on", err);
            std::fclose(f);
        }
        std::fprintf(stderr, "[start] port 5557: strict handle checks %s\n", ok ? "on" : "could not be turned on");
#endif
    }
};
const StrictHandles5557 g_strictHandles5557;
} // namespace
