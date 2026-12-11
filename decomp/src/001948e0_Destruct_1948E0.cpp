// 0x1948E0 Destruct_1948E0(obj, flags): sets the vtables obj+0x38 = 0x699A60 and +4 = 0x699A40, releases and
// destroys the refs obj+0x90 / +0x98 / +0xA0 / +0xA8, the sixteen refs obj+0xB0 ... +0x128 and obj+0x130 (ReleaseRef
// (0x1FEC30)(obj, ref), func_1FEB08 (0x1FEB08)(ref)), then runs the ref destructors (DeletingDtor_1FEFB0 (0x1FEFB0)):
// obj+0x130 with 2, the array from +0x128 down to +0xB0 with 0, +0xA8 / +0xA0 / +0x98 / +0x90 with 2. Ends with
// func_1FC470 (0x1FC470)(obj+8, 0) and Dtor_6A35D0 (0x1FF188)(obj, flags). v0 = its result.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1948E0, Destruct_1948E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    const auto releaseRef = [&](uint32_t ref) {
        call(rdram, ctx, runtime, 0x1FEC30u, {obj, ref});
        call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    };
    g.st32(obj + 0x38, 0x699A60u);
    g.st32(obj + 4, 0x699A40u);
    for (const uint32_t off : {0x90u, 0x98u, 0xA0u, 0xA8u})
        releaseRef(obj + off);
    for (uint32_t k = 0; k < 16; ++k)
        releaseRef(obj + 0xB0 + k * 8);
    releaseRef(obj + 0x130);
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x130, 2});
    const uint32_t first = obj + 0xB0;
    if (first != 0)
    {
        for (uint32_t ref = obj + 0x130; ref != first;)
        {
            ref -= 8;
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 0});
        }
    }
    for (const uint32_t off : {0xA8u, 0xA0u, 0x98u, 0x90u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    call(rdram, ctx, runtime, 0x1FC470u, {obj + 8, 0});
    (static_cast<void>(call(rdram, ctx, runtime, 0x1FF188u, {obj, flags})), retVoid(ctx));
}
