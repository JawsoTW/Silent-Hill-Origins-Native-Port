// 0x201658 Dtor_6A3A00(obj, flags): sets the vtable at +0x3C to 0x6A3A00 and clears +0x18, frees the buffers at
// +0x10 and +0x14 (0x2022E0), unlinks obj from the global list {obj+0 next, obj+4 prev; first at 0x5C0168},
// runs 0x201798(obj), and frees obj when flags bit 0 is set. Returns 0 when it does not free.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x201658, Dtor_6A3A00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    constexpr uint32_t kListFirst = 0x5C0168u;
    g.st32(obj + 0x18u, 0);
    const uint32_t buffer = g.ld32(obj + 0x10u);
    g.st32(obj + 0x3Cu, 0x6A3A00u);
    call(rdram, ctx, runtime, 0x2022E0u, {buffer});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x14u)});
    const uint32_t prev = g.ld32(obj + 0x4u), next = g.ld32(obj + 0x0u);
    g.st32(prev != 0 ? prev + 0x0u : kListFirst, next);
    if (next != 0)
        g.st32(next + 0x4u, g.ld32(obj + 0x4u));
    call(rdram, ctx, runtime, 0x201798u, {obj});
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    else
        ret(ctx, 0);
    retVoid(ctx);
}
