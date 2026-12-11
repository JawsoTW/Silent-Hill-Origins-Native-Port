// 0x2E3018 SetVectors58 (obj, unused, in): the reverse of GetVectors58: copies the 12-byte vectors at in + 0x10, + 0x20 and + 0 to
// obj + 0x58, + 0x64 and + 0x70, then sets bits 2-3 of obj->+0x88; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2E3018, SetVectors58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), in = arg(ctx, 2);
    for (const auto [from, to] : {std::pair{0x10u, 0x58u}, std::pair{0x20u, 0x64u}, std::pair{0x0u, 0x70u}})
    {
        const uint64_t xy = g.ldu64(in + from);
        const uint32_t z = g.ld32(in + from + 8);
        g.stu64(obj + to, xy);
        g.st32(obj + to + 8, z);
    }
    g.st32(obj + 0x88, g.ld32(obj + 0x88) | 0xCu);
    ret(ctx, obj);
}
