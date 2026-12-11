// 0x1AEDF0 DestroyList69BBE8_1AEDF0(self, flags): destructor of a list {+0 count, +4 head, +8 tail, +0xC vtable;
// nodes {+4 next, +8 prev}}: sets the vtable 0x69BBE8, unlinks and deletes every node from the head, then frees
// self when flags bit 0 is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AEDF0, DestroyList69BBE8_1AEDF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0);
    setReg64(ctx, 16, selfReg);
    setReg(ctx, 2, 0x69BBE8u);
    g.st32(self + 0xCu, 0x69BBE8u);
    setReg(ctx, 3, g.ld32(self + 4u));
    setReg64(ctx, 17, flags);
    for (uint32_t node = g.ld32(self + 4u); node != 0; node = g.ld32(self + 4u))
    {
        setReg(ctx, 4, node);
        const uint32_t prev = g.ld32(node + 8u);
        const uint32_t next = g.ld32(node + 4u);
        if (prev == 0)
            g.st32(self + 4u, next);
        else
            g.st32(prev + 4u, next);
        const uint32_t next2 = g.ld32(node + 4u);
        const uint32_t prev2 = g.ld32(node + 8u);
        if (next2 == 0)
            g.st32(self + 8u, prev2);
        else
            g.st32(next2 + 8u, prev2);
        setReg(ctx, 3, next2);
        setReg(ctx, 2, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(node)
        g.st32(self, g.ld32(self) - 1u);
        setReg(ctx, 2, g.ld32(self + 4u));
    }
    setReg(ctx, 2, static_cast<uint32_t>(flags & 1u));
    if (flags & 1u)
    {
        setReg64(ctx, 4, selfReg);
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(self)
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
