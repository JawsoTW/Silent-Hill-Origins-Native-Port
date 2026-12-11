// 0x224BD8 DestroyByKindFull(obj): kind (+0x14) 1: 0x2242D0(obj) and 0x2239E8(obj); else 0x224A00(obj) and
// 0x2244A8(obj); then 0x222D28(obj + 0x10C, obj + 0x124, 8); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x224BD8, DestroyByKindFull, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t kind = g.ld32(obj + 0x14u);
    setReg(ctx, 3, 1);
    setReg(ctx, 2, kind);
    if (kind == 1)
    {
        call(rdram, ctx, runtime, 0x2242D0u);
        call(rdram, ctx, runtime, 0x2239E8u, {obj});
    }
    else
    {
        call(rdram, ctx, runtime, 0x224A00u, {obj});
        call(rdram, ctx, runtime, 0x2244A8u, {obj});
    }
    call(rdram, ctx, runtime, 0x222D28u, {obj + 0x10Cu, obj + 0x124u, 8});
    return ret(ctx, obj);
}
