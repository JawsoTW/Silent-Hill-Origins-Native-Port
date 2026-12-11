// 0x247F70 SetDisplayParam247F70(value): stores value at 0x6B34CC, calls 0x247930(1), then 0x247998(0x4C, the
// 64-bit word at 0x6B34C8, which now holds value in its high half).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x247F70, SetDisplayParam247F70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x10);
    g.st32(0x6B34CCu, arg(ctx, 0));
    call(rdram, ctx, runtime, 0x247930u, {1u});
    setReg64(ctx, 5, g.ld64(0x6B34C8u));
    return (static_cast<void>(call(rdram, ctx, runtime, 0x247998u, {0x4Cu})), retVoid(ctx));
}
