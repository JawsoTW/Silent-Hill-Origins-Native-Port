/* port 11403 (autotest run 017, PSP Vulkan, 12-23): 11402 logged no item without a part model, yet the item's part
   was 0 (11401: clump 0x0). So RpClumpClone 0x255658 of the definition's part model (def +0x64, via
   CallIfField64_18C978) failed and gave NULL: it does when the new clump can't be made, when the frame hierarchy
   (+4) can't be copied, or when an atomic can't be (AddWorldChild254520: no clone, or the atomic has no frame at +4).
   LOG ONLY: each RpClumpClone that gives NULL logs the clump it was asked to copy (its frame, and each atomic with
   its frame and geometry), where it was called from, and the item SetupItem_191B50 was setting up then. Plain C
   walk (no game calls); the hook is in ps2_runtime.cpp. PS2X_11403_OFF=1: no log. */
#ifndef PS2X_CLONEFAIL_11403_H
#define PS2X_CLONEFAIL_11403_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef uint32_t (*Ps2xLd32Fn11403)(const uint8_t *rdram, uint32_t addr);
/* 1 unless PS2X_11403_OFF=1 */
int ps2xCloneFail11403On(void);
/* writes "frame 0x.. ; atomics: 0x..(frame 0x.. geometry 0x..) ..." for clump into out (at most 16 atomics) */
void ps2xCloneDescribe11403(const uint8_t *rdram, Ps2xLd32Fn11403 ld32, uint32_t clump, char *out, size_t outSize);
#ifdef __cplusplus
}
#endif
#endif
