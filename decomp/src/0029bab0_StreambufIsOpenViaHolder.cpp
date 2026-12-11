// 0x29BAB0 StreambufIsOpenViaHolder(holder) (C++ library): 1 when the holder's streambuf (+0) exists and isn't closed
// (its _flags don't have both _IO_NO_READS and _IO_NO_WRITES, 0xC), else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BAB0, StreambufIsOpenViaHolder, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = g.ld32(arg(ctx, 0));
    uint32_t open = 0;
    if (sb != 0)
    {
        const uint32_t bits = (g.ld32(sb) & 0xCu) ^ 0xCu;
        setReg(ctx, 2, bits);
        open = bits != 0 ? 1u : 0u;
    }
    setReg(ctx, 4, open);
    if (sb == 0)
        setReg(ctx, 2, 0);
    return ret(ctx, open);
}
