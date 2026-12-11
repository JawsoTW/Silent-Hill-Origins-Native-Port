// 0x29AC50 OstreamDestroy(object, flags) (C++ library): the ostream destructor: points the ios (object +0) back at the ostream vtable
// 0x6AD878 (with flags 0, a base-class destruction, at a this-adjusted copy of its first 16 bytes on this function's
// own stack, as the game does); with flags bit 1 also destroys the virtual ios base (vtable 0x6ADA40, its +0x20
// array freed by 0x202350 when set), and with bit 0 frees the object (0x2022E0). Returns the last call's result,
// else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29AC50, OstreamDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: the vtable copy is at its +0
    constexpr uint32_t kVtable = 0x6AD878u;
    const uint32_t object = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t ios = g.ld32(object);
    setReg(ctx, 6, ios);
    g.st32(ios + 0x28u, kVtable);
    if (flags == 0)
    {
        const uint32_t copy = stackFrame.at(0);
        const uint64_t first = g.ld64(kVtable), second = g.ld64(kVtable + 8u);
        const uint16_t delta = static_cast<uint16_t>(g.ld16(kVtable + 8u) + (object - (ios - 8u)));
        g.st64(copy, first);
        g.st64(copy + 8u, second);
        g.st16(copy + 8u, delta);
        g.st32(ios + 0x28u, copy);
    }
    if (flags & 2u)
    {
        g.st32(ios + 0x28u, 0x6ADA40u);
        const uint32_t words = g.ld32(ios + 0x20u);
        if (words != 0)
            call(rdram, ctx, runtime, 0x202350u, {words});
    }
    if ((flags & 1u) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x2022E0u, {object});
    ctx->pc = reg(ctx, 31);
}
