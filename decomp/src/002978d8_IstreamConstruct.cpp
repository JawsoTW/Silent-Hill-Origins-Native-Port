// 0x2978D8 IstreamConstruct(is, inCharge, sb, tie) (C++ library: an istream-style constructor with ios as a virtual
// base). With inCharge set, the ios part is built right after the object (+8): +0 = is + 8, ios +0x28 = 0x6ADA40
// (its vtable), state +0x1A = 4 (badbit, no streambuf yet), +0x1B = 0, flags +0x10 = 0x11, precision +0x18 = 0x20,
// +0x1C = 6, and +0x20, +4, +8 and is+8 cleared. Then the ios gets this class's vtable: 0x6AD868 when in charge,
// else a copy of that 16-byte entry on the stack whose offset (+8) is moved by where the ios really is (the game
// leaves that stack address in the object). Then ios: streambuf +0 = sb (state 0, or badbit without one), tie
// +4, +0x1B = 0, +0x1C = 6, +8 = 0, flags 0x11, precision 0x20, +0x20 = 0; is+4 = 0. Returns is.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2978D8, IstreamConstruct, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x10);
    const uint64_t is64 = reg64(ctx, 4), inCharge = reg64(ctx, 5), sb64 = reg64(ctx, 6);
    const uint32_t is = static_cast<uint32_t>(is64), sb = static_cast<uint32_t>(sb64);
    const uint32_t tie = reg(ctx, 7);
    const uint32_t kIosVtable = 0x6ADA40u, kVtable = 0x6AD868u;
    if (inCharge != 0)
    {
        const uint32_t ios = is + 8u;
        g.st32(is, ios);
        g.st8(ios + 0x1Au, 4);
        g.st8(ios + 0x1Bu, 0);
        g.st32(ios + 0x28u, kIosVtable);
        g.st16(ios + 0x18u, 0x20);
        g.st64(ios + 0x10u, 0x11);
        g.st32(ios + 0x1Cu, 6);
        g.st32(ios + 0x20u, 0);
        g.st32(is + 8u, 0);
        g.st32(ios + 4u, 0);
        g.st32(ios + 8u, 0);
    }
    const uint32_t ios = g.ld32(is);
    g.st32(ios + 0x28u, kVtable);
    if (inCharge == 0)
    {
        const uint64_t first = g.ld64(kVtable);
        const uint16_t offset = g.ld16(kVtable + 8u);
        const uint64_t second = g.ld64(kVtable + 8u);
        const uint32_t copy = frame.at(0);
        g.st64(copy, first);
        g.st64(copy + 8u, second);
        g.st16(copy + 8u, static_cast<uint16_t>(offset + (is - (ios - 8u))));
        g.st32(ios + 0x28u, copy);
        setReg64(ctx, 5, first);
    }
    g.st8(ios + 0x1Au, sb64 != 0 ? 0 : 4);
    g.st8(ios + 0x1Bu, 0);
    g.st32(ios + 0x1Cu, 6);
    g.st32(ios + 8u, 0);
    g.st32(ios, sb);
    g.st32(ios + 4u, tie);
    g.st16(ios + 0x18u, 0x20);
    g.st64(ios + 0x10u, 0x11);
    g.st32(ios + 0x20u, 0);
    g.st32(is + 4u, 0);
    setReg64(ctx, 8, is64);
    setReg64(ctx, 9, inCharge);
    setReg64(ctx, 10, sb64);
    setReg64(ctx, 2, is64);
    ctx->pc = reg(ctx, 31);
}
