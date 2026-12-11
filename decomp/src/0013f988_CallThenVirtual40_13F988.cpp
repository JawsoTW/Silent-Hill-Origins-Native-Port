// 0x13F988 CallThenVirtual40_13F988(obj, x): func_1004C8 (0x1004C8)(obj, x), then the virtual call at
// slot +0x40 of obj's vtable (obj->+0x34) with x; returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13F988, CallThenVirtual40_13F988, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1004C8u);
    setReg64(ctx, 5, x);
    {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
        const uint32_t method = g.ld32(vtable + 0x44);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        setReg(ctx, 4, obj + static_cast<uint32_t>(delta));
        call(rdram, ctx, runtime, method);
    }
    retVoid(ctx);
}
