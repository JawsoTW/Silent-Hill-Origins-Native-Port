// 0x1DBA48 ForEachItem276498_30(owner, t in f12): set = 0x1DCC38(owner, ...); if it is set, for each of its count
// (+0x0) slots i, the item at index i of the list chosen by its current index (+0x30) in the table at set+0xC is passed
// to 0x276498(item, t) when it is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DBA48, ForEachItem276498_30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float t = ctx->f[12];
    call(rdram, ctx, runtime, 0x1DCC38u);
    const uint64_t set64 = reg64(ctx, 2);
    const uint32_t set = static_cast<uint32_t>(set64);
    if (set64 == 0)
    {
        retVoid(ctx);
        return;
    }
    const int32_t count = static_cast<int32_t>(g.ld32(set + 0x0u));
    if (count <= 0)
    {
        setReg64(ctx, 2, set64);
        retVoid(ctx);
        return;
    }
    // the list index and the list can be anything: read as lw does, wrapping at the end of the 32 MB of RAM
    const auto lw = [&](uint32_t a) {
        if (PS2Runtime::isSpecialAddress(a))
            return g.ld32(a);
        uint32_t v = 0;
        for (uint32_t b = 0; b < 4u; ++b)
            v |= static_cast<uint32_t>(g.ld8((ps2xRamOff9711(a)) + b)) << (8u * b);
        return v;
    };
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t list = lw(set + 0xCu + (g.ld32(set + 0x30u) << 2));
        setReg(ctx, 3, list);
        const uint32_t item = lw(list + (static_cast<uint32_t>(i) << 2));
        setReg(ctx, 4, item);
        if (item == 0)
            continue;
        ctx->f[12] = t;
        call(rdram, ctx, runtime, 0x276498u);
    }
    setReg(ctx, 2, 0);
    retVoid(ctx);
}
