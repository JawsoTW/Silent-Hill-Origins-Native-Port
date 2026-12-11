// 0x149DA0 Destruct_149DA0(obj, x): the destructor body: the vtables 0x691AB8 (+0x3C) and 0x691A70 (+0x34) go
// back in, the listeners 0x6BEEB8 and 0x6BEEA0 and the ids +0x44, +0x4C, +0x54 are taken off the listener list +0x38
// (func_1FEC30 (0x1FEC30)) and freed (func_1FEB08 (0x1FEB08)), so are 0x6BEEA8, 0x6BEEB0 and +0x5C; then func_1FEFB0
// (0x1FEFB0)(id, 2) for +0x5C, +0x54, +0x4C, +0x44 and the base destructor func_13C210 (0x13C210)(obj, x)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x149DA0, Destruct_149DA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x691AB8u);
    g.st32(obj + 0x34, 0x691A70u);
    const uint32_t list = obj + 0x38;
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6BEEB8u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BEEB8u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6BEEA0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BEEA0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BEEA8u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BEEB0u});
    const uint32_t own[] = {0x44u, 0x4Cu, 0x54u};
    for (const uint32_t off : own)
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + off});
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + off});
    }
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x5C});
    const uint32_t ids[] = {0x5Cu, 0x54u, 0x4Cu, 0x44u};
    for (const uint32_t off : ids)
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    call(rdram, ctx, runtime, 0x13C210u, {obj, x});
    retVoid(ctx);
}
