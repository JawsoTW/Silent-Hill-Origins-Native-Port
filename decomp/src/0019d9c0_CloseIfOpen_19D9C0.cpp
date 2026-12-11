// 0x19D9C0 CloseIfOpen_19D9C0(obj): func_22ADD0 (0x22ADD0)(obj) when obj->+0x54 is 1; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D9C0, CloseIfOpen_19D9C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg(ctx, 3, 1);
    if (g.ld32(static_cast<uint32_t>(obj) + 0x54) == 1)
        call(rdram, ctx, runtime, 0x22ADD0u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
