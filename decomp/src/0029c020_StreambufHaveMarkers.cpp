// 0x29C020 StreambufHaveMarkers(sb) (C++ library): have_markers(), 1 when the marker list (+0x30) isn't empty.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C020, StreambufHaveMarkers, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x30u) != 0 ? 1u : 0u);
}
