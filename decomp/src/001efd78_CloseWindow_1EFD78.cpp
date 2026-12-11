// 0x1EFD78 CloseWindow_1EFD78(win, id, resume, fast, f12 = time): win+0x14 = id, +0x10 = time, +0x4C = fast ? 0 : 1;
// 0x1FEC30(win, 0x6F8918) and 0x1FF260(win, 0x6F8918, 0, the speed *0x33E836 when fast, else *0x33E834). When it was
// open (+0x48) it plays the close sound *0x6BF8C0 through 0x1FF460({sound, 0}) unless that is already playing
// (*0x701A70) or empty, and clears +0x48. With resume, 0x1D75D8() runs unless 0x180F90() or *0x338A30 is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EFD78, CloseWindow_1EFD78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t win = arg(ctx, 0), id = arg(ctx, 1), resume = arg(ctx, 2), fast = arg(ctx, 3);
    Frame f(ctx, 0x50);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        g.st64(f.at(0x40u), q[0]); // the prologue's saves, which 0x1FF460 sees next to the request
        g.st64(f.at(0x48u), q[1]);
        g.st64(f.at(0x30u), q[2]);
        g.st64(f.at(0x38u), q[3]);
        g.st64(f.at(0x20u), q[4]);
        g.st64(f.at(0x28u), q[5]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const uint32_t kWipe = 0x6F8918u;
    g.st32(win + 0x14u, id);
    g.stf(win + 0x10u, ctx->f[12]);
    g.st32(win + 0x4Cu, fast != 0 ? 0u : 1u);
    if (fast == 0)
        setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x1FEC30u, {win, kWipe});
    setReg(ctx, 2, 0x340000u);
    call(rdram, ctx, runtime, 0x1FF260u, {win, kWipe, 0, g.ld16(fast != 0 ? 0x33E836u : 0x33E834u)});
    const uint32_t open = g.ld32(win + 0x48u);
    setReg(ctx, 2, open);
    if (open != 0)
    {
        setReg(ctx, 2, 0x6C0000u);
        const uint32_t sound = g.ld32(0x6BF8C0u);
        const uint32_t playing = g.ld32(0x701A70u);
        setReg(ctx, 3, playing);
        setReg(ctx, 4, 0x700000u);
        setReg(ctx, 5, sound);
        if (sound != playing)
        {
            setReg(ctx, 2, g.ld32(sound));
            setReg(ctx, 4, f.at(0));
            if (g.ld32(sound) != 0)
            {
                g.st32(f.at(0), sound);
                g.st32(f.at(4), 0);
                call(rdram, ctx, runtime, 0x1FF460u, {f.at(0), sound});
            }
        }
        g.st32(win + 0x48u, 0);
    }
    else
        setReg(ctx, 2, 0x6C0000u);
    if (resume != 0 && call(rdram, ctx, runtime, 0x180F90u, {}) == 0)
    {
        const uint32_t busy = g.ld32(0x338A30u);
        setReg(ctx, 2, 0x340000u);
        setReg(ctx, 3, busy);
        if (busy == 0)
            call(rdram, ctx, runtime, 0x1D75D8u, {});
    }
    retVoid(ctx);
}
