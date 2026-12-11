// 0x29C390 IosOperatorVoidPtr(ios) (C++ library): operator void*(), 0 when failbit or badbit is set (_state + 0x1A
// & 6), else -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C390, IosOperatorVoidPtr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t failed = g.ld8(arg(ctx, 0) + 0x1Au) & 6u;
    setReg(ctx, 3, failed);
    return ret(ctx, failed ? 0u : 0xFFFFFFFFu);
}
