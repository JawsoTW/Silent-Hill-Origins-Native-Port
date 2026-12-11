// 0x2F50B0 ReadFileAt (dev, path, out, offset, size) (0x330-byte stack frame): 0x2F3988 (its error returned), the path resolved
// (0x2F3A30(dev, path, buf); its error returned) and looked up (0x2F3D08(dev, buf, &entry, 0, 0) must say 0x81010011);
// 0x8101000D for a non-file or a 0x2000 entry, 0x81010002 for a 0x20 one, 0x81010016 for an offset past the end; size 0
// or past the end reads to the end; then cluster by cluster (1 KB, read into 0x71C880 by 0x2F6D78: 0x8101006F when that
// fails; next ones from 0x2F2570: its error, or 0x81019002 at the chain's end) the bytes go to out (memcpy 0x1D7F70);
// returns the size read
#include "decomp_d.h"

PS2X_DECOMP(0x2F50B0, ReadFileAt, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x330);
    const uint32_t dev = arg(ctx, 0), path = arg(ctx, 1);
    uint32_t to = arg(ctx, 2);
    int64_t offset = static_cast<int64_t>(reg64(ctx, 7)), size = static_cast<int64_t>(reg64(ctx, 8));
    jal(rdram, ctx, runtime, 0x2F3988u);
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F3A30u, {dev, path, frame.at(0x200)});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 8, 0);
    jal(rdram, ctx, runtime, 0x2F3D08u, {dev, frame.at(0x200), frame.at(0), 0});
    if (reg64(ctx, 2) != sext(0x81010011u))
    {
        retVoid(ctx);
        return;
    }
    const uint16_t attr = g.ld16(frame.at(0));
    if (!(attr & 1) || (attr & 0x2000))
    {
        ret(ctx, 0x8101000Du);
        return;
    }
    if (attr & 0x20)
    {
        ret(ctx, 0x81010002u);
        return;
    }
    const int64_t fileSize = static_cast<int32_t>(g.ld32(frame.at(4)));
    if (fileSize < offset)
    {
        ret(ctx, 0x81010016u);
        return;
    }
    const int64_t rest = static_cast<int32_t>(static_cast<uint32_t>(fileSize) - static_cast<uint32_t>(offset));
    if (size == 0)
        size = rest;
    if (fileSize < static_cast<int32_t>(static_cast<uint32_t>(size) + static_cast<uint32_t>(offset)))
        size = rest;
    const int64_t total = size;
    uint32_t cluster = g.ld32(frame.at(0x10));
    while (total != 0)
    {
        if (offset < 0x400)
        {
            const uint32_t got = jal(rdram, ctx, runtime, 0x2F6D78u, {dev, 0x71C880u, cluster, 1});
            g.st32(frame.at(0x280), got);
            if (reg64(ctx, 2) == 0)
            {
                ret(ctx, 0x8101006Fu);
                return;
            }
            const int64_t chunk = static_cast<int32_t>(0x400u - static_cast<uint32_t>(offset));
            if (!(chunk < size))
            {
                setReg64(ctx, 6, static_cast<uint64_t>(size));
                jal(rdram, ctx, runtime, 0x1D7F70u, {to, 0x71C880u + static_cast<uint32_t>(offset)});
                setReg64(ctx, 2, static_cast<uint64_t>(total));
                retVoid(ctx);
                return;
            }
            jal(rdram, ctx, runtime, 0x1D7F70u, {to, 0x71C880u + static_cast<uint32_t>(offset), static_cast<uint32_t>(chunk)});
            to = to + 0x400 - static_cast<uint32_t>(offset);
            size = static_cast<int32_t>(static_cast<uint32_t>(size) - 0x400u + static_cast<uint32_t>(offset));
            offset = 0;
        }
        jal(rdram, ctx, runtime, 0x2F2570u, {dev, cluster, frame.at(0x280)});
        const uint32_t err = g.ld32(frame.at(0x280));
        if (err != 0)
        {
            ret(ctx, err);
            return;
        }
        const uint64_t next = reg64(ctx, 2);
        if (next == ~0ull)
        {
            ret(ctx, 0x81019002u);
            return;
        }
        cluster = static_cast<uint32_t>(next) & 0x7FFFFFFFu;
        if (offset != 0)
            offset = static_cast<int32_t>(static_cast<uint32_t>(offset) - 0x400u);
        if (size == 0)
            break;
    }
    setReg64(ctx, 2, static_cast<uint64_t>(total));
    retVoid(ctx);
}
