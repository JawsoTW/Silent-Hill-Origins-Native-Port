// 0x25F0B8 SetupRenderStateGroups25F0B8(): fills the module's state table (module offset at 0x6B4188 into the engine
// globals) with the default object (0x25EFF8) and the four shared groups 0x265168(4 / 5 / 6 / 7), hands the default
// to 0x248558 and sets up group 6 (with 3, 5, 4) and group 7 (with 1, 2, 7) through 0x2485B8. Always 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25F0B8, SetupRenderStateGroups25F0B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    const uint32_t standard = call(rdram, ctx, runtime, 0x25EFF8u, {});
    const uint32_t group4 = call(rdram, ctx, runtime, 0x265168u, {4u});
    const uint32_t group6 = call(rdram, ctx, runtime, 0x265168u, {6u});
    const uint32_t group5 = call(rdram, ctx, runtime, 0x265168u, {5u});
    const uint32_t group7 = call(rdram, ctx, runtime, 0x265168u, {7u});
    const uint32_t table = g.ld32(0x6B4188u) + rw_engine::kGlobals;
    g.st32(table + 0x44u, group5);
    g.st32(table + 0x40u, group4);
    g.st32(table + 0x20u, standard);
    g.st32(table + 0x24u, group6);
    g.st32(table + 0x28u, group6);
    g.st32(table + 0x2Cu, group6);
    g.st32(table + 0x30u, group7);
    g.st32(table + 0x34u, group7);
    g.st32(table + 0x3Cu, group7);
    call(rdram, ctx, runtime, 0x248558u, {standard, table});
    for (const uint32_t state : {3u, 5u, 4u})
        call(rdram, ctx, runtime, 0x2485B8u, {group6, state});
    for (const uint32_t state : {1u, 2u, 7u})
        call(rdram, ctx, runtime, 0x2485B8u, {group7, state});
    return ret(ctx, 1);
}
