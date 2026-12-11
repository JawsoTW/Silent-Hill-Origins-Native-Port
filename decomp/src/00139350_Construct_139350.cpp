// 0x139350 Construct_139350(obj): the base constructor func_13C168 (0x13C168)(obj), the vtables 0x68EC70 (+0x3C)
// and 0x68EC90 (+0x34), the 32 slots of 12 bytes from +0x48 set up with func_13A190 (0x13A190), func_1FEF98
// (0x1FEF98)
// (obj + 0x1CC), +0x44 = +0x1C8 = 0, func_139268 (0x139268)() (a0 still obj + 0x1CC), then obj listens for 0x6B4790,
// 0x6B4758 to 0x6B4788 and 0x6BF8A8 (func_1FF260 (0x1FF260)(obj + 0x38, id, 0, 0x8000)); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x139350, Construct_139350, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    g.st32(obj + 0x3C, 0x68EC70u);
    g.st32(obj + 0x34, 0x68EC90u);
    for (uint32_t i = 0; i < 32; ++i)
        call(rdram, ctx, runtime, 0x13A190u, {obj + 0x48 + i * 12});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x1CC});
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x1C8, 0);
    call(rdram, ctx, runtime, 0x139268u);
    const uint32_t ids[] = {0x6B4790u, 0x6B4758u, 0x6B4760u, 0x6B4768u, 0x6B4770u,
                            0x6B4778u, 0x6B4780u, 0x6B4788u, 0x6BF8A8u};
    for (const uint32_t id : ids)
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, id, 0, 0x8000});
    ret(ctx, obj);
}
