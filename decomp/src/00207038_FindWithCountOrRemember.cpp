// 0x207038 FindWithCountOrRemember(list, count): the word at 0x5C0298 = 0; 0x255168(list, CountOrRemember
// (0x207010), &count) with count on the stack; returns the word at 0x5C0298 (what the callback kept).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x207038, FindWithCountOrRemember, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x30);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t counter = frame.at(0);
    st32(rdram, counter, arg(ctx, 1));
    st32(rdram, 0x5C0298u, 0);
    call(rdram, ctx, runtime, 0x255168u, {arg(ctx, 0), 0x207010u, counter});
    ret(ctx, ld32(rdram, 0x5C0298u));
}
