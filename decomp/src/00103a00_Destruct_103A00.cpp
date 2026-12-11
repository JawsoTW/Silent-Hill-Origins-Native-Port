// 0x103A00 Destruct_103A00(obj, x): the destructor body: the vtables 0x689738 (+0x3C), 0x689618 (+0x48), 0x6895D8
// (+0x84) and 0x689758 (+0x34) go back in, a child at +0xD8 is released (func_1081F0 (0x1081F0)(it, 3)) and cleared,
// with +0xFC set the listeners 0x6CBCF0 and 0x6CBCF8 are taken off the list +0x38 (func_1FEC30 (0x1FEC30)), the ids
// +0xDC/+0xE4/+0xEC/+0xF4 are taken off and freed (func_1FEB08 (0x1FEB08)), then func_1FEFB0 (0x1FEFB0)(id, 2) for
// them
// in reverse and the base destructor func_13B858 (0x13B858)(obj, x)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x103A00, Destruct_103A00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x689738u);
    const uint32_t child = g.ld32(obj + 0xD8);
    g.st32(obj + 0x48, 0x689618u);
    g.st32(obj + 0x84, 0x6895D8u);
    g.st32(obj + 0x34, 0x689758u);
    setReg(ctx, 7, child);
    if (child != 0)
    {
        call(rdram, ctx, runtime, 0x1081F0u, {child, 3});
        g.st32(obj + 0xD8, 0);
    }
    const uint32_t list = obj + 0x38;
    if (g.ld32(obj + 0xFC) != 0)
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6CBCF0u});
        call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6CBCF8u});
    }
    const uint32_t ids[] = {0xDCu, 0xE4u, 0xECu, 0xF4u};
    for (const uint32_t off : ids)
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + off});
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + off});
    }
    for (int i = 3; i >= 0; --i)
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + ids[i], 2});
    call(rdram, ctx, runtime, 0x13B858u, {obj, x});
    retVoid(ctx);
}
