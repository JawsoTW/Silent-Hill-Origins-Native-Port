// 0x1C07C0 DrawPanelPart_1C07C0(panel, unused, part, texture, f12 alpha): picks the part's image (panel +0x3BC
// [part +0x4C]) with 0x1B4010; with no image the texture becomes 0x69DD38. Builds a quad on the stack (0x100 bytes
// cleared, 0x3124F4 = memset): four corners at +0x100 = the panel's position (+0 / +4) plus the part's corner offsets
// (+8 / +0xC, 16 bytes apart), each cut to whole numbers, y divided by the aspect 0.857 (0.643 when *0x33830C
// +0x198 is set). Then 0x1B3B80(quad, corners..., texture, &corners[0].y + 0x24, -1, f12 = *0x730FE0, f13 = alpha,
// f14 = 1, f15 = 0, f16 = -1, f17 = 1), 0x1B3D68(quad, f12 = part +0x48, f13 = 1) and 0x1B3FE0(quad, 4), whose
// result it returns.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C07C0, DrawPanelPart_1C07C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t panel = arg(ctx, 0), part = arg(ctx, 2);
    uint32_t texture = arg(ctx, 3);
    const float alpha = ctx->f[12];
    Frame f(ctx, 0x1A0);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x180u, 0x170u, 0x160u, 0x150u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x140u), reg64(ctx, 31));
        g.stf(f.at(0x190u), ctx->f[20]);
        g.stf(f.at(0x198u), ctx->f[21]);
    }
    const uint32_t images = panel + 0x3BCu;
    call(rdram, ctx, runtime, 0x1B4010u, {g.ld32(images + g.ld32(part + 0x4Cu) * 4u)});
    if (g.ld32(images + g.ld32(part + 0x4Cu) * 4u) == 0)
        texture = 0x69DD38u;
    const uint32_t quad = f.at(0), corners = f.at(0x100u), pos = f.at(0x120u), posCopy = f.at(0x130u);
    call(rdram, ctx, runtime, 0x3124F4u, {quad, 0, 0x100u});
    call(rdram, ctx, runtime, 0x3124F4u, {posCopy, 0, 8u});
    g.st32(posCopy + 4u, g.ld32(panel + 4u));
    g.st32(posCopy, g.ld32(panel));
    const uint32_t screen = g.ld32(0x33830Cu);
    g.st64(pos, g.ld64(posCopy));
    for (uint32_t k = 0; k < 4; ++k)
    {
        const uint32_t c = corners + k * 8u, off = part + 8u + k * 16u;
        g.stf(c, static_cast<float>(cvtWS(FPU_ADD_S(g.ldf(pos), g.ldf(off)))));
        g.stf(c + 4u, static_cast<float>(cvtWS(FPU_ADD_S(g.ldf(pos + 4u), g.ldf(off + 4u)))));
        const float aspect = g.ld32(screen + 0x198u) != 0 ? asFloat(0x3F24924Au) : asFloat(0x3F5B6DB7u);
        g.stf(c + 4u, FPU_MUL_S(g.ldf(c + 4u), FPU_DIV_S(1.0f, aspect)));
    }
    ctx->f[12] = g.ldf(0x730FE0u);
    ctx->f[13] = alpha;
    ctx->f[14] = 1.0f;
    ctx->f[15] = 0.0f;
    ctx->f[16] = -1.0f;
    ctx->f[17] = 1.0f;
    setReg(ctx, 10, corners + 0x24u); // left from the corner loop
    setReg(ctx, 11, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x1B3B80u, {quad, corners, corners + 8u, corners + 0x10u, corners + 0x18u, texture});
    ctx->f[12] = g.ldf(part + 0x48u);
    ctx->f[13] = 1.0f;
    call(rdram, ctx, runtime, 0x1B3D68u, {quad});
    call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4});
    retVoid(ctx);
}
