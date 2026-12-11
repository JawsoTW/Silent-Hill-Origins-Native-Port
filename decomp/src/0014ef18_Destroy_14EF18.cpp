// 0x14EF18 Destroy_14EF18(obj, flags): a destructor: vtables +0xC = 0x691F08 and +4 = 0x691F20; when
// obj->+0xD4 is set func_14E2B8 (0x14E2B8)(obj, 0) and func_14F1D0 (0x14F1D0)(obj); the member destructor func_10F158
// (0x10F158)(obj + 8, 0), +4 = the base vtable 0x68F600, and frees obj (func_2022E0 (0x2022E0)) when flags & 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14EF18, Destroy_14EF18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t d4 = g.ld32(obj + 0xD4);
    g.st32(obj + 0xC, 0x691F08u);
    g.st32(obj + 4, 0x691F20u);
    if (d4 != 0)
    {
        call(rdram, ctx, runtime, 0x14E2B8u, {obj, 0});
        call(rdram, ctx, runtime, 0x14F1D0u, {obj});
    }
    call(rdram, ctx, runtime, 0x10F158u, {obj + 8, 0});
    g.st32(obj + 4, 0x68F600u);
    setReg(ctx, 2, 0x68F600u);
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
