// 0x1EE910 DrawBillboardTree(node): walks a binary tree of billboard nodes. For each node whose object (+0) has
// something to draw (its word +8 is set), 0x1EE0F0(node) draws it; then the child at +0x14 and the one at +0x10 are
// walked the same way (recursively). 0x20-byte frame: ra at +0, s0 at +0x10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EE910, DrawBillboardTree, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t node64 = reg64(ctx, 4);
    const uint32_t node = static_cast<uint32_t>(node64);
    Frame f(ctx, 0x20);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x10), s0[0]);
    g.st64(f.at(0x18), s0[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    setReg64(ctx, 16, node64);
    if (node != 0)
    {
        const uint32_t obj = g.ld32(node);
        setReg(ctx, 2, obj);
        const uint32_t draws = g.ld32(obj + 8u);
        setReg(ctx, 3, draws);
        if (draws != 0)
            call(rdram, ctx, runtime, 0x1EE0F0u);
        const uint32_t right = g.ld32(node + 0x14u);
        setReg(ctx, 4, right);
        if (right != 0)
            call(rdram, ctx, runtime, 0x1EE910u);
        const uint32_t left = g.ld32(node + 0x10u);
        setReg(ctx, 4, left);
        if (left != 0)
        {
            std::memcpy(&ctx->r[16], s0, 16); // the original restores s0 before this last call
            call(rdram, ctx, runtime, 0x1EE910u);
        }
    }
    std::memcpy(&ctx->r[16], s0, 16);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
