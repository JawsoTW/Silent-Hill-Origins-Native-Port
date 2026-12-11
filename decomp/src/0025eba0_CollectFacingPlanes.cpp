// 0x25EBA0 CollectFacingPlanes(camera, dir): calls 0x224C48(camera, dir), then copies the camera's six 20-byte
// frustum planes (from +0x94) whose normal faces against dir (dot < 0; all six when dir is NULL) into a stack
// buffer that is thrown away. v0 is left pointing just past the last plane copied, as in the game.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x25EBA0, CollectFacingPlanes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0);
    const uint32_t camera = arg(ctx, 0), dir = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x224C48u);
    ctx->f[5] = 0.0f;
    uint32_t plane = camera + 0x94, to = stackFrame.at(0);
    for (int32_t left = 5; left >= 0; --left, plane += 0x14)
    {
        if (dir != 0)
        {
            const float nx = g.ldf(dir), ny = g.ldf(dir + 4), nz = g.ldf(dir + 8);
            const float px = mul_s(g.ldf(plane), nx);
            const float py = mul_s(g.ldf(plane + 4), ny);
            const float pz = mul_s(g.ldf(plane + 8), nz);
            const float dot = add_s(add_s(px, py), pz);
            ctx->f[0] = nz;
            ctx->f[1] = dot;
            ctx->f[2] = pz;
            ctx->f[3] = py;
            ctx->f[4] = ny;
            if (!lt_s(dot, 0.0f))
                continue;
        }
        uint64_t a = 0, b = 0;
        for (uint32_t i = 0; i < 8; ++i)
        {
            a |= static_cast<uint64_t>(g.ld8(plane + i)) << (i * 8);
            b |= static_cast<uint64_t>(g.ld8(plane + 8 + i)) << (i * 8);
        }
        const uint32_t c = g.ld32(plane + 0x10);
        for (uint32_t i = 0; i < 8; ++i)
        {
            g.st8(to + i, static_cast<uint8_t>(a >> (i * 8)));
            g.st8(to + 8 + i, static_cast<uint8_t>(b >> (i * 8)));
        }
        g.st32(to + 0x10, c);
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        setReg(ctx, 6, c);
        to += 0x14;
    }
    setReg(ctx, 3, 0xFFFFFFFFu);
    ret(ctx, to);
}
