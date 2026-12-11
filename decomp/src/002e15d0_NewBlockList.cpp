// 0x2E15D0 NewBlockList (size): b = 0x2DC1D8(size, 0x30800); when it worked: b->end (+0xC) = b + size, b->first (+8) = b + 0x10,
// an empty first entry (+8 and +4 cleared) whose +0 = the end; returns b
#include "decomp_d.h"

PS2X_DECOMP(0x2E15D0, NewBlockList, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t size = arg(ctx, 0);
    const uint32_t b = jal(rdram, ctx, runtime, 0x2DC1D8u, {size, 0x30800u});
    const uint64_t b64 = reg64(ctx, 2);
    if (b64 != 0)
    {
        const uint32_t first = b + 0x10;
        g.st32(b + 0xC, b + size);
        g.st32(b + 8, first);
        g.st32(first + 8, 0);
        g.st32(g.ld32(b + 8) + 4, 0);
        const uint32_t entry = g.ld32(b + 8);
        g.st32(entry, g.ld32(b + 0xC));
    }
    setReg64(ctx, 2, b64);
    retVoid(ctx);
}
