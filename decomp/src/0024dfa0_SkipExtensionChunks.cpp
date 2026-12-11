// 0x24DFA0 SkipExtensionChunks(object, stream) (RenderWare, _rwPluginRegistrySkipDataChunks): finds the extension
// chunk (0x249C28 RwStreamFindChunk(stream, 3, &size, NULL)), then skips the plugin chunks inside it one by one
// (0x249AA8 reads each header's length, 0x24D880 RwStreamSkip skips its data) until the 12-byte headers and data
// add up to the extension's size. Returns object, or NULL if anything fails.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24DFA0, SkipExtensionChunks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t object = reg64(ctx, 4), stream = reg64(ctx, 5);
    const uint32_t sizeLeft = stackFrame.at(0), length = stackFrame.at(4);
    setReg64(ctx, 4, stream);
    call(rdram, ctx, runtime, 0x249C28u, {static_cast<uint32_t>(stream), 3u, sizeLeft, 0u});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    while (g.ld32(sizeLeft) != 0)
    {
        setReg64(ctx, 4, stream);
        call(rdram, ctx, runtime, 0x249AA8u, {static_cast<uint32_t>(stream), 0u, length, 0u, 0u});
        if (reg64(ctx, 2) == 0)
            return ret(ctx, 0);
        setReg64(ctx, 4, stream);
        call(rdram, ctx, runtime, 0x24D880u, {static_cast<uint32_t>(stream), g.ld32(length)});
        if (reg64(ctx, 2) == 0)
            return ret(ctx, 0);
        g.st32(sizeLeft, g.ld32(sizeLeft) - 0xCu - g.ld32(length));
    }
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
