// 0x172220 RemovePending_172220(obj, x): takes x out of the array obj->+0x8 (count at +0x28) by moving the last
// entry into its place (x goes to the last slot and the count drops); then, when the owner obj->+0 has +0xE4 set,
// the owner's virtual method at vtable +0x34 slot 0x60 (int16 delta at +0x60, method at +0x64) runs
#include "ps2x_decomp.h"

PS2X_DECOMP(0x172220, RemovePending_172220, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    const uint32_t array = obj + 8;
    uint32_t i = 0;
    if (g.ld32(obj + 0x28) != 0 && x != 0)
    {
        setReg(ctx, 8, array);
        for (;;)
        {
            if (sext(g.ld32(array + (i << 2))) == x)
            {
                g.st32(array + (i << 2), g.ld32(array + ((g.ld32(obj + 0x28) - 1) << 2)));
                g.st32(array + ((g.ld32(obj + 0x28) - 1) << 2), static_cast<uint32_t>(x));
                g.st32(obj + 0x28, g.ld32(obj + 0x28) - 1);
                break;
            }
            ++i;
            if (!(i < sext(g.ld32(obj + 0x28))))
                break;
        }
    }
    setReg(ctx, 7, i);
    const uint32_t owner = g.ld32(obj);
    setReg(ctx, 6, owner);
    const uint32_t active = g.ld32(owner + 0xE4);
    if (active == 0)
        return ret(ctx, 0);
    const uint32_t vtable = g.ld32(owner + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x60));
    const uint32_t method = g.ld32(vtable + 0x64);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    setReg(ctx, 4, owner + delta);
    call(rdram, ctx, runtime, method);
    retVoid(ctx);
}
