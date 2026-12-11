// 0x2F2F58 FormatMemoryCard (port): formats the memory card in port. Resets the card state (0x71B748 + port*0x898: +0 / +0x400 the
// indirect and FAT cluster buffers, +0x808 current directory) and builds a new superblock (0x686340 + port*0x184) from the
// card's geometry (on the stack: page size, pages per block, pages): "Sony PS2 Memory Card Format 1.2.0.0", 1 KB clusters,
// the two backup blocks (the last good blocks), the indirect FAT cluster list (+0x50), FAT clusters all free (-1), the
// allocatable clusters (bad ones marked 0xFFFFFFFD), then the root directory ("." and "..") in its first cluster. Writes it
// all back and checks the card again (0x2F2BC0). Returns 0, 0x81019001 (too few good clusters), 0x81010013 / 0x6F (no card,
// card error), or a callee's error
#include "decomp_d.h"

PS2X_DECOMP(0x2F2F58, FormatMemoryCard, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xE0);
    const uint32_t sp = frame.at(0);
    const uint32_t port = arg(ctx, 0);
    const uint32_t super = 0x686340u + port * 0x184; // the superblock
    const uint32_t card = 0x71B748u + port * 0x898;  // the card state
    const uint32_t ifcList = super + 0x50;           // indirect FAT clusters
    const uint32_t error = sp + 0x30;
    const uint32_t clock = sp + 0x10;                // BCD second +1, minute +2, hour +3, day +5, month +6, year +7
    const uint32_t dirBuf = 0x71C880u;               // one cluster: two directory entries of 0x200
    const uint32_t kCardError = 0x8101006Fu;

    if (jal(rdram, ctx, runtime, 0x2F7DE8u, {port}) == 0)
    {
        ret(ctx, 0x81010013u);
        return;
    }
    g.st32(card + 0x894, 0);
    g.st32(card + 0x800, 0xFFFFFFFFu);
    g.st32(card + 0x804, 0xFFFFFFFFu);
    g.st32(card + 0x890, 0);
    g.st8(card + 0x808, g.ld8(0x6B0158u)); // current directory "/"
    g.st8(card + 0x809, g.ld8(0x6B0159u));
    if (jal(rdram, ctx, runtime, 0x2F6518u, {port, sp}) == 0 || jal(rdram, ctx, runtime, 0x2F6578u, {port}) == 0)
    {
        ret(ctx, kCardError);
        return;
    }
    if (jal(rdram, ctx, runtime, 0x312DE0u, {super, 0x6B0160u, 0x1B}) != 0) // never formatted: no bad blocks known
    {
        for (int32_t i = 31; i >= 0; --i)
            g.st32(super + 0xD0 + i * 4, 0xFFFFFFFFu);
        if (jal(rdram, ctx, runtime, 0x2F6E48u, {port, sp, super + 0xD0}) == 0)
        {
            ret(ctx, kCardError);
            return;
        }
    }

    // the superblock
    jal(rdram, ctx, runtime, 0x3124F4u, {super, 0, 0x28}); // memset
    for (uint32_t i = 0; i < 0x1C; ++i)
        g.st8(super + i, g.ld8(0x6B0160u + i)); // "Sony PS2 Memory Card Format"
    jal(rdram, ctx, runtime, 0x3125ACu, {super, 0x6B0180u}); // strcat " 1.2.0.0"
    // div: PS2RECOMP-QUIRK: by 0 gives lo = dividend < 0 ? 1 : -1 (divu: 0xFFFFFFFF), and the game's break 7 goes to
    // handleBreak and the game keeps going; on the PS2 the break traps first (the divisions without a break are undefined there).
    const uint32_t pageSize = g.ld32(sp);
    const uint32_t pagesPerCluster = divLo(ctx, 0x400, pageSize);
    if (pageSize == 0)
        divZeroBreak(rdram, ctx, runtime);
    g.st16(super + 0x28, g.ld16(sp));
    g.st16(super + 0x2E, 0xFF00);
    g.st16(super + 0x2C, g.ld16(sp + 4));
    g.st16(super + 0x2A, pagesPerCluster);
    const uint32_t clusters = divLo(ctx, g.ld32(sp + 8), pagesPerCluster & 0xFFFF);
    g.st32(super + 0x154, 0x400);
    g.st8(super + 0x150, 2);
    g.st8(super + 0x151, 0x2B);
    g.st32(super + 0x158, 0x100);
    g.st32(super + 0x3C, 0);
    g.st32(super + 0x48, 0);
    g.st32(super + 0x4C, 0);
    g.st32(super + 0x170, 0);
    const uint32_t clustersPerBlock = divuLo(ctx, g.ld16(super + 0x2C), g.ld16(super + 0x2A));
    g.st32(super + 0x30, clusters);
    g.st32(super + 0x180, 0xFFFFFFFFu);
    g.st32(super + 0x164, 0);
    g.st32(super + 0x168, 0);
    g.st32(super + 0x16C, 0);
    g.st32(super + 0x174, 0xFFFFFFFFu);
    g.st32(super + 0x178, 0xFFFFFFFFu);
    g.st32(super + 0x17C, 0xFFFFFFFFu);
    const uint32_t blocks = divLo(ctx, g.ld32(sp + 8), g.ld32(sp + 4));
    g.st32(super + 0x15C, clustersPerBlock);
    // the backup blocks: the last two good blocks
    g.st32(super + 0x40, blocks - 1);
    while (jal(rdram, ctx, runtime, 0x2F6DB8u, {port, g.ld32(super + 0x40)}) != 0)
        g.st32(super + 0x40, g.ld32(super + 0x40) - 1);
    g.st32(super + 0x44, g.ld32(super + 0x40) - 1);
    while (jal(rdram, ctx, runtime, 0x2F6DB8u, {port, g.ld32(super + 0x44)}) != 0)
        g.st32(super + 0x44, g.ld32(super + 0x44) - 1);
    jal(rdram, ctx, runtime, 0x2F7220u, {port, g.ld32(super + 0x44), g.ld32(super + 0x40)});

    // how many FAT clusters (1 KB of 4-byte entries) and indirect FAT clusters; the first cluster after block 0
    const auto kilo = [](uint32_t bytes) { return static_cast<int32_t>(bytes) / 1024; };
    int32_t fatClusters = kilo(g.ld32(super + 0x30) * 4 - 1) + 1;
    const uint32_t blockBytes = g.ld32(sp + 4) * g.ld32(sp);
    int32_t ifcClusters = kilo(static_cast<uint32_t>(fatClusters) * 4 - 1) + 1;
    uint32_t cluster = static_cast<uint32_t>(kilo(blockBytes));
    if (ifcClusters > 0x20)
    {
        ifcClusters = 0x20;
        fatClusters = 0x2000;
    }
    jal(rdram, ctx, runtime, 0x3124F4u, {ifcList, 0, 0x80});
    for (int32_t i = 0; i < ifcClusters; ++i, ++cluster) // the first good clusters hold the indirect FAT
    {
        uint32_t bad;
        do
        {
            bad = jal(rdram, ctx, runtime, 0x2F6E00u, {port, cluster});
            if (bad == 1)
                ++cluster;
        } while (bad != 0);
        g.st32(ifcList + i * 4, cluster);
    }

    // the FAT clusters, every entry free; their numbers go in the indirect FAT clusters (256 each)
    for (uint32_t i = 0; i < 0x400; i += 4)
        g.st32(card + i, 0xFFFFFFFFu);
    for (uint32_t i = 0; i < 0x400; i += 4)
        g.st32(card + 0x400 + i, 0xFFFFFFFFu);
    uint32_t filled = 0, ifcIndex = 0;
    for (int32_t left = fatClusters - 1; left >= 0; --left, ++cluster)
    {
        while (jal(rdram, ctx, runtime, 0x2F6E00u, {port, cluster}) != 0)
            ++cluster;
        if (jal(rdram, ctx, runtime, 0x2F67F0u, {port, card + 0x400, cluster, 1}) == 0)
        {
            ret(ctx, kCardError);
            return;
        }
        g.st32(card + filled * 4, cluster);
        ++filled;
        if (filled >= 0x100 || left == 0)
        {
            if (jal(rdram, ctx, runtime, 0x2F67F0u, {port, card, g.ld32(ifcList + ifcIndex * 4), 1}) == 0)
            {
                ret(ctx, kCardError);
                return;
            }
            ++ifcIndex;
            for (uint32_t i = 0; i < 0x400; i += 4)
                g.st32(card + i, 0xFFFFFFFFu);
            filled = 0;
        }
    }

    // the allocatable clusters: up to the second backup block; bad ones marked, the rest free
    uint32_t pagesPerCluster16 = g.ld16(super + 0x2A);
    g.st32(super + 0x34, cluster);
    if (pagesPerCluster16 == 0)
        divZeroBreak(rdram, ctx, runtime);
    const int32_t mark = static_cast<int32_t>(g.ld32(super + 0x30)) / 1000 * 1000 + 1;
    g.st32(super + 0x38, divLo(ctx, g.ld32(super + 0x44) * g.ld16(super + 0x2C), pagesPerCluster16) - cluster);
    int32_t good = 0;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(super + 0x38)); ++i, ++cluster)
    {
        if (good == mark)
            g.st32(super + 0x170, cluster - g.ld32(super + 0x34));
        if (jal(rdram, ctx, runtime, 0x2F6E00u, {port, cluster}) == 1)
        {
            jal(rdram, ctx, runtime, 0x2F2620u, {port, static_cast<uint32_t>(i), 0xFFFFFFFDu, error}); // bad
            if (g.ld32(error) != 0)
            {
                ret(ctx, g.ld32(error));
                return;
            }
        }
        else
        {
            if (good == 0)
                g.st32(super + 0x34, cluster);
            jal(rdram, ctx, runtime, 0x2F2620u, {port, static_cast<uint32_t>(i), 0x7FFFFFFFu, error}); // free
            ++good;
            if (g.ld32(error) != 0)
            {
                ret(ctx, g.ld32(error));
                return;
            }
        }
    }
    if (good < mark)
    {
        ret(ctx, 0x81019001u);
        return;
    }
    pagesPerCluster16 = g.ld16(super + 0x2A);
    if (pagesPerCluster16 == 0)
        divZeroBreak(rdram, ctx, runtime);
    g.st32(super + 0x38, divLo(ctx, g.ld32(super + 0x44) * g.ld16(super + 0x2C), pagesPerCluster16) - g.ld32(super + 0x34));
    const uint32_t root = jal(rdram, ctx, runtime, 0x2F2750u, {port, error}); // the root directory's cluster
    if (g.ld32(error) != 0)
    {
        ret(ctx, g.ld32(error));
        return;
    }
    if (root != 0)
    {
        jal(rdram, ctx, runtime, 0x323AF0u, {0x6B0190u, root}); // printf: the root is not the first cluster
        ret(ctx, 0x81019001u);
        return;
    }

    // the root directory: "." and ".."
    jal(rdram, ctx, runtime, 0x2F7860u, {port, clock});
    const auto bcd = [&](uint32_t at) { const uint32_t b = g.ld8(at); return (b >> 4) * 10 + (b & 15); };
    const auto dirEntry = [&](uint32_t e, uint32_t mode, uint32_t length, uint32_t name, uint32_t nameBytes) {
        g.st16(e, mode);
        g.st32(e + 4, length);
        g.st16(e + 0xE, bcd(clock + 7) + 2000); // created
        g.st8(e + 0xD, bcd(clock + 6));
        g.st8(e + 0xC, bcd(clock + 5));
        g.st8(e + 0xB, bcd(clock + 3));
        g.st8(e + 0xA, bcd(clock + 2));
        g.st8(e + 9, bcd(clock + 1));
        g.st16(e + 2, 0);
        g.st8(e + 8, 0);
        g.st32(e + 0x10, 0);
        g.st32(e + 0x14, 0);
        g.st64(e + 0x18, g.ld64(e + 8)); // modified = created
        g.st32(e + 0x20, 0);
        for (uint32_t i = 0; i < nameBytes; ++i)
            g.st8(e + 0x40 + i, g.ld8(name + i));
    };
    jal(rdram, ctx, runtime, 0x3124F4u, {dirBuf, 0, 0x200});
    dirEntry(dirBuf, 0x8427, 2, 0x6B0140u, 2);
    jal(rdram, ctx, runtime, 0x3124F4u, {dirBuf + 0x200, 0, 0x200});
    dirEntry(dirBuf + 0x200, 0xA426, 0, 0x6B0148u, 3);
    if (jal(rdram, ctx, runtime, 0x2F6D98u, {port, dirBuf, 0, 1}) == 0)
    {
        ret(ctx, kCardError);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F2620u, {port, 0, 0xFFFFFFFFu, error}); // the root's chain ends
    if (g.ld32(error) != 0)
    {
        ret(ctx, g.ld32(error));
        return;
    }
    if (jal(rdram, ctx, runtime, 0x2F6830u, {port}) == 0 || jal(rdram, ctx, runtime, 0x2F23C8u, {port}) == 0 ||
        jal(rdram, ctx, runtime, 0x2F6690u, {port}) == 0)
    {
        ret(ctx, kCardError);
        return;
    }
    g.st32(card + 0x888, 1);
    uint32_t r = jal(rdram, ctx, runtime, 0x2F2BC0u, {port, 0}); // check it again
    g.st32(error, r);
    if (r == 0x81019003u) // "a new card" is what a fresh format gives
    {
        g.st32(error, 0);
        r = 0;
    }
    ret(ctx, r);
}
