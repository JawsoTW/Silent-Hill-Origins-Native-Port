// 0x165898 CopyMatrix_165898(dst, src): copies the 64-byte matrix at [src +4] +0x10 to dst, 8 bytes at a time
// (the last four words are left in v1 / a1 / a2 / a3, v0 = [src +4]). Nothing calls it directly and no table
// holds its address; funcs2 starts it 4 words early (dead tails).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x165898, CopyMatrix_165898, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0);
    const uint32_t from = g.ld32(arg(ctx, 1) + 4u) + 0x10u;
    setReg(ctx, 2, from - 0x10u);
    for (uint32_t half = 0; half < 0x40u; half += 0x20u)
    {
        uint64_t words[4];
        for (uint32_t k = 0; k < 4u; ++k)
            words[k] = g.ldu64(from + half + 8u * k);
        for (uint32_t k = 0; k < 4u; ++k)
            g.stu64(dst + half + 8u * k, words[k]);
        setReg64(ctx, 3, words[0]);
        setReg64(ctx, 5, words[1]);
        setReg64(ctx, 6, words[2]);
        setReg64(ctx, 7, words[3]);
    }
    retVoid(ctx);
}
