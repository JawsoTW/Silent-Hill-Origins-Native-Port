// 0x1E6C70 DrawScreenNoise(fx, f12 amount, shake): screen-space noise / flash pass drawn as 32-pixel GS sprite strips.
// 0x246AF8(fx+0x10, 0); a positive amount picks a new random offset fx+8 / +0xC (0x281D28 & 0x7FF). Pass 1
// (0x1E73E8(1)): frame from 0x6B34C8 with mask 0xFF << 56, scissor (fx+0, fx+4), test, alpha (fx+0x24 / 7), colour
// from fx+0x20 (7 bits per channel, top bit set); strips of 512 texels over fx+0 / 32 columns; then the saved
// registers 0x6B34D8 / 0x6B3500 / 0x6B34C8 come back and 0x1E7280(0). shake: 0x1E6640(fx) and 0x168458(amount),
// else 0x168458(0). While fx+0x14 > 0 a flash pass follows: alpha min(fx+0x14 >> 8, 0x80), colour 0x805A5A5A, the
// same strips, then alpha / 2 with strips at a new random offset (256 texels a step); fx+0x14 then drops by 0x333
// (down to 0), returned. 0xB0-byte frame: ra at +0, fp +0x10, s7..s0 at +0x20..+0x90, f20 at +0xA0.

#include "upper_fpu.h"

