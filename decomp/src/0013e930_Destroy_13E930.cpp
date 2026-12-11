// 0x13E930 Destroy_13E930(obj, flags): a destructor: vtables +0x3C = 0x690000, +0x48 = 0x68FEE0, +0x84 =
// 0x68FEA0, +0x34 = 0x690020; func_1513F8 (0x1513F8)(*0x3384FC, obj + 0x44), func_13EBE0 (0x13EBE0)(obj) when +0x1C4
// is set, the messages 0x6BF880 and 0x6BF888 unregistered from obj + 0x38 (func_1FEC30 (0x1FEC30)), func_1FEB08
// (0x1FEB08) and the member destructor func_1FEFB0 (0x1FEFB0)(.., 2) on +0x1CC, then the base destructor func_13B858
// (0x13B858)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13E930, Destroy_13E930, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x690000u);
    g.st32(obj + 0x48, 0x68FEE0u);
    g.st32(obj + 0x84, 0x68FEA0u);
    g.st32(obj + 0x34, 0x690020u);
    setReg(ctx, 6, 0x68FEA0u); // a2/a3 still hold vtables at the call, as in the game
    setReg(ctx, 7, 0x690020u);
    call(rdram, ctx, runtime, 0x1513F8u, {g.ld32(0x3384FCu), obj + 0x44});
    if (g.ld32(obj + 0x1C4) != 0)
        call(rdram, ctx, runtime, 0x13EBE0u, {obj});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6BF880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6BF888u});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x1CC});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x1CC, 2});
    call(rdram, ctx, runtime, 0x13B858u, {obj, flags});
    retVoid(ctx);
}
