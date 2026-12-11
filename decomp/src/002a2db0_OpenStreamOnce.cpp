// 0x2A2DB0 OpenStreamOnce (s, handle): only when s->+0x38 is negative (not open yet): s->+0x38 = handle, the flags +0 lose bits 2-3
// and gain 0x40, the 64-bit +0x40 = -1, then s's vtable (+0x50) +0x44 slot is called as (s, 0, 1, 3) (a seek); returns s
// unless that gave -1 and the error code (*0x312268()) is not 0x1D (then 0); 0 when already open
#include "decomp_d.h"

PS2X_DECOMP(0x2A2DB0, OpenStreamOnce, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(s64);
    if (static_cast<int32_t>(g.ld32(s + 0x38)) >= 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t flags = (g.ld32(s) & ~0xCu) | 0x40u;
    const uint32_t vtable = g.ld32(s + 0x50);
    g.st32(s + 0x38, arg(ctx, 1));
    const uint32_t seek = g.ld32(vtable + 0x44);
    g.st64(s + 0x40, ~0ull);
    g.st32(s, flags);
    setReg64(ctx, 4, s64);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 1);
    setReg(ctx, 7, 3);
    jal(rdram, ctx, runtime, seek);
    if (reg64(ctx, 2) != ~0ull)
    {
        setReg64(ctx, 2, s64);
        retVoid(ctx);
        return;
    }
    const uint32_t err = jal(rdram, ctx, runtime, 0x312268u);
    if (g.ld32(err) != 0x1D)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 2, s64);
    retVoid(ctx);
}
