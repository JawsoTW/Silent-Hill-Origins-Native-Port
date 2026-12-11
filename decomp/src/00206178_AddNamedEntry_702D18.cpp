// 0x206178 AddNamedEntry_702D18(name, a, b): a new 12-byte entry {+0 copy of name (0x206D58(name, 0)), +4 a, +8 b}
// from 0x2023C0(0xC, 2) is appended, in a new 12-byte link {+0 entry, +4 next, +8 prev} from 0x202160, to the list
// at 0x702D18 {+0 count, +4 head, +8 tail}. Returns the new count.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x206178, AddNamedEntry_702D18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    constexpr uint32_t kList = 0x702D18u;
    const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0xCu, 2u});
    g.st32(entry + 0x0u, call(rdram, ctx, runtime, 0x206D58u, {name, 0u}));
    g.st32(entry + 0x8u, b);
    g.st32(entry + 0x4u, a);
    const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    const uint32_t tail = g.ld32(kList + 0x8u);
    g.st32(link + 0x0u, entry);
    g.st32(link + 0x8u, tail);
    g.st32(link + 0x4u, 0);
    if (tail != 0)
        g.st32(tail + 0x4u, link);
    if (g.ld32(kList + 0x4u) == 0)
        g.st32(kList + 0x4u, link);
    g.st32(kList + 0x8u, link);
    const uint32_t count = g.ld32(kList + 0x0u) + 1u;
    g.st32(kList + 0x0u, count);
    ret(ctx, count);
}
