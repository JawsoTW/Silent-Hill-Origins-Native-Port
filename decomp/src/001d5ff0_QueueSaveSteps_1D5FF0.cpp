// 0x1D5FF0 QueueSaveSteps(script, withExtra): queues the steps of a save-data script. The current name
// (Global33EAD0 0x1F3750) is formatted with 0x6A1070 (sprintf 0x313F10), the two globals are swapped with 0
// (SwapGlobal6F882C / 6F8830), and the steps 0x14 (0x6A0F50), 1, 3, 4, 0x16 and, with withExtra, 0x13 (the
// formatted name) are added (AddRecord98_1D6180 with 0, 0, 0). Returns what the last one returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D5FF0, QueueSaveSteps, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const uint32_t script = arg(ctx, 0), withExtra = arg(ctx, 1);
    const Frame frame(ctx, 0x430);
    const uint32_t sp = frame.at(0);
    std::memcpy(mem(rdram, frame.at(0x420u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x410u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x400u)), &ctx->r[31], 8);
    const auto finish = [&](uint32_t v0) {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x420u)), 16);
        std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x410u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x400u)), 8);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto callWith = [&](uint32_t fn, std::initializer_list<uint32_t> v) {
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
        return callAt(fn);
    };

    const uint32_t name = callAt(0x1F3750u); // Global33EAD0 (script, withExtra)
    callWith(0x313F10u, {sp, 0x6A1070u, name}); // sprintf
    callWith(0x1D65A8u, {script, 0u});          // SwapGlobal6F882C
    callWith(0x1D65B8u, {script, 0u});          // SwapGlobal6F8830
    const uint32_t steps[5][2] = {{0x14u, 0x6A0F50u}, {1u, sp}, {3u, sp}, {4u, sp}, {0x16u, sp}};
    uint32_t last = 0;
    for (const auto &st : steps)
        last = callWith(0x1D6180u, {script, st[0], st[1], 0u, 0u, 0u}); // AddRecord98 (a3, t0, t1 = 0)
    setReg(ctx, 4, script);
    if (withExtra != 0)
        last = callWith(0x1D6180u, {script, 0x13u, sp, 0u, 0u, 0u});
    return finish(last);
}
