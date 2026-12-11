// 0x219A30 Dtor_219A30(obj, flags): destroys the parts at +0 (0x21AB40), +8 (0x21AF40) and +4 (0x21ACE8), each
// with flags 3 and only when set, releases +0x28 and +0x2C with 0x24C418, calls 0x21AAB8, and frees obj with
// 0x2022E0 when flags bit 0 is set. Returns 0 when it does not free.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x219A30, Dtor_219A30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    if (const uint32_t part = g.ld32(obj + 0x0u))
        call(rdram, ctx, runtime, 0x21AB40u, {part, 3u});
    if (const uint32_t part = g.ld32(obj + 0x8u))
        call(rdram, ctx, runtime, 0x21AF40u, {part, 3u});
    if (const uint32_t part = g.ld32(obj + 0x4u))
        call(rdram, ctx, runtime, 0x21ACE8u, {part, 3u});
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(obj + 0x28u)});
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(obj + 0x2Cu)});
    call(rdram, ctx, runtime, 0x21AAB8u, {});
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    else
        ret(ctx, 0);
    retVoid(ctx);
}
