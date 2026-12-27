/* port 12900 (12-24: "start on the rest as well" - Tracy pass, then mimalloc and caches by its numbers, then
   the job system): a built-in sampling profiler that names where each thread's CPU time goes, in sho_run.log, with
   no Tracy viewer and nothing to press. Measuring only; changes nothing the game does. Plain C.

   - Each named thread of the program (window, game, job workers, model helper, IOP, sound, driver threads...) is
     sampled every 2 ms of ITS OWN CPU time (a per-thread CPU-time timer), so a waiting thread costs nothing and is
     never woken. Each sample keeps the function it was in and up to 24 callers.
   - Every 30 s, for the busiest threads: "[prof] port 12900" lines with the top functions by their own time ("self")
     and by time spent in them or anything they called ("in stack"), the share in each library (GPU driver, libc),
     and the share in memory allocation (malloc / free / new / delete: the number that decides mimalloc) and in locks.
   - A game frame that takes over 100 ms (a hitch or a room-load stall) gets its own line: the game thread's top
     functions inside that one frame.
   - Names come from the game's own symbol table (Linux builds keep it), so nothing has to be looked up by hand.
   Linux only for now (Windows prints one line and does nothing). PS2X_12900_OFF=1: off (no timers, no signals). */
#ifndef PS2X_PROF_12900_H
#define PS2X_PROF_12900_H
#ifdef __cplusplus
extern "C" {
#endif

/* starts the profiler once (any thread, any number of calls) */
void ps2xProf12900Start(void);
/* once a game frame, on the game thread (marks the frame so hitches can be named) */
void ps2xProf12900GameFrame(void);

#ifdef __cplusplus
}
#endif
#endif
