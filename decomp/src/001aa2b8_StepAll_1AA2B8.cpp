// 0x1AA2B8 StepAll_1AA2B8(obj): the n items at obj (n at +0xC8) each get method 0x2C (vtable at +0x50) with the step
// 100 / n (at least 1), when the item is set and its +0x28 is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AA2B8, StepAll_1AA2B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld32(obj + 0xC8u);
    setReg(ctx, 2, 0x64);
    if (n == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t step = 100u / n != 0 ? 100u / n : 1u;
    for (uint32_t i = 0; i < n; ++i)
    {
        const uint32_t item = g.ld32(obj + i * 4u);
        setReg(ctx, 6, item);
        if (item == 0)
            continue;
        setReg(ctx, 2, g.ld32(item + 0x28u));
        setReg(ctx, 5, step);
        if (g.ld32(item + 0x28u) == 0)
            continue;
        const uint32_t vt = g.ld32(item + 0x50u);
        const uint32_t fn = g.ld32(vt + 0x2Cu);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn,
             {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x28u)))), step});
    }
    setReg(ctx, 2, 0);
    retVoid(ctx);
}
