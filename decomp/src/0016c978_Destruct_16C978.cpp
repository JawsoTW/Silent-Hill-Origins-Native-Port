// 0x16C978 Destruct_16C978(obj, flags): sets the vtables obj+0x3C = 0x694C20 and obj+0x34 = 0x694BD8, deletes the
// buffers obj+0xC8 / +0xD0, releases the refs obj+0x44 / +0xB8 / +0xC0 from the holder obj+0x38 (ReleaseRef
// (0x1FEC30)) and clears them (func_1FEB08 (0x1FEB08)), clears the ten refs of the array obj+0x4C, releases 0x6F8880,
// destroys +0xC0 / +0xB8 (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)), the array from its last ref (ref, 0) and +0x44,
// and ends in Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16C978, Destruct_16C978, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x90);
    const uint32_t holder = obj + 0x38, array = obj + 0x4C, arrayEnd = obj + 0x9C;
    g.st32(obj + 0x3C, 0x694C20u);
    const uint32_t bufferA = g.ld32(obj + 0xC8);
    g.st32(obj + 0x34, 0x694BD8u);
    call(rdram, ctx, runtime, 0x2022E0u, {bufferA});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0xD0)});
    for (uint32_t off : {0x44u, 0xB8u, 0xC0u})
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {holder, obj + off});
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + off});
    }
    for (uint32_t ref = array; ref != arrayEnd; ref += 8)
        call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    call(rdram, ctx, runtime, 0x1FEC30u, {holder, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xC0, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xB8, 2});
    if (array != 0)
        for (uint32_t ref = arrayEnd; ref != array;)
        {
            ref -= 8;
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 0});
        }
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x44, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
