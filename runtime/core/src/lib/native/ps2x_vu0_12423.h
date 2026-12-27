/* port 12423: the VU0 programs the game really runs (run 086: collision box test 0xDF0, four-point transform 0xE68,
 * and the row programs 0x128 / 0x138 / 0x520) written as plain C on a plain register struct, instead of the
 * instruction-by-instruction C++ translation of port 4839 (VU0 step 2 of the scratchpad / VU / GS removal).
 * Same answers bit for bit: each lane is worked out as the VU does it in 4839's core (operands with denormals as 0
 * and infinities as the largest float, rounding toward zero, an exact check for zero / overflow / underflow), and the
 * MAC and status flags land as late as they do there. PS2X_12423_OFF=1: 4839's C++ runs them, as before. */
#ifndef PS2X_VU0_12423_H
#define PS2X_VU0_12423_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Vu0Regs12423
{
    float vf[32][4];
    int32_t vi[16];
    float acc[4];
    float q, p, i;
    uint32_t r, pc, mac, clip, status;
} Vu0Regs12423;

/* which plain C program starts at entry of code image (4839's: 0 collision, 1 collision + rows, 2 contact);
 * 0 when none (4839's C++ or the interpreter runs it) */
typedef void (*Vu0Program12423)(Vu0Regs12423 *regs, uint8_t *data);
Vu0Program12423 ps2xVu0FindProgram12423(int image, uint32_t entry);
/* its readable name, for the log */
const char *ps2xVu0ProgramName12423(int image, uint32_t entry);
/* runs it with the rounding the VU uses (toward zero), putting the caller's rounding back after */
void ps2xVu0RunProgram12423(Vu0Program12423 program, Vu0Regs12423 *regs, uint8_t *data);
int ps2xVu0Plain12423On(void);

#ifdef __cplusplus
}
#endif

#endif
