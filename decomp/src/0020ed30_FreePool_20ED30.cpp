// 0x20ED30 FreePool(cinfo, pool): libjpeg jmemmgr free_pool. A pool id of 2 or more is error 0xE (bad pool id).
// For the image pool (1) every virtual sample / block array (+0x50 / +0x54 lists, next at +0x2C) with an open
// backing store (+0x28) has it closed (+0x38(cinfo, &info +0x30)) and both lists are dropped. Then the pool's
// large blocks (+0x48 + pool * 4, jpeg_free_large 0x20F448) and small blocks (+0x40 + pool * 4, jpeg_free_small
// 0x20F408) are freed, each taking its size (used + left + 0x10 header) off the 64-bit total (+0x58). Returns what
// the game leaves in v0 (the last small block's size zero-extended, or the small list's slot).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20ED30, FreePool, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), pool = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const int saves[6][2] = {{16, 0x60}, {19, 0x30}, {17, 0x50}, {20, 0x20}, {21, 0x10}, {18, 0x40}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t memmgr = g.ld32(cinfo + 4u);
    if (pool >= 2u)
    {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0xEu); // JERR_BAD_POOL_ID
        g.st32(g.ld32(cinfo) + 0x18u, pool);
        const uint32_t e = g.ld32(cinfo);
        setReg(ctx, 3, e);
        setReg(ctx, 5, err);
        call(rdram, ctx, runtime, g.ld32(e), {cinfo});
    }
    if (pool == 1u)
    {
        for (uint32_t list : {0x50u, 0x54u})
        {
            for (uint32_t arr = g.ld32(memmgr + list); arr != 0; arr = g.ld32(arr + 0x2Cu))
            {
                if (g.ld32(arr + 0x28u) == 0)
                    continue;
                g.st32(arr + 0x28u, 0u);
                const uint32_t fn = g.ld32(arr + 0x38u);
                setReg(ctx, 2, fn);
                call(rdram, ctx, runtime, fn, {cinfo, arr + 0x30u}); // close_backing_store
            }
            g.st32(memmgr + list, 0u);
        }
    }

    uint64_t result = 0;
    const auto freeList = [&](uint32_t slot, uint32_t freer) {
        uint32_t block = g.ld32(slot);
        g.st32(slot, 0u);
        result = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(slot))); // addu: sign-extended
        while (block != 0)
        {
            const uint32_t next = g.ld32(block);
            const uint32_t space = g.ld32(block + 4u) + g.ld32(block + 8u) + 0x10u;
            call(rdram, ctx, runtime, freer, {cinfo, block, space});
            g.st64(memmgr + 0x58u, g.ld64(memmgr + 0x58u) - static_cast<uint64_t>(space));
            result = space;
            block = next;
        }
    };
    freeList(memmgr + 0x48u + pool * 4u, 0x20F448u); // jpeg_free_large
    freeList(memmgr + 0x40u + pool * 4u, 0x20F408u); // jpeg_free_small
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
