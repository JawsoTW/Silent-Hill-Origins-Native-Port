// 0x27CAE0 DispatchByKind27CAE0(a, item, c, d) (RenderWare): first 0x2294C0(a, item, c, d), then by the item's kind
// (+0x18, jump table at 0x6ACC00): 1 -> 0x277170(a, item, c, d); 2 -> 0x277978(a, &copy, item, c, d) with a copy of
// the item's first 12 bytes and a 0 word; 3 -> 0x277978(a, item, item, c, d); 4 -> 0x2776B8(a, item, c, d);
// 5 -> 0x277978(a, &copy, item, c, d) with a 16-byte copy of what 0x254CF0(item's first word) returns. Returns a.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x27CAE0, DispatchByKind27CAE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    // the game's own frame holds what its prologue saved (the callees are handed a pointer into it)
    for (int i = 0; i < 4; ++i) // s3 at +0x30 up to s0 at +0x60, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x30u + 0x10u * i)), &ctx->r[19 - i], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t a = arg(ctx, 0), item = arg(ctx, 1), c = arg(ctx, 2), d = arg(ctx, 3);
    const auto unaligned64 = [&](uint32_t at) { // ldl/ldr: any alignment
        uint64_t v = 0;
        for (int i = 7; i >= 0; --i)
            v = (v << 8) | g.ld8(at + static_cast<uint32_t>(i));
        return v;
    };
    call(rdram, ctx, runtime, 0x2294C0u, {a, item, c, d});
    const uint32_t kind = g.ld32(item + 0x18u) - 1u;
    setReg(ctx, 3, kind);
    if (kind >= 5u)
        return ret(ctx, a);
    switch (kind + 1u)
    {
    case 1:
        call(rdram, ctx, runtime, 0x277170u, {a, item, c, d});
        break;
    case 2:
    {
        const uint32_t copy = frame.at(0);
        const uint64_t first = unaligned64(item);
        const uint32_t third = g.ld32(item + 8u);
        st<uint64_t>(rdram, copy, first);
        g.st32(copy + 8u, third);
        g.st32(copy + 0xCu, 0);
        setReg64(ctx, 2, first);
        setReg(ctx, 3, third);
        call(rdram, ctx, runtime, 0x277978u, {a, copy, item, c, d});
        break;
    }
    case 3:
        call(rdram, ctx, runtime, 0x277978u, {a, item, item, c, d});
        break;
    case 4:
        call(rdram, ctx, runtime, 0x2776B8u, {a, item, c, d});
        break;
    default:
    {
        const uint32_t src = call(rdram, ctx, runtime, 0x254CF0u, {g.ld32(item)});
        const uint32_t copy = frame.at(0x10);
        const uint64_t lowHalf = unaligned64(src), highHalf = unaligned64(src + 8u);
        st<uint64_t>(rdram, copy, lowHalf);
        st<uint64_t>(rdram, copy + 8u, highHalf);
        setReg64(ctx, 9, lowHalf); // t1 / t2 are the copy's halves
        setReg64(ctx, 10, highHalf);
        call(rdram, ctx, runtime, 0x277978u, {a, copy, item, c, d});
        break;
    }
    }
    return ret(ctx, a);
}
