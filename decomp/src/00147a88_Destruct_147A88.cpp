// 0x147A88 Destruct_147A88(obj, x): the destructor body: the vtables 0x691508 (+0x3C), 0x6913E8 (+0x48),
// 0x6913A8 (+0x84) and 0x691528 (+0x34) go back in, the ids +0xE0, +0xE8, +0xF0, +0x108, +0x110, +0x118 are freed
// (func_1FEB08 (0x1FEB08)), +0xF8, +0x100 and 0x6F8880 are taken off the listener list +0x38 (func_1FEC30 (0x1FEC30))
// and
// the first two freed, then func_1FEFB0 (0x1FEFB0)(id, 2) for all eight in reverse and the base destructor
// func_1479C0
// (0x1479C0)(obj, x)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x147A88, Destruct_147A88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xB0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x691508u);
    g.st32(obj + 0x48, 0x6913E8u);
    g.st32(obj + 0x84, 0x6913A8u);
    g.st32(obj + 0x34, 0x691528u);
    const uint32_t list = obj + 0x38;
    const uint32_t freed[] = {0xE0u, 0xE8u, 0xF0u, 0x108u, 0x110u, 0x118u};
    for (const uint32_t off : freed)
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + off});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0xF8});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xF8});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0x100});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x100});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8880u});
    const uint32_t ids[] = {0x118u, 0x110u, 0x108u, 0x100u, 0xF8u, 0xF0u, 0xE8u, 0xE0u};
    for (const uint32_t off : ids)
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    call(rdram, ctx, runtime, 0x1479C0u, {obj, x});
    retVoid(ctx);
}
