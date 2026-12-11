// 0x2B2A38 CreateObject424 (a, b, x f12): allocates 0x424 bytes (alloc hook 0x7310D0, tag 0x30900) and returns
// 0x2AE720(object, a, b, x), unchecked as in the game
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2B2A38, CreateObject424, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kAllocTagged = 0x7310DCu;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const float x = farg(ctx, 0);
    const uint32_t obj = jal(rdram, ctx, runtime, g.ld32(kAllocHook), {0x424u, 0x30900u});
    ctx->f[12] = x;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2AE720u, {obj, a, b})), retVoid(ctx));
}
