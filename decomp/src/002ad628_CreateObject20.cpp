// 0x2AD628 CreateObject20 (a, b, x f12): allocates 0x20 bytes (alloc hook 0x7310D0, tag 0x30900) and returns
// 0x2AD690(object, a, b, x), unchecked as in the game
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2AD628, CreateObject20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const float x = farg(ctx, 0);
    const uint32_t obj = jal(rdram, ctx, runtime, g.ld32(0x7310D0u), {0x20u, 0x30900u});
    ctx->f[12] = x;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2AD690u, {obj, a, b})), retVoid(ctx));
}
