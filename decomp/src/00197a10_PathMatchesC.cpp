// 0x197A10 PathMatchesC(obj, s): 0 when obj->+0x9DC is 0; 1 when s is 0 (all 64 bits); else 1 when
// 0x312DE0(name, s, strlen (0x312AE0)(s)) returns 0 (all 64 bits), else 0; name = obj + 0xC, past a leading
// '/'
#include "ps2x_decomp.h"

PS2X_DECOMP(0x197A10, PathMatchesC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), s = arg(ctx, 1);
    if (g.ld32(obj + 0x9DC) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t name = g.ld8(obj + 0xC) == 0x2F ? obj + 0xD : obj + 0xC;
    if (reg64(ctx, 5) == 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t n = call(rdram, ctx, runtime, 0x312AE0u, {s});
    call(rdram, ctx, runtime, 0x312DE0u, {name, s, n});
    ret(ctx, reg64(ctx, 2) != 0 ? 0u : 1u);
}
