// 0x148FD8 Destruct_148FD8(obj, x): the destructor body: the vtables 0x691780 (+0x3C), 0x691660 (+0x48), 0x691620
// (+0x84) and 0x6917A0 (+0x34) go back in, the ids at +0xE0, +0x100, +0xF8 are freed with func_1FEB08 (0x1FEB08),
// +0xE8
// and +0xF0 are taken off the listener list +0x38 (func_1FEC30 (0x1FEC30)) and freed, so is 0x6F8880, then
// func_1FEFB0 (0x1FEFB0)(id, 2) for +0x100, +0xF8, +0xF0, +0xE8, +0xE0 and the base destructor func_1479C0 (0x1479C0)
// (obj, x)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x148FD8, Destruct_148FD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x691780u);
    g.st32(obj + 0x48, 0x691660u);
    g.st32(obj + 0x84, 0x691620u);
    g.st32(obj + 0x34, 0x6917A0u);
    const uint32_t list = obj + 0x38;
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xE0});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x100});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xF8});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0xE8});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xE8});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0xF0});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xF0});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8880u});
    const uint32_t ids[] = {0x100u, 0xF8u, 0xF0u, 0xE8u, 0xE0u};
    for (const uint32_t id : ids)
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + id, 2});
    call(rdram, ctx, runtime, 0x1479C0u, {obj, x});
    retVoid(ctx);
}
