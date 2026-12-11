// 0x2579B0 OpenFreeListModule2579B0(instance, offset): a module open callback: keeps offset at 0x6B3FC0 and makes the
// module's free list (RwFreeListCreateAndPreallocateSpace 0x24C338(the size at 0x5C1228, the words at gp-0x7A2C,
// 0x10, gp-0x7A28, 0x7042E8, 0x40012)) into the module's word at 0x730FC8 + offset. Without one it returns 0; with
// it the open count at 0x6B3FC4 grows and instance (all of a0) is returned.
// 0x20-byte frame: ra +0, s0 +0x10. Reached only through a pointer; its funcs2 entry 0x2579A8 starts with two dead
// instructions of the function before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2579B0, OpenFreeListModule2579B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t instance = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    g.st32(0x6B3FC0u, reg(ctx, 5));
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x10u, s0[0]);
    g.st64(sp + 0x18u, s0[1]);
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 16, instance);
    setReg(ctx, 4, g.ld32(0x5C1228u));
    setReg(ctx, 5, g.ld32(gp - 0x7A2Cu));
    setReg(ctx, 6, 0x10);
    setReg(ctx, 7, g.ld32(gp - 0x7A28u));
    setReg(ctx, 8, 0x7042E8u);
    setReg(ctx, 9, 0x40012u);
    call(rdram, ctx, runtime, 0x24C338u);
    const uint32_t list = reg(ctx, 2);
    g.st32(g.ld32(0x6B3FC0u) + 0x730FC8u, list);
    if (list == 0)
        setReg(ctx, 2, 0);
    else
    {
        g.st32(0x6B3FC4u, g.ld32(0x6B3FC4u) + 1u);
        setReg64(ctx, 2, instance);
    }
    s0[0] = g.ld64(sp + 0x10u);
    s0[1] = g.ld64(sp + 0x18u);
    std::memcpy(&ctx->r[16], s0, sizeof s0);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
