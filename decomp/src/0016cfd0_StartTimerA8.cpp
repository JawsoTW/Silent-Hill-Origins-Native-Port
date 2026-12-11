// 0x16CFD0 StartTimerA8(obj): unless the timer already runs (obj->+0xAC != 0, returned): when the length
// obj->+0xA4 is above 0 it starts it (+0xA8 = 0.0, +0xAC = 1, func_1FF260 (0x1FF260)(obj + 0x38, 0x6F8880, 0,
// 0x8000)), otherwise it is done at once: func_16D098 (0x16D098)(obj). Returns 1 then.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x16CFD0, StartTimerA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t running = g.ld32(obj + 0xAC);
    setReg(ctx, 2, running);
    if (running != 0)
    {
        retVoid(ctx);
        return;
    }
    const float length = g.ldf(obj + 0xA4);
    ctx->f[0] = length;
    ctx->f[1] = 0.0f;
    setReg(ctx, 2, 1);
    if (setCC(ctx, lt_s(0.0f, length)))
    {
        g.st32(obj + 0xA8, 0);
        g.st32(obj + 0xAC, 1);
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    }
    else
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x16D098u);
    }
    retVoid(ctx);
}
