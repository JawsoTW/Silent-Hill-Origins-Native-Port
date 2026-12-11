// 0x29BCB8 FilebufIsOpen(fb) (C++ library): is_open(), 1 when the file number (+0x38) is not negative.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BCB8, FilebufIsOpen, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, (~g.ld32(arg(ctx, 0) + 0x38u)) >> 31);
}
