// 0x328500 Call321750Code4 (value): returns 0x321750(0x4, &value) with value in a word of the 0x20-byte stack frame
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x328500, Call321750Code4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    g.st32(frame.at(0), arg(ctx, 0));
    (static_cast<void>(jal(rdram, ctx, runtime, 0x321750u, {0x4u, frame.at(0)})), retVoid(ctx));
}
