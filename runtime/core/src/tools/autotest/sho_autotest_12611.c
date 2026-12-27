/* port 12611 (12-25: "Make sure to check on the tests make it a rule, so that you can close the app when it is
   stalled"): the test run watches the game. autotest.bat / autotest.sh start sho through

   sho_autotest run <game log> <seconds> <game exe> [args ...]

   which starts the game, waits for it, and closes it (only that process, by its own handle / pid) when it has stalled:
     - the game log hasn't grown for AUTOTEST_STALL_SECONDS (default 120 s; the game writes lines all through a spot:
       loads, sweep steps, sounds, the recorder);
     - the game's own watchdog wrote "[hang] no frame for N s" with N of 29 or more (sho patch 0052 writes its 6th and
       last line for one stop at ~30 s; a paused game and the boot's model / shader wait (11021) don't write those);
     - Windows: the game's window hasn't answered Windows for 60 s in a row (IsHungAppWindow: the window loop itself is
       stuck, where neither of the above can say anything);
     - the spot ran over <seconds> + 180 s (PS2X_RUN_SECONDS is the game's own limit; this is for when it can't act).
   On a stall it adds "[autotest] port 12611: STALL (<why>) after N s, the test closed the game" to the game log (so
   the log copy, scan.txt (FREEZE) and the fix checks have it), prints it, and exits 3. Otherwise the game's own exit
   code. AUTOTEST_NO_WATCH=1 (or no sho_autotest): the game is started straight as before. Plain C. */

#ifdef _WIN32
#include <windows.h>
#else
#include <errno.h>
#include <signal.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#endif

typedef struct
{
    long long size;
    long long stamp;
} LogState12611;

static void logState12611(const char *path, LogState12611 *s)
{
#ifdef _WIN32
    WIN32_FILE_ATTRIBUTE_DATA a;
    s->size = -1;
    s->stamp = 0;
    if (GetFileAttributesExA(path, GetFileExInfoStandard, &a))
    {
        s->size = ((long long)a.nFileSizeHigh << 32) | a.nFileSizeLow;
        s->stamp = ((long long)a.ftLastWriteTime.dwHighDateTime << 32) | a.ftLastWriteTime.dwLowDateTime;
    }
#else
    struct stat st;
    s->size = -1;
    s->stamp = 0;
    if (stat(path, &st) == 0)
    {
        s->size = (long long)st.st_size;
        s->stamp = (long long)st.st_mtime;
    }
#endif
}

/* the newest "[hang] no frame for N s" in the part of the log not read yet; returns N (or 0) */
static double newestHang12611(const char *path, long long *readTo)
{
    FILE *f = fopen(path, "rb");
    char line[2048];
    double best = 0.0;
    long long end;
    if (!f)
        return 0.0;
    fseek(f, 0, SEEK_END);
    end = (long long)ftell(f);
    if (end < *readTo) /* the game started its log again */
        *readTo = 0;
    fseek(f, (long)*readTo, SEEK_SET);
    while (fgets(line, sizeof line, f))
    {
        const char *p = strstr(line, "[hang] no frame for ");
        if (p)
        {
            const double n = atof(p + 20);
            best = n; /* the newest one counts */
        }
    }
    *readTo = (long long)ftell(f);
    fclose(f);
    return best;
}

static double now12611(void)
{
#ifdef _WIN32
    return (double)GetTickCount64() / 1000.0;
#else
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec + (double)t.tv_nsec / 1e9;
#endif
}

static void sleep12611(int ms)
{
#ifdef _WIN32
    Sleep((DWORD)ms);
#else
    usleep((useconds_t)ms * 1000u);
#endif
}

#ifdef _WIN32
typedef struct
{
    DWORD pid;
    int windows, hung;
} HungFind12611;

static BOOL CALLBACK hungEach12611(HWND w, LPARAM lp)
{
    HungFind12611 *h = (HungFind12611 *)lp;
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    if (pid == h->pid && IsWindowVisible(w))
    {
        ++h->windows;
        if (IsHungAppWindow(w))
            ++h->hung;
    }
    return TRUE;
}
#endif

