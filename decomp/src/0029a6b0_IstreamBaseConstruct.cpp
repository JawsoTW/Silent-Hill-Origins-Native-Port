// 0x29A6B0 IstreamBaseConstruct(object, mostDerived) (C++ library): the istream constructor's base part: when mostDerived is set, first
// builds the virtual ios base at +8 (object +0 points to it): no streambuf, state badbit (4), flags 0x11
// (skipws|dec), fill ' ', precision 6, ios vtable 0x6ADA40; then points the ios at the istream vtable 0x6AD868. A base-class
// construction (mostDerived 0) instead gets a copy of that vtable's first 16 bytes on this function's own stack, the
// this-adjustment in it moved by where the ios really is (the game's code, kept: the copy dies on return). Clears the gcount (+4); returns the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29A6B0, IstreamBaseConstruct, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: the vtable copy is at its +0
    constexpr uint32_t kVtable = 0x6AD868u;
    const uint32_t object = arg(ctx, 0), mostDerived = arg(ctx, 1);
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
    g.st32(object + 4u, 0);
    return ret(ctx, object);
}
