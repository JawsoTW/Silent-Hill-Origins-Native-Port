// 0x2F0030 WriteRecordTable (table, stream): writes a 0 tag word (0x249E08(stream, &tag, 4), an 0x80-byte stack frame), then the header (0x2EF478(
// table->+0x14, stream)), then for each of the table->+4 records (0x20 bytes each from table->+0x10): its 0x1C bytes from
// +4 (0x249D70) and the record index its first word points at ((word - base) >> 5); 0 when any write fails, else 1
#include "decomp_d.h"

PS2X_DECOMP(0x2F0030, WriteRecordTable, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t table = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t tag = frame.at(0), index = frame.at(4);
    g.st32(tag, 0);
    jal(rdram, ctx, runtime, 0x249E08u, {stream, tag, 4u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2EF478u, {g.ld32(table + 0x14), stream});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t base = g.ld32(table + 0x10);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(table + 4)); ++i)
    {
        const uint32_t record = base + static_cast<uint32_t>(i) * 0x20;
        jal(rdram, ctx, runtime, 0x249D70u, {stream, record + 4, 0x1Cu});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(index, static_cast<uint32_t>(static_cast<int32_t>(g.ld32(record) - base) >> 5));
        jal(rdram, ctx, runtime, 0x249E08u, {stream, index, 4u});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    ret(ctx, 1);
}
