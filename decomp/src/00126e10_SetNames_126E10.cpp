// 0x126E10 SetNames_126E10(obj, p, q): frees obj->+0xF70 (func_2022E0 (0x2022E0)) and sets it to a copy of
// the string *p (func_206D58 (0x206D58)(*p, 0)) when *p is set, else 0; the same for +0xF74 with *q
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126E10, SetNames_126E10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1), q = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0xF70)});
    g.st32(obj + 0xF70, 0);
    if (g.ld32(p) != 0)
        g.st32(obj + 0xF70, call(rdram, ctx, runtime, 0x206D58u, {g.ld32(p), 0}));
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0xF74)});
    g.st32(obj + 0xF74, 0);
    if (g.ld32(q) != 0)
        g.st32(obj + 0xF74, call(rdram, ctx, runtime, 0x206D58u, {g.ld32(q), 0}));
    retVoid(ctx);
}
