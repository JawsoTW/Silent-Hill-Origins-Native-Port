// 0x1B3228 Destroy_1B3228(obj, flags): vtables 0x69C1B8 at +0x3C and 0x69C1D8 at +0x34. The owner part at +0x38
// releases the shared refs 0x6F8880 and 0x6F8918 when it holds them (ListHasItem / ReleaseRef) and its own refs
// +0x44, +0x4C, +0x54; those three are cleared (ClearRef) and destroyed (DeletingDtor_1FEFB0(ref, 2)) in reverse
// order. Then the base destructor Destroy_13C210(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B3228, Destroy_1B3228, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint64_t objReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0), owner = obj + 0x38u;
    g.st32(obj + 0x3Cu, 0x69C1B8u);
    g.st32(obj + 0x34u, 0x69C1D8u);
    for (uint32_t shared : {0x6F8880u, 0x6F8918u})
        if (call(rdram, ctx, runtime, 0x1FF338u, {owner, shared}) != 0)
            call(rdram, ctx, runtime, 0x1FEC30u, {owner, shared});
    const uint32_t refs[3] = {obj + 0x44u, obj + 0x4Cu, obj + 0x54u};
    for (uint32_t ref : refs)
        call(rdram, ctx, runtime, 0x1FEC30u, {owner, ref});
    for (uint32_t ref : refs)
        call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    for (int i = 2; i >= 0; --i)
        call(rdram, ctx, runtime, 0x1FEFB0u, {refs[i], 2u});
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
