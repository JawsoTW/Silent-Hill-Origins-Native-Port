// 0x2F3D08 LookupPath (dev, path, entryOut, clusterOut, slotOut) (memory card file system): reads the device's root entry
// (0x2F2958(dev, buf, the device's +0x3C root cluster from 0x686340 + dev * 0x184, 0)), which must be "." (else 0x81019002);
// the path "/" copies it out (0x200 bytes, entryOut not checked) and gives 0x81010011; else each "/" part (0x2F1EF0, a
// strtok) is looked up in the entry before it (FindDirEntry 0x2F3A90); a directory flag 0x2000 gives 0x8101000D; a
// missing middle part 0x81019FFF (other errors as they are); for the last part a found entry is copied out with its slot
// and the parent's cluster (0x81010011), a missing one gives the parent entry, slot 0 and 0x81010002
#include "decomp_d.h"

PS2X_DECOMP(0x2F3D08, LookupPath, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x4D0);
    const uint32_t dev = arg(ctx, 0), path = arg(ctx, 1), entryOut = arg(ctx, 2);
    g.st32(frame.at(0x424), arg(ctx, 3));
    g.st32(frame.at(0x428), arg(ctx, 4));
    const uint32_t entry = frame.at(0), parent = frame.at(0x200), part = frame.at(0x400), slot = frame.at(0x420);
    auto copyEntry = [&](uint32_t dst, uint32_t src) {
        for (uint32_t i = 0; i < 0x200; ++i)
            g.st8(dst + i, g.ld8(src + i));
    };
    const uint32_t root = g.ld32(0x686340u + dev * 0x184 + 0x3C);
    const uint32_t err = jal(rdram, ctx, runtime, 0x2F2958u, {dev, entry, root, 0});
    if (err != 0)
    {
        ret(ctx, err);
        return;
    }
    // the root entry is named "."
    if (jal(rdram, ctx, runtime, 0x312AE0u, {frame.at(0x40)}) >= 0x20 ||
        jal(rdram, ctx, runtime, 0x31287Cu, {frame.at(0x40), 0x6B0140u}) != 0)
    {
        ret(ctx, 0x81019002u);
        return;
    }
    if (jal(rdram, ctx, runtime, 0x31287Cu, {path, 0x6B0158u}) == 0) // the path "/"
    {
        copyEntry(entryOut, entry);
        ret(ctx, 0x81010011u);
        return;
    }
    uint32_t next = jal(rdram, ctx, runtime, 0x2F1EF0u, {path, 0x6B0158u});
    for (;;)
    {
        jal(rdram, ctx, runtime, 0x3129C8u, {part, next});
        setReg(ctx, 6, 0x6B0000u);
        next = jal(rdram, ctx, runtime, 0x2F1EF0u, {0, 0x6B0158u});
        const bool last = next == 0;
        copyEntry(parent, entry);
        setReg(ctx, 8, g.ld32(frame.at(0x210)));
        setReg(ctx, 9, g.ld32(frame.at(0x204)));
        const uint32_t found = jal(rdram, ctx, runtime, 0x2F3A90u, {dev, entry, slot, part});
        if ((g.ld16(entry) & 0x2000) != 0)
        {
            ret(ctx, 0x8101000Du);
            return;
        }
        if (!last)
        {
            if (found == 0)
                continue;
            ret(ctx, found == 0x81010002u ? 0x81019FFFu : found);
            return;
        }
        if (found == 0)
        {
            if (entryOut != 0)
                copyEntry(entryOut, entry);
            const uint32_t slotOut = g.ld32(frame.at(0x428));
            if (slotOut != 0)
                g.st32(slotOut, g.ld32(slot));
            const uint32_t clusterOut = g.ld32(frame.at(0x424));
            if (clusterOut != 0)
                g.st32(clusterOut, g.ld32(frame.at(0x210)));
            ret(ctx, 0x81010011u);
            return;
        }
        if (found != 0x81010002u)
        {
            ret(ctx, found);
            return;
        }
        if (entryOut != 0)
            copyEntry(entryOut, parent);
        const uint32_t slotOut = g.ld32(frame.at(0x428));
        if (slotOut != 0)
            g.st32(slotOut, 0);
        const uint32_t clusterOut = g.ld32(frame.at(0x424));
        if (clusterOut != 0)
            g.st32(clusterOut, g.ld32(frame.at(0x210)));
        ret(ctx, 0x81010002u);
        return;
    }
}
