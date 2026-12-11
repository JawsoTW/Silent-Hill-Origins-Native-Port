// 0x21E088 InitState1C0(cinfo): a libjpeg-style module init: allocates the 0x54-byte state (cinfo->mem->alloc_small,
// pool 1) as cinfo+0x1C0 with its method 0x21DCE8 at +0; then for each of the num_components (+0x24) components
// (comp_info at +0xD8, 0x54 bytes each) a cleared 0x100-byte table (alloc_small, then 0x3124F4 = memset) goes to
// the component's +0x50, and the state's +0x2C + 4 * ci is set to -1. v0 is what the game leaves there (0 after
// the loop, or the method address when there are no components).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21E088, InitState1C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const uint32_t state = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x4u)), {cinfo, 1u, 0x54u});
    g.st32(cinfo + 0x1C0u, state);
    g.st32(state + 0x0u, 0x21DCE8u);
    uint32_t comp = g.ld32(cinfo + 0xD8u);
    if (static_cast<int32_t>(g.ld32(cinfo + 0x24u)) <= 0)
    {
        ret(ctx, 0x21DCE8u);
        return;
    }
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
    {
        const uint32_t table = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x4u)), {cinfo, 1u, 0x100u});
        g.st32(comp + 0x50u, table);
        call(rdram, ctx, runtime, 0x3124F4u, {table, 0u, 0x100u});
        g.st32(state + 0x2Cu + static_cast<uint32_t>(ci) * 4u, 0xFFFFFFFFu);
    }
    ret(ctx, 0);
}
