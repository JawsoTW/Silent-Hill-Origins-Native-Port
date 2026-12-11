// 0x1FA958 SplitFdes(linear, erratic): libgcc's fde_split (older frame.c). Walking the sorted vector {+0 array, +4
// count} it keeps a chain of indices (an array of count words made on the stack, alloca style, -1 ending it) of
// the longest increasing run by pc_begin (fde +8, signed difference); entries that fall out of order are moved to
// the erratic vector (its array cached, its count +4 bumped) and cleared, then the vector is packed down. A leaf.
// Returns count * 4 (the packing loop's last delay slot), or 0 with no entries.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FA958, SplitFdes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t linear = arg(ctx, 0), erratic = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 30));
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 16));

    const uint32_t count = g.ld32(linear + 4u);
    const uint32_t bytes = (((count << 5) >> 3) + 15u) >> 4 << 4;
    const uint32_t chain = frame.at(0) - bytes;
    const uint32_t none = 0xFFFFFFFFu;
    const auto pc = [&](uint32_t index) { return g.ld32(g.ld32(g.ld32(linear) + index * 4u) + 8u); };

    uint32_t chainEnd = none;
    for (uint32_t i = 0; i < count; ++i)
    {
        uint32_t probe = chainEnd;
        if (probe != none && static_cast<int32_t>(pc(i) - pc(probe)) < 0)
        {
            const uint32_t out = g.ld32(erratic);
            do
            {
                const uint32_t n = g.ld32(erratic + 4u);
                const uint32_t moved = g.ld32(g.ld32(linear) + probe * 4u);
                const uint32_t next = g.ld32(chain + probe * 4u);
                g.st32(out + n * 4u, moved);
                g.st32(erratic + 4u, n + 1u);
                g.st32(g.ld32(linear) + probe * 4u, 0u);
                probe = next;
            } while (probe != none && static_cast<int32_t>(pc(i) - pc(probe)) < 0);
        }
        g.st32(chain + i * 4u, probe);
        chainEnd = i;
    }

    uint32_t kept = 0;
    const uint32_t array = g.ld32(linear);
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t f = g.ld32(array + i * 4u);
        if (f != 0)
            g.st32(array + kept++ * 4u, f);
    }
    g.st32(linear + 4u, kept);
    ret(ctx, count * 4u);
}
