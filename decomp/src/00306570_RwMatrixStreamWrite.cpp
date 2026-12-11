// 0x306570 RwMatrixStreamWrite (matrix, stream): a matrix whose type bits (+0xC & 3) are 3 is copied through 0x24B6F0 (orthonormalise),
// else its four quadwords are copied as they are; then a matrix chunk (0xD, size from 0x306568, version 0x37002, build
// 0x65) holding a 0x34-byte struct chunk: right / up / at / pos (three floats each) and the type bits, written with
// RwStreamWrite (0x24D6A8); returns the matrix, or 0 after reporting error 0x8000001C (0x24A120 / 0x24A068)
#include "decomp_d.h"

PS2X_DECOMP(0x306570, RwMatrixStreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t matrixReg = reg64(ctx, 4);
    const uint32_t matrix = arg(ctx, 0), stream = arg(ctx, 1);
    const Frame frame(ctx, 0xD0);
    const uint32_t out = frame.at(0), local = frame.at(0x40), error = frame.at(0x80);
    g.st32(local + 0xC, 0);
    if ((g.ld32(matrix + 0xC) & 3) == 3)
        jal(rdram, ctx, runtime, 0x24B6F0u, {local, matrix});
    else
        for (uint32_t i = 0; i < 0x40; i += 8) // lq / sq: whole quadwords
            g.st64(local + i, g.ld64((matrix & ~15u) + i));
    const uint32_t size = jal(rdram, ctx, runtime, 0x306568u, {local});
    auto fail = [&] {
        g.st32(error, 1);
        g.st32(error + 4, jal(rdram, ctx, runtime, 0x24A120u, {0x8000001Cu}));
        jal(rdram, ctx, runtime, 0x24A068u, {error});
        ret(ctx, 0);
    };
    if (jal(rdram, ctx, runtime, 0x249BD0u, {stream, 0xD, size, 0x37002, 0x65}) == 0 ||
        jal(rdram, ctx, runtime, 0x249BD0u, {stream, 1, 0x34, 0x37002, 0x65}) == 0)
    {
        fail();
        return;
    }
    g.st32(out + 0x30, g.ld32(local + 0xC) & 3);
    for (uint32_t k = 0; k < 4; ++k) // right, up, at, pos: 12 bytes each
    {
        g.stu64(out + k * 0xC, g.ldu64(local + k * 0x10));
        g.st32(out + k * 0xC + 8, g.ld32(local + k * 0x10 + 8));
    }
    if (jal(rdram, ctx, runtime, 0x24D6A8u, {stream, out, 0x34}) == 0)
    {
        fail();
        return;
    }
    setReg64(ctx, 2, matrixReg);
    retVoid(ctx);
}
