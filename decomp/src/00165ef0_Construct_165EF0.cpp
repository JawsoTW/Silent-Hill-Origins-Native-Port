// 0x165EF0 Construct_165EF0(shadow, unused, hierarchy): sets up a shadow renderer: clears its fields (+4 / +0x54 =
// 1, +0x10 = 10, +0x18 = 1), reads its clump (ReadClump_1666F8), makes its atomic (+0x20, NewObject2552E0: flags
// cleared, +0x28 = 1, SetHighByte62 0x20) with a frame (+0x2C, NewImageObject; +0x38 = its matrix) and the render
// callback 0x167138, links itself first in the list 0x338670 (next at +0x6C), applies the hierarchy to a clump +0x24
// when there is one (Query2266F0, RpClumpForAllAtomics with 0x166FE0, HAnimHierarchyDestroy), makes its camera +0x28
// (func_225270, frame +0x34 / matrix +0x40, clip 0.1 to 250, parallel projection) and takes the first free slot of
// eight at 0x338678 (index +0x1C). A 128x128 4-bit raster (+0x58) gets a palette of black then 15 white at half
// alpha, the camera's view window is +0x50 / +0x4C, a world (func_25C808 over -100..100) +0x60 holds the camera, the
// raster's texture is +0x5C, and an ambient light (+0x64, colour 1, 1, 1, 1 from 0x693EF0) is added. Returns shadow.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x165EF0, Construct_165EF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t shadow = arg(ctx, 0), hierarchy = arg(ctx, 2);
    const Frame frame(ctx, 0xA0);
    const uint32_t box = frame.at(0), view = frame.at(0x20), colour = frame.at(0x30);
    const float one = fbits(0x3F800000u);
    const uint32_t list = 0x338670u, slots = 0x338678u;

    for (uint32_t off : {0x0u, 0x8u, 0xCu, 0x48u, 0x24u, 0x30u, 0x3Cu, 0x58u, 0x5Cu, 0x60u, 0x68u})
        g.st32(shadow + off, 0);
    g.stf(shadow + 4, one);
    g.stf(shadow + 0x54, one);
    g.stf(shadow + 0x10, fbits(0x41200000u)); // 10
    g.st32(shadow + 0x18, 1);
    call(rdram, ctx, runtime, 0x1666F8u); // ReadClump_1666F8, with the arguments as they came

    // the atomic and its frame
    g.st32(shadow + 0x20, call(rdram, ctx, runtime, 0x2552E0u, {}));
    g.st32(g.ld32(shadow + 0x20) + 0x1C, 0);
    g.st32(g.ld32(shadow + 0x20) + 0x20, 0);
    g.st32(g.ld32(shadow + 0x20) + 0x24, 0);
    g.stf(g.ld32(shadow + 0x20) + 0x28, one);
    call(rdram, ctx, runtime, 0x25EC60u, {g.ld32(shadow + 0x20), 0x20}); // SetHighByte62
    const uint32_t atomicFrame = call(rdram, ctx, runtime, 0x226248u, {});
    g.st32(shadow + 0x2C, atomicFrame);
    call(rdram, ctx, runtime, 0x255FC0u, {g.ld32(shadow + 0x20), atomicFrame}); // RpAtomicSetFrame
    g.st32(shadow + 0x38, g.ld32(shadow + 0x2C) + 0x10);
    g.st32(g.ld32(shadow + 0x20) + 0x48, 0x167138u);
    if (const uint32_t atomic = g.ld32(shadow + 0x20); g.ld32(atomic + 0x48) == 0)
        g.st32(atomic + 0x48, 0x2544B8u);
    g.st32(shadow + 0x6C, g.ld32(list));
    g.st32(list, shadow);
    g.st32(shadow + 0x14, 0);

    // the hierarchy, for a clump
    const uint32_t queried = call(rdram, ctx, runtime, 0x206F90u, {hierarchy}); // Query2266F0
    if (g.ld32(shadow + 0x24) != 0)
    {
        const uint32_t own = call(rdram, ctx, runtime, 0x206F90u, {g.ld32(shadow + 0x24)});
        call(rdram, ctx, runtime, 0x255168u, {g.ld32(shadow + 0x24), 0x166FE0u, queried}); // RpClumpForAllAtomics
        call(rdram, ctx, runtime, 0x2503D0u, {own}); // HAnimHierarchyDestroy
    }

    // the camera
    g.st32(shadow + 0x28, call(rdram, ctx, runtime, 0x225270u, {}));
    const uint32_t cameraFrame = call(rdram, ctx, runtime, 0x226248u, {});
    g.st32(shadow + 0x34, cameraFrame);
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(shadow + 0x28), cameraFrame});
    call(rdram, ctx, runtime, 0x1D8030u, {}); // Addr6F8948
    g.st32(shadow + 0x40, g.ld32(shadow + 0x34) + 0x10);
    ctx->f[12] = fbits(0x3DCCCCCDu); // 0.1
    call(rdram, ctx, runtime, 0x224EF0u, {g.ld32(shadow + 0x28)}); // RwCameraSetNearClipPlane
    ctx->f[12] = fbits(0x437A0000u); // 250
    call(rdram, ctx, runtime, 0x224F30u, {g.ld32(shadow + 0x28)}); // RwCameraSetFarClipPlane
    call(rdram, ctx, runtime, 0x2250D8u, {g.ld32(shadow + 0x28), 2}); // RwCameraSetProjection

    // a slot of eight
    g.st32(shadow + 0x1C, 0);
    if (g.ld32(slots) != 0)
    {
        while (true)
        {
            const int32_t next = int32_t(g.ld32(shadow + 0x1C)) + 1;
            g.st32(shadow + 0x1C, uint32_t(next));
            if (!(next < 8) || g.ld32(slots + 4 * uint32_t(next)) == 0)
                break;
        }
    }
    if (const uint32_t slot = g.ld32(shadow + 0x1C); slot != 8)
        g.st32(slots + 4 * slot, shadow);

    // the raster and its palette
    const uint32_t raster = call(rdram, ctx, runtime, 0x2286C0u, {0x80, 0x80, 4, 0x4505}); // RasterCreate2286C0
    g.st32(shadow + 0x58, raster);
    if (raster == 0)
        return ret(ctx, shadow);
    if (uint32_t palette = call(rdram, ctx, runtime, 0x2284C0u, {raster, 1}); palette != 0) // RwRasterLockPalette
    {
        for (int32_t i = 0; i < 16; ++i, palette += 4)
        {
            if (i == 0)
            {
                g.st8(palette, 0);
                g.st8(palette + 1, 0);
                g.st8(palette + 2, 0);
                g.st8(palette + 3, 0);
            }
            else
            {
                g.st8(palette, 0xFF);
                g.st8(palette + 1, 0xFF);
                g.st8(palette + 2, 0xFF);
                g.st8(palette + 3, 0x80);
            }
        }
        setReg(ctx, 5, 0xFF);
        setReg(ctx, 6, 0x80);
        call(rdram, ctx, runtime, 0x228340u, {g.ld32(shadow + 0x58)}); // RwRasterUnlockPalette
    }
    call(rdram, ctx, runtime, 0x247148u, {g.ld32(shadow + 0x58), 1});

    // the world, the camera's view, the texture and the light
    const float minus = fbits(0xC2C80000u), plus = fbits(0x42C80000u); // -100, 100
    g.stf(box + 0xC, minus);
    g.stf(box, plus);
    g.stf(box + 0x14, minus);
    g.stf(box + 0x10, minus);
    g.stf(box + 8, plus);
    g.stf(box + 4, plus);
    const uint32_t world = call(rdram, ctx, runtime, 0x25C808u, {box});
    g.st32(view, g.ld32(shadow + 0x50));
    g.st32(view + 4, g.ld32(shadow + 0x4C));
    g.st32(shadow + 0x60, world);
    call(rdram, ctx, runtime, 0x225158u, {g.ld32(shadow + 0x28), view}); // RwCameraSetViewWindow
    call(rdram, ctx, runtime, 0x25E440u, {g.ld32(shadow + 0x60), g.ld32(shadow + 0x28)}); // AttachToCAtGp7A08
    const uint32_t texture = call(rdram, ctx, runtime, 0x22AD40u, {g.ld32(shadow + 0x58)}); // RwTextureCreate
    g.st32(shadow + 0x5C, texture);
    g.st32(g.ld32(shadow + 0x28) + 0x60, g.ld32(shadow + 0x58));
    setReg(ctx, 5, g.ld32(shadow + 0x28));
    const uint32_t light = call(rdram, ctx, runtime, 0x257830u, {2}); // LightCreate257830
    g.st32(shadow + 0x64, light);
    g.stu64(colour, g.ldu64(0x693EF0u));
    g.stu64(colour + 8, g.ldu64(0x693EF8u));
    setReg(ctx, 7, 0x693EF0u);
    call(rdram, ctx, runtime, 0x257128u, {light, colour}); // SetRangeAllSame
    g.st8(g.ld32(shadow + 0x64) + 2, 1);
    call(rdram, ctx, runtime, 0x25E7F8u, {g.ld32(shadow + 0x60), g.ld32(shadow + 0x64)}); // AddChild
    ret(ctx, shadow);
}
