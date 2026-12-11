// 0x1FE5A0 SetMatrixAndUpdate(obj, matrix): copies the 0x40-byte matrix (unaligned, 8 bytes at a time) to obj+0x10,
// then 0x24B528(obj + 0x10, 0) and 0x2264B8(obj), whose result is returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FE5A0, SetMatrixAndUpdate, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), matrix = arg(ctx, 1);
    uint64_t last = 0;
    for (uint32_t i = 0; i < 0x40u; i += 0x20u) // four loads, then four stores, twice (the order the game uses)
    {
        uint64_t part[4];
        for (uint32_t k = 0; k < 4; ++k)
            part[k] = g.ldu64(matrix + i + k * 8u);
        for (uint32_t k = 0; k < 4; ++k)
            g.stu64(obj + 0x10u + i + k * 8u, part[k]);
        last = part[3];
    }
    setReg64(ctx, 6, last); // a2 still holds the last doubleword copied
    call(rdram, ctx, runtime, 0x24B528u, {obj + 0x10u, 0u});
    call(rdram, ctx, runtime, 0x2264B8u, {obj});
    retVoid(ctx);
}
