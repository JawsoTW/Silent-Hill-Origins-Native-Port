// 0x1AD480 CheckDone_1AD480(obj): with obj+0xBC set and obj+0x18 <= 0x1AE418(obj) while the state (+0x10) is 1 or 2:
// the callback at +0xC4 runs with +0xC0 (when it and +0xBC are set) and the state becomes 3.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1AD480, CheckDone_1AD480, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0xBCu));
    if (g.ld32(obj + 0xBCu) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x1AE418u, {obj});
    ctx->f[1] = g.ldf(obj + 0x18u);
    if (!FPU_C_OLE_S(ctx->f[1], ctx->f[0]))
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0x10u) - 1u < 2u ? 1u : 0u);
    if (g.ld32(obj + 0x10u) - 1u >= 2u)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t cb = g.ld32(obj + 0xC4u);
    setReg(ctx, 3, cb);
    if (cb != 0 && g.ld32(obj + 0xBCu) != 0)
        call(rdram, ctx, runtime, cb, {g.ld32(obj + 0xC0u)});
    g.st32(obj + 0x10u, 3);
    ret(ctx, 3);
}
