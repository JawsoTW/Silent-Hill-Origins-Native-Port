// port 5549 (TEST): the NORECOMP exe (5548b) stopped 3 times in ~27 starts on the Ally X inside raylib's InitWindow
// (GLFW making the window), killed by Windows' CoreMessaging.dll (fail-fast 0xE0464645, offset 0x51533), never the
// normal exe. CoreMessaging is what the text-input / touch-keyboard (IME) side of a new window talks through, and the
// Ally X has a touch screen. With PS2X_5549_NOIME=1 the IME is switched off for the whole game before the window is
// made (ImmDisableIME(-1): the game never takes typed text), to test that idea. Always: one flushed log line just
// before the window, so a stop there is visible in the log. Off (no PS2X_5549_NOIME): only the line.
#include <cstdio>
#include <cstdlib>
#include <atomic>
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <tlhelp32.h>
#endif

// port 5549b: which OS thread makes the window, and how many threads the game has by then (logged), so a start that
// stops there can be compared with one that doesn't; SDL's start-up logs its own thread against this one
std::atomic<unsigned long> g_windowThread5549{0};
static unsigned long osThreadId5549()
{
#if defined(_WIN32)
    return GetCurrentThreadId();
#else
    return 0;
#endif
}
void ps2xLogSdlInit5549(const char *what)
{
    const unsigned long me = osThreadId5549(), win = g_windowThread5549.load();
    std::fprintf(stderr, "[start] port 5549: %s on thread %lu (%s)\n", what, me,
                 win == 0 ? "before the window is made" : me == win ? "the window's thread" : "NOT the window's thread");
    std::fflush(stderr);
}

void ps2xBeforeWindow5549()
{
    const char *e = std::getenv("PS2X_5549_NOIME");
    const bool noIme = e && e[0] == '1';
#if defined(_WIN32)
    if (noIme)
    {
        bool done = false;
        if (HMODULE imm = LoadLibraryA("imm32.dll"))
            if (auto disable = reinterpret_cast<BOOL(WINAPI *)(DWORD)>(reinterpret_cast<void *>(GetProcAddress(imm, "ImmDisableIME"))))
                done = disable(static_cast<DWORD>(-1)) != FALSE;
        std::fprintf(stderr, "[start] port 5549: IME %s for the game (PS2X_5549_NOIME=1)\n", done ? "switched off" : "could not be switched off");
    }
#else
    (void)noIme;
#endif
    g_windowThread5549 = osThreadId5549();
    int threads = -1;
#if defined(_WIN32)
    if (HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0); snap != INVALID_HANDLE_VALUE)
    {
        THREADENTRY32 te{};
        te.dwSize = sizeof te;
        threads = 0;
        const DWORD pid = GetCurrentProcessId();
        for (BOOL ok = Thread32First(snap, &te); ok; ok = Thread32Next(snap, &te))
            if (te.th32OwnerProcessID == pid)
                ++threads;
        CloseHandle(snap);
    }
#endif
    std::fprintf(stderr, "[start] port 5549: making the window on thread %lu (%d threads in the game now)\n",
                 g_windowThread5549.load(), threads);
    std::fflush(stderr);
    std::fflush(stdout);
}
