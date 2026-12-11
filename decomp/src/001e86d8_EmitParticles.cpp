// 0x1E86D8 EmitParticles(emitter, matrix, a2, state): (re)starts the emitter's particles from the current frame of
// its animation. Frame index = state+0x12C * 24 (cvt.w.s), taken as the last frame when negative or past the end;
// frame = anim->frames[index] with anim = state+4 -> +8 table [state+8]. Calls 0x1EC058(state, index, a2). When
// the table entry [state+0xC] has a +0x14 word, 0x24B9F0(sp, a2) makes a second matrix.
// Each of the emitter's +0x1C particles (list from +0x18, next at +0x3C) gets, with r = the sum of three entries
// of the random table at 0x33A230 (indices at 0x33A630 / 34 / 38 stepped by 1, 9, 0x1B, & 0xFF):
// its +0x10 vector scaled by frame+0xC + frame+0x10 * r and transformed (0x24EC28 by matrix, then 0x24EBA8 and
// 0x24EC28 by the second matrix when there is one); +0xC = (frame+0x14 + frame+0x18 * r) * state+0x130;
// +0x2C = (frame+0x1C + frame+0x20 * r) * 0.0174533 (degrees to radians); +0x28 = frame+4 + r * frame+8;
// +0x1C, +0x24 = 0; +0x20 = emitter+0x44 + r2 * emitter+0x48 (r2 a second random sum).
// v0 = 0x340000 without particles, else the address of the last random entry used; f0 = the last +0x20.
// 0x100-byte frame: second matrix at +0, emitter / matrix / flag at +0x40 / +0x44 / +0x48, return address +0x50,
// fp +0x60, s7..s0 at +0x70..+0xE0, f20 +0xF0, f21 +0xF8.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1E86D8, EmitParticles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kRand = 0x33A230u, kI0 = 0x33A630u, kI1 = 0x33A634u, kI2 = 0x33A638u;
    const uint32_t a2 = arg(ctx, 2), state = arg(ctx, 3);
    Frame f(ctx, 0x100);
    uint64_t s[18];
    std::memcpy(s, &ctx->r[16], 16 * 8);
    std::memcpy(s + 16, &ctx->r[30], 16);
    const uint32_t slotOff[8] = {0xE0u, 0xD0u, 0xC0u, 0xB0u, 0xA0u, 0x90u, 0x80u, 0x70u};
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(slotOff[i]), s[2 * i]);
        g.st64(f.at(slotOff[i] + 8u), s[2 * i + 1]);
    }
    g.st64(f.at(0x60), s[16]);
    g.st64(f.at(0x68), s[17]);
    g.st64(f.at(0x50), reg64(ctx, 31));
    g.stf(f.at(0xF8), ctx->f[21]);
    g.stf(f.at(0xF0), ctx->f[20]);
    g.st32(f.at(0x40), arg(ctx, 0));
    g.st32(f.at(0x44), arg(ctx, 1));
    setReg64(ctx, 19, a2);
    setReg64(ctx, 20, state);

    const int32_t want = cvtws(mul_s(g.ldf(state + 0x12Cu), fbits(0x41C00000u)));
    const uint32_t anim = g.ld32((g.ld32(state + 8u) << 2) + g.ld32(g.ld32(state + 4u) + 8u));
    int32_t index = want;
    if (want < 0 || static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1 < want)
        index = static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1;
    const uint32_t frame = g.ld32((static_cast<uint32_t>(index) << 2) + g.ld32(anim + 0x18u));
    setReg64(ctx, 18, frame);
    call(rdram, ctx, runtime, 0x1EC058u, {state, static_cast<uint32_t>(index), a2});

    const uint32_t emitter = g.ld32(f.at(0x40));
    const uint32_t table = g.ld32(g.ld32(state + 4u) + 8u);
    int32_t count = static_cast<int32_t>(g.ld32(emitter + 0x1Cu));
    const uint32_t entry = g.ld32((g.ld32(state + 0xCu) << 2) + table);
    uint32_t p = g.ld32(g.ld32(f.at(0x40)) + 0x18u);
    const uint32_t twoMatrices = g.ld32(entry + 0x14u);
    g.st32(f.at(0x48), twoMatrices);
    if (twoMatrices != 0)
        call(rdram, ctx, runtime, 0x24B9F0u, {f.at(0), a2});
    setReg(ctx, 2, 0x340000u);
    if (count > 0)
    {
        // r = three entries of the random table, the indices stepped and stored back
        uint32_t last = 0;
        const auto random3 = [&]() -> float
        {
            const uint32_t i0 = (g.ld32(kI0) + 1u) & 0xFFu, i1 = (g.ld32(kI1) + 9u) & 0xFFu;
            const uint32_t i2 = (g.ld32(kI2) + 0x1Bu) & 0xFFu;
            const float r0 = g.ldf(kRand + i0 * 4u), r1 = g.ldf(kRand + i1 * 4u);
            g.st32(kI0, i0);
            const float r01 = add_s(r0, r1);
            const float r2 = g.ldf(kRand + i2 * 4u);
            g.st32(kI1, i1);
            g.st32(kI2, i2);
            last = kRand + i2 * 4u;
            return add_s(r01, r2);
        };
        float out20 = 0.0f;
        do
        {
            const float r = random3();
            const float scale = add_s(g.ldf(frame + 0xCu), mul_s(g.ldf(frame + 0x10u), r));
            const float spin = add_s(g.ldf(frame + 0x1Cu), mul_s(g.ldf(frame + 0x20u), r));
            const float vx = g.ldf(p + 0x10u), vy = g.ldf(p + 0x14u), vz = g.ldf(p + 0x18u);
            g.stf(p + 0x10u, mul_s(vx, scale));
            g.stf(p + 0x14u, mul_s(vy, scale));
            g.stf(p + 0x18u, mul_s(vz, scale));
            setReg64(ctx, 16, p + 0x10u);
            setReg64(ctx, 17, p);
            call(rdram, ctx, runtime, 0x24EC28u, {p + 0x10u, p + 0x10u, g.ld32(f.at(0x44))});
            if (g.ld32(f.at(0x48)) != 0)
            {
                call(rdram, ctx, runtime, 0x24EBA8u, {p, p, f.at(0)});
                call(rdram, ctx, runtime, 0x24EC28u, {p + 0x10u, p + 0x10u, f.at(0)});
            }
            --count;
            const float speed = mul_s(add_s(g.ldf(frame + 0x14u), mul_s(g.ldf(frame + 0x18u), r)),
                                      g.ldf(state + 0x130u));
            g.st32(p + 0x24u, 0u);
            g.stf(p + 0xCu, speed);
            const float life = add_s(g.ldf(frame + 4u), mul_s(r, g.ldf(frame + 8u)));
            g.stf(p + 0x2Cu, mul_s(spin, fbits(0x3C8E8A72u)));
            g.st32(p + 0x1Cu, 0u);
            g.stf(p + 0x28u, life);
            const float r2 = random3();
            const uint32_t e = g.ld32(f.at(0x40));
            out20 = add_s(g.ldf(e + 0x44u), mul_s(r2, g.ldf(e + 0x48u)));
            g.stf(p + 0x20u, out20);
            p = g.ld32(p + 0x3Cu);
        } while (count != 0);
        setReg(ctx, 2, last);
        ctx->f[0] = out20;
    }
    std::memcpy(&ctx->r[16], s, 16 * 8);
    std::memcpy(&ctx->r[30], s + 16, 16);
    ctx->f[21] = g.ldf(f.at(0xF8));
    ctx->f[20] = g.ldf(f.at(0xF0));
    setReg64(ctx, 31, g.ldu64(f.at(0x50)));
    retVoid(ctx);
}
