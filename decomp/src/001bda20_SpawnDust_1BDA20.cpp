// 0x1BDA20 SpawnDust_1BDA20(area): a new 0x1C-byte particle (0x2023C0) at a random x below the area's width (+8)
// and y below its height (+0xC), size 8..38 and speed 0.02..0.11 (all from 0x316030), set up by
// 0x1BEC10(area, &size, speed % 10) with f12 = x, is appended to the list +0x1C (count +0x1C, head +0x20, tail
// +0x24; nodes +0 next, +4 previous) and +0x10 counts up. Returns the new list count.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// The game traps on a width or height of 0 (break 7); PS2Recomp goes on with the dividend as the remainder.
// PS2RECOMP-QUIRK: PS2Recomp's div by 0 leaves the dividend in HI and its break 7 does not stop the game; the PS2
// traps on the game's own divide-by-zero check.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1BDA20, SpawnDust_1BDA20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t area = arg(ctx, 0);
    auto rem = [](int32_t a, int32_t b) { return b == 0 ? a : b == -1 ? 0 : a % b; };
    Frame f(ctx, 0x50);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x1BEC10 sees next to the size
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x20u), q[0]);
        g.st64(f.at(0x28u), q[1]);
    }
    g.stf(f.at(0x40u), ctx->f[22]);
    g.stf(f.at(0x38u), ctx->f[21]);
    g.stf(f.at(0x30u), ctx->f[20]);
    int32_t r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {}));
    const int32_t xi = rem(r, cvtWS(g.ldf(area + 8u)));
    const float x = static_cast<float>(xi);
    r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {static_cast<uint32_t>(xi)}));
    const int32_t yi = rem(r, cvtWS(g.ldf(area + 0xCu)));
    const float y = static_cast<float>(yi);
    r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {static_cast<uint32_t>(yi)}));
    const int32_t size = rem(r, 31) + 8;
    g.stf(f.at(0), static_cast<float>(size));
    r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {static_cast<uint32_t>(size)}));
    const int32_t tenth = rem(r, 10);
    const float speed = FPU_ADD_S(FPU_DIV_S(static_cast<float>(tenth), 100.0f), 0.02f);
    ctx->f[12] = x;
    call(rdram, ctx, runtime, 0x1BEC10u, {area, f.at(0), static_cast<uint32_t>(tenth)});
    const uint32_t dust = call(rdram, ctx, runtime, 0x2023C0u, {0x1Cu, 2});
    ctx->f[0] = g.ldf(f.at(0));
    g.st32(dust, 0);
    g.st32(dust + 4u, 0);
    g.stf(dust + 8u, x);
    g.stf(dust + 0x10u, ctx->f[0]);
    g.stf(dust + 0xCu, y);
    g.stf(dust + 0x14u, speed);
    g.st32(dust + 0x18u, 0);
    const uint32_t list = area + 0x1Cu;
    g.st32(dust, 0);
    g.st32(dust + 4u, g.ld32(list + 8u));
    if (g.ld32(list + 8u) != 0)
        g.st32(g.ld32(list + 8u), dust);
    if (g.ld32(list + 4u) == 0)
        g.st32(list + 4u, dust);
    g.st32(list + 8u, dust);
    const uint32_t count = g.ld32(area + 0x1Cu) + 1u;
    g.st32(area + 0x1Cu, count);
    g.st32(area + 0x10u, g.ld32(area + 0x10u) + 1u);
    setReg(ctx, 3, g.ld32(area + 0x10u));
    ret(ctx, count);
}
