// 0x238C68 BuildDisplayCopyPackets238C68(display) (builds the four GS packets that copy a rendered frame to the
// display buffer, at 0x7036C0 / 0x703800 / 0x703940 / 0x703A80, and stores them at display +0x3C0..+0x3CC): the video
// mode at 0x703C90 has +0 / +4 the output width / height, +0x18 / +0x1C the frame width / height, +0x20 the depth and
// +0x24 bit 1 = no field offset. Texel steps are worked out first (width * 8 / frame width + 0.5, height * 8 and
// height * 16 / frame height + 0.5, through the soft-float 0x1F8088). Each packet n: a GIF tag (0x70000013) and A+D
// tag, FRAME (from display +0x10, or +0x360 for the second field of n = 2 / 3 when field offsets are on), XYOFFSET 0,
// SCISSOR all, TEST (Z always), ZBUF (display +0x1E0, no writes), DTHE (on for 16- or 4-bit), CLAMP region (the
// output size), TEX0 (display +0x60, or +0x1D0 for odd n; width / 64 as TBW, format 0xAA8 bits, the frame's
// pointer), TEX1 0x61, PRIM 0x16 (sprite, textured, UV), RGBAQ with Q 1.0, then the sprite: UV (step, 0) and
// (width * 16 + step, height * 16 + step) as fixed-point * 2^-14 (0x1F6B40 makes the steps floats; unsigned values
// with the top bit set convert in halves), XYZ2 0 and (frame width * 16, frame height * 16 << 16), then XYOFFSET_1
// (gp - 0x7B98), FRAME (display +0x60) and ZBUF (display +0x70) back. Each packet is written back from the cache
// (0x321B90(packet, packet + 0x1BF)). Returns the last packet's address.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x238C68, BuildDisplayCopyPackets238C68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xE0);
    static const uint32_t kAt[9] = {0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30}; // s0-s7, fp
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[i < 8 ? 16 + i : 30], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    for (int k = 0; k < 3; ++k)
        g.stf(frame.at(0xC0u + 8u * k), ctx->f[20 + k]);
    auto sq = [&](uint32_t a, uint64_t lo, uint64_t hi) { st<uint64_t>(rdram, a & ~15u, lo); st<uint64_t>(rdram, (a & ~15u) + 8u, hi); };
    auto setQ = [&](int r, uint64_t lo, uint64_t hi) { std::memcpy(&ctx->r[r], &lo, 8); std::memcpy(reinterpret_cast<uint8_t *>(&ctx->r[r]) + 8, &hi, 8); };
    auto ld64 = [&](uint32_t a) { return ld<uint64_t>(rdram, a); };
    auto bits = [](float f) { uint32_t b; std::memcpy(&b, &f, 4); return b; };
    float *f = ctx->f;
    const uint32_t gp = reg(ctx, 28);
    const uint32_t sp = frame.at(0);
    const uint32_t display = reg(ctx, 4);
    const uint32_t mode = 0x703C90u;
    auto word = [&](uint32_t o) { return static_cast<int32_t>(g.ld32(mode + o)); };
    auto toInt = [&](float x) // 0x1F8088: float to int
    {
        f[12] = x;
        return static_cast<uint32_t>(call(rdram, ctx, runtime, 0x1F8088u));
    };
    auto toFloat = [&](uint32_t u) // 0x1F6B40: unsigned int to float
    {
        setReg64(ctx, 4, u);
        call(rdram, ctx, runtime, 0x1F6B40u);
        return f[0];
    };

    f[21] = 8.0f;
    f[20] = 0.5f;
    f[22] = fbits(0x38800000u); // 2^-14
    f[12] = cvtsw(word(0));
    f[0] = cvtsw(word(0x18));
    g.st32(sp, toInt(add_s(div_s(mul_s(f[12], f[21]), f[0]), f[20])));
    f[12] = cvtsw(word(4));
    f[0] = cvtsw(word(0x1C));
    g.st32(sp + 0x10u, toInt(add_s(div_s(mul_s(f[12], f[21]), f[0]), f[20])));
    f[0] = 16.0f;
    f[12] = cvtsw(word(4));
    f[1] = cvtsw(word(0x1C));
    const uint32_t step16 = toInt(add_s(div_s(mul_s(f[12], f[0]), f[1]), f[20]));

    static const uint32_t kPacket[4] = {0x7036C0u, 0x703800u, 0x703940u, 0x703A80u};
    // an unsigned value as a float, scaled by 2^-14 (cvt.s.w on a halved value when the top bit is set)
    auto fixed = [&](uint32_t v)
    {
        if (static_cast<int32_t>(v) >= 0)
            f[0] = mul_s(cvtsw(static_cast<int32_t>(v)), f[22]);
        else
        {
            f[0] = cvtsw(static_cast<int32_t>((v >> 1) | (v & 1u)));
            f[0] = add_s(f[0], f[0]);
            f[0] = mul_s(f[0], f[22]);
        }
        return bits(f[0]);
    };
    for (uint32_t n = 0; n < 4; ++n)
    {
        const uint32_t p = kPacket[n];
        const bool field = (g.ld32(mode + 0x24u) & 2u) == 0 && ((n >> 1) & 1u) != 0;
        sq(p, 0x70000013u, 0);
        sq(p + 0x10u, 0x1000000000008012ull, 0xEu); // A+D
        const uint32_t frameAt = display + (field ? 0x360u : 0x10u);
        const uint64_t fbp = static_cast<uint64_t>(static_cast<int64_t>(ld64(frameAt) << 17) >> 32);
        const uint64_t fr = sext(((static_cast<uint32_t>(fbp) & 0x1Fu) << 24) |
                                 (static_cast<uint32_t>(word(0x18) >> 6) << 16)) | (g.ld32(frameAt) & 0x1FFu);
        sq(p + 0x20u, fr, 0x4Cu);
        sq(p + 0x30u, 0, 0x18u);
        sq(p + 0x40u, 0x7FFF00007FFF0000ull, 0x40u);
        sq(p + 0x50u, 0x30000u, 0x47u);
        const uint64_t z = ld64(display + 0x1E0u);
        sq(p + 0x60u, (((z >> 24) & 0xFu) << 24) | (z & 0x1FFu) | 0x100000000ull, 0x4Eu);
        const int32_t depth = word(0x20);
        sq(p + 0x70u, (depth == 0x10 || depth == 4) ? 1u : 0u, 0x45u);
        const uint64_t clamp = (static_cast<uint64_t>(static_cast<int64_t>(word(4)) - 1) << 34) |
                               (static_cast<uint64_t>(static_cast<int64_t>(word(0)) - 1) << 14) | 0xAu;
        sq(p + 0x80u, clamp, 8u);
        const uint64_t t = ld64(display + ((n & 1u) ? 0x1D0u : 0x60u));
        const uint64_t tbw = static_cast<uint32_t>((static_cast<uint32_t>(word(0)) >> 6) << 14);
        const uint64_t tex0 = (static_cast<uint64_t>(sext(static_cast<uint32_t>((t >> 24) & 0x3Fu))) << 20) |
                              tbw | 0xAA8000000ull | sext(static_cast<uint32_t>(t & 0x1FFu) << 5);
        sq(p + 0x90u, tex0, 6u);
        sq(p + 0xA0u, 0x61u, 0x14u);
        sq(p + 0xB0u, 0x16u, 0);
        sq(p + 0xC0u, 0x3F80000000000000ull, 1u);

        f[20] = f[22];
        f[0] = mul_s(toFloat(g.ld32(sp)), f[20]);
        const uint32_t s0 = bits(f[0]);
        f[0] = mul_s(toFloat(field ? step16 : g.ld32(sp + 0x10u)), f[20]);
        const uint32_t t0 = bits(f[0]);
        sq(p + 0xD0u, (static_cast<uint64_t>(t0) << 32) | s0, 2u); // UV
        sq(p + 0xE0u, 0, 5u);
        const uint32_t u1 = fixed((static_cast<uint32_t>(word(0)) << 4) + g.ld32(sp));
        const uint32_t v1 = fixed((static_cast<uint32_t>(word(4)) << 4) + (field ? step16 : g.ld32(sp + 0x10u)));
        sq(p + 0xF0u, (static_cast<uint64_t>(v1) << 32) | u1, 2u);
        sq(p + 0x100u, sext((static_cast<uint32_t>(word(0x1C)) << 20) | (static_cast<uint32_t>(word(0x18)) << 4)), 5u);
        sq(p + 0x110u, ld64(gp - 0x7B98u), 0x18u);
        sq(p + 0x120u, ld64(display + 0x60u), 0x4Cu);
        const uint64_t zb = ld64(display + 0x70u);
        sq(p + 0x130u, zb, 0x4Eu);
        setReg64(ctx, 6, sext(p + 0x110u));
        setReg64(ctx, 7, sext(p + 0x120u));
        setQ(8, zb, 0x4Eu);
        setReg64(ctx, 9, 0x4Eu);
        call(rdram, ctx, runtime, 0x321B90u, {p, p + 0x1BFu}); // write the packet back from the cache
    }
    for (uint32_t n = 0; n < 4; ++n)
        g.st32(display + 0x3C0u + 4u * n, kPacket[n]);

    for (int i = 0; i < 9; ++i)
        std::memcpy(&ctx->r[i < 8 ? 16 + i : 30], &rdram[frame.at(kAt[i])], 16);
    for (int k = 0; k < 3; ++k)
        f[20 + k] = g.ldf(frame.at(0xC0u + 8u * k));
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x20)));
    ret(ctx, kPacket[3]);
}
