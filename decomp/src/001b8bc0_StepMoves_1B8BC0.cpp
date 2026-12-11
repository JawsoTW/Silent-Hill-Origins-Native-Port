// 0x1B8BC0 StepMoves_1B8BC0(obj, clock): ForEachChild24_1AEFE0(obj, clock); then for each of the 4 moves at
// obj+0x2C4 (0x14 bytes: +0 moving, +4 t, +8 value, +0xC to, +0x10 from) that is moving: StepClampLerp(&t, &value,
// f12 = clock+4, f13 = 0.33, f14 = obj+0x2C0, f15 = from, f16 = to) says whether it still moves, and the value goes
// out: move 0 to (+0x28C)->+4, move 1 to (+0x290)->+4, move 2 to (+0x294)->+0, move 3 to (+0x298)->+0. Returns 0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1B8BC0, StepMoves_1B8BC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t obj = arg(ctx, 0), clock = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x1AEFE0u);
    static const struct { uint32_t target, offset; } kOut[4] = {{0x28Cu, 4u}, {0x290u, 4u}, {0x294u, 0u}, {0x298u, 0u}};
    for (uint32_t i = 0; i < 4; ++i)
    {
        const uint32_t move = obj + 0x2C4u + i * 0x14u;
        if (g.ld32(move) == 0)
            continue;
        ctx->f[12] = g.ldf(clock + 4u);
        ctx->f[13] = fbits(0x3EA8F5C3u); // 0.33
        ctx->f[14] = g.ldf(obj + 0x2C0u);
        ctx->f[15] = g.ldf(move + 0x10u);
        ctx->f[16] = g.ldf(move + 0xCu);
        call(rdram, ctx, runtime, 0x1B4078u, {move + 4u, move + 8u});
        g.st32(move, reg64(ctx, 2) != 0 ? 1u : 0u); // still moving
        const uint32_t target = g.ld32(obj + kOut[i].target);
        const uint32_t value = g.ld32(move + 8u); // copied as bits (lwc1 / swc1)
        std::memcpy(&ctx->f[0], &value, 4);
        g.st32(target + kOut[i].offset, value);
    }
    ret(ctx, 0);
}
