// 0x2AD018 CreateFromDescription (a, b, c, f12): n = 0x2ABDF0(a, b, c) (the size), p = 0x2B4AD0(n, 0x10, 0x30900) (new); with {p, n, p} at the
// bottom of a 0x60-byte stack frame returns 0x2ABF00(&that, a, b, c, f12)
#include "decomp_d.h"

PS2X_DECOMP(0x2AD018, CreateFromDescription, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2);
    const float scale = farg(ctx, 0);
    const uint32_t size = jal(rdram, ctx, runtime, 0x2ABDF0u);
    g.st32(frame.at(4), size);
    const uint32_t p = jal(rdram, ctx, runtime, 0x2B4AD0u, {size, 0x10u, 0x30900u});
    g.st32(frame.at(8), p);
    g.st32(frame.at(0), p);
    ctx->f[12] = scale;
    jal(rdram, ctx, runtime, 0x2ABF00u, {frame.at(0), a, b, c});
    retVoid(ctx);
}
