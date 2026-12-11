// 0x211010 FindNearbyColors(cinfo, minc0, minc1, minc2, colorlist): libjpeg jquant2 find_nearby_colors. For the
// update box starting at (minc0, minc1, minc2) (sides 0x18 / 0x1C / 0x18), works out each colormap entry's (cinfo
// +0x88, +0x84 colours) least and greatest scaled squared distance (scales 2 / 3 / 1, squares through muldi3
// 0x1F9390, 64-bit sums); lists in colorlist the entries whose least distance is at most the smallest greatest
// distance. Returns how many it listed.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x211010, FindNearbyColors, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), colorlist = arg(ctx, 4);
    const int64_t min0 = static_cast<int64_t>(reg64(ctx, 5)), min1 = static_cast<int64_t>(reg64(ctx, 6)),
                  min2 = static_cast<int64_t>(reg64(ctx, 7));
    const Frame frame(ctx, 0x8D0);
    std::memcpy(mem(rdram, frame.at(0x8C0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x8B0)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x8A0)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x890)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x880)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x870)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x860)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x850)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x840)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x830), reg64(ctx, 31));
    const uint32_t mindist = frame.at(0);
    const auto lo32 = [](int64_t v) { return static_cast<uint32_t>(v); };
    const auto s32 = [](uint32_t v) { return static_cast<int64_t>(static_cast<int32_t>(v)); };

    // the box's far corner and centre, 32-bit sums as the game makes them
    const int64_t max0 = s32(lo32(min0) + 0x18u), max1 = s32(lo32(min1) + 0x1Cu), max2 = s32(lo32(min2) + 0x18u);
    const int64_t centre0 = s32(lo32(min0) + lo32(max0)) >> 1, centre1 = s32(lo32(min1) + lo32(max1)) >> 1,
                  centre2 = s32(lo32(min2) + lo32(max2)) >> 1;
    const int32_t numColors = static_cast<int32_t>(g.ld32(cinfo + 0x84u));
    g.st32(frame.at(0x800), colorlist);
    g.st32(frame.at(0x804), static_cast<uint32_t>(numColors));
    g.st32(frame.at(0x808), lo32(max0));
    g.st32(frame.at(0x80C), lo32(centre0));
    g.st32(frame.at(0x810), lo32(centre1));
    g.st32(frame.at(0x814), lo32(centre2));
    int64_t minmaxdist = 0x7FFFFFFF;
    g.st64(frame.at(0x818), static_cast<uint64_t>(minmaxdist));
    // tdist * tdist through muldi3, tdist = (x - edge) * scale in 32 bits
    const auto square = [&](int64_t x, int64_t edge, uint32_t scale) {
        const uint32_t t = (lo32(x) - lo32(edge)) * scale;
        setReg(ctx, 4, t);
        setReg(ctx, 5, t);
        call(rdram, ctx, runtime, 0x1F9390u, {});
        return static_cast<int64_t>(reg64(ctx, 2));
    };

    if (numColors > 0)
    {
        const uint32_t colormap = g.ld32(cinfo + 0x88u);
        g.st32(frame.at(0x820), colormap);
        for (int32_t i = 0; i < numColors; ++i)
        {
            int64_t minDist = 0, maxDist = 0;
            const struct { int64_t lo, hi, centre; uint32_t scale; } axis[3] = {
                {min0, max0, centre0, 2u}, {min1, max1, centre1, 3u}, {min2, max2, centre2, 1u}};
            for (uint32_t c = 0; c < 3; ++c)
            {
                const int64_t x = g.ld8(g.ld32(g.ld32(frame.at(0x820)) + c * 4u) + static_cast<uint32_t>(i));
                const auto &a = axis[c];
                if (x < a.lo)
                {
                    minDist += square(x, a.lo, a.scale);
                    maxDist += square(x, a.hi, a.scale);
                }
                else if (a.hi < x)
                {
                    minDist += square(x, a.hi, a.scale);
                    maxDist += square(x, a.lo, a.scale);
                }
                else
                    maxDist += square(x, a.centre < x ? a.lo : a.hi, a.scale);
            }
            g.st64(mindist + static_cast<uint32_t>(i) * 8u, static_cast<uint64_t>(minDist));
            if (maxDist < minmaxdist)
                minmaxdist = maxDist;
            g.st64(frame.at(0x818), static_cast<uint64_t>(minmaxdist));
        }
    }

    uint32_t count = 0;
    for (int32_t i = 0; i < numColors; ++i)
    {
        if (!(minmaxdist < static_cast<int64_t>(g.ld64(mindist + static_cast<uint32_t>(i) * 8u))))
            g.st8(colorlist + count++, static_cast<uint8_t>(i));
    }
    ret(ctx, count);
}
