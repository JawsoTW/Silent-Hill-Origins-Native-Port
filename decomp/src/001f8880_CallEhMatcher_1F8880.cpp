// 0x1F8880 CallEhMatcher_1F8880(type): the current exception (the word at 0x1F8510()+0): when its matcher (+0) is
// set, returns matcher(exception, type, 0) != 0; otherwise 0. 0x20-byte frame: s0 +0, ra +0x10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F8880, CallEhMatcher_1F8880, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    g.st64(sp + 0x0u, reg64(ctx, 16));
    g.st64(sp + 0x10u, reg64(ctx, 31));
    setReg64(ctx, 16, reg64(ctx, 4));
    const uint32_t globals = call(rdram, ctx, runtime, 0x1F8510u);
    const uint32_t exc = g.ld32(globals);
    setReg(ctx, 4, exc);
    const uint32_t matcher = g.ld32(exc);
    setReg(ctx, 2, matcher);
    setReg64(ctx, 5, reg64(ctx, 16));
    uint32_t result = 0;
    if (matcher != 0)
    {
        setReg(ctx, 6, 0u);
        call(rdram, ctx, runtime, matcher);
        result = reg64(ctx, 2) != 0 ? 1u : 0u; // sltu v0, zero, v0 (the whole register)
    }
    setReg64(ctx, 31, g.ld64(sp + 0x10u));
    setReg64(ctx, 16, g.ld64(sp + 0x0u));
    ret(ctx, result);
}
