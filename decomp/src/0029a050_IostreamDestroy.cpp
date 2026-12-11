// 0x29A050 IostreamDestroy(object, flags) (C++ library): iostream's destructor: points the ios back at the
// iostream vtable 0x6AD858 (with flags 0, a base-class destruction, at a this-adjusted stack copy), then destroys
// the parts: the ostream part's ios (+8) at a stack copy of the ostream vtable 0x6AD878 and the ios at one of the
// istream vtable 0x6AD868 (written over the first, as the game does); with flags bit 1 also destroys the virtual ios
// base (vtable 0x6ADA40, its +0x20 array freed by 0x202350 when set), and with bit 0 frees the object (0x2022E0).
// Returns the last call's result, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29A050, IostreamDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: the vtable copies are at its +0 and +0x10
    constexpr uint32_t kIstream = 0x6AD868u, kOstream = 0x6AD878u, kIostream = 0x6AD858u;
    const uint32_t object = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t ios = g.ld32(object);
    const uint32_t copy0 = stackFrame.at(0), copy1 = stackFrame.at(0x10);
    g.st32(ios + 0x28u, kIostream);
    if (flags == 0)
    {
        const uint16_t delta = static_cast<uint16_t>(g.ld16(kIostream + 8u) + (object - (ios - 0x10u)));
        g.st64(copy1, g.ld64(kIostream));
        g.st64(copy1 + 8u, g.ld64(kIostream + 8u));
        g.st32(ios + 0x28u, copy1);
        g.st16(copy1 + 8u, delta);
    }
    // the ostream part
    const uint32_t iosOfOstream = g.ld32(object + 8u);
    g.st32(iosOfOstream + 0x28u, kOstream);
    const uint32_t ostreamDelta = g.ld16(kOstream + 8u) + (object - iosOfOstream + 0x10u);
    g.st64(copy0, g.ld64(kOstream));
    g.st64(copy0 + 8u, g.ld64(kOstream + 8u));
    g.st32(iosOfOstream + 0x28u, copy0);
    // the istream part, its copy in the same place
    g.st32(ios + 0x28u, kIstream);
    const uint16_t istreamDelta = static_cast<uint16_t>(g.ld16(kIstream + 8u) + (object - (ios - 8u)));
    g.st16(copy0 + 8u, static_cast<uint16_t>(ostreamDelta));
    g.st64(copy0 + 8u, g.ld64(kIstream + 8u));
    g.st64(copy0, g.ld64(kIstream));
    g.st16(copy0 + 8u, istreamDelta);
    g.st32(ios + 0x28u, copy0);
    // the registers the game leaves for the calls
    setReg(ctx, 5, kIstream);
    setReg(ctx, 6, ostreamDelta);
    setReg64(ctx, 7, g.ld64(kIstream));
    setReg(ctx, 8, flags & 2u);
    setReg(ctx, 9, 0x6B0000u);
    setReg(ctx, 10, ios);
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
