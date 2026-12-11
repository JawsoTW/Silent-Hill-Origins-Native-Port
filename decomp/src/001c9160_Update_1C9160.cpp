// 0x1C9160 Update_1C9160(obj, tick): per-frame update (dt = tick+4, passed on in f12). While no override is set
// (+0x274) and a timer runs (+0x270), the time (+0x27C) grows by dt, the sound at +0x260 (if any) is updated with
// 0x165C70(word 0x338668, sound, +0x2B0's, dt) and from 1.9 on the timer stops and 0x1AFB78(+0x44's, 1, 1) runs; then
// 0x1C9310, 0x1CA6D0 and 0x1CA3C8 (obj, dt). Unless the mode (+0x3C4) is 1, the two parts at +0x298 / +0x29C are
// switched (virtual method at vtable (+0x258) +0xFC, this adjusted by the short at +0xF8) on, or off when the
// current state (+0x3CC + 4 * index at +0x3A8) is 6, with 0x1CAAC0(obj, on); when on they are also handed +0x42C /
// +0x428 (vtable +0xD4, adjust +0xD0).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.le.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C9160, Update_1C9160, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), tick = arg(ctx, 1);
    const auto virtualCall = [&](uint32_t part, uint32_t fnAt, uint32_t adjustAt, uint32_t value)
    {
        const uint32_t vtable = g.ld32(part + 0x258u);
        setReg(ctx, 6, part);
        call(rdram, ctx, runtime, g.ld32(vtable + fnAt),
             {part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + adjustAt))), value});
    };
    if (g.ld32(obj + 0x274u) == 0)
    {
        if (g.ld32(obj + 0x270u) != 0)
        {
            ctx->f[1] = g.ldf(tick + 0x4u);
            ctx->f[0] = FPU_ADD_S(g.ldf(obj + 0x27Cu), ctx->f[1]);
            const uint32_t sound = g.ld32(obj + 0x260u);
            g.stf(obj + 0x27Cu, ctx->f[0]);
            if (sound != 0)
            {
                ctx->f[12] = g.ldf(tick + 0x4u);
                call(rdram, ctx, runtime, 0x165C70u, {g.ld32(0x338668u), sound, g.ld32(obj + 0x2B0u)});
            }
            ctx->f[1] = g.ldf(obj + 0x27Cu);
            ctx->f[0] = 1.9f; // 0x3FF33333
            setReg(ctx, 5, 1);
            if (FPU_C_LE_S(ctx->f[0], ctx->f[1]))
            {
                g.st32(obj + 0x270u, 0);
                call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(obj + 0x44u), 1u, 1u});
            }
        }
        ctx->f[12] = g.ldf(tick + 0x4u);
        call(rdram, ctx, runtime, 0x1C9310u, {obj});
        ctx->f[12] = g.ldf(tick + 0x4u);
        call(rdram, ctx, runtime, 0x1CA6D0u, {obj});
        ctx->f[12] = g.ldf(tick + 0x4u);
        call(rdram, ctx, runtime, 0x1CA3C8u, {obj});
    }
    if (g.ld32(obj + 0x3C4u) == 1)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t state = g.ld32(obj + 0x3CCu + 4u * g.ld32(obj + 0x3A8u));
    const uint32_t on = state == 6 ? 0u : 1u;
    virtualCall(g.ld32(obj + 0x298u), 0xFCu, 0xF8u, on);
    virtualCall(g.ld32(obj + 0x29Cu), 0xFCu, 0xF8u, on);
    call(rdram, ctx, runtime, 0x1CAAC0u, {obj, on});
    if (on)
    {
        virtualCall(g.ld32(obj + 0x298u), 0xD4u, 0xD0u, obj + 0x42Cu);
        virtualCall(g.ld32(obj + 0x29Cu), 0xD4u, 0xD0u, obj + 0x428u);
    }
    retVoid(ctx);
}
