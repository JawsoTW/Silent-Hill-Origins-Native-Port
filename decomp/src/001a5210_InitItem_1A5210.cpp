// 0x1A5210 InitItem_1A5210(item): 0x13C168(item), then the vtables +0x3C = 0x69B228 and +0x34 = 0x69B248 and
// +0x44..+0x58 cleared. Returns item.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A5210, InitItem_1A5210, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x13C168u, {item});
    g.st32(item + 0x3Cu, 0x69B228u);
    g.st32(item + 0x34u, 0x69B248u);
    for (uint32_t off = 0x44u; off <= 0x58u; off += 4u)
        g.st32(item + off, 0);
    setReg(ctx, 3, 0x69B228u);
    setReg(ctx, 4, 0x69B248u);
    ret(ctx, item);
}