PS2X_DECOMP(0x1E6C70, DrawScreenNoise, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fx = arg(ctx, 0), shake = arg(ctx, 2);
    const float amount = ctx->f[12];
    Frame f(ctx, 0xB0);
    uint64_t s[16], fpSave[2];
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x90u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x98u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x10u), fpSave[0]);
    g.st64(f.at(0x18u), fpSave[1]);
    g.st64(f.at(0), reg64(ctx, 31));
    g.stf(f.at(0xA0u), ctx->f[20]);
    setReg64(ctx, 18, fx);
    const auto gs = [&](uint32_t r, uint64_t v) {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const auto columns = [&]() { return static_cast<int32_t>(g.ld32(fx)) / 32; };
    const auto scissor = [&]() { gs(0x40u, (sx(g.ld32(fx)) << 16) | (sx(g.ld32(fx + 4u)) << 48)); };
    const auto strips = [&]() {
        uint32_t right = 0x200u;
        for (int32_t k = 0; k < columns(); ++k, right += 0x200u)
        {
            const uint32_t left = static_cast<uint32_t>(k) << 9;
            gs(3u, sx(left + g.ld32(fx + 8u)) | (sx(g.ld32(fx + 0xCu)) << 16));
            gs(5u, sx(left));
            gs(3u, sx(right + g.ld32(fx + 8u)) | (sx((g.ld32(fx + 4u) << 4) + g.ld32(fx + 0xCu)) << 16));
            gs(5u, sx(right) | (sx(g.ld32(fx + 4u) << 4) << 16));
        }
        // a0 as the loop leaves it: the last width test, or the width itself when no strip was drawn
        const uint32_t width = g.ld32(fx);
        if (right != 0x200u)
            setReg(ctx, 4, static_cast<int32_t>(width) > -1 ? 1u : 0u);
        else
            setReg(ctx, 4, width);
    };

    call(rdram, ctx, runtime, 0x246AF8u, {g.ld32(fx + 0x10u), 0u});
    if (lt_s(0.0f, amount))
    {
        call(rdram, ctx, runtime, 0x281D28u, {});
        g.st32(fx + 8u, static_cast<uint32_t>(reg64(ctx, 2)) & 0x7FFu);
        call(rdram, ctx, runtime, 0x281D28u, {});
        g.st32(fx + 0xCu, static_cast<uint32_t>(reg64(ctx, 2)) & 0x7FFu);
    }
    const uint32_t alpha = static_cast<uint32_t>(g.ld8(fx + 0x24u)) / 7u;
    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    gs(0x4Cu, static_cast<uint64_t>(g.ld32(0x6B34C8u)) | (~0ull << 56));
    gs(0x18u, 0);
    scissor();
    gs(0x4Eu, g.ld64(0x6B34C0u) | (0x8000ull << 17));
    gs(0x42u, (static_cast<uint64_t>(alpha) << 32) | 0x64u);
    gs(0x47u, 0x30002u);
    gs(8u, 0);
    gs(0x14u, 0x241u);
    gs(0u, 0x156u);
    gs(1u, 0x80808080u);
    const uint32_t colour = g.ld32(fx + 0x20u);
    setReg64(ctx, 6, 0x80000000u);
    gs(1u, ((colour >> 1) & 0x7Fu) | (static_cast<uint64_t>((colour >> 9) & 0x7Fu) << 8) |
               (static_cast<uint64_t>((colour >> 17) & 0x7Fu) << 16) | 0x80000000u);
    strips();
    gs(0x18u, g.ld64(0x6B34D8u));
    gs(0x42u, g.ld64(0x6B3500u));
    gs(0x4Cu, g.ld64(0x6B34C8u));
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    setReg64(ctx, 5, g.ld64(0x6B34C8u));
    if (shake != 0)
    {
        call(rdram, ctx, runtime, 0x1E6640u, {fx});
        ctx->f[12] = amount;
        call(rdram, ctx, runtime, 0x168458u, {});
    }
    else
    {
        ctx->f[12] = 0.0f;
        call(rdram, ctx, runtime, 0x168458u, {});
    }
    if (static_cast<int32_t>(g.ld32(fx + 0x14u)) > 0)
    {
        call(rdram, ctx, runtime, 0x246AF8u, {g.ld32(fx + 0x10u), 0u});
        int32_t flash = static_cast<int32_t>(g.ld32(fx + 0x14u)) >> 8;
        if (!(flash < 0x81))
            flash = 0x80;
        call(rdram, ctx, runtime, 0x1E73E8u, {1u, 0x80u});
        gs(0x18u, 0);
        scissor();
        gs(0x4Eu, g.ld64(0x6B34C0u) | (0x8000ull << 17));
        gs(0x42u, (static_cast<uint64_t>(static_cast<uint32_t>(flash)) << 32) | 0x64u);
        gs(0x47u, 0x30002u);
        gs(0x14u, 0x241u);
        gs(0u, 0x156u);
        gs(1u, 0x805A5A5Au);
        strips();
        call(rdram, ctx, runtime, 0x281D28u, {});
        const uint32_t u0 = static_cast<uint32_t>(reg64(ctx, 2)) & 0x7FFu;
        call(rdram, ctx, runtime, 0x281D28u, {});
        const uint32_t v0 = static_cast<uint32_t>(reg64(ctx, 2)) & 0x7FFu;
        gs(0x42u, (static_cast<uint64_t>(static_cast<uint32_t>(flash >> 1)) << 32) | 0x64u);
        uint32_t a = u0, b = u0 + 0x100u, right = 0x200u;
        for (int32_t k = 0; k < columns(); ++k, right += 0x200u)
        {
            gs(3u, sx(a) | (static_cast<uint64_t>(v0) << 16));
            a += 0x100u;
            gs(5u, sx(static_cast<uint32_t>(k) << 9));
            gs(3u, sx(b) | (sx((g.ld32(fx + 4u) << 3) + v0) << 16));
            b += 0x100u;
            gs(5u, sx(right) | (sx(g.ld32(fx + 4u) << 4) << 16));
        }
        gs(0x18u, g.ld64(0x6B34D8u));
        gs(0x42u, g.ld64(0x6B3500u));
        call(rdram, ctx, runtime, 0x1E7280u, {0u});
    }
    else
        setReg(ctx, 5, 0);
    const uint32_t left = g.ld32(fx + 0x14u) - 0x333u;
    g.st32(fx + 0x14u, left);
    if (static_cast<int32_t>(left) <= 0)
        g.st32(fx + 0x14u, 0);
    std::memcpy(&ctx->r[16], s, sizeof s);
    std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
    setReg64(ctx, 31, g.ldu64(f.at(0)));
    ctx->f[20] = g.ldf(f.at(0xA0u));
    ret(ctx, left);
}
