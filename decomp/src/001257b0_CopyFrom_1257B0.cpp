// 0x1257B0 CopyFrom_1257B0(obj, src): the base copy func_13C488 (0x13C488)(obj, src), the 12 bytes at src +
// 0x30 to obj + 0xC40, func_24B650 (0x24B650)(obj + 0xC10), func_2ABC18 (0x2ABC18)(obj->+0xC00->+0x54, 0) when +0xC00
// is set, func_13C308 (0x13C308)(obj, obj + 0xC50), then the 12 bytes at src + 0x20 to obj + 0xCF0, + 0xCE0 and +
// 0xD00
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1257B0, CopyFrom_1257B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), src = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C488u, {obj, src});
    g.stu64(obj + 0xC40, g.ldu64(src + 0x30));
    g.st32(obj + 0xC48, g.ld32(src + 0x38));
    call(rdram, ctx, runtime, 0x24B650u, {obj + 0xC10});
    if (g.ld32(obj + 0xC00) != 0)
        call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(g.ld32(obj + 0xC00) + 0x54), 0});
    call(rdram, ctx, runtime, 0x13C308u, {obj, obj + 0xC50});
    for (const uint32_t at : {0xCF0u, 0xCE0u, 0xD00u})
    {
        g.stu64(obj + at, g.ldu64(src + 0x20));
        g.st32(obj + at + 8, g.ld32(src + 0x28));
    }
    setReg64(ctx, 2, g.ldu64(src + 0x20));
    retVoid(ctx);
}
