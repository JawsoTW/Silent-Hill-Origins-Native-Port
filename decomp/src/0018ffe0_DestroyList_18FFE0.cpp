// 0x18FFE0 DestroyList_18FFE0(list, flags): destructor of a linked list (+0 count, +4 head, +8 tail, vtable +0xC =
// 0x699500): unlinks and deletes every node from the head (node +4 next, +8 prev), counting down, then deletes
// the list itself when flags bit 0 is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18FFE0, DestroyList_18FFE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint64_t listReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t list = arg(ctx, 0);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    setReg64(ctx, 16, listReg);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 2, 0x699500u);
    g.st32(list + 0xCu, 0x699500u);
    setReg(ctx, 3, g.ld32(list + 4u));
    setReg64(ctx, 17, flagsReg);
    if (g.ld32(list + 4u) != 0)
    {
        uint32_t node = g.ld32(list + 4u);
        setReg(ctx, 4, node);
        for (;;)
        {
            if (node != 0)
            {
                const uint32_t prev = g.ld32(node + 8u);
                setReg(ctx, 3, prev);
                setReg(ctx, 2, g.ld32(node + 4u));
                g.st32(prev == 0 ? list + 4u : prev + 4u, g.ld32(node + 4u));
                const uint32_t next = g.ld32(node + 4u);
                setReg(ctx, 3, next);
                setReg(ctx, 2, g.ld32(node + 8u));
                g.st32(next == 0 ? list + 8u : next + 8u, g.ld32(node + 8u));
                call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(node)
                setReg(ctx, 2, g.ld32(list) - 1u);
                g.st32(list, g.ld32(list) - 1u);
            }
            setReg(ctx, 2, g.ld32(list + 4u));
            if (g.ld32(list + 4u) == 0)
                break;
            node = g.ld32(list + 4u);
            setReg(ctx, 4, node);
        }
    }
    setReg64(ctx, 2, flagsReg & 1u);
    if ((flagsReg & 1u) != 0)
    {
        setReg64(ctx, 4, listReg);
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(list)
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
