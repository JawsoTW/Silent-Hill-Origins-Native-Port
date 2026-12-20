/* ps2x_stall_8153.h (sho patch 8153, plain C): a long stall in the window never moves the game's time on.
 *
 * 12-11: 8151's shader built during play for 8.9 s at the start of the burning-house cutscene, and the cutscene
 * skipped part of itself: the game's clock (ps2x_clock, its vsyncs and the time between them), the IOP's own thread
 * (8121, the sound engine and the cutscene's sound stream) and the kernel's waits all follow the host time, which
 * ran on while the window was stuck. His rule: rather a stutter than a wrong or missing frame.
 *
 * Now the window marks where it draws (librw's scene passes and host draws). When one drawing stretch runs past
 * the limit (100 ms; PS2X_8153_MS=n, 20..5000), the host time the game sees stops at that point until the drawing
 * ends, and the stuck time is taken out for good: the game, its sound and its cutscenes pause with the picture and
 * carry on from the same moment, as if the PC had been fast. Short drawing never changes anything.
 * PS2X_8153_OFF=1: the host time runs on as before.
 *
 * Plain C (12-11 4:42 PM CT: new code in C). The raw time comes from ps2x_clock (its platform source).
 */
#ifndef PS2X_STALL_8153_H
#define PS2X_STALL_8153_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* 1 when on (reads PS2X_8153_OFF / PS2X_8153_MS once) */
int ps2x_stall8153_on(void);
/* the host time the game sees, from the platform's raw time (ps2x_clock's hostNs() calls this) */
uint64_t ps2x_stall8153_adjust(uint64_t rawNs);
/* the window starts / ends a drawing stretch (nested calls count once); rawNs = ps2x_clock's raw time */
void ps2x_stall8153_draw_begin(uint64_t rawNs);
void ps2x_stall8153_draw_end(uint64_t rawNs);
/* all time taken out so far, in ns (logs) */
uint64_t ps2x_stall8153_paused_ns(void);

#ifdef __cplusplus
}
#endif
#endif
