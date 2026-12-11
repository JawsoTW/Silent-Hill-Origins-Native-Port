// 0x29E808 IoSeekoff(fp, offset, dir, mode) (C++ library, libio _IO_seekoff): if the stream has a save area
// (+0x24), first drops it (0x29C7B8), and a relative seek (dir 1) made while reading from the backup area (flags
// +0 & 0x100) is moved back by what is left there (+8 - +4). Then returns the virtual seekoff (jump table +0x50,
// slot +0x44) with (fp, offset, dir, mode).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29E808, IoSeekoff, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t fpReg = reg64(ctx, 4), dir = reg64(ctx, 6), mode = reg64(ctx, 7);
    const uint32_t fp = static_cast<uint32_t>(fpReg);
    uint64_t offset = reg64(ctx, 5);
    if (g.ld32(fp + 0x24u) != 0)
    {
        if (dir == 1 && (g.ld32(fp) & 0x100u) != 0)
        {
            const int32_t left = static_cast<int32_t>(g.ld32(fp + 8u) - g.ld32(fp + 4u));
            setReg(ctx, 2, static_cast<uint32_t>(left));
            offset -= static_cast<uint64_t>(static_cast<int64_t>(left));
        }
        setReg64(ctx, 4, fpReg);
        call(rdram, ctx, runtime, 0x29C7B8u);
    }
    const uint32_t jumpTable = g.ld32(fp + 0x50u);
    setReg(ctx, 3, jumpTable);
    setReg64(ctx, 4, fpReg);
    setReg64(ctx, 5, offset);
    setReg64(ctx, 6, dir);
    setReg64(ctx, 7, mode);
    call(rdram, ctx, runtime, g.ld32(jumpTable + 0x44u));
    ctx->pc = reg(ctx, 31);
}
