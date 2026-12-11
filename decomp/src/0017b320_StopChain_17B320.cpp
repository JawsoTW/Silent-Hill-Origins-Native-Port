// 0x17B320 StopChain_17B320(obj): 0 while the fader is busy (HasNonZero10_6B4120 (0x1EF8E0)(), only asked when
// obj->+0x24 is 0); else walks the chain obj->+0xC (next at +0xB4): for each stops the sound handle at the word
// 0x6BF8A8 with it (func_1FF460 (0x1FF460)(&{handle, it}); not the "none" handle 0x701A70 or when handle->+0 is 0)
// and calls func_177CA0 (0x177CA0)(it); returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B320, StopChain_17B320, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    if (g.ld32(obj + 0x24) == 0)
    {
        call(rdram, ctx, runtime, 0x1EF8E0u);
        if (reg64(ctx, 2) != 0)
            return ret(ctx, 0);
    }
    for (uint32_t it = g.ld32(obj + 0xC); it != 0;)
    {
        const uint32_t handle = g.ld32(0x6BF8A8u);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), it);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
        const uint32_t next = g.ld32(it + 0xB4);
        call(rdram, ctx, runtime, 0x177CA0u, {it});
        it = next;
    }
    ret(ctx, 1);
}
