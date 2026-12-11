// 0x1F0158 DrawNoiseOverlay(fx): one frame of a full-screen GS effect built straight in a GS packet.
// 0x1EFFA8(fx); flips the byte 0x6B4130 and the word 0x33E854 (frame base 0x735120 when the byte is now set, else
// 0x735290); fx+4 counts frames, fx+8 drops by 0x22 down to 0. 0x1E73B8(fx+0x14), 0x1E73E8(0) open the packet and
// 0x1E7438(reg, 64-bit value) writes the registers: frame, test, scissor/texture setup from 0x6B34C0, a fade strip
// (alpha (fx+8 >> 4)) and, for mode fx+0 == 2, a second strip with two random heights ((r³ & 0x3FF) * 41 >> 10 via
// 0x281D28). Mode 2 also steps fx+0x20 by 0x333 for 0x1E4888. 0x1E47A0(frame). Other modes draw two 12-point fans
// (corners at 0x33E890 / 0x33E8F0, uv from fx+0x30 / +0x38 rows of frame (fx+4 & 0x1FF) * 20) with alpha
// ((fx+4 - 0xB4) * 256 / 60 clamped to 0..256) / 2 and the fx+0x2E weight. 0x1E7280(1), 0x1E73D0(),
// 0x3215D0(0), then the packet is kicked by hand: 0x1000E010 = 2, 0x10009020 = 0, 0x10009030 = fx+0x14,
// 0x10009000 = 0x145. 0xB0-byte frame: ra at +0x10, fp +0x20, s7..s0 at +0x30..+0xA0; locals at +0 / +4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F0158, DrawNoiseOverlay, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fx = arg(ctx, 0);
    Frame f(ctx, 0xB0);
    uint64_t s[16], fpSave[2];
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xA0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xA8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x20u), fpSave[0]);
    g.st64(f.at(0x28u), fpSave[1]);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    setReg64(ctx, 20, fx);
    call(rdram, ctx, runtime, 0x1EFFA8u, {fx});
    const auto gs = [&](uint32_t r, uint64_t v) {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };
    const uint8_t flip = g.ld8(0x6B4130u) ^ 1u;
    const uint32_t word = g.ld32(0x33E854u) ^ 1u;
    g.st8(0x6B4130u, flip);
    g.st32(0x33E854u, word);
    const uint64_t frame = g.ld64(flip != 0 ? 0x735120u : 0x735290u);
    g.st32(fx + 4u, g.ld32(fx + 4u) + 1u);
    const int32_t fade = static_cast<int32_t>(g.ld32(fx + 8u)) - 0x22;
    g.st32(fx + 8u, static_cast<uint32_t>(fade));
    if (fade <= 0)
        g.st32(fx + 8u, 0);
    setReg(ctx, 5, 0x340000u);
    call(rdram, ctx, runtime, 0x1E73B8u, {g.ld32(fx + 0x14u)});
    call(rdram, ctx, runtime, 0x1E73E8u, {0u});
    gs(0x4Cu, frame);
    gs(0x18u, 0);
    gs(0x40u, ((0xE000ull << 31) | 0x8000u) << 10);
    gs(0x4Eu, g.ld64(0x6B34C0u) | (0x8000ull << 17));
    gs(0x42u, 0x44u);
    gs(0x47u, 0x30002u);
    gs(0x14u, 0x261u);
    gs(0x6u, ((g.ld64(0x6B34C0u) & 0x1FFu) << 5) | (((0x9900ull << 16) | 0x8000u) << 2));
    gs(0x42u, (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(fx + 8u))) >> 4) << 32) | 0xA8u);
    gs(0x47u, 0x30002u);
    gs(0x14u, 0x241u);
    gs(0u, 0x156u);
    gs(1u, 0x80808080u);
    gs(3u, 0x70000u);
    gs(5u, 0);
    gs(3u, 0x1C072000u);
    gs(5u, 0x1C002000u);
    const uint32_t mode = g.ld32(fx);
    if (mode == 2u)
    {
        const auto height = [&]() {
            call(rdram, ctx, runtime, 0x281D28u, {});
            int32_t v = static_cast<int32_t>(static_cast<uint32_t>(reg64(ctx, 2)) & 0x3FFu);
            v = (v * v) >> 10;
            v = static_cast<int32_t>(static_cast<uint32_t>(v) * static_cast<uint32_t>(v)) >> 10;
            return static_cast<int32_t>(static_cast<uint32_t>(v) * 0x29u) >> 10;
        };
        const int32_t top = height();
        const int32_t bottom = 0x1C0 - height();
        gs(0x42u, 0x44u);
        gs(1u, 0x50808080u);
        gs(3u, static_cast<uint64_t>(static_cast<int64_t>(top * 16 + 7)) << 16);
        gs(5u, 0);
        gs(3u, (static_cast<uint64_t>(static_cast<int64_t>(bottom * 16 + 7)) << 16) | 0x2000u);
        gs(5u, 0x1C002000u);
        if (g.ld32(fx) == mode)
        {
            const uint32_t step = g.ld32(fx + 0x20u) + 0x333u;
            g.st32(fx + 0x20u, step);
            call(rdram, ctx, runtime, 0x1E4888u, {step});
        }
    }
    setReg64(ctx, 4, frame);
    call(rdram, ctx, runtime, 0x1E47A0u, {});
    if (g.ld32(fx) != 2u)
    {
        int32_t alpha = static_cast<int32_t>(static_cast<uint32_t>(g.ld32(fx + 4u) - 0xB4u) << 8) / 0x3C;
        if (!(alpha < 0x101))
            alpha = 0x100;
        const bool positive = -1 < alpha;
        if (!positive)
            alpha = 0;
        const uint64_t texture = (static_cast<uint64_t>(g.ld32(fx + 0x24u)) << 32) | g.ld32(fx + 0x28u);
        g.st32(f.at(4u), fx + 0x2Eu);
        setReg(ctx, 6, positive ? 1u : 0u);
        setReg64(ctx, 7, g.ld32(fx + 0x28u));
        setReg(ctx, 8, 0x100u);
        gs(6u, texture);
        gs(8u, 0);
        gs(0u, 0x1D3u);
        gs(0x42u, 0x48u);
        gs(1u, (static_cast<uint64_t>(static_cast<int64_t>(alpha >> 1)) << 24) | 0x404040u);
        const uint32_t row = g.ld32(fx + 4u) & 0x1FFu;
        const uint32_t rowOff = row * 0x14u;
        g.st32(f.at(0), row);
        const auto fan = [&](uint32_t corners) {
            for (uint32_t k = 0; k < 12u; ++k)
            {
                const uint32_t e = corners + k * 8u;
                const uint32_t off = (g.ld32(e + 4u) << 1) + rowOff;
                const uint64_t xy = (static_cast<uint64_t>(g.ld16(e + 2u) >> 4) << 16) | (g.ld16(e) >> 4);
                const uint32_t u = g.ld16(fx + 0x30u + off), v = g.ld16(fx + 0x38u + off);
                setReg(ctx, 6, fx + 0x38u + off);
                gs(3u, xy);
                gs(5u, (static_cast<uint64_t>(v) << 16) | u);
            }
        };
        fan(0x33E890u);
        const uint32_t weight = g.ld16(g.ld32(f.at(4u)) + g.ld32(f.at(0)) * 0x14u);
        const int32_t a2 = static_cast<int32_t>(weight * static_cast<uint32_t>(alpha)) >> 9;
        gs(1u, (static_cast<uint64_t>(static_cast<int64_t>(a2)) << 24) | 0x404040u);
        fan(0x33E8F0u);
    }
    call(rdram, ctx, runtime, 0x1E7280u, {1u});
    call(rdram, ctx, runtime, 0x1E73D0u, {});
    call(rdram, ctx, runtime, 0x3215D0u, {0u});
    const uint32_t packet = g.ld32(fx + 0x14u);
    g.st32(0x1000E010u, 2u);
    g.st32(0x10009020u, 0u);
    g.st32(0x10009030u, packet);
    g.st32(0x10009000u, 0x145u);
    setReg(ctx, 4, 2u);
    setReg(ctx, 5, packet);
    setReg(ctx, 3, 0x145u);
    setReg(ctx, 2, 0x10009000u);
    std::memcpy(&ctx->r[16], s, sizeof s);
    std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
    setReg64(ctx, 31, g.ldu64(f.at(0x10u)));
    retVoid(ctx);
}
