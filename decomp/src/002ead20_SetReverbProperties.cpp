// 0x2EAD20 SetReverbProperties(state, props): takes a 0x30-byte reverb description (copied to state +0x13E8; room
// level +0 in millibels, -10000 = off) and picks the PS2 reverb mode for it (+0x658 from state + 0x40), with the
// delay (+0x668) and feedback (+0x66C) it needs, both cleared first:
//   off: mode 1;
//   diffusion +0x24 under 100 and a negative reflections level +0x14: mode 9 when the reverb delay +0x20 is under
//     gp-0x7D38, else mode 8 with feedback = 10^(reflections / 2000) * 127; either way delay = reflections delay
//     +0x18 / gp-0x7D3C * 127 (as a whole number);
//   otherwise from the decay time +0xC and decay ratio +0x10: over 4 s 7 (ratio over 0.5) or 6; over 3 s 6 (ratio
//     over 1) or 5; over 2 s 4 (reflections under 401) or 10; else 2 (ratio over 0.5) or 3.
// The depth (+0x65C and +0x65E, halfwords) = 10^(room / 2000) * gp-0x7D34, also returned (10^x: powf 0x26CFB0).
// Leaves f0 = the depth before it is made whole.
// 0x40-byte frame: ra +0, s1 +0x10, s0 +0x20, f20 +0x30.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2EAD20, SetReverbProperties, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = reg(ctx, 4), props = reg(ctx, 5);
    const uint32_t mode = state + 0x40u; // s0: the mode fields
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    uint64_t saved[4]; // s0, s1
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x10u, saved[2]);
    g.st64(sp + 0x18u, saved[3]);
    g.st64(sp + 0x20u, saved[0]);
    g.st64(sp + 0x28u, saved[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const float f20 = ctx->f[20];
    g.stf(sp + 0x30u, f20);
    const auto ld64u = [&](uint32_t a) { // ldl / ldr: any alignment
        uint64_t v = 0;
        for (uint32_t i = 0; i < 8; ++i)
            v |= static_cast<uint64_t>(g.ld8(a + i)) << (8 * i);
        return v;
    };
    // the description, copied as it is (the game's last two loads leave a1 / a2 holding its +0x10 / +0x18)
    // (in two goes, +0..+0x1F then +0x20..+0x2F, as the game loads and stores them)
    const auto st64u = [&](uint32_t a, uint64_t v) {
        for (uint32_t i = 0; i < 8; ++i)
            g.st8(a + i, static_cast<uint32_t>(v >> (8 * i)) & 0xFFu);
    };
    uint64_t part[4];
    for (uint32_t i = 0; i < 4; ++i)
        part[i] = ld64u(props + i * 8u);
    for (uint32_t i = 0; i < 4; ++i)
        st64u(state + 0x13E8u + i * 8u, part[i]);
    setReg64(ctx, 5, part[2]);
    setReg64(ctx, 6, part[3]);
    part[0] = ld64u(props + 0x20u);
    part[1] = ld64u(props + 0x28u);
    st64u(state + 0x1408u, part[0]);
    st64u(state + 0x1410u, part[1]);
    g.st32(mode + 0x66Cu, 0);
    g.st32(mode + 0x668u, 0);
    const auto powerOf10 = [&](float exponent) {
        ctx->f[12] = fbits(0x41200000u); // 10
        ctx->f[13] = exponent;
        call(rdram, ctx, runtime, 0x26CFB0u);
        return ctx->f[0];
    };
    const auto decimal = [&](uint32_t at) { return cvtsw(static_cast<int32_t>(g.ld32(at))); };
    const float kMillibels = fbits(0x44FA0000u); // 2000
    uint32_t pick;
    if (static_cast<int32_t>(g.ld32(props)) == -10000)
        pick = 1;
    else if (lt_s(g.ldf(props + 0x24u), fbits(0x42C80000u)) && static_cast<int32_t>(g.ld32(props + 0x14u)) < 0)
    {
        ctx->f[20] = fbits(0x42FE0000u); // 127
        const float delay = mul_s(div_s(g.ldf(props + 0x18u), g.ldf(reg(ctx, 28) - 0x7D3Cu)), ctx->f[20]);
        g.st32(mode + 0x668u, static_cast<uint32_t>(cvtws(delay)));
        if (lt_s(g.ldf(props + 0x20u), g.ldf(reg(ctx, 28) - 0x7D38u)))
            pick = 9;
        else
        {
            g.st32(mode + 0x658u, 8);
            const float level = powerOf10(div_s(decimal(props + 0x14u), kMillibels));
            g.st32(mode + 0x66Cu, static_cast<uint32_t>(cvtws(mul_s(level, ctx->f[20]))));
            pick = 0; // stored already
        }
    }
    else
    {
        const float decay = g.ldf(props + 0xCu);
        if (lt_s(fbits(0x40800000u), decay)) // 4
            pick = lt_s(fbits(0x3F000000u), g.ldf(props + 0x10u)) ? 7u : 6u;
        else if (lt_s(fbits(0x40400000u), decay)) // 3
            pick = lt_s(fbits(0x3F800000u), g.ldf(props + 0x10u)) ? 6u : 5u;
        else if (lt_s(fbits(0x40000000u), decay)) // 2
            pick = static_cast<int32_t>(g.ld32(props + 0x14u)) < 0x191 ? 4u : 10u;
        else
            pick = lt_s(fbits(0x3F000000u), g.ldf(props + 0x10u)) ? 2u : 3u;
    }
    if (pick != 0)
        g.st32(mode + 0x658u, pick);
    ctx->f[0] = mul_s(powerOf10(div_s(decimal(props), kMillibels)), g.ldf(reg(ctx, 28) - 0x7D34u));
    const uint32_t depth = static_cast<uint32_t>(cvtws(ctx->f[0]));
    g.st16(mode + 0x65Eu, depth);
    g.st16(mode + 0x65Cu, depth);
    ctx->f[20] = g.ldf(sp + 0x30u);
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, ra);
    setReg(ctx, 2, depth);
    retVoid(ctx);
}
