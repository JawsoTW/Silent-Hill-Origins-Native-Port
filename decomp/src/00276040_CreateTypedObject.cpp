// 0x276040 CreateTypedObject(id, count, data, value (f12)): finds the type entry with this id in the table at
// 0x705668 (0x30 bytes each, count at gp-0x784C; see 0x275CF8) and allocates an object for it from the RenderWare
// allocator (*0x7310D0, flags 0x3001B) of count * entry[+8] + entry[+0x2C] + 0x18 bytes: +0 entry, +4 count, +8 data,
// +0xC value, +0x10 = the object + 0x18 (the records), +0x14 = after the records when entry[+0x2C] > 0, else 0.
// Returns the object (the allocation is not checked), or 0 with error {0x1B7, 0x24A120(2)} (0x24A068) for an
// unknown id. The game's search is unrolled by four; the values it leaves in a1-a3 are kept for the callees.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x276040, CreateTypedObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the error record is built at +0
    constexpr uint32_t kTable = 0x705668u, kEntrySize = 0x30u;
    const uint32_t id = arg(ctx, 0), count = arg(ctx, 1), data = arg(ctx, 2);
    const float value = ctx->f[12];
    const float savedF20 = ctx->f[20];
    ctx->f[20] = value; // the game keeps the value in f20 across its calls
    const int32_t types = static_cast<int32_t>(g.ld32(reg(ctx, 28) - 0x784Cu));

    // the search: the index the game has in a3 when it finds the entry (in the groups of four, the group's first)
    uint32_t entry = 0, a3 = 0;
    const int32_t rest = types & 3;
    for (int32_t i = 0; i < types; ++i)
    {
        if (g.ld32(kTable + static_cast<uint32_t>(i) * kEntrySize) == id)
        {
            entry = kTable + static_cast<uint32_t>(i) * kEntrySize;
            a3 = i < rest ? static_cast<uint32_t>(i) : static_cast<uint32_t>(i - ((i - rest) & 3));
            break;
        }
    }
    if (entry == 0)
    {
        if (types > 0) // what the search leaves: the last entry, the one after it, the count
        {
            setReg(ctx, 5, kTable + static_cast<uint32_t>(types - 1) * kEntrySize);
            setReg(ctx, 6, kTable + static_cast<uint32_t>(types) * kEntrySize);
            setReg(ctx, 7, static_cast<uint32_t>(types));
        }
        else
            setReg(ctx, 7, 0);
        const uint32_t record = stackFrame.at(0);
        g.st32(record, 0x1B7u);
        setReg(ctx, 4, 2);
        g.st32(record + 4u, call(rdram, ctx, runtime, 0x24A120u));
        setReg(ctx, 4, record);
        call(rdram, ctx, runtime, 0x24A068u);
        ctx->f[20] = savedF20;
        return ret(ctx, 0);
    }

    const uint32_t recordsSize = count * g.ld32(entry + 8u);
    setReg(ctx, 4, recordsSize + g.ld32(entry + 0x2Cu) + 0x18u);
    setReg(ctx, 5, 0x3001Bu);
    setReg(ctx, 6, 0x730000u);
    setReg(ctx, 7, a3);
    const uint32_t object = call(rdram, ctx, runtime, g.ld32(0x7310D0u));
    const uint32_t records = object + 0x18u;
    g.st32(object + 8u, data);
    g.st32(object + 4u, count);
    g.stf(object + 0xCu, value);
    const int32_t extra = static_cast<int32_t>(g.ld32(entry + 0x2Cu));
    g.st32(object + 0x0u, entry);
    g.st32(object + 0x10u, records);
    if (extra > 0)
        g.st32(object + 0x14u, count * g.ld32(entry + 8u) + records);
    else
        g.st32(object + 0x14u, 0);
    ctx->f[20] = savedF20;
    return ret(ctx, object);
}
