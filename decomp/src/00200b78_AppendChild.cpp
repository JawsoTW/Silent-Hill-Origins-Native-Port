// 0x200B78 AppendChild(list, child, data): child {+0 list, +4 data}; a new 12-byte link {+0 child, +4 next, +8 prev}
// from 0x202160 goes on the end of list {+0 count, +4 head, +8 tail}; then the child's virtual function (vtable at
// +0x10, entry +0x18 {int16 delta, function at +0x1C}) is called on it. Returns child.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x200B78, AppendChild, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t list = arg(ctx, 0), child = arg(ctx, 1);
    g.st32(child + 0x0u, list);
    g.st32(child + 0x4u, arg(ctx, 2));
    const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    const uint32_t tail = g.ld32(list + 0x8u);
    g.st32(link + 0x0u, child);
    g.st32(link + 0x8u, tail);
    g.st32(link + 0x4u, 0);
    if (tail != 0)
        g.st32(tail + 0x4u, link);
    if (g.ld32(list + 0x4u) == 0)
        g.st32(list + 0x4u, link);
    g.st32(list + 0x8u, link);
    g.st32(list + 0x0u, g.ld32(list + 0x0u) + 1u);
    const uint32_t vtable = g.ld32(child + 0x10u);
    const int16_t delta = static_cast<int16_t>(g.ld16(vtable + 0x18u));
    call(rdram, ctx, runtime, g.ld32(vtable + 0x1Cu), {child + static_cast<uint32_t>(static_cast<int32_t>(delta))});
    ret(ctx, child);
}
