// 0x19BB08 Start_19BB08(obj, msg): +0x9C = 1; func_2E1EC0 (0x2E1EC0)(obj->+0x40, obj->+0x38); SetActiveNow
// (0x2E1E70)(obj->+0x40, 1); obj->+0x40's +0x54 = obj->+0x68 (a float); CallHandlerEntryFloatRef (0x2D9D48)(its
// +0x48, 4, 1, obj->+0x68) when that is set; then SyncFramePosition_19C0A8 (0x19C0A8)(obj, msg->+4)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19BB08, Start_19BB08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole), msg = arg(ctx, 1);
    g.st32(obj + 0x9C, 1);
    call(rdram, ctx, runtime, 0x2E1EC0u, {g.ld32(obj + 0x40), g.ld32(obj + 0x38)});
    call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(obj + 0x40), 1});
    const uint32_t player = g.ld32(obj + 0x40);
    ctx->f[0] = g.ldf(obj + 0x68);
    g.stf(player + 0x54, ctx->f[0]);
    const uint32_t handler = g.ld32(g.ld32(obj + 0x40) + 0x48);
    setReg(ctx, 5, 4);
    if (handler != 0)
    {
        ctx->f[12] = g.ldf(obj + 0x68);
        call(rdram, ctx, runtime, 0x2D9D48u, {handler, 4, 1});
    }
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, g.ld32(msg + 4));
    call(rdram, ctx, runtime, 0x19C0A8u);
    retVoid(ctx);
}
