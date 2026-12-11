// 0x210DB0 ComputeColor(cinfo, box, icolor): libjpeg jquant2 compute_color. Sums the histogram cells of a box
// (quantizer +0x1CC: +0x18 rows by c0, 32 x 32 u16 cells by c1 / c2) weighted by each cell's centre, with 64-bit
// totals (the 64-bit multiply 0x1F9390), and writes the rounded average of each colour into the colormap
// (cinfo +0x88: three rows) at icolor (the 64-bit divide 0x328AE0). Returns the last value written.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x210DB0, ComputeColor, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), box = arg(ctx, 1), icolor = arg(ctx, 2);
    const Frame frame(ctx, 0xF0);
    const int saves[9][2] = {{16, 0xE0}, {17, 0xD0}, {18, 0xC0}, {19, 0xB0}, {20, 0xA0}, {21, 0x90}, {22, 0x80}, {23, 0x70}, {30, 0x60}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));

    const int32_t c0min = static_cast<int32_t>(g.ld32(box)), c0max = static_cast<int32_t>(g.ld32(box + 4u));
    const int32_t c1min = static_cast<int32_t>(g.ld32(box + 8u)), c1max = static_cast<int32_t>(g.ld32(box + 0xCu));
    const int32_t c2min = static_cast<int32_t>(g.ld32(box + 0x10u)), c2max = static_cast<int32_t>(g.ld32(box + 0x14u));
    const uint32_t histogram = g.ld32(g.ld32(cinfo + 0x1CCu) + 0x18u);
    // the 64-bit multiply helper
    const auto mul64 = [&](uint32_t a, uint32_t b) {
        call(rdram, ctx, runtime, 0x1F9390u, {a, b});
        return reg64(ctx, 2);
    };

    uint64_t total = 0, c0total = 0, c1total = 0, c2total = 0;
    for (int32_t c0 = c0min; c0 <= c0max; ++c0)
        for (int32_t c1 = c1min; c1 <= c1max; ++c1)
        {
            uint32_t cell = g.ld32(histogram + static_cast<uint32_t>(c0) * 4u) + static_cast<uint32_t>(c1) * 64u +
                            static_cast<uint32_t>(c2min) * 2u;
            for (int32_t c2 = c2min; c2 <= c2max; ++c2, cell += 2u)
            {
                const uint32_t count = g.ld16(cell);
                if (count == 0)
                    continue;
                total += count;
                c0total += mul64(static_cast<uint32_t>(c0) * 8u + 4u, count);
                c1total += mul64(static_cast<uint32_t>(c1) * 4u + 2u, count);
                c2total += mul64(static_cast<uint32_t>(c2) * 8u + 4u, count);
            }
        }

    const uint64_t half = static_cast<uint64_t>(static_cast<int64_t>(total) >> 1);
    const uint64_t sums[3] = {c0total, c1total, c2total};
    uint32_t value = 0;
    for (uint32_t k = 0; k < 3; ++k)
    {
        const uint32_t at = g.ld32(g.ld32(cinfo + 0x88u) + k * 4u) + icolor;
        setReg64(ctx, 4, sums[k] + half);
        setReg64(ctx, 5, total);
        value = call(rdram, ctx, runtime, 0x328AE0u, {}) & 0xFFu; // (sum + total / 2) / total
        g.st8(at, static_cast<uint8_t>(value));
    }
    ret(ctx, value);
}
