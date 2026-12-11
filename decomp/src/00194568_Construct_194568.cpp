// 0x194568 Construct_194568(obj): sets obj+0 = 1 and the tables (+4 = 0x6A35D0 then 0x699A40, +0x38 = 0x6A32D0 then
// 0x699A60, +0x24 = 0x68F7A8), clears the words +0x08..+0x34 (but +0x24), clears the refs +0x90, +0x98, +0xA0,
// +0xA8, the 16 at +0xB0..+0x128 and +0x130 (ClearRef (0x1FEF98)), zeroes the floats +0x3C..+0x4C and the block
// +0x50 (memset (0x3124F4), 0x40 bytes), then names the refs +0xA0..+0xC8 and +0x100..+0x118 with the names
// 0x699960, 0x699980..0x699A00 (AssignRef1FECD8 (0x1FF3D0)(obj, ref, name, 0x699970)) and +0x130 with 0x699A10 (group
// 0x699A28). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x194568, Construct_194568, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    g.st32(obj + 0x04, 0x6A35D0u);
    g.st32(obj + 0x00, 1);
    g.st32(obj + 0x38, 0x6A32D0u);
    g.st32(obj + 0x08, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x0C, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x24, 0x68F7A8u);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x20, 0);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x34, 0);
    g.st32(obj + 0x2C, 0);
    g.st32(obj + 0x30, 0);
    g.st32(obj + 0x38, 0x699A60u);
    g.st32(obj + 0x04, 0x699A40u);
    for (uint32_t off : {0x90u, 0x98u, 0xA0u, 0xA8u})
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + off});
    for (uint32_t k = 0; k < 16; ++k)
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xB0 + 8 * k});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x130});
    for (uint32_t off : {0x4Cu, 0x40u, 0x3Cu, 0x48u, 0x44u})
        g.stf(obj + off, 0.0f);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x50, 0, 0x40});
    static const uint32_t kRefs[10] = {0xA0, 0xA8, 0xB0, 0xB8, 0xC0, 0xC8, 0x100, 0x108, 0x110, 0x118};
    for (uint32_t k = 0; k < 10; ++k)
        call(rdram, ctx, runtime, 0x1FF3D0u, {obj, obj + kRefs[k], k == 0 ? 0x699960u : 0x699970u + 0x10 * k, 0x699970u});
    call(rdram, ctx, runtime, 0x1FF3D0u, {obj, obj + 0x130, 0x699A10u, 0x699A28u});
    ret(ctx, obj);
}
