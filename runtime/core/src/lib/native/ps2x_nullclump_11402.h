/* port 11402 (autotest run 016, PSP Vulkan, 12-23: 11401's log line): Level Select DARK STREETS in PSP mode froze in
   its first frame because a pickup was set up with NO model: SetupItem_191B50 takes the item's part as
   RpClumpClone(def +0x64) (CallIfField64_18C978, which gives 0 when def +0x64 is 0) and hands it to
   RpWorldAddClump 0x25E578 (through 0x17BA40) without checking it. With clump 0 RenderWare walks the "lists" at
   addresses 0x8 / 0x10 / 0x18 of RAM (11401 logged clump 0x0, lights +0x10 0xBEC80DEA, cameras +0x18 0x3F6BA635:
   float data, not lists) and never comes out (11401 skipped the lights, the camera walk then looped).
   LOG ONLY: SetupItem_191B50 on an item whose definition has no part model (def +0x64 = 0) logs the item's names
   (item +0xC0, def +0x50 / +0x54), kind and model words, so the missing PSP model can be found and supplied.
   Undoes 11401 (its light-list skip only moved the hang to the camera list). PS2X_11402_OFF=1: no log. Plain C helpers; the hooks are in ps2_runtime.cpp. */
#ifndef PS2X_NULLCLUMP_11402_H
#define PS2X_NULLCLUMP_11402_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* 1 unless PS2X_11402_OFF=1 */
int ps2xNullClump11402On(void);
/* copies the guest string at addr (offset into rdram already worked out, ramBytes after it) into out, printable
   characters only; "-" when there is none */
void ps2xGuestName11402(const uint8_t *str, size_t room, char *out, size_t outSize);
#ifdef __cplusplus
}
#endif
#endif
