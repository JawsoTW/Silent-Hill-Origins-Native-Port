// 0x1721B8 AddChild_1721B8(obj, child): when obj holds fewer than 8 (the count at +0x28), a non-null child
// goes into the next of the slots at +8 and is counted; then, when the owner obj->+0 has its +0xE4 set, the owner's
// virtual method at vtable +0x58 is called
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1721B8, AddChild_1721B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), child = arg(ctx, 1);
    const uint32_t n = g.ld32(obj + 0x28);
    setReg(ctx, 3, n);
    setReg(ctx, 2, n < 8);
    if (n < 8 && child != 0)
    {
        g.st32(obj + 8 + 4 * n, child);
        g.st32(obj + 0x28, n + 1);
        setReg(ctx, 2, obj + 4 * n);
        setReg(ctx, 3, n + 1);
    }
    const uint32_t owner = g.ld32(obj);
    setReg(ctx, 6, owner);
    setReg(ctx, 2, g.ld32(owner + 0xE4));
    if (g.ld32(owner + 0xE4) != 0)
    {
        const uint32_t vtable = g.ld32(owner + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58));
        const uint32_t method = g.ld32(vtable + 0x5C);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {owner + delta});
    }
    retVoid(ctx);
}
