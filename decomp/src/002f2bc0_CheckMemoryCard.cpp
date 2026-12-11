// 0x2F2BC0 CheckMemoryCard (port, info): checks the memory card in port (0 / 1). info (3 words, may be 0) gets type, formatted, free.
// Card state 0x71B748 + port*0x898 (+0x888 changed, +0x88C formatted, +0x808 current directory), superblock 0x686340 +
// port*0x184. When the card is new or changed: reads its superblock, checks "Sony PS2 Memory Card Format" and version
// 1.1 or later, sets up the cluster tables, counts the free clusters, and looks for "." and ".." in the root directory.
// Returns 0, 0x81019003 (a new card), the directory reader's error, or 0x81010013 / 0x6F / 0x86 / 0x2F (no card, unreadable,
// too old, unformatted)
#include "decomp_d.h"

PS2X_DECOMP(0x2F2BC0, CheckMemoryCard, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x2C0);
    const uint32_t sp = frame.at(0);
    const uint32_t port = arg(ctx, 0), info = arg(ctx, 1);
    const uint32_t super = 0x686340u + port * 0x184;        // the card's superblock
    const uint32_t card = 0x71B748u + port * 0x898;         // the card's state
    const uint32_t entry = sp + 0x10;                       // a directory entry (+0 mode, +0x40 name)
    const uint32_t error = sp + 0x210;

    if (jal(rdram, ctx, runtime, 0x2F7DE8u, {port}) == 0)
    {
        ret(ctx, 0x81010013u);
        return;
    }
    if (info != 0)
    {
        g.st32(info + 4, 0);
        g.st32(info + 0, 0);
        g.st32(info + 8, 0);
    }
    const uint32_t state = jal(rdram, ctx, runtime, 0x2F6538u, {port});
    if (state == 0)
    {
        ret(ctx, 0x81010013u);
        return;
    }
    if (state == 2) // another card was put in
    {
        jal(rdram, ctx, runtime, 0x2F7560u, {port});
        g.st32(card + 0x888, 1);
    }
    if (g.ld32(card + 0x888) != 0)
    {
        if (jal(rdram, ctx, runtime, 0x2F6518u, {port, sp}) == 0 || g.ld32(sp) == 0)
        {
            ret(ctx, 0x8101006Fu);
            return;
        }
        g.st32(card + 0x894, 0);
        g.st32(card + 0x800, 0xFFFFFFFFu);
        g.st32(card + 0x804, 0xFFFFFFFFu);
        g.st32(card + 0x890, 0);
        g.st8(card + 0x808, g.ld8(0x6B0158u)); // current directory "/"
        g.st8(card + 0x809, g.ld8(0x6B0159u));
        if (jal(rdram, ctx, runtime, 0x2F6578u, {port}) == 0) // read the superblock
        {
            ret(ctx, 0x8101006Fu);
            return;
        }
        if (info != 0)
            g.st32(info, 2);
        if (jal(rdram, ctx, runtime, 0x312DE0u, {super, 0x6B0160u, 0x1B}) != 0) // "Sony PS2 Memory Card Format"
        {
            if (info != 0)
                g.st32(info + 4, 0);
            ret(ctx, 0x8101002Fu);
            return;
        }
        const int32_t version = (static_cast<int8_t>(g.ld8(super + 0x1C)) - '0') * 10 + static_cast<int8_t>(g.ld8(super + 0x1E)) - '0';
        if (version < 11)
        {
            ret(ctx, 0x81010086u);
            return;
        }
        jal(rdram, ctx, runtime, 0x2F2B68u, {port, super});
        jal(rdram, ctx, runtime, 0x2F7220u, {port, g.ld32(super + 0x44), g.ld32(super + 0x40)}); // the backup blocks
        jal(rdram, ctx, runtime, 0x2F7728u, {port});
        const int32_t clusters = static_cast<int32_t>(g.ld32(super + 0x30));
        const int32_t mark = (clusters / 1000) * 1000 + 1;
        int32_t freeClusters = 0;
        uint32_t cluster = g.ld32(super + 0x34);
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(super + 0x38)); ++i, ++cluster)
        {
            if (freeClusters == mark)
                g.st32(super + 0x170, cluster - g.ld32(super + 0x34));
            if (jal(rdram, ctx, runtime, 0x2F6E00u, {port, cluster}) == 0)
                ++freeClusters;
        }
        // the root directory must start with "." and ".."
        for (uint32_t index = 0; index < 2; ++index)
        {
            const uint32_t r = jal(rdram, ctx, runtime, 0x2F2958u, {port, entry, g.ld32(super + 0x3C), index});
            g.st32(error, r);
            if (r != 0)
            {
                ret(ctx, r);
                return;
            }
            if ((g.ld16(entry) & 0x8000) == 0 ||
                jal(rdram, ctx, runtime, 0x31287Cu, {entry + 0x40, index == 0 ? 0x6B0140u : 0x6B0148u}) != 0) // "." / ".."
            {
                ret(ctx, 0x8101002Fu);
                return;
            }
        }
        g.st32(card + 0x88C, 1);
    }
    if (g.ld32(card + 0x88C) == 0)
    {
        ret(ctx, 0x8101002Fu);
        return;
    }
    if (info != 0)
    {
        const uint32_t freeSpace = jal(rdram, ctx, runtime, 0x2F2880u, {port, error});
        if (g.ld32(error) != 0)
        {
            ret(ctx, g.ld32(error));
            return;
        }
        g.st32(info, 2);
        g.st32(info + 4, g.ld32(card + 0x88C));
        g.st32(info + 8, freeSpace);
    }
    if (g.ld32(card + 0x888) != 0)
    {
        g.st32(card + 0x888, 0);
        ret(ctx, 0x81019003u);
        return;
    }
    ret(ctx, 0);
}
