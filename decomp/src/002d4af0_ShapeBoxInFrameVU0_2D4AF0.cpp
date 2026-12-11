// 0x2D4AF0 ShapeBoxInFrameVU0_2D4AF0(shape, frame, -, out): as 0x2D4A70, but unless the shape's data (+0x5C) has
// flag 2 at +0x40, the shape has flag 0x20000 (+0xC) or there is no frame, first multiplies the shape's matrix by
// the frame (VU0 microprogram 0xE68: vf1-vf4 x vf5-vf8 -> vf9-vf12) into a local matrix (its +0xC word is first
// set to the two flags words ANDed, then overwritten by the product, as in the game) and uses that. 0x40-byte frame.
// PS2RECOMP-QUIRK: the vcallms runs the VU0 microprogram through the runtime (executeVU0Microprogram), as
// PS2Recomp's code does; on the PS2 the VU0 runs it in parallel with the EE (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2D4AF0, ShapeBoxInFrameVU0_2D4AF0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto lqc2 = [&](int v, uint32_t a) { // 128-bit load into VU0 vf (the low four address bits ignored)
        a &= ~0xFu;
        const uint64_t w[2] = {g.ld64(a), g.ld64(a + 8u)};
        std::memcpy(&ctx->vu0_vf[v], w, 16);
    };
    const auto sqc2 = [&](int v, uint32_t a) {
        a &= ~0xFu;
        uint64_t w[2];
        std::memcpy(w, &ctx->vu0_vf[v], 16);
        g.st64(a, w[0]);
        g.st64(a + 8u, w[1]);
    };
    const auto vcallms = [&](uint32_t address) { // PS2RECOMP-QUIRK: see the note at the top
        ctx->vu0_tpc = address;
        runtime->executeVU0Microprogram(rdram, ctx, address);
    };
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    const uint32_t shape = arg(ctx, 0), out = arg(ctx, 3);
    const uint32_t data = g.ld32(shape + 0x5Cu);
    setReg(ctx, 3, data);
    const uint32_t flag2 = g.ld32(data + 0x40u) & 2u;
    setReg(ctx, 2, flag2);
    if (flag2 == 0)
    {
        const uint32_t flag = g.ld32(shape + 0xCu) & 0x20000u;
        setReg(ctx, 3, 0x20000u);
        setReg(ctx, 2, flag);
        if (flag == 0)
        {
            if (reg64(ctx, 5) == 0)
                setReg64(ctx, 5, reg64(ctx, 4));
            else
            {
                const uint32_t frame = arg(ctx, 1);
                for (int k = 0; k < 4; ++k)
                    lqc2(1 + k, shape + k * 0x10u);
                for (int k = 0; k < 4; ++k)
                    lqc2(5 + k, frame + k * 0x10u);
                vcallms(0xE68u);
                const uint64_t t0 = g.ld32(shape + 0xCu), t1 = g.ld32(frame + 0xCu);
                setReg64(ctx, 8, t0);
                setReg64(ctx, 9, t1);
                setReg64(ctx, 10, t0 & t1);
                g.st32(sp + 0xCu, static_cast<uint32_t>(t0 & t1));
                for (int k = 0; k < 4; ++k)
                    sqc2(9 + k, sp + k * 0x10u);
                setReg(ctx, 5, sp);
            }
        }
    }
    const uint32_t data2 = g.ld32(shape + 0x5Cu);
    setReg(ctx, 3, data2);
    const uint32_t kind = g.ld16(data2);
    setReg(ctx, 2, kind);
    if (kind == 0)
        return ret(ctx, 0u);
    ctx->vi[2] = static_cast<uint16_t>(kind); // ctc2 v0, vi2
    const uint32_t kind2 = g.ld16(data2);
    setReg(ctx, 3, kind2);
    setReg(ctx, 2, shape + 0x40u);
    if (kind2 == 4u)
    {
        setReg64(ctx, 5, reg64(ctx, 4));
        ctx->vu0_vf[7] = _mm_setzero_ps(); // vsub vf7, vf0, vf0
    }
    else
        lqc2(7, shape + 0x40u);
    const uint32_t m = arg(ctx, 1);
    setReg(ctx, 4, m + 0x10u);
    setReg(ctx, 3, m + 0x20u);
    setReg(ctx, 2, m + 0x30u);
    lqc2(3, m);
    lqc2(4, m + 0x10u);
    lqc2(5, m + 0x20u);
    lqc2(6, m + 0x30u);
    vcallms(0xDD0u);
    sqc2(2, out);
    sqc2(1, out + 0x10u);
    ret(ctx, out);
}
