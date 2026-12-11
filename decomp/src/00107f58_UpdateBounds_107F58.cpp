// 0x107F58 UpdateBounds_107F58(obj): for each part in the list +8 (linked by +0), the bounding sphere (its atomic
// +4, +0x1C..+0x28) is rebuilt: the box around its +0x10 points (each item +0xC: a matrix whose position +0x30 is the
// point, and a radius +0xC) gives the centre (the middle of the box) and the radius (half the box's diagonal,
// Vec3Length_24EAA0 (0x24EAA0)) times obj +4. Unless the part's flags (+8 -> +0) have 0x4000 the centre is turned by
// the
// frame's matrix (RwFrameGetLTM_226528 (0x226528), copied by CopyMatrixFast_24B9F0 (0x24B9F0), func_24EBA8
// (0x24EBA8)).
// An atomic whose +0x4C has bit 2 is brought up to date first (func_254B80 (0x254B80)).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x107F58, UpdateBounds_107F58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x110);
    const uint32_t lo = frame.at(0), hi = frame.at(0x10), centre = frame.at(0x20), half = frame.at(0x30);
    const uint32_t matrix = frame.at(0x40);
    const float halfOf = 0.5f;
    for (uint32_t part = g.ld32(obj + 8); part != 0; part = g.ld32(part))
    {
        const uint32_t m = call(rdram, ctx, runtime, 0x226528u, {g.ld32(g.ld32(part + 4) + 4)});
        const uint32_t atomic = g.ld32(part + 4);
        if ((g.ld32(atomic + 0x4C) & 2) != 0)
            call(rdram, ctx, runtime, 0x254B80u, {atomic});
        uint32_t item = g.ld32(part + 0xC);
        const uint32_t flags = g.ld32(g.ld32(part + 8));
        const uint32_t sphere = g.ld32(part + 4) + 0x1C;
        const uint32_t first = g.ld32(item);
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(hi + i, g.ld32(first + 0x30 + i));
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(lo + i, g.ld32(hi + i));
        setReg(ctx, 8, g.ld32(hi + 8)); // t0: left by the copy
        int32_t k = 0;
        for (; k < static_cast<int32_t>(g.ld32(part + 0x10)); ++k, item += 0x10)
        {
            const uint32_t point = g.ld32(item);
            for (uint32_t i = 0; i < 0xC; i += 4)
                g.st32(centre + i, g.ld32(point + 0x30 + i));
            // t1 / t2: left by the copy
            setReg64(ctx, 9, static_cast<uint64_t>(g.ld32(centre + 4)) << 32 | g.ld32(centre));
            setReg(ctx, 10, g.ld32(centre + 8));
            const float r = g.ldf(item + 0xC);
            for (uint32_t i = 0; i < 0xC; i += 4)
            {
                ctx->f[0] = FPU_SUB_S(g.ldf(centre + i), r);
                if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], g.ldf(lo + i))))
                    g.stf(lo + i, ctx->f[0]);
            }
            for (uint32_t i = 0; i < 0xC; i += 4)
            {
                ctx->f[0] = FPU_ADD_S(g.ldf(centre + i), r);
                if (setCC(ctx, FPU_C_OLT_S(g.ldf(hi + i), ctx->f[0])))
                    g.stf(hi + i, ctx->f[0]);
            }
        }
        for (uint32_t i = 0; i < 0xC; i += 4)
        {
            const float mid = FPU_MUL_S(FPU_ADD_S(g.ldf(lo + i), g.ldf(hi + i)), halfOf);
            g.stf(centre + i, mid);
            g.stf(half + i, FPU_SUB_S(g.ldf(hi + i), mid));
        }
        // a1 / a2 / a3: the item cursor, the count and the vector, as the loop left them
        setReg(ctx, 5, item);
        setReg(ctx, 6, static_cast<uint32_t>(k));
        setReg(ctx, 7, half);
        call(rdram, ctx, runtime, 0x24EAA0u, {half});
        const float radius = ctx->f[0];
        setReg(ctx, 2, flags & 0x4000); // v0: the flag test
        if ((flags & 0x4000) == 0)
        {
            call(rdram, ctx, runtime, 0x24B9F0u, {matrix, m});
            call(rdram, ctx, runtime, 0x24EBA8u, {centre, centre, matrix});
        }
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(sphere + i, g.ld32(centre + i));
        // a1 / t0: left by the copy
        setReg64(ctx, 5, static_cast<uint64_t>(g.ld32(centre + 4)) << 32 | g.ld32(centre));
        setReg(ctx, 8, g.ld32(centre + 8));
        ctx->f[0] = FPU_MUL_S(radius, g.ldf(obj + 4));
        g.stf(sphere + 0xC, ctx->f[0]);
    }
    retVoid(ctx);
}
