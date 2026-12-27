/* port 10112: the IOP's thread waits for its next 1 ms step without spinning. Its wait (a condition variable's
   wait_for of 1 ms) rounded the time left down to whole milliseconds on Windows, so it asked to sleep 0 ms and went
   round again until the millisecond was over: ~1,000 tiny runs a second, but one CPU core 60-98 % busy doing nothing
   (Ally run 311: 45-242 ms of IOP work in 30 s). Here it sleeps on a high-resolution timer or until woken. Same steps,
   same timing. Windows only (elsewhere, and if the timer can't be made, the old wait). PS2X_10112_OFF=1: as before */
#ifndef PS2X_IOPWAIT_10112_H
#define PS2X_IOPWAIT_10112_H
#ifdef __cplusplus
extern "C" {
#endif

typedef struct Ps2xIopWait10112 Ps2xIopWait10112;

/* NULL when off (PS2X_10112_OFF=1), not Windows, or no high-resolution timer */
Ps2xIopWait10112 *ps2xIopWait10112Make(void);
void ps2xIopWait10112Wake(Ps2xIopWait10112 *w);
/* until woken or about us microseconds have passed */
void ps2xIopWait10112Wait(Ps2xIopWait10112 *w, unsigned us);
void ps2xIopWait10112Free(Ps2xIopWait10112 *w);

#ifdef __cplusplus
}
#endif
#endif
