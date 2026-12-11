// 0x1EDF58 ReleaseRefOrFree1EC150(obj): if the count at obj+0 is < 2, 0x1EC150(obj, ...); else count -= 1. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EDF58, ReleaseRefOrFree1EC150, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int32_t count = static_cast<int32_t>(g.ld32(obj));
    if (count < 2)
    {
        setReg(ctx, 3, static_cast<uint32_t>(count));
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x1EC150u);
    }
    else
        g.st32(obj, static_cast<uint32_t>(count - 1));
    ret(ctx, 1);
}
