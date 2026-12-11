// 0x170C58 SetMode_170C58(obj, mode): deletes the current mode object +0xD0 (its virtual destructor: vtable +4,
// this-adjust +8, function +0xC, called with 3) and makes the new one (func_2023C0 (0x2023C0)(size, 2), then its
// constructor with obj): 0 InitVtable695830 (0x171CD0, 8 bytes), 1 ClearFields_171DF8 (0x171DF8, 0x2C), 2
// ClearFields_171FD0 (0x171FD0, 0x30), 3 ClearFields_1720C8 (0x1720C8, 0x2C); other modes leave +0xD0 empty. v0 is the
// new object or what the game leaves.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x170C58, SetMode_170C58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int64_t mode = static_cast<int64_t>(reg64(ctx, 5)); // compared as the whole register
    const Frame frame(ctx, 0x30);
    if (const uint32_t old = g.ld32(obj + 0xD0); old != 0)
    {
        const uint32_t vtable = g.ld32(old + 4);
        const int32_t adjust = static_cast<int16_t>(g.ld16(vtable + 8));
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, g.ld32(vtable + 0xC));
        setReg(ctx, 4, old + adjust);
        setReg(ctx, 5, 3);
        setReg(ctx, 6, old);
        call(rdram, ctx, runtime, g.ld32(vtable + 0xC));
        g.st32(obj + 0xD0, 0);
    }
    uint32_t size, construct;
    switch (mode)
    {
    case 0: size = 8; construct = 0x171CD0u; break;
    case 1: size = 0x2C; construct = 0x171DF8u; break;
    case 2: size = 0x30; construct = 0x171FD0u; break;
    case 3: size = 0x2C; construct = 0x1720C8u; break;
    default:
        return ret(ctx, mode < 2 ? 1u : 3u);
    }
    const uint32_t made = call(rdram, ctx, runtime, 0x2023C0u, {size, 2});
    g.st32(obj + 0xD0, call(rdram, ctx, runtime, construct, {made, obj}));
    retVoid(ctx);
}
