// 0x1E4AC0 DrawBlurStrips_1E4AC0(w, h): adds GS register writes (0x1E7438(register, 64-bit value)): 0x00 = 0x106;
// for each 128-pixel column k (w / 128, toward zero) the XYZ 0x05 pair 0x1400 + 0x200k and 0x1600 + 0x200k | (h / 4)
// << 20; 0x42 = 0x94, 0x00 = 0x156, 0x01 = 0x80808080; then for bands b = 0..3 (len = h - b, at most 32) and each
// column the UV / XYZ pairs 0x03 = 0x10 + 0x400k | (b << 10 + 0x10) << 16, 0x05 = 0x1400 + 0x200k | b << 25, 0x03 =
// 0x410 + 0x400k | ((64b + 2 len) * 16 + 0x10) << 16, 0x05 = 0x1600 + 0x200k | (32b + len) << 20. Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E4AC0, DrawBlurStrips_1E4AC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xB0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const int32_t w = static_cast<int32_t>(arg(ctx, 0)), h = static_cast<int32_t>(arg(ctx, 1));
    auto gsWrite = [&](uint32_t reg, uint64_t value)
    {
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x1E7438u, {reg});
    };
    gsWrite(0x00u, 0x106u);
    setReg(ctx, 6, static_cast<uint32_t>(h));
    const int32_t rows = (h < 0 ? h + 3 : h) >> 2;
    const int32_t cols = (w < 0 ? w + 127 : w) >> 7;
    if (cols > 0)
    {
        const uint64_t y = sext(static_cast<uint32_t>(rows) << 4) << 16;
        for (int32_t k = 0; k < cols; ++k)
        {
            gsWrite(0x05u, 0x1400u + static_cast<uint32_t>(k) * 0x200u);
            gsWrite(0x05u, (0x1600u + static_cast<uint32_t>(k) * 0x200u) | y);
        }
    }
    gsWrite(0x42u, 0x94u);
    gsWrite(0x00u, 0x156u);
    gsWrite(0x01u, 0x80808080ull);
    for (int32_t band = 0; band < 4; ++band)
    {
        int32_t len = h - band;
        if (!(len < 0x21))
            len = 0x20;
        const uint32_t b = static_cast<uint32_t>(band), n = static_cast<uint32_t>(len);
        setReg(ctx, 5, n); // left as the game leaves them when no column is drawn (and seen by the first call)
        setReg(ctx, 6, b << 5);
        setReg(ctx, 7, static_cast<uint32_t>(cols));
        if (cols > 0)
        {
            const uint64_t v0 = sext((b << 10) + 0x10u) << 16;
            const uint64_t v1 = sext(((b << 6) + (n << 1)) * 16u + 0x10u) << 16;
            const uint64_t y0 = sext(b << 9) << 16;
            const uint64_t y1 = sext(((b << 5) + n) << 4) << 16;
            for (int32_t k = 0; k < cols; ++k)
            {
                const uint32_t i = static_cast<uint32_t>(k);
                gsWrite(0x03u, (0x10u + i * 0x400u) | v0);
                gsWrite(0x05u, (0x1400u + i * 0x200u) | y0);
                gsWrite(0x03u, (0x410u + i * 0x400u) | v1);
                gsWrite(0x05u, (0x1600u + i * 0x200u) | y1);
            }
        }
        setReg(ctx, 4, b + 1u);
        setReg(ctx, 6, static_cast<uint32_t>(h));
    }
    ret(ctx, 0);
}
