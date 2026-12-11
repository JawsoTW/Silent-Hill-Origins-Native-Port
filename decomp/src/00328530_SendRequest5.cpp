// 0x328530 SendRequest5 (a, b, size): puts {a, b, size & 0xFFFF} in a 0x20-byte stack frame and returns 0x321750(-5, &those)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x328530, SendRequest5, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), size = arg(ctx, 2) & 0xFFFFu;
    g.st32(frame.at(0), a);
    g.st32(frame.at(4), b);
    g.st32(frame.at(8), size);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x321750u, {0xFFFFFFFBu, frame.at(0)})), retVoid(ctx));
}
