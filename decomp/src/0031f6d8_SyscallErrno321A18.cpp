// 0x31F6D8 SyscallErrno321A18 (reent, a): clears the errno word at 0x7292B8, r = 0x321A18(a); when r is -1 and errno was set,
// copies it to reent->_errno (+0); returns r
#include "decomp_d.h"

PS2X_DECOMP(0x31F6D8, SyscallErrno321A18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t reent = arg(ctx, 0);
    g.st32(0x7292B8u, 0);
    jal(rdram, ctx, runtime, 0x321A18u, {arg(ctx, 1)});
    if (reg64(ctx, 2) == ~0ull)
    {
        const uint32_t error = g.ld32(0x7292B8u);
        if (error != 0)
            g.st32(reent, error);
    }
    retVoid(ctx);
}
