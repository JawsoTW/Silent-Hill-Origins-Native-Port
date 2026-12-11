// 0x2E13C0 FreeToChunks (pool, p): finds the chunk of the ring at pool + 0xC whose range [chunk, chunk + pool->+4) holds p, gives p back
// (0x2E1578(chunk, p)); when that leaves the chunk empty (0x2E1498) it is unlinked and freed (0x2E1630), unless it was the
// last one, which is kept
#include "decomp_d.h"

PS2X_DECOMP(0x2E13C0, FreeToChunks, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), head = pool + 0xC;
    const uint64_t p = reg64(ctx, 5);
    uint32_t chunk = g.ld32(head);
    if (chunk == head)
    {
        retVoid(ctx);
        return;
    }
    for (; chunk != head; chunk = g.ld32(chunk))
    {
        if (!(sext(chunk) < p) || !(p < sext(chunk + g.ld32(pool + 4))))
            continue;
        jal(rdram, ctx, runtime, 0x2E1578u, {chunk});
        jal(rdram, ctx, runtime, 0x2E1498u, {chunk});
        if (reg64(ctx, 2) == 0)
        {
            retVoid(ctx);
            return;
        }
        g.st32(g.ld32(chunk + 4), g.ld32(chunk));
        g.st32(g.ld32(chunk) + 4, g.ld32(chunk + 4));
        const uint32_t first = g.ld32(head);
        if (first != head)
        {
            jal(rdram, ctx, runtime, 0x2E1630u, {chunk});
            retVoid(ctx);
            return;
        }
        // it was the only chunk: keep it on the ring
        g.st32(chunk + 4, first);
        g.st32(chunk, first);
        g.st32(g.ld32(head) + 4, chunk);
        g.st32(head, chunk);
        ret(ctx, first);
        return;
    }
    ret(ctx, sext(head) < p ? 1u : 0u);
}
