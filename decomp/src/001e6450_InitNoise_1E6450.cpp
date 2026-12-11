// 0x1E6450 InitNoise_1E6450(noise, w, h): +0 = w, +4 = h, +0x28 = 0x1E73E8(0); sets draw registers 0x1E7438(0,
// 0x156), (1, 0x80808080), and for each 32-pixel column k (w / 32, rounded toward zero) the pairs (3, 8 + 0x200k |
// 0x80000), (5, 0x200k), (3, 0x208 + 0x200k | (16h + 8) << 16), (5, 0x200 + 0x200k | 16h << 16); 0x1E7280(0). Then
// +0x10 = a 128x128 texture 0x2286C0(0x80, 0x80, 0, 0x4504): its 0x2000 pixel bytes (0x2287C8(tex, 0, 1)) take
// random bytes 0x281D28() and 0x2282C0(tex); its 16-entry palette (0x2284C0(tex, 1)) becomes grey ramp 16k in all
// four bytes and 0x228340(tex). Returns noise.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E6450, InitNoise_1E6450, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t noise = arg(ctx, 0), h = arg(ctx, 2);
    g.st32(noise + 4u, h);
    g.st32(noise, arg(ctx, 1));
    g.st32(noise + 0x28u, call(rdram, ctx, runtime, 0x1E73E8u, {0}));
    call(rdram, ctx, runtime, 0x1E7438u, {0, 0x156u});
    setReg64(ctx, 5, 0x80808080ull);
    call(rdram, ctx, runtime, 0x1E7438u, {1});
    auto columns = [&](uint32_t &v1)
    {
        const int32_t n = static_cast<int32_t>(g.ld32(noise));
        v1 = n;
        return (n < 0 ? n + 31 : n) >> 5;
    };
    uint32_t v1 = 0;
    const int32_t first = columns(v1);
    v1 = -1 < static_cast<int32_t>(v1) ? 1u : 0u;
    if (first > 0)
    {
        const uint64_t top = static_cast<uint64_t>(sext(h << 4)) << 16;
        const uint64_t bottom = static_cast<uint64_t>(sext((h << 4) + 8u)) << 16;
        int32_t k = 0;
        do
        {
            const uint32_t x = static_cast<uint32_t>(k) * 0x200u;
            call(rdram, ctx, runtime, 0x1E7438u, {3, (8u + x) | 0x80000u});
            call(rdram, ctx, runtime, 0x1E7438u, {5, x});
            setReg64(ctx, 5, sext(0x208u + x) | bottom);
            call(rdram, ctx, runtime, 0x1E7438u, {3});
            setReg64(ctx, 5, sext(0x200u + x) | top);
            call(rdram, ctx, runtime, 0x1E7438u, {5});
            ++k;
        } while (k < columns(v1));
    }
    call(rdram, ctx, runtime, 0x1E7280u, {0});
    const uint32_t tex = call(rdram, ctx, runtime, 0x2286C0u, {0x80u, 0x80u, 0, 0x4504u});
    g.st32(noise + 0x10u, tex);
    const uint32_t pixels = call(rdram, ctx, runtime, 0x2287C8u, {tex, 0, 1});
    if (pixels != 0)
    {
        for (uint32_t k = 0; k < 0x2000u; ++k)
        {
            const uint32_t b = call(rdram, ctx, runtime, 0x281D28u, {});
            v1 = pixels + k;
            g.st8(pixels + k, static_cast<uint8_t>(b));
        }
        call(rdram, ctx, runtime, 0x2282C0u, {g.ld32(noise + 0x10u)});
    }
    uint32_t pal = call(rdram, ctx, runtime, 0x2284C0u, {g.ld32(noise + 0x10u), 1});
    if (pal == 0)
    {
        setReg(ctx, 4, 0);
        setReg(ctx, 5, 0);
        setReg(ctx, 3, v1);
        ret(ctx, noise);
        return;
    }
    for (uint32_t k = 0; k < 0x10u; ++k, pal += 4u)
    {
        const uint8_t grey = static_cast<uint8_t>(k << 4);
        g.st8(pal + 3u, grey);
        g.st8(pal, grey);
        g.st8(pal + 1u, grey);
        g.st8(pal + 2u, grey);
    }
    setReg(ctx, 5, 0x10u); // the palette loop's count
    call(rdram, ctx, runtime, 0x228340u, {g.ld32(noise + 0x10u)});
    setReg(ctx, 3, 0);
    ret(ctx, noise);
}
