// 0x1E89C8 ScatterParticles_1E89C8(emitter, source, unused, anim): samples the spread angle (degrees) from the anim's
// current track (track list *(anim +4)+8, entry anim +8) at key (anim +0x12C * 24), the key clamped to the last one
// when it is past the end or negative. Half of it, in radians, is the cone. When 0x1EC058(anim) says the anim is
// active, each of the emitter's +0x1C particles (list +0x18, next +0x3C) starts at the source's +0x30 position and
// gets a direction: two angles, each a sum of three entries of the random table 0x33A230 (cursors 0x33A630/34/38
// stepping by 1, 9 and 27, wrapping at 256), become indices into the 256-entry sine table 0x339E30 (cos = +0xC0).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1E89C8, ScatterParticles_1E89C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t emitter = arg(ctx, 0), source = arg(ctx, 1), anim = arg(ctx, 3);
    Frame f(ctx, 0x40);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x20u), q[0]);
        g.st64(f.at(0x28u), q[1]);
        g.st64(f.at(0x10u), q[2]);
        g.st64(f.at(0x18u), q[3]);
        g.st64(f.at(0u), reg64(ctx, 31));
        g.stf(f.at(0x30u), ctx->f[20]);
    }
    const uint32_t track = g.ld32(g.ld32(g.ld32(anim + 4u) + 8u) + g.ld32(anim + 8u) * 4u);
    int32_t key = cvtWS(FPU_MUL_S(g.ldf(anim + 0x12Cu), 24.0f));
    const int32_t last = static_cast<int32_t>(g.ld32(track + 0x10u)) - 1;
    if (key < 0 || last < key)
        key = last;
    const float degrees = g.ldf(g.ld32(g.ld32(track + 0x18u) + static_cast<uint32_t>(key) * 4u));
    const float cone = FPU_MUL_S(FPU_MUL_S(degrees, 0.5f), asFloat(0x3C8E8A72u)); // pi / 180
    const uint32_t active = call(rdram, ctx, runtime, 0x1EC058u, {anim, track});
    int32_t count = static_cast<int32_t>(g.ld32(emitter + 0x1Cu));
    if (active == 0 || count <= 0)
    {
        ret(ctx, active);
        return;
    }
    const uint32_t randomTable = 0x33A230u, sineTable = 0x339E30u;
    const float toIndex = asFloat(0x4222F983u); // 256 / (2 pi)
    const float twoPi = asFloat(0x40C90E56u);
    auto rnd = [&](uint32_t i) { return g.ldf(randomTable + i * 4u); };
    auto sine = [&](uint32_t i) { return g.ldf(sineTable + (i & 0xFFu) * 4u); };
    uint32_t particle = g.ld32(emitter + 0x18u);
    uint32_t last0 = 0;
    float lastSin = 0.0f;
    do
    {
        const uint32_t a0 = (g.ld32(0x33A630u) + 1u) & 0xFFu, b0 = (g.ld32(0x33A634u) + 9u) & 0xFFu;
        const uint32_t a1 = (a0 + 1u) & 0xFFu, b1 = (b0 + 9u) & 0xFFu;
        const uint32_t c0 = (g.ld32(0x33A638u) + 0x1Bu) & 0xFFu, c1 = (c0 + 0x1Bu) & 0xFFu;
        const float sumA = FPU_ADD_S(FPU_ADD_S(rnd(a0), rnd(b0)), rnd(c0));
        const float sumB = FPU_ADD_S(FPU_ADD_S(rnd(a1), rnd(b1)), rnd(c1));
        g.st32(0x33A630u, a1);
        g.st32(0x33A634u, b1);
        g.st32(0x33A638u, c1);
        const float tilt = FPU_MUL_S(cone, sumA);
        g.st64(particle, g.ld64(source + 0x30u));
        g.st32(particle + 8u, g.ld32(source + 0x38u));
        const float spin = FPU_MUL_S(sumB, twoPi);
        const uint32_t t = static_cast<uint32_t>(cvtWS(FPU_MUL_S(FPU_ABS_S(tilt), toIndex)));
        const uint32_t s = static_cast<uint32_t>(cvtWS(FPU_MUL_S(FPU_ABS_S(spin), toIndex)));
        const float cosT = sine(t + 0xC0u);
        g.stf(particle + 0x14u, FPU_MUL_S(cosT, sine(s + 0xC0u)));
        lastSin = sine(t);
        g.stf(particle + 0x10u, lastSin);
        g.stf(particle + 0x18u, FPU_MUL_S(cosT, sine(s)));
        last0 = sineTable + ((t + 0xC0u) & 0xFFu) * 4u;
        particle = g.ld32(particle + 0x3Cu);
    } while (--count != 0);
    ctx->f[0] = lastSin;
    ret(ctx, last0);
}
