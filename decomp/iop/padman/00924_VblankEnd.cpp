// padman 0x0924 VblankEnd(): the vblank-end handler (v = the vblank block): counts the vblank and wakes the main thread (bit 1)
// unless it is still busy with the last one; after 300 vblanks without it catching up it prints "VBLANK OVERLAP"
// (when debugging) and starts counting again. In mode 1, once neither vblank thread is alive, sets bit 8. Returns 1.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x0924, VblankEnd)
{
    frame(c, 0x18);
    const uint32_t v = arg(c, 0);
    st32(c, mod(c, g_vblankBusy), 0);
    st32(c, mod(c, g_frame), ld32(c, mod(c, g_frame)) + 1);
    const uint32_t behind = ld32(c, mod(c, g_overlap)) + 1;
    st32(c, mod(c, g_overlap), behind);
    if (ld32(c, v + 0x8) != 0)
    {
        if (ld32(c, v + 0xC) == 0)
        {
            st32(c, v + 0xC, 1);
            call(c, mod(c, stub::iSetEventFlag), ld32(c, v + 0x4), 1);
        }
        else if (behind >= 300)
        {
            if (ld32(c, mod(c, g_debug)) != 0)
                call(c, mod(c, stub::Kprintf), mod(c, 0x0809C)); // "padman: *** VBLANK OVERLAP ***\n"
            st32(c, mod(c, g_overlap), 0);
        }
    }
    if (ld32(c, v + 0x0) == 1 && call(c, mod(c, fn::VblankThreadsAlive), v) == 0)
        call(c, mod(c, stub::iSetEventFlag), ld32(c, v + 0x4), 8);
    ret(c, 1);
}
