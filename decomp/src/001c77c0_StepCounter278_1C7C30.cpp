// 0x1C77C0 StepCounter278_1C7C30(obj, i, up): counter = obj+0x278 + i*4, kind = the word at +0x10 of record i (0x14
// bytes) at 0x69F430. Up: counter += 1, wrapping to 0 at 2 for kind 0, at 4 for kind 2, at 10 otherwise. Down:
// counter -= 1, and below 0 it becomes 1 (kind 0), 3 (kind 2) or 9. Then 0x1C7C30(obj, i, old counter).
// (The game keeps i / old / obj in t0 / t1 / t2, and a3 changes on the way up; mirrored for the callee.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C77C0, StepCounter278_1C7C30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kCounters = 0x278, kKinds = 0x69F430u, kKindSize = 0x14, kKind = 0x10;
    const uint64_t obj64 = reg64(ctx, 4), i64 = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64), i = static_cast<uint32_t>(i64);
    const uint32_t slot = obj + kCounters + (i << 2);
    const uint32_t old = g.ld32(slot);
    auto kind = [&]() { return g.ld32(kKinds + i * kKindSize + kKind); };
    if (reg64(ctx, 6) != 0)
    {
        setReg(ctx, 7, 0x6A0000u);
        const uint32_t n = old + 1u;
        g.st32(slot, n);
        bool more = true;
        if (kind() == 0 && !(static_cast<int32_t>(n) < 2))
        {
            g.st32(slot, 0);
            more = false;
        }
        if (more)
        {
            setReg(ctx, 7, i << 2);
            if (kind() == 2 && !(static_cast<int32_t>(g.ld32(slot)) < 4))
                g.st32(slot, 0);
            else if (!(static_cast<int32_t>(g.ld32(slot)) < 10))
                g.st32(slot, 0);
        }
    }
    else
    {
        const uint32_t n = old - 1u;
        g.st32(slot, n);
        if (static_cast<int32_t>(n) < 0)
        {
            const uint32_t k = kind();
            g.st32(slot, k == 0 ? 1u : k == 2 ? 3u : 9u);
        }
    }
    setReg64(ctx, 8, i64);
    setReg(ctx, 9, old);
    setReg64(ctx, 10, obj64);
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, i64);
    setReg(ctx, 6, old);
    call(rdram, ctx, runtime, 0x1C7C30u);
    retVoid(ctx);
}
