// 0x2994A8 OstreamConstructWithBuffer(object, mostDerived, buffer, tie) (C++ library): ostream::ostream(streambuf*,
// ostream* tie): when mostDerived is set, first builds the virtual ios base at +8 (as OstreamBaseConstruct); points
// the ios at the ostream vtable 0x6AD878 (a this-adjusted stack copy for a base-class construction), then sets the
// ios up for the buffer (ios::init): state 0, or badbit (4) without a buffer, the buffer and tie, flags 0x11, fill
// ' ', precision 6, no word array. Returns the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2994A8, OstreamConstructWithBuffer, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: the vtable copy is at its +0
    constexpr uint32_t kVtable = 0x6AD878u;
    const uint32_t object = arg(ctx, 0), mostDerived = arg(ctx, 1), buffer = arg(ctx, 2), tie = arg(ctx, 3);
    if (mostDerived != 0)
    {
        const uint32_t base = object + 8u;
        g.st32(object, base);
        g.st8(base + 0x1Au, 4);
        g.st8(base + 0x1Bu, 0);
        g.st32(base + 0x28u, 0x6ADA40u);
        g.st16(base + 0x18u, 0x20);
        g.st64(base + 0x10u, 0x11);
        g.st32(base + 0x1Cu, 6);
        g.st32(base + 0x20u, 0);
        g.st32(object + 8u, 0);
        g.st32(base + 4u, 0);
        g.st32(base + 8u, 0);
    }
    const uint32_t ios = g.ld32(object);
    g.st32(ios + 0x28u, kVtable);
    if (mostDerived == 0)
    {
        const uint32_t copy = stackFrame.at(0);
        const uint64_t first = g.ld64(kVtable), second = g.ld64(kVtable + 8u);
        const uint16_t delta = static_cast<uint16_t>(g.ld16(kVtable + 8u) + (object - (ios - 8u)));
        g.st64(copy, first);
        g.st64(copy + 8u, second);
        g.st16(copy + 8u, delta);
        g.st32(ios + 0x28u, copy);
    }
    g.st8(ios + 0x1Au, buffer != 0 ? 0 : 4);
    g.st32(ios, buffer);
    g.st32(ios + 4u, tie);
    g.st16(ios + 0x18u, 0x20);
    g.st64(ios + 0x10u, 0x11);
    g.st32(ios + 0x1Cu, 6);
    g.st32(ios + 0x20u, 0);
    g.st8(ios + 0x1Bu, 0);
    g.st32(ios + 8u, 0);
    return ret(ctx, object);
}
