// 0x21B7F0 RegisterPlugin1101(): 0 when already registered (offset at 0x5C02C8 >= 0). Otherwise offset =
// 0x256C90(4, 0x1101, ctor 0x21B468, dtor 0x21B4B8, copy 0x21B478) is kept at 0x5C02C8; 0 when it is negative,
// else 1 when 0x256CD8(0x1101, 0x21B500, 0x21B670, 0x21B760) (stream functions) is not negative.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21B7F0, RegisterPlugin1101, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    if (static_cast<int32_t>(g.ld32(0x5C02C8u)) >= 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t offset = call(rdram, ctx, runtime, 0x256C90u, {4u, 0x1101u, 0x21B468u, 0x21B4B8u, 0x21B478u});
    g.st32(0x5C02C8u, offset);
    if (static_cast<int32_t>(offset) < 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t result = call(rdram, ctx, runtime, 0x256CD8u, {0x1101u, 0x21B500u, 0x21B670u, 0x21B760u});
    ret(ctx, static_cast<int32_t>(result) < 0 ? 0u : 1u);
}
