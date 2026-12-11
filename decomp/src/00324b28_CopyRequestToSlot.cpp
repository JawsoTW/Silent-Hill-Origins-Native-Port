// 0x324B28 CopyRequestToSlot (req): slot = req->+0x34, q = slot->+0x40: appends slot to q's list (first q->+0xC, last q->+0x10, link +0x3C), copies
// the request fields into the slot (+0x20 = +0x14, +0x1C, +0x24 = +0x20, +0xC = +0x24, +0x28, +0x2C, +0x30, +0x34 = +0x10), then
// when q->+0 >= 0 and q->+4 is 0, goes on in 0x3220C0(q->+0, slot, q) (a tail call)
#include "decomp_d.h"

PS2X_DECOMP(0x324B28, CopyRequestToSlot, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t req = arg(ctx, 0);
    const uint32_t slot = g.ld32(req + 0x34);
    const uint32_t q = g.ld32(slot + 0x40);
    const uint32_t first = g.ld32(q + 0xC);
    if (first != 0)
        g.st32(g.ld32(q + 0x10) + 0x3C, slot);
    else
        g.st32(q + 0xC, slot);
    g.st32(q + 0x10, slot);
    const uint32_t a = g.ld32(req + 0x14), b = g.ld32(req + 0x1C);
    g.st32(slot + 0x20, a);
    g.st32(slot + 0x1C, b);
    g.st32(slot + 0x24, g.ld32(req + 0x20));
    g.st32(slot + 0xC, g.ld32(req + 0x24));
    g.st32(slot + 0x28, g.ld32(req + 0x28));
    g.st32(slot + 0x2C, g.ld32(req + 0x2C));
    uint32_t v0 = g.ld32(req + 0x30);
    g.st32(slot + 0x30, v0);
    g.st32(slot + 0x34, g.ld32(req + 0x10));
    const uint32_t id = g.ld32(q);
    setReg(ctx, 5, slot);
    setReg(ctx, 6, q);
    setReg(ctx, 4, id);
    if (static_cast<int32_t>(id) >= 0)
    {
        v0 = g.ld32(q + 4);
        if (v0 == 0)
        {
            setReg(ctx, 2, v0);
            tailJump(ctx, 0x3220C0u);
            return;
        }
    }
    ret(ctx, v0);
}
