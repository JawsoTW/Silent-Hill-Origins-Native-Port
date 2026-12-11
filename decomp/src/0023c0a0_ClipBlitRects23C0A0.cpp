// 0x23C0A0 ClipBlitRects23C0A0(src, dst): clips the dst rect (x, y, w, h ints) to the clip rect at 0x704100 and cuts
// the src rect by the same share (cut * src size / dst size, signed, from before the cut). Returns 0 when dst lies
// outside the clip rect, else 1 if both rects keep a positive size, 0 if not.
#include "ps2x_decomp.h"

namespace
{
int32_t mul32(int32_t a, int32_t b) { return static_cast<int32_t>(static_cast<uint32_t>(a) * static_cast<uint32_t>(b)); }
}

PS2X_DECOMP(0x23C0A0, ClipBlitRects23C0A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0), dst = arg(ctx, 1);
    const uint32_t clip = 0x704100u;
    auto ld = [&](uint32_t a) { return static_cast<int32_t>(g.ld32(a)); };
    auto st = [&](uint32_t a, int32_t v) { g.st32(a, static_cast<uint32_t>(v)); };
    auto add = [](int32_t a, int32_t b) { return static_cast<int32_t>(static_cast<uint32_t>(a) + static_cast<uint32_t>(b)); };
    auto sub = [](int32_t a, int32_t b) { return static_cast<int32_t>(static_cast<uint32_t>(a) - static_cast<uint32_t>(b)); };

    const int32_t cx = ld(clip), dx = ld(dst), dw = ld(dst + 8u);
    if (!(cx < add(dx, dw)))
        return ret(ctx, 0);
    const int32_t cy = ld(clip + 4u), dy = ld(dst + 4u);
    if (!(cy < add(dy, ld(dst + 0xCu))))
        return ret(ctx, 0);
    if (!(dx < add(cx, ld(clip + 8u))))
        return ret(ctx, 0);
    if (!(dy < add(cy, ld(clip + 0xCu))))
        return ret(ctx, 0);

    // x: left edge, then right edge (each cut is scaled by the dst width before it)
    if (dx < cx)
    {
        const int32_t cut = sub(cx, dx);
        const int32_t scaled = mul32(cut, ld(src + 8u));
        st(dst + 8u, sub(dw, cut));
        const int32_t share = scaled / dw;
        st(src + 8u, sub(ld(src + 8u), share));
        st(dst, ld(clip));
        st(src, add(ld(src), share));
    }
    {
        const int32_t w = ld(dst + 8u);
        const int32_t end = add(ld(dst), w), clipEnd = add(ld(clip), ld(clip + 8u));
        if (clipEnd < end)
        {
            const int32_t cut = sub(end, clipEnd);
            const int32_t scaled = mul32(cut, ld(src + 8u));
            st(dst + 8u, sub(w, cut));
            st(src + 8u, sub(ld(src + 8u), scaled / w));
        }
    }
    // y: top edge, then bottom edge
    {
        const int32_t y = ld(dst + 4u), top = ld(clip + 4u);
        if (y < top)
        {
            const int32_t cut = sub(top, y);
            const int32_t scaled = mul32(cut, ld(src + 0xCu));
            const int32_t h = ld(dst + 0xCu);
            st(dst + 0xCu, sub(h, cut));
            const int32_t share = scaled / h;
            st(src + 0xCu, sub(ld(src + 0xCu), share));
            st(dst + 4u, ld(clip + 4u));
            st(src + 4u, add(ld(src + 4u), share));
        }
    }
    {
        const int32_t h = ld(dst + 0xCu);
        const int32_t end = add(ld(dst + 4u), h), clipEnd = add(ld(clip + 4u), ld(clip + 0xCu));
        if (clipEnd < end)
        {
            const int32_t cut = sub(end, clipEnd);
            const int32_t scaled = mul32(cut, ld(src + 0xCu));
            st(dst + 0xCu, sub(h, cut));
            st(src + 0xCu, sub(ld(src + 0xCu), scaled / h));
        }
    }
    const bool visible = ld(dst + 8u) > 0 && ld(dst + 0xCu) > 0 && ld(src + 8u) > 0 && ld(src + 0xCu) > 0;
    return ret(ctx, visible ? 1 : 0);
}
