// 0x2D7C88 ReleaseModelInstanceA (m): with the header h = m->+4: frees each of the h->+8 parts' textures (0x2AE098(part->+4), 12-byte parts at
// m->+0x10) and clears them, each of the h->+0xA objects at m->+0x18 with 0x309738, clears +0x14 and drops the use count of
// the model data m->+0->+0xC; returns m
#include "decomp_d.h"

PS2X_DECOMP(0x2D7C88, ReleaseModelInstanceA, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t m64 = reg64(ctx, 4);
    const uint32_t m = static_cast<uint32_t>(m64);
    if (g.ld16(g.ld32(m + 4) + 8) != 0)
        for (int32_t i = 0;;)
        {
            jal(rdram, ctx, runtime, 0x2AE098u, {g.ld32(g.ld32(m + 0x10) + i * 0xC + 4)});
            const int32_t parts = g.ld16(g.ld32(m + 4) + 8); // the count is read before the part is cleared
            g.st32(g.ld32(m + 0x10) + i * 0xC + 4, 0);
            if (++i >= parts)
                break;
        }
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld16(g.ld32(m + 4) + 0xA)); ++i)
        jal(rdram, ctx, runtime, 0x309738u, {g.ld32(g.ld32(m + 0x18) + i * 4)});
    const uint32_t data = g.ld32(m);
    g.st16(m + 0x14, 0);
    g.st32(data + 0xC, g.ld32(data + 0xC) - 1);
    setReg64(ctx, 2, m64);
    retVoid(ctx);
}
