// 0x1FCA90 FindInternedString(text): hashes text (h = (h * 7 ^ c) ^ (h >> 29) over its signed bytes) into one of
// the 128 buckets at 0x5BFF10 and walks the bucket's chain {+0 next, +4 string}, comparing with the compare
// function at 0x7310B0 (strcmp). Returns the stored string that equals text, or the empty string 0x6A32B8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FCA90, FindInternedString, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t text = arg(ctx, 0);
    constexpr uint32_t kBuckets = 0x5BFF10u, kCompareFn = 0x7310B0u, kEmpty = 0x6A32B8u;
    uint32_t hash = 0;
    for (uint32_t p = text; g.ld8(p) != 0; ++p)
        hash = ((hash * 7u) ^ static_cast<uint32_t>(static_cast<int8_t>(g.ld8(p)))) ^ (hash >> 29);
    for (uint32_t node = g.ld32(kBuckets + (hash & 0x7Fu) * 4u); node != 0; node = g.ld32(node))
    {
        if (call(rdram, ctx, runtime, g.ld32(kCompareFn), {text, g.ld32(node + 0x4u)}) == 0)
        {
            ret(ctx, g.ld32(node + 0x4u));
            return;
        }
    }
    ret(ctx, kEmpty);
}
