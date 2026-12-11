// 0x165928 GetMatrix_165928(key, out, src): looks key up in src's hierarchy (Query2266F0 (0x206F90)(src),
// FindIndex16 (0x2506E0)(hierarchy, key)) and copies that node's 0x40-byte matrix (GetField8_2506A0 (0x2506A0) +
// 64 * index) to out; for a key it does not have, copies src's own matrix (src+4's +0x10) instead. v0 = the last
// doubleword copied from a node, or src+4's word.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x165928, GetMatrix_165928, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t key = reg64(ctx, 4), src = reg64(ctx, 6);
    const uint32_t out = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    setReg64(ctx, 4, src);
    const uint32_t hierarchy = call(rdram, ctx, runtime, 0x206F90u);
    setReg(ctx, 4, hierarchy);
    setReg64(ctx, 5, key);
    const uint32_t index = call(rdram, ctx, runtime, 0x2506E0u);
    auto copyMatrix = [&](uint32_t from) {
        uint64_t last = 0;
        for (uint32_t half = 0; half < 0x40; half += 0x20)
        {
            uint64_t d[4];
            for (uint32_t k = 0; k < 4; ++k)
                d[k] = g.ldu64(from + half + k * 8);
            for (uint32_t k = 0; k < 4; ++k)
                g.stu64(out + half + k * 8, d[k]);
            last = d[0];
        }
        return last;
    };
    if (!(index < g.ld32(hierarchy + 4)))
    {
        const uint32_t own = g.ld32(static_cast<uint32_t>(src) + 4);
        copyMatrix(own + 0x10);
        return ret(ctx, own);
    }
    const uint32_t matrices = call(rdram, ctx, runtime, 0x2506A0u, {hierarchy});
    setReg64(ctx, 2, copyMatrix(matrices + index * 64));
    retVoid(ctx);
}
