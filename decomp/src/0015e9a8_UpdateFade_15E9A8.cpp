// 0x15E9A8 UpdateFade_15E9A8(fade, dt): steps the screen-tint fade by its state (+0x4C, jump table 0x6933E0):
//  2 = turn off (tint table off, back to 0), 3 = full on (level +0x58 = 1, state 1), 4 / 6 = fade in / out linearly
//  at +0x84 per unit of dt (ending in 3 / 2), 5 / 7 = fade in / out eased (level raised to +0x78, then a cosine ease),
//  0 / 1 / others = no change. Every active state points the tint (SetGlobal33E72C) at the table at 0x6BF180 and marks
//  it dirty (+0x7C). A dirty fade rebuilds the 256-entry RGBA table: entry k is
//  max(0, ((k * +0x50 / 255) ^ +0x54) * +0x5C + +0x60), times the colour +0x68 / +0x6C / +0x70, plus the ease offset,
//  times 255 (capped at 255), with alpha 255 * the level. Returns what the last entry leaves in v0 (blue < 256) or
//  0x6C0000 when clean.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x15E9A8, UpdateFade_15E9A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fade = arg(ctx, 0);
    const float dt = farg(ctx, 0);
    const uint32_t table = 0x6BF180u;
    // PS2RECOMP-QUIRK: mul.s / add.s / sub.s / div.s / c.lt.s / c.le.s / cvt.s.w / cvt.w.s go through the
    // recompiler's FPU helpers.
    const float one = fbits(0x3F800000u), half = fbits(0x3F000000u), pi = fbits(0x40490FDBu);
    const auto tintOn = [&]() { call(rdram, ctx, runtime, 0x1E48B8u, {table}); }; // SetGlobal33E72C
    const auto nothing = [&](uint32_t a) { call(rdram, ctx, runtime, 0x1E4918u, {a}); }; // Nothing_1E4918
    const auto power = [&](float x, float y) {
        ctx->f[12] = x;
        ctx->f[13] = y;
        call(rdram, ctx, runtime, 0x26CFB0u, {}); // powf
        return ctx->f[0];
    };
    // (cos((x - 0.5) * 2 * pi) + 1) * 0.5
    const auto ease = [&](float x) {
        ctx->f[12] = mul_s(add_s(sub_s(x, half), sub_s(x, half)), pi);
        call(rdram, ctx, runtime, 0x26C3A0u, {}); // Cosf26C3A0
        return mul_s(add_s(ctx->f[0], one), half);
    };
    const auto step = [&]() { return mul_s(dt, g.ldf(fade + 0x84)); };

    float level = one, offset = 0.0f;
    switch (g.ld32(fade + 0x4C))
    {
    case 2:
        call(rdram, ctx, runtime, 0x1E48B8u, {0});
        nothing(0);
        g.st32(fade + 0x4C, 0);
        g.st32(fade + 0x58, 0);
        break;
    case 3:
        tintOn();
        nothing(1);
        ctx->f[0] = one;
        g.st32(fade + 0x4C, 1);
        g.stf(fade + 0x58, one);
        g.st32(fade + 0x7C, 1);
        break;
    case 4:
    {
        tintOn();
        ctx->f[0] = step();
        g.st32(fade + 0x7C, 1);
        const float now = add_s(g.ldf(fade + 0x58), ctx->f[0]);
        g.stf(fade + 0x58, now);
        if (lt_s(one, now))
        {
            g.stf(fade + 0x58, one);
            g.st32(fade + 0x4C, 3);
        }
        level = g.ldf(fade + 0x58);
        break;
    }
    case 6:
    {
        tintOn();
        ctx->f[0] = step();
        g.st32(fade + 0x7C, 1);
        const float now = sub_s(g.ldf(fade + 0x58), ctx->f[0]);
        g.stf(fade + 0x58, now);
        if (le_s(now, 0.0f))
        {
            g.stf(fade + 0x58, 0.0f);
            g.st32(fade + 0x4C, 2);
        }
        level = g.ldf(fade + 0x58);
        break;
    }
    case 5:
    {
        tintOn();
        const float now = add_s(g.ldf(fade + 0x58), step());
        g.st32(fade + 0x7C, 1);
        g.stf(fade + 0x58, now);
        if (lt_s(one, now))
        {
            g.stf(fade + 0x58, one);
            g.st32(fade + 0x4C, 3);
        }
        const float shaped = power(g.ldf(fade + 0x58), g.ldf(fade + 0x78));
        const float eased = ease(shaped);
        if (lt_s(shaped, half))
        {
            offset = one;
            level = eased;
        }
        else
        {
            offset = eased;
            nothing(1);
            level = one;
        }
        break;
    }
    case 7:
    {
        tintOn();
        const float now = sub_s(g.ldf(fade + 0x58), step());
        g.st32(fade + 0x7C, 1);
        g.stf(fade + 0x58, now);
        if (le_s(now, 0.0f))
        {
            g.stf(fade + 0x58, 0.0f);
            g.st32(fade + 0x4C, 2);
        }
        const float shaped = power(sub_s(one, g.ldf(fade + 0x58)), g.ldf(fade + 0x78));
        const float eased = ease(shaped);
        if (lt_s(half, shaped))
        {
            nothing(0);
            offset = one;
            level = eased;
        }
        else
        {
            offset = eased;
            level = one;
        }
        break;
    }
    default: // 0, 1 and anything past the table
        break;
    }

    if (g.ld32(fade + 0x7C) == 0)
        return ret(ctx, 0x6C0000u);
    const float full = fbits(0x437F0000u); // 255
    const float scale = div_s(g.ldf(fade + 0x50), full);
    uint32_t lastBlue = 0;
    for (int32_t k = 0; k < 0x100; ++k)
    {
        float tone = add_s(mul_s(power(mul_s(cvtsw(k), scale), g.ldf(fade + 0x54)), g.ldf(fade + 0x5C)), g.ldf(fade + 0x60));
        if (lt_s(tone, 0.0f))
            tone = 0.0f;
        const float alpha = mul_s(level, full);
        const int32_t red = cvtws(mul_s(add_s(mul_s(tone, g.ldf(fade + 0x68)), offset), full));
        const int32_t green = cvtws(mul_s(add_s(mul_s(tone, g.ldf(fade + 0x6C)), offset), full));
        const int32_t blue = cvtws(mul_s(add_s(mul_s(tone, g.ldf(fade + 0x70)), offset), full));
        const int32_t a = cvtws(alpha);
        const uint32_t at = table + 4 * uint32_t(k);
        g.st8(at, uint8_t(red < 0x100 ? red : 0xFF));
        lastBlue = blue < 0x100 ? 1u : 0u;
        g.st8(at + 1, uint8_t(green < 0x100 ? green : 0xFF));
        g.st8(at + 2, uint8_t(blue < 0x100 ? blue : 0xFF));
        g.st8(at + 3, uint8_t(a));
        ctx->f[0] = std::bit_cast<float>(a); // cvt.w.s leaves the alpha's integer in f0
    }
    g.st32(fade + 0x7C, 0);
    ret(ctx, lastBlue);
}
