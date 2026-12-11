// 0x1B6BD0 Layout_1B6BD0(obj, out): the box {x = obj+0x264, y = 448, w = 512 - 2x, h = obj+0x288} (also at out+0x10)
// is laid out by 0x217510(0x216EA0(0), out+0, box, f12 = width word out+0x20 of obj+0x26C) into n lines (out+4);
// out+0x1C = n * h, out+8 = -(n * h), out+0xC = out+0x14, out+0x24 = 0, out+0x2C = (out+0x14 - out+8) / obj+0x284
// and out+0x28 = its inverse when above 0, else 10000.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B6BD0, Layout_1B6BD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    Frame f(ctx, 0x40);
    uint64_t q[4];
    std::memcpy(q, &ctx->r[16], 32);
    g.st64(f.at(0x30u), q[0]); // the prologue's saves, which 0x217510 sees next to the box
    g.st64(f.at(0x38u), q[1]);
    g.st64(f.at(0x20u), q[2]);
    g.st64(f.at(0x28u), q[3]);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    const float x = g.ldf(obj + 0x264u);
    g.stf(out + 0x14u, 448.0f);
    g.stf(out + 0x10u, x);
    g.stf(f.at(0), x);
    g.stf(f.at(4u), 448.0f);
    const float w = FPU_SUB_S(512.0f, FPU_ADD_S(g.ldf(obj + 0x264u), g.ldf(obj + 0x264u)));
    g.stf(out + 0x18u, w);
    g.stf(f.at(8u), w);
    g.stf(f.at(0xCu), g.ldf(obj + 0x288u));
    const uint32_t font = call(rdram, ctx, runtime, 0x216EA0u, {0});
    setReg(ctx, 3, obj + (g.ld32(out + 0x20u) << 2));
    ctx->f[12] = g.ldf(obj + (g.ld32(out + 0x20u) << 2) + 0x26Cu);
    const uint32_t lines = call(rdram, ctx, runtime, 0x217510u, {font, g.ld32(out), f.at(0)});
    g.st32(out + 4u, lines);
    const float height = FPU_MUL_S(static_cast<float>(static_cast<int32_t>(lines)), g.ldf(obj + 0x288u));
    const float top = g.ldf(out + 0x14u);
    g.stf(out + 0x24u, 0.0f);
    g.stf(out + 0xCu, top);
    const float bottom = FPU_SUB_S(0.0f, height);
    g.stf(out + 0x1Cu, height);
    g.stf(out + 8u, bottom);
    const float pages = FPU_DIV_S(FPU_SUB_S(top, bottom), g.ldf(obj + 0x284u));
    g.stf(out + 0x2Cu, pages);
    if (FPU_C_OLT_S(0.0f, pages))
        ctx->f[0] = FPU_DIV_S(1.0f, pages);
    else
        ctx->f[0] = 10000.0f;
    g.stf(out + 0x28u, ctx->f[0]);
    retVoid(ctx);
}
