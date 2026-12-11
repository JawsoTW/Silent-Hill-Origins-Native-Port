// 0x2D4A70 ShapeBoxVU0_2D4A70(shape, matrix, -, out): when the shape's kind (u16 at *(shape+0x5C)) is set, passes
// it to VU0 (vi2) and runs the VU0 microprogram 0xDD0 on the matrix (vf3-vf6) and an offset vf7: for kind 4 the
// matrix is the shape's own (+0) and vf7 = 0, otherwise the matrix argument and vf7 = shape+0x40. The result
// (vf2, vf1) is stored at out / out+0x10; returns out, or 0 when the kind is 0.
// PS2RECOMP-QUIRK: the vcallms runs the VU0 microprogram through the runtime (executeVU0Microprogram), as
// PS2Recomp's code does; on the PS2 the VU0 runs it in parallel with the EE (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2D4A70, ShapeBoxVU0_2D4A70, ps2x_decomp::Leaf)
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
    const uint32_t shape = arg(ctx, 0), out = arg(ctx, 3);
    setReg64(ctx, 6, reg64(ctx, 4));
    const uint32_t kind = g.ld16(g.ld32(shape + 0x5Cu));
    setReg(ctx, 2, kind);
    if (kind == 0)
        return ret(ctx, 0u);
    ctx->vi[2] = static_cast<uint16_t>(kind); // ctc2 v0, vi2
    const uint32_t kind2 = g.ld16(g.ld32(shape + 0x5Cu));
    setReg(ctx, 3, kind2);
    setReg(ctx, 4, 4u);
    if (kind2 == 4u)
    {
        setReg64(ctx, 5, reg64(ctx, 6));
        ctx->vu0_vf[7] = _mm_setzero_ps(); // vsub vf7, vf0, vf0
    }
    else
    {
        setReg(ctx, 2, shape + 0x40u);
        lqc2(7, shape + 0x40u);
    }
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
