// 0x1E8C18 EmitSphereParticles(emitter, matrix, a2, state): the shell sibling of EmitParticles (0x1E86D8). Frame
// index = state+0x12C * 24 (last frame when negative or past the end); half-angle = frame+0 / 2 in radians, radius
// range frame+0x38 .. +0x3C. 0x1EC058(state) == 0: returns 0. For each of the emitter's +0x1C particles (list from
// +0x18, next +0x3C) three random sums r1, r2, r3 from the table at 0x33A230 (indices at 0x33A630 / 34 / 38
// stepped by 1, 9, 0x1B three times) and, with the sine table at 0x339E30 (cosine = +0xC0 entries, angles * 256/2π):
// radius = min + r3 * (max - min); position = radius * (sin |3.14199 r1|, sin |h r1 - π/2| sin |2π r2 - π/2|,
// sin |h r1 - π/2| sin |2π r2|), turned by matrix (0x24EBA8(p, p, matrix)); direction +0x10 = (sin a, cos a cos b,
// cos a sin b) with a = |h r1|, b = |2π r2|. v0 = the 0x1EC058 result without particles, else the address of the
// last cos a entry; f0 = the last sin a.
// 0xD0-byte frame: return address at +0, s7..s0 at +0x10..+0x80, f20..f26 at +0x90..+0xC0.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1E8C18, EmitSphereParticles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kRand = 0x33A230u, kSin = 0x339E30u, kI0 = 0x33A630u, kI1 = 0x33A634u, kI2 = 0x33A638u;
    const uint32_t emitter = arg(ctx, 0), matrix = arg(ctx, 1), state = arg(ctx, 3);
    Frame f(ctx, 0xD0);
    uint64_t s[16];
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x80u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x88u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0), reg64(ctx, 31));
    for (int i = 0; i < 7; ++i)
        g.stf(f.at(0x90u + 8u * i), ctx->f[20 + i]);
    setReg64(ctx, 17, emitter);
    setReg64(ctx, 23, matrix);

    const int32_t want = cvtws(mul_s(g.ldf(state + 0x12Cu), fbits(0x41C00000u)));
    const uint32_t anim = g.ld32((g.ld32(state + 8u) << 2) + g.ld32(g.ld32(state + 4u) + 8u));
    int32_t index = want;
    if (want < 0 || static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1 < want)
        index = static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1;
    const uint32_t frame = g.ld32((static_cast<uint32_t>(index) << 2) + g.ld32(anim + 0x18u));
    setReg64(ctx, 16, frame);
    const float half = mul_s(mul_s(g.ldf(frame), fbits(0x3F000000u)), fbits(0x3C8E8A72u));
    call(rdram, ctx, runtime, 0x1EC058u, {state});
    if (reg64(ctx, 2) != 0)
    {
        int32_t count = static_cast<int32_t>(g.ld32(emitter + 0x1Cu));
        const float rmax = g.ldf(frame + 0x3Cu);
        uint32_t p = g.ld32(emitter + 0x18u);
        const float rmin = g.ldf(frame + 0x38u);
        if (count > 0)
        {
            const float k = fbits(0x4222F983u), quarter = fbits(0x3FC90FDBu);
            const auto T = [&](uint32_t i) { return g.ldf(kRand + i * 4u); };
            const auto S = [&](int32_t i) { return g.ldf(kSin + (static_cast<uint32_t>(i) & 0xFFu) * 4u); };
            uint32_t lastCos = 0;
            float lastSin = 0.0f;
            do
            {
                const float span = sub_s(rmax, rmin);
                uint32_t i0 = (g.ld32(kI0) + 1u) & 0xFFu, i1 = (g.ld32(kI1) + 9u) & 0xFFu;
                uint32_t i2 = (g.ld32(kI2) + 0x1Bu) & 0xFFu;
                const float r1 = add_s(add_s(T(i0), T(i1)), T(i2));
                i0 = (i0 + 1u) & 0xFFu;
                i1 = (i1 + 9u) & 0xFFu;
                i2 = (i2 + 0x1Bu) & 0xFFu;
                const float r2 = add_s(add_s(T(i0), T(i1)), T(i2));
                i0 = (i0 + 1u) & 0xFFu;
                i1 = (i1 + 9u) & 0xFFu;
                const float a1 = abs_s(mul_s(r1, fbits(0x40491687u)));
                const float r3a = add_s(T(i0), T(i1));
                i2 = (i2 + 0x1Bu) & 0xFFu;
                const float hr1 = mul_s(half, r1);
                const float r2pi = mul_s(r2, fbits(0x40C90E56u));
                g.st32(kI0, i0);
                g.st32(kI2, i2);
                g.st32(kI1, i1);
                const float r3 = add_s(r3a, T(i2));
                const float t = sub_s(hr1, quarter);
                const int32_t A = cvtws(mul_s(a1, k));
                const int32_t B = cvtws(mul_s(abs_s(t), k));
                const int32_t C = cvtws(mul_s(abs_s(sub_s(r2pi, quarter)), k));
                const float radius = add_s(rmin, mul_s(r3, span));
                g.stf(p, mul_s(radius, S(A)));
                const int32_t E = cvtws(mul_s(abs_s(r2pi), k));
                g.stf(p + 4u, mul_s(mul_s(radius, S(B)), S(C)));
                g.stf(p + 8u, mul_s(mul_s(radius, S(B)), S(E)));
                --count;
                setReg64(ctx, 18, kRand);
                setReg64(ctx, 19, static_cast<uint64_t>(count));
                setReg64(ctx, 16, kSin);
                setReg(ctx, 7, i0);
                setReg(ctx, 8, i1);
                call(rdram, ctx, runtime, 0x24EBA8u, {p, p, matrix});

                const int32_t F = cvtws(mul_s(abs_s(hr1), k));
                const int32_t G = cvtws(mul_s(abs_s(r2pi), k));
                const float cosF = S(F + 0xC0), cosG = S(G + 0xC0), sinG = S(G);
                const float d1 = mul_s(cosF, cosG), d2 = mul_s(cosF, sinG);
                lastSin = S(F);
                g.stf(p + 0x14u, d1);
                g.stf(p + 0x10u, lastSin);
                g.stf(p + 0x18u, d2);
                lastCos = kSin + ((static_cast<uint32_t>(F) + 0xC0u) & 0xFFu) * 4u;
                p = g.ld32(p + 0x3Cu);
            } while (count != 0);
            setReg(ctx, 2, lastCos);
            ctx->f[0] = lastSin;
        }
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    for (int i = 0; i < 7; ++i)
        ctx->f[20 + i] = g.ldf(f.at(0x90u + 8u * i));
    setReg64(ctx, 31, g.ldu64(f.at(0)));
    retVoid(ctx);
}
