// 0x243DD8 DrawIndexedStrip243DD8(handler, data, vertices, indices, count): sends count - 1 overlapping index pairs (a strip, 2 bytes apart), granted by 0x2423F8 LimitedTransferA.
// The body is vertex_list::sendIndexedList (vertex_list.h).
#include "vertex_list.h"

PS2X_DECOMP(0x243DD8, DrawIndexedStrip243DD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    vertex_list::sendIndexedList(rdram, ctx, runtime, 0x2423F8u, reg(ctx, 8) - 1u, 2u);
}
