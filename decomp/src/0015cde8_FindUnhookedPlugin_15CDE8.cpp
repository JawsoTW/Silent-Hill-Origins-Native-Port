// 0x15CDE8 FindUnhookedPlugin_15CDE8(obj, out): when *out is still 0, goes through the used plugin entries of
// obj+0x18 (CountUsedPluginEntries_286D88 / GetTableEntry16_286D58, each entry's GetField0_287080) and asks the
// hook at 0x7310B0 about each (hook(0x6930A8, field)); at the first one it says no to, *out = obj. Returns obj.
#include "ps2x_decomp.h"

// PS2RECOMP-QUIRK: the count test (blez on the callee's 64-bit result) looks at the low 32 bits only in PS2Recomp;
// the real EE tests all 64 bits (see RECOMP_QUIRKS.md).

PS2X_DECOMP(0x15CDE8, FindUnhookedPlugin_15CDE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    static const struct { int reg; uint32_t at; } saves[] = {{18, 0x50}, {20, 0x30}, {16, 0x70}, {17, 0x60}, {19, 0x40}, {21, 0x20}, {22, 0x10}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t objReg = reg64(ctx, 4), outReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    setReg64(ctx, 20, outReg);
    setReg64(ctx, 18, objReg);
    const auto finish = [&]() {
        setReg64(ctx, 2, objReg);
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        retVoid(ctx);
    };
    setReg(ctx, 2, g.ld32(out));
    if (g.ld32(out) != 0)
        return finish();
    const uint32_t table = g.ld32(obj + 0x18u);
    setReg(ctx, 19, table);
    setReg(ctx, 16, 0u);
    setReg(ctx, 4, table);
    call(rdram, ctx, runtime, 0x286D88u, {}); // CountUsedPluginEntries_286D88(table)
    const uint64_t count = reg64(ctx, 2);
    setReg64(ctx, 17, count);
    setReg(ctx, 2, 0x730000u);
    if (static_cast<int32_t>(count) <= 0) // PS2RECOMP-QUIRK: low 32 bits only
        return finish();
    setReg(ctx, 22, 0x690000u);
    setReg(ctx, 21, 0x73108Cu);
    for (uint64_t i = 0;;)
    {
        setReg64(ctx, 5, i);
        setReg(ctx, 4, table);
        call(rdram, ctx, runtime, 0x286D58u, {}); // GetTableEntry16_286D58(table, i)
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x287080u, {}); // GetField0_287080(entry)
        const uint32_t hook = g.ld32(0x7310B0u);
        setReg(ctx, 3, hook);
        setReg64(ctx, 5, reg64(ctx, 2));
        setReg(ctx, 4, 0x6930A8u);
        call(rdram, ctx, runtime, hook, {}); // hook(0x6930A8, field)
        ++i;
        setReg64(ctx, 16, i);
        if (reg64(ctx, 2) == 0)
        {
            g.st32(out, obj);
            return finish();
        }
        const bool more = static_cast<int64_t>(i) < static_cast<int64_t>(count);
        setReg(ctx, 2, more ? 1u : 0u);
        setReg64(ctx, 5, i);
        if (!more)
            break;
    }
    finish();
}
