// 0x2D4EE8 RunVU0Zero_2D4EE8(out, a, b): VU0 microprogram 0x0 on a (vf2) and b (vf3); stores its vf1 at out and
// returns its vi2.
// PS2RECOMP-QUIRK: the vcallms runs the VU0 microprogram through the runtime (executeVU0Microprogram), as
// PS2Recomp's code does; on the PS2 the VU0 runs it in parallel with the EE (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2D4EE8, RunVU0Zero_2D4EE8, ps2x_decomp::Leaf)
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
    lqc2(2, arg(ctx, 1));
    lqc2(3, arg(ctx, 2));
    vcallms(0x0u);
    sqc2(1, arg(ctx, 0));
    ret(ctx, static_cast<uint32_t>(ctx->vi[2])); // cfc2 v0, vi2
}
