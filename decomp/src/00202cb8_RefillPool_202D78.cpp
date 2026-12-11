// 0x202CB8 RefillPool_202D78(mgr, pool): takes a free 512-byte-per-8 block from mgr+0x18 (0x202D78(mgr, pool) first
// when there is none; 0 if still none), notes the pool in it (+4), cuts the block's memory (mgr+0 + index * 512)
// into the pool's count (+0xC) items of size (+8) pushed on the pool's free list (+4), links the block into the
// pool's blocks (+0) and adds count to the pool's free total (+0x18). Returns the block.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x202CB8, RefillPool_202D78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kMgrBase = 0x0, kMgrBlocks = 0xC, kMgrFree = 0x18;
    constexpr uint32_t kPoolBlocks = 0x0, kPoolFreeList = 0x4, kPoolItemSize = 0x8, kPoolCount = 0xC, kPoolFreeN = 0x18;
    const uint32_t mgr = arg(ctx, 0), pool = arg(ctx, 1);
    if (g.ld32(mgr + kMgrFree) == 0)
    {
        call(rdram, ctx, runtime, 0x202D78u);
        if (g.ld32(mgr + kMgrFree) == 0)
            return ret(ctx, 0);
    }
    const uint32_t block = g.ld32(mgr + kMgrFree);
    const uint32_t first = g.ld32(mgr + kMgrBlocks);
    g.st32(mgr + kMgrFree, g.ld32(block));
    const uint32_t offset = ((block - first) >> 3) << 9;
    g.st32(block + 4u, pool);
    uint32_t item = g.ld32(mgr + kMgrBase) + offset;
    int32_t n = static_cast<int32_t>(g.ld32(pool + kPoolCount));
    const uint32_t size = g.ld32(pool + kPoolItemSize);
    while (n > 0)
    {
        g.st32(item, g.ld32(pool + kPoolFreeList));
        --n;
        g.st32(pool + kPoolFreeList, item);
        item += size;
    }
    g.st32(block, g.ld32(pool + kPoolBlocks));
    g.st32(pool + kPoolBlocks, block);
    g.st32(pool + kPoolFreeN, g.ld32(pool + kPoolFreeN) + g.ld32(pool + kPoolCount));
    ret(ctx, block);
}
