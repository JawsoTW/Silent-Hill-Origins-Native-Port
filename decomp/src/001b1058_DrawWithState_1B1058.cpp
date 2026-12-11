// 0x1B1058 DrawWithState_1B1058(obj, arg, f12 t): saves seven render states through the renderer table at 0x730FD8
// (+0x14 = get(state, &out), +0x10 = set(state, value)): 9, 2, 0xE, 6, 8, 0xC, 7; sets 9 = 2, 2 = 3, 0xE = 0, 6 = 0,
// 8 = 0, 0xC = 1, 7 = 2, 0xA = 5, 0xB = 6; then draws: the attached object *(+0x158), unless its kind +0x150 is
// 0x1B, by its method at vtable *(+0x258) +0x10 (this adjusted, arg); otherwise, when +0x228 is set,
// 0x1B2AC8(obj, f12 = t). Puts the seven saved states back.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B1058, DrawWithState_1B1058, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), argument = arg(ctx, 1);
    const float t = ctx->f[12];
    Frame f(ctx, 0x80);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x60u, 0x50u, 0x40u, 0x30u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x20u), reg64(ctx, 31));
        g.stf(f.at(0x70u), ctx->f[20]);
    }
    const uint32_t table = 0x730FD8u;
    auto set = [&](uint32_t state, uint32_t value) { call(rdram, ctx, runtime, g.ld32(table + 0x10u), {state, value}); };
    const uint32_t saved[7] = {9u, 2u, 0xEu, 6u, 8u, 0xCu, 7u};
    for (uint32_t k = 0; k < 7; ++k)
        call(rdram, ctx, runtime, g.ld32(table + 0x14u), {saved[k], f.at(k * 4u)});
    const uint32_t values[9][2] = {{9u, 2u}, {2u, 3u}, {0xEu, 0}, {6u, 0}, {8u, 0}, {0xCu, 1u}, {7u, 2u}, {0xAu, 5u}, {0xBu, 6u}};
    for (const auto &v : values)
        set(v[0], v[1]);
    const uint32_t child = g.ld32(obj + 0x158u);
    setReg(ctx, 6, child);
    bool drawn = false;
    if (child != 0)
    {
        setReg(ctx, 5, argument);
        if (g.ld32(obj + 0x150u) != 0x1Bu)
        {
            const uint32_t vtable = g.ld32(child + 0x258u);
            const int32_t adjust = static_cast<int16_t>(g.ld16(vtable + 0x10u));
            call(rdram, ctx, runtime, g.ld32(vtable + 0x14u), {child + static_cast<uint32_t>(adjust), argument, child});
            drawn = true;
        }
    }
    if (!drawn && g.ld32(obj + 0x228u) != 0)
    {
        ctx->f[12] = t;
        call(rdram, ctx, runtime, 0x1B2AC8u, {obj});
    }
    for (uint32_t k = 0; k < 7; ++k)
        set(saved[k], g.ld32(f.at(k * 4u)));
    retVoid(ctx);
}
