// 0x2D8D40 GetModelBoundsB (m, box): the 32-byte bounds of each of the m->+4->+8 parts (12 bytes each at m->+0x10: {model, _, matrix}) from
// DrawWithTransform-style 0x2A9CC0(model, matrix, 1, &b) are merged into box: the first one copied, the rest joined with
// 0x2B4168(box, box, &b); returns box, or 0 when no part had any
#include "decomp_d.h"

PS2X_DECOMP(0x2D8D40, GetModelBoundsB, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t box64 = reg64(ctx, 5);
    const uint32_t m = arg(ctx, 0), box = static_cast<uint32_t>(box64);
    Frame frame(ctx, 0x90);
    const uint32_t b = frame.at(0);
    uint32_t found = 0;
    for (uint32_t i = 0; i < g.ld16(g.ld32(m + 4) + 8); ++i)
    {
        const uint32_t part = g.ld32(m + 0x10) + i * 0xC;
        jal(rdram, ctx, runtime, 0x2A9CC0u, {g.ld32(part), g.ld32(part + 8), 1u, b});
        if (reg64(ctx, 2) == 0)
            continue;
        if (++found == 1)
        {
            for (uint32_t k = 0; k < 0x20; k += 8) // lq / sq: whole 16-byte rows
                g.st64((box & ~15u) + k, g.ld64((b & ~15u) + k));
        }
        else
        {
            setReg64(ctx, 4, box64);
            setReg64(ctx, 5, box64);
            setReg(ctx, 6, b);
            jal(rdram, ctx, runtime, 0x2B4168u);
        }
    }
    setReg64(ctx, 2, found != 0 ? box64 : 0);
    retVoid(ctx);
}
