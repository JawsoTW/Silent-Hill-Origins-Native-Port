// 0x24E658 CallEachHandler(owner, a, b): walks the handler list at owner +0x10 (next at +0x30) and calls each
// handler's function (+0x28) with (a, b, handler +0, handler +4). Returns owner.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24E658, CallEachHandler, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50);
    const uint64_t owner = reg64(ctx, 4), a = reg64(ctx, 5), b = reg64(ctx, 6);
    for (uint32_t h = g.ld32(static_cast<uint32_t>(owner) + 0x10); h != 0; h = g.ld32(h + 0x30))
    {
        const uint32_t fn = g.ld32(h + 0x28);
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        setReg(ctx, 6, g.ld32(h));
        setReg(ctx, 7, g.ld32(h + 4));
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn);
    }
    setReg64(ctx, 2, owner);
    ctx->pc = reg(ctx, 31);
}
