// 0x24FA40 AttachToMatchingEntries(obj, table): table = {.., count +4, .., entries +0x10 (16 bytes each)}. For
// each entry, calls 0x2506C8(obj) and, when the result equals the entry's first word, stores obj at entry +0xC. Then
// calls 0x2264B8(obj) and 0x2266F0(obj, 0x24FA40 (this function), table). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24FA40, AttachToMatchingEntries, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), table = arg(ctx, 1);
    if (static_cast<int32_t>(g.ld32(table + 4)) > 0)
    {
        int32_t i = 0;
        do
        {
            const uint32_t id = call(rdram, ctx, runtime, 0x2506C8u, {o});
            const uint32_t entry = (static_cast<uint32_t>(i) << 4) + g.ld32(table + 0x10);
            const uint32_t key = g.ld32(entry);
            setReg(ctx, 4, entry);
            setReg(ctx, 5, key);
            if (id == key)
                g.st32(entry + 0xC, o);
            ++i;
        } while (i < static_cast<int32_t>(g.ld32(table + 4)));
    }
    call(rdram, ctx, runtime, 0x2264B8u, {o});
    call(rdram, ctx, runtime, 0x2266F0u, {o, 0x24FA40u, table});
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
