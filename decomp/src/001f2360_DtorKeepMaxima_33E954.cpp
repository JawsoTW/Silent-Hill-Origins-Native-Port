// 0x1F2360 DtorKeepMaxima_33E954(obj, flags): the three high-water marks at 0x33E954, 0x33E958 and 0x33E95C (int)
// are raised to obj+0x804, obj+0x1D0C and obj+0x2714 when those are bigger; then obj is freed (0x2022E0) when bit 0
// of flags is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F2360, DtorKeepMaxima_33E954, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    auto keepMax = [&](uint32_t mark, uint32_t field) {
        const int32_t v = static_cast<int32_t>(g.ld32(obj + field));
        if (static_cast<int32_t>(g.ld32(mark)) < v)
            g.st32(mark, static_cast<uint32_t>(v));
    };
    keepMax(0x33E954u, 0x804u);
    keepMax(0x33E958u, 0x1D0Cu);
    keepMax(0x33E95Cu, 0x2714u);
    setReg(ctx, 6, 0x340000u); // a2 still holds the marks' upper half, as in the game
    setReg64(ctx, 2, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 2) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
