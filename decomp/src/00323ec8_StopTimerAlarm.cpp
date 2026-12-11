// 0x323EC8 StopTimerAlarm (): 0x321E28(5), 0x321050(5, the word at 0x72A014), then clears the word at 0x687550; returns what 0x321050 gave
#include "decomp_d.h"

PS2X_DECOMP(0x323EC8, StopTimerAlarm, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x321E28u, {5u});
    const uint32_t r = jal(rdram, ctx, runtime, 0x321050u, {5u, g.ld32(0x72A014u)});
    g.st32(0x687550u, 0);
    ret(ctx, r);
}
