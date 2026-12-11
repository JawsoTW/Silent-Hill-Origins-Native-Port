// 0x178C58 CallWithPlayerContext_178C58(who, a, b, c, d): marks the object at the word 0x33870C as busy with who
// (its +8 = who) while func_1FDFC0 (0x1FDFC0)(a, b, 0, who, 0x178C30, &{who, c, d}) runs, clears it, then
// func_178CE0 (0x178CE0)(who, the result)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x178C58, CallWithPlayerContext_178C58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t who = reg64(ctx, 4), a = reg64(ctx, 5), b = reg64(ctx, 6);
    const uint32_t c = arg(ctx, 3), d = arg(ctx, 4);
    const uint64_t dWhole = reg64(ctx, 8);
    const Frame frame(ctx, 0x40);
    g.st32(g.ld32(0x33870Cu) + 8, static_cast<uint32_t>(who));
    g.st32(frame.at(4), c);
    g.st32(frame.at(0), static_cast<uint32_t>(who));
    g.st32(frame.at(8), d);
    setReg64(ctx, 4, a);
    setReg64(ctx, 5, b);
    setReg(ctx, 6, 0);
    setReg64(ctx, 7, who);
    setReg(ctx, 8, 0x178C30u);
    setReg(ctx, 9, frame.at(0));
    setReg64(ctx, 10, dWhole);
    call(rdram, ctx, runtime, 0x1FDFC0u);
    const uint64_t result = reg64(ctx, 2);
    g.st32(g.ld32(0x33870Cu) + 8, 0);
    setReg64(ctx, 4, who);
    setReg64(ctx, 5, result);
    call(rdram, ctx, runtime, 0x178CE0u);
    retVoid(ctx);
}
