// 0x10B010 Destroy_10B010(obj, flags): deletes (func_202350 (0x202350)) obj->+0, each set one of the
// obj->+0x30 pointers in the array obj->+0x34, and the array itself (each when set), then frees obj (func_2022E0
// (0x2022E0)) when flags & 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10B010, Destroy_10B010, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    if (g.ld32(obj) != 0)
        call(rdram, ctx, runtime, 0x202350u, {g.ld32(obj)});
    setReg(ctx, 2, g.ld32(obj + 0x30));
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x30)); ++i)
    {
        const uint32_t p = g.ld32(g.ld32(obj + 0x34) + static_cast<uint32_t>(i) * 4);
        if (p != 0)
            call(rdram, ctx, runtime, 0x202350u, {p});
        setReg(ctx, 2, 0);
    }
    if (g.ld32(obj + 0x34) != 0)
        call(rdram, ctx, runtime, 0x202350u, {g.ld32(obj + 0x34)});
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
