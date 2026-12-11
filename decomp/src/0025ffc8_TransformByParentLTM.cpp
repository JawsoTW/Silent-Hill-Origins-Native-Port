// 0x25FFC8 TransformByParentLTM(object, request): 0x24B670(request->word_0, RwFrameGetLTM(object's frame at +4),
// the current camera (RwEngineInstance's first word) + 0x20). Returns what that returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25FFC8, TransformByParentLTM, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0), request = arg(ctx, 1);
    const uint32_t cameraPart = g.ld32(rw_engine::kGlobals) + 0x20u;
    const uint32_t ltm = call(rdram, ctx, runtime, 0x226528u, {g.ld32(object + 4u)});
    call(rdram, ctx, runtime, 0x24B670u, {g.ld32(request), ltm, cameraPart});
    ctx->pc = reg(ctx, 31);
}
