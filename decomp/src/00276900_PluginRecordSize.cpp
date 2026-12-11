// 0x276900 PluginRecordSize(object, offset): the size the plugin data's record (word at object+offset) needs when
// written: 0x10 + 0x27D6D8 RecordSize(record), or 0 with no record.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x276900, PluginRecordSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t record = g.ld32(arg(ctx, 0) + arg(ctx, 1));
    setReg(ctx, 4, record);
    if (record == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x27D6D8u);
    return ret(ctx, reg(ctx, 2) + 0x10u);
}
