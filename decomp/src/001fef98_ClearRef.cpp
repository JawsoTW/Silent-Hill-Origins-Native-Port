// 0x1FEF98 ClearRef(ref): zeroes an 8-byte reference (a word at +0 and two halfwords at +4 / +6); returns ref.
// 478 call sites. (Name is a guess from its shape.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FEF98, ClearRef, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ref = arg(ctx, 0);
    g.st32(ref + 0, 0);
    g.st16(ref + 4, 0);
    g.st16(ref + 6, 0);
    ret(ctx, ref);
}
