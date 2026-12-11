// 0x1EFC50 OpenWindow_1EFC50(win, id, sound, resume, fast, f12 = time): like 0x1EFD78 but with +0x10 = -time; with
// sound and id 1 or 2 it calls 0x1F0BD0(id), plays the open sound *0x6BF8B8 the same way and sets +0x48 = 1; with
// resume it then calls 0x1D75F8().
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1EFC50, OpenWindow_1EFC50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t win = arg(ctx, 0), id = arg(ctx, 1), withSound = arg(ctx, 2), resume = arg(ctx, 3), fast = arg(ctx, 4);
    Frame f(ctx, 0x70);
    {
        uint64_t q[10];
        std::memcpy(q, &ctx->r[16], 80);
        g.st64(f.at(0x60u), q[0]); // the prologue's saves, which 0x1FF460 sees next to the request
        g.st64(f.at(0x68u), q[1]);
        g.st64(f.at(0x50u), q[2]);
        g.st64(f.at(0x58u), q[3]);
        g.st64(f.at(0x40u), q[4]);
        g.st64(f.at(0x48u), q[5]);
        g.st64(f.at(0x30u), q[6]);
        g.st64(f.at(0x38u), q[7]);
        g.st64(f.at(0x20u), q[8]);
        g.st64(f.at(0x28u), q[9]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const uint32_t kWipe = 0x6F8918u;
    ctx->f[12] = FPU_NEG_S(ctx->f[12]);
    g.st32(win + 0x14u, id);
    g.stf(win + 0x10u, ctx->f[12]);
    g.st32(win + 0x4Cu, fast != 0 ? 0u : 1u);
    if (fast == 0)
        setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x1FEC30u, {win, kWipe});
    setReg(ctx, 2, 0x340000u);
    call(rdram, ctx, runtime, 0x1FF260u, {win, kWipe, 0, g.ld16(fast != 0 ? 0x33E836u : 0x33E834u)});
    setReg(ctx, 2, id - 1u);
    if (withSound != 0)
    {
        setReg(ctx, 2, id - 1u < 2u ? 1u : 0u);
        if (id - 1u < 2u)
        {
            call(rdram, ctx, runtime, 0x1F0BD0u, {id});
            const uint32_t sound = g.ld32(0x6BF8B8u);
            const uint32_t playing = g.ld32(0x701A70u);
            setReg(ctx, 3, sound);
            setReg(ctx, 4, 0x700000u);
            if (sound != playing)
            {
                setReg(ctx, 4, f.at(0));
                if (g.ld32(sound) != 0)
                {
                    g.st32(f.at(0), sound);
                    g.st32(f.at(4), 0);
                    call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
                }
            }
            setReg(ctx, 2, 1);
            g.st32(win + 0x48u, 1);
        }
    }
    if (resume != 0)
        call(rdram, ctx, runtime, 0x1D75F8u, {});
    retVoid(ctx);
}
