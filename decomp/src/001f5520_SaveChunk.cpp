// 0x1F5520 SaveChunk(owner, header, space): the counterpart of LoadChunkIfValid. Clears the 16-byte header
// (0x3124F4 = memset), puts the magic (4 bytes copied unaligned from the string whose address is at 0x33EAFC),
// version 4 and kind 0 in it, lets 0x1F4510(owner, &data, &space, 0, 4) write the data after it (data =
// header + 0x10; it lowers space), then stores the written size (space - what is left) and its 0x1D3380
// checksum. Returns the chunk's whole size (written size + 0x10).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F5520, SaveChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), header = arg(ctx, 1), space = arg(ctx, 2);
    constexpr uint32_t kMagicPtr = 0x33EAFCu;
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16); // s2
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16); // s3
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t data = header + 0x10u, dataPtr = frame.at(0x0), spacePtr = frame.at(0x4);
    st32(rdram, spacePtr, space);
    st32(rdram, dataPtr, data);
    call(rdram, ctx, runtime, 0x3124F4u, {header, 0u, 0x10u});
    g.stu32(header, g.ldu32(g.ld32(kMagicPtr)));
    g.st16(header + 0x6u, 0);
    g.st16(header + 0x4u, 4);
    call(rdram, ctx, runtime, 0x1F4510u, {owner, dataPtr, spacePtr, 0u, 4u});
    const uint32_t written = space - ld32(rdram, spacePtr);
    const uint32_t checksum = call(rdram, ctx, runtime, 0x1D3380u, {data, written});
    g.st32(header + 0x8u, checksum);
    g.st32(header + 0xCu, written);
    ret(ctx, written + 0x10u);
}
