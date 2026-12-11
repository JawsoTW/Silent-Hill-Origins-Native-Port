// 0x172ED8 Destruct_172ED8(obj, flags): sets the vtables obj+0x3C = 0x695B00 and obj+0x34 = 0x695B20, releases the
// ref obj+0x68 from the holder obj+0x38 (ReleaseRef (0x1FEC30)) and clears it and the two six-ref arrays obj+0x70
// and obj+0xA0 pairwise (func_1FEB08 (0x1FEB08)), deletes and clears the three buffers obj+0x5C..+0x64
// (OperatorDeleteArray (0x202350)), calls SetChildOff_15C (0x1B28E0)(the word 0x339168, 0x15), destroys both arrays
// from their last ref (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 0)) and obj+0x68 (ref, 2), and ends in Destruct_176088
// (0x176088)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x172ED8, Destruct_172ED8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x80);
    const uint32_t ref = obj + 0x68, first = obj + 0x70, second = obj + 0xA0, secondEnd = obj + 0xD0;
    constexpr uint32_t kRefs = 6;
    g.st32(obj + 0x3C, 0x695B00u);
    g.st32(obj + 0x34, 0x695B20u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, ref});
    call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    for (uint32_t k = 0; k < kRefs; ++k)
    {
        call(rdram, ctx, runtime, 0x1FEB08u, {first + k * 8});
        call(rdram, ctx, runtime, 0x1FEB08u, {second + k * 8});
    }
    for (uint32_t slot = obj + 0x5C; slot <= obj + 0x64; slot += 4)
    {
        const uint32_t buffer = g.ld32(slot);
        if (buffer != 0)
        {
            call(rdram, ctx, runtime, 0x202350u, {buffer});
            g.st32(slot, 0);
        }
    }
    call(rdram, ctx, runtime, 0x1B28E0u, {g.ld32(0x339168u), 0x15});
    auto destroyArray = [&](uint32_t begin, uint32_t end) {
        if (begin == 0)
            return;
        for (uint32_t at = end; at != begin;)
        {
            at -= 8;
            call(rdram, ctx, runtime, 0x1FEFB0u, {at, 0});
        }
    };
    destroyArray(second, secondEnd);
    destroyArray(first, second);
    call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x176088u);
    retVoid(ctx);
}
