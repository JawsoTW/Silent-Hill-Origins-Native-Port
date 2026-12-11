// 0x2F8D10 sceMpegCreate (mp, work, size) (libmpeg): work is cleared (0x3124F4(work, 0)) and aligned to 4; with under 0x19A0 bytes
// left an error is printed (0x2FDD70(work, 0x6B0598, left)) and 0 returned; else mp +0x40 = the decoder (the aligned work),
// the buffer after it set up (0x2F9C30(decoder + 0x118, decoder + 0x19A0, left - 0x19A0)), mp's words and the decoder's
// fields cleared or set to -1 (callbacks 0x2F9CD8 / 0x2F9D00 at +0x24 / +0x30), 0x2F9C68(decoder, decoder + 0x118, 0x800,
// 8, 0x2F9D00) (its answer to +0x60), 0x2F8C40(decoder), 0x2F98C8(mp), 0x2F9AE0(mp), the nine block pointers at +0x1C8..,
// 0x2F9C48(decoder + 0x118, ...); a decoder not on a 64-byte line is reported (0x2FDDC8(decoder, 0x6B0548, misalign)) and
// 0 returned; else 1
#include "decomp_d.h"

PS2X_DECOMP(0x2F8D10, sceMpegCreate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t mp = arg(ctx, 0), work = arg(ctx, 1), size = arg(ctx, 2);
    jal(rdram, ctx, runtime, 0x3124F4u, {work, 0});
    const uint32_t dec = (work + 3) >> 2 << 2;
    const uint32_t left = size - (dec - work);
    if (static_cast<int32_t>(left) < 0x19A0)
    {
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0598u, left});
        ret(ctx, 0);
        return;
    }
    const uint32_t buffer = dec + 0x118;
    g.st32(mp + 0x40, dec);
    jal(rdram, ctx, runtime, 0x2F9C30u, {buffer, dec + 0x19A0, left - 0x19A0});
    g.st32(mp + 0, 0);
    g.st32(mp + 4, 0);
    g.st32(mp + 8, 0);
    g.st64(mp + 0x10, ~0ull);
    g.st64(mp + 0x18, ~0ull);
    g.st64(mp + 0x20, 0);
    g.st64(mp + 0x28, ~0ull);
    g.st64(mp + 0x30, ~0ull);
    g.st64(mp + 0x38, 0);
    for (uint32_t o = 0xC8; o <= 0xFC; o += 4)
        g.st32(dec + o, 0);
    g.st32(dec + 0x108, 0);
    g.st32(dec + 0xC, 0);
    g.st32(dec + 0x18, 0);
    g.st32(dec + 0x3C, 0);
    g.st32(dec + 0x48, 0);
    g.st32(dec + 0x54, 0);
    g.st64(dec + 0x100, ~0ull);
    g.st32(dec + 0x24, 0x2F9CD8u);
    g.st32(dec + 0x30, 0x2F9D00u);
    setReg(ctx, 8, 0x2F9D00u);
    const uint32_t made = jal(rdram, ctx, runtime, 0x2F9C68u, {dec, buffer, 0x800, 8});
    g.st32(dec + 0x64, 0);
    g.st32(dec + 0x10C, 0);
    g.st32(dec + 0x110, 0);
    g.st32(dec + 0x114, 0);
    g.st32(dec + 0x8C, 0);
    g.st64(dec + 0x90, 0);
    g.st32(dec + 0x98, 0xFFFFFFFFu);
    g.st64(dec + 0xA0, 0);
    g.st32(dec + 0x9C, 0);
    g.st32(dec + 0xC0, 0);
    g.st32(dec + 0xA8, 0xFFFFFFFFu);
    g.st32(dec + 0xAC, 0xFFFFFFFFu);
    g.st32(dec + 0xB0, 0xFFFFFFFFu);
    g.st32(dec + 0x868, mp);
    g.st32(dec + 0x60, made);
    g.st32(dec + 0xC4, 1);
    jal(rdram, ctx, runtime, 0x2F8C40u, {dec});
    jal(rdram, ctx, runtime, 0x2F98C8u, {mp});
    jal(rdram, ctx, runtime, 0x2F9AE0u, {mp});
    g.st32(dec + 0x1C8, dec + 0x1F8);
    g.st32(dec + 0x1CC, dec + 0x260);
    g.st32(dec + 0x1D4, dec + 0x2C8);
    g.st32(dec + 0x1D8, dec + 0x330);
    g.st32(dec + 0x1DC, dec + 0x398);
    g.st32(dec + 0x1E4, dec + 0x400);
    g.st32(dec + 0x1E8, dec + 0x468);
    g.st32(dec + 0x1EC, dec + 0x4D0);
    g.st32(dec + 0x1F4, dec + 0x538);
    setReg(ctx, 8, dec + 0x400);
    setReg(ctx, 9, dec + 0x468);
    setReg(ctx, 10, dec + 0x4D0);
    setReg(ctx, 11, dec + 0x538);
    jal(rdram, ctx, runtime, 0x2F9C48u, {buffer, dec + 0x2C8, dec + 0x330, dec + 0x398});
    g.st32(dec + 0x860, 0xFFFFFFFFu);
    g.st32(dec + 0x85C, 0);
    g.st32(dec + 0x864, 0);
    const uint32_t misalign = dec & 0x3C;
    if (misalign != 0)
    {
        jal(rdram, ctx, runtime, 0x2FDDC8u, {dec, 0x6B0548u, misalign});
        ret(ctx, 0);
        return;
    }
    ret(ctx, 1);
}
