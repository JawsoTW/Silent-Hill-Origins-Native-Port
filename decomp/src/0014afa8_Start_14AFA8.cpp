// 0x14AFA8 Start_14AFA8(obj): obj->+0x68 = 1, func_1FF260 (0x1FF260)(obj + 0x38, 0x6F8900, 0, 0xFFFF), then
// with s = func_1D8030 (0x1D8030)()->+0x14 when set: method 0x38 of obj's vtable at +0x34 with (s->+0x40 + 0x10) and
// func_1FC840 (0x1FC840)(s + 4)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14AFA8, Start_14AFA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x68, 1);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8900u, 0, 0xFFFF});
    const uint32_t r = call(rdram, ctx, runtime, 0x1D8030u);
    const uint32_t sub = g.ld32(r + 0x14);
    if (sub == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
    const uint32_t method = g.ld32(vtable + 0x3C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, g.ld32(sub + 0x40) + 0x10});
    call(rdram, ctx, runtime, 0x1FC840u, {sub + 4});
    retVoid(ctx);
}
