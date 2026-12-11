// 0x124738 Release_124738(obj): when +0xC70 is set, func_1058A0 (0x1058A0)(it, 0) and the message 0x6F8888
// unregistered from obj + 0x38 (func_1FEC30 (0x1FEC30)); func_1019F0 (0x1019F0)(obj); unless +0x44 is 1 the item
// +0xC00 released as in Release_124650 (methods 0x40 and 0x08 of its vtable, +0xC00 = 0); then the +0xC70 tear-down
// of Release_124650 (func_1058A0, func_1FEC30, func_105848 (0x105848), func_104320 (0x104320)(it, 3), +0xC70 = 0)
// and func_1029C8 (0x1029C8)(obj)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x124738, Release_124738, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0xC70) != 0)
    {
        call(rdram, ctx, runtime, 0x1058A0u, {g.ld32(obj + 0xC70), 0});
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8888u});
    }
    call(rdram, ctx, runtime, 0x1019F0u, {obj});
    if ((g.ld32(obj + 0x44) ^ 1) != 0)
    {
        const uint32_t item = g.ld32(obj + 0xC00);
        setReg(ctx, 6, item);
        if (item != 0)
        {
            const uint32_t vtable = g.ld32(item + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
            const uint32_t list = g.ld32(g.ld32(obj + 0xC) + 0x7C);
            const uint32_t first = list != 0 ? g.ld32(list) : 0u;
            const uint32_t method = g.ld32(vtable + 0x44);
            setReg(ctx, 2, method);
            setReg(ctx, 3, delta);
            call(rdram, ctx, runtime, method, {item + delta, first, item, vtable + 0x40});
            const uint32_t item2 = g.ld32(obj + 0xC00);
            setReg(ctx, 6, item2);
            if (item2 != 0)
            {
                const uint32_t vtable2 = g.ld32(item2 + 0x34);
                const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 8));
                const uint32_t method2 = g.ld32(vtable2 + 0xC);
                setReg(ctx, 2, method2);
                setReg(ctx, 3, vtable2);
                call(rdram, ctx, runtime, method2, {item2 + 4 + delta2, 3, item2 + 4});
            }
            g.st32(obj + 0xC00, 0);
        }
    }
    if (g.ld32(obj + 0xC70) != 0)
    {
        call(rdram, ctx, runtime, 0x1058A0u, {g.ld32(obj + 0xC70), 0});
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8888u});
        call(rdram, ctx, runtime, 0x105848u, {g.ld32(obj + 0xC70), 0});
        if (g.ld32(obj + 0xC70) != 0)
            call(rdram, ctx, runtime, 0x104320u, {g.ld32(obj + 0xC70), 3});
        g.st32(obj + 0xC70, 0);
    }
    call(rdram, ctx, runtime, 0x1029C8u, {obj});
    retVoid(ctx);
}
