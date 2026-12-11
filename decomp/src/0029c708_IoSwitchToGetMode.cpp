// 0x29C708 IoSwitchToGetMode(fp) (C++ library, libio _IO_switch_to_get_mode): flushes pending output first (write
// pointer +0x14 above write base +0x10: virtual overflow(fp, EOF), jump table +0x50 slot +0x14; EOF returns -1).
// Then the get area starts again at the write pointer: eback (+0xC) = the save area's base (+0x28) when reading
// from the backup area (flags +0 & 0x100), else the buffer base (+0x1C) with read end (+8) raised to the write
// pointer if below it; gptr (+4), write base, write end (+0x18) and write pointer all become the write pointer and
// _IO_CURRENTLY_PUTTING (0x800) is cleared. Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C708, IoSwitchToGetMode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t fpReg = reg64(ctx, 4);
    const uint32_t fp = static_cast<uint32_t>(fpReg);
    if (g.ld32(fp + 0x10u) < g.ld32(fp + 0x14u))
    {
        const uint32_t jumpTable = g.ld32(fp + 0x50u);
        setReg64(ctx, 4, fpReg);
        setReg64(ctx, 5, ~0ull);
        call(rdram, ctx, runtime, g.ld32(jumpTable + 0x14u));
        if (reg64(ctx, 2) == ~0ull)
            return ret(ctx, 0xFFFFFFFFu);
    }
    const uint32_t writePtr = g.ld32(fp + 0x14u);
    const uint32_t flags = g.ld32(fp);
    if (flags & 0x100u)
        g.st32(fp + 0xCu, g.ld32(fp + 0x28u));
    else
    {
        const uint32_t base = g.ld32(fp + 0x1Cu);
        const bool raise = g.ld32(fp + 8u) < writePtr;
        g.st32(fp + 0xCu, base);
        if (raise)
            g.st32(fp + 8u, writePtr);
        setReg(ctx, 3, base);
    }
    g.st32(fp + 0x10u, writePtr);
    g.st32(fp + 4u, writePtr);
    g.st32(fp, flags & ~0x800u);
    g.st32(fp + 0x18u, writePtr);
    g.st32(fp + 0x14u, writePtr);
    setReg(ctx, 4, writePtr);
    setReg(ctx, 5, flags);
    return ret(ctx, 0);
}
