// 0x201B70 ReadBlockAndRegister(desc, stream): reads a size word, a block of that size (into a new buffer from
// 0x2023C0(size, 2)) and a second word from stream (0x24D518 reads), hands the block's sections (as in
// LoadAndRegisterBlock: first, second, third, fifth) with the stream and the second word to 0x2019D0, runs 0x19F0B8,
// skips the rest of desc's length (+4, less both words, the block and 8) by reading it onto the stack, and frees
// the buffer (0x2022E0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x201B70, ReadBlockAndRegister, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 0), stream = arg(ctx, 1);
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16); // s2
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t size = frame.at(0x10), word = frame.at(0x14);
    g.st32(size, 0);
    call(rdram, ctx, runtime, 0x24D518u, {stream, size, 4u});
    const uint32_t buffer = call(rdram, ctx, runtime, 0x2023C0u, {g.ld32(size), 2u});
    call(rdram, ctx, runtime, 0x24D518u, {stream, buffer, g.ld32(size)});
    g.st32(word, 0);
    call(rdram, ctx, runtime, 0x24D518u, {stream, word, 4u});
    const uint32_t first = buffer + 0x4u;
    const uint32_t second = first + g.ld32(buffer);
    const uint32_t third = second + 0x14u;
    const uint32_t fourthSize = third + g.ld32(second + 0x10u);
    const uint32_t fifth = fourthSize + 0x4u + g.ld32(fourthSize) + 0x4u;
    call(rdram, ctx, runtime, 0x2019D0u, {first, second, third, fifth, stream, g.ld32(word)});
    call(rdram, ctx, runtime, 0x19F0B8u, {});
    const uint32_t rest = g.ld32(desc + 0x4u) - g.ld32(word) - g.ld32(size) - 8u;
    setReg(ctx, 6, rest);
    if (static_cast<int32_t>(rest) > 0)
        call(rdram, ctx, runtime, 0x24D518u, {stream, frame.at(0x0)});
    call(rdram, ctx, runtime, 0x2022E0u, {buffer});
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x50)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x40)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x30)), 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x20)));
    retVoid(ctx);
}
