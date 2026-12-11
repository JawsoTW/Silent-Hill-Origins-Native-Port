// 0x24FCB8 CopyHierarchyExtension(dst, src): copies src's extension (plugin offset *0x6B41A0) first word to dst.
// When src's extension has a hierarchy (+4) that isn't marked shared (flags bit 0), dst gets a new one:
// 0x250250(hierarchy->count (+4), 0, 0, flags, hierarchy->+0x20->+0x20), whose 16-byte node entries (+0x10)
// take the source's first three words with the fourth cleared; the copy points back at dst (+0x14). Returns dst.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24FCB8, CopyHierarchyExtension24FCB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t dst = arg(ctx, 0);
    const uint32_t offset = g.ld32(0x6B41A0u);
    const uint32_t from = arg(ctx, 1) + offset, to = dst + offset;
    g.st32(to, g.ld32(from));
    const uint32_t hierarchy = g.ld32(from + 4u);
    if (hierarchy == 0)
        return ret(ctx, dst);
    const uint32_t flags = g.ld32(hierarchy);
    if (flags & 1u)
        return ret(ctx, dst);
    const uint32_t copy = call(rdram, ctx, runtime, 0x250250u,
                               {g.ld32(hierarchy + 4u), 0, 0, flags, g.ld32(g.ld32(hierarchy + 0x20u) + 0x20u)});
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(copy + 4u)); ++i) {
        const uint32_t at = static_cast<uint32_t>(i) << 4;
        g.st32(at + g.ld32(copy + 0x10u) + 0xCu, 0);
        g.st32(at + g.ld32(copy + 0x10u) + 8u, g.ld32(at + g.ld32(hierarchy + 0x10u) + 8u));
        g.st32(at + g.ld32(copy + 0x10u) + 4u, g.ld32(at + g.ld32(hierarchy + 0x10u) + 4u));
        const uint32_t word = g.ld32(at + g.ld32(hierarchy + 0x10u));
        g.st32(at + g.ld32(copy + 0x10u), word);
    }
    g.st32(to + 4u, copy);
    g.st32(copy + 0x14u, dst);
    return ret(ctx, dst);
}
