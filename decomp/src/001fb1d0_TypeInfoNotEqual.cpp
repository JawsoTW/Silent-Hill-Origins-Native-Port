// 0x1FB1D0 TypeInfoNotEqual(a, b): type_info::operator!=: 1 - SameNamePtr(a, b) (0x1FABB0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FB1D0, TypeInfoNotEqual, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t same = call(rdram, ctx, runtime, 0x1FABB0u);
    ret(ctx, same ^ 1u);
}
