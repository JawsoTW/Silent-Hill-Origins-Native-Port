// 0x227DF8 CopyImageKeepFlag(dst, src): copies src into dst with 0x227B58 when their formats (+0xC) match, else
// converts with 0x227C30. If that failed dst becomes NULL. Then sets bit 1 of dst's flags (+0) to src's bit 1 (quirk
// of the original: on failure this reads and writes address 0). Returns dst.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x227DF8, CopyImageKeepFlag, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    uint32_t dst = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    uint64_t ok;
    if (g.ld32(dst + 0xC) == g.ld32(src + 0xC))
    {
        call(rdram, ctx, runtime, 0x227B58u);
        ok = reg64(ctx, 2);
    }
    else
    {
        call(rdram, ctx, runtime, 0x227C30u, {dst, src});
        ok = reg64(ctx, 2);
    }
    if (ok == 0)
        dst = 0;
    const uint32_t flags = g.ld32(dst) & ~2u;
    g.st32(dst, flags);
    g.st32(dst, flags | (g.ld32(src) & 2u));
    ret(ctx, dst);
}
