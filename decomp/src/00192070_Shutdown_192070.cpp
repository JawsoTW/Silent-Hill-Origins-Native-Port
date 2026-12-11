// 0x192070 Shutdown_192070(obj): +0x100 = 0; func_1FEC30 (0x1FEC30)(obj + 0x78, 0x6F8880); when obj->+0xF4 (an
// object) is set, its virtual method at vtable +0x34 slot 8 (int16 delta at +8, method at +0xC) runs with (it + 4 +
// delta, 3, it + 4); +0xF4 = 0; frees obj->+0xF8 (func_2022E0 (0x2022E0)), +0xF8 = 0; then obj's own virtual method
// at vtable +0x30 slot 0x58 (delta at +0x58, method at +0x5C)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x192070, Shutdown_192070, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x100, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x78, 0x6F8880u});
    const uint32_t child = g.ld32(obj + 0xF4);
    setReg(ctx, 5, 3);
    if (child != 0)
    {
        const uint32_t vtable = g.ld32(child + 0x34);
        const uint32_t base = child + 4;
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 8));
        const uint32_t method = g.ld32(vtable + 0xC);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, method);
        call(rdram, ctx, runtime, method, {base + delta, 3, base});
    }
    const uint32_t buffer = g.ld32(obj + 0xF8);
    g.st32(obj + 0xF4, 0);
    call(rdram, ctx, runtime, 0x2022E0u, {buffer});
    const uint32_t vtable = g.ld32(obj + 0x30);
    g.st32(obj + 0xF8, 0);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58));
    const uint32_t method = g.ld32(vtable + 0x5C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    setReg(ctx, 4, obj + delta);
    call(rdram, ctx, runtime, method);
    retVoid(ctx);
}
