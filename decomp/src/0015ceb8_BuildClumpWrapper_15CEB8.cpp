// 0x15CEB8 BuildClumpWrapper(owner, -, clump): finds the clump's first atomic (RpClumpForAllAtomics with the
// callback 0x15CDE8 into a stack word) and follows its geometry's material chain (+0x18, +0x20, +0) to a texture
// whose first word, when set, points at the word stored at owner+0x40. Then makes a new clump (NewWorldSectorLists 0x255728) with a
// fresh frame (NewImageObject 0x226248) at +4, and a new atomic (NewObject2552E0) on another fresh frame
// (RpAtomicSetFrame), picks its draw function (PickDrawFn33E664), adds it to the clump (LinkNode40) and its frame
// under the clump's (RwFrameAddChild). Answers the new clump.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15CEB8, BuildClumpWrapper, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t first = frame.at(0);
    const int saves[4][2] = {{16, 0x40}, {17, 0x30}, {18, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto call0 = [&](uint32_t fn) {
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    const auto call2 = [&](uint32_t fn, uint64_t a0, uint64_t a1) {
        setReg64(ctx, 4, a0);
        setReg64(ctx, 5, a1);
        return call0(fn);
    };

    const uint64_t clump = reg64(ctx, 6);
    setReg64(ctx, 6, sext(first));
    g.st32(first, 0u);
    call2(0x255168u, clump, 0x15CDE8u); // RpClumpForAllAtomics
    if (const uint32_t atomic = g.ld32(first); atomic != 0)
    {
        const uint32_t texture = g.ld32(g.ld32(g.ld32(atomic + 0x18u) + 0x20u));
        if (g.ld32(texture) != 0)
            g.st32(owner + 0x40u, g.ld32(g.ld32(texture)));
    }
    const uint64_t made = call0(0x255728u); // NewWorldSectorLists
    const uint32_t wrapper = static_cast<uint32_t>(made);
    const uint64_t frameA = call0(0x226248u); // NewImageObject
    g.st32(wrapper + 4u, static_cast<uint32_t>(frameA));
    const uint64_t atomic = call0(0x2552E0u); // NewObject2552E0
    const uint64_t frameB = call0(0x226248u);
    call2(0x255FC0u, atomic, frameB); // RpAtomicSetFrame
    setReg64(ctx, 4, atomic);
    call0(0x1DC028u); // PickDrawFn33E664
    call2(0x255888u, made, atomic); // LinkNode40
    call2(0x2265D0u, sext(g.ld32(wrapper + 4u)), frameB); // RwFrameAddChild
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    setReg64(ctx, 2, made);
    retVoid(ctx);
}
