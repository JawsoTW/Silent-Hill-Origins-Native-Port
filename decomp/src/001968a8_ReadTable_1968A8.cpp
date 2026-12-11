// 0x1968A8 ReadTable_1968A8(stream): reads two header words into the stack (func_24D518 (0x24D518)(stream, dst, 4)
// each), allocates the 8-byte table {count, entries} (func_2023C0 (0x2023C0)(8, 2)), reads its count, allocates the
// 32-byte entries (func_202490 (0x202490)(count << 5, 2)) and reads them; returns the table
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1968A8, ReadTable_1968A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const Frame frame(ctx, 0x40);
    for (const uint32_t header : {frame.at(0), frame.at(4)})
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, header);
        setReg(ctx, 6, 4);
        call(rdram, ctx, runtime, 0x24D518u);
    }
    call(rdram, ctx, runtime, 0x2023C0u, {8, 2});
    const uint64_t table = reg64(ctx, 2);
    setReg64(ctx, 4, stream);
    setReg64(ctx, 5, table);
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x24D518u);
    const uint32_t t = static_cast<uint32_t>(table);
    call(rdram, ctx, runtime, 0x202490u, {g.ld32(t) << 5, 2});
    const uint64_t entries = reg64(ctx, 2);
    g.st32(t + 4, static_cast<uint32_t>(entries));
    setReg64(ctx, 4, stream);
    setReg64(ctx, 5, entries);
    setReg(ctx, 6, g.ld32(t) << 5);
    call(rdram, ctx, runtime, 0x24D518u);
    setReg64(ctx, 2, table);
    retVoid(ctx);
}
