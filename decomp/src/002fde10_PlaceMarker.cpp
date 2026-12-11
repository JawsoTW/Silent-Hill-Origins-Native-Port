// 0x2FDE10 PlaceMarker(obj, out, pos, w, h): points around pos = {x, y} for a w x h box, by obj's mode (+0x184).
// Mode 3: out = {x + w/2, y + h/2 - 1, x + 3w/2, y + 3h/2 + 1}, the x halves / three-halves swapped when +0x188 is 0.
// Other modes: out = {x + w/2, y + h/2 -/+ 1} (- for mode 1). Halves round up for positive sizes. Returns the last
// value stored.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2FDE10, PlaceMarker, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1), pos = arg(ctx, 2);
    const int32_t w = static_cast<int32_t>(arg(ctx, 3)), h = static_cast<int32_t>(arg(ctx, 4));
    auto sra1 = [](uint32_t v) { return static_cast<uint32_t>(static_cast<int32_t>(v) >> 1); }; // 32-bit wrap
    auto half = [&](int32_t v) { return sra1(static_cast<uint32_t>(v) + (v > 0 ? 1u : 0u)); };
    auto half3 = [&](int32_t v) { return sra1(static_cast<uint32_t>(v) * 3u + (v > 0 ? 1u : 0u)); };
    // (pos is read again after each store, as the original does)
    if (g.ld32(obj + 0x184) == 3)
    {
        const bool normal = g.ld32(obj + 0x188) != 0;
        g.st32(out, (normal ? half(w) : half3(w)) + g.ld32(pos));
        g.st32(out + 4, (normal ? half(h) : half3(h)) + g.ld32(pos + 4) - 1);
        g.st32(out + 8, (normal ? half3(w) : half(w)) + g.ld32(pos));
        const uint32_t v = (normal ? half3(h) : half(h)) + g.ld32(pos + 4) + 1;
        g.st32(out + 0xC, v);
        return ret(ctx, v);
    }
    g.st32(out, half(w) + g.ld32(pos));
    const uint32_t y = half(h) + g.ld32(pos + 4);
    g.st32(out + 4, y);
    const uint32_t v = g.ld32(obj + 0x184) == 1 ? y - 1 : y + 1;
    g.st32(out + 4, v);
    ret(ctx, v);
}
