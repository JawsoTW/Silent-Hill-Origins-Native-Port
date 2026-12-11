// 0x1BB1D8 FadeLight_1BB1D8(light, f12 = dt, f13, f14): the two colours are the word at 0x69D770 with alpha 0 and
// with alpha 0xC3. While fading (+0x298) it moves the colour +0x2A0 from one to the other (toward the bright one
// when +0x29C is set) with 0x1B4198(+0x2A0, from, to, state +0x2A8, f12 = dt, f13 = 0.05, f14 = +0x2A4), keeps
// +0x298 = still moving, passes the state to the part +0x28C's virtual +0xD0 (table part +0x258, function +0xD4)
// and, once done while +0x29C is set, calls 0x1BDF10(light, 0). When not fading it passes the dark colour to the
// part when f14 - f13 < 0.01. Returns +0x298 while still fading. The function list runs this entry on into the next functions; only this first
// function is written here.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1BB1D8, FadeLight_1BB1D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t light = arg(ctx, 0);
    Frame f(ctx, 0x80);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x70u), q[0]);
        g.st64(f.at(0x78u), q[1]);
        g.st64(f.at(0x60u), q[2]);
        g.st64(f.at(0x68u), q[3]);
        g.st64(f.at(0x50u), reg64(ctx, 31));
    }
    const uint32_t base = g.ld32(0x69D770u);
    const uint32_t dark = f.at(0), bright = f.at(0x10u);
    g.st32(dark, base);
    g.st8(dark + 3u, 0);
    g.st32(bright, base);
    g.st8(bright + 3u, 0xC3u);
    auto partCall = [&](uint32_t value)
    {
        const uint32_t part = g.ld32(light + 0x28Cu);
        const uint32_t table = g.ld32(part + 0x258u);
        const uint32_t self = part + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(table + 0xD0u))));
        call(rdram, ctx, runtime, g.ld32(table + 0xD4u), {self, value, part});
    };
    if (g.ld32(light + 0x298u) == 0)
    {
        const float gap = FPU_SUB_S(ctx->f[14], ctx->f[13]);
        const float limit = asFloat(0x3C23D70Au); // 0.01
        ctx->f[1] = gap;
        ctx->f[0] = limit;
        if (setCC(ctx, FPU_C_LT_S(gap, limit)))
        {
            setReg(ctx, 7, base); // a3 still holds the colour word
            partCall(dark);
            retVoid(ctx);
            return;
        }
        ret(ctx, 0x6A0000u); // as the address setup leaves v0
        return;
    }
    const uint32_t state = light + 0x2A8u;
    uint32_t from, to;
    if (g.ld32(light + 0x29Cu) != 0)
    {
        g.st32(f.at(0x20u), g.ld32(dark));
        g.st32(f.at(0x30u), g.ld32(bright));
        from = g.ld32(f.at(0x20u));
        to = g.ld32(f.at(0x30u));
    }
    else
    {
        const uint32_t t0 = g.ld32(bright);
        g.st32(f.at(0x20u), t0);
        g.st32(f.at(0x40u), g.ld32(dark));
        from = g.ld32(f.at(0x20u));
        to = g.ld32(f.at(0x40u));
        setReg(ctx, 8, t0); // left in t0
    }
    ctx->f[13] = asFloat(0x3D4CCCCDu); // 0.05
    ctx->f[14] = g.ldf(light + 0x2A4u);
    setReg64(ctx, 5, static_cast<uint64_t>(from));
    setReg64(ctx, 6, static_cast<uint64_t>(to));
    setReg(ctx, 7, state);
    const uint32_t moving = call(rdram, ctx, runtime, 0x1B4198u, {light + 0x2A0u}) != 0 ? 1u : 0u;
    g.st32(light + 0x298u, moving);
    partCall(state);
    if (g.ld32(light + 0x298u) != 0)
    {
        ret(ctx, g.ld32(light + 0x298u));
        return;
    }
    if (g.ld32(light + 0x29Cu) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1BDF10u, {light, 0});
    retVoid(ctx);
}
