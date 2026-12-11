// 0x294450 GsResetGraph294450(mode, interlace, videoMode, frameMode): sceGsResetGraph. The arguments are shorts.
//  mode 0: full reset. GS CSR = 0x200 (reset); the library state (0x2945E0(): 0x67E770) gets +0 interlace,
//          +2 videoMode, +4 frameMode != 0, +6 the GS revision (CSR bits 16-23); 0x321660(0xFF00) (the kernel's
//          GS reset); if +8 is set (a pending vsync handler): 0x321D58(2), 0x321020(2, +0xC), then +0xC = +8 = 0.
//          Then SetGsCrt (0x320F20: interlace & 1, videoMode & 0xFF, frameMode & 1), a tail call.
//  mode 1: GS CSR = 0x100 (flush) only; returns 0x12001000 (the CSR address the game leaves in v0).
//  mode 5: the state as for mode 0 without the reset or the handler, then SetGsCrt.
//  other modes: nothing (returns 1 for a negative mode, 5 for 2-4 and 6+).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x294450, GsResetGraph294450, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kCsr = 0x12001000u;
    Frame frame(ctx, 0x50);
    static const int kSave[4] = {16, 17, 18, 19};
    static const uint32_t kAt[4] = {0x00, 0x10, 0x20, 0x30};
    for (int i = 0; i < 4; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    auto restore = [&]() {
        for (int i = 0; i < 4; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(kAt[i])));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x40)));
    };
    auto finish = [&](uint64_t v0) {
        restore();
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    // the arguments as the game shifts them: a1-a3 stay << 16 in their registers
    const int32_t mode = static_cast<int16_t>(arg(ctx, 0));
    const int32_t interlace = static_cast<int16_t>(arg(ctx, 1));
    const int32_t videoMode = static_cast<int16_t>(arg(ctx, 2));
    const int32_t frameMode = static_cast<int16_t>(arg(ctx, 3));
    setReg64(ctx, 4, sext(static_cast<uint32_t>(mode)));
    for (int r = 5; r <= 7; ++r)
        setReg64(ctx, r, sext(reg(ctx, r) << 16));
    setReg64(ctx, 17, sext(static_cast<uint32_t>(interlace)));
    setReg64(ctx, 18, sext(static_cast<uint32_t>(videoMode)));
    setReg64(ctx, 19, sext(static_cast<uint32_t>(frameMode)));
    if (mode == 1)
    {
        g.st64(kCsr, 0x100u);
        return finish(kCsr);
    }
    if (mode != 0 && mode != 5)
        return finish(mode < 2 ? 1u : 5u);
    const uint32_t state = call(rdram, ctx, runtime, 0x2945E0u, {}); // a0-a3 go on as they are
    setReg64(ctx, 16, reg64(ctx, 2));
    uint64_t v0;
    if (mode == 0)
    {
        g.st64(kCsr, 0x200u);
        g.st16(state, static_cast<uint16_t>(interlace));
        const uint64_t csr = g.ld64(kCsr);
        g.st16(state + 2u, static_cast<uint16_t>(videoMode));
        g.st16(state + 6u, static_cast<uint16_t>((csr >> 16) & 0xFFu));
        call(rdram, ctx, runtime, 0x321660u, {0xFF00u});
        g.st16(state + 4u, frameMode != 0 ? 1u : 0u);
        v0 = sext(g.ld32(state + 8u));
        if (v0 != 0)
        {
            call(rdram, ctx, runtime, 0x321D58u, {2u});
            call(rdram, ctx, runtime, 0x321020u, {2u, g.ld32(state + 0xCu)});
            v0 = reg64(ctx, 2);
            g.st32(state + 0xCu, 0);
            g.st32(state + 8u, 0);
        }
    }
    else
    {
        const uint64_t csr = g.ld64(kCsr);
        g.st16(state + 4u, frameMode != 0 ? 1u : 0u);
        g.st16(state, static_cast<uint16_t>(interlace));
        v0 = (csr >> 16) & 0xFFu;
        g.st16(state + 2u, static_cast<uint16_t>(videoMode));
        g.st16(state + 6u, static_cast<uint16_t>(v0));
        setReg64(ctx, 3, kCsr);
    }
    // SetGsCrt, as the game's tail jump: the frame is gone and ra is the caller's
    restore();
    setReg64(ctx, 2, v0);
    setReg64(ctx, 4, static_cast<uint32_t>(interlace) & 1u);
    setReg64(ctx, 5, static_cast<uint32_t>(videoMode) & 0xFFu);
    setReg64(ctx, 6, static_cast<uint32_t>(frameMode) & 1u);
    call(rdram, ctx, runtime, 0x320F20u);
    ctx->pc = reg(ctx, 31);
}
