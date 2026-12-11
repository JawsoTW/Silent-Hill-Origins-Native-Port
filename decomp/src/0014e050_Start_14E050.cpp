// 0x14E050 Start_14E050(obj): starts the effect: +0xD4 = 1, +0x14 = +0xE8 = 0, the position +0x7C is kept in
// +0x88. With +0xA8 the player (func_1D8030 (0x1D8030) +0x14, kept in +0xB8) gives a range (method 0x2B0 of its
// vtable
// +0x34); the time +0xAC is a random point in it (func_281D28 (0x281D28) / 2^31, unsigned) times +0xEC. With +0xA0,
// and
// neither +0xB8 nor +0x10, func_14F150 (0x14F150)(obj, 500). With neither +0xA0 nor +0x9C and a world (0x33870C +0xC,
// func_178E58 (0x178E58)), the segment from +0x7C along the direction +0x24 by +0x1C * +0x130 is tested
// (func_218558 (0x218558)); +0x20 is the distance to the hit (Vec3Length_24EAA0 (0x24EAA0)) / +0x130, or 9999 with no
// hit. Then func_10F1F0 (0x10F1F0)(obj + 8, +0xB4, obj + 0x7C) when +0xB4 is set.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x14E050, Start_14E050, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t hit = frame.at(0), end = frame.at(0x30), delta = frame.at(0x40), range = frame.at(0x50);
    g.st32(obj + 0xD4, 1);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0xE8, 0);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0x88 + i, g.ld32(obj + 0x7C + i));
    if (g.ld32(obj + 0xA8) != 0)
    {
        const uint32_t player = g.ld32(call(rdram, ctx, runtime, 0x1D8030u) + 0x14);
        g.st32(obj + 0xB8, player);
        const uint32_t vtable = g.ld32(player + 0x34);
        const int32_t offset = static_cast<int16_t>(g.ld16(vtable + 0x2B0));
        const uint32_t method = g.ld32(vtable + 0x2B4);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, static_cast<uint32_t>(offset));
        setReg(ctx, 7, method);
        call(rdram, ctx, runtime, method, {player + offset, range, range + 4});
        const float lo = g.ldf(range), hi = g.ldf(range + 4);
        ctx->f[1] = lo;
        ctx->f[0] = hi;
        if (setCC(ctx, FPU_C_EQ_S(lo, hi)))
        {
            ctx->f[0] = FPU_MUL_S(lo, g.ldf(obj + 0xEC));
        }
        else
        {
            const uint32_t r = call(rdram, ctx, runtime, 0x281D28u);
            float rf;
            if (static_cast<int32_t>(r) >= 0)
                rf = FPU_CVT_S_W(static_cast<int32_t>(r));
            else
            {
                // unsigned to float: halve keeping the low bit, convert, double
                rf = FPU_CVT_S_W(static_cast<int32_t>((r >> 1) | (r & 1)));
                rf = FPU_ADD_S(rf, rf);
            }
            const float lo2 = g.ldf(range), hi2 = g.ldf(range + 4);
            ctx->f[0] = FPU_MUL_S(rf, asFloat(0x30000000u)); // 2^-31
            ctx->f[0] = FPU_MUL_S(ctx->f[0], FPU_SUB_S(hi2, lo2));
            ctx->f[0] = FPU_ADD_S(ctx->f[0], lo2);
            ctx->f[0] = FPU_MUL_S(ctx->f[0], g.ldf(obj + 0xEC));
        }
        g.stf(obj + 0xAC, ctx->f[0]);
    }
    uint32_t v0 = g.ld32(obj + 0xA0);
    if (v0 != 0)
    {
        if (g.ld32(obj + 0xB8) == 0 && g.ld32(obj + 0x10) == 0)
        {
            ctx->f[12] = 500.0f;
            call(rdram, ctx, runtime, 0x14F150u, {obj});
        }
        v0 = g.ld32(obj + 0xA0);
    }
    if (v0 == 0)
        v0 = g.ld32(obj + 0x9C);
    if (v0 == 0)
    {
        v0 = 0x340000u; // the lui of the world's address, left in v0
        const uint32_t world = g.ld32(g.ld32(0x33870Cu) + 0xC);
        setReg(ctx, 4, world);
        if (world != 0)
        {
            v0 = call(rdram, ctx, runtime, 0x178E58u, {world});
            if (v0 != 0)
            {
                for (uint32_t i = 0; i < 0xC; i += 4)
                    g.st32(end + i, g.ld32(obj + 0x7C + i));
                const float reach = FPU_MUL_S(g.ldf(obj + 0x1C), g.ldf(obj + 0x130));
                const float dz = FPU_MUL_S(g.ldf(obj + 0x2C), reach);
                const float dx = FPU_MUL_S(g.ldf(obj + 0x24), reach);
                const float dy = FPU_MUL_S(g.ldf(obj + 0x28), reach);
                g.stf(end + 8, FPU_ADD_S(g.ldf(end + 8), dz));
                g.stf(end + 0, FPU_ADD_S(g.ldf(end + 0), dx));
                g.stf(end + 4, FPU_ADD_S(g.ldf(end + 4), dy));
                v0 = call(rdram, ctx, runtime, 0x218558u, {v0, obj + 0x7C, end, hit});
                if (v0 != 0)
                {
                    for (uint32_t i = 0; i < 0xC; i += 4)
                        g.stf(delta + i, FPU_SUB_S(g.ldf(hit + i), g.ldf(obj + 0x7C + i)));
                    v0 = call(rdram, ctx, runtime, 0x24EAA0u, {delta});
                    const float scale = g.ldf(obj + 0x130);
                    if (scale == 0.0f)
                        ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
                    ctx->f[0] = FPU_DIV_S(ctx->f[0], scale);
                    g.stf(obj + 0x20, ctx->f[0]);
                }
                else
                {
                    ctx->f[0] = asFloat(0x461C3C00u); // 9999
                    g.stf(obj + 0x20, ctx->f[0]);
                }
            }
        }
    }
    const uint32_t owner = g.ld32(obj + 0xB4);
    setReg(ctx, 5, owner);
    if (owner != 0)
        v0 = call(rdram, ctx, runtime, 0x10F1F0u, {obj + 8, owner, obj + 0x7C});
    ret(ctx, v0);
}
