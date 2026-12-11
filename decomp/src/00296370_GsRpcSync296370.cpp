// 0x296370 GsRpcSync296370(mode): the same for the RPC client at 0x67F990, which also has a pending flag at
// 0x67E7F4. mode != 0: 1 if the flag is set or the call is busy (0x324DB8), else 0. mode 0: prints the message at
// 0x6AD528 when the debug level (0x67E7D0) is above 0, then sleeps 4000 us (0x322160) while the flag is set or the
// call is busy; returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x296370, GsRpcSync296370, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 17));
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 17, ld<uint64_t>(rdram, frame.at(0x10)));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x20)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t kClient = 0x67F990u, kPending = 0x67E7F4u;
    if (arg(ctx, 0) != 0)
    {
        if (g.ld32(kPending) != 0)
            return finish(1);
        return finish(call(rdram, ctx, runtime, 0x324DB8u, {kClient}) != 0 ? 1u : 0u);
    }
    if (static_cast<int32_t>(g.ld32(0x67E7D0u)) > 0)
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD528u});
    setReg64(ctx, 17, sext(0x680000u));
    setReg64(ctx, 16, sext(0x680000u));
    for (;;)
    {
        if (g.ld32(kPending) == 0 && call(rdram, ctx, runtime, 0x324DB8u, {kClient}) == 0)
            return finish(0);
        call(rdram, ctx, runtime, 0x322160u, {0xFA0u});
    }
}
