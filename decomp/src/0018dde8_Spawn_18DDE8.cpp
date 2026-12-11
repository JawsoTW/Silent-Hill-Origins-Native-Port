// 0x18DDE8 Spawn_18DDE8(obj, a, b, desc, e): makes an entry with func_18D858 (0x18D858)(obj, obj+0x3C, a, b, 1, e)
// and copies desc's kind +0x44, type +0x48, scale +0x98 and value +0x9C (twice) into it (+0x50 / +0x54 / +0x5C /
// +0x58 / +0x60). Unless kind 2 with type 10, value 999999 or no spread (+0xA0), it moves the value by up to
// value * spread / 100 percent (the remainder of func_281910 (0x281910) by that + 1): down when 0x734FDC is below
// obj+0x3C, else up or down by rand (0x316030). Always ends with DoNothing_1913D0 (0x1913D0)(obj). v0 = the entry (0 if none).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x18DDE8, Spawn_18DDE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t a = reg64(ctx, 5), b = reg64(ctx, 6), e = reg64(ctx, 8);
    const uint32_t desc = arg(ctx, 3);
    const Frame frame(ctx, 0x50);
    setReg(ctx, 5, obj + 0x3C);
    setReg64(ctx, 6, a);
    setReg64(ctx, 7, b);
    setReg(ctx, 8, 1);
    setReg64(ctx, 9, e);
    const uint32_t entry = call(rdram, ctx, runtime, 0x18D858u);
    setReg(ctx, 4, 2);
    if (entry == 0)
    {
        call(rdram, ctx, runtime, 0x1913D0u, {obj});
        return ret(ctx, 0u);
    }
    const uint32_t kind = g.ld32(desc + 0x44);
    g.st32(entry + 0x50, kind);
    const uint32_t type = g.ld32(desc + 0x48);
    g.st32(entry + 0x54, type);
    ctx->f[0] = g.ldf(desc + 0x98);
    g.stf(entry + 0x5C, ctx->f[0]);
    const uint32_t value = g.ld32(desc + 0x9C);
    g.st32(entry + 0x58, value);
    g.st32(entry + 0x60, g.ld32(desc + 0x9C));
    setReg(ctx, 5, value);
    setReg(ctx, 6, type);
    const uint32_t spread = g.ld32(desc + 0xA0);
    if (!(kind == 2 && type == 10) && value != 999999u && spread != 0)
    {
        ctx->f[2] = cvtsw(static_cast<int32_t>(value));
        if (static_cast<int32_t>(spread) >= 0)
            ctx->f[1] = cvtsw(static_cast<int32_t>(spread));
        else // unsigned to float: halve (keeping the low bit), convert, double
        {
            ctx->f[1] = cvtsw(static_cast<int32_t>((spread >> 1) | (spread & 1)));
            ctx->f[1] = add_s(ctx->f[1], ctx->f[1]);
        }
        ctx->f[0] = mul_s(ctx->f[2], div_s(ctx->f[1], 100.0f));
        const int32_t range = cvtws(ctx->f[0]);
        std::memcpy(&ctx->f[1], &range, 4);
        if (range > 0)
        {
            const bool below = static_cast<int32_t>(g.ld32(0x734FDCu)) < static_cast<int32_t>(g.ld32(obj + 0x3C));
            const uint32_t step = call(rdram, ctx, runtime, 0x281910u) % (static_cast<uint32_t>(range) + 1);
            bool up = false;
            if (!below)
                up = (call(rdram, ctx, runtime, 0x316030u) & 1) != 0;
            const uint32_t current = g.ld32(entry + 0x58);
            g.st32(entry + 0x58, up ? current + step : current - step);
        }
    }
    call(rdram, ctx, runtime, 0x1913D0u, {obj});
    ret(ctx, entry);
}
