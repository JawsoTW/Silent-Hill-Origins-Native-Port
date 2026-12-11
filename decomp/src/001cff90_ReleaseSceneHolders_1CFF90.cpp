// 0x1CFF90 ReleaseSceneHolders(): unless the flag at 0x339A08 is set, ends the action of the object at 0x339168
// (when its +0x244 is set it is first cleared with Clear_180ED8, the action ends with EndAction_1AFB78(obj, 0, 0)
// and +0x244 becomes 0; otherwise EndAction_1AFB78(obj, 0, 1)), sets the flag SetFlag339D90(1, 0) and lets go of
// the four holders at 0x6B4330, 0x6B4340, 0x6F86C0 and 0x6B43B8: each one that is not the shared one at 0x701A70
// and is not empty is passed to NotifyAndRelease(&{holder, 0}). Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CFF90, ReleaseSceneHolders, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);

    setReg(ctx, 2, 0x340000u);
    const uint32_t busy = g.ld32(0x339A08u);
    setReg(ctx, 3, busy);
    if (busy == 0)
    {
        const uint32_t obj = g.ld32(0x339168u);
        setReg(ctx, 2, 0x340000u);
        setReg(ctx, 16, obj);
        setReg(ctx, 3, g.ld32(obj + 0x244u));
        setReg(ctx, 4, obj);
        if (g.ld32(obj + 0x244u) != 0)
        {
            callAt(0x180ED8u); // Clear_180ED8(obj)
            setReg(ctx, 4, obj);
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 0u);
            callAt(0x1AFB78u); // EndAction_1AFB78(obj, 0, 0)
            g.st32(obj + 0x244u, 0u);
        }
        else
        {
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 1u);
            callAt(0x1AFB78u); // EndAction_1AFB78(obj, 0, 1)
        }
        setReg(ctx, 4, 1u);
        setReg(ctx, 5, 0u);
        callAt(0x1D81A0u); // SetFlag339D90(1, 0)

        setReg(ctx, 16, 0x700000u);
        static const uint32_t holders[] = {0x6B4330u, 0x6B4340u, 0x6F86C0u, 0x6B43B8u};
        for (const uint32_t at : holders)
        {
            const uint32_t holder = g.ld32(at);
            const uint32_t shared = g.ld32(0x701A70u);
            setReg(ctx, 4, holder);
            setReg(ctx, 3, shared);
            if (holder == shared)
                continue;
            setReg(ctx, 2, g.ld32(holder));
            if (g.ld32(holder) == 0)
                continue;
            g.st32(sp, holder);
            setReg(ctx, 4, sp);
            g.st32(sp + 4u, 0u);
            callAt(0x1FF460u); // NotifyAndRelease(&{holder, 0})
        }
    }

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    ret(ctx, 0u);
}
