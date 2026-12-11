// 0x307280 NewListHead (owner, &out, size, tag): 0x22EF58(0, 0x80), n = 0x22F778(size + 0x18, 0) (an allocation); *out = n and its fields
// +4 = 0, +0 = 0, +0xC = owner->+8, +8 = size, +0x10 = 0, +0x14 = tag (each through *out again); returns *out
#include "decomp_d.h"

PS2X_DECOMP(0x307280, NewListHead, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), out = arg(ctx, 1), size = arg(ctx, 2), tag = arg(ctx, 3);
    jal(rdram, ctx, runtime, 0x22EF58u, {0u, 0x80u});
    const uint32_t n = jal(rdram, ctx, runtime, 0x22F778u, {size + 0x18, 0u});
    g.st32(out, n);
    g.st32(n + 4, 0);
    g.st32(g.ld32(out), 0);
    const uint32_t head = g.ld32(out);
    g.st32(head + 0xC, g.ld32(owner + 8));
    g.st32(g.ld32(out) + 8, size);
    const uint32_t last = g.ld32(out);
    g.st32(last + 0x10, 0);
    g.st32(g.ld32(out) + 0x14, tag);
    ret(ctx, last);
}
