// 0x2F4430 AddDirEntry (dev, entry, cluster, skip, errOut) (memory card file system): writes the 0x200-byte entry into
// the directory starting at cluster: each cluster is read into the buffer 0x71C880 (0x2F6D78; failing: error 0x8101006F)
// and its two slots looked at; the "." slot is kept (its +0x10 / +0x14 name the directory's own entry); a free slot (flag
// 0x8000 clear), or the next used one once skip used slots are passed, gets the entry and the cluster is written back
// (0x2F6D98); at the end of the chain (0x2F2570 gives -1) a new cluster is taken (0x2F2750) and linked (0x2F2620) with the
// entry in its first slot (a directory may hold 0x14 entries unless it starts at cluster 0, error 0x81010017); then the
// directory's own entry (0x2F2958) gets one more in its count (+4) and is written (0x2F4158); returns the slot number, or
// -1 with errOut set (0x81019002 when there was no "." slot)
#include "decomp_d.h"

PS2X_DECOMP(0x2F4430, AddDirEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x4B0);
    const uint32_t dev = arg(ctx, 0), entry = arg(ctx, 1), errOut = arg(ctx, 4);
    uint32_t cluster = arg(ctx, 2);
    uint32_t skip = arg(ctx, 3);
    const uint32_t buffer = 0x71C880u, self = frame.at(0), dot = frame.at(0x200);
    g.st32(dot + 0x10, 0xFFFFFFFFu); // no "." slot seen yet
    const uint32_t fromRoot = cluster == 0 ? 1u : 0u;
    g.st32(frame.at(0x404), fromRoot);
    g.st32(frame.at(0x400), 0);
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
    auto fail = [&](uint32_t code) {
        g.st32(errOut, code);
        ret(ctx, 0xFFFFFFFFu);
    };
    // the directory's own entry gets one more in its count
    auto countUp = [&]() {
        const uint32_t err = jal(rdram, ctx, runtime, 0x2F2958u, {dev, self, g.ld32(dot + 0x10), g.ld32(dot + 0x14)});
        g.st32(errOut, err);
        if (err != 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        g.st32(self + 4, g.ld32(self + 4) + 1);
        const uint32_t err2 = jal(rdram, ctx, runtime, 0x2F4158u, {dev, self, g.ld32(dot + 0x10), g.ld32(dot + 0x14)});
        g.st32(errOut, err2);
        if (err2 != 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        g.st32(errOut, 0);
        ret(ctx, g.ld32(frame.at(0x400)));
    };
    for (;;)
    {
        if (jal(rdram, ctx, runtime, 0x2F6D78u, {dev, buffer, cluster, 1}) == 0)
        {
            fail(0x8101006Fu);
            return;
        }
        for (uint32_t i = 0; i < 2; ++i)
        {
            const uint32_t slot = buffer + i * 0x200;
            bool use = (g.ld16(slot) & 0x8000) == 0; // a free slot
            if (!use)
            {
                if (jal(rdram, ctx, runtime, 0x31287Cu, {slot + 0x40, 0x6B0140u}) == 0)
                {
                    copyEntry(dot, slot); // the "." slot
                    setReg64(ctx, 9, g.ld64(slot + 0x1E0));
                    setReg64(ctx, 5, g.ld64(slot + 0x1E8));
                    setReg64(ctx, 6, g.ld64(slot + 0x1F0));
                    setReg64(ctx, 7, g.ld64(slot + 0x1F8));
                }
                use = (g.ld16(slot) & 0x8000) == 0 || skip == 0;
            }
            if (use)
            {
                copyEntry(slot, entry);
                if ((entry & 7) == 0)
                {
                    setReg64(ctx, 8, g.ld64(entry + 0x1E8));
                    setReg64(ctx, 9, g.ld64(entry + 0x1F0));
                }
                else
                {
                    setReg64(ctx, 8, ld64any(entry + 0x1E0));
                    setReg64(ctx, 9, ld64any(entry + 0x1E8));
                }
                if (jal(rdram, ctx, runtime, 0x2F6D98u, {dev, buffer, cluster, 1}) == 0)
                {
                    fail(0x8101006Fu);
                    return;
                }
                if (skip != 0)
                {
                    g.st32(errOut, 0);
                    ret(ctx, g.ld32(frame.at(0x400)));
                    return;
                }
                if (g.ld32(dot + 0x10) == 0xFFFFFFFFu)
                {
                    fail(0x81019002u);
                    return;
                }
                countUp();
                return;
            }
            if (static_cast<int32_t>(skip) > 0)
                --skip;
            const uint32_t count = g.ld32(frame.at(0x400)) + 1;
            setReg(ctx, 8, count);
            g.st32(frame.at(0x400), count);
        }
        setReg(ctx, 9, g.ld32(frame.at(0x404)));
        if (g.ld32(frame.at(0x404)) == 0 && static_cast<int32_t>(g.ld32(frame.at(0x400))) >= 0x14)
        {
            g.st32(errOut, 0x81010017u);
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        const uint32_t last = cluster;
        const uint32_t next = jal(rdram, ctx, runtime, 0x2F2570u, {dev, last, errOut});
        if (g.ld32(errOut) != 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        if (next != 0xFFFFFFFFu)
        {
            cluster = next & 0x7FFFFFFFu;
            continue;
        }
        // the end of the chain: a new cluster holding the entry
        const uint32_t added = jal(rdram, ctx, runtime, 0x2F2750u, {dev, errOut});
        if (g.ld32(errOut) != 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        jal(rdram, ctx, runtime, 0x2F2620u, {dev, last, added | 0x80000000u, errOut});
        if (g.ld32(errOut) != 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        jal(rdram, ctx, runtime, 0x2F2620u, {dev, added, 0xFFFFFFFFu, errOut});
        if (g.ld32(errOut) != 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        copyEntry(buffer, entry);
        g.st16(buffer + 0x200, 0); // the second slot is free
        setReg64(ctx, 8, ld64any(entry + 0x1F0));
        setReg64(ctx, 9, ld64any(entry + 0x1F8));
        if (jal(rdram, ctx, runtime, 0x2F6D98u, {dev, buffer, added, 1}) == 0)
        {
            fail(0x8101006Fu);
            return;
        }
        if (g.ld32(dot + 0x10) == 0xFFFFFFFFu)
        {
            ret(ctx, 0x81019002u);
            return;
        }
        countUp();
        return;
    }
}
