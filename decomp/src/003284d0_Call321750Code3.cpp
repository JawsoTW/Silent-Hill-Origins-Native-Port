// 0x3284D0 Call321750Code3 (a, b): returns 0x321750(3, &{a, (signed char)b}) with the pair in the 0x20-byte stack frame
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x3284D0, Call321750Code3, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    g.st32(frame.at(0), arg(ctx, 0));
    g.st32(frame.at(4), static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(arg(ctx, 1)))));
    (static_cast<void>(jal(rdram, ctx, runtime, 0x321750u, {3u, frame.at(0)})), retVoid(ctx));
}
