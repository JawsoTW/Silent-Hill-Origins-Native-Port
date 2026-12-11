// 0x2AE128 RefreshMeshNode (n): with the mesh m = n->+0->+0x10 and i = n->+4: 0x24BE90(&m->+0[i] (64-byte matrices), a1, 0),
// 0x24BCD0(&m->+0[i], n + 8, 1), then 0x293348(&m->+0x10[i] (16-byte entries), &m->+0[i], m, i * 64); returns n
#include "decomp_d.h"

PS2X_DECOMP(0x2AE128, RefreshMeshNode, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t n64 = reg64(ctx, 4);
    const uint32_t n = static_cast<uint32_t>(n64);
    uint32_t m = g.ld32(g.ld32(n) + 0x10);
    setReg(ctx, 6, 0);
    jal(rdram, ctx, runtime, 0x24BE90u, {g.ld32(m) + (g.ld32(n + 4) << 6)});
    m = g.ld32(g.ld32(n) + 0x10);
    jal(rdram, ctx, runtime, 0x24BCD0u, {g.ld32(m) + (g.ld32(n + 4) << 6), n + 8, 1u});
    m = g.ld32(g.ld32(n) + 0x10);
    const uint32_t i = g.ld32(n + 4);
    jal(rdram, ctx, runtime, 0x293348u, {g.ld32(m + 0x10) + (i << 4), g.ld32(m) + (i << 6), m, i << 6});
    setReg64(ctx, 2, n64);
    retVoid(ctx);
}
