// 0x27F1C0 SetPluginPair(object, a, b): the plugin record pointed to by the word at object + (offset at gp - 0x7804)
// + 4 gets +0x10 = a and +0x14 = b; returns object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27F1C0, SetPluginPair, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x7804u);
    setReg(ctx, 3, offset);
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t slot = arg(ctx, 0) + offset;
    setReg(ctx, 4, slot);
    const uint32_t record = g.ld32(slot + 4u);
    setReg(ctx, 7, record);
    g.st32(record + 0x14u, arg(ctx, 2));
    g.st32(record + 0x10u, arg(ctx, 1));
    return retVoid(ctx);
}
