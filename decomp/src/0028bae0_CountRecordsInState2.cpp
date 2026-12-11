// 0x28BAE0 CountRecordsInState2(record, unused, count) (reached through a pointer, and its own callback; its funcs2
// entry 0x28BAD8 starts with a dead epilogue): a record whose first word is 1 (0x289410) is a group: its records
// are walked with ForEachRecord110 (0x28B6D8(record, this function, count)); otherwise a record in state 2
// (0x289420) adds one to *count. Returns record.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28BAE0, CountRecordsInState2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t record = arg(ctx, 0), count = arg(ctx, 2);
    const bool group = call(rdram, ctx, runtime, 0x289410u, {record}) != 0;
    setReg(ctx, 5, 0x290000u); // the game's lui of the callback's high half, in the branch's delay slot
    if (group)
    {
        call(rdram, ctx, runtime, 0x28B6D8u, {record, 0x28BAE0u, count});
        return ret(ctx, record);
    }
    if (call(rdram, ctx, runtime, 0x289420u, {record}) != 0)
        g.st32(count, g.ld32(count) + 1u);
    return ret(ctx, record);
}
