// 0x142048 Start_142048(obj): once (obj->+0x98 set to 1): copies the 12 bytes at +0x80 to +0x8C, +0x4C =
// 0xFC and that byte into byte 2 of obj->+0x44, then method 0x40 of obj's vtable at +0x34 with (obj->+0x50, the
// vtable, obj)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x142048, Start_142048, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t started = g.ld32(obj + 0x98);
    setReg(ctx, 2, started);
    if (started != 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(obj + 0x98, 1);
    g.stu64(obj + 0x8C, g.ldu64(obj + 0x80));
    g.st32(obj + 0x94, g.ld32(obj + 0x88));
    g.st32(obj + 0x4C, 0xFC);
    g.st8(g.ld32(obj + 0x44) + 2, g.ld8(obj + 0x4C));
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
    const uint32_t method = g.ld32(vtable + 0x44);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, g.ld32(obj + 0x50), vtable, obj});
    retVoid(ctx);
}
