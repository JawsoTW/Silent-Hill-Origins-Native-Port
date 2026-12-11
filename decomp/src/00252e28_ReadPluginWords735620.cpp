// 0x252E28 ReadPluginWords735620(stream, length, object): reads three words from the stream (0x249E08 read(stream,
// buffer, 4)) into the object's plugin data (object plus the offset at 0x735620) +0, +4 and +8; when +4 is then
// non-zero, calls 0x24D6A8(stream, data +0xC, data +4). Returns stream.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x252E28, ReadPluginWords735620, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(stream);
    const uint32_t data = arg(ctx, 2) + g.ld32(0x735620u);
    call(rdram, ctx, runtime, 0x249E08u, {s, data, 4});
    call(rdram, ctx, runtime, 0x249E08u, {s, data + 4, 4});
    call(rdram, ctx, runtime, 0x249E08u, {s, data + 8, 4});
    const uint32_t count = g.ld32(data + 4);
    if (count != 0)
        call(rdram, ctx, runtime, 0x24D6A8u, {s, g.ld32(data + 0xC), count});
    setReg64(ctx, 2, stream);
    ctx->pc = reg(ctx, 31);
}
