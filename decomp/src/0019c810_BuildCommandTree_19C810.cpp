// 0x19C810 BuildCommandTree_19C810(): sets up the debug command registry: a new registry node (0x339078), a root
// node (0x24 bytes, Ctor_6A3848, type 0x69A500 at +0x14) with 23 command children appended (20-byte nodes, cleared,
// handler type at +0x10, the table below), its ids gathered (GetIds19D8F8), and the root kept in 0x6F8170. Returns
// what GetIds19D8F8 leaves.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19C810, BuildCommandTree_19C810, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    static constexpr uint32_t kCommands[23] = {
        0x69AC10u, 0x69ABC0u, 0x69AB70u, 0x69AB20u, 0x69AAD0u, 0x69AA80u, 0x69AA30u, 0x69A940u, 0x69A8F0u, 0x69A7B0u, 0x69A760u, 0x69A710u,
        0x69A8A0u, 0x69A850u, 0x69A800u, 0x69A670u, 0x69A620u, 0x69A5D0u, 0x69A9E0u, 0x69A990u, 0x69A6C0u, 0x69A530u, 0x69A580u};

    g.st32(0x339078u, call(rdram, ctx, runtime, 0x22AAC8u, {})); // NewRegistryNode22AAC8
    const uint32_t root = call(rdram, ctx, runtime, 0x2023C0u, {0x24, 2});
    call(rdram, ctx, runtime, 0x200A98u, {root, 0}); // Ctor_6A3848
    g.st32(root + 0x14, 0x69A500u);
    for (uint32_t type : kCommands)
    {
        const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0x14});
        g.st32(node + 0x10, type);
        for (uint32_t k = 0; k < 4; ++k)
            g.st32(node + 4 * k, 0);
        call(rdram, ctx, runtime, 0x200B78u, {root, node, 1}); // AppendChild
    }
    const uint32_t v0 = call(rdram, ctx, runtime, 0x19D8F8u, {root}); // GetIds19D8F8
    g.st32(0x6F8170u, root);
    ret(ctx, v0);
}
