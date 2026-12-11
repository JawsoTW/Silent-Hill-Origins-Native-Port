// 0x165C70 UpdateNode_165C70(tree, node, source, time f12): when ReturnTrue (0x203480)() says yes and the node is live
// (first word set, +0x30 clear): func_164728 (0x164728)(tree, node, value, time), value = source->+4, or without a
// source the one of Addr6F8948 (0x1D8030)()->+0xC. Then, for a node with +0x2C set, its hook +0x4C (if any) runs as
// hook(node, node->+0x5C) and func_164248 (0x164248)(tree, node) finishes it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x165C70, UpdateNode_165C70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t tree = reg64(ctx, 4), nodeWhole = reg64(ctx, 5), source = reg64(ctx, 6);
    const uint32_t node = static_cast<uint32_t>(nodeWhole);
    const float time = ctx->f[12];
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x203480u);
    if (reg64(ctx, 2) == 0)
        return retVoid(ctx);
    if (g.ld32(node) == 0)
        return ret(ctx, 0u);
    if (const uint32_t busy = g.ld32(node + 0x30); busy != 0)
        return ret(ctx, busy);
    uint32_t value;
    if (source != 0)
        value = g.ld32(static_cast<uint32_t>(source) + 4);
    else
        value = g.ld32(g.ld32(call(rdram, ctx, runtime, 0x1D8030u) + 0xC) + 4);
    ctx->f[12] = time;
    setReg64(ctx, 4, tree);
    setReg64(ctx, 5, nodeWhole);
    setReg(ctx, 6, value);
    call(rdram, ctx, runtime, 0x164728u);
    if (g.ld32(node + 0x2C) == 0)
        return ret(ctx, 0u);
    if (const uint32_t hook = g.ld32(node + 0x4C); hook != 0)
    {
        setReg64(ctx, 4, nodeWhole);
        setReg(ctx, 5, g.ld32(node + 0x5C));
        call(rdram, ctx, runtime, hook);
    }
    setReg64(ctx, 4, tree);
    setReg64(ctx, 5, nodeWhole);
    call(rdram, ctx, runtime, 0x164248u);
    retVoid(ctx);
}
