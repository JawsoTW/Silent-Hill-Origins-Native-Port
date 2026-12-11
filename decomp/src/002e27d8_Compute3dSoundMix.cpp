// 0x2E27D8 Compute3dSoundMix(listenerRef, unused, source, out, speakers): works out how a 3D sound is heard, from
// the listener (*listenerRef: position +0x40, last position +0x4C, right +0x64, front +0x70, distance factor +0x7C,
// doppler factor +0x80, speed-of-sound scale +0x84) and the source (position +0, last position +0xC, minimum
// distance +0x18, maximum distance +0x1C), with FastLength 0x2E0EC0 and Vec3Normalize 0x24EA20:
//   out +4 (pitch): (s * 340 - v * doppler) / (s * 340), v = distance now - relative movement (clamped to +-150);
//   out +0 (volume): 0 past the maximum, 1 inside the minimum, else (max - min - d) / (d * factor + max - min) with
//     d = distance - minimum (kept in the frame);
//   out +8 / +0xC / +0x10 / +0x14: 0.5 - 0.5 * (direction . front / right), clamped to 0..1, for the direction to
//     the source and the relative movement (a zero vector takes the right vector instead);
//   speakers 2: out +8 / +0x10 become 0.5 (as (x - 0.5) * 0 + 0.5); 3: they move half way to 0.5.
// Returns v0 as the game leaves it (the jump table's address for speakers 1-6, else 0); f0 as the game leaves it.
// 0xF0-byte frame: movement +0, direction +0x10, source movement +0x20, listener movement +0x30, lengths +0x40 /
// +0x44, ra +0x50, s6..s0 +0x60..+0xC0, f20 +0xD0, f21 +0xD8, f22 +0xE0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2E27D8, Compute3dSoundMix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t source = reg(ctx, 6), out = reg(ctx, 7), speakers = reg(ctx, 8); // s2, s3, s6
    const uint32_t listener = g.ld32(reg(ctx, 4));                                   // s1
    Frame f(ctx, 0xF0);
    const uint32_t sp = f.at(0);
    uint64_t saved[14]; // s0-s6
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const int slotOf[7] = {0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60}; // s0..s6
    for (int i = 0; i < 7; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x50u, ra);
    g.stf(sp + 0xE0u, ctx->f[22]);
    g.stf(sp + 0xD8u, ctx->f[21]);
    g.stf(sp + 0xD0u, ctx->f[20]);
    const uint32_t right = listener + 0x64u, front = listener + 0x70u; // s4, s5
    const float soundScale = g.ldf(listener + 0x84u), distanceFactor = g.ldf(listener + 0x7Cu),
                doppler = g.ldf(listener + 0x80u); // f21, f22, f20
    ctx->f[21] = soundScale;
    ctx->f[22] = distanceFactor;
    ctx->f[20] = doppler;
    const uint32_t movement = sp, direction = sp + 0x10u;
    const auto ldf = [&](uint32_t a) { return g.ldf(a); };

    // the movements
    float listenerMove[3];
    for (uint32_t i = 0; i < 3; ++i)
    {
        listenerMove[i] = sub_s(ldf(listener + 0x40u + i * 4u), ldf(listener + 0x4Cu + i * 4u));
        g.stf(sp + 0x30u + i * 4u, listenerMove[i]);
    }
    float sourceMove[3];
    for (uint32_t i = 0; i < 3; ++i)
        sourceMove[i] = sub_s(ldf(source + i * 4u), ldf(source + 0xCu + i * 4u));
    for (uint32_t i = 0; i < 3; ++i)
        g.stf(sp + 0x20u + i * 4u, sourceMove[i]);
    for (uint32_t i = 0; i < 3; ++i)
        g.stf(movement + i * 4u, sub_s(sourceMove[i], listenerMove[i]));
    setReg(ctx, 4, sp + 0x40u);
    setReg(ctx, 5, movement);
    call(rdram, ctx, runtime, 0x2E0EC0u);
    for (uint32_t i = 0; i < 3; ++i)
        g.stf(direction + i * 4u, sub_s(ldf(source + i * 4u), ldf(listener + 0x40u + i * 4u)));
    setReg(ctx, 4, sp + 0x44u);
    setReg(ctx, 5, direction);
    call(rdram, ctx, runtime, 0x2E0EC0u);

    // pitch
    float speed = sub_s(ldf(sp + 0x44u), ldf(sp + 0x40u));
    const float kLimit = fbits(0x43160000u); // 150
    if (lt_s(kLimit, speed))
        speed = kLimit;
    else if (lt_s(speed, fbits(0xC3160000u)))
        speed = fbits(0xC3160000u);
    setReg(ctx, 4, direction);
    const float distance = ldf(sp + 0x44u);
    const float sound = mul_s(ctx->f[21], fbits(0x43AA0000u)); // * 340
    g.stf(out + 4u, div_s(sub_s(sound, mul_s(speed, ctx->f[20])), sound));
    // volume
    const float maximum = ldf(source + 0x1Cu);
    if (lt_s(maximum, distance))
        g.st32(out, 0);
    else
    {
        const float minimum = ldf(source + 0x18u);
        if (lt_s(distance, minimum))
            g.stf(out, 1.0f);
        else
        {
            const float past = sub_s(distance, minimum), range = sub_s(maximum, minimum);
            const float scaled = mul_s(past, ctx->f[22]);
            g.stf(sp + 0x44u, past);
            g.stf(out, div_s(sub_s(range, past), add_s(scaled, range)));
        }
    }
    // the two directions, normalized (a zero one takes the right vector)
    const auto normalize = [&](uint32_t v) {
        if (eq_s(ldf(v), 0.0f) && eq_s(ldf(v + 4u), 0.0f) && eq_s(ldf(v + 8u), 0.0f))
        {
            uint8_t bytes[8];
            for (uint32_t b = 0; b < 8; ++b)
                bytes[b] = static_cast<uint8_t>(g.ld8(right + b));
            const uint32_t z = g.ld32(right + 8u);
            for (uint32_t b = 0; b < 8; ++b)
                g.st8(v + b, bytes[b]);
            g.st32(v + 8u, z);
        }
        else
        {
            setReg(ctx, 4, v);
            setReg(ctx, 5, v);
            call(rdram, ctx, runtime, 0x24EA20u);
        }
    };
    normalize(direction);
    normalize(movement);
    // the pans
    const float half = fbits(0x3F000000u);
    const auto pan = [&](uint32_t v, uint32_t axis, uint32_t at) {
        const float dot = add_s(add_s(mul_s(ldf(v), ldf(axis)), mul_s(ldf(v + 4u), ldf(axis + 4u))),
                                mul_s(ldf(v + 8u), ldf(axis + 8u)));
        const float side = sub_s(half, mul_s(dot, half));
        g.stf(at, side);
        float clamped;
        if (lt_s(side, 0.0f))
            clamped = 0.0f;
        else
            clamped = lt_s(1.0f, side) ? 1.0f : side;
        g.stf(at, clamped);
        ctx->f[0] = clamped;
    };
    pan(direction, front, out + 8u);
    pan(direction, right, out + 0xCu);
    pan(movement, front, out + 0x10u);
    pan(movement, right, out + 0x14u);
    uint32_t result = 0;
    if (speakers - 1u < 6u)
    {
        result = 0x6AF5B0u; // (the jump table)
        if (speakers == 3)
        {
            const float a = add_s(mul_s(sub_s(ldf(out + 8u), half), half), half);
            const float b = add_s(mul_s(sub_s(ldf(out + 0x10u), half), half), half);
            g.stf(out + 8u, a);
            g.stf(out + 0x10u, b);
            ctx->f[0] = half;
        }
        else if (speakers == 2)
        {
            const float a = sub_s(ldf(out + 8u), half), b = sub_s(ldf(out + 0x10u), half);
            const float b2 = add_s(mul_s(b, 0.0f), half), a2 = add_s(mul_s(a, 0.0f), half);
            g.stf(out + 0x10u, b2);
            g.stf(out + 8u, a2);
            ctx->f[0] = b2;
        }
    }
    ctx->f[22] = ldf(sp + 0xE0u);
    ctx->f[21] = ldf(sp + 0xD8u);
    ctx->f[20] = ldf(sp + 0xD0u);
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, ra);
    setReg(ctx, 2, result);
    retVoid(ctx);
}
