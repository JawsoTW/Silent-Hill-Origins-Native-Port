// 0x1D6610 FindEntry6F8838(name, found): *found = 0; looks for name among the entries (count in the word at 0x6F883C;
// entry i's name from 0x1D66F8(i), compared with 0x31287C); on a hit takes record i (0x34 bytes each from the word at
// 0x6F8838) and, unless its +8 is 0xDEADF00D, sets *found = 1 when 0x1D3380(record+0xC, 0x28) equals +8. Returns
// record+0xC (0 when no name matched). 0x70-byte frame: return address at +0, s5..s0 at +0x10..+0x60.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D6610, FindEntry6F8838, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t name = reg64(ctx, 4), found64 = reg64(ctx, 5);
    const uint32_t found = static_cast<uint32_t>(found64);
    Frame f(ctx, 0x70);
    uint64_t s[12];
    std::memcpy(s, &ctx->r[16], 96);
    for (int i = 0; i < 6; ++i)
    {
        g.st64(f.at(0x60u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x68u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 21, found64);
    setReg64(ctx, 19, name);
    setReg(ctx, 17, 0);
    setReg(ctx, 20, 0);
    setReg(ctx, 18, 0x700000u);
    g.st32(found, 0);
    int32_t i = 0;
    for (;;)
    {
        setReg(ctx, 16, static_cast<uint32_t>(i));
        const int32_t count = static_cast<int32_t>(g.ld32(0x6F883Cu));
        if (i >= count)
        {
            std::memcpy(&ctx->r[16], s, 96);
            setReg(ctx, 2, 0);
            return retVoid(ctx);
        }
        call(rdram, ctx, runtime, 0x1D66F8u, {static_cast<uint32_t>(i)});
        setReg64(ctx, 5, reg64(ctx, 2));
        setReg64(ctx, 4, name);
        call(rdram, ctx, runtime, 0x31287Cu);
        if (reg64(ctx, 2) == 0)
            break;
        ++i;
    }
    const uint32_t record = g.ld32(0x6F8838u) + static_cast<uint32_t>(i) * 0x34u;
    const uint32_t result = record + 0xCu;
    setReg(ctx, 3, static_cast<uint32_t>(i) * 0x34u);
    setReg(ctx, 4, 0x700000u);
    setReg(ctx, 2, result);
    if (record != 0)
    {
        const uint32_t check = g.ld32(record + 8u);
        setReg(ctx, 3, check);
        setReg(ctx, 4, result);
        if (check != 0xDEADF00Du)
        {
            call(rdram, ctx, runtime, 0x1D3380u, {result, 0x28u});
            const uint64_t crc = reg64(ctx, 2);
            setReg(ctx, 3, g.ld32(record + 8u));
            if (sext(g.ld32(record + 8u)) == crc)
            {
                g.st32(found, 1);
            }
        }
    }
    std::memcpy(&ctx->r[16], s, 96);
    setReg(ctx, 2, result);
    retVoid(ctx);
}
