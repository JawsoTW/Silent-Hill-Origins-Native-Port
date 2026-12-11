// 0x2DF320 ReadHexByte (&p): reads up to two hex digits (0-9, A-F; any other character counts as 0) from the text at p, skipping '-'
// characters, and moves p past what it read; stops at the end of the text; returns the byte
#include "decomp_d.h"

PS2X_DECOMP(0x2DF320, ReadHexByte, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pp = arg(ctx, 0);
    uint32_t p = g.ld32(pp), value = 0, digits = 0;
    if (g.ld8(p) == 0)
    {
        ret(ctx, 0);
        return;
    }
    for (;;)
    {
        const uint8_t c = g.ld8(p);
        if (c != '-')
        {
            uint32_t d = 0;
            if (c >= '0' && c <= '9')
                d = c - '0';
            else if (c >= 'A' && c <= 'F')
                d = c - 'A' + 10;
            value = (value | (d << (((1u - digits) * 4) & 31))) & 0xFF;
            digits = (digits + 1) & 0xFF;
        }
        const uint32_t at = g.ld32(pp);
        g.st32(pp, at + 1);
        p = at + 1;
        if (g.ld8(at + 1) == 0 || digits >= 2)
            break;
    }
    ret(ctx, value);
}
