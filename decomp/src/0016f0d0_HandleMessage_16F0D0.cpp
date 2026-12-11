// 0x16F0D0 HandleMessage_16F0D0(obj, msg): after the base handler func_13C2F0 (0x13C2F0): id obj->+0x44 ->
// Update_16F170 (0x16F170)(obj); id obj->+0x4C -> Update_16F1D0 (0x16F1D0)(obj); the per-frame id (word 0x6F8880)
// counts the float timer +0x68 down by msg->+4->+4 and runs Update_16F1D0(obj) once it reaches 0
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x16F0D0, HandleMessage_16F0D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 4, id);
    if (id == g.ld32(obj + 0x44))
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x16F170u);
        return retVoid(ctx);
    }
    if (id == g.ld32(obj + 0x4C))
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x16F1D0u);
        return retVoid(ctx);
    }
    if (id != g.ld32(0x6F8880u))
        return ret(ctx, 0x700000u);
    const uint32_t update = g.ld32(msg + 4);
    const float step = g.ldf(update + 4);
    const float left = sub_s(g.ldf(obj + 0x68), step);
    ctx->f[0] = left;
    ctx->f[1] = step;
    ctx->f[2] = 0.0f;
    g.stf(obj + 0x68, left);
    setReg(ctx, 2, update);
    if (setCC(ctx, le_s(left, 0.0f)))
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x16F1D0u);
    }
    retVoid(ctx);
}
