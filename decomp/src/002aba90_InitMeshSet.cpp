// 0x2ABA90 InitMeshSet (set, n, m): clears its fields, then allocates (with the hook at 0x7310D0, flags 0x30900) n 12-byte entries at
// +0x10 (count +0xE, all cleared) and m words at +0x18 (count +0x16; none when m is 0); +0x20 = 0xFFFF; returns set
#include "decomp_d.h"

PS2X_DECOMP(0x2ABA90, InitMeshSet, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t set64 = reg64(ctx, 4);
    const uint32_t set = static_cast<uint32_t>(set64);
    const uint32_t n = arg(ctx, 1) & 0xFFFF, m = arg(ctx, 2) & 0xFFFF;
    const uint32_t alloc = 0x730FC8u + 0x108;
    g.st32(set + 4, 0);
    const uint32_t allocFn = g.ld32(alloc);
    g.st32(set + 0x24, 0);
    g.st32(set + 8, 0);
    g.st32(set + 0x2C, 0);
    g.st16(set + 0xE, static_cast<uint16_t>(n));
    g.st16(set + 0x20, 0xFFFF);
    setReg(ctx, 7, 0xFFFF);
    const uint32_t entries = jal(rdram, ctx, runtime, allocFn, {n * 12, 0x30900u});
    g.st32(set + 0x10, entries);
    g.st16(set + 0xC, 0);
    g.st32(set + 0x1C, 0);
    if (n != 0)
    {
        for (uint32_t i = 0; i < n; ++i)
        {
            const uint32_t e = i * 12 + entries;
            g.st32(e, 0);
            g.st32(e + 4, 0);
            g.st32(e + 8, 0);
        }
        setReg(ctx, 6, entries);
    }
    g.st16(set + 0x16, static_cast<uint16_t>(m));
    g.st16(set + 0x14, 0);
    g.st32(set + 0x28, 0);
    if (m != 0)
        g.st32(set + 0x18, jal(rdram, ctx, runtime, g.ld32(alloc), {m << 2, 0x30900u}));
    else
        g.st32(set + 0x18, 0);
    setReg64(ctx, 2, set64);
    retVoid(ctx);
}
