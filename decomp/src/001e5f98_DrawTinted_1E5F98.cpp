// 0x1E5F98 DrawTinted_1E5F98(screen, unused, palette): loads the palette (0x247AA8(0), 0x247CF8(palette, screen +8,
// 0x100)) and draws the screen through it in one packet (0x1E73E8(1), 0x1E7438(register, 64-bit value), 0x1E7280(0)):
// 0x18 = 0, the scissor 0x40 = +0 << 16 | +4 << 48, 0x4E = *0x6B34C0 | 1 << 32, 0x42 = 0x44, 0x47 = 0x30002, 0x00 =
// 0x156, 0x01 = 0x40808080, the texture 0x06 = (*0x6B34C8 & 0x1FF) << 5 | (w / 64) << 14 | +8 << 37 | 0x6A9B00000 |
// 1 << 61, 0x14 = 0x241, and for each 32-pixel column k a sprite: UV 0x03 = 0x200k | 0x80000, XYZ 0x05 = 0x200k,
// UV 0x03 = 0x200(k + 1) | (16h + 8) << 16, XYZ 0x05 = 0x200(k + 1) | 16h << 16; then 0x18 / 0x42 put back from
// 0x6B34D8 / 0x6B3500.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E5F98, DrawTinted_1E5F98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t screen = arg(ctx, 0), palette = arg(ctx, 2);
    auto gsWrite = [&](uint32_t reg, uint64_t value)
    {
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x1E7438u, {reg});
    };
    call(rdram, ctx, runtime, 0x247AA8u, {0});
    call(rdram, ctx, runtime, 0x247CF8u, {palette, g.ld32(screen + 8u), 0x100u});
    const uint64_t tbp = sext(static_cast<uint32_t>(g.ld64(0x6B34C8u) & 0x1FFu) << 5);
    call(rdram, ctx, runtime, 0x1E73E8u, {1});
    gsWrite(0x18u, 0);
    gsWrite(0x40u, (sext(g.ld32(screen)) << 16) | (sext(g.ld32(screen + 4u)) << 48));
    gsWrite(0x4Eu, g.ld64(0x6B34C0u) | (0x8000ull << 17));
    gsWrite(0x42u, 0x44u);
    gsWrite(0x47u, 0x30002u);
    gsWrite(0x00u, 0x156u);
    gsWrite(0x01u, 0x40808080u);
    {
        const int32_t w = static_cast<int32_t>(g.ld32(screen));
        const uint64_t fixed = 0xD536ull << 19;
        const uint64_t psm = (sext(g.ld32(screen + 8u)) << 37) | fixed;
        setReg64(ctx, 6, psm);
        setReg64(ctx, 7, fixed);
        const int32_t pages = (w < 0 ? w + 63 : w) >> 6;
        gsWrite(0x06u, tbp | (sext(static_cast<uint32_t>(pages)) << 14) | psm | (0x8000ull << 46));
    }
    gsWrite(0x14u, 0x241u);
    auto columns = [&]()
    {
        const int32_t w = static_cast<int32_t>(g.ld32(screen));
        return (w < 0 ? w + 31 : w) >> 5;
    };
    for (int32_t k = 0; k < columns(); ++k)
    {
        const uint32_t x = static_cast<uint32_t>(k) << 9, x1 = x + 0x200u;
        gsWrite(0x03u, sext(x | 0x80000u));
        gsWrite(0x05u, sext(x));
        gsWrite(0x03u, sext(x1) | (sext((g.ld32(screen + 4u) << 4) + 8u) << 16));
        gsWrite(0x05u, sext(x1) | (sext(g.ld32(screen + 4u) << 4) << 16));
    }
    gsWrite(0x18u, g.ld64(0x6B34D8u));
    gsWrite(0x42u, g.ld64(0x6B3500u));
    call(rdram, ctx, runtime, 0x1E7280u, {0});
    retVoid(ctx);
}
