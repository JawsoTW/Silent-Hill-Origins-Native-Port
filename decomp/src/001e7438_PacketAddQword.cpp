// 0x1E7438 PacketAddQword(hi, lo): adds 16 bytes (lo then hi, two 64-bit words) at the packet write pointer kept at
// 0x33E76C and moves it on; returns the new pointer. The game's most called packet helper (437 call sites).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E7438, PacketAddQword, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ptrAt = 0x33E76Cu;
    const uint32_t p = g.ld32(ptrAt);
    g.st64(p + 8, reg64(ctx, 4));
    g.st64(p + 0, reg64(ctx, 5));
    const uint32_t next = g.ld32(ptrAt) + 0x10;
    g.st32(ptrAt, next);
    ret(ctx, next);
}
