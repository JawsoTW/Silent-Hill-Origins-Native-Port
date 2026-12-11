// 0x201A08 LoadAndAttach201820(obj, stream): buf = 0x2023C0(word obj+4, 2) (allocate), 0x24D518(stream, buf, word
// obj+4) (read); r = 0x2018F0(buf, &out, 0, 0) (stack slot); when r is not 0, 0x201820(r, 1); then operator
// delete(buf) (0x2022E0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x201A08, LoadAndAttach201820, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t obj = arg(ctx, 0), stream = arg(ctx, 1);
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16); // s1, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16); // s2, all 128 bits (sq)
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t buffer = call(rdram, ctx, runtime, 0x2023C0u, {g.ld32(obj + 4u), 2u});
    call(rdram, ctx, runtime, 0x24D518u, {stream, buffer, g.ld32(obj + 4u)});
    const uint32_t loaded = call(rdram, ctx, runtime, 0x2018F0u, {buffer, frame.at(0), 0u, 0u});
    if (loaded != 0)
        call(rdram, ctx, runtime, 0x201820u, {loaded, 1u});
    call(rdram, ctx, runtime, 0x2022E0u, {buffer});
    retVoid(ctx);
}
