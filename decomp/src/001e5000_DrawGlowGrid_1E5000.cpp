// 0x1E5000 DrawGlowGrid_1E5000(w, h): GS register writes (0x1E7438(register, 64-bit value)): 0x00 = 0x156, the
// scissor 0x08 = (w / 4 + 0x13F) << 14 | (h / 4 - 1) << 34 | 0x140A; then for 4 rows i (128 lines each, drawn when
// 128i < h), 3 groups j and 8 cells k (32 pixels wide, drawn while 256j + 32k < w) a sprite: UV 0x03 = ((64j + 0x140
// + 8k) * 16 + 8) | (512i + 8) << 16, XYZ 0x05 = (256j + 32k) * 16 | 2048i << 16, UV 0x03 = ((64j + 0x140 + 8(k + 1))
// * 16 + 8) | ((32i + n / 4) * 16 + 8) << 16, XYZ 0x05 = ((256j + 32k) * 16 + 0x200) | (128i + n) * 16 << 16 (n = h -
// 128i, at most 128); then 0x08 = 0. Returns what the last write returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E5000, DrawGlowGrid_1E5000, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xC0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const int32_t w = static_cast<int32_t>(arg(ctx, 0)), h = static_cast<int32_t>(arg(ctx, 1));
    auto gsWrite = [&](uint32_t reg, uint64_t value)
    {
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x1E7438u, {reg});
    };
    gsWrite(0x00u, 0x156u);
    {
        const int32_t rows = ((h < 0 ? h + 3 : h) >> 2) - 1;
        const int32_t cols = ((w < 0 ? w + 3 : w) >> 2) + 0x13F;
        gsWrite(0x08u, (sext(static_cast<uint32_t>(cols)) << 14) | (sext(static_cast<uint32_t>(rows)) << 34) | 0x140Au);
    }
    for (uint32_t i = 0; i < 4; ++i)
    {
        const uint32_t top = i << 7;
        const uint64_t v0 = sext((i << 9) + 8u) << 16, y0 = sext(i << 11) << 16;
        const bool rowShown = static_cast<int32_t>(top) < h;
        for (uint32_t j = 0; j < 3; ++j)
        {
            const uint32_t u = (j << 6) + 0x140u;
            for (uint32_t k = 0; k < 8; ++k)
            {
                int32_t n = h - static_cast<int32_t>(top);
                if (!(n < 0x81))
                    n = 0x80;
                const uint32_t x = (j << 8) + (k << 5);
                if (!(static_cast<int32_t>(x) < w) || !rowShown)
                    continue;
                gsWrite(0x03u, sext(((u + (k << 3)) << 4) + 8u) | v0);
                gsWrite(0x05u, sext(x << 4) | y0);
                const uint32_t quarter = static_cast<uint32_t>((n < 0 ? n + 3 : n) >> 2);
                gsWrite(0x03u, sext(((u + ((k + 1u) << 3)) << 4) + 8u) | (sext((((i << 5) + quarter) << 4) + 8u) << 16));
                gsWrite(0x05u, sext((x << 4) + 0x200u) | (sext((top + static_cast<uint32_t>(n)) << 4) << 16));
            }
        }
    }
    gsWrite(0x08u, 0);
    retVoid(ctx);
}
