// 0x243B90 DrawIndexedList243B90(handler, data, vertices, indices, count): sends count / 2 index pairs (4 bytes apart), granted by 0x2423F8 LimitedTransferA.
// The body is vertex_list::sendIndexedList (vertex_list.h).
#include "vertex_list.h"

PS2X_DECOMP(0x243B90, DrawIndexedList243B90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    vertex_list::sendIndexedList(rdram, ctx, runtime, 0x2423F8u, reg(ctx, 8) >> 1, 4u);
}
