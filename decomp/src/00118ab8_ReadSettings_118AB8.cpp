// 0x118AB8 ReadSettings_118AB8(cam, data): reads the spline camera's settings: the base reader (ReadRecords_111670
// (0x111670)), then the records under key 0x701A68 (InitPair_1FC320_1FC700 (0x1FC700), SkipToNextChunk_1FC320
// (0x1FC320)):
// kind 1 takes the start matrix from the frame (+0x40 +0x10) into +0x110 (CopyMatrixFast_24B9F0 (0x24B9F0) into
// +0x150)
// and its position into +0xD4, +0xE0 and +0xEC (+0x20C = 1); then the records under key 0x6B4528, kind 0..34 by the
// jump
// table at 0x68ACA0 setting a value (+8) as a float, a word, a flag, an angle in degrees (with its cosine,
// Cosf26C3A0_26C3A0 (0x26C3A0)), a square, or 1 - value / 100 held to 0..1. Last +0x8C = +0x90 * (100 - +0x250) /
// 100.
// Returns the last record pointer (0 with no records), f0 = +0x8C.PS2RECOMP-QUIRK: the compares follow IEEE rules as
// PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x118AB8, ReadSettings_118AB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), data = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t cursor = frame.at(0), cursor2 = frame.at(0x10);
    auto copy3 = [&](uint32_t to, uint32_t from) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    call(rdram, ctx, runtime, 0x111670u, {cam, data});
    // the start matrix
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, data, g.ld32(0x701A68u)});
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 1)
            {
                const uint32_t m = g.ld32(cam + 0x40) + 0x10;
                for (uint32_t o = 0; o < 0x40; o += 8)
                    g.st64(cam + 0x110 + o, g.ld64(m + o));
                setReg64(ctx, 6, g.ld64(m + 0x28)); // a2 / a3 / t0: left by the copy
                setReg64(ctx, 7, g.ld64(m + 0x30));
                setReg64(ctx, 8, g.ld64(m + 0x38));
                call(rdram, ctx, runtime, 0x24B9F0u, {cam + 0x150, cam + 0x110});
                copy3(cam + 0xD4, cam + 0x140);
                copy3(cam + 0xE0, cam + 0x140);
                copy3(cam + 0xEC, cam + 0x140);
                g.st32(cam + 0x20C, 1);
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
    }
    // the settings
    call(rdram, ctx, runtime, 0x1FC700u, {cursor2, data, g.ld32(0x6B4528u)});
    uint32_t last = 0;
    if (g.ld32(g.ld32(cursor2)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor2), value = r + 8;
            auto word = [&](uint32_t off) { g.st32(cam + off, g.ld32(value)); }; // floats too: lwc1 / swc1
            auto flag = [&](uint32_t off) { g.st32(cam + off, g.ld32(value) != 0 ? 1u : 0u); };
            const float kDegrees = asFloat(0x42652EE1u); // 57.29578
            switch (g.ld32(r + 4))
            {
            case 0: word(0x90); break;
            case 1: word(0x94); break;
            case 2: word(0x21C); break;
            case 3: word(0x23C); break;
            case 4: word(0x240); break;
            case 5: flag(0x238); break;
            case 6: flag(0x280); break;
            case 7: flag(0x28C); break;
            case 8:
            {
                // 1 - value / 100, held to 0..1
                g.stf(cam + 0x290, FPU_SUB_S(1.0f, FPU_DIV_S(g.ldf(value), 100.0f)));
                if (setCC(ctx, FPU_C_LT_S(g.ldf(cam + 0x290), 0.0f)))
                    g.stf(cam + 0x290, 0.0f);
                if (setCC(ctx, FPU_C_LT_S(1.0f, g.ldf(cam + 0x290))))
                    g.stf(cam + 0x290, 1.0f);
                break;
            }
            case 9:
            {
                const float angle = FPU_DIV_S(g.ldf(value), kDegrees);
                g.stf(cam + 0x294, angle);
                ctx->f[12] = angle;
                call(rdram, ctx, runtime, 0x26C3A0u);
                g.stf(cam + 0x298, ctx->f[0]);
                break;
            }
            case 10: word(0x244); break;
            case 11: word(0x248); break;
            case 12: word(0x24C); break;
            case 13: word(0x220); break;
            case 14: word(0x224); break;
            case 15: word(0x254); word(0x250); break;
            case 16: flag(0x258); break;
            case 17: word(0x25C); break;
            case 18:
            {
                const float angle = FPU_DIV_S(g.ldf(value), kDegrees);
                g.stf(cam + 0x268, angle);
                ctx->f[12] = angle;
                call(rdram, ctx, runtime, 0x26C3A0u);
                const float c = ctx->f[0];
                g.stf(cam + 0x264, c);
                g.st32(cam + 0x260, g.ld32(cam + 0x268));
                g.stf(cam + 0x26C, c);
                break;
            }
            case 19: word(0xCC); break;
            case 20: word(0xD0); break;
            case 21: word(0x228); break;
            case 22: word(0x1D0); break;
            case 23: word(0x1D4); break;
            case 24: word(0x1D8); break;
            case 25: word(0x9C); break;
            case 26: flag(0xA0); break;
            case 27: word(0xA4); break;
            case 28: word(0x2AC); break;
            case 29: flag(0x2B0); break;
            case 30: flag(0x2B8); break;
            case 31: g.stf(cam + 0x2BC, FPU_MUL_S(g.ldf(value), g.ldf(value))); break;
            case 32: flag(0x2A4); break;
            case 33: word(0x29C); break;
            case 34: word(0x2A0); break;
            default: break;
            }
            const uint32_t now = g.ld32(cursor2);
            g.st32(cursor2, now + g.ld32(now));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor2, 1});
        } while (g.ld32(g.ld32(cursor2)) != 0);
        last = g.ld32(cursor2);
    }
    const float kept = FPU_MUL_S(g.ldf(cam + 0x90), FPU_SUB_S(100.0f, g.ldf(cam + 0x250)));
    ctx->f[0] = FPU_MUL_S(kept, asFloat(0x3C23D70Au));
    g.stf(cam + 0x8C, ctx->f[0]);
    ret(ctx, last);
}
