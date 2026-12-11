// 0x126010 UpdateFlag_126010(obj, ?, p): obj->+0xCD4 = 0 unless obj->+0xDF0 and p are set and obj->+0xC94
// is 0; then it is 1, and when q = p->+0x1C is set with *q == 2, it goes back to 0 when method 0xF8 of the object q -
// 0x44 (vtable at +0x34) returns nonzero
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126010, UpdateFlag_126010, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t p = reg64(ctx, 6);
    setReg(ctx, 2, g.ld32(obj + 0xDF0));
    if (g.ld32(obj + 0xDF0) == 0 || p == 0)
    {
        g.st32(obj + 0xCD4, 0);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0xC94));
    if (g.ld32(obj + 0xC94) != 0)
    {
        g.st32(obj + 0xCD4, 0);
        retVoid(ctx);
        return;
    }
    g.st32(obj + 0xCD4, 1);
    const uint32_t q = g.ld32(static_cast<uint32_t>(p) + 0x1C);
    setReg(ctx, 2, 2);
    if (q == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 3, g.ld32(q));
    if (g.ld32(q) != 2)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t other = q - 0x44;
    const uint32_t vtable = g.ld32(other + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xF8));
    const uint32_t method = g.ld32(vtable + 0xFC);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {other + delta, other});
    if (reg(ctx, 2) != 0)
        g.st32(obj + 0xCD4, 0);
    retVoid(ctx);
}
