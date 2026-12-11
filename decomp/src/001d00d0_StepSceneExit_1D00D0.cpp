// 0x1D00D0 StepSceneExit(): one step of leaving the scene of the object at 0x339168. Returns 1 while it still has
// to wait, 0 once it is done.
// - With the flag at 0x339A08 set: lets go of the holder at 0x6B43B8, shows the controls (ShowControls_1CFCD8) with
//   the flag cleared, and returns 0.
// - With no object: returns 1.
// - Otherwise it fetches the object's two parts named at 0x6A0918 and 0x6A0928 (SendToNamed_1B2650). When the first
//   is there and active (+0x20) it lets go of the holder at 0x6CBD08, ends the object's action (EndAction_1AFB78(obj,
//   0, 1)), sets SetFlag339D90(1, 0), lets go of the holders at 0x6B4330, 0x6B4340, 0x6F86C0 and 0x6B43B8 and
//   returns 0. Else, when the second is there and active, it clears obj+0x244, ends the action the same way, sets
//   the flag, lets go of 0x6B4330 and 0x6B4340, calls Get_180F38, lets go of 0x6F86C0 and returns 0. Else 1.
// Letting go of a holder: unless it is the shared one at 0x701A70 or empty, NotifyAndRelease(&{holder, 0}).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D00D0, StepSceneExit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x40u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);
    const uint32_t objAt = 0x339168u, sharedAt = 0x701A70u;

    const auto release = [&](uint32_t at) {
        const uint32_t holder = g.ld32(at);
        setReg(ctx, 3, g.ld32(sharedAt));
        setReg(ctx, 4, holder);
        if (holder == g.ld32(sharedAt))
            return;
        setReg(ctx, 2, g.ld32(holder));
        if (g.ld32(holder) == 0)
            return;
        g.st32(sp, holder);
        setReg(ctx, 4, sp);
        g.st32(sp + 4u, 0u);
        callAt(0x1FF460u); // NotifyAndRelease(&{holder, 0})
    };
    const auto endAction = [&]() {
        setReg(ctx, 4, g.ld32(objAt));
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 1u);
        callAt(0x1AFB78u); // EndAction_1AFB78(obj, 0, 1)
        setReg(ctx, 4, 1u);
        setReg(ctx, 5, 0u);
        callAt(0x1D81A0u); // SetFlag339D90(1, 0)
        setReg(ctx, 16, 0x700000u);
    };

    const auto body = [&]() -> uint32_t {
        setReg(ctx, 3, 0x340000u);
        setReg(ctx, 16, 0x340000u);
        if (g.ld32(0x339A08u) != 0)
        {
            const uint32_t holder = g.ld32(0x6B43B8u);
            setReg(ctx, 4, 0x700000u);
            setReg(ctx, 5, holder);
            setReg(ctx, 3, g.ld32(sharedAt));
            if (holder != g.ld32(sharedAt))
            {
                setReg(ctx, 2, g.ld32(holder));
                setReg(ctx, 4, sp);
                if (g.ld32(holder) != 0)
                {
                    g.st32(sp, holder);
                    g.st32(sp + 4u, 0u);
                    callAt(0x1FF460u); // NotifyAndRelease(&{holder, 0})
                }
            }
            g.st32(0x339A08u, 0u);
            callAt(0x1CFCD8u); // ShowControls_1CFCD8
            return 0u;
        }
        const uint32_t obj = g.ld32(objAt);
        setReg(ctx, 16, obj);
        setReg(ctx, 18, 0x340000u);
        if (obj == 0)
            return 1u;
        setReg(ctx, 4, obj);
        setReg(ctx, 5, 0x6A0918u);
        const uint32_t first = callAt(0x1B2650u); // SendToNamed_1B2650(obj, 0x6A0918)
        setReg(ctx, 17, first);
        setReg(ctx, 5, 0x6A0928u);
        setReg(ctx, 4, obj);
        const uint32_t second = callAt(0x1B2650u); // SendToNamed_1B2650(obj, 0x6A0928)
        setReg(ctx, 3, second);
        if (first != 0 && g.ld32(first + 0x20u) != 0)
        {
            setReg(ctx, 2, 0x700000u);
            setReg(ctx, 16, 0x700000u);
            release(0x6CBD08u);
            endAction();
            for (const uint32_t at : {0x6B4330u, 0x6B4340u, 0x6F86C0u, 0x6B43B8u})
                release(at);
            return 0u;
        }
        if (first != 0)
            setReg(ctx, 2, 0x700000u);
        if (second == 0 || g.ld32(second + 0x20u) == 0)
            return 1u;
        g.st32(obj + 0x244u, 0u);
        endAction();
        release(0x6B4330u);
        release(0x6B4340u);
        callAt(0x180F38u); // Get_180F38
        release(0x6F86C0u);
        return 0u;
    };
    const uint32_t result = body();

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x40u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x30u)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    ret(ctx, result);
}
