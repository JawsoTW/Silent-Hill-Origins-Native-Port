// 0x2999C8 IostreamConstructWithBuffer(object, mostDerived, streambuf, tie) (C++ library): iostream(streambuf*, tie)
// constructor: the same as 0x299ED0 (iostream's constructor: when mostDerived is set,
// first builds the virtual ios base at +0x10 (both the istream part, +0, and the ostream part, +8, point to it): no
// streambuf, state badbit (4), flags 0x11, fill ' ', precision 6, ios vtable 0x6ADA40. Then constructs the parts:
// the ios gets the istream vtable 0x6AD868 and the ostream vtable 0x6AD878 (this-adjusted copies of their first 16
// bytes on this function's own stack, as the game does), the gcount (+4) is cleared, and last the iostream vtable
// 0x6AD858 (a stack copy too for a base-class construction)), then the ios is set up again for the streambuf:
// streambuf, tie, state 0 (4 when there is no streambuf), flags 0x11, fill ' ', precision 6, width 0. Returns the
// object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2999C8, IostreamConstructWithBuffer, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: the vtable copies are at its +0, +0x10 and +0x20
    constexpr uint32_t kIstream = 0x6AD868u, kOstream = 0x6AD878u, kIostream = 0x6AD858u;
    const uint32_t object = arg(ctx, 0), mostDerived = arg(ctx, 1), streambuf = arg(ctx, 2), tie = arg(ctx, 3);
    if (mostDerived != 0)
    {
        const uint32_t base = object + 0x10u;
        g.st32(object + 8u, base);
        g.st32(object, base);
        g.st8(base + 0x1Au, 4);
        g.st8(base + 0x1Bu, 0);
        g.st32(base + 0x28u, 0x6ADA40u);
        g.st16(base + 0x18u, 0x20);
        g.st64(base + 0x10u, 0x11);
        g.st32(base + 0x1Cu, 6);
        g.st32(base + 0x20u, 0);
        g.st32(object + 0x10u, 0);
        g.st32(base + 4u, 0);
        g.st32(base + 8u, 0);
    }
    const uint32_t ios = g.ld32(object), iosOfOstream = g.ld32(object + 8u);
    const uint32_t copy0 = stackFrame.at(0), copy1 = stackFrame.at(0x10), copy2 = stackFrame.at(0x20);
    // the istream part
    g.st32(ios + 0x28u, kIstream);
    const uint16_t istreamDelta = static_cast<uint16_t>(g.ld16(kIstream + 8u) + (object - (ios - 8u)));
    g.st64(copy0 + 8u, g.ld64(kIstream + 8u));
    g.st64(copy0, g.ld64(kIstream));
    g.st32(ios + 0x28u, copy0);
    // the ostream part
    g.st32(iosOfOstream + 0x28u, kOstream);
    g.st32(object + 4u, 0);
    const uint16_t ostreamDelta = static_cast<uint16_t>(g.ld16(kOstream + 8u) + (object - iosOfOstream + 0x10u));
    g.st64(copy1 + 8u, g.ld64(kOstream + 8u));
    g.st64(copy1, g.ld64(kOstream));
    g.st32(iosOfOstream + 0x28u, copy1);
    g.st16(copy0 + 8u, istreamDelta);
    g.st16(copy1 + 8u, ostreamDelta);
    // the iostream itself
    g.st32(ios + 0x28u, kIostream);
    if (mostDerived == 0)
    {
        const uint16_t delta = static_cast<uint16_t>(g.ld16(kIostream + 8u) + (object - (ios - 0x10u)));
        g.st64(copy2 + 8u, g.ld64(kIostream + 8u));
        g.st64(copy2, g.ld64(kIostream));
        g.st32(ios + 0x28u, copy2);
        g.st16(copy2 + 8u, delta);
    }
    // ios::init(streambuf, tie)
    g.st8(ios + 0x1Au, streambuf != 0 ? 0 : 4);
    g.st32(ios, streambuf);
    g.st32(ios + 4u, tie);
    g.st16(ios + 0x18u, 0x20);
    g.st64(ios + 0x10u, 0x11);
    g.st32(ios + 0x1Cu, 6);
    g.st32(ios + 0x20u, 0);
    g.st8(ios + 0x1Bu, 0);
    g.st32(ios + 8u, 0);
    return ret(ctx, object);
}
