// 0x1BE078 StepState2AC(obj, flag): state = obj+0x2AC: 6 and up -> 0, below 0 -> 5; state 4 -> 5 when flag is set,
// else 3; state 5: if 0x17E428(9) (f0) < 1.0, state = flag ? 0 : 3. Returns 5 or 3 as the game leaves it.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1BE078, StepState2AC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    const uint64_t flag = reg64(ctx, 5);
    const int32_t s = static_cast<int32_t>(g.ld32(o + 0x2ACu));
    if (!(s < 6))
        g.st32(o + 0x2ACu, 0);
    else if (s < 0)
        g.st32(o + 0x2ACu, 5);
    setReg(ctx, 2, 4);
    if (g.ld32(o + 0x2ACu) == 4u)
    {
        const uint32_t v = flag != 0 ? 5u : 3u;
        setReg(ctx, 2, v);
        g.st32(o + 0x2ACu, v);
    }
    setReg(ctx, 2, 5);
    if (g.ld32(o + 0x2ACu) != 5u)
        return retVoid(ctx);
    setReg(ctx, 4, 9);
    call(rdram, ctx, runtime, 0x17E428u);
    ctx->f[1] = 1.0f;
    setReg(ctx, 2, 3);
    if (FPU_C_OLT_S(ctx->f[0], 1.0f))
    {
        const uint32_t v = flag != 0 ? 0u : 3u;
        setReg(ctx, 2, v);
        g.st32(o + 0x2ACu, v);
    }
    retVoid(ctx);
}
