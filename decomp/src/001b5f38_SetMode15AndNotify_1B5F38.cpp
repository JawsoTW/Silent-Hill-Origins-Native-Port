// 0x1B5F38 SetMode15AndNotify_1B5F38(obj): SetMode15_1AF170(obj); when +0x2B0 is set, +0x2B8 = 0 and +0x2B4 = 1.
// Then each child at +0x2C8 / +0x2CC that is set gets its method at vtable +0xF8/+0xFC (this adjusted by the
// halfword at +0xF8) with 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B5F38, SetMode15AndNotify_1B5F38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AF170u);
    setReg(ctx, 2, 1); // v0 = 1 (its delay slot), what returns when no child is called
    if (g.ld32(obj + 0x2B0u) != 0)
    {
        g.st32(obj + 0x2B8u, 0);
        g.st32(obj + 0x2B4u, 1);
    }
    for (uint32_t at : {0x2C8u, 0x2CCu})
    {
        const uint32_t child = g.ld32(obj + at);
        setReg(ctx, 6, child);
        setReg(ctx, 5, 0);
        if (child == 0)
            continue;
        const uint32_t vt = g.ld32(child + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0xFCu),
             {child + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u))), 0u});
    }
    retVoid(ctx);
}
