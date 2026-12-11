// 0x1DE5C8 AddToArrayOnce_1DE5C8(item, array): when array is set and IsSlotInUse(item, array) answers non-zero,
// looks for item among the array's words (from GetField0_24A5D0(array) up to ArrayElementAddr(array), asked again
// each step) and, when it is not there, appends it (*GrowArrayAppend24A270(array, 0) = item). Returns item.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DE5C8, AddToArrayOnce_1DE5C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x0u)), &ctx->r[31], 8);
    const uint64_t item = reg64(ctx, 4), array = reg64(ctx, 5);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    setReg64(ctx, 17, item);
    setReg64(ctx, 18, array);
    const auto body = [&]() {
        if (array == 0)
            return;
        callAt(0x2EF800u); // IsSlotInUse(item, array)
        if (reg64(ctx, 2) == 0)
            return;
        setReg64(ctx, 4, array);
        callAt(0x24A5D0u); // GetField0_24A5D0(array): the first word
        uint64_t at = reg64(ctx, 2);
        setReg64(ctx, 16, at);
        for (;;)
        {
            setReg64(ctx, 4, array);
            callAt(0x24A5D8u); // ArrayElementAddr(array): the end
            if (at == reg64(ctx, 2))
                break;
            const uint32_t word = g.ld32(static_cast<uint32_t>(at));
            setReg(ctx, 2, word);
            at = sext(static_cast<uint32_t>(at) + 4u);
            setReg64(ctx, 16, at);
            if (item == sext(word))
                return;
        }
        setReg64(ctx, 4, array);
        setReg(ctx, 5, 0u);
        const uint32_t slot = callAt(0x24A270u); // GrowArrayAppend24A270(array, 0)
        g.st32(slot, static_cast<uint32_t>(item));
    };
    body();
    setReg64(ctx, 2, item);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x30u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x0u)), 8);
    retVoid(ctx);
}
