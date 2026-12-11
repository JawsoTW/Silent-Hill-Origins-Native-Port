// 0x1AE310 AddEntry_1AE310(obj, name, value): with a name: entry +0xBC (0x1C bytes from +0x4C) gets +0x4C = handle
// 0x1F3648(name, 1), or when there is none the old +0x50 is freed and +0x50 = +0x4C = 0x206EA8(name, 0, 0); +0x54 =
// value; the count +0xBC grows and 0x1AD5A0(obj) runs.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AE310, AddEntry_1AE310, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1), value = arg(ctx, 2);
    if (name == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t slot = g.ld32(obj + 0xBCu) * 0x1Cu + obj + 0x50u;
    uint32_t h = call(rdram, ctx, runtime, 0x1F3648u, {name, 1});
    if (h == 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(slot)});
        h = call(rdram, ctx, runtime, 0x206EA8u, {name, 0, 0});
        g.st32(slot, h);
    }
    setReg(ctx, 5, g.ld32(obj + 0xBCu) * 0x1Cu);
    g.st32(g.ld32(obj + 0xBCu) * 0x1Cu + obj + 0x4Cu, h);
    g.st32(g.ld32(obj + 0xBCu) * 0x1Cu + obj + 0x54u, value);
    setReg(ctx, 3, g.ld32(obj + 0xBCu) * 0x1Cu + obj);
    setReg(ctx, 2, g.ld32(obj + 0xBCu) + 1u);
    g.st32(obj + 0xBCu, g.ld32(obj + 0xBCu) + 1u);
    call(rdram, ctx, runtime, 0x1AD5A0u, {obj});
    retVoid(ctx);
}
