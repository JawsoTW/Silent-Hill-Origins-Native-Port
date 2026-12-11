// 0x1F1768 Sweep_1F1768(mgr): walks mgr's two lists of live nodes (+0x271C, linked by +0; +0x2720 likewise); each
// node that 0x1F23D0(mgr, node) (first list) or 0x1F2420(mgr, node) (second list) says is finished (0) is unlinked
// from its owner's own list (owner +0x18: its +0x271C; owner +0x1C: its +0x2720) and pushed on that owner's free
// list (+0x808 for the first kind, +0 for the second).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F1768, Sweep_1F1768, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mgr = arg(ctx, 0);
    auto sweep = [&](uint32_t headAt, uint32_t check, uint32_t ownerAt, uint32_t freeAt)
    {
        uint32_t next = g.ld32(mgr + headAt);
        while (next != 0)
        {
            const uint32_t node = next;
            next = g.ld32(node);
            if (call(rdram, ctx, runtime, check, {mgr, node}) != 0)
                continue;
            const uint32_t owner = g.ld32(node + ownerAt);
            uint32_t p = g.ld32(owner + headAt);
            setReg(ctx, 2, p);
            if (p == node)
                g.st32(owner + headAt, g.ld32(node));
            else
            {
                while (g.ld32(p) != node)
                    p = g.ld32(p);
                g.st32(p, g.ld32(node));
                setReg(ctx, 4, g.ld32(node));
            }
            const uint32_t own = g.ld32(node + ownerAt);
            const uint32_t freeHead = g.ld32(own + freeAt);
            setReg(ctx, 2, freeHead);
            setReg(ctx, 3, own);
            g.st32(node, freeHead);
            g.st32(own + freeAt, node);
        }
    };
    sweep(0x271Cu, 0x1F23D0u, 0x18u, 0x808u);
    sweep(0x2720u, 0x1F2420u, 0x1Cu, 0u);
    retVoid(ctx);
}
