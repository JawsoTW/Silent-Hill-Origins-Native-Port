// 0x223278 RwTextureStreamGetSize(texture) (RenderWare): the bytes a texture takes in a stream: its name (+0x10) and
// mask name (+0x30) as string chunks (0x24F328 each), 0x28 + 0xC bytes of headers and filter data, and its plugin
// data (0x24DE20 _rwPluginRegistryGetSize(texture registry 0x5C0448, texture)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x223278, RwTextureStreamGetSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t texture = arg(ctx, 0);
    const uint32_t nameSize = call(rdram, ctx, runtime, 0x24F328u, {texture + 0x10});
    const uint32_t maskSize = call(rdram, ctx, runtime, 0x24F328u, {texture + 0x30});
    const uint32_t pluginSize = call(rdram, ctx, runtime, 0x24DE20u, {0x5C0448u, texture});
    ret(ctx, nameSize + 0x28 + maskSize + 0xC + pluginSize);
}
