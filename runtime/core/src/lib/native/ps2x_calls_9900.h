/* port 9900: one list of the game functions the PC watches (plain C).
 *
 * dispatchGuestBranch (ps2_runtime.cpp) checks every call against about 120 game addresses: PC fixes, logs, librw
 * notes, menu and font hooks. Every other call pays for those checks too. This list says, for one call, whether any
 * of them could fire: the target is a watched address, or the caller holds a call site a PC fix looks for. Port
 * 9901 sends only those calls down the full path; all others go straight to the function.
 *
 * Adding a new "targetPc == 0x..." check to dispatchGuestBranch? Put the address in kHooked9900 too (or the caller
 * in kCallers9900 for a "sourcePc ==" check), then run tools\check_calls_9900.py: it lists anything missing.
 *
 * PS2X_9901_SLOW=addr,addr,...: more targets kept on the full path (a safety valve, no rebuild needed). */
#ifndef PS2X_CALLS_9900_H
#define PS2X_CALLS_9900_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* the code the bitmaps cover (the game's functions are 0x100000-0x329F34); anything outside is always "watched" */
#define PS2X_CALLS_LO_9900 0x00100000u
#define PS2X_CALLS_HI_9900 0x00400000u

/* one bit per 4-byte word: set = a call there (target) / from there (caller) takes the full path */
extern uint8_t g_ps2xCallsTarget9900[(PS2X_CALLS_HI_9900 - PS2X_CALLS_LO_9900) / 32u];
extern uint8_t g_ps2xCallsCaller9900[(PS2X_CALLS_HI_9900 - PS2X_CALLS_LO_9900) / 32u];

/* fills the bitmaps once (call before the first ps2xCallWatched9900); returns how many targets were marked */
int ps2xCalls9900Init(void);
/* after ps2xCalls9900Init: 0 = watched targets from the list, 1 = from PS2X_9901_SLOW, 2 = callers, 3 = ranges */
int ps2xCalls9900Count(int which);

static inline int ps2xCallBit9900(const uint8_t *bits, uint32_t addr)
{
    const uint32_t word = (addr - PS2X_CALLS_LO_9900) >> 2;
    return (bits[word >> 3] >> (word & 7u)) & 1u;
}

/* 1 when a call from `from` (the calling function's entry) to `target` must take the full path */
static inline int ps2xCallWatched9900(uint32_t target, uint32_t from)
{
    if (target < PS2X_CALLS_LO_9900 || target >= PS2X_CALLS_HI_9900 || (target & 3u) != 0u)
        return 1;
    if (ps2xCallBit9900(g_ps2xCallsTarget9900, target))
        return 1;
    return from >= PS2X_CALLS_LO_9900 && from < PS2X_CALLS_HI_9900 && ps2xCallBit9900(g_ps2xCallsCaller9900, from);
}

#ifdef __cplusplus
}
#endif

#endif /* PS2X_CALLS_9900_H */
