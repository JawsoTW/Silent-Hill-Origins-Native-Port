// 0x2E1160 CreateBlockPool (owner, n, size, count, pool): a new pool header from 0x708108 (0x2E0600(it, 0x30800); 0 gives 0, flag +0 = 0) or
// the given one (flag 1); +8 = size, +4 = (owner + 0xC) * n + size + 0x1C (the chunk size), an empty chunk ring at +0xC, and it
// goes on the pool list at gp-0x6FB8 (+0x14 next, +0x18 prev); then count chunks are added with 0x2E1700 (a failure destroys
// the pool with 0x2E1268 and gives 0); returns the pool
#include "decomp_d.h"

PS2X_DECOMP(0x2E1160, CreateBlockPool, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t owner = reg64(ctx, 4), n = reg64(ctx, 5), size = reg64(ctx, 6), count = reg64(ctx, 7);
    uint64_t pool64 = reg64(ctx, 8);
    uint32_t own = 1;
    if (pool64 == 0)
    {
        jal(rdram, ctx, runtime, 0x2E0600u, {0x708108u, 0x30800u});
        pool64 = reg64(ctx, 2);
        if (pool64 == 0)
        {
            ret(ctx, 0);
            return;
        }
        own = 0;
    }
    const uint32_t pool = static_cast<uint32_t>(pool64), list = 0x6BB070u - 0x6FB8u;
    g.st32(pool, own);
    const uint32_t chunkSize = (static_cast<uint32_t>(owner) + 0xC) * static_cast<uint32_t>(n) + (static_cast<uint32_t>(size) + 0x1C);
    g.st32(pool + 0x10, pool + 0xC);
    g.st32(pool + 8, static_cast<uint32_t>(size));
    g.st32(pool + 0xC, pool + 0xC);
    g.st32(pool + 4, chunkSize);
    const uint32_t first = g.ld32(list);
    g.st32(pool + 0x18, list);
    g.st32(pool + 0x14, first);
    g.st32(g.ld32(list) + 4, pool + 0x14);
    g.st32(list, pool + 0x14);
    if (count != 0)
    {
        setReg(ctx, 5, static_cast<uint32_t>(size) + 0x1C);
        setReg(ctx, 6, list);
        setReg64(ctx, 7, count);
        for (uint32_t left = static_cast<uint32_t>(count) - 1;; --left)
        {
            setReg64(ctx, 4, pool64);
            jal(rdram, ctx, runtime, 0x2E1700u);
            if (reg64(ctx, 2) == 0)
            {
                setReg64(ctx, 4, pool64);
                jal(rdram, ctx, runtime, 0x2E1268u);
                ret(ctx, 0);
                return;
            }
            if (left == 0)
                break;
        }
    }
    setReg64(ctx, 2, pool64);
    retVoid(ctx);
}
