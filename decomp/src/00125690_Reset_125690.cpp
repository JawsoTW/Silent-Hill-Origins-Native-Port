// 0x125690 Reset_125690(obj, x): func_1025D8 (0x1025D8)(obj, func_101A20 (0x101A20)(obj, 9999)) when
// +0xC4 is set; method 0x88 of obj's vtable at +0x34; func_1259D8 (0x1259D8)(obj); +0xBB0 = 0x68BB60; func_123820
// (0x123820)(obj, obj->+0xB68[obj->+0xB2C], 0, 0, 0); func_1019E0 (0x1019E0)(obj); func_100880 (0x100880)(obj, x);
// func_1671C8 (0x1671C8)(obj->+0xEAC, obj->+0xC4) when +0xEAC is set; then method 0x1D0 of the vtable
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125690, Reset_125690, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    if (g.ld32(obj + 0xC4) != 0)
    {
        const uint32_t r = call(rdram, ctx, runtime, 0x101A20u, {obj, 0x270F});
        call(rdram, ctx, runtime, 0x1025D8u, {obj, r});
    }
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x88));
    const uint32_t method = g.ld32(vtable + 0x8C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta});
    call(rdram, ctx, runtime, 0x1259D8u, {obj});
    g.st32(obj + 0xBB0, 0x68BB60u);
    const uint32_t slot = g.ld32(obj + 0xB2C) * 4 + g.ld32(obj + 0xB68);
    setReg(ctx, 2, 0x68BB60u);
    setReg(ctx, 3, obj + 0x320);
    call(rdram, ctx, runtime, 0x123820u, {obj, g.ld32(slot), 0, 0, 0, slot});
    call(rdram, ctx, runtime, 0x1019E0u, {obj});
    call(rdram, ctx, runtime, 0x100880u, {obj, x});
    if (g.ld32(obj + 0xEAC) != 0)
        call(rdram, ctx, runtime, 0x1671C8u, {g.ld32(obj + 0xEAC), g.ld32(obj + 0xC4)});
    const uint32_t vtable2 = g.ld32(obj + 0x34);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x1D0));
    const uint32_t method2 = g.ld32(vtable2 + 0x1D4);
    setReg(ctx, 2, vtable2);
    setReg(ctx, 3, method2);
    call(rdram, ctx, runtime, method2, {obj + delta2});
    retVoid(ctx);
}
