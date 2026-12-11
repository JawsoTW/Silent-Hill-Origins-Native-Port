// 0x196A98 ReadArray_196A98(stream): reads three header words into the stack (func_24D518 (0x24D518)(stream, dst,
// 4) each); for a count (the third) > 0 makes the record {count, entries} (func_2023C0 (0x2023C0)(8, 2)) and reads
// count 12-byte entries (func_202490 (0x202490)(count * 12, 2), func_24D518); returns it, or 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x196A98, ReadArray_196A98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const Frame frame(ctx, 0x50);
    for (uint32_t i = 0; i < 3; ++i)
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, frame.at(4 * i));
        setReg(ctx, 6, 4);
        call(rdram, ctx, runtime, 0x24D518u);
    }
    const int32_t count = static_cast<int32_t>(g.ld32(frame.at(8)));
    setReg(ctx, 4, 8);
    if (count <= 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x2023C0u, {8, 2});
    const uint64_t recordWhole = reg64(ctx, 2);
    const uint32_t record = static_cast<uint32_t>(recordWhole);
    const uint32_t n = g.ld32(frame.at(8));
    g.st32(record, n);
    call(rdram, ctx, runtime, 0x202490u, {n * 12u, 2});
    const uint64_t entries = reg64(ctx, 2);
    g.st32(record + 4, static_cast<uint32_t>(entries));
    setReg64(ctx, 4, stream);
    setReg64(ctx, 5, entries);
    setReg(ctx, 6, g.ld32(record) * 12u);
    call(rdram, ctx, runtime, 0x24D518u);
    setReg64(ctx, 2, recordWhole);
    retVoid(ctx);
}
