// 0x140110 Construct_140110(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// +0x44, +0x48 = 0, vtables +0x3C = 0x690A18 and +0x34 = 0x690A38; then func_13FCC0 (0x13FCC0)(obj), +0x50 = 1;
// returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x140110, Construct_140110, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    // port 5531: +0x44 / +0x48 are cleared BEFORE func_13FCC0, as the game does (0x140134 / 0x14013C): 0x13FCC0 sets
    // them, and clearing them after it lost what it made (a destroyed object's links were then freed twice: the
    // EntryUnlinkAndFree hang after Continue, found by find_partner_25d308 12-03)
    g.st32(o + 0x44, 0);
    g.st32(o + 0x48, 0);
    g.st32(o + 0x3C, 0x690A18u);
    g.st32(o + 0x34, 0x690A38u);
    call(rdram, ctx, runtime, 0x13FCC0u, {o});
    g.st32(o + 0x50, 1);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
