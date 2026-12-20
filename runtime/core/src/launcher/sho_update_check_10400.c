/* port 10400 (12-18: "the launcher still can lag when it's checking for updates"): the update check runs in a
   second copy of launcher.exe that opens no window, so the launcher's own window never waits on it.

   Why a second copy: 8801 already ran the check on its own thread, but inside the launcher. The first WinHTTP + TLS
   call loads a stack of Windows DLLs and starts their worker threads, and every DLL load and thread start holds the
   process-wide loader lock (the antivirus also scans each DLL as it loads). The window thread's graphics driver, SDL's
   controller and timer code need that same lock, so the window stalled while a check ran; closing the launcher (or
   Play) during a check also waited for the network timeouts. In its own process none of that touches the window.

   Parent side (sho10400Run): starts this same .exe with SHO10400_SWITCH and the repository, asset name and test folder
   as arguments; its stdout is a pipe back to us and nothing else is handed to it. No console, below normal priority.
   The waiting thread only reads the pipe and watches the process (no DLLs, no network). sho10400Abort ends it at once.
   No cmd.exe or PowerShell is started: only launcher.exe itself.

   Child side (sho10400IsChild / sho10400Write): sho_launcher_update.cpp sees the switch while the program starts, before
   main (no window, no SDL, no settings read), checks, prints "key=value" lines and quits.

   PS2X_10400_OFF=1: the check runs inside the launcher again, as 8801-8806 did. */
#include "sho_update_check_10400.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <shellapi.h>
#endif

static void copyText(char *dst, size_t cap, const char *src)
{
    size_t n;
    if (!dst || cap == 0)
        return;
    n = strlen(src);
    if (n >= cap)
        n = cap - 1;
    memcpy(dst, src, n);
    dst[n] = '\0';
}

int sho10400Off(void)
{
    const char *e = getenv("PS2X_10400_OFF");
    return e && e[0] && e[0] != '0';
}

int sho10400Get(const char *answer, const char *key, char *val, size_t cap)
{
    const size_t klen = strlen(key);
    const char *line = answer;
    if (cap)
        val[0] = '\0';
    while (line && *line)
    {
        const char *end = strchr(line, '\n');
        size_t len = end ? (size_t)(end - line) : strlen(line);
        if (len > 0 && line[len - 1] == '\r')
            --len;
        if (len > klen && strncmp(line, key, klen) == 0 && line[klen] == '=')
        {
            size_t n = len - klen - 1;
            if (cap == 0)
                return 1;
            if (n >= cap)
                n = cap - 1;
            memcpy(val, line + klen + 1, n);
            val[n] = '\0';
            return 1;
        }
        line = end ? end + 1 : NULL;
    }
    return 0;
}

#if defined(_WIN32)

static SRWLOCK s_lock = SRWLOCK_INIT;
static HANDLE s_proc = NULL;          /* (s_lock) the running check copy */
static volatile LONG s_abort = 0;     /* the launcher is closing */
static volatile LONG s_atexitSet = 0;

void sho10400Abort(void)
{
    InterlockedExchange(&s_abort, 1);
    AcquireSRWLockShared(&s_lock);
    if (s_proc)
        TerminateProcess(s_proc, 3);
    ReleaseSRWLockShared(&s_lock);
}

static wchar_t *widen(const char *s)
{
    const int n = MultiByteToWideChar(CP_UTF8, 0, s, -1, NULL, 0);
    wchar_t *w = (wchar_t *)malloc((size_t)(n > 0 ? n : 1) * sizeof(wchar_t));
    if (!w)
        return NULL;
    if (n <= 0 || !MultiByteToWideChar(CP_UTF8, 0, s, -1, w, n))
        w[0] = L'\0';
    return w;
}

static void narrow(const wchar_t *w, char *dst, size_t cap)
{
    if (!cap)
        return;
    dst[0] = '\0';
    if (!WideCharToMultiByte(CP_UTF8, 0, w, -1, dst, (int)cap, NULL, NULL))
        dst[0] = '\0';
    dst[cap - 1] = '\0';
}

/* adds " arg" to the command line, quoted the way CommandLineToArgvW reads it back (backslashes before a quote
   doubled). dst has room for 2 * wcslen(arg) + 4 more characters */
