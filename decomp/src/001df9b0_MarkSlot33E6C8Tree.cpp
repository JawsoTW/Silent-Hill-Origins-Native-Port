// 0x1DF9B0 MarkSlot33E6C8Tree(obj, out): the callback 0x1DF728 walks with: for a non-null obj (whole register), if
// the word at obj + (offset at 0x33E6C8) is > 0 then *out = 1; then 0x2266F0(obj, 0x1DF9B0 (itself), out) (its
// children). Returns obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DF9B0, MarkSlot33E6C8Tree, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), out = reg64(ctx, 5);
    setReg64(ctx, 6, out);
    if (obj64 == 0)
    {
        setReg64(ctx, 2, obj64);
        retVoid(ctx);
        return;
    }
    const uint32_t obj = static_cast<uint32_t>(obj64);
    const uint32_t offset = g.ld32(0x33E6C8u);
    setReg(ctx, 3, obj + offset);
    if (static_cast<int32_t>(g.ld32(obj + offset)) > 0)
        g.st32(static_cast<uint32_t>(out), 1);
    setReg(ctx, 2, 1);
    setReg(ctx, 5, 0x1DF9B0u);
    call(rdram, ctx, runtime, 0x2266F0u);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
