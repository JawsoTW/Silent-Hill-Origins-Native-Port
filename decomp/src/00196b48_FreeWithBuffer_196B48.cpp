// 0x196B48 FreeWithBuffer_196B48(obj): func_202350 (0x202350)(obj->+0x4) when that is set, then func_2022E0
// (0x2022E0)(obj) (frees it); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x196B48, FreeWithBuffer_196B48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t buffer = g.ld32(static_cast<uint32_t>(obj) + 4);
    setReg(ctx, 4, buffer);
    if (buffer != 0)
        call(rdram, ctx, runtime, 0x202350u);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
