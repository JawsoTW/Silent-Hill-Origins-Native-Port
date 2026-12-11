// 0x273760 NotifyIfCountInRange(): the record at 0x7053C8 holds a count (+4), a limit (+8) and a callback (+0x14).
// When 0 < count <= limit and the callback is set, calls callback(5) and returns 0; with no callback returns 0;
// otherwise returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x273760, NotifyIfCountInRange, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t record = 0x7053C8u;
    setReg(ctx, 4, record);
    const int32_t count = static_cast<int32_t>(g.ld32(record + 4u));
    setReg(ctx, 3, static_cast<uint32_t>(count));
    if (count <= 0)
        return ret(ctx, 1);
    const int32_t limitPlusOne = static_cast<int32_t>(g.ld32(record + 8u) + 1u);
    if (!(count < limitPlusOne))
        return ret(ctx, 1);
    const uint32_t callback = g.ld32(record + 0x14u);
    if (callback == 0)
        return ret(ctx, 0);
    setReg(ctx, 2, callback);
    call(rdram, ctx, runtime, callback, {5});
    ret(ctx, 0);
}
