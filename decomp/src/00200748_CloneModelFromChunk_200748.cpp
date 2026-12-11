// 0x200748 CloneModelFromChunk(source, parentFrame): the model entry for the source (FindFree_1FC700, then
// FindByKey16(.., &kind, 0, 0)) is copied by its kind name (the compare at 0x73108C + 0x24, 0 = same): 0x6A3630
// an atomic clone (AtomicClone255558); 0x6A3640 a clump clone (RpClumpClone) whose single atomic is taken out
// (RpClumpForAllAtomics with 0x200DE8 into a stack word) before the clump is destroyed (0x2557E0; a clump of two
// or more atomics gives nothing). An atomic without a frame gets a new identity frame (NewImageObject,
// RwFrameSetIdentity, RpAtomicSetFrame); with a parent frame it is attached to it (SetFieldAtOffset_5C0144).
// Returns the atomic or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x200748, CloneModelFromChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t source = arg(ctx, 0), parent = arg(ctx, 1);
    constexpr uint32_t kStrings = 0x73108Cu;
    const Frame frame(ctx, 0x60);
    const uint32_t kind = frame.at(0), single = frame.at(4);

    const uint32_t chunk = call(rdram, ctx, runtime, 0x1FE2A8u, {source}); // FindFree_1FC700
    const uint32_t entry = call(rdram, ctx, runtime, 0x2018F0u, {chunk, kind, 0u, 0u}); // FindByKey16
    uint32_t atomic = 0;
    if (call(rdram, ctx, runtime, g.ld32(kStrings + 0x24u), {0x6A3630u, g.ld32(kind)}) == 0)
        atomic = call(rdram, ctx, runtime, 0x255558u, {g.ld32(entry + 0x18u)}); // AtomicClone255558
    else if (call(rdram, ctx, runtime, g.ld32(kStrings + 0x24u), {0x6A3640u, g.ld32(kind)}) == 0)
    {
        const uint32_t clump = call(rdram, ctx, runtime, 0x255658u, {g.ld32(entry + 0x18u)}); // RpClumpClone
        const int32_t atomics = static_cast<int32_t>(call(rdram, ctx, runtime, 0x255098u, {clump})); // RpClumpGetNumAtomics
        if (atomics < 2)
        {
            g.st32(single, 0);
            call(rdram, ctx, runtime, 0x255168u, {clump, 0x200DE8u, single}); // RpClumpForAllAtomics
            atomic = g.ld32(single);
        }
        else
            setReg(ctx, 5, 0x200000u);
        call(rdram, ctx, runtime, 0x2557E0u, {clump}); // destroys the clump
    }
    if (atomic == 0)
        return ret(ctx, 0);
    if (g.ld32(atomic + 4u) == 0)
    {
        const uint32_t f = call(rdram, ctx, runtime, 0x226248u, {}); // NewImageObject
        call(rdram, ctx, runtime, 0x226810u, {f}); // RwFrameSetIdentity
        call(rdram, ctx, runtime, 0x255FC0u, {atomic, f}); // RpAtomicSetFrame
    }
    if (parent != 0)
        call(rdram, ctx, runtime, 0x1FF7C0u, {atomic, parent}); // SetFieldAtOffset_5C0144
    ret(ctx, atomic);
}
