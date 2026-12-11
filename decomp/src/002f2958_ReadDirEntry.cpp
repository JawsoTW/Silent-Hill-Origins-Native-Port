// 0x2F2958 ReadDirEntry (i, out, sector, index): follows the chain from sector two entries per sector (0x2F25B8(i, sector, &err) gives the next;
// 0x81010002 for the end (0x81010059), any other error is returned) to the one holding entry index; that sector is read
// (0x2F6D78(i, 0x71C880, sector, 1); 0x8101006F when it fails) and its 0x200-byte entry copied to out (32 bytes at a time),
// with out[0x5F] = 0; 0
#include "decomp_d.h"

PS2X_DECOMP(0x2F2958, ReadDirEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t i = arg(ctx, 0), out = arg(ctx, 1), err = frame.at(0), buf = 0x71C880u;
    uint64_t sector = reg64(ctx, 6);
    int32_t index = static_cast<int32_t>(arg(ctx, 3));
    g.st32(err, 0);
    while (!(index < 2))
    {
        setReg(ctx, 4, i);
        setReg64(ctx, 5, sector);
        setReg(ctx, 6, err);
        jal(rdram, ctx, runtime, 0x2F25B8u);
        sector = reg64(ctx, 2);
        const uint32_t e = g.ld32(err);
        if (e == 0x81010059u)
        {
            ret(ctx, 0x81010002u);
            return;
        }
        if (e != 0)
        {
            ret(ctx, e);
            return;
        }
        index -= 2;
    }
    setReg(ctx, 4, i);
    setReg(ctx, 5, buf);
    setReg64(ctx, 6, sector);
    setReg(ctx, 7, 1);
    jal(rdram, ctx, runtime, 0x2F6D78u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x8101006Fu);
        return;
    }
    const uint32_t from = (static_cast<uint32_t>(index) << 9) + buf;
    for (uint32_t k = 0; k < 0x200; k += 0x20)
    {
        const uint64_t d0 = g.ldu64(from + k), d1 = g.ldu64(from + k + 8), d2 = g.ldu64(from + k + 0x10),
                       d3 = g.ldu64(from + k + 0x18);
        g.stu64(out + k, d0);
        g.stu64(out + k + 8, d1);
        g.stu64(out + k + 0x10, d2);
        g.stu64(out + k + 0x18, d3);
    }
    g.st8(out + 0x5F, 0);
    ret(ctx, 0);
}
