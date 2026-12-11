// 0x1794D0 RenderWithFog_1794D0(obj, x): EnableFog_1795E8 (0x1795E8)(obj), ClearGlobal33E668 (0x1DCFD0)(),
// func_25EA78 (0x25EA78)(obj->+0x58, 0x28, 0), func_25ECA0 (0x25ECA0)(0xD, 0, 0), func_158D90 (0x158D90)(x, 1),
// CallHook730FE8_179660 (0x179660)(obj), func_25ECA0(0x62, 0, 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1794D0, RenderWithFog_1794D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), x = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x1795E8u);
    call(rdram, ctx, runtime, 0x1DCFD0u);
    call(rdram, ctx, runtime, 0x25EA78u, {g.ld32(obj + 0x58), 0x28, 0});
    call(rdram, ctx, runtime, 0x25ECA0u, {0xD, 0, 0});
    setReg64(ctx, 4, x);
    setReg(ctx, 5, 1);
    call(rdram, ctx, runtime, 0x158D90u);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x179660u);
    call(rdram, ctx, runtime, 0x25ECA0u, {0x62, 0, 0});
    retVoid(ctx);
}