static void addArg(wchar_t *dst, const wchar_t *arg)
{
    size_t len = wcslen(dst);
    const wchar_t *p;
    dst[len++] = L' ';
    dst[len++] = L'"';
    for (p = arg;; ++p)
    {
        size_t slashes = 0, i;
        while (*p == L'\\')
            ++slashes, ++p;
        if (*p == L'\0')
        {
            for (i = 0; i < slashes * 2; ++i)
                dst[len++] = L'\\';
            break;
        }
        if (*p == L'"')
        {
            for (i = 0; i < slashes * 2 + 1; ++i)
                dst[len++] = L'\\';
        }
        else
            for (i = 0; i < slashes; ++i)
                dst[len++] = L'\\';
        dst[len++] = *p;
    }
    dst[len++] = L'"';
    dst[len] = L'\0';
}

int sho10400Run(const char *repo, const char *asset, const char *testSrc, unsigned timeoutMs, char *out, size_t outCap,
                char *why, size_t whyCap)
{
    wchar_t *exe = NULL, *wRepo = NULL, *wAsset = NULL, *wTest = NULL, *cmd = NULL;
    HANDLE rd = NULL, wr = NULL;
    SECURITY_ATTRIBUTES sa;
    STARTUPINFOEXW si;
    PROCESS_INFORMATION pi;
    LPPROC_THREAD_ATTRIBUTE_LIST list = NULL;
    SIZE_T listSize = 0;
    DWORD flags, n, start;
    size_t got = 0, cap;
    int started = 0, finished = 0, timedOut = 0;
    char scratch[4096];

    if (outCap)
        out[0] = '\0';
    if (whyCap)
        why[0] = '\0';
    if (InterlockedCompareExchange(&s_atexitSet, 1, 0) == 0)
        atexit(sho10400Abort); /* runs before the launcher's own static objects are destroyed (it is registered later) */
    if (s_abort)
    {
        copyText(why, whyCap, "the launcher is closing");
        return 1;
    }

    exe = (wchar_t *)malloc(32768 * sizeof(wchar_t));
    wRepo = widen(repo);
    wAsset = widen(asset);
    wTest = widen(testSrc ? testSrc : "");
    if (!exe || !wRepo || !wAsset || !wTest)
    {
        copyText(why, whyCap, "out of memory");
        goto done;
    }
    n = GetModuleFileNameW(NULL, exe, 32768);
    if (n == 0 || n >= 32768)
    {
        copyText(why, whyCap, "couldn't find launcher.exe's own path");
        goto done;
    }
    cap = (wcslen(exe) + wcslen(wRepo) + wcslen(wAsset) + wcslen(wTest)) * 2 + 64 + sizeof(SHO10400_SWITCH);
    cmd = (wchar_t *)malloc(cap * sizeof(wchar_t));
    if (!cmd)
    {
        copyText(why, whyCap, "out of memory");
        goto done;
    }
    cmd[0] = L'\0';
    addArg(cmd, exe);
    memmove(cmd, cmd + 1, (wcslen(cmd) + 1) * sizeof(wchar_t)); /* (no space before the program's own name) */
    wcscat(cmd, L" " SHO10400_SWITCH_W);
    addArg(cmd, wRepo);
    addArg(cmd, wAsset);
    addArg(cmd, wTest);

    sa.nLength = sizeof sa;
    sa.lpSecurityDescriptor = NULL;
    sa.bInheritHandle = TRUE;
    if (!CreatePipe(&rd, &wr, &sa, 1 << 16))
    {
        snprintf(why, whyCap, "no pipe (error %lu)", (unsigned long)GetLastError());
        goto done;
    }
    SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);

    ZeroMemory(&si, sizeof si);
    ZeroMemory(&pi, sizeof pi);
    si.StartupInfo.cb = sizeof si;
    si.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
    si.StartupInfo.hStdInput = NULL;
    si.StartupInfo.hStdOutput = wr;
    si.StartupInfo.hStdError = NULL;
    flags = CREATE_NO_WINDOW | BELOW_NORMAL_PRIORITY_CLASS;
    /* only the pipe is handed to the copy, none of the launcher's other open files */
    InitializeProcThreadAttributeList(NULL, 1, 0, &listSize);
    list = listSize ? (LPPROC_THREAD_ATTRIBUTE_LIST)malloc(listSize) : NULL;
    if (list && InitializeProcThreadAttributeList(list, 1, 0, &listSize))
    {
        if (UpdateProcThreadAttribute(list, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, &wr, sizeof wr, NULL, NULL))
        {
            si.lpAttributeList = list;
            flags |= EXTENDED_STARTUPINFO_PRESENT;
        }
        else
            DeleteProcThreadAttributeList(list);
    }
    if (!si.lpAttributeList)
    {
        free(list);
        list = NULL;
        si.StartupInfo.cb = sizeof si.StartupInfo;
    }
    if (!CreateProcessW(exe, cmd, NULL, NULL, TRUE, flags, NULL, NULL, &si.StartupInfo, &pi))
    {
        snprintf(why, whyCap, "launcher.exe couldn't start a copy of itself (error %lu)", (unsigned long)GetLastError());
        goto done;
    }
    started = 1;
    CloseHandle(wr); /* (ours: the pipe ends when the copy quits) */
    wr = NULL;
    CloseHandle(pi.hThread);
    AcquireSRWLockExclusive(&s_lock);
    s_proc = pi.hProcess;
    ReleaseSRWLockExclusive(&s_lock);
    if (s_abort)
        TerminateProcess(pi.hProcess, 3);

    /* read as it comes (so a long answer never fills the pipe), until the copy has quit and the pipe is empty */
    start = GetTickCount();
    for (;;)
    {
        DWORD avail = 0, rdn = 0;
        while (PeekNamedPipe(rd, NULL, 0, NULL, &avail, NULL) && avail > 0)
        {
            char *dst = got + 1 < outCap ? out + got : scratch;
            DWORD room = got + 1 < outCap ? (DWORD)(outCap - 1 - got) : (DWORD)sizeof scratch;
            if (room > avail)
                room = avail;
            if (!ReadFile(rd, dst, room, &rdn, NULL) || rdn == 0)
                break;
            if (dst != scratch)
            {
                got += rdn;
                out[got] = '\0';
            }
        }
        if (finished)
            break;
        if (WaitForSingleObject(pi.hProcess, 50) == WAIT_OBJECT_0)
            finished = 1; /* (once more round: what is left in the pipe) */
        else if (s_abort || GetTickCount() - start > timeoutMs)
        {
            timedOut = !s_abort;
            TerminateProcess(pi.hProcess, 3);
            WaitForSingleObject(pi.hProcess, 2000);
            finished = 1;
        }
    }
    if (timedOut)
        snprintf(why, whyCap, "the update check took over %u s", timeoutMs / 1000);
    else if (s_abort)
        copyText(why, whyCap, "the launcher is closing");

    AcquireSRWLockExclusive(&s_lock);
    s_proc = NULL;
    ReleaseSRWLockExclusive(&s_lock);
    CloseHandle(pi.hProcess);

