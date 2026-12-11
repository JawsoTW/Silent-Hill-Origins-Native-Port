// 0x2260F0 Call225EF0WithParent(obj): 0x225EF0(obj, the +0xA0 of obj's parent (+4)), or 0x225EF0(obj, obj) when it
// has no parent; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2260F0, Call225EF0WithParent, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t parent = g.ld32(obj + 4u);
    setReg(ctx, 2, parent);
    call(rdram, ctx, runtime, 0x225EF0u, {obj, parent != 0 ? g.ld32(parent + 0xA0u) : obj});
    return ret(ctx, obj);
}
