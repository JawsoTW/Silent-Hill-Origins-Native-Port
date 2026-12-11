// 0x1A0208 SelectEntry98(obj, i): obj+0x80C = i, obj+0x810 = 0, memset(obj + 0x850, 0, 0x20); then from the
// 0x98-byte entry i (see 0x1A0808): obj+0x838 = its +0x28, obj+0x83C = its +0x24, obj+0x894 = 1. Returns the table
// pointer (read again for the second field).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A0208, SelectEntry98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x80Cu, arg(ctx, 1));
    g.st32(obj + 0x810u, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x850u, 0u, 0x20u});
    const uint32_t off = g.ld32(obj + 0x80Cu) * 0x98u;
    const uint32_t t = g.ld32(obj + 0x804u);
    g.st32(obj + 0x838u, g.ld32(off + g.ld32(t + 8u) + 0x28u));
    const uint32_t tab = g.ld32(t + 8u);
    const uint32_t w = g.ld32(off + tab + 0x24u);
    g.st32(obj + 0x894u, 1);
    g.st32(obj + 0x83Cu, w);
    ret(ctx, tab);
}
