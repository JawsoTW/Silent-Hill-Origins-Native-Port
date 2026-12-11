// 0x2EF588 CreateStreamEntry (name, n, key, data, kind): finds the stream 0x276040(table, key, 0) in the table 0x6862C8 (kind 0) or 0x6862F8
// (kind 1; other kinds give 0); then an entry from the hook at 0x7310E0(gp-0x6F54 heap, 0x30135) gets the name (31 chars, ends in
// 0), n words of data at +0x20 and +0x40 = 1, and becomes the stream's +0x14; returns the stream, or 0
#include "decomp_d.h"

PS2X_DECOMP(0x2EF588, CreateStreamEntry, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t name = reg64(ctx, 4), key = reg64(ctx, 6), data = reg64(ctx, 7);
    const uint32_t n = arg(ctx, 1);
    uint32_t table;
    if (reg64(ctx, 8) == 0)
        table = 0x6862C8u;
    else if (reg64(ctx, 8) == 1)
        table = 0x6862F8u;
    else
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 4, g.ld32(table));
    setReg64(ctx, 5, key);
    setReg(ctx, 6, 0);
    jal(rdram, ctx, runtime, 0x276040u);
    const uint64_t stream = reg64(ctx, 2);
    if (stream == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, g.ld32(0x7310E0u), {g.ld32(0x6BB070u - 0x6F54u), 0x30135u});
    const uint64_t entry64 = reg64(ctx, 2);
    if (entry64 == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t entry = static_cast<uint32_t>(entry64);
    setReg64(ctx, 4, entry64);
    setReg64(ctx, 5, name);
    setReg(ctx, 6, 0x20);
    jal(rdram, ctx, runtime, 0x312FA8u);
    g.st8(entry + 0x1F, 0);
    setReg(ctx, 4, entry + 0x20);
    setReg64(ctx, 5, data);
    setReg(ctx, 6, n << 2);
    jal(rdram, ctx, runtime, 0x1D7F70u);
    g.st32(static_cast<uint32_t>(stream) + 0x14, entry);
    g.st32(entry + 0x40, 1);
    setReg64(ctx, 2, stream);
    retVoid(ctx);
}
