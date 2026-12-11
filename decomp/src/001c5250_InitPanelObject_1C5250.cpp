// 0x1C5250 InitPanelObject_1C5250(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x69EC50, sets
// +0x3B8 = 6 and +0x3E4 = 2, clears +0x3B4 .. +0x3E0, copies the 0x154-byte default block at 0x69EE30 to +0x260,
// looks up the five names under the keys listed at 0x3398C0 (0x206D58(name, 0)) into +0x284 + k*0x44 and the name
// under 0x69EC40 into +0x3D4, and creates its part 0x1B6D10(0x2023C0(0x1C, 2)) into +0x3B4. Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
// The copy leaves its end pointers in a3 / t0 and the last two doublewords in t1 / t2.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C5250, InitPanelObject_1C5250, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    Frame f(ctx, 0xF0);
    {
        uint64_t q[12];
        std::memcpy(q, &ctx->r[16], 96);
        for (uint32_t k = 0; k < 6; ++k)
        {
            g.st64(f.at(0xE0u - k * 0x10u), q[2 * k]);
            g.st64(f.at(0xE8u - k * 0x10u), q[2 * k + 1]);
        }
        g.st64(f.at(0x80u), reg64(ctx, 31));
    }
    call(rdram, ctx, runtime, 0x1AE5A0u, {obj, cfg});
    g.st32(obj + 0x258u, 0x69EC50u);
    g.st32(obj + 0x3B8u, 6);
    g.st32(obj + 0x3E4u, 2);
    g.st32(obj + 0x3B4u, 0);
    for (uint32_t off = 0x3BCu; off <= 0x3E0u; off += 4)
        g.st32(obj + off, 0);
    const uint32_t defaults = 0x69EE30u;
    for (uint32_t k = 0; k < 0x154u; k += 4)
        g.st32(obj + 0x260u + k, g.ld32(defaults + k));
    setReg(ctx, 7, obj + 0x3A0u);
    setReg(ctx, 8, defaults + 0x140u);
    setReg64(ctx, 9, g.ld64(defaults + 0x140u));
    setReg64(ctx, 10, g.ld64(defaults + 0x148u));
    const uint32_t name = f.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    for (uint32_t k = 0; k < 5; ++k)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
        call(rdram, ctx, runtime, 0x197CB0u, {cfg, g.ld32(0x3398C0u + k * 4u), name, 0x80u});
        if (static_cast<int8_t>(g.ld8(name)) != 0)
            g.st32(obj + 0x284u + k * 0x44u, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    }
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69EC40u, name, 0x80u});
    if (static_cast<int8_t>(g.ld8(name)) != 0)
        g.st32(obj + 0x3D4u, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    g.st32(obj + 0x3B4u, call(rdram, ctx, runtime, 0x1B6D10u, {call(rdram, ctx, runtime, 0x2023C0u, {0x1Cu, 2})}));
    ret(ctx, obj);
}
