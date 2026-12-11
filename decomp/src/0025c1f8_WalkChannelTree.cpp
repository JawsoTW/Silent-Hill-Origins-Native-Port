// 0x25C1F8 WalkChannelTree(root): walks the node tree from root->+0x1C carrying 6 words of state (from root+0x50).
// A node with +0 >= 0 (a byte offset into the state) saves the state with its +0x14 at offset +0xC + its +0 in the
// saved copy, sets state[+0] = its +0x10, and goes down to +8 (coming back to +0xC later); a node with +0 < 0 gets
// the state at +0x48 and goes back up one level. Ends when it goes back up from the top. Returns root.
// The original keeps its two stacks (nodes, saved states) in a 0x720-byte frame on the guest stack; so does this, so
// even a tree deeper than they hold behaves the same.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25C1F8, WalkChannelTree, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t root = arg(ctx, 0);
    const Frame f(ctx, 0x720);
    const uint32_t sp = f.base, cur = sp + 0x100;
    auto copy24 = [&](uint32_t to, uint32_t from) // 24 bytes read, then written
    {
        uint8_t b[24];
        for (uint32_t i = 0; i < 24; ++i)
            b[i] = g.ld8(from + i);
        for (uint32_t i = 0; i < 24; ++i)
            g.st8(to + i, b[i]);
    };
    uint32_t node = g.ld32(root + 0x1C);
    copy24(cur, root + 0x50);
    int32_t depth = 0;
    uint32_t base = sp, saved = sp + 0x120, nodes = sp;
    do
    {
        if (static_cast<int32_t>(g.ld32(node)) >= 0)
        {
            const uint32_t back = g.ld32(node + 0xC);
            nodes += 4;
            saved += 0x18;
            base += 0x18;
            g.st32(nodes, back);
            ++depth;
            copy24(saved, cur);
            const uint32_t f14 = g.ld32(node + 0x14);
            g.st32(base + g.ld32(node) + 0x12C, f14);
            const uint32_t f10 = g.ld32(node + 0x10);
            g.st32(cur + g.ld32(node), f10);
            std::memcpy(&ctx->f[0], &f10, 4);
            node = g.ld32(node + 8);
        }
        else
        {
            copy24(node + 0x48, cur);
            base -= 0x18;
            node = g.ld32(nodes);
            --depth;
            copy24(cur, saved);
            nodes -= 4;
            saved -= 0x18;
        }
    } while (depth >= 0);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
