// 0x28F370 StreamReadObject70(object, stream): reads a 0x70-byte header (0x24D518; anything short gives 0), stores
// the object's four floats +0..+C, converted to whole numbers, as the bytes +0x60..+0x63, then reads the rest with
// 0x28ED88(object, header, stream) when the header's version (+0) is 1 (its result returned), else returns 0. f0 is
// left holding the last conversion, as in the game.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x28F370, StreamReadObject70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0); // the game's stack frame: the header is read to its +0
    const uint32_t object = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t header = stackFrame.at(0);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, header, 0x70u}) != 0x70u)
        return ret(ctx, 0);
    int32_t last = 0;
    for (uint32_t i = 0; i < 4; ++i)
    {
        last = cvtws(g.ldf(object + i * 4u));
        g.st8(object + 0x60u + i, static_cast<uint8_t>(last));
    }
    ctx->f[0] = asFloat(static_cast<uint32_t>(last));
    if (g.ld32(header) != 1)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x28ED88u, {object, header, stream});
    ctx->pc = reg(ctx, 31);
}
