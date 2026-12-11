// 0x3242E0 SyncDCacheRange (addr, size): write back and invalidate (cache 0x18, DXWBIN) every 64-byte D-cache line from addr & ~0x3F to
// (addr + size - 1) & ~0x3F, the odd ones first then eight at a time; nothing for size <= 0. v0 is left as it was
#include "decomp_d.h"

PS2X_DECOMP(0x3242E0, SyncDCacheRange, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    // PS2RECOMP-QUIRK: PS2Recomp ignores the cache instructions (no data-cache model), so this only reads TagLo as the
    // game does and changes nothing; on the PS2 it writes back / invalidates the D-cache lines of the range.
    const uint32_t addr = arg(ctx, 0);
    const int32_t size = static_cast<int32_t>(arg(ctx, 1));
    uint32_t endLine = addr + size;
    setReg(ctx, 25, 0xFFFFFFC0u); // t9
    if (size <= 0)
    {
        setReg(ctx, 10, endLine); // t2
        retVoid(ctx);
        return;
    }
    uint32_t line = addr & ~0x3Fu;
    endLine = (endLine - 1) & ~0x3Fu;
    const uint32_t lines = ((endLine - line) >> 6) + 1;
    uint32_t single = lines & 7, blocks = lines >> 3;
    while (single != 0) // one line at a time
    {
        --single;
        line += 0x40;
    }
    while (blocks != 0) // eight lines at a time
    {
        --blocks;
        line += 0x200;
    }
    setReg(ctx, 8, line);       // t0
    setReg(ctx, 9, single);     // t1
    setReg(ctx, 10, blocks);    // t2
    setReg(ctx, 11, lines);     // t3
    retVoid(ctx);
}
