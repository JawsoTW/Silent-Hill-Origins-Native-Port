// 0x243108 DrawVertexStrip243108(handler, data, vertices, count): sends count - 1 vertices 0x40 bytes apart (each reuses the second half of the one before), granted by 0x2423F8 LimitedTransferA.
// The body is vertex_list::sendVertexList (vertex_list.h).
#include "vertex_list.h"

PS2X_DECOMP(0x243108, DrawVertexStrip243108, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    vertex_list::sendVertexList(rdram, ctx, runtime, 0x2423F8u, reg(ctx, 7) - 1u, 0x40u);
}
