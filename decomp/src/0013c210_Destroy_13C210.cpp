// 0x13C210 Destroy_13C210(obj, flags): the base destructor of the game objects: vtables +0x3C = 0x68F778
// and +0x34 = 0x68F730, func_178D98 (0x178D98)(obj->+0xC, obj->+8) when +0xC is set, func_226348 (0x226348)(obj->
// +0x40) and +0x40 = 0 when that is set, func_1FF188 (0x1FF188)(obj + 0x38, 0), func_1FC470 (0x1FC470)(obj + 4, 0),
// and frees obj (func_2022E0 (0x2022E0)) when flags & 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13C210, Destroy_13C210, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t c = g.ld32(obj + 0xC);
    g.st32(obj + 0x3C, 0x68F778u);
    g.st32(obj + 0x34, 0x68F730u);
    if (c != 0)
        call(rdram, ctx, runtime, 0x178D98u, {c, g.ld32(obj + 8)});
    if (g.ld32(obj + 0x40) != 0)
    {
        call(rdram, ctx, runtime, 0x226348u, {g.ld32(obj + 0x40)});
        g.st32(obj + 0x40, 0);
    }
    call(rdram, ctx, runtime, 0x1FF188u, {obj + 0x38, 0});
    call(rdram, ctx, runtime, 0x1FC470u, {obj + 4, 0});
    setReg(ctx, 2, flags & 1);
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
