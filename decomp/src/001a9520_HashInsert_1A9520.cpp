// 0x1A9520 HashInsert_1A9520(table, node): bucket = table + 4 * 0x1A9570(table, u16 at (word at node)); node+0x18 =
// the bucket's head, head = node. Returns the bucket's address.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9520, HashInsert_1A9520, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), node = arg(ctx, 1);
    const uint32_t name = g.ld32(node);
    call(rdram, ctx, runtime, 0x1A9570u, {table, g.ld16(name)});
    const uint32_t bucket = (reg(ctx, 2) << 2) + table;
    const uint32_t head = g.ld32(bucket);
    g.st32(node + 0x18u, head);
    g.st32(bucket, node);
    ret(ctx, bucket);
}
