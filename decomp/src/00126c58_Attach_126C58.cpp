// 0x126C58 Attach_126C58(obj, x): when x is set: method 0x38 of obj->+0xC00 (vtable at +0x34) with (the word
// at x->+0x7C when that pointer is set, else 0; 0) when +0xC00 is set; func_105848 (0x105848)(obj->+0xC70, the word
// +4
// at x->+0x7C, or 0) when +0xC70 is set; func_1671D0 (0x1671D0)(obj->+0xEAC, x) when +0xEAC is set
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126C58, Attach_126C58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x64 = reg64(ctx, 5);
    if (x64 == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t x = static_cast<uint32_t>(x64);
    const uint32_t c = g.ld32(obj + 0xC00);
    if (c != 0)
    {
        const uint32_t vt = g.ld32(c + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vt + 0x38));
        const uint32_t named = g.ld32(x + 0x7C);
        setReg(ctx, 3, vt);
        setReg(ctx, 2, g.ld32(vt + 0x3C));
        call(rdram, ctx, runtime, g.ld32(vt + 0x3C), {c + delta, named != 0 ? g.ld32(named) : 0u, 0});
    }
    setReg(ctx, 2, g.ld32(obj + 0xC70));
    if (g.ld32(obj + 0xC70) != 0)
    {
        const uint32_t named = g.ld32(x + 0x7C);
        call(rdram, ctx, runtime, 0x105848u, {g.ld32(obj + 0xC70), named != 0 ? g.ld32(named + 4) : 0u});
    }
    if (g.ld32(obj + 0xEAC) != 0)
        call(rdram, ctx, runtime, 0x1671D0u, {g.ld32(obj + 0xEAC), x});
    retVoid(ctx);
}
