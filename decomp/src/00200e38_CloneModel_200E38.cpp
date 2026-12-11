// 0x200E38 CloneModel(model, kind): a copy of the model's RenderWare object (+0x18) for the kind name. The names
// are compared through the function at 0x73108C + 0x24 (a strcmp: 0 = same). Kind 0x6A3630: a new clump-like holder
// (NewWorldSectorLists) gets a clone of the atomic (AtomicClone255558) on a new identity frame (NewImageObject,
// RwFrameSetIdentity, RpAtomicSetFrame), linked in (LinkNode40), the frame kept at +4. Kind 0x6A3640: a clump clone
// (RpClumpClone). Any other kind: 0. A copy without a frame (+4) gets a new identity frame. Returns the copy.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x200E38, CloneModel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t model = arg(ctx, 0), kind = arg(ctx, 1);
    constexpr uint32_t kStrings = 0x73108Cu;
    const Frame frame(ctx, 0x50);
    const auto newFrame = [&] {
        const uint32_t f = call(rdram, ctx, runtime, 0x226248u, {}); // NewImageObject
        call(rdram, ctx, runtime, 0x226810u, {f}); // RwFrameSetIdentity
        return f;
    };

    uint32_t copy = 0;
    if (call(rdram, ctx, runtime, g.ld32(kStrings + 0x24u), {0x6A3630u, kind}) == 0)
    {
        copy = call(rdram, ctx, runtime, 0x255728u, {}); // NewWorldSectorLists
        const uint32_t atomic = call(rdram, ctx, runtime, 0x255558u, {g.ld32(model + 0x18u)}); // AtomicClone255558
        const uint32_t f = newFrame();
        call(rdram, ctx, runtime, 0x255FC0u, {atomic, f}); // RpAtomicSetFrame
        call(rdram, ctx, runtime, 0x255888u, {copy, atomic}); // LinkNode40
        g.st32(copy + 4u, f);
    }
    else if (call(rdram, ctx, runtime, g.ld32(kStrings + 0x24u), {0x6A3640u, kind}) == 0)
    {
        copy = call(rdram, ctx, runtime, 0x255658u, {g.ld32(model + 0x18u)}); // RpClumpClone
    }
    if (copy != 0 && g.ld32(copy + 4u) == 0)
        g.st32(copy + 4u, newFrame());
    ret(ctx, copy);
}
