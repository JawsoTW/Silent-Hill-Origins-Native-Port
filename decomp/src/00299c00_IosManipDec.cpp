// 0x299C00 IosManipDec(ios) (C++ library): the ios manipulator dec: the 64-bit flags (+0x10) lose the
// basefield bits (0x70) and get 0x10; returns ios.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x299C00, IosManipDec, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint64_t flags = (g.ld64(ios + 0x10u) & ~static_cast<uint64_t>(0x70)) | 0x10u;
    setReg(ctx, 6, static_cast<uint32_t>(-0x71));
    setReg(ctx, 5, 0x10u);
    setReg64(ctx, 3, flags);
    setReg64(ctx, 2, reg64(ctx, 4));
    g.st64(ios + 0x10u, flags);
    return retVoid(ctx);
}
