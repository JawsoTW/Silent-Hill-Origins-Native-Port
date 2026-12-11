// 0x1FC260 IndexChunkNames(data): walks the chunks of data from the iterator 0x1FC6F0(&it, data) makes (chunks
// {+0 size, +4 type, +8 name}, ending at a 0 size). Every 0x80000000 chunk gets its name replaced by the interned
// one (0x1FCA90) and the previous such chunk's +0xC set to the distance to it; the last one's +0xC gets the
// distance to the end. Returns that last distance, or the end when there was no such chunk.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FC260, IndexChunkNames, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTagged = 0x80000000u;
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16); // s2
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t it = frame.at(0x0);
    call(rdram, ctx, runtime, 0x1FC6F0u, {it, arg(ctx, 0)});
    uint32_t prev = 0;
    while (g.ld32(ld32(rdram, it)) != 0)
    {
        const uint32_t chunk = ld32(rdram, it);
        const uint32_t type = g.ld32(chunk + 0x4u);
        if (type == kTagged)
        {
            if (prev != 0)
                g.st32(prev + 0xCu, chunk - prev);
            const uint32_t name = call(rdram, ctx, runtime, 0x1FCA90u, {chunk + 0x8u, chunk});
            g.st32(chunk + 0x8u, name); // (the game kept chunk from before the call)
            prev = ld32(rdram, it);
        }
        const uint32_t cur = ld32(rdram, it);
        st32(rdram, it, cur + g.ld32(cur));
    }
    const uint32_t end = ld32(rdram, it);
    if (prev != 0)
    {
        g.st32(prev + 0xCu, end - prev);
        ret(ctx, end - prev);
        return;
    }
    ret(ctx, end);
}
