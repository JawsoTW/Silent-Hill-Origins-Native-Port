// 0x14B548 DestroyListener_14B548(obj, flags): a destructor (in the vtables at 0x691D10 / 0x691D30; funcs2 starts it
// 2 words
// early at 0x14B540, a dead tail). Puts back its own vtables (+0x34, +0x3C), stops listening (ReleaseRef_1FEC30 on
// +0x38) for the refs 0x6BF898, 0x6BF8A0 and 0x6F8880, and for 0x6F8888 too while it is the current one *0x3384E8
// (then cleared); drops its key +0x50 (RemoveKey_1498A0) and goes on to the base destructor
// (SetVtablesAndCall_149750).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14B548, DestroyListener_14B548, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t listener = obj + 0x38;
    setReg(ctx, 2, 0x691D30u);
    setReg(ctx, 3, 0x691D10u);
    g.st32(obj + 0x34, 0x691D30u);
    g.st32(obj + 0x3C, 0x691D10u);
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6BF898u});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6BF8A0u});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6F8880u});
    if (g.ld32(0x3384E8u) == obj)
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6F8888u});
        g.st32(0x3384E8u, 0);
    }
    call(rdram, ctx, runtime, 0x1498A0u, {g.ld32(obj + 0x50)});
    call(rdram, ctx, runtime, 0x149750u, {obj, flags});
    retVoid(ctx);
}
