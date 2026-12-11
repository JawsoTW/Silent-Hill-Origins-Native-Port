// 0x304E28 NewTable304E28 (owner, n): a 0x14-byte header and n * 0x24 bytes of entries from StackAllocTop (0x303370); the header
// gets +0xC = entries, +4 = n, +0x10 = owner, +0 = +8 = 0 and is returned. 0 when either allocation fails (the
// header's +0xC is still written)
#include "decomp_d.h"

PS2X_DECOMP(0x304E28, NewTable304E28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), n = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x303370u, {0x14u});
    const uint64_t hdr = reg64(ctx, 2);
    if (hdr == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t h = static_cast<uint32_t>(hdr);
    const uint32_t ents = jal(rdram, ctx, runtime, 0x303370u, {n * 0x24u});
    const bool ok = reg64(ctx, 2) != 0;
    g.st32(h + 0xC, ents);
    if (!ok)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(h + 4, n);
    g.st32(h + 0x10, owner);
    g.st32(h, 0);
    g.st32(h + 8, 0);
    setReg64(ctx, 2, hdr);
    retVoid(ctx);
}
