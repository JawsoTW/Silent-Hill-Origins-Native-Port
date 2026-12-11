// 0x296410 GsRpcSync296410(mode): waits for / checks the RPC client at 0x680340. mode != 0: returns
// sceSifCheckStatRpc (0x324DB8) of it (1 busy). mode 0: prints the message at 0x6AD538 when the debug level (0x67E7D0)
// is above 0, then sleeps 4000 us (0x322160) while the call is busy; returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x296410, GsRpcSync296410, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t kClient = 0x680340u;
    if (arg(ctx, 0) != 0)
    {
        call(rdram, ctx, runtime, 0x324DB8u, {kClient});
        return finish(reg64(ctx, 2));
    }
    if (static_cast<int32_t>(g.ld32(0x67E7D0u)) > 0)
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD538u});
    setReg64(ctx, 16, sext(0x680000u));
    while (call(rdram, ctx, runtime, 0x324DB8u, {kClient}) != 0)
        call(rdram, ctx, runtime, 0x322160u, {0xFA0u});
    return finish(0);
}
