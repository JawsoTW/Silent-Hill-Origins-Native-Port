// 0x297D70 IostreamSync(stream): -1 when there is no streambuf; else its virtual sync (vtable slot at +0x58: this
// delta at +0x58, function at +0x5C): 0 when that gives 0, else sets the fail bit (4) of the ios state (+0x1A) and
// returns -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x297D70, IostreamSync, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const uint32_t ios = g.ld32(stream);
    const uint32_t sb = g.ld32(ios);
    setReg(ctx, 2, ios);
    setReg(ctx, 5, sb);
    if (sb == 0)
        return ret(ctx, 0xFFFFFFFFu);
    const uint32_t vtable = g.ld32(sb + 0x50u);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58u));
    const uint32_t fn = g.ld32(vtable + 0x5Cu);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, fn);
    setReg(ctx, 4, sb + static_cast<uint32_t>(delta));
    call(rdram, ctx, runtime, fn);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    const uint32_t state = g.ld32(stream);
    const uint32_t bits = g.ld8(state + 0x1Au) | 4u;
    g.st8(state + 0x1Au, static_cast<uint8_t>(bits));
    setReg(ctx, 4, state);
    setReg(ctx, 3, bits);
    return ret(ctx, 0xFFFFFFFFu);
}
