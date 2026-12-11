// 0x2F5BF0 ListDirectory (dev, path, skip, max, table, countOut) (memory card file system, like sceMcGetDir): the path
// (checked by 0x2F7DE8, error 0x81010013; the device mounted at 0x71B748 + dev * 0x898 + 0x88C, else 0x8101006F; made whole
// by 0x2F2058, "/" alone is error 0x81010016) is split at its last "/" into a directory and a name pattern; the directory
// (LookupPath 0x2F3D08, flag 0x20 or error 0x81010014) must start with "." and ".." (else 0x81019002); its entries, cluster
// by cluster (0x2F6D78 into 0x71C880, the chain by 0x2F25B8) and two to a cluster, are matched against the pattern
// (0x2F1D70; hidden ones, flag 0x2000, left out); after skip matches each one fills a 0x38-byte table row (times +8 / +0x18,
// size +4, flags, name) until max rows; the root's first cluster (only "." and "..") is passed over; the row count goes
// to countOut and 0 is returned
#include "decomp_d.h"

PS2X_DECOMP(0x2F5BF0, ListDirectory, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x600);
    const uint32_t dev = arg(ctx, 0), path = arg(ctx, 1), countOut = arg(ctx, 5);
    uint32_t skip = arg(ctx, 2), table = arg(ctx, 4);
    const int32_t max = static_cast<int32_t>(arg(ctx, 3));
    const uint32_t whole = frame.at(0), dirPath = frame.at(0x80), pattern = frame.at(0x100);
    const uint32_t slotCopy = frame.at(0x140), name = frame.at(0x180), dir = frame.at(0x340), err = frame.at(0x540);
    const uint32_t buffer = 0x71C880u;
    g.st32(frame.at(0x544), static_cast<uint32_t>(max));
    g.st32(frame.at(0x548), countOut);
    g.st32(frame.at(0x54C), 0);
    auto copyEntry = [&](uint32_t dst, uint32_t src) {
        for (uint32_t i = 0; i < 0x200; ++i)
            g.st8(dst + i, g.ld8(src + i));
    };
    auto ld64any = [&](uint32_t at) { // a doubleword at any alignment (ldl / ldr)
        uint64_t v = 0;
        for (uint32_t i = 0; i < 8; ++i)
            v |= static_cast<uint64_t>(g.ld8(at + i)) << (i * 8);
        return v;
    };
    auto finish = [&](uint32_t rows) {
        if (countOut != 0)
            g.st32(countOut, rows);
        ret(ctx, 0);
    };
    if (jal(rdram, ctx, runtime, 0x2F7DE8u) == 0)
    {
        ret(ctx, 0x81010013u);
        return;
    }
    if (g.ld32(0x71B748u + dev * 0x898 + 0x88C) == 0)
    {
        ret(ctx, 0x8101006Fu);
        return;
    }
    if (jal(rdram, ctx, runtime, 0x2F2058u, {dev, path, whole}) == 0 ||
        jal(rdram, ctx, runtime, 0x31287Cu, {whole, 0x6B0158u}) == 0)
    {
        ret(ctx, 0x81010016u);
        return;
    }
    // split at the last "/": the directory and the name pattern
    jal(rdram, ctx, runtime, 0x3129C8u, {dirPath, whole});
    g.st8(jal(rdram, ctx, runtime, 0x317420u, {dirPath, 0x2F}), 0);
    g.st32(frame.at(0x550), pattern);
    const uint32_t dirLength = jal(rdram, ctx, runtime, 0x312AE0u, {dirPath});
    jal(rdram, ctx, runtime, 0x3129C8u, {g.ld32(frame.at(0x550)), dirPath + dirLength + 1});
    const bool root = jal(rdram, ctx, runtime, 0x312AE0u, {dirPath}) == 0;
    setReg(ctx, 8, 0);
    const uint32_t found = jal(rdram, ctx, runtime, 0x2F3D08u, {dev, root ? 0x6B0158u : dirPath, dir, 0});
    g.st32(err, found);
    if (found != 0x81010011u)
    {
        ret(ctx, found);
        return;
    }
    if ((g.ld16(dir) & 0x20) == 0)
    {
        ret(ctx, 0x81010014u);
        return;
    }
    g.st32(frame.at(0x554), slotCopy);
    // the directory starts with "." and ".."
    auto readSlot = [&](uint32_t index) {
        const uint32_t r = jal(rdram, ctx, runtime, 0x2F2958u, {dev, g.ld32(frame.at(0x554)), g.ld32(dir + 0x10), index});
        g.st32(err, r);
        if (r == 0)
            return true;
        if (r == 0x81010002u)
        {
            g.st32(err, 0x81019002u);
            ret(ctx, 0x81019002u);
        }
        else
            ret(ctx, r);
        return false;
    };
    if (!readSlot(0))
        return;
    if ((g.ld16(slotCopy) & 0x8000) == 0)
    {
        ret(ctx, 0x81019002u);
        return;
    }
    setReg(ctx, 6, 0x6B0000u);
    if (jal(rdram, ctx, runtime, 0x31287Cu, {name, 0x6B0140u}) != 0)
    {
        ret(ctx, 0x81019002u);
        return;
    }
    if (!readSlot(1))
        return;
    if ((g.ld16(slotCopy) & 0x8000) == 0)
    {
        ret(ctx, 0x81019002u);
        return;
    }
    setReg(ctx, 7, 0x6B0000u);
    if (jal(rdram, ctx, runtime, 0x31287Cu, {name, 0x6B0148u}) != 0 || static_cast<int32_t>(g.ld32(dir + 4)) < 2)
    {
        ret(ctx, 0x81019002u);
        return;
    }
    uint32_t rows = 0;
    if (!(static_cast<int32_t>(skip) < static_cast<int32_t>(g.ld32(dir + 4))))
    {
        finish(0);
        return;
    }
    uint32_t cluster = g.ld32(dir + 0x10);
    // next cluster of the chain: false when done (the result is already set)
    auto nextCluster = [&]() {
        cluster = jal(rdram, ctx, runtime, 0x2F25B8u, {dev, cluster, err});
        const uint32_t e = g.ld32(err);
        if (e == 0x81010059u)
        {
            ret(ctx, 0x81019002u);
            return false;
        }
        if (e != 0)
        {
            ret(ctx, e);
            return false;
        }
        return true;
    };
    if (root)
    {
        // the root's first cluster holds only "." and ".."
        const uint32_t left = g.ld32(dir + 4) - 2;
        g.st32(dir + 4, left);
        if (left == 0)
        {
            finish(0);
            return;
        }
        if (!nextCluster())
            return;
    }
    while (g.ld32(dir + 4) != 0)
    {
        if (jal(rdram, ctx, runtime, 0x2F6D78u, {dev, buffer, cluster, 1}) == 0)
        {
            ret(ctx, 0x8101006Fu);
            return;
        }
        bool done = false;
        for (uint32_t i = 0; i < 2; ++i)
        {
            const uint32_t slot = buffer + i * 0x200;
            copyEntry(g.ld32(frame.at(0x554)), slot);
            setReg64(ctx, 9, g.ld64(slot + 0x1E0));
            setReg64(ctx, 5, g.ld64(slot + 0x1E8));
            setReg64(ctx, 6, g.ld64(slot + 0x1F0));
            setReg64(ctx, 7, g.ld64(slot + 0x1F8));
            const uint32_t flags = g.ld16(slotCopy);
            g.st8(name + 0x1F, 0);
            if ((flags & 0x8000) != 0 && (flags & 0x2000) == 0 &&
                jal(rdram, ctx, runtime, 0x2F1D70u, {name, g.ld32(frame.at(0x550))}) == 1)
            {
                if (skip != 0)
                    --skip;
                else
                {
                    setReg(ctx, 8, static_cast<uint32_t>(max));
                    if (table != 0 && max > 0)
                    {
                        // a row: created / modified times, size, flags and name
                        const uint32_t size = g.ld32(slotCopy + 4);
                        const uint32_t attr = g.ld16(slotCopy);
                        for (uint32_t k = 0; k < 8; ++k)
                            g.st8(table + k, g.ld8(slotCopy + 8 + k));
                        for (uint32_t k = 0; k < 8; ++k)
                            g.st8(table + 8 + k, g.ld8(slotCopy + 0x18 + k));
                        setReg64(ctx, 9, ld64any(slotCopy + 0x18));
                        g.st32(table + 0x10, size);
                        g.st16(table + 0x14, static_cast<uint16_t>(attr));
                        jal(rdram, ctx, runtime, 0x3129C8u, {table + 0x18, name});
                        setReg(ctx, 9, 0x6B0000u);
                        if (jal(rdram, ctx, runtime, 0x31287Cu, {name, 0x6B0140u}) == 0)
                            g.st16(table + 0x14, g.ld16(dir)); // "." gets the directory's own flags
                        jal(rdram, ctx, runtime, 0x31287Cu, {name, 0x6B0148u}); // its answer is not used
                        table += 0x38;
                    }
                    ++rows;
                    if (max > 0 && !(static_cast<int32_t>(rows) < max))
                    {
                        done = true;
                        break;
                    }
                }
            }
            const uint32_t left = g.ld32(dir + 4) - 1;
            g.st32(dir + 4, left);
            if (left == 0)
            {
                done = true;
                break;
            }
        }
        if (done)
            break;
        if (!nextCluster())
            return;
    }
    finish(rows);
}
