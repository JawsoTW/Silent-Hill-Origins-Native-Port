// 0x1ED478 UpdateTree_1ED478(node, dt*): node+0x12C += *dt, 0x1EC6F8(node[0], dt) when node[0] is set, then the same
// for the +0x14 and +0x10 subtrees.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1ED478, UpdateTree_1ED478, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0), dt = arg(ctx, 1);
    ctx->f[1] = g.ldf(dt);
    ctx->f[0] = FPU_ADD_S(g.ldf(node + 0x12Cu), ctx->f[1]);
    g.stf(node + 0x12Cu, ctx->f[0]);
    if (const uint32_t m = g.ld32(node))
        call(rdram, ctx, runtime, 0x1EC6F8u, {m, dt});
    if (const uint32_t l = g.ld32(node + 0x14u))
        call(rdram, ctx, runtime, 0x1ED478u, {l, dt});
    if (const uint32_t r = g.ld32(node + 0x10u))
        call(rdram, ctx, runtime, 0x1ED478u, {r, dt});
    retVoid(ctx);
}
