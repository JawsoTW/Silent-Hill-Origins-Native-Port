// 0x1E3B98 GetChunkPtrAndWord(base, i, out): for a non-null base (whole register): off = the word at base + 8 + i * 4;
// out[0] = base + off + 8, out[1] = the word at base + off (the offset read again). Returns that word; for a null base
// returns at once (v0 untouched).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E3B98, GetChunkPtrAndWord, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t base64 = reg64(ctx, 4);
    if (base64 == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t base = static_cast<uint32_t>(base64), out = arg(ctx, 2);
    const uint32_t slot = (arg(ctx, 1) << 2) + base;
    g.st32(out, base + g.ld32(slot + 8u) + 8u);
    const uint32_t word = g.ld32(base + g.ld32(slot + 8u));
    g.st32(out + 4u, word);
    ret(ctx, word);
}
