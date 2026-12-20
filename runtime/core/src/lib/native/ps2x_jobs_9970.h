/* port 9970 (12-17, this week's speed work: "the job system"): a small set of worker threads that share out
   a list of independent jobs, so one thread (the window's drawing thread) isn't doing all of the work alone.
   Each worker has its own arena (8700) for scratch memory: no malloc and no lock while a job runs.

     static void poseOne(void *arg, int index) { ... job number `index` of the list in arg ... }
     ps2xJobsRun9970(poseOne, &list, count);   runs poseOne(arg, 0..count-1), the caller helps, returns when all done

   - The calling thread works too, so nothing waits idle. Jobs must not depend on each other's order; a job writes
     only its own results, so the result is the same as running them one after another.
   - One list at a time: if another thread is already running a list, this one simply runs on its own thread.
   - ps2xJobsArena9970(): the current thread's own arena (a worker's, or one made for the calling thread). Take a
     mark before using it and go back to it after (ShoArenaScope in C++).
   - Workers: logical cores - 2 (the game thread and the window thread keep theirs), 1 to 7.
     PS2X_9970_WORKERS=N sets the number. PS2X_9970_OFF=1: no workers, every list runs on the caller as before.
   Plain C (C99 + C11 atomics); Windows threads on Windows, pthreads elsewhere. */
#ifndef PS2X_JOBS_9970_H
#define PS2X_JOBS_9970_H
#include "sho_arena.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef void (*Ps2xJobFn9970)(void *arg, int index);

/* 1 when workers run (not PS2X_9970_OFF, more than one core); starts them the first time it's asked */
int ps2xJobsOn9970(void);
/* threads a list is shared over: the workers + the caller (1 when off) */
int ps2xJobsThreads9970(void);
/* runs fn(arg, i) for i = 0..count-1 and returns when every one has finished */
void ps2xJobsRun9970(Ps2xJobFn9970 fn, void *arg, int count);
/* the current thread's scratch arena (256 KB, made on first use); never null */
ShoArena *ps2xJobsArena9970(void);
/* the log line, every 30 s (nowNs: any steady clock in ns; call from one thread, e.g. once a window frame) */
void ps2xJobsLog9970(long long nowNs);

#ifdef __cplusplus
}
#endif
#endif
