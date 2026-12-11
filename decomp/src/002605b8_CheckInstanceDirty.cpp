// 0x2605B8 CheckInstanceDirty(inst): sets the dirty bit 8 of inst +0x34 when the vertex count expected from the
// mesh (inst +0x2C -> +4, or (that - 2) * 3 when the header at inst +0xC has flag 2) differs from the one in the
// instance data (inst +0x30 -> +0 -> +0x24), or, when not already dirty, when the header's first word (also saved at
// inst +0x38) differs from the one at +0x2C of inst +0x30's first word. Always returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2605B8, CheckInstanceDirty, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inst = arg(ctx, 0);
    const uint32_t data = g.ld32(g.ld32(inst + 0x30)) + 0x18;
    const uint32_t header = g.ld32(inst + 0xC);
    uint32_t expected = g.ld32(g.ld32(inst + 0x2C) + 4);
    if ((g.ld32(header) & 2) != 0)
        expected = (expected - 2) * 3;
    if (expected != g.ld32(data + 0xC))
        g.st32(inst + 0x34, g.ld32(inst + 0x34) | 8);
    const uint32_t flags = g.ld32(inst + 0x34);
    setReg(ctx, 6, inst);
    setReg(ctx, 7, flags);
    if ((flags & 8) != 0)
    {
        setReg(ctx, 5, data);
        setReg(ctx, 4, header);
        setReg(ctx, 3, expected);
        return ret(ctx, 1);
    }
    const uint32_t h = g.ld32(inst + 0xC);
    const uint32_t list = g.ld32(inst + 0x30);
    const uint32_t first = g.ld32(h);
    const uint32_t other = g.ld32(list);
    g.st32(inst + 0x38, first);
    if (first != g.ld32(other + 0x2C))
        g.st32(inst + 0x34, flags | 8);
    setReg(ctx, 5, first);
    setReg(ctx, 4, other);
    setReg(ctx, 3, list);
    ret(ctx, 1);
}
