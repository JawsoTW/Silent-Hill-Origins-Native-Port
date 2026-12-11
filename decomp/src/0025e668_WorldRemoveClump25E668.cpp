// 0x25E668 WorldRemoveClump(world, clump) (RenderWare RpWorldRemoveClump): a clump with no world in its extension
// (plugin offset at gp-0x7A00) reports error {2, 0x24A120(4)} and returns NULL. Otherwise uncounts it from its
// world (+0x24), moves the world's iterator (+0x28) on if it pointed at the clump, unlinks the clump (link at
// +0x20), removes its atomics, lights and cameras (0x255168 / 0x255260 / 0x2551E0 with callbacks 0x25DDC0,
// 0x25DE38, 0x25DEB0) and clears the extension's world. Returns world.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25E668, WorldRemoveClump25E668, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t world = arg(ctx, 0), clump = arg(ctx, 1);
    const uint32_t ext = clump + g.ld32(reg(ctx, 28) - 0x7A00u);
    const uint32_t owner = g.ld32(ext);
    if (owner == 0) {
        const uint32_t error = stackFrame.at(0);
        g.st32(error, 2);
        setReg(ctx, 2, 2);
        call(rdram, ctx, runtime, 0x24A120u, {4});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    g.st32(owner + 0x24u, g.ld32(owner + 0x24u) - 1u);
    const uint32_t current = g.ld32(ext);
    if (g.ld32(current + 0x28u) == clump + 0x20u)
        g.st32(current + 0x28u, g.ld32(clump + 0x20u));
    const uint32_t prev = g.ld32(clump + 0x24u);
    g.st32(prev, g.ld32(clump + 0x20u));
    g.st32(g.ld32(clump + 0x20u) + 4u, g.ld32(clump + 0x24u));
    call(rdram, ctx, runtime, 0x255168u, {clump, 0x25DDC0u, world, prev});
    call(rdram, ctx, runtime, 0x255260u, {clump, 0x25DE38u, world});
    call(rdram, ctx, runtime, 0x2551E0u, {clump, 0x25DEB0u, world});
    g.st32(ext, 0);
    return ret(ctx, world);
}
