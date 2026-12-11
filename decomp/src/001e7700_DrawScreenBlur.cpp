// 0x1E7700 DrawScreenBlur(size): blurs the frame buffer by drawing it at half size into a work buffer and back,
// as four GS packets through 0x1E73E8(1) .. 0x1E7280(0) with registers sent by 0x1E7438(register, value):
// 1) 0x18 0, scissor 0x40 from size (+0 width, +4 height), 0x4E saved frame 0x6B34C0 | 1 << 32, 0x47, 0x14 0x261,
//    tex0 6 from the saved base 0x6B34C8 and width / 64;
// 2) frame 0x4C at (width * height rounded toward zero / 1024) | 0x80000, colour 0x80808080, prim 0x116 and
//    width / 64 sprites, each 64 pixels of the screen into 32 of the work buffer at half height;
// 3) 0x4C back to 0x6B34C8, tex0 from the work buffer (width * height / 32 | 0x20020000 | 0x600000000), 0x08 5 and
//    width / 32 sprites stretching it back;
// 4) puts back 0x4A 0, 0x4C / 0x4E / 0x42 / 0x18 / 0x40 / 0x08 from 0x6B34C8 / C0 / 3500 / D8 / E0 / F0.
// Divisions round toward zero as the original's. v0 is the last call's.
// 0xA0-byte frame: return address at +0, fp +0x10, s7..s0 at +0x20..+0x90.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E7700, DrawScreenBlur, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t size = arg(ctx, 0);
    Frame f(ctx, 0xA0);
    uint64_t s[18];
    std::memcpy(s, &ctx->r[16], 16 * 8);
    std::memcpy(s + 16, &ctx->r[30], 16);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x90u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x98u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x10), s[16]);
    g.st64(f.at(0x18), s[17]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 20, size);
    setReg(ctx, 30, 0x6B0000u);
    const auto gs = [&](uint32_t r, uint64_t v)
    {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };
    const auto x64 = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const auto trunc = [](uint32_t v, int sh) // v / 2^sh rounded toward zero
    {
        const int32_t i = static_cast<int32_t>(v);
        return (i > -1 ? i : i + ((1 << sh) - 1)) >> sh;
    };
    const auto half = [](uint32_t v) { return static_cast<uint32_t>(static_cast<int32_t>(v + (v >> 31)) >> 1); };

    const int32_t area = static_cast<int32_t>(g.ld32(size) * g.ld32(size + 4u));
    const int32_t areaR = area > -1 ? area : area + 0x1F;
    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    const uint32_t work = static_cast<uint32_t>(areaR >> 5);
    setReg64(ctx, 23, x64(work));
    gs(0x18u, 0u);
    gs(0x40u, (x64(g.ld32(size)) << 16) | (x64(g.ld32(size + 4u)) << 48));
    gs(0x4Eu, g.ld64(0x6B34C0u) | 0x100000000ull);
    gs(0x47u, 0x30002u);
    gs(0x14u, 0x261u);
    const uint32_t w = g.ld32(size);
    setReg64(ctx, 6, x64(w));
    setReg64(ctx, 7, 0x664000000ull);
    gs(6u, ((g.ld64(0x6B34C8u) & 0x1FFu) << 5) | (x64(static_cast<uint32_t>(trunc(w, 6))) << 14) | 0x664000000ull);
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    gs(0x4Cu, x64(static_cast<uint32_t>(areaR >> 10) | 0x80000u));
    gs(1u, 0x80808080u);
    gs(0u, 0x116u);
    int32_t i = 0;
    if (trunc(g.ld32(size), 6) > 0)
    {
        uint32_t u = 0x10u, u2 = 0x410u, x2 = 0x200u;
        do
        {
            gs(3u, u | 0x100000u);
            u += 0x400u;
            const uint32_t x = static_cast<uint32_t>(i) << 9;
            ++i;
            gs(5u, x64(x));
            gs(3u, u2 | (x64((g.ld32(size + 4u) << 4) + 0x10u) << 16));
            u2 += 0x400u;
            gs(5u, x2 | (x64(half(g.ld32(size + 4u)) << 4) << 16));
            x2 += 0x200u;
        } while (i < trunc(g.ld32(size), 6));
    }
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    gs(0x4Cu, g.ld64(0x6B34C8u));
    gs(6u, (x64(work) | 0x20020000u) | 0x600000000ull);
    gs(8u, 5u);
    int32_t k = 0;
    if (trunc(g.ld32(size), 5) > 0)
    {
        uint32_t u = 8u, u2 = 0x108u, x2 = 0x200u;
        do
        {
            gs(3u, u | 0x80000u);
            u += 0x100u;
            const uint32_t x = static_cast<uint32_t>(k) << 9;
            ++k;
            gs(5u, x64(x));
            gs(3u, u2 | (x64(half(g.ld32(size + 4u)) << 4) << 16));
            u2 += 0x100u;
            gs(5u, x2 | (x64(g.ld32(size + 4u) << 4) << 16));
            x2 += 0x200u;
        } while (k < trunc(g.ld32(size), 5));
    }
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    gs(0x4Au, 0u);
    gs(0x4Cu, g.ld64(0x6B34C8u));
    gs(0x4Eu, g.ld64(0x6B34C0u));
    gs(0x42u, g.ld64(0x6B3500u));
    gs(0x18u, g.ld64(0x6B34D8u));
    gs(0x40u, g.ld64(0x6B34E0u));
    gs(8u, g.ld64(0x6B34F0u));
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    std::memcpy(&ctx->r[16], s, 16 * 8);
    std::memcpy(&ctx->r[30], s + 16, 16);
    setReg64(ctx, 31, g.ldu64(f.at(0)));
    retVoid(ctx);
}
