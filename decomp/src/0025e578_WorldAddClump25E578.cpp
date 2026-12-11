// 0x25E578 WorldAddClump(world, clump) (RenderWare RpWorldAddClump): links clump (link at +0x20) at the front of
// world's clump list (+0x2C), counts it (+0x24) and records world in clump's world extension (plugin offset at
// gp-0x7A00). Adds its atomics, lights and cameras (0x255168 / 0x255260 / 0x2551E0 with callbacks 0x25DD90,
// 0x25DE08, 0x25DE80), updates the clump's frame (+4: 0x24B528(frame+0x10, 0), 0x2264B8(frame)) and copies the
// current sector-slot word into the extension's +4. Returns world.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25E578, WorldAddClump25E578, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t world = arg(ctx, 0), clump = arg(ctx, 1);
    const uint32_t ext = clump + g.ld32(reg(ctx, 28) - 0x7A00u);
    const uint32_t list = world + 0x2Cu, link = clump + 0x20u;
    const uint32_t first = g.ld32(list);
    g.st32(clump + 0x24u, list);
    g.st32(clump + 0x20u, first);
    const uint32_t frame = g.ld32(clump + 4u);
    g.st32(g.ld32(list) + 4u, link);
    g.st32(list, link);
    g.st32(world + 0x24u, g.ld32(world + 0x24u) + 1u);
    g.st32(ext, world);
    call(rdram, ctx, runtime, 0x255168u, {clump, 0x25DD90u, world, link});
    call(rdram, ctx, runtime, 0x255260u, {clump, 0x25DE08u, world});
    call(rdram, ctx, runtime, 0x2551E0u, {clump, 0x25DE80u, world});
    if (frame != 0) {
        call(rdram, ctx, runtime, 0x24B528u, {frame + 0x10u, 0});
        call(rdram, ctx, runtime, 0x2264B8u, {frame});
    }
    g.st32(ext + 4u, g.ld32(g.ld32(0x6B3FE8u) + rw_engine::kGlobals + 8u));
    return ret(ctx, world);
}
