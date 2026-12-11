// 0x249D70 StreamWriteViaBuffer(stream, data, size) (RenderWare): writes size bytes of data to the stream in pieces
// of at most 0x100 bytes, each first copied into a buffer on the stack with 0x1D7F70 (which may convert it) and
// then written with 0x24D6A8 RwStreamWrite. Returns stream, or NULL as soon as a write fails.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x249D70, StreamWriteViaBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x160); // the game's stack frame: callees see the same stack addresses
    const uint64_t stream = reg64(ctx, 4);
    uint64_t data = reg64(ctx, 5), size = reg64(ctx, 6);
    const uint32_t buffer = stackFrame.at(0);
    while (size != 0)
    {
        const uint64_t piece = size < 0x101u ? size : 0x100u;
        setReg(ctx, 4, buffer);
        setReg64(ctx, 5, data);
        setReg64(ctx, 6, piece);
        call(rdram, ctx, runtime, 0x1D7F70u);
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, buffer);
        setReg64(ctx, 6, piece);
        call(rdram, ctx, runtime, 0x24D6A8u);
        size = static_cast<uint32_t>(size) - static_cast<uint32_t>(piece);
        size = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(size)));
        if (reg64(ctx, 2) == 0)
            return ret(ctx, 0);
        data = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(data) + static_cast<uint32_t>(piece))));
    }
    setReg64(ctx, 2, stream);
    ctx->pc = reg(ctx, 31);
}
