// 0x2287C8 QueryDeviceWord(in, index, base): calls the device's standard function 15 (the word at 0x73104C) with
// (&out, in, base + (index & 0xFF) * 256) on a stack word, and returns out if the call succeeded, else 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2287C8, QueryDeviceWord, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint32_t shifted = (arg(ctx, 1) & 0xFF) << 8;
    setReg(ctx, 3, shifted);
    const uint32_t out = stackFrame.at(0);
    call(rdram, ctx, runtime, g.ld32(rw_engine::stdFunc(15)), {out, arg(ctx, 0), arg(ctx, 2) + shifted});
    const uint64_t ok = reg64(ctx, 2);
    ret(ctx, ok != 0 ? g.ld32(out) : 0);
}
