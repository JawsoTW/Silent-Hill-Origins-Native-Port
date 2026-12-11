// 0x252EA8 ReadPluginBlock735620(stream, length, object): reads three words from the stream (0x249EF8 read(stream,
// buffer, 4)) into the object's plugin data (offset at 0x735620) +0, +4 and +8. When +4 (a size) is set,
// allocates that many bytes into +0xC (engine malloc hook 0x7310D0, hint 0x3012A) and, if the size is still set,
// fills them with 0x24D518(stream, block, size). Returns stream.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x252EA8, ReadPluginBlock735620, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(stream);
    const uint32_t data = arg(ctx, 2) + g.ld32(0x735620u);
    call(rdram, ctx, runtime, 0x249EF8u, {s, data, 4});
    call(rdram, ctx, runtime, 0x249EF8u, {s, data + 4, 4});
    call(rdram, ctx, runtime, 0x249EF8u, {s, data + 8, 4});
    const uint32_t size = g.ld32(data + 4);
    setReg(ctx, 3, 0x730000);
    if (size != 0)
    {
        const uint32_t block = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {size, 0x3012A});
        const uint32_t size2 = g.ld32(data + 4);
        g.st32(data + 0xC, block);
        setReg(ctx, 6, size2);
        if (size2 != 0)
            call(rdram, ctx, runtime, 0x24D518u, {s, block, size2});
    }
    setReg64(ctx, 2, stream);
    ctx->pc = reg(ctx, 31);
}
