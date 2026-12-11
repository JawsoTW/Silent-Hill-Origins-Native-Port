// 0x2DDFC8 DestroySoundEmitter (e): unless 0x2DD148(e, 1) says it is still busy (then 0): its +0x20 hook, 0x2E0B40 on its pool +0x3C,
// 0x2DC200(e->+0x28) when flag bit 0 (+0x48), unlinks it (+0x40 next, +0x44 prev), 0x2DF5D8(e), and flag bit 1 puts it back on
// 0x708040 (0x2E07A8); returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2DDFC8, DestroySoundEmitter, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t e64 = reg64(ctx, 4);
    const uint32_t e = static_cast<uint32_t>(e64);
    setReg(ctx, 5, 1);
    jal(rdram, ctx, runtime, 0x2DD148u);
    if (reg64(ctx, 2) != 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t hook = g.ld32(e + 0x20);
    if (hook != 0)
    {
        setReg64(ctx, 4, e64);
        jal(rdram, ctx, runtime, hook);
    }
    const uint32_t pool = g.ld32(e + 0x3C);
    if (pool != 0)
        jal(rdram, ctx, runtime, 0x2E0B40u, {pool});
    if ((g.ld32(e + 0x48) & 1) != 0)
        jal(rdram, ctx, runtime, 0x2DC200u, {g.ld32(e + 0x28)});
    const uint32_t prev = g.ld32(e + 0x44);
    g.st32(prev, g.ld32(e + 0x40));
    g.st32(g.ld32(e + 0x40) + 4, g.ld32(e + 0x44));
    setReg64(ctx, 4, e64);
    setReg(ctx, 5, prev);
    jal(rdram, ctx, runtime, 0x2DF5D8u);
    setReg64(ctx, 5, e64);
    if ((g.ld32(e + 0x48) & 2) != 0)
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x708040u});
    ret(ctx, 1);
}
