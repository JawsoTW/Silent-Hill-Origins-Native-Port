// 0x2ED9B0 ReleaseWithOverride (key): under the lock (0x326E90 / 0x326EE0), calls the hook at 0x686284 with key if it is set,
// else 0x2EE1B0(0x70E890, &key) (key kept in the 0x20-byte stack frame). Returns what the unlock returned
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2ED9B0, ReleaseWithOverride, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kLock = 0x326E90u, kUnlock = 0x326EE0u, kTable = 0x70E890u;
    const Frame frame(ctx, 0x20);
    g.st32(frame.at(0), arg(ctx, 0));
    jal(rdram, ctx, runtime, kLock);
    const uint32_t hook = g.ld32(0x686284u);
    if (hook != 0)
        jal(rdram, ctx, runtime, hook, {g.ld32(frame.at(0))});
    else
        jal(rdram, ctx, runtime, 0x2EE1B0u, {kTable, frame.at(0)});
    (static_cast<void>(jal(rdram, ctx, runtime, kUnlock)), retVoid(ctx));
}
