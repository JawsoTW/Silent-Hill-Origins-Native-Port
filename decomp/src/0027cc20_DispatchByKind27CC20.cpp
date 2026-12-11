// 0x27CC20 DispatchByKind27CC20(a, item, c, d) (RenderWare): by the item's kind (+0x18): 1 -> 0x277D58(a, item, c,
// d); 3 -> 0x278F88(a, item, item, c, d); 4 -> 0x2787D0(a, item, c, d); 5 -> 0x278F88(a, &copy, item, c, d) with
// a 16-byte copy of what 0x254CF0(item's first word) returns. Other kinds do nothing. Returns a.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x27CC20, DispatchByKind27CC20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (the last callee is handed a pointer into it)
    for (int i = 0; i < 4; ++i) // s3 at +0x20 up to s0 at +0x50, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x20u + 0x10u * i)), &ctx->r[19 - i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t a = arg(ctx, 0), item = arg(ctx, 1), c = arg(ctx, 2), d = arg(ctx, 3);
    const uint32_t kind = g.ld32(item + 0x18u);
    setReg(ctx, 2, 3);
    if (kind == 3)
        call(rdram, ctx, runtime, 0x278F88u, {a, item, item, c, d});
    else if (kind == 1)
        call(rdram, ctx, runtime, 0x277D58u, {a, item, c, d});
    else if (kind == 4)
        call(rdram, ctx, runtime, 0x2787D0u, {a, item, c, d});
    else if (kind == 5)
    {
        const uint32_t src = call(rdram, ctx, runtime, 0x254CF0u, {g.ld32(item)});
        const uint32_t copy = frame.at(0);
        const auto unaligned64 = [&](uint32_t at) { // ldl/ldr: any alignment
            uint64_t v = 0;
            for (int i = 7; i >= 0; --i)
                v = (v << 8) | g.ld8(at + static_cast<uint32_t>(i));
            return v;
        };
        const uint64_t lowHalf = unaligned64(src), highHalf = unaligned64(src + 8u);
        st<uint64_t>(rdram, copy, lowHalf);
        st<uint64_t>(rdram, copy + 8u, highHalf);
        setReg64(ctx, 3, lowHalf);
        setReg64(ctx, 9, highHalf); // t1 is the copy's second half
        call(rdram, ctx, runtime, 0x278F88u, {a, copy, item, c, d});
    }
    return ret(ctx, a);
}
