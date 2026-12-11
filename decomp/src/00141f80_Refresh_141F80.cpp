// 0x141F80 Refresh_141F80(obj): when func_1D8030 (0x1D8030)()->+0x14 is set: +0x4C = 1 << func_127010
// (0x127010)(it), and its low byte goes to byte 2 of obj->+0x44 when +0x50 is set; when +0x98 is set the 12 bytes at
// +0x74 are copied to +0x8C and +0x98 = 0; then unless *0x338474 or *0x338478 is set: +0x9C = 1 and method 0x40 of
// obj's vtable at +0x34 with 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x141F80, Refresh_141F80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t r = call(rdram, ctx, runtime, 0x1D8030u);
    const uint32_t s = g.ld32(r + 0x14);
    if (s != 0)
    {
        const uint32_t k = call(rdram, ctx, runtime, 0x127010u, {s});
        g.st32(obj + 0x4C, 1u << (k & 31));
        if (g.ld32(obj + 0x50) != 0)
        {
            setReg(ctx, 2, g.ld8(obj + 0x4C));
            g.st8(g.ld32(obj + 0x44) + 2, g.ld8(obj + 0x4C));
        }
    }
    if (g.ld32(obj + 0x98) != 0)
    {
        g.stu64(obj + 0x8C, g.ldu64(obj + 0x74));
        g.st32(obj + 0x94, g.ld32(obj + 0x7C));
        g.st32(obj + 0x98, 0);
    }
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(0x338474u) != 0 || g.ld32(0x338478u) != 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(obj + 0x9C, 1);
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
    const uint32_t method = g.ld32(vtable + 0x44);
    setReg(ctx, 2, method);
    setReg(ctx, 3, vtable);
    call(rdram, ctx, runtime, method, {obj + delta, 0});
    retVoid(ctx);
}
