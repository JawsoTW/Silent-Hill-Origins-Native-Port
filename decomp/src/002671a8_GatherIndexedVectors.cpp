// 0x2671A8 GatherIndexedVectors(indices, mesh, out): indices = {halfword list, count}. For each index copies the
// 16-byte vector at mesh's vertex array (+0x18) + index * 16 to out, out advancing by 16. Leaves v0 / f0 as the
// game does (the last source address and word, or v0 = count when there is nothing to copy).
#include <cstring>
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2671A8, GatherIndexedVectors, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t count = g.ld32(arg(ctx, 0) + 4);
    const uint32_t vertices = g.ld32(arg(ctx, 1) + 0x18);
    uint32_t index = g.ld32(arg(ctx, 0)), out = arg(ctx, 2);
    if (static_cast<int32_t>(count) <= 0)
        return ret(ctx, count);
    uint32_t left = count, from = 0, word = 0;
    do
    {
        for (uint32_t k = 0; k < 4; ++k)
        {
            from = (static_cast<uint32_t>(g.ld16(index)) << 4) + vertices;
            word = g.ld32(from + k * 4);
            g.st32(out + k * 4, word);
        }
        index += 2;
        out += 0x10;
    } while (--left != 0);
    std::memcpy(&ctx->f[0], &word, 4);
    ret(ctx, from);
}
