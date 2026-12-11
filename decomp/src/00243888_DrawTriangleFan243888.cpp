// 0x243888 DrawTriangleFan243888(handler, data, vertices, count): sends count - 2 triangles (none under 3) of a fan:
// vertex 0 with vertices i + 1 and i + 2 (64 bytes each). The body is vertex_list::sendTriangles (vertex_list.h).
#include "vertex_list.h"

PS2X_DECOMP(0x243888, DrawTriangleFan243888, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t count = reg64(ctx, 7);
    const uint32_t triangles = count < 3 ? 0u : static_cast<uint32_t>(count) - 2u;
    setReg(ctx, 3, static_cast<uint32_t>(count) - 2u);
    setReg64(ctx, 7, count < 3);
    setReg(ctx, 2, 0x5C0000u);
    vertex_list::sendTriangles(rdram, ctx, runtime, triangles, true);
}
