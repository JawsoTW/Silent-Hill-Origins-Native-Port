// 0x1A1768 SetMode_1A1768(obj, mode, pos): leaving mode 3 (+0x1340) for another one clears the held slot (the word
// +0x50 + 4*slot of *(*obj+0x2AA8), slot 3/2/0/2 for held item 1/0 or less/2/other at +0x1390); when the hold timer
// +0x134C has run out and the item is 0..2 it is dropped with 0x1A2370(obj) and f12/f13 = the item's floats
// +0x12D8/+0x12DC (0x1C-byte rows); then +0x1394 = 0, no item (-1) and *0x33909C = 0. Then +0x1340 = mode,
// 0x1A2698(obj) and, with pos, 0x1A25A8(obj, copy of pos).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A1768, SetMode_1A1768, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), mode = arg(ctx, 1), pos = arg(ctx, 2);
    const uint64_t mode64 = reg64(ctx, 5);
    Frame f(ctx, 0x50);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        g.st64(f.at(0x40u), q[0]); // the prologue's saves, which 0x1A25A8 sees next to the copy
        g.st64(f.at(0x48u), q[1]);
        g.st64(f.at(0x30u), q[2]);
        g.st64(f.at(0x38u), q[3]);
        g.st64(f.at(0x20u), q[4]);
        g.st64(f.at(0x28u), q[5]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    if (g.ld32(obj + 0x1340u) == 3u && mode64 != 3)
    {
        const int32_t held = static_cast<int32_t>(g.ld32(obj + 0x1390u));
        const uint32_t table = g.ld32(g.ld32(obj) + 0x2AA8u);
        const uint32_t slot = held == 1 ? 3u : held < 2 ? 2u : held == 2 ? 0u : 2u;
        const uint32_t word = table + 0x50u + slot * 4u;
        setReg(ctx, 5, table);
        setReg(ctx, 4, static_cast<uint32_t>(held));
        g.st32(word, 0);
        if (!FPU_C_OLT_S(g.ldf(word), g.ldf(obj + 0x134Cu)))
        {
            const uint32_t item = g.ld32(obj + 0x1390u);
            if (item < 3u)
            {
                const uint32_t row = obj + item * 0x1Cu;
                ctx->f[13] = g.ldf(row + 0x12DCu);
                ctx->f[12] = g.ldf(row + 0x12D8u);
                call(rdram, ctx, runtime, 0x1A2370u, {obj});
            }
        }
        g.st32(obj + 0x1394u, 0);
        g.st32(obj + 0x1390u, 0xFFFFFFFFu);
        g.st32(0x33909Cu, 0);
    }
    g.st32(obj + 0x1340u, mode);
    call(rdram, ctx, runtime, 0x1A2698u, {obj});
    if (pos != 0)
    {
        const uint32_t copy = f.at(0);
        const uint32_t x = g.ld32(pos), y = g.ld32(pos + 4u), z = g.ld32(pos + 8u);
        g.st32(copy, x);
        g.st32(copy + 4u, y);
        g.st32(copy + 8u, z);
        call(rdram, ctx, runtime, 0x1A25A8u, {obj, copy});
    }
    retVoid(ctx);
}
