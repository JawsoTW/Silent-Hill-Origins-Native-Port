// 0x15E0F8 Copy64Bytes_15E0F8(unused, dst, src): copies 64 bytes (a 4x4 matrix) from src to dst, any alignment, as
// two runs of four doublewords (each run read in full, then written)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15E0F8, Copy64Bytes_15E0F8, ps2x_decomp::Leaf)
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
    retVoid(ctx);
}
