// 0x25B8A0 SyncObjectsToFrame(world): walks the circular list headed at world +0x38 (item at link +8). For each
// item with flag 4 (+2) whose stamp (+0x60) differs from the engine's frame counter (halfword at engine globals +8):
// if 0x224F70(the current camera (engine globals +0), 0x254CF0(item)) is non-zero, calls the item's handler +0x48
// (item); then stamps it. v0 is left as the game leaves it.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25B8A0, SyncObjectsToFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60);
    const uint32_t head = arg(ctx, 0) + 0x38;
    const uint32_t frame = rw_engine::kGlobals + 8;
    for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link))
    {
        const uint32_t item = g.ld32(link + 8);
        const uint32_t flag = g.ld8(item + 2) & 4;
        setReg(ctx, 2, flag);
        if (flag == 0)
            continue;
        const uint32_t stamp = g.ld16(item + 0x60), now = g.ld16(frame);
        setReg(ctx, 3, stamp);
        setReg(ctx, 2, now);
        if (stamp == now)
            continue;
        const uint32_t box = call(rdram, ctx, runtime, 0x254CF0u, {item});
        call(rdram, ctx, runtime, 0x224F70u, {g.ld32(rw_engine::kGlobals), box});
        if (reg64(ctx, 2) != 0)
        {
            const uint32_t fn = g.ld32(item + 0x48);
            setReg(ctx, 2, fn);
            call(rdram, ctx, runtime, fn, {item});
        }
        const uint32_t now2 = g.ld16(frame);
        setReg(ctx, 2, now2);
        g.st16(item + 0x60, static_cast<uint16_t>(now2));
    }
    ctx->pc = reg(ctx, 31);
}
