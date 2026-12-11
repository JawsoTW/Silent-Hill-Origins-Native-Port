// 0x1DC6E8 DrawAllEffects_1DC6E8(update): saves render states 8, 0xA, 0xB and 0x14 (renderer 0x730FD8 +0x14: get)
// and turns state 8 off (+0x10: set), runs 0x1DD078(), and 0x1DCAB8() when update and *0x33E644 are set, draws
// every effect of the list *0x33E668 with 0x1DC588(effect) (next at the effect + *0x33E664 + 0x20), then restores
// the states (8 as 0 or 1), sets 0xA = 5 and 0xB = 6 and empties the list. The function list runs this entry on
// into the next functions; only this first function is written here.
// ra comes back from its stack slot, which the state 0x14 read at sp +0xC can reach
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DC6E8, DrawAllEffects_1DC6E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t update = arg(ctx, 0);
    Frame f(ctx, 0x60);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const uint32_t table = 0x730FD8u;
    auto get = [&](uint32_t state, uint32_t out) { call(rdram, ctx, runtime, g.ld32(table + 0x14u), {state, out}); };
    auto set = [&](uint32_t state, uint32_t value) { call(rdram, ctx, runtime, g.ld32(table + 0x10u), {state, value}); };
    get(8u, f.at(0));
    get(0xAu, f.at(4u));
    get(0xBu, f.at(8u));
    get(0x14u, f.at(0xCu));
    set(8u, 0);
    call(rdram, ctx, runtime, 0x1DD078u, {});
    if (g.ld32(0x33E644u) != 0 && update != 0)
        call(rdram, ctx, runtime, 0x1DCAB8u, {});
    for (uint32_t e = g.ld32(0x33E668u); e != 0; e = g.ld32(e + g.ld32(0x33E664u) + 0x20u))
        call(rdram, ctx, runtime, 0x1DC588u, {e});
    set(8u, g.ld32(f.at(0)) != 0 ? 1u : 0u);
    set(0xAu, g.ld32(f.at(4u)));
    set(0xBu, g.ld32(f.at(8u)));
    set(0x14u, g.ld32(f.at(0xCu)));
    set(0xAu, 5u);
    set(0xBu, 6u);
    g.st32(0x33E668u, 0);
    setReg64(ctx, 31, g.ld64(f.at(0x10u)));
    retVoid(ctx);
}
