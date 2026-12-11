// 0x13BD28 SetCurrent_13BD28(obj, x): when x is not already obj->+0xC8: method 0x60 of obj's vtable at
// +0x34 with (the old one) when there is one, obj->+0xC8 = x, then method 0x58 with (x) when x is set
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13BD28, SetCurrent_13BD28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    const uint32_t cur = g.ld32(obj + 0xC8);
    if (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(cur))) == x)
    {
        retVoid(ctx);
        return;
    }
    if (cur != 0)
    {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x60));
        const uint32_t method = g.ld32(vtable + 0x64);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {obj + delta, cur});
    }
    g.st32(obj + 0xC8, static_cast<uint32_t>(x));
    if (x != 0)
    {
        const uint32_t vtable2 = g.ld32(obj + 0x34);
        const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x58));
        const uint32_t method2 = g.ld32(vtable2 + 0x5C);
        setReg(ctx, 2, vtable2);
        setReg(ctx, 3, method2);
        call(rdram, ctx, runtime, method2, {obj + delta2, static_cast<uint32_t>(x)});
    }
    retVoid(ctx);
}
