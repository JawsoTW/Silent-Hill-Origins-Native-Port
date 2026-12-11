// 0x1AE4C8 DestroyList69B8C0_1AE4C8(self, flags): destructor of a list {+0 count, +4 head, +8 tail, +0xC vtable;
// nodes {+0 next, +4 prev}}: sets the vtable 0x69B8C0, unlinks every node from the head (the nodes themselves are
// not freed here), then frees self when flags bit 0 is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AE4C8, DestroyList69B8C0_1AE4C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t self = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(self + 0xCu, 0x69B8C0u);
    setReg(ctx, 3, g.ld32(self + 4u));
    for (uint32_t node = g.ld32(self + 4u); node != 0; node = g.ld32(self + 4u))
    {
        setReg(ctx, 3, node);
        const uint32_t prev = g.ld32(node + 4u);
        const uint32_t next = g.ld32(node);
        if (prev == 0)
            g.st32(self + 4u, next);
        else
            g.st32(prev, next);
        const uint32_t next2 = g.ld32(node);
        setReg(ctx, 6, next2);
        const uint32_t prev2 = g.ld32(node + 4u);
        if (next2 == 0)
            g.st32(self + 8u, prev2);
        else
            g.st32(next2 + 4u, prev2);
        g.st32(self, g.ld32(self) - 1u);
    }
    setReg(ctx, 2, static_cast<uint32_t>(flags & 1u));
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(self)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
