// 0x204718 Check13BE90ThenLoad(obj, a, b): 0 when 0x13BE90(a, word obj+8) is non-zero; otherwise
// 0x1FDE98(b, word (word obj+4)+0, word obj+8).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x204718, Check13BE90ThenLoad, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const Guest g{rdram, ctx, runtime}; // obj+4 may point at a special address (the game reads those as the runtime does)
    Frame frame(ctx, 0x40);
    // the game's own frame holds what its prologue saved (a callee's pointer may land in it)
    st<uint64_t>(rdram, frame.at(0x0), reg64(ctx, 31));
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[18], 16); // s2, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16); // s0
    if (call(rdram, ctx, runtime, 0x13BE90u, {a, g.ld32(obj + 8u)}) != 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t result = call(rdram, ctx, runtime, 0x1FDE98u,
                                 {b, g.ld32(g.ld32(obj + 4u)), g.ld32(obj + 8u)});
    ret(ctx, result);
}
