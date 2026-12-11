// 0x190560 AddEntry_190560(obj, key, -, src, extra t0): makes or finds the entry for key (func_18D858 (0x18D858)(obj,
// obj + 0x2C, key, 0, 1, extra)); when there is one it copies src->+0x44 / +0x48 to entry +0x50 / +0x54 and by that
// kind: 1 adds src->+0x84 to entry +0x58; 2 adds 1 to +0x58 and puts the unsigned src->+0x88 as a float in +0x5C.
// Then (with or without one) DoNothing_1913D0
// (0x1913D0)(obj). Returns the entry (or 0).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x190560, AddEntry_190560, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), src = arg(ctx, 3);
    const uint64_t key = reg64(ctx, 5), extra = reg64(ctx, 8);
    const Frame frame(ctx, 0x40);
    setReg(ctx, 5, obj + 0x2C);
    setReg64(ctx, 6, key);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 1);
    setReg64(ctx, 9, extra);
    const uint32_t entry = call(rdram, ctx, runtime, 0x18D858u);
    if (entry != 0)
    {
        g.st32(entry + 0x50, g.ld32(src + 0x44));
        const uint32_t kind = g.ld32(src + 0x48);
        g.st32(entry + 0x54, kind);
        if (kind == 1)
            g.st32(entry + 0x58, g.ld32(entry + 0x58) + g.ld32(src + 0x84));
        else if (kind == 2)
        {
            g.st32(entry + 0x58, g.ld32(entry + 0x58) + 1);
            // unsigned to float: a value with the top bit set is halved (keeping the low bit), converted and doubled
            const uint32_t value = g.ld32(src + 0x88);
            if (static_cast<int32_t>(value) >= 0)
                ctx->f[0] = cvtsw(static_cast<int32_t>(value));
            else
            {
                const float half = cvtsw(static_cast<int32_t>((value >> 1) | (value & 1)));
                ctx->f[0] = add_s(half, half);
            }
            g.stf(entry + 0x5C, ctx->f[0]);
        }
    }
    call(rdram, ctx, runtime, 0x1913D0u, {obj});
    ret(ctx, entry);
}
