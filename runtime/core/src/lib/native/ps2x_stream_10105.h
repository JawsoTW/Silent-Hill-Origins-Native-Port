/* port 10105 (12-18: the burning-house arrival's wide shot still ~400 fps against ~750; 10102's log showed the
   time is in the draws themselves, ~10-12 us each for the fire / smoke / ash and the 2D, 8156: "vertices + draw" 7.5 us
   of a 10 us host draw): every draw whose vertices aren't kept on the GPU went through librw's im3DTransform, which
   throws away and remakes its whole 10,000-vertex buffer (~360 KB) on EVERY draw before copying the few hundred
   vertices in. Now such a draw's vertices go into the next buffer of a ring of small GPU buffers, sized to what it
   holds, and librw draws from it exactly as from a 6000 kept buffer (same vertices, same program, same draw), so the
   picture is the same. Plain C (the ring and the switch; the GL calls stay with the caller).
   PS2X_10105_OFF=1: librw's own upload, as before */
#ifndef PS2X_STREAM_10105_H
#define PS2X_STREAM_10105_H
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
enum
{
    kPs2xStream10105Ring = 256 /* buffers in the ring (a picture draws a few hundred such lists at most) */
};
/* 1 unless PS2X_10105_OFF=1 (one log line the first time) */
int ps2xStream10105On(void);
/* the ring slot for the next draw (0 .. kPs2xStream10105Ring - 1); *bytesWas: what that slot's buffer holds now
   (0 = not made yet); the caller makes / fills it and tells the new size with ps2xStream10105Filled */
int ps2xStream10105Next(size_t *bytesWas);
void ps2xStream10105Filled(int slot, size_t bytes);
/* every 30 s a line: draws sent this way, bytes, buffers made */
void ps2xStream10105Log(long long nowMs);
#ifdef __cplusplus
}
#endif
#endif
