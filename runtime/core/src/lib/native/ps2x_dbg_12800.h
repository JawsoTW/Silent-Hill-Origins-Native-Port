/* port 12800 (12-24: "We really do need an advanced debugger for our engine"): THE IN-GAME DEBUGGER, sho.exe's
 * side. The debugger itself (its windows, panels and keys) lives only in the debug tools (debug\sho_debug.dll,
 * src/debug_dll/sho_dbg_*.c); here are the few switches the game's own threads look at, so the DLL can freeze the
 * game, step it, slow it down, keep the controller away from the game while the debugger has it, and hear about the
 * game functions it asked for.
 *
 *   hold / steps / speed  the game thread's vsync (EeScheduler::processDueDeadlines) waits while held, lets `steps`
 *                         vsyncs through one by one, and paces vsyncs at `speed` (0.25 .. 4, 1 = normal)
 *   sound hold            the sound card gets silence and the sound chip doesn't move on (ps2xSndRender9500)
 *   eat input             every scePadRead gives the game a released controller (nothing pressed, sticks centred)
 *   wanted calls          a bit per game function (0x100000 .. 0x340000): the guest-call hook hands those calls to the
 *                         DLL (onGuestCall) with a0..t3 and f12
 *   call trail            the last 64 game calls (target, caller), kept only while asked for
 *
 * All of it is off (zero) unless the DLL turns it on, so without the debug tools nothing here ever changes the game.
 * PS2X_12800_OFF=1: the DLL can't turn any of it on. Plain C, C11 atomics (any thread). */
#ifndef PS2X_DBG_12800_H
#define PS2X_DBG_12800_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 1 when PS2X_12800_OFF=1 (asked once) */
int ps2xDbgOff12800(void);

/* the vsync gate (game thread, at each vblank start): 1 = wait now (held and no step left); a step left is used up */
int ps2xDbgVblankWait12800(void);
/* 1 while held (whether or not a step is going) */
int ps2xDbgHeld12800(void);
void ps2xDbgSetHold12800(int hold);
void ps2xDbgAddSteps12800(int vsyncs);
/* the vsync period's factor (1 = 16.667 ms): 1 / speed */
double ps2xDbgPeriodScale12800(void);
void ps2xDbgSetSpeed12800(double speed);
/* vsyncs let through by steps so far, and vsyncs held back (counted once per wait) */
uint64_t ps2xDbgStepsDone12800(void);

void ps2xDbgSetSoundHold12800(int hold);
int ps2xDbgSoundHeld12800(void);

void ps2xDbgSetEatInput12800(int eat);
/* the 32 bytes of a scePadRead turned into a released controller when the debugger has the input */
void ps2xDbgPadFilter12800(uint8_t *data);

/* the guest-call hook: 1 when the DLL wants calls to pc */
void ps2xDbgWantCall12800(uint32_t pc, int on);
void ps2xDbgWantNone12800(void);
int ps2xDbgCallsWanted12800(void); /* any at all (a quick test first) */
static inline int ps2xDbgCallWanted12800(uint32_t pc);

/* the call trail */
void ps2xDbgSetTrail12800(int on);
int ps2xDbgTrailOn12800(void);
void ps2xDbgTrailAdd12800(uint32_t target, uint32_t source);
/* the newest first, up to max; returns how many */
int ps2xDbgTrailGet12800(uint32_t *targets, uint32_t *sources, int max);

/* (the bits; inline so the hook is one load and a test) */
#define PS2X_DBG_CODE_LO 0x00100000u
#define PS2X_DBG_CODE_HI 0x00340000u
extern unsigned char g_ps2xDbgCallBits12800[(PS2X_DBG_CODE_HI - PS2X_DBG_CODE_LO) / 4u / 8u];
extern volatile int g_ps2xDbgCallsAny12800;
static inline int ps2xDbgCallWanted12800(uint32_t pc)
{
    if (pc < PS2X_DBG_CODE_LO || pc >= PS2X_DBG_CODE_HI)
        return 0;
    const uint32_t bit = (pc - PS2X_DBG_CODE_LO) >> 2;
    return (g_ps2xDbgCallBits12800[bit >> 3] >> (bit & 7u)) & 1;
}

#ifdef __cplusplus
}
#endif
#endif
