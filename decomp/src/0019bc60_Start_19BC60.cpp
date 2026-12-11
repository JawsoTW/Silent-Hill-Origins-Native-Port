// 0x19BC60 Start_19BC60(obj, msg): when msg->+4 is set and its first word is obj's id +0x94: +0x9C = 1, starts the
// animation obj->+0x40 with obj->+0x38 (func_2E1EC0 (0x2E1EC0)) and SetActiveNow (0x2E1E70)(it, 1), copies the speed
// float +0x68 to it (+0x54) and, when it has a handler (+0x48), CallHandlerEntryFloatRef (0x2D9D48)(handler, 4, 1,
// speed); then SyncFramePosition_19C0A8 (0x19C0A8)(obj, msg->+4)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19BC60, Start_19BC60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole), msg = arg(ctx, 1);
    const uint32_t ref = g.ld32(msg + 4);
    if (ref == 0)
        return retVoid(ctx);
    const uint32_t id = g.ld32(obj + 0x94);
    if (id != g.ld32(ref))
        return ret(ctx, id);
    g.st32(obj + 0x9C, 1);
    call(rdram, ctx, runtime, 0x2E1EC0u, {g.ld32(obj + 0x40), g.ld32(obj + 0x38)});
    call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(obj + 0x40), 1});
    const float speed = g.ldf(obj + 0x68);
    ctx->f[0] = speed;
    g.stf(g.ld32(obj + 0x40) + 0x54, speed);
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
