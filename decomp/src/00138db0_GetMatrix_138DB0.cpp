// 0x138DB0 GetMatrix_138DB0(out, obj): r = func_1376D8 (0x1376D8)(obj->+0x16CC, 0x63); unless r is -1 the 0x40
// bytes at +0x50 of ((obj->+0x16CC->+0x10) + r * 16)->+0xC are copied to out
#include "ps2x_decomp.h"

PS2X_DECOMP(0x138DB0, GetMatrix_138DB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), obj = arg(ctx, 1);
    const uint32_t set = g.ld32(obj + 0x16CC);
    const uint32_t r = call(rdram, ctx, runtime, 0x1376D8u, {set, 0x63});
    if (r == 0xFFFFFFFFu)
    {
        setReg(ctx, 3, r << 4);
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const uint32_t from = g.ld32((r << 4) + g.ld32(set + 0x10) + 0xC);
    for (uint32_t i = 0; i < 0x40; i += 8)
        g.stu64(out + i, g.ldu64(from + 0x50 + i));
    setReg64(ctx, 3, g.ldu64(from + 0x78));
    setReg64(ctx, 5, g.ldu64(from + 0x80));
    setReg64(ctx, 6, g.ldu64(from + 0x88));
    setReg64(ctx, 4, from);
    setReg64(ctx, 2, g.ldu64(from + 0x70));
    retVoid(ctx);
}
