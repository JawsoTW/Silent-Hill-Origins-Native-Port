// 0x2D71C0 Call2D6BD0(...): calls Call2A9CC0ForData 0x2D6BD0 with the arguments as they are and returns what it
// returns. 0x10-byte frame: ra +0.
// Reached only through a pointer; its funcs2 entry 0x2D71A8 starts with six dead instructions of the functions before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2D71C0, Call2D6BD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x2D6BD0u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
