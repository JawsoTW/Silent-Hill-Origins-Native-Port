// 0x1E4958 ClearScreenTiles_1E7438(w, h): PacketAddQword(0, 0x116), then for each 64 x 64 tile (w, h rounded toward 0
// to tiles) four more qwords: (3, xy of the corner + 16), (5, ...), (3, ... + 0x410), (5, ...) with the tile's
// coordinates packed in the upper bits as the game builds them (64-bit shifts).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E4958, ClearScreenTiles_1E7438, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xB0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const int64_t w = static_cast<int64_t>(reg64(ctx, 4)), h = static_cast<int64_t>(reg64(ctx, 5));
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0x116);
    call(rdram, ctx, runtime, 0x1E7438u);
    const uint32_t hr = h > -1 ? static_cast<uint32_t>(h) : static_cast<uint32_t>(h) + 0x3Fu;
    const uint32_t wr = w > -1 ? static_cast<uint32_t>(w) : static_cast<uint32_t>(w) + 0x3Fu;
    const int32_t rows = static_cast<int32_t>(hr) >> 6, cols = static_cast<int32_t>(wr) >> 6;
    if (rows <= 0)
        return ret(ctx, static_cast<uint32_t>(rows));
    auto put = [&](uint32_t kind, uint64_t v) {
        setReg(ctx, 4, kind);
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u);
    };
    for (int32_t row = 0; row < rows; ++row)
    {
        if (cols <= 0)
            continue;
        const uint32_t r = static_cast<uint32_t>(row);
        const uint64_t hiA = static_cast<uint64_t>(sext((r << 10) + 0x10u)) << 16;
        const uint64_t hiB = static_cast<uint64_t>(sext(r << 9)) << 16;
        const uint64_t hiC = static_cast<uint64_t>(sext((r << 10) + 0x410u)) << 16;
        const uint64_t hiD = static_cast<uint64_t>(sext(((r << 5) + 0x20u) << 4)) << 16;
        setReg(ctx, 6, static_cast<uint32_t>(cols));
        for (int32_t c = 0; c < cols; ++c)
        {
            const uint32_t k = static_cast<uint32_t>(c);
            put(3, sext(0x10u + k * 0x400u) | hiA);
            put(5, sext(k << 9) | hiB);
            put(3, sext(0x410u + k * 0x400u) | hiC);
            put(5, sext(0x200u + k * 0x200u) | hiD);
        }
    }
    ret(ctx, wr); // the game's last delay slot reloads the rounded width into v0
}
