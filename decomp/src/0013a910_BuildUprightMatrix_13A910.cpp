// 0x13A910 BuildUprightMatrix_13A910(_, matrix, obj): the matrix of obj's record 0x12 (CallFindIndex16_101A20 /
// GetRecord64_101AF0) through obj's frame (+0x40's +0x10, MatrixTransform24BE90 mode 2), stood upright: up (0, 1, 0),
// the at row flattened (y 0) and normalized, right = up x at, and the height (+0x34) taken from the player's
// position (the named ref GetPlayer 0x6B45E0 through NotifyAndRelease_1FF460, then GetPart40_13C330), then
// ClearFlags20003_24B650.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never
// ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x13A910, BuildUprightMatrix_13A910, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t matrix = arg(ctx, 1), obj = arg(ctx, 2);
    const Frame frame(ctx, 0x40);
    const uint32_t note = frame.at(0);
    const uint32_t index = call(rdram, ctx, runtime, 0x101A20u, {obj, 0x12});
    call(rdram, ctx, runtime, 0x101AF0u, {obj, index, matrix});
    call(rdram, ctx, runtime, 0x24BE90u, {matrix, g.ld32(obj + 0x40) + 0x10, 2});
    // upright: up (0, 1, 0), at flattened
    const uint32_t up = matrix + 0x10, at = matrix + 0x20;
    g.stf(at + 4, 0.0f);
    g.stf(up + 4, 1.0f);
    g.stf(up + 8, 0.0f);
    g.stf(up, 0.0f);
    call(rdram, ctx, runtime, 0x24EA20u, {at, at});
    {
        const float ux = g.ldf(up), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
        const float ax = g.ldf(at), ay = g.ldf(at + 4), az = g.ldf(at + 8);
        g.stf(matrix, FPU_SUB_S(FPU_MUL_S(uy, az), FPU_MUL_S(uz, ay)));
        g.stf(matrix + 8, FPU_SUB_S(FPU_MUL_S(ux, ay), FPU_MUL_S(uy, ax)));
        g.stf(matrix + 4, FPU_SUB_S(FPU_MUL_S(uz, ax), FPU_MUL_S(ux, az)));
    }
    // the height from the player
    const uint32_t player = g.ld32(0x6B45E0u);
    g.st32(note, player);
    g.st32(note + 4, 0);
    if (player != g.ld32(0x701A70u) && g.ld32(player) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {note});
    const uint32_t position = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(note + 4)});
    g.stf(matrix + 0x34, g.ldf(position + 4));
    call(rdram, ctx, runtime, 0x24B650u, {matrix});
    retVoid(ctx);
}
