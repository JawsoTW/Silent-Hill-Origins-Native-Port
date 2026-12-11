// 0x12BA90 Refresh_12BA90(obj): with m = obj + 0x40: func_126100 (0x126100)(m), +0x2BC8 = 0, +0x2BF0 = 1 when
// the name func_1A0860 (0x1A0860)(obj + 0x360) starts with the 4 bytes at 0x68CA00 (func_312DE0 (0x312DE0)), else 0;
// then unless m->+0xF54 is 3, func_1269C0 (0x1269C0)(m) when func_317258 (0x317258)(that name, 0x68CA08) is 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12BA90, Refresh_12BA90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t m = obj + 0x40;
    call(rdram, ctx, runtime, 0x126100u, {m});
    g.st32(obj + 0x2BC8, 0);
    const uint32_t name = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x360});
    g.st32(obj + 0x2BF0, call(rdram, ctx, runtime, 0x312DE0u, {name, 0x68CA00u, 4}) == 0 ? 1u : 0u);
    setReg(ctx, 2, g.ld32(m + 0xF54) ^ 3);
    if (g.ld32(m + 0xF54) == 3)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t name2 = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x360});
    if (call(rdram, ctx, runtime, 0x317258u, {name2, 0x68CA08u}) == 0)
        call(rdram, ctx, runtime, 0x1269C0u, {m});
    retVoid(ctx);
}
