// 0x1CA9D8 CopyMatrix2C8(-, out, obj): copies the 64 bytes at obj+0x2C8's pointer to out, both possibly unaligned
// (ldl/ldr, sdl/sdr), 32 bytes read and then written at a time. v0 is the source pointer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CA9D8, CopyMatrix2C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 1);
    const uint32_t from = g.ld32(arg(ctx, 2) + 0x2C8u);
    uint64_t part[4] = {};
    for (uint32_t half = 0; half < 0x40u; half += 0x20u)
    {
        for (uint32_t i = 0; i < 4; ++i)
            part[i] = g.ldu64(from + half + 8u * i);
        for (uint32_t i = 0; i < 4; ++i)
            g.stu64(out + half + 8u * i, part[i]);
    }
    // the registers the copy went through (v1, a0, a2, a3), as the game leaves them
    setReg64(ctx, 3, part[0]);
    setReg64(ctx, 4, part[1]);
    setReg64(ctx, 6, part[2]);
    setReg64(ctx, 7, part[3]);
    ret(ctx, from);
}
