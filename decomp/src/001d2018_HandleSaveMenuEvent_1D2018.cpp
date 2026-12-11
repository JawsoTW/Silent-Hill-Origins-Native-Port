// 0x1D2018 HandleSaveMenuEvent_1D2018(menu, event): reacts to an event (kind *event) in the save menu (mode *menu).
// Kinds 13 and 14 first clear the flag at 0x339B48. In mode 0, kind 4 starts the mode (StartMode_339B30), clears
// the event and returns 1. In modes 10 and 11, kind 13 lists the save slots (ListSaveSlots_1D12C8) and kind 14 ends
// the scene (EndScene_1D1770(0)); both return 0, as do other kinds. In any other mode (mode 0 with a kind other than
// 4 too), kind 13 ends the scene (EndScene_1D1770(mode == 3)), and then the callback at 0x339B38 (when set) gets
// (menu, event, [0x339B3C]) and its answer is returned; without one it returns 0.
// (Its funcs2 start 0x1D2008 is the previous functions' last stack fixups.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D2018, HandleSaveMenuEvent_1D2018, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x0u)), &ctx->r[31], 8);
    const uint64_t menu = reg64(ctx, 4), event = reg64(ctx, 5);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    setReg64(ctx, 16, event);
    setReg64(ctx, 17, menu);
    setReg(ctx, 18, 0u);
    uint64_t result = 0;

    const uint32_t first = g.ld32(static_cast<uint32_t>(event)) - 0xDu;
    setReg(ctx, 2, first < 2u ? 1u : 0u);
    if (first < 2u)
    {
        setReg(ctx, 2, 0x340000u);
        g.st32(0x339B48u, 0u);
    }
    const auto body = [&]() {
        const uint32_t mode = g.ld32(static_cast<uint32_t>(menu));
        const uint32_t kind = g.ld32(static_cast<uint32_t>(event));
        setReg(ctx, 4, mode);
        setReg(ctx, 3, kind);
        if (mode == 0)
        {
            setReg(ctx, 2, 4u);
            if (kind == 4u)
            {
                setReg(ctx, 2, mode - 0xAu);
                setReg(ctx, 18, 1u);
                callAt(0x1D2118u); // StartMode_339B30(menu, event)
                result = 1;
                g.st32(static_cast<uint32_t>(event), 0u);
                return;
            }
        }
        setReg(ctx, 2, mode - 0xAu);
        if (mode - 0xAu < 2u)
        {
            setReg(ctx, 2, 0xEu); // (set in the delay slot of the kind 13 test)
            if (kind == 0xDu)
            {
                callAt(0x1D12C8u); // ListSaveSlots_1D12C8(mode, event)
                return;
            }
            setReg(ctx, 2, 0u);
            if (kind == 0xEu)
            {
                setReg(ctx, 4, 0u);
                callAt(0x1D1770u); // EndScene_1D1770(0)
            }
            return;
        }
        setReg(ctx, 2, 0xDu);
        if (kind == 0xDu)
        {
            setReg(ctx, 2, 0x340000u);
            setReg(ctx, 4, mode == 3u ? 1u : 0u);
            callAt(0x1D1770u); // EndScene_1D1770(mode == 3)
        }
        setReg(ctx, 2, 0x340000u);
        const uint32_t callback = g.ld32(0x339B38u);
        setReg(ctx, 3, callback);
        if (callback == 0)
            return;
        setReg64(ctx, 4, menu);
        setReg(ctx, 6, g.ld32(0x339B3Cu));
        setReg64(ctx, 5, event);
        result = callAt(callback); // callback(menu, event, [0x339B3C])
        setReg64(ctx, 18, result);
    };
    body();
    setReg64(ctx, 2, result);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x30u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x0u)), 8);
    retVoid(ctx);
}
