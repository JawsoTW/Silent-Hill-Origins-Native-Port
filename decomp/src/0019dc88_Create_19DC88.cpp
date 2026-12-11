// 0x19DC88 Create_19DC88(-, -, -, source): makes a 0x40-byte key object (func_2023C0 (0x2023C0)(0x40, 2),
// InitKeyObj_5C0168 0x2015C8, vtable 0x69ABF8 at +0x3C) holding the atomic Call254918WithEmptyPair (0x2559D0)(source)
// at +0x18. When a sector list can be made (NewWorldSectorLists 0x255728) the atomic is put in it once with a
// temporary frame (NewImageObject 0x226248, RpAtomicSetFrame 0x255FC0, LinkNode40 0x255888, func_292D20 (0x292D20)
// (list, Global6F89DC_1D8660 ()), UnlinkNode40 0x2558B8, func_2557E0 0x2557E0, RwFrameDestroy 0x226348). Its geometry
// (+0x18) gets the material callback 0x19DB38 (RpGeometryForAllMaterials (0x256598)(geometry, 0x19DB38,
// GetPluginCounter (0x21B3A8)(geometry))). Returns the key object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19DC88, Create_19DC88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t source = reg64(ctx, 7);
    const Frame frame(ctx, 0x50);
    const uint32_t key = call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    call(rdram, ctx, runtime, 0x2015C8u, {key});
    setReg(ctx, 3, 0x69ABF8u);
    g.st32(key + 0x3C, 0x69ABF8u);
    setReg64(ctx, 4, source);
    const uint32_t atomic = call(rdram, ctx, runtime, 0x2559D0u);
    if (const uint32_t list = call(rdram, ctx, runtime, 0x255728u); list != 0)
    {
        const uint32_t frameObj = call(rdram, ctx, runtime, 0x226248u);
        call(rdram, ctx, runtime, 0x255FC0u, {atomic, frameObj});
        call(rdram, ctx, runtime, 0x255888u, {list, atomic});
        const uint32_t world = call(rdram, ctx, runtime, 0x1D8660u);
        call(rdram, ctx, runtime, 0x292D20u, {list, world});
        call(rdram, ctx, runtime, 0x2558B8u, {list, atomic});
        call(rdram, ctx, runtime, 0x2557E0u, {list});
        call(rdram, ctx, runtime, 0x255FC0u, {atomic, 0});
        call(rdram, ctx, runtime, 0x226348u, {frameObj});
    }
    if (const uint32_t geometry = g.ld32(atomic + 0x18); geometry != 0)
    {
        const uint32_t counter = call(rdram, ctx, runtime, 0x21B3A8u, {geometry});
        call(rdram, ctx, runtime, 0x256598u, {geometry, 0x19DB38u, counter});
    }
    g.st32(key + 0x18, atomic);
    ret(ctx, key);
}
