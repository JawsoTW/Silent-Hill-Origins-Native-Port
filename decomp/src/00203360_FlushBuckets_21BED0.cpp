// 0x203360 FlushBuckets_21BED0(mgr): only when mgr+0x11C reaches 100 (then reset to 0): 0x21BFD8(mgr+0x120), then
// every node of the 65 buckets at mgr+0x18 (last bucket first, each emptied, nodes linked by their first word) goes
// to 0x21BED0(mgr+0x120, node, bucket * 16), then 0x21BFD8(mgr+0x120) again.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x203360, FlushBuckets_21BED0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kBuckets = 0x18, kCounter = 0x11C, kSub = 0x120;
    const uint32_t mgr = arg(ctx, 0);
    if (static_cast<int32_t>(g.ld32(mgr + kCounter)) < 100)
        return ret(ctx, 1);
    const uint32_t sub = mgr + kSub;
    g.st32(mgr + kCounter, 0);
    setReg(ctx, 4, sub);
    call(rdram, ctx, runtime, 0x21BFD8u);
    for (int32_t b = 0x40; b >= 0; --b)
    {
        const uint32_t slot = mgr + kBuckets + static_cast<uint32_t>(b) * 4u;
        uint32_t node = g.ld32(slot);
        g.st32(slot, 0);
        while (node != 0)
        {
            const uint32_t next = g.ld32(node);
            setReg(ctx, 4, sub);
            setReg(ctx, 5, node);
            setReg(ctx, 6, static_cast<uint32_t>(b) << 4);
            call(rdram, ctx, runtime, 0x21BED0u);
            node = next;
            setReg(ctx, 5, node);
        }
        setReg(ctx, 6, static_cast<uint32_t>(b - 1));
    }
    setReg(ctx, 4, sub);
    call(rdram, ctx, runtime, 0x21BFD8u);
    retVoid(ctx);
}
