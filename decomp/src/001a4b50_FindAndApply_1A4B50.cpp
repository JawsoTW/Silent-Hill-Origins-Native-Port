// 0x1A4B50 FindAndApply_1A4B50(a0, key, value): 0 unless key and value are set; found = 0x1A4D40(a0, key, value),
// then 0x1A4E80(found, value) when found.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A4B50, FindAndApply_1A4B50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t value = arg(ctx, 2);
    if (reg64(ctx, 5) == 0 || reg64(ctx, 6) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1A4D40u, {arg(ctx, 0), arg(ctx, 1), value});
    const uint64_t found = reg64(ctx, 2);
    if (found == 0)
    {
        setReg(ctx, 4, 0);
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1A4E80u, {static_cast<uint32_t>(found), value});
    retVoid(ctx);
}
