// 0x1DB878 Call255168With1DBF78(obj, kind, a, b): for a non-null obj (whole register), kind 0 or 1 and a or b set
// (whole registers): returns 0x255168(obj, 0x1DBF78 (a callback), &{kind, a, b}) with the record on the stack (0x20-byte
// frame, return address at +0x10). Returns 1 when a and b are both 0, 0 for kind >= 2, and kind < 2 (as 64 bits) for a
// negative kind; a null obj returns at once (v0 untouched).
// PS2RECOMP-QUIRK: kind < 0 is tested on the low 32 bits of kind, as PS2Recomp's bltz does; the real EE tests the
// whole 64-bit register (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DB878, Call255168With1DBF78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint64_t kind = reg64(ctx, 5), a = reg64(ctx, 6), b = reg64(ctx, 7);
    setReg64(ctx, 3, kind);
    if (reg64(ctx, 4) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t small = static_cast<int64_t>(kind) < 2 ? 1u : 0u;
    setReg(ctx, 2, small);
    if (static_cast<int32_t>(kind) < 0 || small == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 5, 0x1E0000u);
    if (a == 0 && b == 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(f.at(4), static_cast<uint32_t>(a));
    g.st32(f.at(8), static_cast<uint32_t>(b));
    g.st32(f.at(0), static_cast<uint32_t>(kind));
    setReg(ctx, 5, 0x1DBF78u);
    setReg(ctx, 6, f.at(0));
    call(rdram, ctx, runtime, 0x255168u);
    retVoid(ctx);
}
