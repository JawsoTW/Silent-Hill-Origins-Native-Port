// 0x1E45A8 SetupTextureDraw_1E45A8(tex): binds the texture (0x246AF8(tex, 0)), gets its two sizes words
// (0x247788(tex, &a, &b)), starts a GS packet (0x1E73E8(1)) and queues the register writes (0x1E7438(reg, value)):
// TEXFLUSH, XYOFFSET from the width +0x10 / height +0xC, TEST from the saved 0x6B34C0 with bit 32 set, TEX0-style
// 0x4C from b's fields, 0x47 = 0x30002, FRAME from 0x6B34C8, PRMODECONT, PRIM, RGBAQ 0x80808080, the two corners
// (0x80008 and 0x1C082008 to 3, sizes * 16 to 5) and finally restores 0x18 / 0x42 / 0x40 / 0x4E from the saved
// copies at 0x6B34D8 / 0x6B3500 / 0x6B34E0 / 0x6B34C0. Ends with 0x1E7280(0) and returns its result.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E45A8, SetupTextureDraw_1E45A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tex = arg(ctx, 0);
    Frame f(ctx, 0x60);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    auto put = [&](uint32_t reg, uint64_t value)
    {
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x1E7438u, {reg});
    };
    call(rdram, ctx, runtime, 0x246AF8u, {tex, 0});
    call(rdram, ctx, runtime, 0x247788u, {tex, f.at(0), f.at(0) | 4u});
    const int64_t width = static_cast<int32_t>(g.ld32(tex + 0x10u));
    const int64_t height = static_cast<int32_t>(g.ld32(tex + 0xCu));
    call(rdram, ctx, runtime, 0x1E73E8u, {1});
    put(0x18u, 0);
    put(0x40u, static_cast<uint64_t>(height) << 16 | static_cast<uint64_t>(width) << 48);
    put(0x4Eu, g.ld64(0x6B34C0u) | 0x100000000ull);
    {
        const uint32_t b = g.ld32(f.at(4u));
        put(0x4Cu, ((b & 0x3FFFu) >> 5) | (((b >> 14) & 0x3Fu) << 16) | (static_cast<uint64_t>((b >> 20) & 0x3Fu) << 24));
    }
    put(0x47u, 0x30002u);
    setReg(ctx, 6, 0x20000u); // left from building the value
    put(0x06u, ((g.ld64(0x6B34C8u) & 0x1FFu) << 5) | 0x20000u | 0x264000000ull);
    put(0x14u, 0x261u);
    put(0x00u, 0x116u);
    put(0x01u, 0x80808080ull);
    put(0x03u, 0x80008u);
    put(0x05u, 0);
    put(0x03u, 0x1C082008u);
    {
        const int64_t w16 = static_cast<int32_t>(static_cast<uint32_t>(width) << 4);
        const int64_t h16 = static_cast<int32_t>(static_cast<uint32_t>(height) << 4);
        put(0x05u, static_cast<uint64_t>(h16) | (static_cast<uint64_t>(w16) << 16));
    }
    put(0x18u, g.ld64(0x6B34D8u));
    put(0x42u, g.ld64(0x6B3500u));
    put(0x40u, g.ld64(0x6B34E0u));
    put(0x4Eu, g.ld64(0x6B34C0u));
    (static_cast<void>(call(rdram, ctx, runtime, 0x1E7280u, {0})), retVoid(ctx));
}
