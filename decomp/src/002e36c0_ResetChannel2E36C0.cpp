// 0x2E36C0 ResetChannel2E36C0 (obj): 0x2E3B40(obj, 1) and 0x2E3B40(obj, 2) when obj->+0xC has bit 4, then 0x2DF6C8(obj); bit 4: clears the
// queue at obj->+0x4C (+0 +0x10 +0x14 = 0, +4 = +8 = its own +4, 16-bit +0xC +0xE = 0); bit 8: the ring at obj->+0x50
// points at itself; then obj's own fields reset (+0x48 = 0, +0x40 = (signed byte at 0x5C0301 - 1) << 28, +0x46 = 8,
// +0x44 = 0, +0x54 = 0, two empty rings at +0x10 and +0x20, +0x18 +0x1C +0x28..+0x3C = 0). Returns obj + 0x10
#include "decomp_d.h"

PS2X_DECOMP(0x2E36C0, ResetChannel2E36C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if ((g.ld32(obj + 0xC) & 4u) != 0)
    {
        jal(rdram, ctx, runtime, 0x2E3B40u, {obj, 1u});
        jal(rdram, ctx, runtime, 0x2E3B40u, {obj, 2u});
    }
    jal(rdram, ctx, runtime, 0x2DF6C8u, {obj});
    if ((g.ld32(obj + 0xC) & 4u) != 0)
    {
        const uint32_t q = g.ld32(obj + 0x4C);
        g.st16(q + 0xE, 0);
        g.st32(q + 8, q + 4);
        g.st32(q + 4, q + 4);
        g.st32(q, 0);
        g.st32(q + 0x10, 0);
        g.st32(q + 0x14, 0);
        g.st16(q + 0xC, 0);
    }
    if ((g.ld32(obj + 0xC) & 8u) != 0)
    {
        const uint32_t r = g.ld32(obj + 0x50);
        g.st32(r + 4, r);
        g.st32(r, r);
    }
    g.st32(obj + 0x48, 0);
    g.st32(obj + 0x40, 0);
    g.st32(obj + 0x40, (static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(0x5C0301u)))) - 1u) << 28);
    g.st16(obj + 0x46, 8);
    g.st16(obj + 0x44, 0);
    g.st32(obj + 0x54, 0);
    g.st32(obj + 0x14, obj + 0x10);
    g.st32(obj + 0x24, obj + 0x20);
    g.st32(obj + 0x10, obj + 0x10);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x20, obj + 0x20);
    for (uint32_t o = 0x28; o <= 0x3C; o += 4)
        g.st32(obj + o, 0);
    ret(ctx, obj + 0x10);
}
