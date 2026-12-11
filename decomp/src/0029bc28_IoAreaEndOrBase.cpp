// 0x29BC28 IoAreaEndOrBase(sb): with the backup flag (0x100) the backup pointers (+0x24 / +0x2C) are compared,
// else the main get pointers (+0xC / +8); when equal returns +0x14, else +0x24 (backup) or +4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BC28, IoAreaEndOrBase, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const uint32_t flags = g.ld32(sb);
    const bool backup = (flags & 0x100u) != 0;
    const uint32_t a = g.ld32(sb + (backup ? 0x24u : 0xCu));
    const uint32_t b = g.ld32(sb + (backup ? 0x2Cu : 8u));
    setReg(ctx, 3, flags);
    setReg(ctx, 5, a);
    if (a == b)
        return ret(ctx, g.ld32(sb + 0x14u));
    return ret(ctx, g.ld32(sb + (backup ? 0x24u : 4u)));
}
