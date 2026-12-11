// 0x23BF60 ClipRect(pos, rect): clips rect {x, y, w, h} (signed) to the clip rectangle at 0x704100; whatever is cut
// off the left / top is added to pos->x / y. Returns 1 and pos->+8 / +0xC = the clipped w / h if something is left,
// else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x23BF60, ClipRect, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pos = arg(ctx, 0), r = arg(ctx, 1), c = 0x704100u;
    auto ld = [&](uint32_t a) { return static_cast<int32_t>(g.ld32(a)); };
    auto st = [&](uint32_t a, int32_t v) { g.st32(a, static_cast<uint32_t>(v)); };
    const int32_t rx = ld(r), rw = ld(r + 8), cx = ld(c);
    if (!(cx < rx + rw))
        return ret(ctx, 0);
    const int32_t ry = ld(r + 4), cy = ld(c + 4);
    if (!(cy < ry + ld(r + 0xC)) || !(rx < cx + ld(c + 8)) || !(ry < cy + ld(c + 0xC)))
        return ret(ctx, 0);
    if (rx < cx)
    {
        const int32_t cut = cx - rx;
        st(r + 8, rw - cut);
        st(pos, ld(pos) + cut);
        st(r, ld(c));
    }
    {
        const int32_t right = ld(c) + ld(c + 8), x = ld(r);
        if (right < x + ld(r + 8))
            st(r + 8, right - x);
    }
    {
        const int32_t y = ld(r + 4), top = ld(c + 4);
        if (y < top)
        {
            const int32_t cut = top - y;
            st(r + 0xC, ld(r + 0xC) - cut);
            st(pos + 4, ld(pos + 4) + cut);
            st(r + 4, ld(c + 4));
        }
    }
    {
        const int32_t bottom = ld(c + 0xC), y = ld(r + 4), h = ld(r + 0xC);
        const int32_t b = ld(c + 4) + bottom;
        if (b < y + h)
            st(r + 0xC, b - y);
    }
    const int32_t w = ld(r + 8);
    if (w <= 0 || ld(r + 0xC) <= 0)
        return ret(ctx, 0);
    st(pos + 8, w);
    st(pos + 0xC, ld(r + 0xC));
    ret(ctx, 1);
}
