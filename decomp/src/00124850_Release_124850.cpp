// 0x124850 Release_124850(obj): when +0x44 is 1 and the item +0xC00 is set: method 0x40 of the item's
// vtable at +0x34 with (obj->+0xC->+0x7C->+0 or 0), then method 0x08 of the same table on the item's part at +4 with
// 3, and +0xC00 = 0; then when the short +0xBFE is above 0 the sound {obj->+0xBF8, obj} on the stack is stopped
// (func_1FF460 (0x1FF460)) unless the handle is the "none" handle *0x701A70 or its word +0 is 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x124850, Release_124850, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t item = g.ld32(obj + 0xC00);
    setReg(ctx, 2, g.ld32(obj + 0x44));
    if (g.ld32(obj + 0x44) == 1 && item != 0)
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
    setReg(ctx, 2, 0x700000u);
    if (static_cast<int16_t>(g.ld16(obj + 0xBFE)) <= 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t handle = g.ld32(obj + 0xBF8);
    g.st32(frame.at(4), obj);
    g.st32(frame.at(0), handle);
    if (handle != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(handle));
        if (g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    }
    retVoid(ctx);
}
