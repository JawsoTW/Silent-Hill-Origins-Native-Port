// 0x125CE0 Release_125CE0(obj): when c = obj->+0xC00 is set: method 0x40 of c (vtable at +0x34) with (the
// word at obj->+0xC->+0x7C when that pointer is set, else 0), then, when +0xC00 is still set, method 8 of its part at
// +4 with (3), and +0xC00 = 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125CE0, Release_125CE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t c = g.ld32(obj + 0xC00);
    if (c == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t vt = g.ld32(c + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vt + 0x40));
    const uint32_t named = g.ld32(g.ld32(obj + 0xC) + 0x7C);
    const uint32_t x = named != 0 ? g.ld32(named) : 0u;
    setReg(ctx, 3, static_cast<uint32_t>(delta));
    setReg(ctx, 2, g.ld32(vt + 0x44));
    call(rdram, ctx, runtime, g.ld32(vt + 0x44), {c + delta, x, c, vt + 0x40});
    const uint32_t c2 = g.ld32(obj + 0xC00);
    setReg(ctx, 5, 3);
    if (c2 != 0)
    {
        const uint32_t part = c2 + 4;
        const uint32_t vtable = g.ld32(c2 + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x8));
        const uint32_t method = g.ld32(vtable + 0xC);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {part + delta, 3, part});
        g.st32(obj + 0xC00, 0);
    }
    else
        g.st32(obj + 0xC00, 0);
    retVoid(ctx);
}
