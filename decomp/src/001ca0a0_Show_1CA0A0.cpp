// 0x1CA0A0 Show_1CA0A0(obj, mode): +0x3C4 = mode; mode 0 shows the items at +0x290 and +0x294 (method 0xFC with 1,
// vtable at +0x258); mode 1 hides those and the ones at +0x298 and +0x29C (with 0) and runs 0x1CAAC0(obj, 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CA0A0, Show_1CA0A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t mode = reg64(ctx, 5);
    g.st32(obj + 0x3C4u, arg(ctx, 1));
    auto show = [&](uint32_t off, uint32_t on)
    {
        const uint32_t item = g.ld32(obj + off);
        const uint32_t vt = g.ld32(item + 0x258u);
        const uint32_t fn = g.ld32(vt + 0xFCu);
        setReg(ctx, 6, item);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn,
             {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u)))), on});
    };
    if (mode == 0)
    {
        show(0x290u, 1);
        show(0x294u, 1);
    }
    else
    {
        setReg(ctx, 2, 1);
        if (mode == 1)
        {
            for (uint32_t off : {0x290u, 0x294u, 0x298u, 0x29Cu})
                show(off, 0);
            call(rdram, ctx, runtime, 0x1CAAC0u, {obj, 0});
        }
    }
    retVoid(ctx);
}
