// 0x1E93F8 EmitMeshParticles(emitter, matrix, a2, state): the mesh-vertex sibling of EmitConeParticles (0x1E9930).
// Frame index = state+0x12C * 24 (last frame when negative or past the end), half-angle = frame+0 / 2 in radians.
// 0x1EC058(state) == 0: returns 0. For each of the emitter's +0x1C particles (list from +0x18, next +0x3C), with
// r1 / r2 two random sums from the table at 0x33A230 (indices at 0x33A630 / 34 / 38 stepped by 1, 9, 0x1B twice):
// a random vertex of the animation (0x281D28() % anim+0x30, 0x18-byte vertices from anim+0x34) is transformed by
// matrix into the particle (0x24EBA8(particle, vertex, matrix)), its normal at vertex+0xC (maybe unaligned) copied
// to sp, and 0x1E7CB8(&n, &u, &w) gives two axes. Then, with the sine table at 0x339E30 (cosine = +0xC0 entries),
// a = |half-angle * r1| * 256/2π, b = |r2 * 2π| * 256/2π: particle+0x10 = n sin a + (w cos b + u sin b) cos a.
// v0 = the 0x1EC058 result without particles, else the last sine entry's address; f0 = the last u * sin b term.
// 0x100-byte frame: n / u / w at +0 / +0x10 / +0x20, matrix +0x30, return address +0x40, fp +0x50,
// s7..s0 at +0x60..+0xD0, f20..f23 at +0xE0..+0xF8.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1E93F8, EmitMeshParticles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kRand = 0x33A230u, kSin = 0x339E30u, kI0 = 0x33A630u, kI1 = 0x33A634u, kI2 = 0x33A638u;
    const uint32_t emitter = arg(ctx, 0), state = arg(ctx, 3);
    Frame f(ctx, 0x100);
    uint64_t s[18];
    std::memcpy(s, &ctx->r[16], 16 * 8);
    std::memcpy(s + 16, &ctx->r[30], 16);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xD0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xD8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x50), s[16]);
    g.st64(f.at(0x58), s[17]);
    g.st64(f.at(0x40), reg64(ctx, 31));
    for (int i = 0; i < 4; ++i)
        g.stf(f.at(0xE0u + 8u * i), ctx->f[20 + i]);
    g.st32(f.at(0x30), arg(ctx, 1));
    setReg64(ctx, 16, emitter);

    const int32_t want = cvtws(mul_s(g.ldf(state + 0x12Cu), fbits(0x41C00000u)));
    const uint32_t anim = g.ld32((g.ld32(state + 8u) << 2) + g.ld32(g.ld32(state + 4u) + 8u));
    setReg64(ctx, 22, anim);
    int32_t index = want;
    if (want < 0 || static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1 < want)
        index = static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1;
    const uint32_t frame = g.ld32((static_cast<uint32_t>(index) << 2) + g.ld32(anim + 0x18u));
    const float half = mul_s(mul_s(g.ldf(frame), fbits(0x3F000000u)), fbits(0x3C8E8A72u));
    call(rdram, ctx, runtime, 0x1EC058u, {state});
    if (reg64(ctx, 2) != 0)
    {
        int32_t count = static_cast<int32_t>(g.ld32(emitter + 0x1Cu));
        uint32_t p = g.ld32(emitter + 0x18u);
        const uint32_t verts = g.ld32(anim + 0x30u);
        if (count > 0)
        {
            const float k = fbits(0x4222F983u);
            const uint32_t n = f.at(0), u = f.at(0x10), w = f.at(0x20);
            const auto T = [&](uint32_t i) { return g.ldf(kRand + i * 4u); };
            const auto S = [&](uint32_t i) { return g.ldf(kSin + i * 4u); };
            uint32_t lastSin = 0;
            float lastTerm = 0.0f;
            do
            {
                const uint32_t i2 = (g.ld32(kI2) + 0x1Bu) & 0xFFu, i0 = (g.ld32(kI0) + 1u) & 0xFFu;
                const uint32_t i1 = (g.ld32(kI1) + 9u) & 0xFFu;
                const uint32_t j0 = (i0 + 1u) & 0xFFu, j1 = (i1 + 9u) & 0xFFu, j2 = (i2 + 0x1Bu) & 0xFFu;
                float r1 = add_s(T(i0), T(i1));
                float r2 = add_s(T(j0), T(j1));
                r1 = add_s(r1, T(i2));
                g.st32(kI0, j0);
                r2 = add_s(r2, T(j2));
                g.st32(kI2, j2);
                g.st32(kI1, j1);
                setReg64(ctx, 17, p);
                setReg64(ctx, 18, kRand);
                setReg64(ctx, 19, static_cast<uint64_t>(count));
                setReg64(ctx, 20, kSin);
                setReg64(ctx, 21, verts);
                setReg(ctx, 4, kRand + i2 * 4u);
                setReg(ctx, 5, 0x340000u);
                setReg(ctx, 6, kRand + j1 * 4u);
                setReg(ctx, 7, j2);
                setReg(ctx, 8, j0);
                setReg(ctx, 9, j1);
                call(rdram, ctx, runtime, 0x281D28u);
                // a zero vertex count traps in the original (break 7 after divu); not reached in the tests
                const uint32_t pick = verts != 0 ? reg(ctx, 2) % verts : reg(ctx, 2);
                const uint32_t vtx = g.ld32(anim + 0x34u) + pick * 0x18u;
                setReg64(ctx, 16, vtx);
                call(rdram, ctx, runtime, 0x24EBA8u, {p, vtx, g.ld32(f.at(0x30))});
                uint8_t nb[8];
                for (uint32_t i = 0; i < 8; ++i)
                    nb[i] = g.ld8(vtx + 0xCu + i);
                const uint32_t nz = g.ld32(vtx + 0x14u);
                for (uint32_t i = 0; i < 8; ++i)
                    g.st8(n + i, nb[i]);
                g.st32(n + 8u, nz);
                call(rdram, ctx, runtime, 0x1E7CB8u, {n, u, w});

                const int32_t a = cvtws(mul_s(abs_s(mul_s(half, r1)), k));
                const float cosA = S((static_cast<uint32_t>(a) + 0xC0u) & 0xFFu), sinA = S(static_cast<uint32_t>(a) & 0xFFu);
                float x = mul_s(g.ldf(n), sinA);
                g.stf(p + 0x10u, x);
                float y = mul_s(g.ldf(n + 4u), sinA);
                g.stf(p + 0x14u, y);
                float z = mul_s(g.ldf(n + 8u), sinA);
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
        ctx->f[20 + i] = g.ldf(f.at(0xE0u + 8u * i));
    setReg64(ctx, 31, g.ldu64(f.at(0x40)));
    retVoid(ctx);
}
