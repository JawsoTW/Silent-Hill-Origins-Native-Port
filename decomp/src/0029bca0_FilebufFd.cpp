// 0x29BCA0 FilebufFd(fb) (C++ library): fd(), the file number (+0x38), or -1 when it is negative (closed).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BCA0, FilebufFd, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fileno = g.ld32(arg(ctx, 0) + 0x38u);
    const uint32_t open = (~fileno) >> 31;
    setReg(ctx, 4, static_cast<uint32_t>(-1));
    setReg(ctx, 3, open);
    return ret(ctx, open ? fileno : static_cast<uint32_t>(-1));
}
