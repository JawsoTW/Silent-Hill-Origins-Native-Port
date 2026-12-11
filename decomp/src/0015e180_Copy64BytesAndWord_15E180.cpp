// 0x15E180 Copy64BytesAndWord_15E180(unused, dst, src): copies 64 bytes from src to dst like Copy64Bytes_15E0F8, then
// dst->+0x34 = src->+0x40 (a float; f0 = it)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15E180, Copy64BytesAndWord_15E180, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 1), src = arg(ctx, 2);
    uint64_t words[4] = {};
    for (uint32_t half = 0; half < 0x40; half += 0x20)
    {
        for (uint32_t i = 0; i < 4; ++i)
            words[i] = g.ldu64(src + half + i * 8); // ldl / ldr
        for (uint32_t i = 0; i < 4; ++i)
            g.stu64(dst + half + i * 8, words[i]); // sdl / sdr
    }
    setReg64(ctx, 2, words[0]);
    setReg64(ctx, 3, words[1]);
    setReg64(ctx, 4, words[2]);
    setReg64(ctx, 7, words[3]);
    ctx->f[0] = g.ldf(src + 0x40);
    g.stf(dst + 0x34, ctx->f[0]);
    retVoid(ctx);
}
