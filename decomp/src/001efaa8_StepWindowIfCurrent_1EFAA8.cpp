// 0x1EFAA8 StepWindowIfCurrent_1EFAA8(win, ref): only when ref's handle (+0) is the current one (word 0x6F8918):
// unless the window is fully open (+0x1C at 1.0 or more) and its target (+0x10) is 0.0, calls 0x1EF3D0
// (StepWindow)(win, params+0xC) with the speed f12 = params+4 (params = ref+4), or 0.02 when there are no params
// (the game still reads +0xC of address 0 then). Returns what that gives, else ref's handle word.
// Starts past two dead instructions of the 0x1EFAA0 entry. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"
#include <bit>

PS2X_DECOMP(0x1EFAA8, StepWindowIfCurrent_1EFAA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    const uint32_t win = arg(ctx, 0), ref = arg(ctx, 1);
    const uint32_t current = g.ld32(0x6F8918u);
    setReg(ctx, 3, current);
    const uint32_t handle = g.ld32(ref);
    setReg(ctx, 2, handle);
    setReg64(ctx, 31, g.ld64(sp));
    if (handle != current)
        return retVoid(ctx);
    const float open = g.ldf(win + 0x1Cu);
    ctx->f[1] = open;
    ctx->f[0] = 1.0f;
    if (!(open < 1.0f))
    {
        const float target = g.ldf(win + 0x10u);
        ctx->f[1] = target;
        ctx->f[0] = 0.0f;
        if (target == 0.0f)
            return retVoid(ctx);
    }
    const uint32_t params = g.ld32(ref + 4u);
    setReg(ctx, 2, params);
    ctx->f[12] = params != 0 ? g.ldf(params + 4u) : std::bit_cast<float>(0x3CA3D70Au); // 0.02
    setReg(ctx, 5, g.ld32(params + 0xCu));
    call(rdram, ctx, runtime, 0x1EF3D0u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
