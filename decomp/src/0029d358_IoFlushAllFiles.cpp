// 0x29D358 IoFlushAllFiles() (libio _IO_flush_all style): for each file in the list at 0x682C10 (chain at +0x34)
// without flag 2, calls its vtable (+0x50) function at +0x54 (file, 0, 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29D358, IoFlushAllFiles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    uint32_t fp = g.ld32(0x682C10u);
    setReg(ctx, 2, 0x680000u);
    while (fp != 0)
    {
        const uint32_t bit = g.ld32(fp) & 2u;
        setReg(ctx, 2, bit);
        if (bit == 0)
        {
            const uint32_t vtable = g.ld32(fp + 0x50u);
            const uint32_t fn = g.ld32(vtable + 0x54u);
            setReg(ctx, 3, vtable);
            setReg(ctx, 2, fn);
            call(rdram, ctx, runtime, fn, {fp, 0, 0});
        }
        fp = g.ld32(fp + 0x34u);
    }
    ctx->pc = reg(ctx, 31);
}
