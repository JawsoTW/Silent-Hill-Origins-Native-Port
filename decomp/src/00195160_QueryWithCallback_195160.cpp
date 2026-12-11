// 0x195160 QueryWithCallback_195160(list, key): when list is set, runs func_255168 (0x255168)(list, 0x195040,
// &{key, 0}) and returns the second word the callback left; else returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x195160, QueryWithCallback_195160, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t key = reg64(ctx, 5);
    const Frame frame(ctx, 0x20);
    setReg64(ctx, 2, 0);
    setReg64(ctx, 3, key);
    if (reg64(ctx, 4) != 0)
    {
        g.st32(frame.at(0), static_cast<uint32_t>(key));
        g.st32(frame.at(4), 0);
        setReg(ctx, 5, 0x195040u);
        setReg(ctx, 6, frame.at(0));
        call(rdram, ctx, runtime, 0x255168u);
        setReg(ctx, 2, g.ld32(frame.at(4)));
    }
    retVoid(ctx);
}
