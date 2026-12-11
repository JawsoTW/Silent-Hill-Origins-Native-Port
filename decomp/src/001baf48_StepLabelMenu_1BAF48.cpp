// 0x1BAF48 StepLabelMenu(menu, args): steps a label menu. When its label box (+0x35C) is blending (+0xDC) and the
// blend (BlendLabelBoxes_1BCFD8(box, args, args+4 as f12)) has just ended, the slots shift one way (+0xE0 set:
// +0x320 up, ShiftSlots5(menu, 1, 0)) or the other (+0x320 down, ShiftSlots5(menu, 0, 0)), the 64 bytes at block
// +0x44 +0xF8 are set to 1, the detail is shown (ShowDetail_1BBAB0), the current node (NthNode_2DC 0x1BE2D0) is kept
// in +0x308[+0x2AC] and +0x354 is cleared. Then the gauge is shown (ShowGauge_1BB078(menu, args)); the capture
// +0x360, when it has a first word, captures the current node (Capture_1BE628), else a set +0x328 is cleared and
// handled (CallHandler258_C4 0x1BE4B0). Last the dust +0x364 is updated (UpdateDust_1BD860) with args+4 and the
// two floats at +0xBD8 / +0xBDC of args+0x14; returns what that returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BAF48, StepLabelMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), args = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 16, menu);
    setReg(ctx, 17, args);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    const uint32_t box = g.ld32(menu + 0x35Cu);
    setReg(ctx, 4, box);
    setReg(ctx, 2, g.ld32(box + 0xDCu));
    if (g.ld32(box + 0xDCu) != 0)
    {
        ctx->f[12] = g.ldf(args + 4u);
        const uint32_t busy = callAt(0x1BCFD8u); // BlendLabelBoxes_1BCFD8
        setReg(ctx, 4, menu);
        if (busy == 0)
        {
            const uint32_t box2 = g.ld32(menu + 0x35Cu);
            setReg(ctx, 2, box2);
            setReg(ctx, 3, g.ld32(box2 + 0xE0u));
            setReg(ctx, 6, 0u);
            const bool up = g.ld32(box2 + 0xE0u) != 0;
            const uint32_t count = g.ld32(menu + 0x320u) + (up ? 1u : 0xFFFFFFFFu);
            setReg(ctx, 2, count);
            setReg(ctx, 5, up ? 1u : 0u);
            g.st32(menu + 0x320u, count);
            callAt(0x1BB6E0u); // ShiftSlots5
            setReg(ctx, 4, g.ld32(menu + 0x44u) + 0xF8u);
            setReg(ctx, 5, 1u);
            setReg(ctx, 6, 0x40u);
            callAt(0x3124F4u); // memset(block + 0xF8, 1, 64)
            setReg(ctx, 4, menu);
            callAt(0x1BBAB0u); // ShowDetail_1BBAB0
            setReg(ctx, 4, menu);
            const uint32_t node = callAt(0x1BE2D0u); // NthNode_2DC
            const uint32_t index = g.ld32(menu + 0x2ACu);
            setReg(ctx, 4, g.ld32(node));
            setReg(ctx, 3, menu + (index << 2));
            g.st32(menu + (index << 2) + 0x308u, g.ld32(node));
            g.st32(menu + 0x354u, 0u);
        }
    }
    setReg(ctx, 4, menu);
    setReg(ctx, 5, args);
    callAt(0x1BB078u); // ShowGauge_1BB078

    const uint32_t capture = g.ld32(menu + 0x360u);
    setReg(ctx, 2, capture);
    setReg(ctx, 3, g.ld32(capture));
    if (g.ld32(capture) != 0)
    {
        setReg(ctx, 4, menu);
        const uint32_t node = callAt(0x1BE2D0u); // NthNode_2DC
        setReg(ctx, 5, g.ld32(node));
        setReg(ctx, 4, g.ld32(menu + 0x360u));
        ctx->f[12] = g.ldf(args + 4u);
        callAt(0x1BE628u); // Capture_1BE628
    }
    else if (g.ld32(menu + 0x328u) != 0)
    {
        g.st32(menu + 0x328u, 0u);
        setReg(ctx, 4, menu);
        callAt(0x1BE4B0u); // CallHandler258_C4
    }
    const uint32_t info = g.ld32(args + 0x14u);
    setReg(ctx, 2, info);
    setReg(ctx, 4, g.ld32(menu + 0x364u));
    ctx->f[12] = g.ldf(args + 4u);
    ctx->f[14] = g.ldf(info + 0xBD8u);
    ctx->f[13] = g.ldf(info + 0xBDCu);
    const uint32_t v0 = callAt(0x1BD860u); // UpdateDust_1BD860
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    ret(ctx, v0);
}
