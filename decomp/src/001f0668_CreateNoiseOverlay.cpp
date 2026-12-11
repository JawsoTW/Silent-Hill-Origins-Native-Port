// 0x1F0668 CreateNoiseOverlay(fx, mode): sets up the effect DrawNoiseOverlay (0x1F0158) plays and returns fx.
// A 0x30000-byte packet buffer from the allocator at [0x7310D0] (0x10000, 0x30000): fx+0x10 = it, +0x14 = it
// rounded up to 0x80; fx+0 = mode, +4 = 0, +8 = 0x800, +0x20 = 0, word 0x33E854 = 0; fx+0x1C = 0x247850();
// 0x247860(0xA8000). With a texture at [0x33E858]: 0x246A20(it), 0x246AF8(it, 0), 0x247788(it, fx+0x24, fx+0x28).
// 0x3215A0(0); [0x33E850] = fx; the GS frame registers 0x50..0x53 from 0x6B34C0 / C8 (0x1E73E8(1), 0x1E7438,
// 0x1E7280(0), 0x1E47E0()). Then 512 rows of 20 bytes at fx+0x2C: three random start angles (r & 0x3FF) / 1024 *
// 360 grow by 0.703125 / 1.40625 / 2.109375 per row and build a rotation (0x24B8C8 about x, y, z); the four
// corners at 0x33E860 go through it (0x24EBE8) and give u = x * 16 * 25 * s + 0x1C00, v = y * 16 * 25 * 7/6 +
// 0x1880 (s = 1, or 0.75 with the option flag +0x198 of [0x33830C]); +0 = 0, +2 = sinf(t) * 64 + 64 with t
// growing by 0.0493 (0x26C590). 0x1D8810(0); fx+0xC = 0x321000(2, 0x1F0B90, 0); 0x321DC0(2).
// 0x180-byte frame: ra at +0x90, fp +0xA0, s7..s0 at +0xB0..+0x120, f20..f29 at +0x130..+0x178.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1F0668, CreateNoiseOverlay, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fx = arg(ctx, 0), mode = arg(ctx, 1);
    Frame f(ctx, 0x180);
    const uint32_t sp = f.at(0);
    uint64_t s[16], fpSave[2];
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x120u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x128u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0xA0u), fpSave[0]);
    g.st64(f.at(0xA8u), fpSave[1]);
    g.st64(f.at(0x90u), reg64(ctx, 31));
    for (int i = 0; i < 10; ++i)
        g.stf(f.at(0x130u + 8u * i), ctx->f[20 + i]);
    setReg64(ctx, 19, fx);
    const auto gs = [&](uint32_t r, uint64_t v) {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };

    const uint32_t alloc = g.ld32(0x7310D0u);
    setReg(ctx, 2, alloc);
    call(rdram, ctx, runtime, alloc, {0x10000u, 0x30000u});
    const uint32_t buffer = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(fx + 0x10u, buffer);
    g.st32(fx + 0x14u, (buffer + 0x7Fu) & 0xFFFFFF80u);
    g.st32(fx, mode);
    g.st32(fx + 4u, 0);
    g.st32(0x33E854u, 0);
    g.st32(fx + 0x20u, 0);
    g.st32(fx + 8u, 0x800u);
    call(rdram, ctx, runtime, 0x247850u, {0xFFFFFF80u});
    g.st32(fx + 0x1Cu, static_cast<uint32_t>(reg64(ctx, 2)));
    call(rdram, ctx, runtime, 0x247860u, {0xA8000u});
    if (g.ld32(0x33E858u) != 0)
    {
        call(rdram, ctx, runtime, 0x246A20u, {g.ld32(0x33E858u)});
        call(rdram, ctx, runtime, 0x246AF8u, {g.ld32(0x33E858u), 0u});
        call(rdram, ctx, runtime, 0x247788u, {g.ld32(0x33E858u), fx + 0x24u, fx + 0x28u});
    }
    call(rdram, ctx, runtime, 0x3215A0u, {0u});
    const uint64_t frame1 = g.ld64(0x6B34C8u), frame0 = g.ld64(0x6B34C0u);
    g.st32(0x33E850u, fx);
    const uint64_t height = static_cast<uint64_t>(static_cast<int64_t>(frame1) >> 16) & 0x3Fu;
    const uint64_t width = (frame1 & 0x1FFu) << 5;
    call(rdram, ctx, runtime, 0x1E73E8u, {1u, 0x340000u});
    gs(0x50u, width | (height << 16) | ((frame0 & 0x1FFu) << 37) | (height << 48));
    gs(0x51u, 0);
    gs(0x52u, (0xE000ull << 25) | 0x200u);
    gs(0x53u, 2u);
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    call(rdram, ctx, runtime, 0x1E47E0u, {});
    float sx = fbits(0x3F800000u);
    const uint32_t option = g.ld32(g.ld32(0x33830Cu) + 0x198u);
    setReg(ctx, 4, option);
    if (option != 0)
        sx = fbits(0x3F40013Bu);
    const float sy = fbits(0x3F955555u);
    const auto angle = [&]() {
        call(rdram, ctx, runtime, 0x281D28u, {});
        const int32_t r = static_cast<int32_t>(static_cast<uint32_t>(reg64(ctx, 2)) & 0x3FFu);
        return mul_s(mul_s(cvtsw(r), fbits(0x3A800000u)), fbits(0x43B40000u));
    };
    float ax = angle();
    float ay = angle();
    float az = angle();
    float t = 0.0f;
    const float one = fbits(0x3F800000u), k16 = fbits(0x41800000u), k25 = fbits(0x41C80000u), k64 = fbits(0x42800000u);
    g.st32(f.at(0x80u), fx + 0x2Cu);
    const uint32_t axis = f.at(0x40u), corners = f.at(0x50u);
    for (uint32_t row = 0; row < 0x200u; ++row)
    {
        ax = add_s(ax, fbits(0x3F340000u));
        g.st64(axis, g.ldu64(0x6A1FA8u));
        const uint32_t axisZ = g.ld32(0x6A1FB0u);
        g.st32(axis + 8u, axisZ);
        ay = add_s(ay, fbits(0x3FB40000u));
        az = add_s(az, fbits(0x40070000u));
        t = add_s(t, fbits(0x3D490FD0u));
        setReg64(ctx, 7, g.ldu64(0x6A1FA8u));
        setReg(ctx, 8, axisZ);
        if (row != 0)
            setReg(ctx, 9, row);
        setReg(ctx, 10, 0x6A1FA8u);
        ctx->f[12] = ax;
        call(rdram, ctx, runtime, 0x24B8C8u, {sp, axis, 0u});
        g.st32(axis, 0);
        g.stf(axis + 4u, one);
        ctx->f[12] = ay;
        call(rdram, ctx, runtime, 0x24B8C8u, {sp, axis, 2u});
        g.st32(axis + 4u, 0);
        g.stf(axis + 8u, one);
        ctx->f[12] = az;
        call(rdram, ctx, runtime, 0x24B8C8u, {sp, axis, 2u});
        call(rdram, ctx, runtime, 0x24EBE8u, {corners, 0x33E860u, 4u, sp});
        const uint32_t base = g.ld32(f.at(0x80u)) + row * 0x14u;
        ctx->f[12] = t;
        g.st16(base, 0);
        setReg(ctx, 7, g.ld32(f.at(0x80u)));
        call(rdram, ctx, runtime, 0x26C590u, {});
        const float weight = add_s(mul_s(ctx->f[0], k64), k64);
        g.st16(fx + 0x2Eu + row * 0x14u, static_cast<uint16_t>(cvtws(weight)));
        ctx->f[0] = weight;
        const uint32_t us = fx + 0x30u + row * 0x14u, vs = fx + 0x38u + row * 0x14u;
        for (uint32_t c = 0; c < 4u; ++c)
        {
            const float x = g.ldf(corners + c * 0xCu), y = g.ldf(corners + 4u + c * 0xCu);
            const float u = mul_s(mul_s(mul_s(x, k16), k25), sx);
            const float v = mul_s(mul_s(mul_s(y, k16), k25), sy);
            g.st16(us + c * 2u, static_cast<uint16_t>(cvtws(u)));
            g.st16(vs + c * 2u, static_cast<uint16_t>(cvtws(v)));
            g.st16(us + c * 2u, static_cast<uint16_t>(g.ld16(us + c * 2u) + 0x1C00u));
            g.st16(vs + c * 2u, static_cast<uint16_t>(g.ld16(vs + c * 2u) + 0x1880u));
            ctx->f[0] = v;
        }
    }
    setReg(ctx, 5, fx + 0x30u + 0x1FFu * 0x14u + 8u);
    setReg(ctx, 6, corners + 0x30u);
    setReg(ctx, 7, corners + 4u + 0x30u);
    setReg(ctx, 8, 0xFFFFFFFFu);
    setReg(ctx, 9, 0x200u);
    call(rdram, ctx, runtime, 0x1D8810u, {0u});
    call(rdram, ctx, runtime, 0x321000u, {2u, 0x1F0B90u, 0u});
    g.st32(fx + 0xCu, static_cast<uint32_t>(reg64(ctx, 2)));
    call(rdram, ctx, runtime, 0x321DC0u, {2u});
    std::memcpy(&ctx->r[16], s, sizeof s);
    std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
    setReg64(ctx, 31, g.ldu64(f.at(0x90u)));
    for (int i = 0; i < 10; ++i)
        ctx->f[20 + i] = g.ldf(f.at(0x130u + 8u * i));
    ret(ctx, fx);
}
