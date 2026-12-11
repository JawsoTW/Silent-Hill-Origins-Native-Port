// 0x2F52B8 WriteMemoryCardFile (port, name, data, offset, size): writes size bytes of data at offset into the memory card file name.
// Finds the file's directory entry (on the stack: +0 mode, +4 length, +0x10 first cluster, +0x19 modified time, +0x60 busy) and
// checks it is a writable plain file and offset is inside it; makes sure enough free clusters exist; gives an empty file its
// first cluster; then walks the cluster chain (1 KB clusters through the buffer 0x71C880), reading a cluster first when only
// part of it changes and adding clusters to the chain as needed. Finally stamps the entry modified (mode | 0x80, the time)
// and writes it back. Returns size, or an error (0x81010002 / 0D / 16 / 1C / 6F, 0x81019002, or a callee's)
#include "decomp_d.h"

PS2X_DECOMP(0x2F52B8, WriteMemoryCardFile, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x350);
    const uint32_t sp = frame.at(0);
    const uint32_t port = arg(ctx, 0), name = arg(ctx, 1), data = arg(ctx, 2);
    const int32_t offset = static_cast<int32_t>(arg(ctx, 3)), size = static_cast<int32_t>(arg(ctx, 4));
    const uint32_t entry = sp;            // the file's directory entry
    const uint32_t clock = sp + 0x280;    // the time: BCD second +1, minute +2, hour +3, day +5, month +6, year +7
    const uint32_t dirInfo = sp + 0x200;
    const uint32_t error = sp + 0x298, status = sp + 0x29C;
    const uint32_t clusterBuf = 0x71C880u;

    auto fail = [&](uint32_t code) { ret(ctx, code); };
    uint32_t r = jal(rdram, ctx, runtime, 0x2F3988u, {port});
    g.st32(error, r);
    if (r != 0)
        return fail(r);
    r = jal(rdram, ctx, runtime, 0x2F3A30u, {port, name, dirInfo});
    g.st32(error, r);
    if (r != 0)
        return fail(r);
    r = jal(rdram, ctx, runtime, 0x2F3D08u, {port, dirInfo, entry, sp + 0x290, sp + 0x294});
    g.st32(error, r);
    if (r != 0x81010011u) // anything but "found"
        return fail(r);

    const uint32_t mode = g.ld16(entry);
    if (g.ld8(entry + 0x60) != 0 || ((mode & 0xF000) != 0x8000 && (mode & 0xF000) != 0xA000) ||
        ((mode & 0xF00) != 0x400 && (mode & 0xF00) != 0))
        return fail(0x81019002u);
    if ((mode & 2) == 0)
        return fail(0x8101000Du); // not writable
    if ((mode & 0x20) != 0)
        return fail(0x81010002u);
    if (static_cast<int32_t>(g.ld32(entry + 4)) < offset)
        return fail(0x81010016u);
    const int32_t clustersNeeded = (offset + size + 0x3FF) / 0x400;
    const int32_t clustersHeld = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2F2AD8u, {port, g.ld32(entry + 0x10)}));
    if (clustersHeld < 0)
        return fail(static_cast<uint32_t>(clustersHeld));
    if (clustersHeld < clustersNeeded)
    {
        const int32_t freeClusters = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2F2880u, {port, error}));
        if (g.ld32(error) != 0)
            return fail(g.ld32(error));
        if (freeClusters < clustersNeeded - clustersHeld)
            return fail(0x8101001Cu); // card full
    }

    auto bcd = [&](uint32_t at) { const uint32_t b = g.ld8(at); return (b >> 4) * 10 + (b & 15); };
    auto stamp = [&] {
        g.st16(entry + 0x1E, bcd(clock + 7) + 2000);
        g.st8(entry + 0x1D, bcd(clock + 6));
        g.st8(entry + 0x1C, bcd(clock + 5));
        g.st8(entry + 0x1B, bcd(clock + 3));
        g.st8(entry + 0x1A, bcd(clock + 2));
        g.st8(entry + 0x19, bcd(clock + 1));
    };
    if (g.ld32(entry + 0x10) == 0xFFFFFFFFu) // an empty file: give it its first cluster
    {
        const uint32_t first = jal(rdram, ctx, runtime, 0x2F2750u, {port, error});
        if (g.ld32(error) != 0)
            return fail(g.ld32(error));
        jal(rdram, ctx, runtime, 0x2F2620u, {port, first, 0xFFFFFFFFu, error}); // end of the chain
        if (g.ld32(error) != 0)
            return fail(g.ld32(error));
        jal(rdram, ctx, runtime, 0x2F7860u, {port, clock});
        // the game compares the length with s5 here before ever setting it (so with its caller's s5)
        const uint64_t callerS5 = reg64(ctx, 21);
        if (static_cast<int64_t>(static_cast<int32_t>(g.ld32(entry + 4))) < static_cast<int64_t>(callerS5))
            g.st32(entry + 4, static_cast<uint32_t>(callerS5));
        g.st32(entry + 0x10, first);
        stamp();
        r = jal(rdram, ctx, runtime, 0x2F4158u, {port, entry, g.ld32(sp + 0x290), g.ld32(sp + 0x294)});
        g.st32(error, r);
        if (r != 0)
            return fail(r);
        r = jal(rdram, ctx, runtime, 0x2F23C8u, {port});
        g.st32(status, r);
        if (r == 0)
            return fail(0x8101006Fu);
        r = jal(rdram, ctx, runtime, 0x2F6830u, {port});
        g.st32(status, r);
        if (r == 0)
            return fail(0x8101006Fu);
    }

    g.st32(sp + 0x2A0, static_cast<uint32_t>(size));
    uint32_t cluster = g.ld32(entry + 0x10);
    uint32_t from = data;
    int32_t position = offset, skip = offset, left = size;
    for (;;)
    {
        const uint32_t current = cluster;
        if (skip < 0x400) // the write reaches this cluster
        {
            if (skip > 0 || (skip + left < 0x400 && position < static_cast<int32_t>(g.ld32(entry + 4))))
            {
                // only part of the cluster changes: read it first
                r = jal(rdram, ctx, runtime, 0x2F6D78u, {port, clusterBuf, cluster, 1});
                g.st32(status, r);
                if (r == 0)
                    return fail(0x8101006Fu);
            }
            const int32_t room = 0x400 - skip;
            if (room < left)
            {
                jal(rdram, ctx, runtime, 0x1D7F70u, {clusterBuf + skip, from, static_cast<uint32_t>(room)}); // memcpy
                r = jal(rdram, ctx, runtime, 0x2F6D98u, {port, clusterBuf, cluster, 1});
                g.st32(status, r);
                if (r == 0)
                    return fail(0x8101006Fu);
                position += room;
                left -= room;
                from += room;
                skip = 0;
            }
            else
            {
                jal(rdram, ctx, runtime, 0x1D7F70u, {clusterBuf + skip, from, static_cast<uint32_t>(left)});
                r = jal(rdram, ctx, runtime, 0x2F6D98u, {port, clusterBuf, cluster, 1});
                g.st32(status, r);
                if (r == 0)
                    return fail(0x8101006Fu);
                position += left;
                jal(rdram, ctx, runtime, 0x2F7860u, {port, clock});
                if (static_cast<int32_t>(g.ld32(entry + 4)) < position)
                    g.st32(entry + 4, static_cast<uint32_t>(position));
                break;
            }
        }
        uint32_t next = jal(rdram, ctx, runtime, 0x2F2570u, {port, current, status});
        if (g.ld32(status) != 0)
            return fail(g.ld32(status));
        if (next == 0xFFFFFFFFu) // the end of the chain: add a cluster
        {
            next = jal(rdram, ctx, runtime, 0x2F2750u, {port, error});
            if (g.ld32(error) != 0)
                return fail(g.ld32(error));
            jal(rdram, ctx, runtime, 0x2F2620u, {port, next, 0xFFFFFFFFu, error});
            if (g.ld32(error) != 0)
                return fail(g.ld32(error));
            jal(rdram, ctx, runtime, 0x2F2620u, {port, current, next | 0x80000000u, error});
            if (g.ld32(error) != 0)
                return fail(g.ld32(error));
        }
        if (skip != 0)
            skip -= 0x400;
        cluster = next & 0x7FFFFFFFu;
    }

    g.st16(entry, g.ld16(entry) | 0x80); // modified
    stamp();
    r = jal(rdram, ctx, runtime, 0x2F4158u, {port, entry, g.ld32(sp + 0x290), g.ld32(sp + 0x294)});
    g.st32(error, r);
    if (r != 0)
        return fail(r);
    r = jal(rdram, ctx, runtime, 0x2F4900u, {port, g.ld32(sp + 0x290), clock});
    g.st32(error, r);
    if (r != 0)
        return fail(r);
    r = jal(rdram, ctx, runtime, 0x2F23C8u, {port});
    g.st32(status, r);
    if (r == 0)
        return fail(0x8101006Fu);
    r = jal(rdram, ctx, runtime, 0x2F6830u, {port});
    g.st32(status, r);
    ret(ctx, r != 0 ? g.ld32(sp + 0x2A0) : 0x8101006Fu);
}
