// 0x29D2F0 IoFlushAllLineBuffered() (libio _IO_flush_all_linebuffered): for each file in the list at 0x682C10 (chain
// at +0x34) whose flags (64-bit at +0) have 0x200 (line buffered) without 0x8 (no writes), calls its overflow (vtable
// +0x50, function at +0x14) with (file, -1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29D2F0, IoFlushAllLineBuffered, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    uint32_t fp = g.ld32(0x682C10u);
    setReg(ctx, 2, 0x680000u);
    while (fp != 0)
    {
        const uint32_t bits = static_cast<uint32_t>(g.ld64(fp)) & 0x208u;
        setReg(ctx, 2, bits);
        if (bits == 0x200u)
        {
            const uint32_t vtable = g.ld32(fp + 0x50u);
            const uint32_t fn = g.ld32(vtable + 0x14u);
            setReg(ctx, 3, vtable);
            setReg(ctx, 2, fn);
            call(rdram, ctx, runtime, fn, {fp, 0xFFFFFFFFu});
        }
        fp = g.ld32(fp + 0x34u);
    }
    ctx->pc = reg(ctx, 31);
}
