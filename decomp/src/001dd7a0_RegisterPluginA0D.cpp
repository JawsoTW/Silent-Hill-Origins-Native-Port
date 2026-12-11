// 0x1DD7A0 RegisterPluginA0D(): id = 0x255F90(0xA0D) (looks the plugin up), stored at 0x33E680; if it is < 0,
// id = 0x255EC0(4, 0xA0D, 0x1DD888, 0x1DD8A8, 0x1DD8B0) (registers it with its constructor, destructor and copy
// functions), stored too, and returns id >= 0; else returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DD7A0, RegisterPluginA0D, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t id = call(rdram, ctx, runtime, 0x255F90u, {0xA0Du});
    g.st32(0x33E680u, id);
    if (static_cast<int32_t>(id) >= 0)
    {
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x255EC0u, {4u, 0xA0Du, 0x1DD888u, 0x1DD8A8u, 0x1DD8B0u});
    const int64_t r = static_cast<int64_t>(reg64(ctx, 2));
    const uint32_t neg = r < 0 ? 1u : 0u;
    setReg(ctx, 3, neg);
    g.st32(0x33E680u, static_cast<uint32_t>(r));
    ret(ctx, neg ^ 1u);
}
