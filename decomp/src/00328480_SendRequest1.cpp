// 0x328480 SendRequest1 (id, b, c): puts {id & 0xFFFF, b, c, 0x2072FD48 (the buffer 0x72FD48 seen uncached)} in a 0x20-byte stack frame and
// returns 0x321750(1, &those)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x328480, SendRequest1, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t id = arg(ctx, 0) & 0xFFFFu, b = arg(ctx, 1), c = arg(ctx, 2);
    g.st32(frame.at(4), b);
    g.st32(frame.at(0), id);
    g.st32(frame.at(8), c);
    g.st32(frame.at(0xC), 0x72FD48u | 0x20000000u);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x321750u, {1u, frame.at(0)})), retVoid(ctx));
}
