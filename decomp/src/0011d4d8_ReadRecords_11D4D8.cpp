// 0x11D4D8 ReadRecords_11D4D8(cam, x): the base reader ReadRecords_111670 (0x111670), then two record walks
// (func_1FC700 (0x1FC700), func_1FC320 (0x1FC320) to step). With the key at 0x701A68 each record of kind 1 copies the
// frame's matrix (+0x40, +0x10..+0x4F) to +0x90, copies that on to +0xD0 (CopyMatrixFast_24B9F0 (0x24B9F0)) and sets
// +0x134 = 1. With the key at 0x6B4588 the kinds (a jump table at 0x68B3E0) set: 0 +0x110, 1 +0x120, 2 +0x124, 5
// +0x138, 8
// +0x144 (floats), 3 +0x114 (a word), 6 +0x13C (a flag), 4 an angle in degrees (+0x118 in radians, +0x11C its cosine,
// Cosf26C3A0 (0x26C3A0)); 7 nothing. Returns the cursor (0 with no records).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x11D4D8, ReadRecords_11D4D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t cursor = frame.at(0), cursor2 = frame.at(0x10);
    call(rdram, ctx, runtime, 0x111670u, {cam, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x701A68u)});
    while (g.ld32(g.ld32(cursor)) != 0)
    {
        const uint32_t r = g.ld32(cursor);
        const uint32_t kind = g.ld32(r + 4);
        if (kind == 1)
        {
            const uint32_t m = g.ld32(cam + 0x40) + 0x10;
            for (uint32_t i = 0; i < 0x40; i += 4)
                g.st32(cam + 0x90 + i, g.ld32(m + i));
            // a2 / a3 / t0: left by the 64-bit copy
            setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(m + 0x28 + 4)) << 32 | g.ld32(m + 0x28));
            setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(m + 0x30 + 4)) << 32 | g.ld32(m + 0x30));
            setReg64(ctx, 8, static_cast<uint64_t>(g.ld32(m + 0x38 + 4)) << 32 | g.ld32(m + 0x38));
            call(rdram, ctx, runtime, 0x24B9F0u, {cam + 0xD0, cam + 0x90});
            g.st32(cam + 0x134, kind);
        }
        const uint32_t at = g.ld32(cursor);
        g.st32(cursor, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor2, x, g.ld32(0x6B4588u)});
    uint32_t v0 = 0; // the cursor, as the loop test leaves it
    while (g.ld32(g.ld32(cursor2)) != 0)
    {
        const uint32_t r = g.ld32(cursor2);
        switch (g.ld32(r + 4)) // the jump table at 0x68B3E0
        {
        case 0:
            g.stf(cam + 0x110, ctx->f[0] = g.ldf(r + 8));
            break;
        case 1:
            g.stf(cam + 0x120, ctx->f[0] = g.ldf(r + 8));
            break;
        case 2:
            g.stf(cam + 0x124, ctx->f[0] = g.ldf(r + 8));
            break;
        case 3:
            g.st32(cam + 0x114, g.ld32(r + 8));
            break;
        case 4:
        {
            ctx->f[1] = asFloat(0x42652EE1u); // 57.29578, degrees per radian
            ctx->f[0] = FPU_DIV_S(g.ldf(r + 8), ctx->f[1]);
            ctx->f[12] = ctx->f[0];
            g.stf(cam + 0x118, ctx->f[0]);
            call(rdram, ctx, runtime, 0x26C3A0u);
            g.stf(cam + 0x11C, ctx->f[0]);
            break;
        }
        case 5:
            g.stf(cam + 0x138, ctx->f[0] = g.ldf(r + 8));
            break;
        case 6:
            g.st32(cam + 0x13C, g.ld32(r + 8) != 0 ? 1u : 0u);
            break;
        case 8:
            g.stf(cam + 0x144, ctx->f[0] = g.ldf(r + 8));
            break;
        default:
            break;
        }
        const uint32_t at = g.ld32(cursor2);
        g.st32(cursor2, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor2, 1});
        v0 = g.ld32(cursor2);
    }
    ret(ctx, v0);
}
