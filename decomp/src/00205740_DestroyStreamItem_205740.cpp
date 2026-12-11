// 0x205740 DestroyStreamItem(item, flags): the destructor of a stream item (LoadNamedItem's). Sets its vtable
// (+0x28 = 0x6A3EB8), takes it out of the static item list (GetStatic_735570: {count, first, last}, links {item,
// next, prev}; the link freed, the count lowered), closes its stream (+0x20, 0x24D9A8(stream, 0)), frees +0x14,
// +0x18 and +0x1C, and with flags bit 0 frees the item. Returns what the last free answers, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x205740, DestroyStreamItem, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const auto freeMem = [&](uint32_t p) { return call(rdram, ctx, runtime, 0x2022E0u, {p}); }; // OperatorDelete

    g.st32(item + 0x28u, 0x6A3EB8u);
    g.st32(frame.at(0), item);
    const uint32_t list = call(rdram, ctx, runtime, 0x2056C8u, {}); // GetStatic_735570
    uint32_t link = g.ld32(list + 4u);
    while (link != 0 && g.ld32(link) != g.ld32(frame.at(0)))
        link = g.ld32(link + 4u);
    if (link != 0)
    {
        const uint32_t prev = g.ld32(link + 8u), next = g.ld32(link + 4u);
        g.st32(prev == 0 ? list + 4u : prev + 4u, next);
        g.st32(next == 0 ? list + 8u : next + 8u, prev);
        freeMem(link);
        g.st32(list, g.ld32(list) - 1u);
    }
    const uint32_t stream = g.ld32(item + 0x20u);
    if (stream != 0)
        call(rdram, ctx, runtime, 0x24D9A8u, {stream, 0u});
    freeMem(g.ld32(item + 0x14u));
    freeMem(g.ld32(item + 0x18u));
    freeMem(g.ld32(item + 0x1Cu));
    ret(ctx, (flags & 1u) ? freeMem(item) : 0u);
}
