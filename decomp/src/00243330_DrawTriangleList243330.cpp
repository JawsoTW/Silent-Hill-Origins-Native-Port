// 0x243330 DrawTriangleList243330(handler, data, vertices, count): sends count / 3 triangles of three 64-byte
// vertices. The body is vertex_list::sendTriangles (vertex_list.h).
#include "vertex_list.h"

PS2X_DECOMP(0x243330, DrawTriangleList243330, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    // divu by the constant 3 (never 0; the game's divide-by-zero break is never taken)
    const uint32_t count = reg(ctx, 7);
    ctx->lo = sext(count / 3u);
    ctx->hi = sext(count % 3u);
    setReg(ctx, 7, count / 3u);
    setReg(ctx, 2, 3);
    setReg(ctx, 3, 0x5C0000u);
    vertex_list::sendTriangles(rdram, ctx, runtime, count / 3u, false);
}
