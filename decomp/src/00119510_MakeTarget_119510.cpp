// 0x119510 MakeTarget_119510(obj): by the kind +0x1E4: kinds 0 and 1 replace the buffer +0x2B4 (freed with
// func_2022E0 (0x2022E0) when set) by a new 12-byte one (func_2023C0 (0x2023C0)(12, 2)) holding the 12 bytes at
// +0xEC; kind 2 by a new 16-byte one holding those 12 bytes and the float +0x230; other kinds leave it; returns
// +0x2B4
#include "ps2x_decomp.h"

PS2X_DECOMP(0x119510, MakeTarget_119510, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int32_t kind = static_cast<int32_t>(g.ld32(obj + 0x1E4));
    if (kind >= 0 && kind <= 2)
    {
        const uint32_t size = kind == 2 ? 0x10u : 0xCu;
        const uint32_t old = g.ld32(obj + 0x2B4);
        if (old != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u, {old});
            g.st32(obj + 0x2B4, 0);
        }
        const uint32_t buf = call(rdram, ctx, runtime, 0x2023C0u, {size, 2});
        g.st32(obj + 0x2B4, buf);
        const uint32_t f = g.ld32(obj + 0x230);
        if (kind == 2)
            ctx->f[0] = g.ldf(obj + 0x230);
        const uint64_t pos = g.ldu64(obj + 0xEC);
        const uint32_t z = g.ld32(obj + 0xF4);
        setReg64(ctx, 3, pos);
        g.stu64(buf, pos);
        g.st32(buf + 8, z);
        if (kind == 2)
            g.st32(buf + 0xC, f);
    }
    else
        setReg(ctx, 3, static_cast<uint32_t>(kind));
    ret(ctx, g.ld32(obj + 0x2B4));
}
