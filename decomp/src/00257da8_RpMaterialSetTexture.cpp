// 0x257DA8 RpMaterialSetTexture(material, texture) (RenderWare): takes a reference on the new texture (refCount at
// +0x54, when texture is not NULL), drops the old one (0x22ADD0 RwTextureDestroy(material->texture), when there is
// one), then material->texture (+0) = texture. Returns material (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x257DA8, RpMaterialSetTexture, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t material64 = reg64(ctx, 4), texture64 = reg64(ctx, 5);
    const uint32_t material = static_cast<uint32_t>(material64), texture = static_cast<uint32_t>(texture64);
    if (texture64 != 0)
        g.st32(texture + 0x54, g.ld32(texture + 0x54) + 1);
    if (const uint32_t old = g.ld32(material); old != 0)
        call(rdram, ctx, runtime, 0x22ADD0u, {old});
    g.st32(material, texture);
    setReg64(ctx, 2, material64);
    retVoid(ctx);
}
