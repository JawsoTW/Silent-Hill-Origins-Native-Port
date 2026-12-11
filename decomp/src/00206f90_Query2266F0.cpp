// 0x206F90 Query2266F0(obj): 0x2266F0(word obj+4, 0x206F38, &result) with result (on the stack) set to 0 first;
// returns result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x206F90, Query2266F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x20);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t result = frame.at(0);
    st32(rdram, result, 0);
    call(rdram, ctx, runtime, 0x2266F0u, {ld32(rdram, arg(ctx, 0) + 4u), 0x206F38u, result});
    ret(ctx, ld32(rdram, result));
}
