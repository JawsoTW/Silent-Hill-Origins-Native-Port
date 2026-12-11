// 0x219B28 GetPair2191A0(obj, src): (obj+0x30)+0x28 = 1; builds 8 bytes on the stack: halfword (src+4)+0x14 at 0,
// then 0x2191A0(obj, src+0xC, sp+3, sp+6) and 0x2191A0(obj, src+8, sp+2, sp+4) fill the rest; copies them to
// ((obj+0x30)+0x10) and returns them (64-bit). (0x40-byte frame: return address +0x10, s1 +0x20, s0 +0x30.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x219B28, GetPair2191A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a0 = reg64(ctx, 4);
    const uint32_t o = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    Frame f(ctx, 0x40);
    auto save128 = [&](uint32_t at, int r) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[r], 16);
        g.st64(at, q[0]);
        g.st64(at + 8u, q[1]);
    };
    save128(f.at(0x30), 16);
    save128(f.at(0x20), 17);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.st32(g.ld32(o + 0x30u) + 0x28u, 1);
    const uint32_t v1 = g.ld32(src + 4u);
    setReg(ctx, 5, g.ld32(src + 0xCu));
    g.st16(f.at(0), g.ld16(v1 + 0x14u));
    setReg(ctx, 6, f.at(0) | 3u);
    setReg(ctx, 7, f.at(0) | 6u);
    call(rdram, ctx, runtime, 0x2191A0u);
    setReg(ctx, 5, g.ld32(src + 8u));
    setReg64(ctx, 4, a0);
    setReg(ctx, 6, f.at(0) | 2u);
    setReg(ctx, 7, f.at(0) | 4u);
    call(rdram, ctx, runtime, 0x2191A0u);
    const uint32_t dst = g.ld32(g.ld32(o + 0x30u) + 0x10u);
    uint8_t b[8];
    uint64_t v = 0;
    for (uint32_t i = 0; i < 8; ++i)
    {
        b[i] = g.ld8(f.at(0) + i);
        v |= static_cast<uint64_t>(b[i]) << (8 * i);
    }
    for (uint32_t i = 0; i < 8; ++i)
        g.st8(dst + i, b[i]);
    setReg64(ctx, 2, v);
    retVoid(ctx);
}
