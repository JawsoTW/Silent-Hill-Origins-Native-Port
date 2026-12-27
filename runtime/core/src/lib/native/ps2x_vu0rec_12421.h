/* port 12421 (test tool, off unless asked): records the game's VU0 program runs (inputs and results) to
 * logs/vu0_rec_12421.bin, so the VU0 programs can be rewritten as plain C and checked offline against what the game
 * really fed them (VU0 step 2 of the scratchpad / VU / GS removal). PS2X_12421_REC=N records the first N runs of each
 * program (image + start address); unset or 0 = nothing recorded. Plain C. */
#ifndef PS2X_VU0REC_12421_H
#define PS2X_VU0REC_12421_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Vu0RecState12421
{
    float vf[32][4];
    int32_t vi[16];
    float acc[4];
    float q, p, i;
    uint32_t r, mac, clip, status, itop;
} Vu0RecState12421;

/* 1 when this run of (image, entry) is to be recorded (counts it) */
int ps2xVu0RecWanted12421(int image, uint32_t entry);
/* one record: "V0R1", image, entry, data size, state in, data before, state out, data after */
void ps2xVu0RecWrite12421(const char *logsDir, int image, uint32_t entry, const Vu0RecState12421 *in,
                          const uint8_t *dataBefore, const Vu0RecState12421 *out, const uint8_t *dataAfter,
                          uint32_t dataSize);

#ifdef __cplusplus
}
#endif

#endif
