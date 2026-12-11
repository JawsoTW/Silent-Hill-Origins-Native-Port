// 0x24BE90 MatrixTransform(matrix, other, combine) (RenderWare RwMatrixTransform): combine 0 = replace (copies
// other), 1 = precombine (matrix = other * matrix via 0x24B670), 2 = postcombine (matrix = matrix * other).
// Any other combine reports error {1, 0x24A120(0x80000003, 0x6AB7A0)} and returns NULL. Returns matrix.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x24BE90, MatrixTransform24BE90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // the game's stack frame: callees see the same stack addresses
    const uint32_t matrix = arg(ctx, 0), other = arg(ctx, 1);
    const uint64_t combine = reg64(ctx, 6);
    const auto copy64 = [&](uint32_t to, uint32_t from) {
        for (uint32_t i = 0; i < 0x40u; i += 0x10u)
            WRITE128((to + i) & ~0xFu, READ128((from + i) & ~0xFu));
    };
    if (combine == 1) {
        const uint32_t temp = stackFrame.at(0);
        call(rdram, ctx, runtime, 0x24B670u, {temp, other, matrix});
        copy64(matrix, temp);
        return ret(ctx, matrix);
    }
    if (combine == 0) {
        copy64(matrix, other);
        return ret(ctx, matrix);
    }
    if (combine == 2) {
        const uint32_t temp = stackFrame.at(0x40);
        call(rdram, ctx, runtime, 0x24B670u, {temp, matrix, other});
        copy64(matrix, temp);
        return ret(ctx, matrix);
    }
    const uint32_t error = stackFrame.at(0x80);
    g.st32(error, 1);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x24A120u, {0x80000003u, 0x6AB7A0u});
    g.st32(error + 4u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    return ret(ctx, 0);
}
