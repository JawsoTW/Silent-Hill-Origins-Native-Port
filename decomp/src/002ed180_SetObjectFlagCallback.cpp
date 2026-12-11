// 0x2ED180 SetObjectFlagCallback(object, unused, on): sets bit 0 of the flags +0x1C of object's record (+0x30) when
// the word *on is not 0, clears it otherwise. Returns object (all of a0).
// Reached only through a pointer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2ED180, SetObjectFlagCallback, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    const uint32_t record = g.ld32(static_cast<uint32_t>(object) + 0x30u);
    if (g.ld32(reg(ctx, 6)) != 0)
        g.st32(record + 0x1Cu, g.ld32(record + 0x1Cu) | 1u);
    else
        g.st32(record + 0x1Cu, g.ld32(record + 0x1Cu) & ~1u);
    setReg64(ctx, 2, object);
    retVoid(ctx);
}
