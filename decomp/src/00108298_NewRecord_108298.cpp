// 0x108298 NewRecord_108298(x): 0 when x is 0; otherwise a new 12-byte record r (func_202160 (0x202160)(12))
// with r->+0 = x, +4 = 1.0f, +8 = 0, filled by func_255168 (0x255168)(x, the callback 0x108268, r); returns r when
// that set r->+8, else frees r (func_2022E0 (0x2022E0)) and returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x108298, NewRecord_108298, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 0);
    if (x == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t r = call(rdram, ctx, runtime, 0x202160u, {12});
    ctx->f[0] = 1.0f;
    g.stf(r + 4, 1.0f);
    g.st32(r + 8, 0);
    g.st32(r, x);
    call(rdram, ctx, runtime, 0x255168u, {x, 0x108268u, r});
    if (g.ld32(r + 8) != 0)
    {
        ret(ctx, r);
        return;
    }
    if (r != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {r});
    ret(ctx, 0);
}
