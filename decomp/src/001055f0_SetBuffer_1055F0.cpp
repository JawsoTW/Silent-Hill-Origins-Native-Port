// 0x1055F0 SetBuffer_1055F0(obj, n, x): the header at obj->+0x10 gets +0 = n, +4 = x and +8 = a new buffer of
// n * 0x80 bytes (func_202490 (0x202490)(n << 7, 2)); obj->+0x14 = that buffer; returns the header
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1055F0, SetBuffer_1055F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), n = arg(ctx, 1);
    g.st32(g.ld32(obj + 0x10), n);
    g.st32(g.ld32(obj + 0x10) + 4, arg(ctx, 2));
    const uint32_t head = g.ld32(obj + 0x10);
    const uint32_t buf = call(rdram, ctx, runtime, 0x202490u, {n << 7, 2});
    g.st32(head + 8, buf);
    g.st32(obj + 0x14, g.ld32(g.ld32(obj + 0x10) + 8));
    ret(ctx, g.ld32(obj + 0x10));
}
