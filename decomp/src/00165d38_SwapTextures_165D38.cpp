// 0x165D38 SwapTextures_165D38(obj, cb): for each material of the geometry obj->+0x18 (count +0x24, array +0x20)
// asks cb = {function, data} for a replacement of its texture (function(texture, data)) and sets it
// (RpMaterialSetTexture 0x257DA8); for a material whose plugin type (GetPluginField80 0x280B80) is 4 or 6 it does the
// same with its extra texture (GetState4SlotWord0 0x281118, AttachToFreeSlot4 0x280FB8). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x165D38, SwapTextures_165D38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cb = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const uint32_t geometry = g.ld32(obj + 0x18);
    if (geometry == 0)
        return ret(ctx, obj);
    const int32_t count = static_cast<int32_t>(g.ld32(geometry + 0x24));
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t material = g.ld32(g.ld32(geometry + 0x20) + i * 4);
        if (const uint32_t texture = g.ld32(material); texture != 0)
        {
            setReg(ctx, 4, texture);
            setReg(ctx, 5, g.ld32(cb + 4));
            const uint32_t replacement = call(rdram, ctx, runtime, g.ld32(cb));
            setReg(ctx, 5, replacement);
            if (replacement != 0)
                call(rdram, ctx, runtime, 0x257DA8u, {material, replacement});
        }
        const uint32_t type = call(rdram, ctx, runtime, 0x280B80u, {material});
        if (type != 4 && type != 6)
            continue;
        const uint32_t extra = call(rdram, ctx, runtime, 0x281118u, {material});
        if (extra == 0)
            continue;
        setReg(ctx, 4, extra);
        setReg(ctx, 5, g.ld32(cb + 4));
        const uint32_t replacement = call(rdram, ctx, runtime, g.ld32(cb));
        setReg(ctx, 4, material);
        if (replacement != 0)
            call(rdram, ctx, runtime, 0x280FB8u, {material, replacement});
    }
    ret(ctx, obj);
}
