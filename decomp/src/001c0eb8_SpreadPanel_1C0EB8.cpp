// 0x1C0EB8 SpreadPanel_1C0EB8(panel, f12 = t): lays out the quad *(panel +0x454) with 0x1C0738(panel, quad). For t
// up to 0.5 it then spreads the corners by a tenth of the direction row +0x4C of the table at 0x3396B8 (x at +0, y
// at +4): x0 -= dx, y0 += dy, x1 = x0, y1 -= dy, x2 += dx, and the shared corners +0x2C = y1, +0x38 = x2, +0x3C =
// y0. Returns the quad then. The function list runs this entry on into the next functions; only this first
// function is written here.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C0EB8, SpreadPanel_1C0EB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t panel = arg(ctx, 0);
    const float t = ctx->f[12];
    Frame f(ctx, 0x20);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x10u), q[0]);
        g.st64(f.at(0x18u), q[1]);
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    const bool late = setCC(ctx, FPU_C_LT_S(0.5f, t));
    call(rdram, ctx, runtime, 0x1C0738u, {panel, g.ld32(panel + 0x454u)});
    if (late)
    {
        retVoid(ctx);
        return;
    }
    const float tenth = asFloat(0x3DCCCCCDu);
    const uint32_t table = 0x3396B8u;
    auto quad = [&]() { return g.ld32(panel + 0x454u); };
    auto dir = [&](uint32_t k) { return FPU_MUL_S(g.ldf(table + g.ld32(quad() + 0x4Cu) * 8u + k), tenth); };
    g.stf(quad() + 8u, FPU_SUB_S(g.ldf(quad() + 8u), dir(0)));
    g.stf(quad() + 0xCu, FPU_ADD_S(g.ldf(quad() + 0xCu), dir(4u)));
    g.st32(quad() + 0x18u, g.ld32(quad() + 8u));
    g.stf(quad() + 0x1Cu, FPU_SUB_S(g.ldf(quad() + 0x1Cu), dir(4u)));
    g.stf(quad() + 0x28u, FPU_ADD_S(g.ldf(quad() + 0x28u), dir(0)));
    g.st32(quad() + 0x2Cu, g.ld32(quad() + 0x1Cu));
    g.st32(quad() + 0x38u, g.ld32(quad() + 0x28u));
    g.st32(quad() + 0x3Cu, g.ld32(quad() + 0xCu));
    ctx->f[0] = g.ldf(quad() + 0xCu);
    ret(ctx, quad());
}
