// 0x1A1898 ChooseSpawnPoint_1A1898(obj, from, unused, to, t0 = flag): picks one of the object's three 0x1C-byte
// entries at +0x12CC (entry +0x0 = enabled, +0x18 = times used) and returns its number in +0x1390 (-1 when none).
// The direction to - from is normalised on the stack (never used again). An entry is a candidate when enabled,
// unless it is entry 2 while +0x1330 and the flag are set, and none is while the global at 0x6B4238 has +0x1C, +0x18
// and +0x44 all set; candidates used twice or more are "worn". With +0x1398 set it cycles +0x139C to the next
// candidate (stopping when it comes round again). Otherwise a single candidate is taken; with more, a random one
// (0x316030 % count) among the unworn ones, or among all when every one is worn. The chosen entry's use count goes up;
// in the random pick the others are reset to 0.
// The function list runs this entry on into the next functions; only this first function is written here.
// a3 / t0 .. t3 keep the loop's pointers and constants
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A1898, ChooseSpawnPoint_1A1898, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 3);
    const uint64_t flag = reg64(ctx, 8);
    Frame f(ctx, 0xC0);
    {
        uint64_t q[12];
        std::memcpy(q, &ctx->r[16], 96);
        const uint32_t slots[6] = {0xB0u, 0xA0u, 0x90u, 0x80u, 0x70u, 0x60u}; // s0 .. s5
        for (uint32_t k = 0; k < 6; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x50u), reg64(ctx, 31));
    }
    g.st32(obj + 0x1390u, 0xFFFFFFFFu);
    const uint32_t dir = f.at(0x0u), enabled = f.at(0x10u), worn = f.at(0x20u), copy = f.at(0x30u);
    {
        const float dz = FPU_SUB_S(g.ldf(to + 8u), g.ldf(from + 8u));
        const float dx = FPU_SUB_S(g.ldf(to + 0u), g.ldf(from + 0u));
        const float dy = FPU_SUB_S(g.ldf(to + 4u), g.ldf(from + 4u));
        g.stf(enabled + 8u, dz);
        g.stf(enabled + 0u, dx);
        g.stf(enabled + 4u, dy);
        for (uint32_t k = 0; k < 12; k += 4)
            g.st32(dir + k, g.ld32(enabled + k));
        const float length = FPU_SQRT_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz)));
        if (setCC(ctx, FPU_C_LT_S(0.0f, length)))
        {
            const float inv = FPU_DIV_S(1.0f, length);
            g.stf(dir + 0u, FPU_MUL_S(dx, inv));
            g.stf(dir + 8u, FPU_MUL_S(dz, inv));
            g.stf(dir + 4u, FPU_MUL_S(dy, inv));
        }
    }
    call(rdram, ctx, runtime, 0x3124F4u, {enabled, 0, 0xCu});
    call(rdram, ctx, runtime, 0x3124F4u, {worn, 0, 0xCu});
    int32_t candidates = 0, wornCount = 0;
    for (uint32_t i = 0; i < 3; ++i)
    {
        const uint32_t entry = obj + 0x12CCu + i * 0x1Cu;
        for (uint32_t k = 0; k < 0x1Cu; k += 4)
            g.st32(copy + k, g.ld32(entry + k));
        if (g.ld32(copy + 0x0u) == 0)
            continue;
        if (i == 2 && g.ld32(obj + 0x1330u) != 0 && flag != 0)
            continue;
        if (g.ld32(0x6B4238u + 0x1Cu) != 0 && g.ld32(0x6B4238u + 0x18u) != 0 && g.ld32(0x6B4238u + 0x44u) != 0)
            continue;
        g.st32(enabled + i * 4u, 1);
        ++candidates;
        if (!(static_cast<int32_t>(g.ld32(copy + 0x18u)) < 2))
        {
            g.st32(worn + i * 4u, 1);
            ++wornCount;
        }
    }
    setReg(ctx, 7, enabled + 0xCu);
    setReg(ctx, 8, worn + 0xCu);
    setReg(ctx, 9, 1);
    setReg(ctx, 10, 0);
    setReg(ctx, 11, 0x6B0000u);
    auto bump = [&](uint32_t i)
    {
        const uint32_t used = obj + 0x12E4u + i * 0x1Cu;
        g.st32(used, g.ld32(used) + 1u);
    };
    if (g.ld32(obj + 0x1398u) != 0)
    {
        const uint32_t old = g.ld32(obj + 0x139Cu);
        uint32_t next;
        for (;;)
        {
            const uint32_t n = g.ld32(obj + 0x139Cu) + 1u;
            g.st32(obj + 0x139Cu, n);
            if (!(static_cast<int32_t>(n) < 3))
                g.st32(obj + 0x139Cu, 0);
            next = g.ld32(obj + 0x139Cu);
            if (next == old || g.ld32(enabled + next * 4u) != 0)
                break;
        }
        g.st32(obj + 0x1390u, next);
        bump(next);
        ret(ctx, g.ld32(obj + 0x1390u));
        return;
    }
    if (candidates == 1)
    {
        for (uint32_t i = 0; i < 3; ++i)
            if (g.ld32(enabled + i * 4u) != 0)
            {
                g.st32(obj + 0x1390u, i);
                bump(i);
            }
        ret(ctx, g.ld32(obj + 0x1390u));
        return;
    }
    if (candidates <= 0)
    {
        ret(ctx, g.ld32(obj + 0x1390u));
        return;
    }
    setReg(ctx, 4, worn); // a0 .. a2 as the branches leave them
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 3);
    if (!(wornCount < candidates))
        call(rdram, ctx, runtime, 0x3124F4u, {worn, 0, 0xCu}); // every candidate worn: choose among all
    int32_t left = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {})) % candidates;
    bool picked = false;
    for (uint32_t i = 0; i < 3; ++i)
    {
        const uint32_t used = obj + 0x12E4u + i * 0x1Cu;
        if (g.ld32(enabled + i * 4u) != 0 && g.ld32(worn + i * 4u) == 0 && !picked && left-- <= 0)
        {
            g.st32(obj + 0x1390u, i);
            picked = true;
            bump(i);
            continue;
        }
        g.st32(used, 0);
    }
    ret(ctx, g.ld32(obj + 0x1390u));
}
