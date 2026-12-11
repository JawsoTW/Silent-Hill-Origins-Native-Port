// 0x165290 FindHookedPlugin_165290(obj, out): when *out is still 0, goes through the chain of plugin tables from
// obj+4 (each +4 -> the next) and their used entries (CountUsedPluginEntries_286E90 / GetTableEntry16_286E60); at
// the first entry whose name + 2 (GetField0_287080) the hook at 0x7310B0 says no to (hook(0x693E40, name + 2)),
// *out = its first array entry (GetField4_287088, then GetArrayEntry_2870B0(entry, 0)). Returns obj.
#include "ps2x_decomp.h"

// PS2RECOMP-QUIRK: the count test (blez on the callee's 64-bit result) looks at the low 32 bits only in PS2Recomp;
// the real EE tests all 64 bits (see RECOMP_QUIRKS.md).

PS2X_DECOMP(0x165290, FindHookedPlugin_165290, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    static const struct { int reg; uint32_t at; } saves[] = {{22, 0x30}, {23, 0x20}, {16, 0x90}, {17, 0x80}, {18, 0x70}, {19, 0x60}, {20, 0x50}, {21, 0x40}, {30, 0x10}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t objReg = reg64(ctx, 4), outReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    setReg64(ctx, 23, outReg);
    setReg64(ctx, 22, objReg);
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
    uint32_t table = g.ld32(obj + 4u);
    setReg(ctx, 18, table);
    if (table == 0)
        return finish();
    table = g.ld32(table + 4u);
    setReg(ctx, 18, table);
    setReg(ctx, 30, 0x730000u);
    if (table == 0)
        return finish();
    for (;;)
    {
        setReg(ctx, 4, table);
        setReg(ctx, 17, 0u);
        call(rdram, ctx, runtime, 0x286E90u, {}); // CountUsedPluginEntries_286E90(table)
        const uint64_t count = reg64(ctx, 2);
        setReg64(ctx, 19, count);
        setReg(ctx, 2, 0u);
        bool found = false;
        if (static_cast<int32_t>(count) > 0) // PS2RECOMP-QUIRK: low 32 bits only
        {
            setReg(ctx, 21, 0x73108Cu);
            setReg(ctx, 20, 0x690000u);
            for (uint64_t i = 0;;)
            {
                setReg64(ctx, 5, i);
                setReg(ctx, 4, table);
                call(rdram, ctx, runtime, 0x286E60u, {}); // GetTableEntry16_286E60(table, i)
                const uint64_t entry = reg64(ctx, 2);
                setReg64(ctx, 16, entry);
                setReg64(ctx, 4, entry);
                call(rdram, ctx, runtime, 0x287080u, {}); // GetField0_287080(entry): its name
                const uint32_t hook = g.ld32(0x7310B0u);
                setReg(ctx, 3, hook);
                setReg(ctx, 5, static_cast<uint32_t>(reg64(ctx, 2)) + 2u);
                setReg(ctx, 4, 0x693E40u);
                call(rdram, ctx, runtime, hook, {}); // hook(0x693E40, name + 2)
                ++i;
                setReg64(ctx, 17, i);
                if (reg64(ctx, 2) == 0)
                {
                    setReg64(ctx, 4, entry);
                    call(rdram, ctx, runtime, 0x287088u, {}); // GetField4_287088(entry)
                    setReg64(ctx, 4, entry);
                    setReg(ctx, 5, 0u);
                    call(rdram, ctx, runtime, 0x2870B0u, {}); // GetArrayEntry_2870B0(entry, 0)
                    g.st32(out, static_cast<uint32_t>(reg64(ctx, 2)));
                    found = true;
                    break;
                }
                const bool more = static_cast<int64_t>(i) < static_cast<int64_t>(count);
                setReg(ctx, 2, more ? 1u : 0u);
                setReg64(ctx, 5, i);
                if (!more)
                    break;
            }
            if (!found)
                setReg(ctx, 2, 0u);
        }
        if (found)
            return finish();
        const uint32_t next = g.ld32(table + 4u);
        setReg(ctx, 4, next);
        setReg(ctx, 18, next);
        if (next == 0)
            break;
        table = next;
    }
    finish();
}
