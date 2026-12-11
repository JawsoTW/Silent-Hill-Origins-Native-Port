// 0x1EFFA8 SetDisplayFieldBuffers(): picks the display set for the current field. field = the FIELD bit of the GS
// CSR (bit 13 of 0x12001000, as 0 or 2); 0x294A80 is called with the display entry at 0x7350C0 + (buffer flag byte
// 0x6B4130 & 1) * 0x28 (+0x350 on the odd field). Then DISPFB2 / DISPLAY2 (0x12000070 / 0x12000080) are written from
// the struct's pair at +0x3B0 / +0x3A0 (odd field) or +0x340 / +0x330 (even), the first when the flag is set. When
// the byte 0x6B4131 is set: 0x6B4132 = 1 on the even field, else 0, and bit 3 of the words +0x274 / +0x1F4 (flag
// set) or +0x104 / +0x84 (flag clear) becomes "even field". 0x40-byte frame: ra at +0, s2..s0 at +0x10..+0x30.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EFFA8, SetDisplayFieldBuffers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kDisp = 0x7350C0u, kFlags = 0x6B4130u;
    Frame f(ctx, 0x40);
    uint64_t s[6];
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 3; ++i)
    {
        g.st64(f.at(0x30u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x38u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    setReg(ctx, 17, kDisp);
    setReg(ctx, 16, 0x6B0000u);
    const uint64_t csr = g.ld64(0x12001000u) >> 12;
    const uint32_t field = static_cast<uint32_t>(csr) & 2u;
    setReg(ctx, 18, field);
    setReg(ctx, 2, 0x28u);
    const uint32_t pick = (g.ld8(kFlags) & 1u) * 0x28u;
    if (field != 0)
    {
        setReg64(ctx, 3, csr);
        call(rdram, ctx, runtime, 0x294A80u, {kDisp + pick + 0x350u});
    }
    else
    {
        setReg(ctx, 3, pick);
        call(rdram, ctx, runtime, 0x294A80u, {kDisp + pick});
    }
    const bool flag = g.ld8(kFlags) != 0;
    const uint32_t dispfb = (field != 0 ? 0x3A0u : 0x330u) + (flag ? 0x10u : 0u);
    const uint64_t fb = g.ld64(kDisp + dispfb);
    setReg64(ctx, 4, fb);
    g.st64(0x12000070u, fb);
    const uint64_t disp = g.ld64(kDisp + dispfb + 8u);
    setReg(ctx, 3, 0x12000080u);
    setReg64(ctx, 2, disp);
    g.st64(0x12000080u, disp);
    const uint32_t interlace = g.ld8(kFlags + 1u);
    setReg(ctx, 3, interlace);
    setReg(ctx, 2, 0x6B0000u);
    if (interlace != 0)
    {
        g.st8(kFlags + 2u, field == 0 ? 1u : 0u);
        const uint32_t bit = (field ^ 2u) << 2;
        const uint32_t w1 = g.ld8(kFlags) != 0 ? 0x274u : 0x104u, w2 = g.ld8(kFlags) != 0 ? 0x1F4u : 0x84u;
        const uint32_t a0 = (g.ld32(kDisp + w1) & 0xFFFFFFF7u) | bit;
        const uint32_t a1 = (g.ld32(kDisp + w2) & 0xFFFFFFF7u) | bit;
        g.st32(kDisp + w1, a0);
        g.st32(kDisp + w2, a1);
        setReg(ctx, 2, 0xFFFFFFF7u);
        setReg(ctx, 3, bit);
        setReg(ctx, 4, a0);
        setReg(ctx, 5, a1);
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
