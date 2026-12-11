// 0x1A8020 SnapToFloor_1A8020(area, pos): asks 0x1A7B70(area, &xz) with pos's x and z; when it moves them, they are
// written back to pos+0 and pos+4 (not +8: the game's own slip, kept).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A8020, SnapToFloor_1A8020, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t area = arg(ctx, 0), pos = arg(ctx, 1);
    Frame f(ctx, 0x30);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x1A7B70 sees next to x and z
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x20u), q[0]);
        g.st64(f.at(0x28u), q[1]);
    }
    g.stf(f.at(0), g.ldf(pos));
    g.stf(f.at(4u), g.ldf(pos + 8u));
    const uint32_t moved = call(rdram, ctx, runtime, 0x1A7B70u, {area, f.at(0)});
    ctx->f[0] = g.ldf(f.at(0));
    if (moved != 0)
    {
        ctx->f[1] = g.ldf(f.at(4u));
        g.stf(pos, ctx->f[0]);
        g.stf(pos + 4u, ctx->f[1]);
    }
    retVoid(ctx);
}
