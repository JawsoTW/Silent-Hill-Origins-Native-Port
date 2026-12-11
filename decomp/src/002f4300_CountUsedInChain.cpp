// 0x2F4300 CountUsedInChain (i, sector, n, err): walks n entries of a block chain from sector: each sector (0x2F6D78(i, 0x71C880, sector, 1), -1 with
// *err = 0x8101006F when that fails) holds two 0x200-byte entries; entries without bit 15 of their first halfword are
// counted; the next sector comes from 0x2F2570(i, sector, err) (-1 on error; the count when it is -1; bit 31 masked off);
// when n runs out the count is returned (plus one when it ran out on a sector's first entry)
#include "decomp_d.h"

PS2X_DECOMP(0x2F4300, CountUsedInChain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t i = arg(ctx, 0), err = arg(ctx, 3), buf = 0x71C880u;
    uint32_t left = arg(ctx, 2);
    uint64_t sector = reg64(ctx, 5);
    uint32_t count = 0;
    g.st32(err, 0);
    for (;;)
    {
        setReg(ctx, 4, i);
        setReg(ctx, 5, buf);
        setReg64(ctx, 6, sector);
        setReg(ctx, 7, 1);
        jal(rdram, ctx, runtime, 0x2F6D78u);
        if (reg64(ctx, 2) == 0)
        {
            g.st32(err, 0x8101006Fu);
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        for (int32_t k = 0; k < 2; ++k)
        {
            if (!(g.ld16(buf + static_cast<uint32_t>(k) * 0x200) & 0x8000))
                ++count;
            if (--left == 0)
            {
                ret(ctx, k != 0 ? count : count + 1);
                return;
            }
        }
        setReg(ctx, 4, i);
        setReg64(ctx, 5, sector);
        setReg(ctx, 6, err);
        jal(rdram, ctx, runtime, 0x2F2570u);
        sector = reg64(ctx, 2);
        if (g.ld32(err) != 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        if (sector == ~0ull)
        {
            ret(ctx, count);
            return;
        }
        sector &= 0x7FFFFFFFu;
    }
}
