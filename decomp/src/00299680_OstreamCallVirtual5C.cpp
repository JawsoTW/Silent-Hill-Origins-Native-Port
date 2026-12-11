// 0x299680 OstreamCallVirtual5C(os) (C++ library): sb = the streambuf of os's ios (os->ios->sb); calls sb's virtual
// function at +0x5C of its vtable (+0x50), this adjusted by the signed halfword delta at +0x58; if that returns
// nonzero, sets flag 4 (badbit) in the ios state byte (+0x1A). Returns os (the whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x299680, OstreamCallVirtual5C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t os = reg64(ctx, 4);
    const uint32_t sb = g.ld32(g.ld32(static_cast<uint32_t>(os)));
    const uint32_t vtable = g.ld32(sb + 0x50u);
    const int16_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58u));
    const uint32_t fn = g.ld32(vtable + 0x5Cu);
    setReg(ctx, 5, sb);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {sb + static_cast<uint32_t>(static_cast<int32_t>(delta))});
    if (reg64(ctx, 2) != 0)
    {
        const uint32_t ios = g.ld32(static_cast<uint32_t>(os));
        setReg(ctx, 3, ios);
        g.st8(ios + 0x1Au, g.ld8(ios + 0x1Au) | 4u);
    }
    setReg64(ctx, 2, os);
    ctx->pc = reg(ctx, 31);
}
