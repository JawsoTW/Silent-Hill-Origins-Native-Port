// 0x306720 MatrixStreamRead (stream, matrix): finds the struct chunk (0x249C28(stream, 1, &length, &version)); a missing chunk, a version outside
// 0x35000..0x37002 or a short read (0x24D518 of length bytes into a cleared 0x34-byte buffer) reports an error (0x24A120 /
// 0x24A068: 0x8000001A, 0x80000004) and gives 0; a null matrix is created (0x24BFD0; 0 when that fails); the four 3-float
// rows go to the 16-byte rows of the matrix, its flags (+0xC) = the read flags & 3, and a matrix with both flags is
// passed to 0x24B6F0(matrix, matrix); returns the matrix
#include "decomp_d.h"

PS2X_DECOMP(0x306720, MatrixStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t stream = arg(ctx, 0);
    uint64_t matrix = reg64(ctx, 5);
    auto fail = [&](uint32_t at, uint32_t code) {
        g.st32(at, 1);
        g.st32(at + 4, jal(rdram, ctx, runtime, 0x24A120u, {code}));
        jal(rdram, ctx, runtime, 0x24A068u, {at});
    };
    jal(rdram, ctx, runtime, 0x249C28u, {stream, 1, frame.at(0x50), frame.at(0x54)});
    if (reg64(ctx, 2) == 0)
    {
        fail(frame.at(0), 0x8000001Au);
        ret(ctx, 0);
        return;
    }
    if (g.ld32(frame.at(0x54)) - 0x35000u >= 0x2003u)
    {
        fail(frame.at(0x40), 0x80000004u);
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x3124F4u, {frame.at(0), 0, 0x34});
    jal(rdram, ctx, runtime, 0x24D518u, {stream, frame.at(0), g.ld32(frame.at(0x50))});
    if (sext(g.ld32(frame.at(0x50))) != reg64(ctx, 2))
    {
        fail(frame.at(0x40), 0x8000001Au);
        ret(ctx, 0);
        return;
    }
    if (matrix == 0)
    {
        jal(rdram, ctx, runtime, 0x24BFD0u);
        matrix = reg64(ctx, 2);
        if (matrix == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    const uint32_t m = static_cast<uint32_t>(matrix);
    const uint32_t flags = g.ld32(frame.at(0x30)) & 3;
    g.st32(m + 0xC, 0);
    for (uint32_t row = 0; row < 4; ++row)
        for (uint32_t i = 0; i < 12; ++i)
            g.st8(m + row * 16 + i, g.ld8(frame.at(row * 12 + i)));
    g.st32(m + 0xC, flags);
    if (flags == 3)
    {
        uint64_t lastCopy = 0; // a3 = the last 8 bytes the game's copy loaded (+0x24..+0x2B)
        for (uint32_t i = 0; i < 8; ++i)
            lastCopy |= static_cast<uint64_t>(g.ld8(frame.at(0x24 + i))) << (8 * i);
        setReg64(ctx, 7, lastCopy);
        jal(rdram, ctx, runtime, 0x24B6F0u, {m, m});
    }
    setReg64(ctx, 2, matrix);
    retVoid(ctx);
}
