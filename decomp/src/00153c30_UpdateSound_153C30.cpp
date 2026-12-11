// 0x153C30 UpdateSound_153C30(obj): asks the sound handle at 0x6CBDA8 for its state ({handle, 0} on the stack to
// NotifyAndRelease (0x1FF460), unless it is the null one at 0x701A70 or empty; the answer comes back in the second
// word), keeps it at obj+0x54 and acts on the bits newly set: unless func_153D20 (0x153D20)(obj) says no, 4 runs
// ToggleSound_1533A0 (0x1533A0) and 8 StopSound_153450 (0x153450); 0x20 runs Update_153E38 (0x153E38) once the
// float +0x88 is at least 0.1.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x153C30, UpdateSound_153C30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x50);
    const uint32_t pair = frame.at(0), handle = g.ld32(0x6CBDA8u);
    g.st32(pair, handle);
    g.st32(pair + 4, 0);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
    const uint32_t state = g.ld32(pair + 4), old = g.ld32(obj + 0x54);
    g.st32(obj + 0x54, state);
    const uint32_t risen = state & ~old;
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x153D20u);
    const uint64_t refused = reg64(ctx, 2);
    for (const auto &[bit, fn] : {std::pair{4u, 0x1533A0u}, std::pair{8u, 0x153450u}})
    {
        if ((risen & bit) && refused == 0)
        {
            setReg64(ctx, 4, objWhole);
            call(rdram, ctx, runtime, fn);
        }
    }
    if ((risen & 0x20) == 0)
        return ret(ctx, 0u);
    ctx->f[1] = g.ldf(obj + 0x88);
    ctx->f[0] = fbits(0x3DCCCCCDu);
    if (!setCC(ctx, le_s(ctx->f[0], ctx->f[1])))
        return ret(ctx, 0x20u);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x153E38u);
    retVoid(ctx);
}
