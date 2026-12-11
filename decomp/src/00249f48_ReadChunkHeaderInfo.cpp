// 0x249F48 ReadChunkHeaderInfo(stream, info): reads a chunk header with 0x249AA8(stream, &type, &length, &version,
// &build) (four stack words) and copies the four words to info +0..+0xC; info +0x10 = 0x249A60(info) (the version
// decoder). Returns stream, or NULL when the header could not be read.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x249F48, ReadChunkHeaderInfo, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t info = arg(ctx, 1);
    const uint32_t words = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x249AA8u, {static_cast<uint32_t>(stream), words, words | 4u, words | 8u, words | 0xCu});
    const uint64_t ok = reg64(ctx, 2);
    const uint32_t type = g.ld32(words);
    setReg(ctx, 6, type);
    if (ok == 0)
        return ret(ctx, 0);
    const uint32_t length = g.ld32(words + 4), version = g.ld32(words + 8), build = g.ld32(words + 0xC);
    g.st32(info + 0, type);
    g.st32(info + 4, length);
    g.st32(info + 8, version);
    g.st32(info + 0xC, build);
    setReg(ctx, 3, version);
    setReg(ctx, 2, length);
    g.st32(info + 0x10, call(rdram, ctx, runtime, 0x249A60u, {info, build}));
    setReg64(ctx, 2, stream);
    ctx->pc = reg(ctx, 31);
}
