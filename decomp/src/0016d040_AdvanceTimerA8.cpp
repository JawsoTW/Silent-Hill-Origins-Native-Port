// 0x16D040 AdvanceTimerA8(obj, step f12): obj->+0xA8 += step; once it reaches obj->+0xA4 the timer stops
// (+0xAC = 0), func_1FEC30 (0x1FEC30)(obj + 0x38, 0x6F8880) and func_16D098 (0x16D098)(obj). f0 = the new time.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x16D040, AdvanceTimerA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const float time = add_s(g.ldf(obj + 0xA8), farg(ctx, 0));
    const float end = g.ldf(obj + 0xA4);
    ctx->f[0] = time;
    ctx->f[1] = end;
    g.stf(obj + 0xA8, time);
    if (setCC(ctx, le_s(end, time)))
    {
        g.st32(obj + 0xAC, 0);
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x16D098u);
    }
    retVoid(ctx);
}
