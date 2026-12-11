// 0x30DAA8 ReadEmptyChunkTag (obj, stream): reads a 4-byte tag from the stream (0x249EF8(stream->+0, &tag, 4)); when it is type 0xE with an
// empty high half it calls 0x2A9038(obj; f12 = 1.0), moves the stream's position (+4) on by 4 and returns 1, else 0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x30DAA8, ReadEmptyChunkTag, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t stream = arg(ctx, 1), tag = frame.at(0);
    setReg(ctx, 4, g.ld32(stream));
    setReg(ctx, 5, tag);
    setReg(ctx, 6, 4);
    jal(rdram, ctx, runtime, 0x249EF8u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t word = g.ld32(tag);
    if ((word & 0xFFFF) != 0xE || (word >> 16) != 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[12] = fbits(0x3F800000u);
    setReg64(ctx, 4, obj64);
    jal(rdram, ctx, runtime, 0x2A9038u);
    if (stream != 0)
        g.st32(stream + 4, g.ld32(stream + 4) + 4);
    ret(ctx, 1);
}
