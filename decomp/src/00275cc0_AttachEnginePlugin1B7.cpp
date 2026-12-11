// 0x275CC0 AttachEnginePlugin1B7(): registers engine plugin 0x1B7 with no data of its own and the open / close
// callbacks 0x276668 / 0x2766C0: 0x225798 RwEngineRegisterPlugin(0, 0x1B7, 0x276668, 0x2766C0). Returns whether
// the offset it got is above 0 (signed, whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x275CC0, AttachEnginePlugin1B7, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x225798u, {0, 0x1B7, 0x276668u, 0x2766C0u});
    ret(ctx, static_cast<int64_t>(reg64(ctx, 2)) > 0 ? 1 : 0);
}
