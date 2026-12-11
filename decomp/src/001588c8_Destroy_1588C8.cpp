// 0x1588C8 Destroy_1588C8(obj, flags): a destructor: releases obj->+8 (func_202350 (0x202350)) when set, then
// func_158F98 (0x158F98)(obj->+4, 3) when set; when flags bit 0 is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1588C8, Destroy_1588C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    if (g.ld32(obj + 8) != 0)
        call(rdram, ctx, runtime, 0x202350u, {g.ld32(obj + 8)});
    setReg(ctx, 2, static_cast<uint32_t>(flags & 1));
    if (g.ld32(obj + 4) != 0)
    {
        call(rdram, ctx, runtime, 0x158F98u, {g.ld32(obj + 4), 3});
        setReg(ctx, 2, static_cast<uint32_t>(flags & 1));
    }
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
