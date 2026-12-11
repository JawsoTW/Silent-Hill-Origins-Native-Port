// 0x293728 PadLibraryInit(mode) (pad library): the first time (0x67E720 clear) binds the two pad RPC clients,
// 0x707640 to server 0x80000100 and 0x707668 to 0x80000101 (0x3249D8, retried after a 0x10000 busy-wait until the
// client's server pointer +0x24 is set), then asks the pad module for its version (0x2943E0). A version whose
// major part (>> 8) is not 4 returns 0, first printing two messages when 0x67E724 is set (0x6ACEE8, then
// 0x6ACF10 with 4, 0, major, minor). Otherwise, and on every later call, it clears the pad tables (PadInit 0x2938C0(mode)),
// sets 0x67E720 and returns PadInit's result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x293728, PadLibraryInit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    static const int kSave[4] = {16, 17, 18, 19};
    static const uint32_t kAt[4] = {0x00, 0x10, 0x20, 0x30};
    for (int i = 0; i < 4; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 4; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(kAt[i])));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x40)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t kInitDone = 0x67E720u, kVerbose = 0x67E724u;
    const uint64_t mode = reg64(ctx, 4);
    setReg64(ctx, 19, sext(0x680000u));
    setReg64(ctx, 18, mode);
    auto padInit = [&]() {
        call(rdram, ctx, runtime, 0x2938C0u, {static_cast<uint32_t>(mode)});
        setReg64(ctx, 3, 1);
        g.st32(kInitDone, 1);
        return finish(reg64(ctx, 2));
    };
    if (g.ld32(kInitDone) != 0)
        return padInit();

    // bind client 0 (the busy-wait only between tries; in registers it leaves v0 = v1 = -1)
    const uint32_t client0 = 0x707640u, client1 = 0x707668u;
    setReg64(ctx, 17, sext(0x700000u));
    setReg64(ctx, 16, sext(client0));
    for (bool first = true;; first = false)
    {
        if (!first)
        {
            for (int32_t spin = 0x10000; spin != -1; --spin)
            {
            }
            setReg64(ctx, 2, ~0ull);
            setReg64(ctx, 3, ~0ull);
        }
        call(rdram, ctx, runtime, 0x3249D8u, {client0, 0x80000100u, 0u});
        setReg64(ctx, 3, sext(g.ld32(client0 + 0x24u)));
        if (g.ld32(client0 + 0x24u) != 0)
            break;
        setReg64(ctx, 2, 0x10000u);
    }
    setReg64(ctx, 2, 0x10000u);
    setReg64(ctx, 17, sext(client0));
    setReg64(ctx, 16, sext(client1));
    for (bool first = true;; first = false)
    {
        if (!first)
        {
            for (int32_t spin = 0x10000; spin != -1; --spin)
            {
            }
            setReg64(ctx, 2, ~0ull);
            setReg64(ctx, 3, ~0ull);
        }
        call(rdram, ctx, runtime, 0x3249D8u, {client1, 0x80000101u, 0u});
        setReg64(ctx, 3, sext(g.ld32(client0 + 0x4Cu)));
        if (g.ld32(client0 + 0x4Cu) != 0)
            break;
        setReg64(ctx, 2, 0x10000u);
    }
    setReg64(ctx, 2, 0x10000u);

    const uint32_t version = call(rdram, ctx, runtime, 0x2943E0u);
    const int32_t major = static_cast<int32_t>(version) >> 8;
    setReg64(ctx, 17, reg64(ctx, 2));
    setReg64(ctx, 16, sext(static_cast<uint32_t>(major)));
    if (major == 4)
        return padInit();
    const uint32_t verbose = g.ld32(kVerbose);
    setReg64(ctx, 3, sext(verbose));
    setReg64(ctx, 2, sext(0x680000u));
    setReg64(ctx, 4, sext(0x6B0000u));
    if (verbose != 0)
    {
        call(rdram, ctx, runtime, 0x323AF0u, {0x6ACEE8u});
        call(rdram, ctx, runtime, 0x323AF0u, {0x6ACF10u, 4u, 0u, static_cast<uint32_t>(major), version & 0xFFu});
    }
    return finish(0);
}
