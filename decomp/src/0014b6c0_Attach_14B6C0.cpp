// 0x14B6C0 Attach_14B6C0(obj, link): calls the function link->+0 (when set) with (obj, link->+8); with t =
// link->+4: t->+0x68 = obj - 0x44 (0 for no obj) when it is 0, then the 12 bytes at func_13C330 (0x13C330)(t) go to
// t->+0x68 + 0x2C40 and its +0x2D10 = 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14B6C0, Attach_14B6C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), link = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t fn = g.ld32(link);
    setReg(ctx, 2, fn);
    if (fn != 0)
        call(rdram, ctx, runtime, fn, {obj, g.ld32(link + 8)});
    const uint32_t t = g.ld32(link + 4);
    if (g.ld32(t + 0x68) == 0)
        g.st32(t + 0x68, obj != 0 ? obj - 0x44 : 0u);
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(link + 4)});
    g.stu64(frame.at(0), g.ldu64(pos));
    g.st32(frame.at(8), g.ld32(pos + 8));
    const uint32_t owner = g.ld32(g.ld32(link + 4) + 0x68);
    g.stu64(owner + 0x2C40, g.ldu64(frame.at(0)));
    g.st32(owner + 0x2C48, g.ld32(frame.at(8)));
    g.st32(owner + 0x2D10, 1);
    setReg(ctx, 4, 1);
    ret(ctx, owner);
}
