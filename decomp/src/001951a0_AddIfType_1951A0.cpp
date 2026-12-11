// 0x1951A0 AddIfType_1951A0(atomic, list): finds the atomic's type: among the plugin entries of atomic->+0x18
// (CountUsedPluginEntries_286D88 0x286D88, GetTableEntry16_286D58 0x286D58) the first of kind 1 (GetField4_287088
// 0x287088) whose name (GetField0_287080 0x287080) contains "atomicType" (strstr 0x317470, 0x699AD0) gives its first
// value (GetArrayEntry_287090 0x287090 with 0) when that is at most 3; else the type is 1. When it equals list->+0 the
// atomic is pushed onto the list's chain +4 (an 8-byte node {atomic, next}, Alloc 0x2023C0 with 2). Returns atomic.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1951A0, AddIfType_1951A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t atomic = arg(ctx, 0), list = arg(ctx, 1);
    const uint64_t atomic64 = reg64(ctx, 4), list64 = reg64(ctx, 5);
    const Frame frame(ctx, 0xA0);
    if (atomic64 == 0)
        return ret(ctx, atomic);
    if (list64 == 0)
        return ret(ctx, atomic);
    int64_t type = 1;
    if (const uint32_t entries = g.ld32(atomic + 0x18); entries != 0)
    {
        call(rdram, ctx, runtime, 0x286D88u, {entries});
        const int64_t count = static_cast<int64_t>(reg64(ctx, 2));
        for (int64_t i = 0; i < count; ++i)
        {
            const uint32_t entry = call(rdram, ctx, runtime, 0x286D58u, {entries, static_cast<uint32_t>(i)});
            call(rdram, ctx, runtime, 0x287088u, {entry});
            const uint64_t kind = reg64(ctx, 2);
            call(rdram, ctx, runtime, 0x287080u, {entry});
            if (kind != 1)
                continue;
            setReg64(ctx, 4, reg64(ctx, 2));
            setReg(ctx, 5, 0x699AD0u); // "atomicType"
            call(rdram, ctx, runtime, 0x317470u);
            if (reg64(ctx, 2) == 0)
                continue;
            call(rdram, ctx, runtime, 0x287090u, {entry, 0});
            const int64_t value = static_cast<int64_t>(reg64(ctx, 2));
            setReg(ctx, 4, 3);
            if (!(3 < value))
                type = value;
            break;
        }
    }
    if (type != static_cast<int64_t>(static_cast<int32_t>(g.ld32(list))))
        return ret(ctx, atomic);
    const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {8, 2});
    const uint32_t chain = g.ld32(list + 4);
    g.st32(list + 4, node);
    g.st32(node + 4, chain);
    g.st32(node, atomic);
    ret(ctx, atomic);
}
