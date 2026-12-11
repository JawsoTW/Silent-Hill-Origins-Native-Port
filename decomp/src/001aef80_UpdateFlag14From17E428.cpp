// 0x1AEF80 UpdateFlag14From17E428(obj): obj+0x20 = 1; if obj+0x254 is set: obj+0x14 = 0 when 0x17E428(9) > 0.0,
// else 1.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1AEF80, UpdateFlag14From17E428, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x20u, 1);
    const uint32_t on = g.ld32(obj + 0x254u);
    if (on == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x17E428u, {9u});
    ctx->f[1] = 0.0f;
    g.st32(obj + 0x14u, FPU_C_OLT_S(0.0f, ctx->f[0]) ? 0u : 1u);
    retVoid(ctx);
}
