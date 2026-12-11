// 0x1D9F88 ResetBlockRing6F8CB0(on, id): only for id 0xFFFF. When on: 0x1FEF98(0x6F8CA8), then takes a node from the
// free list at 0x338298 (or 0x1DA4D8(0x18) when it is empty) as the new empty ring head (word at 0x6F8CB0; next +0 and
// prev +4 point at itself). When off: puts every ring node and then the head back on the free list (next at +0),
// leaves the head pointing at itself, and 0x1FEFB0(0x6F8CA8, 2). 0x30-byte frame: return address at +0x10, s0 at
// +0x20.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D9F88, ResetBlockRing6F8CB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t on = reg64(ctx, 4), id = reg64(ctx, 5);
    Frame f(ctx, 0x30);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x20), s0[0]);
    g.st64(f.at(0x28), s0[1]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg(ctx, 2, 0xFFFFu);
    if (id != 0xFFFFu)
        return retVoid(ctx);
    const uint32_t freeList = 0x338298u, headAt = 0x6F8CB0u;
    if (on != 0)
    {
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6F8CA8u});
        setReg(ctx, 16, headAt);
        uint32_t node = g.ld32(freeList);
        if (node == 0)
        {
            call(rdram, ctx, runtime, 0x1DA4D8u, {0x18u});
            node = reg(ctx, 2);
        }
        else
        {
            g.st32(freeList, g.ld32(node));
            setReg(ctx, 3, 0x338290u);
        }
        g.st32(headAt, node);
        g.st32(node, node);
        const uint32_t head = g.ld32(headAt);
        g.st32(head + 4u, head);
        setReg(ctx, 2, head);
        setReg(ctx, 4, node);
    }
    else
    {
        uint32_t head = g.ld32(headAt);
        uint32_t node = g.ld32(head);
        if (node != head)
        {
            uint32_t cur;
            do
            {
                cur = node;
                const uint32_t top = g.ld32(freeList);
                node = g.ld32(node);
                g.st32(cur, top);
                g.st32(freeList, cur);
            } while (node != g.ld32(headAt));
        }
        head = g.ld32(headAt);
        g.st32(head, head);
        const uint32_t h2 = g.ld32(headAt);
        g.st32(h2 + 4u, h2);
        const uint32_t h3 = g.ld32(headAt);
        g.st32(h3, g.ld32(freeList));
        g.st32(freeList, h3);
        setReg(ctx, 3, h3);
        setReg(ctx, 7, headAt);
        setReg(ctx, 6, 0x338290u);
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6F8CA8u, 2u});
    }
    std::memcpy(&ctx->r[16], s0, 16);
    retVoid(ctx);
}
