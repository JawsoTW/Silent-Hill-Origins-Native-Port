// 0x217510 Start2157B8At(obj, a, pos, f): pos's 16 bytes are copied to the stack (any alignment) with the 4th word
// set to 0; InitState25C(obj) (0x2175B8); 0x2157B8(obj, a, &copy, 0, 0) with f in f12. Returns word obj+0x270.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x217510, Start2157B8At, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), pos = arg(ctx, 2);
    const float f = farg(ctx, 0);
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16); // s1, all 128 bits (sq)
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    stf(rdram, frame.at(0x40), ctx->f[20]);
    const uint32_t copy = frame.at(0);
    const uint64_t low = g.ldu64(pos), high = g.ldu64(pos + 8u);
    g.st64(copy, low);
    g.st64(copy + 8u, high);
    g.st32(copy + 0xCu, 0);
    call(rdram, ctx, runtime, 0x2175B8u, {obj});
    ctx->f[12] = f;
    call(rdram, ctx, runtime, 0x2157B8u, {obj, a, copy, 0u, 0u});
    ret(ctx, g.ld32(obj + 0x270u));
}
