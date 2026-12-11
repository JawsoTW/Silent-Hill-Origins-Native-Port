// 0x1A9D40 NewHandle_3390CC(h, kind): the u16 counter at 0x3390CC goes up by 1; h {+0 u16 the new count, +2 u16
// kind}; returns h (all 64 bits of a0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9D40, NewHandle_3390CC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t h = reg64(ctx, 4);
    const uint16_t serial = static_cast<uint16_t>(g.ld16(0x3390CCu) + 1u);
    g.st16(0x3390CCu, serial);
    g.st16(static_cast<uint32_t>(h), serial);
    g.st16(static_cast<uint32_t>(h) + 2u, static_cast<uint16_t>(arg(ctx, 1)));
    setReg64(ctx, 2, h);
    retVoid(ctx);
}
