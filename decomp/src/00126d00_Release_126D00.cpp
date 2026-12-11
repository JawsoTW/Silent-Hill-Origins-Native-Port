// 0x126D00 Release_126D00(obj, x): when c = obj->+0xC00 is set: method 0x40 of c (vtable at +0x34) with (the
// word at x->+0x7C when that pointer is set, else 0); func_105848 (0x105848)(obj->+0xC70, 0) when that is set, and
// func_167260 (0x167260)(obj->+0xEAC, x) when that is set
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126D00, Release_126D00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const uint32_t c = g.ld32(obj + 0xC00);
    if (c != 0)
    {
        const uint32_t vt = g.ld32(c + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vt + 0x40));
        const uint32_t named = g.ld32(x + 0x7C);
        setReg(ctx, 3, vt);
        setReg(ctx, 2, g.ld32(vt + 0x44));
        call(rdram, ctx, runtime, g.ld32(vt + 0x44), {c + delta, named != 0 ? g.ld32(named) : 0u, vt + 0x40});
    }
    if (g.ld32(obj + 0xC70) != 0)
        call(rdram, ctx, runtime, 0x105848u, {g.ld32(obj + 0xC70), 0});
    if (g.ld32(obj + 0xEAC) != 0)
        call(rdram, ctx, runtime, 0x167260u, {g.ld32(obj + 0xEAC), x});
    retVoid(ctx);
}
