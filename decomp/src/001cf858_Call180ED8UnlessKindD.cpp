// 0x1CF858 Call180ED8UnlessKindD(a, msg, ...): unless the word at msg is 0xD, 0x180ED8(a, msg, ...). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CF858, Call180ED8UnlessKindD, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kind = g.ld32(arg(ctx, 1));
    setReg(ctx, 2, kind ^ 0xDu);
    if ((kind ^ 0xDu) != 0)
        call(rdram, ctx, runtime, 0x180ED8u);
    ret(ctx, 1);
}
