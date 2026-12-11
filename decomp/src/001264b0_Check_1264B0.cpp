// 0x1264B0 Check_1264B0(obj): obj->+0xC94 = 0; asks obj's virtual method at vtable (+0x34) +0xB0 about
// 0x68BE60, and when that says no, about 0x68BE50
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1264B0, Check_1264B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xC94, 0);
    {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
        const uint32_t method = g.ld32(vtable + 0xB4);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {obj + delta, 0x68BE60u});
    }
    if (reg(ctx, 2) == 0)
    {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
        const uint32_t method = g.ld32(vtable + 0xB4);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {obj + delta, 0x68BE50u});
    }
    retVoid(ctx);
}
