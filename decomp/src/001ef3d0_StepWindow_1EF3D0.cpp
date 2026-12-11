// 0x1EF3D0 StepWindow_1EF3D0(win, f12 = dt): unless windows are frozen (*0x33E850): a new window (+0x18 clear) is
// started (0x1EFE98) and marked; once ready (+0x4C, or 0x1D7550()) the open amount +0x1C moves by the speed +0x10 *
// dt, stopping at 1.0 (speed cleared; an open window, +0x48, plays the sound *0x6BF8C0 through 0x1FF460 unless it
// is already playing or empty, and is no longer open) or at 0.0 (both cleared). Without a pending close (+0x14) it
// draws (0x1EF500 with f12 = the amount), and a marked window gets 0x1EFF10(win) with the mark cleared.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1EF3D0, StepWindow_1EF3D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t win = arg(ctx, 0);
    const float dt = ctx->f[12];
    Frame f(ctx, 0x40);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x20u), q[0]); // the prologue's saves, which 0x1FF460 sees next to the request
        g.st64(f.at(0x28u), q[1]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
        g.stf(f.at(0x30u), ctx->f[20]);
    }
    if (g.ld32(0x33E850u) != 0)
    {
        setReg(ctx, 2, 0x340000u);
        retVoid(ctx);
        return;
    }
    if (g.ld32(win + 0x18u) == 0)
    {
        g.st32(win + 0x18u, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x1EFE98u, {});
    }
    bool ready = g.ld32(win + 0x4Cu) != 0;
    if (!ready)
        ready = call(rdram, ctx, runtime, 0x1D7550u, {}) != 0;
    if (ready)
    {
        const float amount = FPU_ADD_S(g.ldf(win + 0x1Cu), FPU_MUL_S(dt, g.ldf(win + 0x10u)));
        ctx->f[0] = amount;
        g.stf(win + 0x1Cu, amount);
        if (FPU_C_OLE_S(1.0f, amount))
        {
            const uint32_t open = g.ld32(win + 0x48u);
            g.stf(win + 0x1Cu, 1.0f);
            g.st32(win + 0x10u, 0);
            if (open != 0)
            {
                const uint32_t sound = g.ld32(0x6BF8C0u), playing = g.ld32(0x701A70u);
                setReg(ctx, 2, 0x6C0000u);
                setReg(ctx, 3, playing);
                setReg(ctx, 4, 0x700000u);
                setReg(ctx, 5, sound);
                if (sound != playing)
                {
                    setReg(ctx, 2, g.ld32(sound));
                    setReg(ctx, 4, f.at(0));
                }
                if (sound != playing && g.ld32(sound) != 0)
                {
                    g.st32(f.at(0), sound);
                    g.st32(f.at(4), 0);
                    call(rdram, ctx, runtime, 0x1FF460u, {f.at(0), sound});
                }
                g.st32(win + 0x48u, 0);
            }
        }
        else if (FPU_C_OLE_S(amount, 0.0f))
        {
            g.stf(win + 0x10u, 0.0f);
            g.stf(win + 0x1Cu, 0.0f);
        }
    }
    if (g.ld32(win + 0x14u) == 0)
    {
        ctx->f[12] = g.ldf(win + 0x1Cu);
        call(rdram, ctx, runtime, 0x1EF500u, {win});
    }
    const uint32_t marked = g.ld32(win + 0x18u);
    setReg(ctx, 2, marked);
    if (marked != 0)
    {
        g.st32(win + 0x18u, 0);
        call(rdram, ctx, runtime, 0x1EFF10u, {win});
    }
    retVoid(ctx);
}
