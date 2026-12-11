// 0x1DD8D0 Call1DC9E8WithWordAt(obj, pv): when pv is non-null (whole register), 0x1DC9E8(obj, word at pv). Returns
// obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DD8D0, Call1DC9E8WithWordAt, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), pv = reg64(ctx, 5);
    if (pv != 0)
    {
        setReg(ctx, 5, g.ld32(static_cast<uint32_t>(pv)));
        call(rdram, ctx, runtime, 0x1DC9E8u);
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
