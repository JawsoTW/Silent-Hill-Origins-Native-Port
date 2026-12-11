// 0x190260 Reset_190260(obj): func_18E088 (0x18E088)(obj), func_18F060 (0x18F060)(obj), clears 0x20
// bytes at obj + 0x7C (memset_3124F4 (0x3124F4)), then obj->+0xAC = 1; returns what memset returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x190260, Reset_190260, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x18E088u);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x18F060u);
    call(rdram, ctx, runtime, 0x3124F4u, {static_cast<uint32_t>(obj) + 0x7Cu, 0, 0x20});
    setReg(ctx, 3, 1);
    g.st32(static_cast<uint32_t>(obj) + 0xAC, 1);
    retVoid(ctx);
}
