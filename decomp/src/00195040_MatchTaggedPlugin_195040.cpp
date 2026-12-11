// 0x195040 MatchTaggedPlugin_195040(obj, query): query = {+0 wanted level, +4 found}. Goes through the used plugin
// entries of obj+0x18 (CountUsedPluginEntries_286D88 / GetTableEntry16_286D58) for the first one of kind 1
// (GetField4_287088) whose name (GetField0_287080) contains the text at 0x699AD0 (strstr); its level is its first
// array entry (GetArrayEntry_287090(entry, 0)) when that is 3 or less, else 1 (also 1 when nothing is found).
// When the level is the wanted one, query+4 = obj and it returns 0; otherwise it returns obj (also for a null obj
// or query).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x195040, MatchTaggedPlugin_195040, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    static const struct { int reg; uint32_t at; } saves[] = {{20, 0x50}, {21, 0x40}, {16, 0x90}, {17, 0x80}, {18, 0x70}, {19, 0x60}, {22, 0x30}, {23, 0x20}, {30, 0x10}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t objReg = reg64(ctx, 4), queryReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0), query = arg(ctx, 1);
    setReg64(ctx, 20, objReg);
    setReg64(ctx, 21, queryReg);
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        retVoid(ctx);
    };
    if (objReg == 0 || queryReg == 0)
        return finish(objReg);
    const uint32_t table = g.ld32(obj + 0x18u);
    setReg(ctx, 19, table);
    uint64_t level = 1;
    setReg(ctx, 22, 1u);
    if (table != 0)
    {
        setReg(ctx, 4, table);
        setReg(ctx, 18, 0u);
        call(rdram, ctx, runtime, 0x286D88u, {}); // CountUsedPluginEntries_286D88(table)
        const uint64_t count = reg64(ctx, 2);
        setReg(ctx, 30, 0x6A0000u);
        setReg64(ctx, 23, count);
        for (uint64_t i = 0;; ++i)
        {
            setReg64(ctx, 18, i);
            const bool more = static_cast<int64_t>(i) < static_cast<int64_t>(count);
            setReg(ctx, 2, more ? 1u : 0u);
            if (!more)
                break;
            setReg64(ctx, 5, i);
            setReg(ctx, 4, table);
            call(rdram, ctx, runtime, 0x286D58u, {}); // GetTableEntry16_286D58(table, i)
            const uint64_t entry = reg64(ctx, 2);
            setReg64(ctx, 17, entry);
            setReg64(ctx, 4, entry);
            call(rdram, ctx, runtime, 0x287088u, {}); // GetField4_287088(entry): its kind
            const uint64_t kind = reg64(ctx, 2);
            setReg64(ctx, 16, kind);
            setReg64(ctx, 4, entry);
            call(rdram, ctx, runtime, 0x287080u, {}); // GetField0_287080(entry): its name
            setReg(ctx, 3, 1u);
            if (kind != 1u)
                continue;
            setReg64(ctx, 4, reg64(ctx, 2));
            setReg(ctx, 5, 0x699AD0u);
            call(rdram, ctx, runtime, 0x317470u, {}); // strstr(name, 0x699AD0)
            setReg64(ctx, 4, entry);
            if (reg64(ctx, 2) == 0)
                continue;
            setReg(ctx, 5, 0u);
            call(rdram, ctx, runtime, 0x287090u, {}); // GetArrayEntry_287090(entry, 0)
            const uint64_t first = reg64(ctx, 2);
            setReg(ctx, 4, 3u);
            const bool big = 3 < static_cast<int64_t>(first);
            setReg(ctx, 3, big ? 1u : 0u);
            if (!big)
                level = first;
            setReg64(ctx, 22, level);
            break;
        }
    }
    setReg(ctx, 2, g.ld32(query));
    if (level != sext(g.ld32(query)))
        return finish(objReg);
    g.st32(query + 4u, obj);
    finish(0);
}
