// 0x295E80 InstallHandler12(): with the word at 0x67E7E4 = 1 meanwhile: interrupts off (0x326E90), handle 0x80000012 =
// {0x295E28, 0} (0x323F18 SetHandleEntry), interrupts back on (0x326EE0) if they were on. Then 0x67E7E4 = 0 and
// 0x67E808 = 1. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x295E80, InstallHandler12, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x67E7E4u, 1);
    const uint32_t wasOn = call(rdram, ctx, runtime, 0x326E90u);
    call(rdram, ctx, runtime, 0x323F18u, {0x80000012u, 0x295E28u, 0});
    if (wasOn != 0)
        call(rdram, ctx, runtime, 0x326EE0u);
    g.st32(0x67E7E4u, 0);
    g.st32(0x67E808u, 1);
    ret(ctx, 1);
}
