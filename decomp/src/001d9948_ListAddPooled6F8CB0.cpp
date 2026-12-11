// 0x1D9948 ListAddPooled6F8CB0(item): adds the record {1, item, 0} to the circular list whose head is the word at
// 0x6F8CB0: the 0x18-byte node comes from the free list at 0x338298 (or 0x1DA4D8(0x18) makes a pool when it is
// empty), gets the record at +8 (copied from the stack, 0x50-byte frame: return address at +0x30, s0 at +0x40) and is
// linked in before the head (next +0, prev +4). Returns the old prev.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D9948, ListAddPooled6F8CB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x50);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x40), s0[0]);
    g.st64(f.at(0x48), s0[1]);
    g.st64(f.at(0x30), reg64(ctx, 31));
    const uint32_t list = g.ld32(0x6F8CB0u);
    const uint32_t head = g.ld32(0x338298u);
    g.st32(f.at(4), arg(ctx, 0));
    g.st32(f.at(0), 1);
    g.st32(f.at(0x20), list);
    g.st32(f.at(8), 0);
    uint32_t node;
    if (head == 0)
    {
        setReg(ctx, 2, 1);
        setReg(ctx, 3, 0);
        setReg(ctx, 5, list);
        setReg(ctx, 6, 0x338290u);
        call(rdram, ctx, runtime, 0x1DA4D8u, {0x18u});
        node = reg(ctx, 2);
    }
    else
    {
        node = head;
        g.st32(0x338298u, g.ld32(head));
    }
    if (node + 8u != 0)
    {
        const uint64_t rec = g.ldu64(f.at(0));
        const uint32_t last = g.ld32(f.at(8));
        g.stu64(node + 8u, rec);
        g.st32(node + 0x10u, last);
    }
    g.st32(node, g.ld32(f.at(0x20)));
    g.st32(node + 4u, g.ld32(g.ld32(f.at(0x20)) + 4u));
    const uint32_t prev = g.ld32(g.ld32(f.at(0x20)) + 4u);
    g.st32(prev, node);
    g.st32(g.ld32(f.at(0x20)) + 4u, node);
    g.st32(f.at(0x10), node);
    ret(ctx, prev);
}
