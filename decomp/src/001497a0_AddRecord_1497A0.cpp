// 0x1497A0 AddRecord_1497A0(a, key, c, data, size): a new 0x18-byte node (func_2023C0 (0x2023C0)(0x18, 2))
// {next, a, key, c, data, size}; with data set and size above 0 the data is copied into a new buffer of size bytes
// (func_202490 (0x202490)(size, 2), func_1D7F70 (0x1D7F70)(buffer, data, size)) kept instead; the node goes on the
// end of the list at *0x3384D0 (next at +0); returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1497A0, AddRecord_1497A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), key = arg(ctx, 1), c = arg(ctx, 2), data = arg(ctx, 3);
    const int32_t size = static_cast<int32_t>(arg(ctx, 4));
    const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {0x18, 2});
    g.st32(node + 4, a);
    g.st32(node + 8, key);
    g.st32(node + 0xC, c);
    g.st32(node + 0x10, data);
    g.st32(node + 0x14, static_cast<uint32_t>(size));
    if (data != 0 && size > 0)
    {
        const uint32_t buffer = call(rdram, ctx, runtime, 0x202490u, {static_cast<uint32_t>(size), 2});
        call(rdram, ctx, runtime, 0x1D7F70u, {buffer, g.ld32(node + 0x10), static_cast<uint32_t>(size)});
        g.st32(node + 0x10, buffer);
    }
    uint32_t last = g.ld32(0x3384D0u);
    if (last == 0)
    {
        g.st32(0x3384D0u, node);
        g.st32(node, 0);
        ret(ctx, 0);
        return;
    }
    while (g.ld32(last) != 0)
        last = g.ld32(last);
    g.st32(node, g.ld32(last));
    g.st32(last, node);
    ret(ctx, 0);
}
