// 0x1FC9A8 InternString(text): the interning table of 128 buckets at 0x5BFF10 (hash as in FindInternedString:
// h = (h * 7 ^ c) ^ (h >> 29) over the signed bytes): a node {next, string} whose string equals text (0x31287C =
// strcmp) gives its string; otherwise a new 8-byte node (0x2023C0(8, 2)) holding text goes first in its bucket and
// text is returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FC9A8, InternString, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t text = arg(ctx, 0);
    constexpr uint32_t kBuckets = 0x5BFF10u;
    uint32_t hash = 0;
    for (uint32_t p = text; g.ld8(p) != 0; ++p)
        hash = ((hash * 7u) ^ static_cast<uint32_t>(static_cast<int8_t>(g.ld8(p)))) ^ (hash >> 29);
    const uint32_t bucket = kBuckets + (hash & 0x7Fu) * 4u;
    for (uint32_t node = g.ld32(bucket); node != 0; node = g.ld32(node))
    {
        if (call(rdram, ctx, runtime, 0x31287Cu, {text, g.ld32(node + 0x4u)}) == 0)
        {
            ret(ctx, g.ld32(node + 0x4u));
            return;
        }
    }
    const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {8u, 2u});
    g.st32(node + 0x4u, text);
    g.st32(node + 0x0u, g.ld32(bucket));
    g.st32(bucket, node);
    ret(ctx, text);
}
