// 0x1DF728 QuerySlot33E6C8(obj): 0 for a null obj (whole register); 1 if the word at obj + (offset at 0x33E6C8) is
// > 0; else r = 0, 0x2266F0(obj, 0x1DF9B0 (a callback), &r) and returns r (r on the stack: 0x20-byte frame, return
// address at +0x10).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DF728, QuerySlot33E6C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.st32(f.at(0), 0);
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, g.ld32(f.at(0)));
        return;
    }
    const uint32_t obj = arg(ctx, 0);
    const uint32_t offset = g.ld32(0x33E6C8u);
    setReg(ctx, 3, obj + offset);
    if (static_cast<int32_t>(g.ld32(obj + offset)) > 0)
    {
        ret(ctx, 1);
        return;
    }
    setReg(ctx, 2, 1);
    setReg(ctx, 6, f.at(0));
    setReg(ctx, 5, 0x1DF9B0u);
    call(rdram, ctx, runtime, 0x2266F0u);
    ret(ctx, g.ld32(f.at(0)));
}
