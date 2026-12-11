// 0x192738 PollPad_192738(port, slot): with no pad system yet (Global339DA0_1D8800 0x1D8800 is 0) it drops the
// handler 0x338B40 (func_1AE070 0x1AE070 with 3, Clear_180ED8 0x180ED8 while 0x338B48 is set, func_1AFB78 0x1AFB78
// (0x339168, 0, 1); 0x338B38 = 1), sets 0x338B44 = -1 and returns 1. Else reads the pad state (PadGetState
// 0x293E90); a changed state is kept in 0x338B44 and a new state of 0 remakes the handler (CreateHandler_1924C0
// 0x1924C0). Returns 1 for the states 2 and 6, but 0 (after func_1925E8 0x1925E8 (0, 0)) while 0x338B38 is set or
// Addr6F8948 (0x1D8030)->+0 is above 2.0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: the c.lt.s compare follows IEEE rules (NaN, Inf, denormals) where the EE has none (see upper_fpu.h
// and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x192738, PollPad_192738, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t port = reg64(ctx, 4), slot = reg64(ctx, 5);
    const Frame frame(ctx, 0x30);
    constexpr uint32_t kHandler = 0x338B40u, kState = 0x338B44u, kFlag = 0x338B48u, kDone = 0x338B38u;
    call(rdram, ctx, runtime, 0x1D8800u);
    if (reg64(ctx, 2) == 0)
    {
        setReg(ctx, 5, 3);
        if (const uint32_t handler = g.ld32(kHandler); handler != 0)
        {
            call(rdram, ctx, runtime, 0x1AE070u, {handler, 3});
            if (g.ld32(kFlag) != 0)
                call(rdram, ctx, runtime, 0x180ED8u);
            g.st32(kFlag, 0);
            const uint32_t owner = g.ld32(0x339168u);
            g.st32(kHandler, 0);
            call(rdram, ctx, runtime, 0x1AFB78u, {owner, 0, 1});
            g.st32(kDone, 1);
        }
        g.st32(kState, 0xFFFFFFFFu);
        setReg(ctx, 3, 0x340000u);
        return ret(ctx, 1u);
    }
    setReg64(ctx, 4, port);
    setReg64(ctx, 5, slot);
    call(rdram, ctx, runtime, 0x293E90u);
    const int64_t state = static_cast<int64_t>(reg64(ctx, 2));
    if (static_cast<int64_t>(static_cast<int32_t>(g.ld32(kState))) != state)
    {
        g.st32(kState, static_cast<uint32_t>(state));
        if (state == 0)
            call(rdram, ctx, runtime, 0x1924C0u);
    }
    uint32_t result = (state == 6 || state == 2) ? 1u : 0u;
    const uint32_t holder = call(rdram, ctx, runtime, 0x1D8030u);
    bool reset = g.ld32(kDone) != 0;
    if (!reset)
    {
        ctx->f[1] = g.ldf(holder);
        ctx->f[0] = 2.0f;
        reset = lt_s(2.0f, ctx->f[1]);
    }
    if (reset)
    {
        call(rdram, ctx, runtime, 0x1925E8u, {0, 0});
        result = 0;
    }
    setReg(ctx, 4, 0);
    ret(ctx, result);
}
