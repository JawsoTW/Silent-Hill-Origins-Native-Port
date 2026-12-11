// 0x1DE650 Call256598With1DE5C8(obj, x): if the word at obj+0x18 is set, 0x256598(it, 0x1DE5C8 (a callback), x).
// Returns obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DE650, Call256598With1DE5C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t list = g.ld32(static_cast<uint32_t>(obj) + 0x18u);
    setReg(ctx, 4, list);
    setReg64(ctx, 6, reg64(ctx, 5));
    if (list != 0)
    {
        setReg(ctx, 5, 0x1DE5C8u);
        call(rdram, ctx, runtime, 0x256598u);
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
