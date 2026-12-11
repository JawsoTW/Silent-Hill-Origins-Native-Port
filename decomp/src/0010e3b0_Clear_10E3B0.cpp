// 0x10E3B0 Clear_10E3B0(obj): when obj->+8 is set: the handle h = obj->+0x1244 is closed when set
// (func_2E9D80 (0x2E9D80)(h, 1), func_2DA708 (0x2DA708)(h, 0, 0)) and +0x1244 = 0; the two names at +0x12D0 and
// +0x1358
// emptied (first byte 0, and the words 0x80 and 0x84 after them = 0), +8, +0x13E0, +0x13E4, +0x13E8 = 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10E3B0, Clear_10E3B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 8));
    if (g.ld32(obj + 8) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t h = g.ld32(obj + 0x1244);
    if (h != 0)
    {
        call(rdram, ctx, runtime, 0x2E9D80u, {h, 1});
        call(rdram, ctx, runtime, 0x2DA708u, {h, 0, 0});
    }
    g.st32(obj + 0x1244, 0);
    for (const uint32_t name : {obj + 0x12D0, obj + 0x1358})
    {
        g.st8(name, 0);
        g.st32(name + 0x84, 0);
        g.st32(name + 0x80, 0);
    }
    g.st32(obj + 8, 0);
    g.st32(obj + 0x13E0, 0);
    g.st32(obj + 0x13E4, 0);
    g.st32(obj + 0x13E8, 0);
    setReg(ctx, 3, obj + 0x1358);
    ret(ctx, obj + 0x12D0);
}
