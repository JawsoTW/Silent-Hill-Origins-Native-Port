// 0x1F4A90 InitEntry_6A2808(obj, owner, name, d, a, b): obj {+0x20 owner, +0 / +4 / +8 / +0x18 / +0x1C 0, +0x14 d,
// +0xC 0x6A2820, +0x24 0x6A2808, +0x10 IdHash(name, -1) (0x197100)}; then 0x1F5248(obj, a, b). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4A90, InitEntry_6A2808, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 2), a = arg(ctx, 4), b = arg(ctx, 5);
    g.st32(obj + 0x20u, arg(ctx, 1));
    g.st32(obj + 0x0u, 0);
    g.st32(obj + 0x4u, 0);
    g.st32(obj + 0x8u, 0);
    g.st32(obj + 0x10u, 0);
    g.st32(obj + 0x18u, 0);
    g.st32(obj + 0x1Cu, 0);
    g.st32(obj + 0x14u, arg(ctx, 3));
    g.st32(obj + 0xCu, 0x6A2820u);
    g.st32(obj + 0x24u, 0x6A2808u);
    g.st32(obj + 0x10u, call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu}));
    call(rdram, ctx, runtime, 0x1F5248u, {obj, a, b});
    ret(ctx, obj);
}
