// 0x2E3078 GetVectors58 (obj, unused, out): copies the three 12-byte vectors at obj + 0x58, + 0x64 and + 0x70 to out + 0x10,
// + 0x20 and + 0 (16 bytes apart); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2E3078, GetVectors58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 2);
    for (const auto [from, to] : {std::pair{0x58u, 0x10u}, std::pair{0x64u, 0x20u}, std::pair{0x70u, 0x0u}})
    {
        const uint64_t xy = g.ldu64(obj + from);
        const uint32_t z = g.ld32(obj + from + 8);
        g.stu64(out + to, xy);
        g.st32(out + to + 8, z);
    }
    ret(ctx, obj);
}
