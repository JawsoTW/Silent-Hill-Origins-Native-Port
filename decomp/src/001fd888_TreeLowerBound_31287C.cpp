// 0x1FD888 TreeLowerBound_31287C(out, tree, key): walks the search tree (header = *tree, root = header+4; left
// +0xC, right +8, name +0x10) with strcmp(node name, *key): < 0 goes left, else the node is kept and the walk goes
// right. *out = the kept node, or *tree when none was kept or strcmp(*key, its name) < 0. Returns out.
// (0x80-byte frame: kept node at +0, header at +0x10, return address +0x20, s4..s0 at +0x30..+0x70.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FD888, TreeLowerBound_31287C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t out = reg64(ctx, 4);
    const uint32_t tree = arg(ctx, 1), key = arg(ctx, 2);
    Frame f(ctx, 0x80);
    const int saved[5] = {20, 19, 18, 17, 16};
    for (int k = 0; k < 5; ++k)
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[saved[k]], 16);
        g.st64(f.at(0x30u + 0x10u * k), q[0]);
        g.st64(f.at(0x38u + 0x10u * k), q[1]);
    }
    g.st64(f.at(0x20), reg64(ctx, 31));
    uint32_t kept = g.ld32(tree);
    uint32_t n = g.ld32(kept + 4u);
    while (n != 0)
    {
        setReg(ctx, 4, g.ld32(n + 0x10u));
        setReg(ctx, 5, g.ld32(key));
        call(rdram, ctx, runtime, 0x31287Cu);
        if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
            n = g.ld32(n + 0xCu);
        else
        {
            kept = n;
            n = g.ld32(kept + 8u);
        }
    }
    const uint32_t head = g.ld32(tree);
    g.st32(f.at(0), kept);
    g.st32(f.at(0x10), head);
    uint32_t r = head;
    if (kept != head)
    {
        setReg(ctx, 4, g.ld32(key));
        setReg(ctx, 5, g.ld32(kept + 0x10u));
        call(rdram, ctx, runtime, 0x31287Cu);
        r = static_cast<int64_t>(reg64(ctx, 2)) >= 0 ? g.ld32(f.at(0)) : g.ld32(tree);
    }
    g.st32(static_cast<uint32_t>(out), r);
    setReg(ctx, 2, r);
    setReg64(ctx, 2, out);
    retVoid(ctx);
}
