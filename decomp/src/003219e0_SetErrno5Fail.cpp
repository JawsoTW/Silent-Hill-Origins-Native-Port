// 0x3219E0 SetErrno5Fail (): sets errno (through __getreent, 0x312268) to 5 (EIO) and returns -1
#include "decomp_d.h"

PS2X_DECOMP(0x3219E0, SetErrno5Fail, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t reent = jal(rdram, ctx, runtime, 0x312268u);
    g.st32(reent, 5);
    ret(ctx, 0xFFFFFFFFu);
}
