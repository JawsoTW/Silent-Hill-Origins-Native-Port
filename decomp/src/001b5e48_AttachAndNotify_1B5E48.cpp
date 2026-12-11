// 0x1B5E48 AttachAndNotify_1B5E48(obj, other): Attach_1AF120(obj, other); when +0x2B0 and +0x2B4 are both set,
// +0x2B4 is cleared. Then each child at +0x2C8 / +0x2CC that is set gets its method at vtable +0xF8/+0xFC (this
// adjusted by the halfword at +0xF8) with 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B5E48, AttachAndNotify_1B5E48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AF120u);
    const uint32_t active = g.ld32(obj + 0x2B0u);
    const uint32_t pending = active != 0 ? g.ld32(obj + 0x2B4u) : 0;
    if (pending != 0)
        g.st32(obj + 0x2B4u, 0);
    setReg(ctx, 2, pending); // v0: the last word tested, what returns when no child is called
    for (uint32_t at : {0x2C8u, 0x2CCu})
    {
        const uint32_t child = g.ld32(obj + at);
        setReg(ctx, 6, child); // a2: the child, as the game holds it
        setReg(ctx, 5, 1);
        if (child == 0)
            continue;
        const uint32_t vt = g.ld32(child + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0xFCu),
             {child + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u))), 1u});
    }
    retVoid(ctx);
}
