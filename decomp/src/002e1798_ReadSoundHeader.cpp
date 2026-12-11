// 0x2E1798 ReadSoundHeader (file, hdr): reads 12 bytes with 0x24D518(file, buf, 12) (0 unless all came); hdr->+0/+4 = the first two
// words; with w the third: when its top half is 0, hdr->+8 = w << 8 and +0xC = 0, else +8 = 0x30000 + ((w >> 14) & 0x3FF00)
// | ((w >> 16) & 0x3F) and +0xC = w & 0xFFFF; +0x10 = 0; returns file
#include "decomp_d.h"

PS2X_DECOMP(0x2E1798, ReadSoundHeader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t file64 = reg64(ctx, 4);
    const uint32_t hdr = arg(ctx, 1);
    Frame frame(ctx, 0x40);
    const uint32_t buf = frame.at(0);
    jal(rdram, ctx, runtime, 0x24D518u, {static_cast<uint32_t>(file64), buf, 0xCu});
    if (reg64(ctx, 2) != 0xC)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t w = g.ld32(buf + 8);
    g.st32(hdr, g.ld32(buf));
    g.st32(hdr + 4, g.ld32(buf + 4));
    if ((w & 0xFFFF0000u) == 0)
    {
        g.st32(hdr + 0xC, 0);
        g.st32(hdr + 8, w << 8);
    }
    else
    {
        g.st32(hdr + 8, (((w >> 14) & 0x3FF00u) + 0x30000u) | ((w >> 16) & 0x3Fu));
        g.st32(hdr + 0xC, w & 0xFFFFu);
    }
    g.st32(hdr + 0x10, 0);
    setReg64(ctx, 2, file64);
    retVoid(ctx);
}
