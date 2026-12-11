// 0x20A618 ResetCounters1B8(obj): obj+0x1A0, +0xD8, +0x90 = 0; with s = word obj+0x1B8 (read first, returned):
// s+0xA4, +0xC, +0x10, +0x18 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20A618, ResetCounters1B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t state = ld32(rdram, obj + 0x1B8u);
    st32(rdram, obj + 0x1A0u, 0);
    st32(rdram, obj + 0xD8u, 0);
    st32(rdram, obj + 0x90u, 0);
    st32(rdram, state + 0xA4u, 0);
    st32(rdram, state + 0xCu, 0);
    st32(rdram, state + 0x10u, 0);
    st32(rdram, state + 0x18u, 0);
    ret(ctx, state);
}
