// 0x3021A8 ReadSequenceExtension (dec): +0x858 = 1 (MPEG-2), IPU_CTRL's MPEG-1 bit (23) cleared; 28 bits (0x300488): chroma format
// (+0x150, an error 0x2FDD70 unless 4:2:0), progressive (+0x14C), the size extensions to +0x134 / +0x138 (bits 12-13),
// the bit-rate extension to +0x144 (<< 18); 16 more: the vbv extension to +0x148 (<< 10); a profile/level other than
// 0x48 / 0x58 / 0x44 is an error; returns the new +0x148
#include "decomp_d.h"

PS2X_DECOMP(0x3021A8, ReadSequenceExtension, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    g.st32(dec + 0x858, 1);
    g.st32(0x10002010u, g.ld32(0x10002010u) & 0xFF7FFFFFu);
    setReg(ctx, 6, 0x10002010u);
    const uint32_t seq = jal(rdram, ctx, runtime, 0x300488u, {dec, 0x1C});
    const uint32_t bitRateExt = (seq >> 1) & 0xFFF, vSizeExt = (seq >> 13) & 3, hSizeExt = (seq >> 15) & 3;
    const uint32_t chroma = (seq >> 17) & 3;
    g.st32(dec + 0x150, chroma);
    if (chroma != 1)
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0980u});
    g.st32(dec + 0x14C, (seq >> 19) & 1);
    const uint32_t profile = seq >> 20;
    const uint32_t vbvExt = jal(rdram, ctx, runtime, 0x300488u, {dec, 0x10}) >> 8;
    if (profile != 0x48 && profile != 0x58 && profile != 0x44)
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B09A8u});
    const uint32_t vbv = g.ld32(dec + 0x148) + (vbvExt << 10);
    g.st32(dec + 0x148, vbv);
    g.st32(dec + 0x134, (hSizeExt << 12) | (g.ld32(dec + 0x134) & 0xFFF));
    g.st32(dec + 0x138, (vSizeExt << 12) | (g.ld32(dec + 0x138) & 0xFFF));
    g.st32(dec + 0x144, g.ld32(dec + 0x144) + (bitRateExt << 18));
    ret(ctx, vbv);
}
