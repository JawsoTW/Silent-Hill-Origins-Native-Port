// 0x1DDB00 RegisterPluginA04(): id = 0x2257D8(0xA04) (looks the plugin up), stored at 0x33E688; if it is < 0,
// id = 0x225798(4, 0xA04, 0x1DDC30, 0x1DDCA0) (registers it with its constructor and destructor), stored too, and
// returns id >= 0; else returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DDB00, RegisterPluginA04, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t id = call(rdram, ctx, runtime, 0x2257D8u, {0xA04u});
    g.st32(0x33E688u, id);
    if (static_cast<int32_t>(id) >= 0)
    {
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x225798u, {4u, 0xA04u, 0x1DDC30u, 0x1DDCA0u});
    const int64_t r = static_cast<int64_t>(reg64(ctx, 2));
    const uint32_t neg = r < 0 ? 1u : 0u;
    setReg(ctx, 3, neg);
    g.st32(0x33E688u, static_cast<uint32_t>(r));
    ret(ctx, neg ^ 1u);
}
