// 0x2F3A90 FindDirEntry (dev, out, indexOut, name, cluster, count) (0x4B0-byte stack frame): reads the directory cluster by cluster (1 KB,
// two 0x200-byte entries, 0x2F6D78: 0x8101006F when that fails); the first cluster must start with "." and ".." (names
// under 32 bytes, 0x312AE0 / strcmp 0x31287C with 0x6B0140 / 0x6B0148; else 0x81019002); up to count entries are looked
// at: an entry in use (0x8000) whose name (+0x40, cut at +0x5F) is name is copied to out (when given, 0x200 bytes), its
// index stored at indexOut (when given) and 0 returned; next clusters from 0x2F2570 (its error returned; the chain's end
// is 0x81010002)
#include "decomp_d.h"

PS2X_DECOMP(0x2F3A90, FindDirEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x4B0);
    const uint32_t dev = arg(ctx, 0), out = arg(ctx, 1), indexOut = arg(ctx, 2), name = arg(ctx, 3);
    uint64_t cluster = reg64(ctx, 8);
    int64_t count = static_cast<int64_t>(reg64(ctx, 9));
    uint32_t index = 0;
    const uint32_t errAt = frame.at(0x400), firstAt = frame.at(0x404);
    g.st32(errAt, 0);
    g.st32(firstAt, 1);
    for (;;)
    {
        setReg64(ctx, 6, cluster);
        setReg(ctx, 7, 1);
        jal(rdram, ctx, runtime, 0x2F6D78u, {dev, frame.at(0)});
        const uint64_t got = reg64(ctx, 2);
        setReg(ctx, 8, g.ld32(firstAt)); // the game loads the flag into t0 here; the next call sees it
        if (got == 0)
        {
            ret(ctx, 0x8101006Fu);
            return;
        }
        if (g.ld32(firstAt) != 0)
        {
            g.st32(firstAt, 0);
            jal(rdram, ctx, runtime, 0x312AE0u, {frame.at(0x40)});
            if (reg64(ctx, 2) >= 0x20)
            {
                ret(ctx, 0x81019002u);
                return;
            }
            jal(rdram, ctx, runtime, 0x31287Cu, {frame.at(0x40), 0x6B0140u, 0x6B0000u});
            if (reg64(ctx, 2) != 0)
            {
                ret(ctx, 0x81019002u);
                return;
            }
            jal(rdram, ctx, runtime, 0x312AE0u, {frame.at(0x240)});
            if (reg64(ctx, 2) >= 0x20)
            {
                ret(ctx, 0x81019002u);
                return;
            }
            setReg(ctx, 7, 0x6B0000u);
            jal(rdram, ctx, runtime, 0x31287Cu, {frame.at(0x240), 0x6B0148u});
            if (reg64(ctx, 2) != 0)
            {
                ret(ctx, 0x81019002u);
                return;
            }
        }
        if (count != 0)
        {
            uint32_t e = frame.at(0);
            for (uint32_t k = 0;;)
            {
                if (g.ld16(e) & 0x8000)
                {
                    g.st8(e + 0x5F, 0);
                    jal(rdram, ctx, runtime, 0x31287Cu, {name, e + 0x40});
                    if (reg64(ctx, 2) == 0)
                    {
                        if (out != 0)
                        {
                            for (uint32_t o = 0; o < 0x200; ++o)
                                g.st8(out + o, g.ld8(e + o)); // the game copies 32 bytes a round with ld/sd (ldl/ldr unaligned)
                            setReg64(ctx, 8, g.ld64(e + 0x1E0));
                            setReg64(ctx, 4, g.ld64(e + 0x1E8));
                            setReg64(ctx, 6, g.ld64(e + 0x1F0));
                            setReg64(ctx, 7, g.ld64(e + 0x1F8));
                            setReg(ctx, 3, e + 0x200);
                            setReg(ctx, 5, out + 0x200);
                        }
                        if (indexOut != 0)
                            g.st32(indexOut, index);
                        ret(ctx, 0);
                        return;
                    }
                }
                ++k;
                count = static_cast<int32_t>(static_cast<uint32_t>(count) - (count > 0 ? 1u : 0u));
                e += 0x200;
                ++index;
                if (k >= 2 || count == 0)
                    break;
            }
        }
        setReg64(ctx, 5, cluster);
        setReg(ctx, 6, errAt);
        jal(rdram, ctx, runtime, 0x2F2570u, {dev});
        if (g.ld32(errAt) != 0)
        {
            ret(ctx, g.ld32(errAt));
            return;
        }
        cluster = reg64(ctx, 2);
        if (cluster == ~0ull)
        {
            ret(ctx, 0x81010002u);
            return;
        }
        cluster &= 0x7FFFFFFFu;
    }
}
