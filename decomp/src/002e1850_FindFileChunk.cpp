// 0x2E1850 FindFileChunk (file, id, &size, &version): reads 12-byte chunk headers (id, size, version word) with 0x24D518, skipping chunks
// that are not id with 0x24D880(file, size); a version word with high bits holds (major << 14, minor) and is turned into
// 0x30000 + ... with the minor kept apart; the chunk counts only when its version is 0x35000..0x37002; gives its size and
// version and 1, or 0 when the file ends
#include "decomp_d.h"

PS2X_DECOMP(0x2E1850, FindFileChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint64_t file64 = reg64(ctx, 4), id64 = reg64(ctx, 5);
    const uint32_t sizeOut = arg(ctx, 2), verOut = arg(ctx, 3);
    const uint32_t rec = frame.at(0), raw = frame.at(0x20);
    for (;;)
    {
        setReg64(ctx, 4, file64);
        setReg(ctx, 5, raw);
        setReg(ctx, 6, 12);
        jal(rdram, ctx, runtime, 0x24D518u);
        if (reg64(ctx, 2) != 12)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t w0 = g.ld32(raw), w1 = g.ld32(raw + 4), w2 = g.ld32(raw + 8);
        g.st32(rec, w0);
        g.st32(rec + 4, w1);
        if ((w2 & 0xFFFF0000u) == 0)
        {
            g.st32(rec + 0xC, 0);
            g.st32(rec + 8, w2 << 8);
        }
        else
        {
            g.st32(rec + 8, (((w2 >> 14) & 0x3FF00u) + 0x30000u) | ((w2 >> 16) & 0x3F));
            g.st32(rec + 0xC, w2 & 0xFFFF);
        }
        g.st32(rec + 0x10, 0);
        if (file64 == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint64_t chunkId = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(rec))));
        if (chunkId == id64)
        {
            const uint32_t version = g.ld32(rec + 8);
            if (!(0x34FFFu < version) || 0x37002u < version)
            {
                ret(ctx, 0);
                return;
            }
            if (sizeOut != 0)
                g.st32(sizeOut, g.ld32(rec + 4));
            if (verOut != 0)
                g.st32(verOut, g.ld32(rec + 8));
            ret(ctx, 1);
            return;
        }
        setReg64(ctx, 4, file64);
        setReg(ctx, 5, g.ld32(rec + 4));
        setReg(ctx, 6, w2);
        jal(rdram, ctx, runtime, 0x24D880u);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
}
