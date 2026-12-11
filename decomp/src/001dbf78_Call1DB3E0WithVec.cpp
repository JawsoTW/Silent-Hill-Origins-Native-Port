// 0x1DBF78 Call1DB3E0WithVec(obj, v): when v is non-null (whole register), 0x1DB3E0(obj, v[0], v[1], v[2]) (words).
// Returns obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DBF78, Call1DB3E0WithVec, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), v = reg64(ctx, 5);
    if (v != 0)
    {
        const uint32_t p = static_cast<uint32_t>(v);
        setReg(ctx, 7, g.ld32(p + 8u));
        setReg(ctx, 5, g.ld32(p));
        setReg(ctx, 6, g.ld32(p + 4u));
        call(rdram, ctx, runtime, 0x1DB3E0u);
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
