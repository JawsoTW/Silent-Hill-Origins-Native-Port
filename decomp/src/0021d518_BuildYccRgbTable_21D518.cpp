// 0x21D518 BuildYccRgbTable_21D518(cinfo): libjpeg's build_ycc_rgb_table for the colour converter (+0x1C8): four tables are allocated (the
// memory manager +4's first callback(cinfo, 1, size) for 0x400, 0x400, 0x800 and 0x800 bytes, kept at +0x8, +0xC,
// +0x10, +0x14) and filled for x = i - 128, i = 0..255: Cr->R and Cb->B as 32-bit (FIX(1.402) x + 0.5) >> 16 and
// (FIX(1.772) x + 0.5) >> 16, Cr->G and Cb->G as 64-bit -FIX(0.71414) x and -FIX(0.34414) x + 0.5 (16.16 fixed
// point). Returns the last table.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21D518, BuildYccRgbTable_21D518, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x30);

    const uint32_t state = g.ld32(cinfo + 0x1C8u);
    static const uint32_t kOffsets[4] = {0x8u, 0xCu, 0x10u, 0x14u};
    static const uint32_t kSizes[4] = {0x400u, 0x400u, 0x800u, 0x800u};
    for (int k = 0; k < 4; ++k)
    {
        const uint32_t mem = g.ld32(cinfo + 4u);
        const uint32_t fn = g.ld32(mem);
        setReg(ctx, 2, fn);
        setReg(ctx, 3, mem);
        g.st32(state + kOffsets[k], call(rdram, ctx, runtime, fn, {cinfo, 1u, kSizes[k]}));
    }
    // the four running sums, 64-bit as the game keeps them: x = -128 to start
    int64_t crR = static_cast<int32_t>(0xFF4D0B80u), cbB = static_cast<int32_t>(0xFF1DAF00u);
    int64_t crG = 0x5B6900, cbG = 0x2C8D00;
    const auto high = [](int64_t v) { return static_cast<uint32_t>(static_cast<int64_t>(static_cast<uint64_t>(v) << 16) >> 32); };
    uint32_t last = 0;
    for (uint32_t i = 0; i < 256; ++i)
    {
        g.st32(g.ld32(state + 0x8u) + i * 4u, high(crR));
        crR += 0x166E9;
        g.st32(g.ld32(state + 0xCu) + i * 4u, high(cbB));
        cbB += 0x1C5A2;
        g.st64(g.ld32(state + 0x10u) + i * 8u, static_cast<uint64_t>(crG));
        crG += static_cast<int32_t>(0xFFFF492Eu);
        last = g.ld32(state + 0x14u);
        g.st64(last + i * 8u, static_cast<uint64_t>(cbG));
        cbG -= 0x581A;
    }
    ret(ctx, last);
}
