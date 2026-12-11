// 0x149C10 DestroyListener_149C10(obj, flags): a destructor (in the vtables at 0x691960 / 0x691980; funcs2 starts it
// 2 words
// early at 0x149C08, a dead tail). Puts back its own vtables (+0x3C, +0x34), stops listening (ReleaseRef_1FEC30 on
// +0x38) for the refs 0x6BF898 and 0x6BF8A0, drops its key +0x50 (RemoveKey_1498A0) and goes on to the base
// destructor (SetVtablesAndCall_149750).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x149C10, DestroyListener_149C10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t listener = obj + 0x38;
    setReg(ctx, 2, 0x691960u);
    setReg(ctx, 3, 0x691980u);
    g.st32(obj + 0x3C, 0x691960u);
    g.st32(obj + 0x34, 0x691980u);
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6BF898u});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6BF8A0u});
    call(rdram, ctx, runtime, 0x1498A0u, {g.ld32(obj + 0x50)});
    call(rdram, ctx, runtime, 0x149750u, {obj, flags});
    retVoid(ctx);
}
