// 0x1AF0B0 NotifyChildren_1AF0B0(self, arg): when self is active (+0x20), goes through its child list (+0x34; nodes
// {+0 child, +4 next}) and calls each active child's (+0x24) virtual function at slot +0x18 of the vtable at
// child+0x258 with arg.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AF0B0, NotifyChildren_1AF0B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t self = arg(ctx, 0);
    const uint64_t argReg = reg64(ctx, 5);
    setReg(ctx, 2, g.ld32(self + 0x20u));
    setReg64(ctx, 17, argReg);
    if (g.ld32(self + 0x20u) != 0)
    {
        for (uint32_t node = g.ld32(self + 0x34u); node != 0; node = g.ld32(node + 4u))
        {
            setReg(ctx, 16, node);
            const uint32_t child = g.ld32(node);
            setReg(ctx, 6, child);
            setReg(ctx, 2, g.ld32(child + 0x24u));
            setReg64(ctx, 5, argReg);
            if (g.ld32(child + 0x24u) == 0)
                continue;
            const uint32_t vtable = g.ld32(child + 0x258u);
            setReg(ctx, 2, vtable);
            const int32_t adjust = static_cast<int16_t>(g.ld16(vtable + 0x18u));
            const uint32_t fn = g.ld32(vtable + 0x1Cu);
            setReg(ctx, 3, fn);
            setReg(ctx, 4, child + static_cast<uint32_t>(adjust));
            call(rdram, ctx, runtime, fn, {}); // child->virtual +0x18(arg)
        }
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
