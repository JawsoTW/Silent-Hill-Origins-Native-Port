// 0x29E448 ScanfCharset(tab, fmt): newlib's __sccl: fills the 256-byte table tab for a scanf %[...] set starting at fmt
// (after the '['): 1 for the characters in the set (^ = the ones not in it). Returns the address after the closing ']'
// (or of the 0 that ends the format).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29E448, ScanfCharset, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tab = arg(ctx, 0);
    uint32_t fmt = arg(ctx, 1);
    uint32_t c = g.ld8(fmt++), v = 0;
    if (c == '^')
    {
        v = 1;
        c = g.ld8(fmt++);
    }
    for (int n = 255; n >= 0; --n)
        g.st8(tab + n, static_cast<uint8_t>(v));
    if (c == 0)
        return ret(ctx, fmt - 1);
    v = 1 - v;
    g.st8(tab + c, static_cast<uint8_t>(v));
    for (;;)
    {
        const uint32_t n = g.ld8(fmt++);
        if (n == 0)
            return ret(ctx, fmt - 1);
        if (n == ']')
            return ret(ctx, fmt);
        if (n == '-')
        {
            const uint32_t end = g.ld8(fmt);
            if (end != ']' && !(static_cast<int32_t>(end) < static_cast<int32_t>(c)))
            {
                ++fmt;
                do
                    g.st8(tab + ++c, static_cast<uint8_t>(v));
                while (static_cast<int32_t>(c) < static_cast<int32_t>(end));
                continue; // the character after a range is read without being set first
            }
            c = '-';
        }
        else
            c = n;
        g.st8(tab + c, static_cast<uint8_t>(v));
    }
}
