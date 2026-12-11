// 0x172028 AddPending_172028(obj, x): once only (obj->+0x2C) and only while the owner obj->+0 has +0xE4 set: x
// (when not 0) goes into the 8-slot array obj->+0x8 (count at +0x28) while there is room, the owner's virtual method
// at vtable +0x34 slot 0x58 (int16 delta at +0x58, method at +0x5C) runs, +0x2C = 1; returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x172028, AddPending_172028, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    if (const uint32_t done = g.ld32(obj + 0x2C); done != 0)
        return ret(ctx, done);
    const uint32_t owner = g.ld32(obj);
    if (g.ld32(owner + 0xE4) == 0)
        return ret(ctx, owner);
    const uint32_t count = g.ld32(obj + 0x28);
    if (count < 8 && x != 0)
    {
        g.st32(obj + 8 + (count << 2), static_cast<uint32_t>(x));
        g.st32(obj + 0x28, g.ld32(obj + 0x28) + 1);
    }
    const uint32_t current = g.ld32(obj);
    setReg(ctx, 6, current);
    if (g.ld32(current + 0xE4) != 0)
    {
        const uint32_t vtable = g.ld32(current + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58));
        const uint32_t method = g.ld32(vtable + 0x5C);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        setReg(ctx, 4, current + delta);
        call(rdram, ctx, runtime, method);
    }
    g.st32(obj + 0x2C, 1);
    ret(ctx, 1);
}
