/* port 10112: see the header */
#include "ps2x_iopwait_10112.h"

#include <stdio.h>
#include <stdlib.h>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif

struct Ps2xIopWait10112
{
    HANDLE ev;    /* auto-reset: a wake isn't lost if it comes before the wait */
    HANDLE timer; /* high resolution (Windows 10 1803 and later) */
};

Ps2xIopWait10112 *ps2xIopWait10112Make(void)
{
    const char *e = getenv("PS2X_10112_OFF");
    Ps2xIopWait10112 *w;
    if (e && *e == '1')
    {
        fprintf(stderr, "[iop] port 10112: the IOP's thread waits as before (off: PS2X_10112_OFF=1)\n");
        return NULL;
    }
    w = (Ps2xIopWait10112 *)calloc(1, sizeof *w);
    if (!w)
        return NULL;
    w->ev = CreateEventW(NULL, FALSE, FALSE, NULL);
    w->timer = CreateWaitableTimerExW(NULL, NULL, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
    if (!w->ev || !w->timer)
    {
        fprintf(stderr, "[iop] port 10112: no high-resolution timer here: the IOP's thread waits as before\n");
        ps2xIopWait10112Free(w);
        return NULL;
    }
    fprintf(stderr, "[iop] port 10112: the IOP's thread sleeps between its 1 ms steps instead of spinning (on)\n");
    return w;
}

void ps2xIopWait10112Wake(Ps2xIopWait10112 *w)
{
    if (w)
        SetEvent(w->ev);
}

void ps2xIopWait10112Wait(Ps2xIopWait10112 *w, unsigned us)
{
    LARGE_INTEGER due;
    HANDLE hs[2];
    if (!w)
        return;
    due.QuadPart = -(LONGLONG)us * 10; /* relative, 100 ns units */
    if (!SetWaitableTimer(w->timer, &due, 0, NULL, NULL, FALSE))
    {
        WaitForSingleObject(w->ev, 1);
        return;
    }
    hs[0] = w->ev;
    hs[1] = w->timer;
    WaitForMultipleObjects(2, hs, FALSE, 50); /* (50 ms: a safety net only) */
}

void ps2xIopWait10112Free(Ps2xIopWait10112 *w)
{
    if (!w)
        return;
    if (w->ev)
        CloseHandle(w->ev);
    if (w->timer)
        CloseHandle(w->timer);
    free(w);
}
#else
struct Ps2xIopWait10112
{
    int unused;
};
Ps2xIopWait10112 *ps2xIopWait10112Make(void)
{
    return NULL; /* (pthreads' timed wait doesn't round down: the old wait is fine) */
}
void ps2xIopWait10112Wake(Ps2xIopWait10112 *w)
{
    (void)w;
}
void ps2xIopWait10112Wait(Ps2xIopWait10112 *w, unsigned us)
{
    (void)w;
    (void)us;
}
void ps2xIopWait10112Free(Ps2xIopWait10112 *w)
{
    (void)w;
}
#endif
