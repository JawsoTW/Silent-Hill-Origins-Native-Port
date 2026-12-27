// 0x211300 FillInverseCmap(cinfo, c0, c1, c2): libjpeg jquant2 fill_inverse_cmap, with find_best_colors inline. For
// the 4x8x4 update box around histogram cell (c0, c1, c2): the colours near it (find_nearby_colors 0x211010), then
// for each of them the box's distances stepped incrementally (64-bit; first squares through muldi3 0x1F9390), keeping
// the nearest colour per cell; the histogram (cquantize +0x18; 64-byte rows of 16-bit cells) gets colour + 1.
#include "ps2x_decomp.h"
#include "ps2x_br64_10804.h" // port 10804

PS2X_DECOMP(0x211300, FillInverseCmap, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const int32_t box0 = static_cast<int32_t>(arg(ctx, 1)) >> 2, box1 = static_cast<int32_t>(arg(ctx, 2)) >> 3,
                  box2 = static_cast<int32_t>(arg(ctx, 3)) >> 2;
    const Frame frame(ctx, 0x640);
    std::memcpy(mem(rdram, frame.at(0x630)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x620)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x610)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x600)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x5F0)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x5E0)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x5D0)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x5C0)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x5B0)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x5A0), reg64(ctx, 31));
    const uint32_t colorlist = frame.at(0), bestcolor = frame.at(0x100), bestdist = frame.at(0x180);

    const uint32_t minc0 = (static_cast<uint32_t>(box0) << 5) + 4u;
    const uint32_t minc1 = (static_cast<uint32_t>(box1) << 5) + 2u;
    const uint32_t minc2 = (static_cast<uint32_t>(box2) << 5) + 4u;
    const uint32_t histogram = g.ld32(g.ld32(cinfo + 0x1CCu) + 0x18u);
    g.st32(frame.at(0x580), histogram);
    g.st32(frame.at(0x584), minc0);
    g.st32(frame.at(0x588), minc1);
    g.st32(frame.at(0x58C), minc2);
    setReg64(ctx, 4, cinfo64);
    setReg(ctx, 5, minc0);
    setReg(ctx, 6, minc1);
    setReg(ctx, 7, minc2);
    setReg(ctx, 8, colorlist);
    call(rdram, ctx, runtime, 0x211010u, {}); // find_nearby_colors
    const int64_t numColors = static_cast<int64_t>(reg64(ctx, 2));
    g.st32(frame.at(0x590), colorlist);

    // find_best_colors
    for (uint32_t k = 0; k < 128; ++k)
        g.st64(bestdist + k * 8u, 0x7FFFFFFFu);
    const uint32_t c0 = static_cast<uint32_t>(box0) << 2, c1 = static_cast<uint32_t>(box1) << 3,
                   c2 = static_cast<uint32_t>(box2) << 2;
    g.st32(frame.at(0x594), c0);
    g.st32(frame.at(0x598), c1);
    g.st32(frame.at(0x59C), c2);
    const auto square = [&](uint32_t t) {
        setReg(ctx, 4, t);
        setReg(ctx, 5, t);
        call(rdram, ctx, runtime, 0x1F9390u, {}); // muldi3
        return static_cast<int64_t>(reg64(ctx, 2));
    };
    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) blez on the colour count looks at its low 32 bits (the loop's slt then compares all 64)
    if (br64(numColors) > 0)
    {
        for (int64_t i = 0; i < numColors; ++i)
        {
            const uint32_t icolor = g.ld8(g.ld32(frame.at(0x590)) + static_cast<uint32_t>(i));
            const auto cmap = [&](uint32_t c) { return g.ld8(g.ld32(g.ld32(cinfo + 0x88u) + c * 4u) + icolor); };
            const uint32_t d0 = (minc0 - cmap(0)) << 1;
            int64_t dist0 = square(d0);
            const uint32_t t1 = g.ld32(frame.at(0x588)) - cmap(1), d1 = (t1 << 1) + t1;
            dist0 += square(d1);
            const uint32_t d2 = g.ld32(frame.at(0x58C)) - cmap(2);
            dist0 += square(d2);
            const int64_t s0 = static_cast<int32_t>(d0), s1 = static_cast<int32_t>(d1), s2 = static_cast<int32_t>(d2);
            int64_t xx0 = s0 * 32 + 0x100;
            const int64_t inc1 = s1 * 24 + 0x90, inc2 = s2 * 16 + 0x40;
            uint32_t bptr = bestdist, cptr = bestcolor;
            for (int ix0 = 3; ix0 >= 0; --ix0)
            {
                int64_t dist1 = dist0, xx1 = inc1;
                for (int ix1 = 7; ix1 >= 0; --ix1)
                {
                    int64_t dist2 = dist1, xx2 = inc2;
                    for (int ix2 = 3; ix2 >= 0; --ix2)
                    {
                        if (dist2 < static_cast<int64_t>(g.ld64(bptr)))
                        {
                            g.st64(bptr, static_cast<uint64_t>(dist2));
                            g.st8(cptr, static_cast<uint8_t>(icolor));
                        }
                        dist2 += xx2;
                        xx2 += 0x80;
                        bptr += 8u;
                        ++cptr;
                    }
                    dist1 += xx1;
                    xx1 += 0x120;
                }
                dist0 += xx0;
                xx0 += 0x200;
            }
        }
    }

    // the box's cells get their colour + 1
    uint32_t cptr = bestcolor;
    for (uint32_t ic0 = 0; ic0 < 4; ++ic0)
    {
        const uint32_t plane = histogram + (g.ld32(frame.at(0x594)) + ic0) * 4u;
        for (uint32_t ic1 = 0; ic1 < 8; ++ic1)
        {
            uint32_t cell = g.ld32(plane) + (g.ld32(frame.at(0x598)) + ic1) * 64u + (c2 << 1);
            for (uint32_t ic2 = 0; ic2 < 4; ++ic2, ++cptr, cell += 2u)
                g.st16(cell, static_cast<uint16_t>(g.ld8(cptr) + 1u));
        }
    }
    ret(ctx, 0u); // v0: the outer loop's last compare
}
