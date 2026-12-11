// 0x1C8638 AddTime_1C8638(obj, dt f12): obj+0x284 += dt; once it reaches *0x33990C, obj+0x274 = 3, it restarts from 0
// and obj+0x264's method 0x54 (vtable at +0x34) runs with 3.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C8638, AddTime_1C8638, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float t = FPU_ADD_S(g.ldf(obj + 0x284u), ctx->f[12]);
    g.stf(obj + 0x284u, t);
    const float limit = g.ldf(0x33990Cu);
    ctx->f[0] = t;
    ctx->f[1] = limit;
    setReg(ctx, 2, 3);
    if (FPU_C_OLE_S(limit, t))
    {
        const uint32_t target = g.ld32(obj + 0x264u);
        g.st32(obj + 0x274u, 3);
        g.st32(obj + 0x284u, 0);
        const uint32_t vt = g.ld32(target + 0x34u);
        const uint32_t self = target + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
        call(rdram, ctx, runtime, g.ld32(vt + 0x54u), {self, 3, target});
    }
    retVoid(ctx);
}
