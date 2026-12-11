// 0x20DAC0 JpegEmitMessage(cinfo, level): libjpeg's emit_message (err = word cinfo+0): level < 0 (a warning, the
// whole register): output_message (err+8) runs for the first warning or when trace_level (err+0x68) is 3 or more,
// and num_warnings (doubleword err+0x70) goes up by 1 (its new value is returned). level >= 0: output_message runs
// when trace_level >= level, else 1 is returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20DAC0, JpegEmitMessage, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const int64_t level = static_cast<int64_t>(reg64(ctx, 5));
    const uint32_t err = g.ld32(arg(ctx, 0));
    if (level < 0)
    {
        const uint64_t warnings = ld<uint64_t>(rdram, err + 0x70u);
        if (warnings == 0 || static_cast<int32_t>(g.ld32(err + 0x68u)) >= 3)
        {
            const uint32_t outputMessage = g.ld32(err + 8u);
            setReg(ctx, 2, outputMessage);
            call(rdram, ctx, runtime, outputMessage);
        }
        const uint64_t count = ld<uint64_t>(rdram, err + 0x70u) + 1u;
        st<uint64_t>(rdram, err + 0x70u, count);
        setReg64(ctx, 2, count);
        retVoid(ctx);
        return;
    }
    const int64_t traceLevel = static_cast<int32_t>(g.ld32(err + 0x68u));
    if (traceLevel < level)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t outputMessage = g.ld32(err + 8u);
    setReg(ctx, 2, outputMessage);
    call(rdram, ctx, runtime, outputMessage);
    retVoid(ctx);
}
