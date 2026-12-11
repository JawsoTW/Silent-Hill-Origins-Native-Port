// 0x2839A8 SetMaterialMode(object, mode): picks a pipeline id for the mode and stores 0x265168(id) at +0x6C:
// mode 2: 0x11014 when bit 7 of the object's +0x18 record's +8 is set, else 0x11013; mode 0: the same when the
// object's byte at plugin 0x120's offset (0x255F90) is set, else 0x11002; other modes: 0x11002. Returns object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2839A8, SetMaterialMode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    const uint64_t mode = reg64(ctx, 5);
    const bool bit7 = ((static_cast<int32_t>(g.ld32(g.ld32(object + 0x18u) + 8u)) >> 7) & 1) != 0;
    const uint32_t offset = call(rdram, ctx, runtime, 0x255F90u, {0x120});
    const bool flagged = g.ld8(object + offset) != 0;
    uint32_t id = 0x11002u;
    if (mode == 0)
    {
        if (flagged)
            id = bit7 ? 0x11014u : 0x11013u;
    }
    else if (mode == 2u)
        id = bit7 ? 0x11014u : 0x11013u;
    g.st32(object + 0x6Cu, call(rdram, ctx, runtime, 0x265168u, {id}));
    return ret(ctx, object);
}
