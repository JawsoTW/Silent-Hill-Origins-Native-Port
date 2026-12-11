// 0x327CE0 AllocHandle(): takes an entry from the free list at 0x6885A4 (next at +0), clears it (+0xC, +0x18 64-bit,
// +0x28), counts 0x6885A0 up and gives it a new serial from 0x68859C: +8 = (serial * 2 & 0x3FE) | 1. Returns
// entry << 4 | +8, or 0x80008005 (sign-extended) if the list is empty.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x327CE0, AllocHandle, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t base = 0x688590u;
    const uint32_t e = g.ld32(base + 0x14);
    if (e == 0)
        return ret(ctx, 0x80008005u);
    const uint32_t count = g.ld32(base + 0x10) + 1;
    const uint32_t next = g.ld32(e);
    g.st32(e + 0x28, 0);
    g.st32(base + 0x10, count);
    g.st32(e + 0xC, 0);
    g.st32(base + 0x14, next);
    const uint32_t serial = g.ld32(base + 0xC) + 1;
    g.st64(e + 0x18, 0);
    g.st32(base + 0xC, serial);
    g.st32(e + 8, ((g.ld32(base + 0xC) << 1) & 0x3FEu) | 1u);
    ret(ctx, (e << 4) | g.ld32(e + 8));
}
