// 0x299DF0 IostreamDestroyToIstream(object, flags) (C++ library): an iostream-family destructor: points the ios (object +0) at
// its vtable 0x6AD848 (with flags 0, a base-class destruction, at a this-adjusted copy of its first 16 bytes on this
// function's own stack), then always at a this-adjusted stack copy of the base's vtable 0x6AD868, as the game does; with
// flags bit 1 also destroys the virtual ios base (vtable 0x6ADA40, its +0x20 array freed by 0x202350 when set), and
// with bit 0 frees the object (0x2022E0). Returns the last call's result, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x299DF0, IostreamDestroyToIstream, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: the vtable copies are at its +0 and +0x10
    constexpr uint32_t kVtable = 0x6AD848u, kBaseVtable = 0x6AD868u;
    const uint32_t object = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t ios = g.ld32(object);
    // a this-adjusted copy of a vtable's first 16 bytes
    auto adjustedCopy = [&](uint32_t vtable, uint32_t copy)
    {
        const uint64_t first = g.ld64(vtable), second = g.ld64(vtable + 8u);
        const uint16_t delta = static_cast<uint16_t>(g.ld16(vtable + 8u) + (object - (ios - 8u)));
        g.st64(copy, first);
        g.st64(copy + 8u, second);
        g.st16(copy + 8u, delta);
        g.st32(ios + 0x28u, copy);
        return second;
    };
    g.st32(ios + 0x28u, kVtable);
    if (flags == 0)
        adjustedCopy(kVtable, stackFrame.at(0x10));
    g.st32(ios + 0x28u, kBaseVtable);
    const uint64_t baseSecond = adjustedCopy(kBaseVtable, stackFrame.at(0));
    // the registers the game leaves for the calls
    setReg64(ctx, 5, g.ld64(kBaseVtable));
    setReg64(ctx, 6, baseSecond);
    setReg(ctx, 7, 0x6B0000u);
    setReg(ctx, 8, flags & 2u);
    setReg(ctx, 9, ios);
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
