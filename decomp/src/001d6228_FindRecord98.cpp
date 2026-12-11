// 0x1D6228 FindRecord98(set, id, name): the first of the set's records (count at +0x88, 0x98 bytes each at +0x84)
// whose id (+0) is id (whole register) and, when name is set, whose name (+4) gives strcmp(name, it) == 0; 0 if none.
// (0x80-byte frame: return address +0, s6..s0 at +0x10..+0x70.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D6228, FindRecord98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kRecords = 0x84, kCount = 0x88, kRecordSize = 0x98, kName = 4;
    const uint32_t set = arg(ctx, 0);
    const uint64_t id = reg64(ctx, 5), name = reg64(ctx, 6);
    Frame f(ctx, 0x80);
    const int saved[7] = {22, 21, 20, 19, 18, 17, 16};
    for (int k = 0; k < 7; ++k)
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[saved[k]], 16);
        g.st64(f.at(0x10u + 0x10u * k), q[0]);
        g.st64(f.at(0x18u + 0x10u * k), q[1]);
    }
    g.st64(f.at(0), reg64(ctx, 31));
    uint32_t found = 0;
    if (static_cast<int32_t>(g.ld32(set + kCount)) <= 0)
        return ret(ctx, 0);
    for (int32_t i = 0;;)
    {
        const uint32_t rec = g.ld32(set + kRecords) + static_cast<uint32_t>(i) * kRecordSize;
        if (sext(g.ld32(rec)) == id)
        {
            if (name == 0)
                found = rec;
            else
            {
                setReg64(ctx, 4, name);
                setReg(ctx, 5, rec + kName);
                call(rdram, ctx, runtime, 0x31287Cu);
                if (reg64(ctx, 2) == 0)
                    found = rec;
            }
        }
        ++i;
        if (!(i < static_cast<int32_t>(g.ld32(set + kCount))) || found != 0)
            break;
    }
    ret(ctx, found);
}
