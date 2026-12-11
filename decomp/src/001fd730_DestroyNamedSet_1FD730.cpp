// 0x1FD730 DestroyNamedSet(obj, flags): frees every value (+0x14) in the static tree set (GetStatic_701A58: {+0
// header, +4 count}, nodes {+4 parent, +8 left, +0xC right}), walking it in order with the iterator kept on the
// stack, then empties the tree (FreeTreeTo338298_1FE238(set, root) when it has nodes; header left / right back to
// itself, root 0, count 0). With flags bit 0 the object itself is freed too (a deleting destructor). Returns what
// the game leaves in v0 (flags & 1, or the delete's answer).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FD730, DestroyNamedSet, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    const uint32_t it = frame.at(0), end = frame.at(0x10), old = frame.at(0x20);

    g.st32(it, g.ld32(g.ld32(call(rdram, ctx, runtime, 0x1FCBC8u, {})) + 8u)); // begin = header->left
    for (;;)
    {
        const uint32_t header = g.ld32(call(rdram, ctx, runtime, 0x1FCBC8u, {}));
        g.st32(end, header);
        uint32_t node = g.ld32(it);
        if (node == header)
            break;
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(node + 0x14u)}); // OperatorDelete

        // ++it
        node = g.ld32(it);
        g.st32(old, node);
        const uint32_t right = g.ld32(node + 0xCu);
        if (right != 0)
        {
            g.st32(it, right);
            while (g.ld32(g.ld32(it) + 8u) != 0)
                g.st32(it, g.ld32(g.ld32(it) + 8u));
        }
        else
        {
            uint32_t parent = g.ld32(node + 4u);
            while (g.ld32(it) == g.ld32(parent + 0xCu))
            {
                g.st32(it, parent);
                parent = g.ld32(parent + 4u);
            }
            if (g.ld32(g.ld32(it) + 0xCu) != parent)
                g.st32(it, parent);
        }
        g.st32(end, g.ld32(old));
    }

    const uint32_t set = call(rdram, ctx, runtime, 0x1FCBC8u, {});
    if (g.ld32(set + 4u) != 0)
    {
        call(rdram, ctx, runtime, 0x1FE238u, {set, g.ld32(g.ld32(set) + 4u)}); // FreeTreeTo338298_1FE238
        const uint32_t header = g.ld32(set);
        g.st32(header + 8u, header);
        g.st32(g.ld32(set) + 4u, 0u);
        g.st32(g.ld32(set) + 0xCu, g.ld32(set));
        g.st32(set + 4u, 0u);
    }
    uint32_t result = flags & 1u;
    if (result != 0)
        result = call(rdram, ctx, runtime, 0x2022E0u, {obj}); // OperatorDelete
    ret(ctx, result);
}
