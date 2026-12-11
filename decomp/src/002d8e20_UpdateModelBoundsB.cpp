// 0x2D8E20 UpdateModelBoundsB (m): merges the 32-byte bounds of each of the m->+4->+8 parts (12 bytes each at m->+0x10: {model, _, matrix}, from
// 0x2A9CC0(model, matrix, 1, &b)) into a local box (the first copied, the rest joined with 0x2B4168), then hands it to the
// set m->+0x24 with 0x2AD1F8(set, m, box or 0 when no part had any); returns m
#include "decomp_d.h"

PS2X_DECOMP(0x2D8E20, UpdateModelBoundsB, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t m64 = reg64(ctx, 4);
    const uint32_t m = static_cast<uint32_t>(m64);
    Frame frame(ctx, 0xB0);
    const uint32_t box = frame.at(0), b = frame.at(0x20);
    uint32_t found = 0;
    for (uint32_t i = 0; i < g.ld16(g.ld32(m + 4) + 8); ++i)
    {
        const uint32_t part = g.ld32(m + 0x10) + i * 0xC;
        jal(rdram, ctx, runtime, 0x2A9CC0u, {g.ld32(part), g.ld32(part + 8), 1u, b});
        if (reg64(ctx, 2) == 0)
            continue;
        if (++found == 1)
        {
            for (uint32_t k = 0; k < 0x20; k += 8)
                g.st64(box + k, g.ld64(b + k));
        }
        else
            jal(rdram, ctx, runtime, 0x2B4168u, {box, box, b});
    }
    setReg64(ctx, 5, m64);
    setReg(ctx, 6, found != 0 ? box : 0);
    jal(rdram, ctx, runtime, 0x2AD1F8u, {g.ld32(m + 0x24)});
    setReg64(ctx, 2, m64);
    retVoid(ctx);
}
