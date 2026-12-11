// 0x29E8A8 FilebufSetbuf(fb, buf, len) (C++ library): releases fb's own buffer first when it has one (+0x24,
// 0x29C7B8 FilebufReleaseBuffer), then calls setbuf in fb's jump table (+0x50, entry +0x4C) with (fb, buf, len).
// Returns what that returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29E8A8, FilebufSetbuf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t fb = reg64(ctx, 4), buf = reg64(ctx, 5), len = reg64(ctx, 6);
    const uint32_t ownBuffer = g.ld32(static_cast<uint32_t>(fb) + 0x24u);
    setReg(ctx, 2, ownBuffer);
    if (ownBuffer != 0)
        call(rdram, ctx, runtime, 0x29C7B8u);
    const uint32_t table = g.ld32(static_cast<uint32_t>(fb) + 0x50u);
    const uint32_t setbuf = g.ld32(table + 0x4Cu);
    setReg(ctx, 3, table);
    setReg(ctx, 2, setbuf);
    setReg64(ctx, 4, fb);
    setReg64(ctx, 5, buf);
    setReg64(ctx, 6, len);
    call(rdram, ctx, runtime, setbuf);
    ctx->pc = reg(ctx, 31);
}
