// 0x2F9D28 CopyFrameThroughScratchpad (dec, frame): copies the decoded frame ([frame +0], rows [frame +0xC], width +0x10) to the output buffer
// (dec +0xEC, next pass at + [dec +0xF8] * 0xC0) through the scratchpad, one macroblock row at a time: DMA to the scratchpad
// (0x1000D400, QWC = row bytes / 16) and back out (0x1000D000), each started with interrupts off and waited for; a field picture
// (+0x184 not 3, +0xF4 set) is two passes of half-height rows with the output stride +0xF4 / 16 * 0xC0, else one pass (output stride
// +0xF4 / 16 * 0x180, or the row size when 0); returns the last [dec +0xF8] read
#include "decomp_d.h"

PS2X_DECOMP(0x2F9D28, CopyFrameThroughScratchpad, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t dec = arg(ctx, 0), pic = arg(ctx, 1);
    const auto dma = [&](uint32_t chcr, uint32_t addr, uint32_t qwc, uint32_t start) {
        const uint32_t wasOn = jal(rdram, ctx, runtime, 0x326E90u);
        g.st32(chcr + 0x80, 0);   // SADR
        g.st32(chcr + 0x10, addr); // MADR
        g.st32(chcr + 0x20, qwc);  // QWC
        g.st32(chcr, start);
        if (wasOn != 0)
            jal(rdram, ctx, runtime, 0x326EE0u);
    };
    uint32_t from = g.ld32(pic) & 0x0FFFFFFFu, out = g.ld32(dec + 0xEC) & 0x0FFFFFFFu;
    const uint32_t stride = g.ld32(dec + 0xF4);
    uint32_t rowBytes, outStride, passes;
    if (g.ld32(dec + 0x184) != 3 && stride != 0)
    {
        outStride = static_cast<uint32_t>(static_cast<int32_t>(stride) >> 4) * 0xC0;
        rowBytes = static_cast<uint32_t>(static_cast<int32_t>(g.ld32(pic + 0x10)) >> 1) * 0x180;
        passes = 2;
    }
    else
    {
        rowBytes = g.ld32(pic + 0x10) * 0x180;
        outStride = stride != 0 ? static_cast<uint32_t>(static_cast<int32_t>(stride) >> 4) * 0x180 : rowBytes;
        passes = 1;
    }
    const uint32_t qwc = static_cast<uint32_t>(static_cast<int32_t>(rowBytes) >> 4);
    int32_t rows = static_cast<int32_t>(g.ld32(pic + 0xC));
    uint32_t last = 0;
    for (uint32_t pass = 0; pass < passes; pass++)
    {
        uint32_t to = out;
        for (int32_t r = 0; r < rows;)
        {
            dma(0x1000D400u, from, qwc, 0x101); // to the scratchpad
            from += rowBytes;
            r++;
            while (g.ld32(0x1000D400u) & 0x100)
            {
                pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
            }
            dma(0x1000D000u, to, qwc, 0x100); // back out
            to += outStride;
            rows = static_cast<int32_t>(g.ld32(pic + 0xC));
            while (g.ld32(0x1000D000u) & 0x100)
            {
                pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
            }
            while (g.ld32(0x1000D020u) != 0)
            {
                pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
            }
        }
        last = g.ld32(dec + 0xF8);
        out += last * 0xC0;
    }
    ret(ctx, last);
}
