// 0x2E12F0 AllocFromChunks (pool, n): tries 0x2E14B0(chunk, n, pool->+8) on each chunk of the ring at pool + 0xC until one gives memory;
// else gets a new chunk with 0x2E15D0(pool->+4) (0 gives 0), puts it at the front of the ring and allocates from it
#include "decomp_d.h"

PS2X_DECOMP(0x2E12F0, AllocFromChunks, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t n = reg64(ctx, 5);
    const uint32_t pool = arg(ctx, 0), head = pool + 0xC;
    for (uint32_t chunk = g.ld32(head); chunk != head; chunk = g.ld32(chunk))
    {
        setReg64(ctx, 5, n);
        setReg(ctx, 6, g.ld32(pool + 8));
        jal(rdram, ctx, runtime, 0x2E14B0u, {chunk});
        if (reg64(ctx, 2) != 0)
        {
            retVoid(ctx);
            return;
        }
    }
    const uint32_t chunk = jal(rdram, ctx, runtime, 0x2E15D0u, {g.ld32(pool + 4)});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t first = g.ld32(head);
    g.st32(chunk + 4, head);
    g.st32(chunk, first);
    g.st32(g.ld32(head) + 4, chunk);
    g.st32(head, chunk);
    setReg64(ctx, 5, n);
    setReg(ctx, 6, g.ld32(pool + 8));
    jal(rdram, ctx, runtime, 0x2E14B0u, {chunk});
    retVoid(ctx);
}
