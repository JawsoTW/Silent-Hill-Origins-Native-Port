// 0x126878 TakeResult_126878(obj, out): when obj->+0xE60 is set: it is cleared, and when method 0xB0 of
// the member at obj + 0x44 (vtable at +0x48) with (the member) returns 0, the 12 bytes at +0xE70 go to out and it
// returns 1; otherwise returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126878, TakeResult_126878, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    if (g.ld32(obj + 0xE60) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(obj + 0xE60, 0);
    const uint32_t m = obj + 0x44;
    const uint32_t vtable = g.ld32(m + 0x4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
    const uint32_t method = g.ld32(vtable + 0xB4);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {m + delta, m});
    if (reg(ctx, 2) != 0)
    {
        ret(ctx, 0);
        return;
    }
    g.stu64(out, g.ldu64(obj + 0xE70));
    g.st32(out + 8, g.ld32(obj + 0xE78));
    ret(ctx, 1);
}