done:
    if (list)
    {
        DeleteProcThreadAttributeList(list);
        free(list);
    }
    if (rd)
        CloseHandle(rd);
    if (wr)
        CloseHandle(wr);
    free(cmd);
    free(wTest);
    free(wAsset);
    free(wRepo);
    free(exe);
    return started;
}

int sho10400IsChild(char *repo, size_t repoCap, char *asset, size_t assetCap, char *testSrc, size_t testCap)
{
    const wchar_t *line = GetCommandLineW();
    LPWSTR *argv;
    int argc = 0, is;
    if (!line || !wcsstr(line, SHO10400_SWITCH_W)) /* (cheap test first: every ordinary start ends here) */
        return 0;
    argv = CommandLineToArgvW(line, &argc);
    if (!argv)
        return 0;
    is = argc >= 5 && wcscmp(argv[1], SHO10400_SWITCH_W) == 0;
    if (is)
    {
        narrow(argv[2], repo, repoCap);
        narrow(argv[3], asset, assetCap);
        narrow(argv[4], testSrc, testCap);
    }
    LocalFree(argv);
    return is;
}

void sho10400Write(const char *text, size_t n)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    while (h && h != INVALID_HANDLE_VALUE && n > 0)
    {
        DWORD wrote = 0;
        if (!WriteFile(h, text, (DWORD)(n > 65536 ? 65536 : n), &wrote, NULL) || wrote == 0)
            break;
        text += wrote;
        n -= wrote;
    }
}

#else /* Linux: the check already runs in curl, its own process (sho_launcher_update.cpp) */

int sho10400Run(const char *repo, const char *asset, const char *testSrc, unsigned timeoutMs, char *out, size_t outCap,
                char *why, size_t whyCap)
{
    (void)repo, (void)asset, (void)testSrc, (void)timeoutMs;
    if (outCap)
        out[0] = '\0';
    copyText(why, whyCap, "not needed here");
    return 0;
}
void sho10400Abort(void) {}
int sho10400IsChild(char *repo, size_t repoCap, char *asset, size_t assetCap, char *testSrc, size_t testCap)
{
    (void)repo, (void)repoCap, (void)asset, (void)assetCap, (void)testSrc, (void)testCap;
    return 0;
}
void sho10400Write(const char *text, size_t n) { fwrite(text, 1, n, stdout); }

#endif
