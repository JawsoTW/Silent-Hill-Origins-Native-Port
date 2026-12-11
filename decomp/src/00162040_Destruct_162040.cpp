// 0x162040 Destruct_162040(obj, ...): obj->+0x34 = 0x693850 and obj->+0x3C = 0x693830 (its vtables); the
// pointer at 0x338658 is cleared when it is obj; then func_13C210 (0x13C210) with the same arguments (the base
// class);
// returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x162040, Destruct_162040, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    g.st32(static_cast<uint32_t>(obj) + 0x34, 0x693850u);
    g.st32(static_cast<uint32_t>(obj) + 0x3C, 0x693830u);
    setReg(ctx, 3, 0x340000u);
    const uint32_t current = g.ld32(0x338658u);
    setReg(ctx, 2, current);
    if (sext(current) == obj)
        g.st32(0x338658u, 0);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
