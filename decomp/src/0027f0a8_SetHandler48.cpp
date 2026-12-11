// 0x27F0A8 SetHandler48(obj): keeps obj+0x48 in the record at obj + the offset held at gp-0x7804 (+8), then obj+0x48
// = 0x27E608 (a game function); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27F0A8, SetHandler48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0x48);
    const uint32_t t2 = obj + g.ld32(gp - 0x7804);
    g.st32(t2 + 8, t1);
    g.st32(obj + 0x48, 0x27E608u);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
