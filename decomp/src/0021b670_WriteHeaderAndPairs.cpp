// 0x21B670 WriteHeaderAndPairs(stream, unused, base, offset): writes the record at *(base + offset) to stream: a
// version word 1 (from the stack), three blocks of 12, 12 and 16 bytes (+4, +0x10, +0x1C), the pair count (+0x2C),
// then each pair {word, block of 4} of the array at +0x30 (0x249E08 writes a word, 0x249D70 a block). Returns stream.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21B670, WriteHeaderAndPairs, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    const uint32_t record = g.ld32(arg(ctx, 2) + arg(ctx, 3));
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (0x249E08 is handed a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16); // s2
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16); // s3
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t version = frame.at(0x0);
    g.st32(version, 1);
    call(rdram, ctx, runtime, 0x249E08u, {stream, version, 4u});
    call(rdram, ctx, runtime, 0x249D70u, {stream, record + 0x4u, 0xCu});
    call(rdram, ctx, runtime, 0x249D70u, {stream, record + 0x10u, 0xCu});
    call(rdram, ctx, runtime, 0x249D70u, {stream, record + 0x1Cu, 0x10u});
    call(rdram, ctx, runtime, 0x249E08u, {stream, record + 0x2Cu, 4u});
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(record + 0x2Cu)); ++i)
    {
        const uint32_t at = 8u * static_cast<uint32_t>(i);
        call(rdram, ctx, runtime, 0x249E08u, {stream, g.ld32(record + 0x30u) + at, 4u});
        call(rdram, ctx, runtime, 0x249D70u, {stream, g.ld32(record + 0x30u) + at + 4u, 4u});
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x50)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x40)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x30)), 16);
    std::memcpy(&ctx->r[19], mem(rdram, frame.at(0x20)), 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
    ret(ctx, stream);
}
