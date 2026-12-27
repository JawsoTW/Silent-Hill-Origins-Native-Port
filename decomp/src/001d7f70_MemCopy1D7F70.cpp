// 0x1D7F70 MemCopy1D7F70(dst, src, n): copies n bytes from src to dst. When dst, src and n are all multiples of 4 it
// copies words, 16 bytes at a time while it can, then one word at a time; otherwise byte by byte. Returns dst (whole
// register).
#include "ps2x_decomp.h"
#include "sho_c_9903.h" // port 9903: the plain-C version

PS2X_DECOMP(0x1D7F70, MemCopy1D7F70, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    if (shoPlainC9903On()) // port 9903: the plain-C version (native/sho_libc_9903.c); PS2X_9903_OFF=1: the code below
    {
        const ShoGuest sg{rdram, ctx, runtime};
        shoMemCopy9903(&sg, arg(ctx, 0), arg(ctx, 1), arg(ctx, 2));
        setReg64(ctx, 2, reg64(ctx, 4)); // (the whole register, as before)
        return retVoid(ctx);
    }
    const Guest g{rdram, ctx, runtime};
    const uint64_t dst64 = reg64(ctx, 4), n64 = reg64(ctx, 6);
    uint32_t dst = static_cast<uint32_t>(dst64), src = arg(ctx, 1);
    if ((dst & 3u) + (src & 3u) + (static_cast<uint32_t>(n64) & 3u) != 0)
    {
        if (n64 != 0)
        {
            uint32_t left = static_cast<uint32_t>(n64);
            do
            {
                g.st8(dst++, g.ld8(src++));
            } while (--left != 0);
        }
        setReg64(ctx, 2, dst64);
        retVoid(ctx);
        return;
    }
    int32_t words = static_cast<int32_t>(static_cast<uint32_t>(n64) >> 2);
    if (words >= 4)
    {
        do
        {
            for (uint32_t i = 0; i < 16; i += 4)
                g.st32(dst + i, g.ld32(src + i));
            words -= 4;
            src += 16;
            dst += 16;
        } while (words >= 4);
    }
    while (words > 0)
    {
        g.st32(dst, g.ld32(src));
        --words;
        src += 4;
        dst += 4;
    }
    setReg64(ctx, 2, dst64);
    retVoid(ctx);
}
