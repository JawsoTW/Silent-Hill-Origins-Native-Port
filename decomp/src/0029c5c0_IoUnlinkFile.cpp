// 0x29C5C0 IoUnlinkFile(fp) (libio _IO_un_link): when the file is linked (flag 0x80), takes it out of the list of all
// files at 0x682C10 (chain at +0x34) and clears the flag.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C5C0, IoUnlinkFile, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kListAll = 0x682C10u;
    const uint32_t fp = arg(ctx, 0);
    const uint32_t flags = g.ld32(fp);
    setReg(ctx, 6, flags);
    setReg(ctx, 3, 0x680000u);
    if ((flags & 0x80u) == 0)
        return ret(ctx, 0);
    uint32_t cur = g.ld32(kListAll);
    setReg(ctx, 5, kListAll);
    if (cur != 0)
    {
        if (cur == fp)
            g.st32(kListAll, g.ld32(fp + 0x34u));
        else
        {
            uint32_t prev = cur; // v1
            for (;;)
            {
                cur = g.ld32(prev + 0x34u);
                setReg(ctx, 5, prev + 0x34u);
                setReg(ctx, 3, prev);
                if (cur == 0)
                    break;
                if (cur == fp)
                {
                    g.st32(prev + 0x34u, g.ld32(fp + 0x34u));
                    break;
                }
                prev = cur;
            }
        }
    }
    const uint32_t cleared = flags & ~0x80u;
    g.st32(fp, cleared);
    return ret(ctx, cleared);
}
