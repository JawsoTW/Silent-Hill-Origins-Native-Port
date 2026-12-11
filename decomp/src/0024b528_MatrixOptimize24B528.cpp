// 0x24B528 MatrixOptimize24B528(matrix, tolerance) (RenderWare RwMatrixOptimize): tolerance NULL = the default at
// engine globals + 0xC + *0x6B3F60. Normal = 0x24B220(matrix) <= tolerance[0], orthogonal = 0x24B188(matrix) <=
// tolerance[1], and, when both, identity = 0x24B2C8(matrix) <= tolerance[2]. Sets or clears flag bits 1 / 2 /
// 0x20000 of matrix->flags (+0xC) by those. Returns matrix.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x24B528, MatrixOptimize24B528, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame
    const uint64_t matrix64 = reg64(ctx, 4);
    const uint32_t matrix = static_cast<uint32_t>(matrix64);
    uint32_t tolerance = arg(ctx, 1);
    if (tolerance == 0)
    {
        setReg(ctx, 3, g.ld32(0x6B3F60u));
        setReg(ctx, 2, 0x730FD4u);
        tolerance = g.ld32(0x6B3F60u) + 0x730FD4u;
    }
    call(rdram, ctx, runtime, 0x24B220u, {matrix});
    ctx->f[1] = g.ldf(tolerance);
    const bool normal = le_s(ctx->f[0], ctx->f[1]);
    call(rdram, ctx, runtime, 0x24B188u, {matrix});
    ctx->f[1] = g.ldf(tolerance + 4u);
    const bool orthogonal = le_s(ctx->f[0], ctx->f[1]);
    bool identity = false;
    if (normal && orthogonal)
    {
        call(rdram, ctx, runtime, 0x24B2C8u, {matrix});
        ctx->f[1] = g.ldf(tolerance + 8u);
        identity = le_s(ctx->f[0], ctx->f[1]);
    }
    uint32_t flags = g.ld32(matrix + 0xCu);
    flags = normal ? flags | 1u : flags & 0xFFFFFFFEu;
    flags = orthogonal ? flags | 2u : flags & 0xFFFFFFFDu;
    flags = identity ? flags | 0x20000u : flags & 0xFFFDFFFFu;
    g.st32(matrix + 0xCu, flags);
    setReg(ctx, 3, flags);
    setReg64(ctx, 2, matrix64);
    ctx->pc = reg(ctx, 31);
}
