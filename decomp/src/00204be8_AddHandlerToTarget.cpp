// 0x204BE8 AddHandlerToTarget(key, data): target = 0x203F88(key, 1) (find or create); a new 8-byte handler
// {+0 vtable 0x6A3C80, +4 data} from 0x2023C0(8, 2) is appended, in a new 12-byte link {+0 handler, +4 next,
// +8 prev} from 0x202160, to the target's list at +0xC {+0 count, +4 head, +8 tail}. Returns the target.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x204BE8, AddHandlerToTarget, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t data = arg(ctx, 1);
    const uint32_t target = call(rdram, ctx, runtime, 0x203F88u, {arg(ctx, 0), 1u});
    const uint32_t list = target + 0xCu;
    const uint32_t handler = call(rdram, ctx, runtime, 0x2023C0u, {8u, 2u});
    g.st32(handler + 0x4u, data);
    g.st32(handler + 0x0u, 0x6A3C80u);
    const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    g.st32(link + 0x0u, handler);
    const uint32_t tail = g.ld32(list + 0x8u);
    g.st32(link + 0x4u, 0);
    g.st32(link + 0x8u, tail);
    if (const uint32_t last = g.ld32(list + 0x8u))
        g.st32(last + 0x4u, link);
    if (g.ld32(list + 0x4u) == 0)
        g.st32(list + 0x4u, link);
    g.st32(list + 0x8u, link);
    g.st32(target + 0xCu, g.ld32(target + 0xCu) + 1u);
    ret(ctx, target);
}
