// 0x2FFAD0 DecodeMacroblockModes (dec, mbType, motionType, dctType, pmv, fieldSelect, dmvector): one macroblock's header through the IPU:
// the picture type into the IPU control (bits 24-26), the macroblock type (VDEC 0x34000000; 0 reports 0x6B08C0 and returns 0 with
// +0x12C set); the motion type (2 bits by 0x300488, or 2 for frame_pred_frame_dct, or the concealment default), from it the vector
// count, field format, dual-prime and mvscale; the DCT type bit (frame pictures, coded or intra, not frame_pred_frame_dct); the
// quantiser scale (5 bits into +0x1C4); forward then backward vectors (MPEG-2: 0x2FF930 with the f_codes - 1; MPEG-1: 0x2FF508 with the
// full-pel flag and r_size), each ending the call with 0 on +0x12C; the concealment marker bit; for coded / intra blocks the block
// buffer cleared (0x3017B8) and the IPU block decode started (0x20000000 command with intra, DCT type, intra-DC flag +0x1C0 and
// quantiser) and its output kind kept in +0x828 / +0x82C, else the slot marked skipped (+0x6DC); then the intra-DC reset flag, the
// predictors reset for intra without concealment, and in P pictures a block with no motion gets zero vectors and the default motion
// type; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2FFAD0, DecodeMacroblockModes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xD0);
    const uint32_t sp = reg(ctx, 29), dec = arg(ctx, 0), mbType = arg(ctx, 1), motionType = arg(ctx, 2), dctType = arg(ctx, 3);
    const uint32_t pmv = arg(ctx, 4), fieldSelect = arg(ctx, 5), dmvector = arg(ctx, 6);
    const uint32_t kIpuCtrl = 0x10002010u, kIpuCmd = 0x10002000u;
    g.st32(kIpuCtrl, (g.ld32(kIpuCtrl) & 0xF8FFFFFFu) | g.ld32(dec + 0x160) << 24);
    setReg(ctx, 11, kIpuCtrl); // left in t3
    // the macroblock type through VDEC
    jal(rdram, ctx, runtime, 0x300698u, {dec});
    g.st32(kIpuCmd, 0x34000000u);
    g.st32(dec + 0x828, 0);
    g.st32(dec + 0x82C, 0x30000000u);
    const uint32_t r = jal(rdram, ctx, runtime, 0x300308u, {dec});
    setReg(ctx, 6, r);
    {
        const uint32_t bp = g.ld32(0x10002020u);
        const uint64_t top = g.ldu64(0x10002030u);
        g.st32(dec + 0x848, static_cast<uint32_t>(top));
        g.st32(dec + 0x84C, static_cast<int64_t>(top) >= 0 ? 32u : (0 - (bp & 0x1F)) & 0x1F);
    }
    g.st32(dec + 0x12C, r == 0 ? 1u : 0u);
    const uint32_t type = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(r & 0xFFFF)));
    g.st32(mbType, type);
    if (type == 0)
    {
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B08C0u});
        g.st32(dec + 0x12C, 1);
        ret(ctx, 0);
        return;
    }

    // motion type
    const uint32_t structure0 = g.ld32(dec + 0x184);
    if (type & 0xC)
    {
        if (structure0 == 3 && g.ld32(dec + 0x18C) != 0)
            g.st32(motionType, 2);
        else
            g.st32(motionType, jal(rdram, ctx, runtime, 0x300488u, {dec, 2}));
    }
    else if ((type & 1) && g.ld32(dec + 0x190) != 0)
        g.st32(motionType, g.ld32(dec + 0x184) == 3 ? 2u : 1u);
    const uint32_t structure = g.ld32(dec + 0x184), motion = g.ld32(motionType);
    setReg(ctx, 6, structure); // left in a2
    uint32_t count, fieldFormat;
    if (structure == 3)
    {
        count = motion == 1 ? 2 : 1;
        fieldFormat = motion == 2 ? 1 : 0;
    }
    else
    {
        count = motion == 2 ? 2 : 1;
        fieldFormat = 0;
    }
    const uint32_t dualPrime = motion == 3 ? 1 : 0;
    const uint32_t mvscale = fieldFormat == 0 && structure == 3 ? 1 : 0;

    // DCT type
    uint32_t dct = 0;
    if (structure == 3 && g.ld32(dec + 0x18C) == 0 && (g.ld32(mbType) & 3) != 0)
        dct = jal(rdram, ctx, runtime, 0x300488u, {dec, 1});
    g.st32(dctType, dct);
    // quantiser scale
    if (g.ld32(mbType) & 0x10)
        g.st32(dec + 0x1C4, jal(rdram, ctx, runtime, 0x300488u, {dec, 5}));

    // motion vectors: forward (direction 0), backward (1)
    const auto vectors = [&](uint32_t direction) {
        if (g.ld32(dec + 0x858) != 0)
        {
            const uint32_t fcode = direction == 0 ? 0x174 : 0x17C; // horizontal, then vertical at +4
            g.st32(sp, g.ld32(dec + fcode + 4) - 1);
            g.st32(sp + 8, direction == 0 ? dualPrime : 0);
            g.st32(sp + 0x10, mvscale);
            jal(rdram, ctx, runtime, 0x2FF930u,
                {dec, pmv, dmvector, fieldSelect, direction, count, fieldFormat, g.ld32(dec + fcode) - 1});
        }
        else
        {
            const uint32_t at = direction == 0 ? 0x164 : 0x16C; // full-pel flag, then the f_code
            const uint32_t rSize = g.ld32(dec + at + 4) - 1;
            jal(rdram, ctx, runtime, 0x2FF508u, {dec, pmv + direction * 8, dmvector, rSize, rSize, 0, 0, g.ld32(dec + at)});
        }
    };
    if ((g.ld32(mbType) & 8) || ((g.ld32(mbType) & 1) && g.ld32(dec + 0x190) != 0))
        vectors(0);
    if (g.ld32(dec + 0x12C) != 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(mbType) & 4)
    {
        vectors(1);
        if (g.ld32(dec + 0x12C) != 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    if ((g.ld32(mbType) & 1) && g.ld32(dec + 0x190) != 0)
        jal(rdram, ctx, runtime, 0x3006D0u, {dec, 1}); // the marker bit

    // the block decode
    const uint32_t slot = g.ld32(dec + 0x820) * 0x140;
    if (g.ld32(mbType) & 3)
    {
        jal(rdram, ctx, runtime, 0x3017B8u, {g.ld32(dec + 0x5A4 + slot), 0x300});
        jal(rdram, ctx, runtime, 0x300698u, {dec});
        const uint32_t command = (g.ld32(mbType) & 1) << 27 | g.ld32(dctType) << 25 | g.ld32(dec + 0x1C0) << 26 |
                                 g.ld32(dec + 0x1C4) << 16 | 0x20000000u;
        g.st32(kIpuCmd, command);
        const uint32_t kind = command & 0xF0000000u;
        g.st32(dec + 0x82C, kind);
        g.st32(dec + 0x828, kind == 0x20000000u || kind == 0x30000000u || kind == 0x40000000u ? 0u : 1u);
    }
    else
        g.st32(dec + 0x6DC + g.ld32(dec + 0x820) * 0x140, 1);

    const uint32_t failed = g.ld32(dec + 0x12C);
    g.st32(dec + 0x1C0, 0);
    if (failed != 0)
    {
        ret(ctx, 0);
        return;
    }
    if (!(g.ld32(mbType) & 1))
        g.st32(dec + 0x1C0, 1);
    else if (g.ld32(dec + 0x190) == 0)
    {
        // intra without concealment vectors: the predictors start again
        for (uint32_t at : {0x14u, 0x10u, 4u, 0u, 0x1Cu, 0x18u, 0xCu, 8u})
            g.st32(pmv + at, 0);
    }
    const uint32_t pictureType = g.ld32(dec + 0x160);
    if (pictureType == 2 && !(g.ld32(mbType) & 9))
    {
        // a P-picture block with no motion: zero forward vectors, frame / field motion
        g.st32(pmv, 0);
        g.st32(pmv + 0x14, 0);
        g.st32(pmv + 0x10, 0);
        g.st32(pmv + 4, 0);
        if (g.ld32(dec + 0x184) == 3)
            g.st32(motionType, pictureType);
        else
        {
            g.st32(motionType, 1);
            g.st32(fieldSelect, g.ld32(dec + 0x184) == 2 ? 1u : 0u);
        }
    }
    ret(ctx, 1);
}