static int watchRun(int argc, char **argv)
{
    const char *logPath, *e;
    double stallSec = 120.0, capSec, start, lastGrow, hungSince = -1.0, t;
    LogState12611 last, cur;
    long long readTo = 0;
    char why[160];
    int code = 0, stalled = 0, fresh = 0; /* fresh: the game has opened its new log (the last one is moved to logs\backup first) */
    if (argc < 5)
        return 2;
    logPath = argv[2];
    capSec = atof(argv[3]);
    if (capSec <= 0.0)
        capSec = 600.0;
    capSec += 180.0;
    if ((e = getenv("AUTOTEST_STALL_SECONDS")) != NULL && atof(e) > 0.0)
        stallSec = atof(e);
    (void)hungSince;
    logState12611(logPath, &last);
    why[0] = 0;
#ifdef _WIN32
    {
        char cmd[8192];
        size_t n = 0;
        int i;
        STARTUPINFOA si;
        PROCESS_INFORMATION pi;
        for (i = 4; i < argc && n + strlen(argv[i]) + 4 < sizeof cmd; ++i)
            n += (size_t)snprintf(cmd + n, sizeof cmd - n, "%s\"%s\"", i > 4 ? " " : "", argv[i]);
        memset(&si, 0, sizeof si);
        si.cb = sizeof si;
        memset(&pi, 0, sizeof pi);
        if (!CreateProcessA(NULL, cmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi))
        {
            fprintf(stderr, "sho_autotest: couldn't start %s (error %lu)\n", argv[4], (unsigned long)GetLastError());
            return 2;
        }
        start = lastGrow = now12611();
        for (;;)
        {
            DWORD ec;
            if (WaitForSingleObject(pi.hProcess, 1000) == WAIT_OBJECT_0)
            {
                GetExitCodeProcess(pi.hProcess, &ec);
                code = (int)ec;
                break;
            }
            t = now12611();
            logState12611(logPath, &cur);
            if (cur.size != last.size || cur.stamp != last.stamp)
            {
                last = cur;
                lastGrow = t;
                if (!fresh)
                    readTo = 0; /* the last run's "[hang]" lines aren't read */
                fresh = 1;
            }
            {
                HungFind12611 h;
                h.pid = pi.dwProcessId;
                h.windows = h.hung = 0;
                EnumWindows(hungEach12611, (LPARAM)&h);
                if (h.windows > 0 && h.hung == h.windows)
                {
                    if (hungSince < 0.0)
                        hungSince = t;
                }
                else
                    hungSince = -1.0;
            }
            {
                const double hang = fresh ? newestHang12611(logPath, &readTo) : 0.0;
                if (hang >= 29.0)
                    snprintf(why, sizeof why, "the game's watchdog: no frame for %.0f s", hang);
            }
            if (!why[0] && t - lastGrow >= stallSec)
                snprintf(why, sizeof why, "the game log hasn't moved for %.0f s", t - lastGrow);
            if (!why[0] && hungSince >= 0.0 && t - hungSince >= 60.0)
                snprintf(why, sizeof why, "the game window hasn't answered for %.0f s", t - hungSince);
            if (!why[0] && t - start >= capSec)
                snprintf(why, sizeof why, "over the spot's time by 180 s");
            if (why[0])
            {
                stalled = 1;
                TerminateProcess(pi.hProcess, 3);
                WaitForSingleObject(pi.hProcess, 10000);
                break;
            }
        }
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
#else
    {
        pid_t pid = fork();
        if (pid < 0)
        {
            fprintf(stderr, "sho_autotest: couldn't start %s\n", argv[4]);
            return 2;
        }
        if (pid == 0)
        {
            execv(argv[4], &argv[4]);
            _exit(127);
        }
        start = lastGrow = now12611();
        for (;;)
        {
            int st = 0;
            const pid_t r = waitpid(pid, &st, WNOHANG);
            if (r == pid)
            {
                code = WIFEXITED(st) ? WEXITSTATUS(st) : 1;
                break;
            }
            if (r < 0 && errno != EINTR)
                break;
            sleep12611(1000);
            t = now12611();
            logState12611(logPath, &cur);
            if (cur.size != last.size || cur.stamp != last.stamp)
            {
                last = cur;
                lastGrow = t;
                if (!fresh)
                    readTo = 0; /* the last run's "[hang]" lines aren't read */
                fresh = 1;
            }
            {
                const double hang = fresh ? newestHang12611(logPath, &readTo) : 0.0;
                if (hang >= 29.0)
                    snprintf(why, sizeof why, "the game's watchdog: no frame for %.0f s", hang);
            }
            if (!why[0] && t - lastGrow >= stallSec)
                snprintf(why, sizeof why, "the game log hasn't moved for %.0f s", t - lastGrow);
            if (!why[0] && t - start >= capSec)
                snprintf(why, sizeof why, "over the spot's time by 180 s");
            if (why[0])
            {
                int i;
                stalled = 1;
                kill(pid, SIGTERM);
                for (i = 0; i < 10 && waitpid(pid, &st, WNOHANG) != pid; ++i)
                    sleep12611(1000);
                if (i == 10)
                {
                    kill(pid, SIGKILL);
                    waitpid(pid, &st, 0);
                }
                break;
            }
        }
    }
#endif
    if (stalled)
    {
        FILE *f = fopen(logPath, "ab");
        const double after = now12611() - start;
        if (f)
        {
            fprintf(f, "\n[autotest] port 12611: STALL (%s) after %.0f s, the test closed the game\n", why, after);
            fclose(f);
        }
        printf("    STALL (%s) after %.0f s: the test closed the game, going on with the next spot\n", why, after);
        return 3;
    }
    return code;
}
