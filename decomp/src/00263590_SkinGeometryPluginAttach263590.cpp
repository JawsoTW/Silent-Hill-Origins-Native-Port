// 0x263590 SkinGeometryPluginAttach(): registers plugin 0x50F (4 bytes, constructor 0x263260, destructor
// 0x263270) with three object types: 0x256C90 (copy 0x2632B0; offset to gp-0x6EC0), 0x255E78 (copy 0x263338;
// gp-0x6EB8) and 0x25B7A8 (copy 0x2633D0; gp-0x6EBC), then the stream callbacks 0x255F40(0x50F, 0x263458) and
// 0x25B828(0x50F, 0x263528). Returns 1 when none of the offsets at 0x6B41B0/B4/B8 or the two results is negative.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x263590, SkinGeometryPluginAttach263590, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t gp = reg(ctx, 28);
    const uint32_t ctor = 0x263260u, dtor = 0x263270u;
    g.st32(gp - 0x6EC0u, call(rdram, ctx, runtime, 0x256C90u, {4, 0x50F, ctor, dtor, 0x2632B0u}));
    g.st32(gp - 0x6EB8u, call(rdram, ctx, runtime, 0x255E78u, {4, 0x50F, ctor, dtor, 0x263338u}));
    g.st32(gp - 0x6EBCu, call(rdram, ctx, runtime, 0x25B7A8u, {4, 0x50F, ctor, dtor, 0x2633D0u}));
    call(rdram, ctx, runtime, 0x255F40u, {0x50F, 0x263458u});
    const int64_t first = static_cast<int64_t>(reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x25B828u, {0x50F, 0x263528u});
    const int64_t all = first | static_cast<int64_t>(reg64(ctx, 2)) |
                        static_cast<int32_t>(g.ld32(0x6B41B0u)) | static_cast<int32_t>(g.ld32(0x6B41B8u)) |
                        static_cast<int32_t>(g.ld32(0x6B41B4u));
    return ret(ctx, all < 0 ? 0 : 1);
}
