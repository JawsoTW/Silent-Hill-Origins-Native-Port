// 0x1DF7E0 CopySlot33E6C8(dst, src): copies the 0x14-byte slot at offset (word at 0x33E6C8, read again before each
// part) from src to dst: the word at +0, the 8 bytes at +4 (any alignment), the word at +0xC, the float at +0x10
// (f0 = it). Returns dst (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DF7E0, CopySlot33E6C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    uint32_t offset = g.ld32(0x33E6C8u);
    g.st32(dst + offset, g.ld32(src + offset));
    offset = g.ld32(0x33E6C8u);
    const uint64_t mid = g.ldu64(src + offset + 4u);
    const uint32_t word = g.ld32(src + offset + 0xCu);
    g.stu64(dst + offset + 4u, mid);
    g.st32(dst + offset + 0xCu, word);
    offset = g.ld32(0x33E6C8u);
    const uint32_t fbits = g.ld32(src + offset + 0x10u);
    g.st32(dst + offset + 0x10u, fbits);
    ctx->f[0] = asFloat(fbits);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
