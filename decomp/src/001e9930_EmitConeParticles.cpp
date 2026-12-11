// 0x1E9930 EmitConeParticles(emitter, a1, a2, state): the cone sibling of EmitParticles (0x1E86D8). Frame index =
// state+0x12C * 24 (last frame when negative or past the end), half-angle = frame+0 / 2 in radians. m =
// 0x1EC058(state); none: returns 0. For each of the emitter's +0x1C particles (list from +0x18, next +0x3C), with
// r1 / r2 two sums of three entries of the random table at 0x33A230 (indices at 0x33A630 / 34 / 38 stepped by 1,
// 9, 0x1B twice, & 0xFF): 0x1E9768(state, particle, &d) gives a direction d at sp, turned by m (0x24EC28), and
// 0x1E7CB8(&d, &u, &w) two axes at sp+0x10 / sp+0x20. Then with the 256-entry sine table at 0x339E30 (cosine =
// +0xC0 entries), a = |half-angle * r1| * 256/2π and b = |r2 * 2π| * 256/2π:
// particle+0x10 = d * sin a + (w * cos b + u * sin b) * cos a, adding term by term as the original does.
// v0 = m without particles, else the address of the last sine entry used; f0 = the last u * sin b term.
// 0xF0-byte frame: d / u / w at +0 / +0x10 / +0x20, return address +0x30, fp +0x40, s7..s0 at +0x50..+0xC0,
// f20..f23 at +0xD0..+0xE8.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1E9930, EmitConeParticles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kRand = 0x33A230u, kSin = 0x339E30u, kI0 = 0x33A630u, kI1 = 0x33A634u, kI2 = 0x33A638u;
    const uint32_t emitter = arg(ctx, 0), state = arg(ctx, 3);
    Frame f(ctx, 0xF0);
    uint64_t s[18];
    std::memcpy(s, &ctx->r[16], 16 * 8);
    std::memcpy(s + 16, &ctx->r[30], 16);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xC0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xC8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x40), s[16]);
    g.st64(f.at(0x48), s[17]);
    g.st64(f.at(0x30), reg64(ctx, 31));
    for (int i = 0; i < 4; ++i)
        g.stf(f.at(0xD0u + 8u * i), ctx->f[20 + i]);
    setReg64(ctx, 16, emitter);
    setReg64(ctx, 20, state);

    const int32_t want = cvtws(mul_s(g.ldf(state + 0x12Cu), fbits(0x41C00000u)));
    const uint32_t anim = g.ld32((g.ld32(state + 8u) << 2) + g.ld32(g.ld32(state + 4u) + 8u));
    int32_t index = want;
    if (want < 0 || static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1 < want)
        index = static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1;
    const uint32_t frame = g.ld32((static_cast<uint32_t>(index) << 2) + g.ld32(anim + 0x18u));
    const float half = mul_s(mul_s(g.ldf(frame), fbits(0x3F000000u)), fbits(0x3C8E8A72u));
    call(rdram, ctx, runtime, 0x1EC058u, {state});
    const uint64_t m64 = reg64(ctx, 2);
    const uint32_t m = static_cast<uint32_t>(m64);
    if (m64 != 0)
    {
        int32_t count = static_cast<int32_t>(g.ld32(emitter + 0x1Cu));
        uint32_t p = g.ld32(emitter + 0x18u);
        if (count > 0)
        {
            const float k = fbits(0x4222F983u);
            const uint32_t d = f.at(0), u = f.at(0x10), w = f.at(0x20);
            const auto T = [&](uint32_t i) { return g.ldf(kRand + i * 4u); };
            const auto S = [&](uint32_t i) { return g.ldf(kSin + i * 4u); };
            uint32_t lastSin = 0;
            float lastTerm = 0.0f;
            do
            {
                const uint32_t i0 = (g.ld32(kI0) + 1u) & 0xFFu, i1 = (g.ld32(kI1) + 9u) & 0xFFu;
                const uint32_t j0 = (i0 + 1u) & 0xFFu, j1 = (i1 + 9u) & 0xFFu;
                const uint32_t i2 = (g.ld32(kI2) + 0x1Bu) & 0xFFu, j2 = (i2 + 0x1Bu) & 0xFFu;
                const float tj1 = T(j1), ti1 = T(i1), tj0 = T(j0), ti0 = T(i0);
                float r2 = add_s(tj0, tj1);
                float r1 = add_s(ti0, ti1);
                const float ti2 = T(i2), tj2 = T(j2);
                r1 = add_s(r1, ti2);
                g.st32(kI0, j0);
                r2 = add_s(r2, tj2);
                g.st32(kI1, j1);
                g.st32(kI2, j2);
                setReg64(ctx, 17, kRand);
                setReg64(ctx, 18, static_cast<uint64_t>(count));
                setReg64(ctx, 19, kSin);
                setReg(ctx, 7, kRand + j0 * 4u);
                setReg(ctx, 8, kRand + j1 * 4u);
                setReg(ctx, 9, j2);
                setReg(ctx, 10, j0);
                setReg(ctx, 11, j1);
                call(rdram, ctx, runtime, 0x1E9768u, {state, p, d});
                call(rdram, ctx, runtime, 0x24EC28u, {d, d, m});
                call(rdram, ctx, runtime, 0x1E7CB8u, {d, u, w});

                const int32_t a = cvtws(mul_s(abs_s(mul_s(half, r1)), k));
                const float cosA = S((static_cast<uint32_t>(a) + 0xC0u) & 0xFFu), sinA = S(static_cast<uint32_t>(a) & 0xFFu);
                float x = mul_s(g.ldf(d), sinA);
                g.stf(p + 0x10u, x);
                float y = mul_s(g.ldf(d + 4u), sinA);
                g.stf(p + 0x14u, y);
                float z = mul_s(g.ldf(d + 8u), sinA);
                g.stf(p + 0x18u, z);
                const int32_t b = cvtws(mul_s(abs_s(mul_s(r2, fbits(0x40C90E56u))), k));
                const uint32_t sb = static_cast<uint32_t>(b) & 0xFFu, cb = (static_cast<uint32_t>(b) + 0xC0u) & 0xFFu;
                const float su = mul_s(S(sb), cosA), cw = mul_s(S(cb), cosA);
                x = add_s(x, mul_s(g.ldf(w), cw));
                g.stf(p + 0x10u, x);
                y = add_s(y, mul_s(g.ldf(w + 4u), cw));
                g.stf(p + 0x14u, y);
                z = add_s(z, mul_s(g.ldf(w + 8u), cw));
                g.stf(p + 0x18u, z);
                x = add_s(x, mul_s(g.ldf(u), su));
                g.stf(p + 0x10u, x);
                y = add_s(y, mul_s(g.ldf(u + 4u), su));
                g.stf(p + 0x14u, y);
                lastTerm = mul_s(g.ldf(u + 8u), su);
                z = add_s(z, lastTerm);
                g.stf(p + 0x18u, z);
                lastSin = kSin + sb * 4u;
                --count;
                p = g.ld32(p + 0x3Cu);
            } while (count != 0);
            setReg(ctx, 2, lastSin);
            ctx->f[0] = lastTerm;
        }
    }
    std::memcpy(&ctx->r[16], s, 16 * 8);
    std::memcpy(&ctx->r[30], s + 16, 16);
    for (int i = 0; i < 4; ++i)
        ctx->f[20 + i] = g.ldf(f.at(0xD0u + 8u * i));
    setReg64(ctx, 31, g.ldu64(f.at(0x30)));
    retVoid(ctx);
}
