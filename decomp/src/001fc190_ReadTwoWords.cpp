// 0x1FC190 ReadTwoWords(unused, stream): 0x24D518(stream, &a, 4) then 0x24D518(stream, &b, 4) into two stack words
// (b set to 0 first); the words are dropped. Returns what the second call returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FC190, ReadTwoWords, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const uint32_t stream = arg(ctx, 1);
    Frame frame(ctx, 0x30);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    st32(rdram, frame.at(4), 0);
    call(rdram, ctx, runtime, 0x24D518u, {stream, frame.at(0), 4u});
    call(rdram, ctx, runtime, 0x24D518u, {stream, frame.at(0) | 4u, 4u});
    retVoid(ctx);
}
