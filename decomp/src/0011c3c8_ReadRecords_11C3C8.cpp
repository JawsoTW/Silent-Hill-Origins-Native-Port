// 0x11C3C8 ReadRecords_11C3C8(cam, x): the base reader ReadRecords_111670 (0x111670), then the walk over x's
// records with the key at 0x6B4578 (func_1FC700 (0x1FC700), func_1FC320 (0x1FC320) to step), switching on the kind (a
// jump
// table at 0x68B2B0): 0 / 1 / 2 the references +0xD0 / +0xD8 / +0xE0 (func_1FF380 (0x1FF380) with 0x68B2A0), 6 +0xE8
// (with 0), 3 +0xF0, 4 +0xF4, and 5 +0x100 with the offset +0x104 = the vector at 0x68B3B8 times -value. A second
// walk (key
// 0x701A68) copies the frame's matrix (+0x40, +0x10..+0x4F) into +0x90 for each record of kind 1. Returns the cursor
// (0 with
// no records).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x11C3C8, ReadRecords_11C3C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t cursor = frame.at(0), cursor2 = frame.at(0x10);
    call(rdram, ctx, runtime, 0x111670u, {cam, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4578u)});
    while (g.ld32(g.ld32(cursor)) != 0)
    {
        const uint32_t r = g.ld32(cursor);
        switch (g.ld32(r + 4)) // the jump table at 0x68B2B0
        {
        case 0:
            call(rdram, ctx, runtime, 0x1FF380u, {cam + 0xD0, r + 8, 0x68B2A0u});
            break;
        case 1:
            call(rdram, ctx, runtime, 0x1FF380u, {cam + 0xD8, r + 8, 0x68B2A0u});
            break;
        case 2:
            call(rdram, ctx, runtime, 0x1FF380u, {cam + 0xE0, r + 8, 0x68B2A0u});
            break;
        case 3:
            g.stf(cam + 0xF0, ctx->f[0] = g.ldf(r + 8));
            break;
        case 4:
            g.stf(cam + 0xF4, ctx->f[0] = g.ldf(r + 8));
            break;
        case 5:
        {
            const float v = g.ldf(r + 8);
            g.stf(cam + 0x100, v);
            ctx->f[0] = FPU_NEG_S(v);
            g.stf(cam + 0x104, FPU_MUL_S(g.ldf(0x68B3B8u), ctx->f[0]));
            g.stf(cam + 0x10C, FPU_MUL_S(g.ldf(0x68B3C0u), ctx->f[0]));
            g.stf(cam + 0x108, FPU_MUL_S(g.ldf(0x68B3BCu), ctx->f[0]));
            break;
        }
        case 6:
            call(rdram, ctx, runtime, 0x1FF380u, {cam + 0xE8, r + 8, 0});
            break;
        default:
            break;
        }
        const uint32_t at = g.ld32(cursor);
        g.st32(cursor, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor2, x, g.ld32(0x701A68u)});
    uint32_t v0 = 0; // the cursor, as the loop test leaves it
    while (g.ld32(g.ld32(cursor2)) != 0)
    {
        const uint32_t r = g.ld32(cursor2);
        if (g.ld32(r + 4) == 1)
        {
            const uint32_t m = g.ld32(cam + 0x40) + 0x10;
            for (uint32_t i = 0; i < 0x40; i += 4)
                g.st32(cam + 0x90 + i, g.ld32(m + i));
        }
        const uint32_t at = g.ld32(cursor2);
        g.st32(cursor2, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor2, 1});
        v0 = g.ld32(cursor2);
    }
    ret(ctx, v0);
}
