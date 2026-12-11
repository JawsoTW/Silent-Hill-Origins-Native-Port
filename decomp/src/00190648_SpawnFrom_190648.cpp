// 0x190648 SpawnFrom_190648(owner, a, b, src, c): obj = func_18D858 (0x18D858)(owner, owner + 0x4C, a, b, 1, c);
// when made it copies from src: +0x50 = src->+0x44, +0x54 = src->+0x48, the float +0x5C = src->+0x98, +0x60 =
// src->+0x94 (and +0x64 too when that is 999999); then func_1913D0 (0x1913D0)(owner); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x190648, SpawnFrom_190648, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t owner = reg64(ctx, 4), a = reg64(ctx, 5), b = reg64(ctx, 6), c = reg64(ctx, 8);
    const uint32_t src = arg(ctx, 3);
    setReg(ctx, 5, static_cast<uint32_t>(owner) + 0x4C);
    setReg64(ctx, 6, a);
    setReg64(ctx, 7, b);
    setReg(ctx, 8, 1);
    setReg64(ctx, 9, c);
    call(rdram, ctx, runtime, 0x18D858u);
    const uint64_t objWhole = reg64(ctx, 2);
    if (objWhole != 0)
    {
        const uint32_t obj = static_cast<uint32_t>(objWhole);
        g.st32(obj + 0x50, g.ld32(src + 0x44));
        g.st32(obj + 0x54, g.ld32(src + 0x48));
        g.stf(obj + 0x5C, g.ldf(src + 0x98));
        const uint32_t limit = g.ld32(src + 0x94);
        setReg(ctx, 7, limit);
        g.st32(obj + 0x60, limit);
        if (limit == 999999u)
            g.st32(obj + 0x64, limit);
    }
    setReg64(ctx, 4, owner);
    call(rdram, ctx, runtime, 0x1913D0u);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
