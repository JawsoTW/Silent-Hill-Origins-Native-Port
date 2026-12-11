// 0x242EE0 DrawVertexListB242EE0(handler, data, vertices, count): sends count / 2 vertices of 128 bytes, granted by 0x242460 LimitedTransferB.
// The body is vertex_list::sendVertexList (vertex_list.h).
#include "vertex_list.h"

PS2X_DECOMP(0x242EE0, DrawVertexListB242EE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    vertex_list::sendVertexList(rdram, ctx, runtime, 0x242460u, reg(ctx, 7) >> 1, 0x80u);
}
