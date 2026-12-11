// 0x2532D0 ReadGlobals6B3F98(stream, size): reads one word from the stream into 0x6B3F98 (0x249EF8 read(stream, buffer, 4)); when size
// is 8, also reads a second word into 0x6B3F9C. Returns stream, or NULL if a read failed.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2532D0, ReadGlobals6B3F98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x30);
    const uint64_t stream = reg64(ctx, 4), size = reg64(ctx, 5);
    if (call(rdram, ctx, runtime, 0x249EF8u, {static_cast<uint32_t>(stream), 0x6B3F98u, 4}) == 0)
        return ret(ctx, 0);
    if (size != 8)
    {
        setReg64(ctx, 2, stream);
        ctx->pc = reg(ctx, 31);
        return;
    }
    if (call(rdram, ctx, runtime, 0x249EF8u, {static_cast<uint32_t>(stream), 0x6B3F9Cu, 4}) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 2, stream);
    ctx->pc = reg(ctx, 31);
}
