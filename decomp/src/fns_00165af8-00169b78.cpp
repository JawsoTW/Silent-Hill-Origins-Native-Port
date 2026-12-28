// Hand-written game functions 0x165AF8 to 0x169B78 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x165AF8 ResetNode_165AF8
//   0x165BC0 BuildNode_165BC0
//   0x165C70 UpdateNode_165C70
//   0x165D38 SwapTextures_165D38
//   0x165E48 ForEachWith_165E48
//   0x165EB0 StaticConstructors_165EB0
//   0x165ED0 StaticDestructors_165ED0
//   0x165EF0 Construct_165EF0
//   0x166278 DrawShadow_166278
//   0x1666F8 ReadClump_1666F8
//   0x166828 PlaceOnGround_166828
//   0x166E28 RandomPoint_166E28
//   0x166FD8 DoNothing_166FD8
//   0x166FE0 SetAtOffsetThenHighByte10
//   0x167018 Destroy_167018
//   0x167138 Remove_167138
//   0x167198 CallOnField24_167198
//   0x1671C8 SetField48_1671C8
//   0x1671D0 AttachToPlayerClump_1671D0
//   0x167260 Apply_167260
//   0x1672B8 SetField18AndNotify_1672B8
//   0x1672F0 SetPoint4C50
//   0x167328 SetFloat54AtMost1
//   0x167350 DoNothing_167350
//   0x167358 RenderNearest_167358
//   0x1673F0 RenderClumpToCamera_1673F0
//   0x167468 SetHighByte62OnOff
//   0x1674B0 ClearByte62_1674B0
//   0x1674E0 CallDoNothing_1674E0
//   0x167500 ReadRecords_167500
//   0x167668 UpdateDustEffect_167668
//   0x168170 FileStatics_168170
//   0x1681E8 New168240_1681E8
//   0x168240 Construct_168240
//   0x168358 Destruct_168358
//   0x1683C8 Call168450IfKey6F8880
//   0x168418 LookUpByField44_168418
//   0x168450 DoNothing_168450
//   0x168458 CallIfGlobal3386A0_168458
//   0x168480 StaticConstructors_168480
//   0x1684A0 StaticDestructors_1684A0
//   0x1684C0 ReadRecords_1684C0
//   0x168608 FileStatics_168608
//   0x168680 New1686C8_168680
//   0x1686C8 Construct_1686C8
//   0x1687C8 Destruct_1687C8
//   0x1688E0 OnEvent1688E0
//   0x168968 StepLevel5C
//   0x1689F0 TotalFloat68
//   0x168A50 TotalSize3386B4
//   0x168A90 SetFloat3386B0Fixed
//   0x168AB8 StaticConstructors_168AB8
//   0x168AD8 StaticDestructors_168AD8
//   0x168B08 Construct_168B08
//   0x168B60 Construct_168B60
//   0x168BB0 SendPartMessage_168BB0
//   0x168C78 HandleMessage_168C78
//   0x168EB0 ReadRecords_168EB0
//   0x169180 FileStatics_169180
//   0x1691F0 VarArgsStub1691F0
//   0x169228 New169278_169228
//   0x169270 DoNothing_169270
//   0x169278 Construct_169278
//   0x169320 Destruct_169320
//   0x169458 StaticConstructors_169458
//   0x169478 StaticDestructors_169478
//   0x169498 HandleMessage_169498
//   0x169628 ReadRecords_169628
//   0x169878 FileStatics_169878
//   0x1698F0 Create_1698F0
//   0x169938 DoNothing_169938
//   0x169940 Construct_169940
//   0x169A18 Destruct_169A18
//   0x169B58 StaticConstructors_169B58
//   0x169B78 StaticDestructors_169B78

// ===== 0x165AF8 ResetNode_165AF8 (was 00165af8_ResetNode_165AF8.cpp) =====
// 0x165AF8 ResetNode_165AF8(tree, node): like BuildNode_165BC0, for nodes that have a first word: a node whose current
// kind (node->+0x24 table, entry node->+0x28 (byte), its byte +4) is 3 is handled by func_164248 (0x164248)(tree,
// node); any other node without data +0x3C gets a new 0x40 block (func_2023C0 (0x2023C0)(0x40, 2)) filled by
// func_1643D8 (0x1643D8)(tree, node, block) and stored there. Then +0x40..+0x50, +0x58 and +0x5C are cleared and it
// goes on with the next node node->+0x60 (recursively). A node whose first word is 0 is left alone.
#include "ps2x_decomp.h"
namespace fn_00165af8 {
PS2X_DECOMP(0x165AF8, ResetNode_165AF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t tree = reg64(ctx, 4), nodeWhole = reg64(ctx, 5);
    const uint32_t node = static_cast<uint32_t>(nodeWhole);
    const Frame frame(ctx, 0x40);
    if (g.ld32(node) == 0)
        return ret(ctx, 0u);
    setReg(ctx, 5, 3);
    const uint32_t kind = g.ld8(g.ld32(node + 0x24) + (static_cast<uint32_t>(g.ld8(node + 0x28)) << 2) + 4);
    if (kind == 3)
    {
        setReg64(ctx, 4, tree);
        setReg64(ctx, 5, nodeWhole);
        call(rdram, ctx, runtime, 0x164248u);
    }
    else if (const uint32_t data = g.ld32(node + 0x3C); data != 0)
    {
        setReg(ctx, 2, data);
    }
    else
    {
        call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
        const uint64_t block = reg64(ctx, 2);
        setReg64(ctx, 4, tree);
        setReg64(ctx, 5, nodeWhole);
        setReg64(ctx, 6, block);
        call(rdram, ctx, runtime, 0x1643D8u);
        g.st32(node + 0x3C, static_cast<uint32_t>(block));
    }
    const uint32_t next = g.ld32(node + 0x60);
    setReg(ctx, 5, next);
    for (const uint32_t field : {0x48u, 0x4Cu, 0x40u, 0x44u, 0x50u, 0x5Cu, 0x58u})
        g.st32(node + field, 0);
    if (next != 0)
    {
        setReg64(ctx, 4, tree);
        call(rdram, ctx, runtime, 0x165AF8u);
    }
    retVoid(ctx);
}
} // namespace fn_00165af8

// ===== 0x165BC0 BuildNode_165BC0 (was 00165bc0_BuildNode_165BC0.cpp) =====
// 0x165BC0 BuildNode_165BC0(tree, node): a node whose current kind (node->+0x24 table, entry node->+0x28 (byte), its
// byte +4) is 3 is handled by func_164248 (0x164248)(tree, node); any other node without data +0x3C gets a new 0x40
// block (func_2023C0 (0x2023C0)(0x40, 2)) filled by func_1643D8 (0x1643D8)(tree, node, block) and stored there.
// Then +0x40 = +0x44 = 0 and it goes on with the next node node->+0x60 (recursively).
#include "ps2x_decomp.h"
namespace fn_00165bc0 {
PS2X_DECOMP(0x165BC0, BuildNode_165BC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t tree = reg64(ctx, 4), nodeWhole = reg64(ctx, 5);
    const uint32_t node = static_cast<uint32_t>(nodeWhole);
    const Frame frame(ctx, 0x40);
    setReg(ctx, 5, 3);
    const uint32_t kind = g.ld8(g.ld32(node + 0x24) + (static_cast<uint32_t>(g.ld8(node + 0x28)) << 2) + 4);
    if (kind == 3)
    {
        setReg64(ctx, 4, tree);
        setReg64(ctx, 5, nodeWhole);
        call(rdram, ctx, runtime, 0x164248u);
    }
    else if (const uint32_t data = g.ld32(node + 0x3C); data != 0)
    {
        setReg(ctx, 2, data);
    }
    else
    {
        call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
        const uint64_t block = reg64(ctx, 2);
        setReg64(ctx, 4, tree);
        setReg64(ctx, 5, nodeWhole);
        setReg64(ctx, 6, block);
        call(rdram, ctx, runtime, 0x1643D8u);
        g.st32(node + 0x3C, static_cast<uint32_t>(block));
    }
    const uint32_t next = g.ld32(node + 0x60);
    setReg(ctx, 5, next);
    g.st32(node + 0x40, 0);
    g.st32(node + 0x44, 0);
    if (next != 0)
    {
        setReg64(ctx, 4, tree);
        call(rdram, ctx, runtime, 0x165BC0u);
    }
    retVoid(ctx);
}
} // namespace fn_00165bc0

// ===== 0x165C70 UpdateNode_165C70 (was 00165c70_UpdateNode_165C70.cpp) =====
// 0x165C70 UpdateNode_165C70(tree, node, source, time f12): when ReturnTrue (0x203480)() says yes and the node is live
// (first word set, +0x30 clear): func_164728 (0x164728)(tree, node, value, time), value = source->+4, or without a
// source the one of Addr6F8948 (0x1D8030)()->+0xC. Then, for a node with +0x2C set, its hook +0x4C (if any) runs as
// hook(node, node->+0x5C) and func_164248 (0x164248)(tree, node) finishes it.
#include "ps2x_decomp.h"
namespace fn_00165c70 {
PS2X_DECOMP(0x165C70, UpdateNode_165C70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t tree = reg64(ctx, 4), nodeWhole = reg64(ctx, 5), source = reg64(ctx, 6);
    const uint32_t node = static_cast<uint32_t>(nodeWhole);
    const float time = ctx->f[12];
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x203480u);
    if (reg64(ctx, 2) == 0)
        return retVoid(ctx);
    if (g.ld32(node) == 0)
        return ret(ctx, 0u);
    if (const uint32_t busy = g.ld32(node + 0x30); busy != 0)
        return ret(ctx, busy);
    uint32_t value;
    if (source != 0)
        value = g.ld32(static_cast<uint32_t>(source) + 4);
    else
        value = g.ld32(g.ld32(call(rdram, ctx, runtime, 0x1D8030u) + 0xC) + 4);
    ctx->f[12] = time;
    setReg64(ctx, 4, tree);
    setReg64(ctx, 5, nodeWhole);
    setReg(ctx, 6, value);
    call(rdram, ctx, runtime, 0x164728u);
    if (g.ld32(node + 0x2C) == 0)
        return ret(ctx, 0u);
    if (const uint32_t hook = g.ld32(node + 0x4C); hook != 0)
    {
        setReg64(ctx, 4, nodeWhole);
        setReg(ctx, 5, g.ld32(node + 0x5C));
        call(rdram, ctx, runtime, hook);
    }
    setReg64(ctx, 4, tree);
    setReg64(ctx, 5, nodeWhole);
    call(rdram, ctx, runtime, 0x164248u);
    retVoid(ctx);
}
} // namespace fn_00165c70

// ===== 0x165D38 SwapTextures_165D38 (was 00165d38_SwapTextures_165D38.cpp) =====
// 0x165D38 SwapTextures_165D38(obj, cb): for each material of the geometry obj->+0x18 (count +0x24, array +0x20)
// asks cb = {function, data} for a replacement of its texture (function(texture, data)) and sets it
// (RpMaterialSetTexture 0x257DA8); for a material whose plugin type (GetPluginField80 0x280B80) is 4 or 6 it does the
// same with its extra texture (GetState4SlotWord0 0x281118, AttachToFreeSlot4 0x280FB8). Returns obj.
#include "ps2x_decomp.h"
namespace fn_00165d38 {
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
} // namespace fn_00165d38

// ===== 0x165E48 ForEachWith_165E48 (was 00165e48_ForEachWith_165E48.cpp) =====
// 0x165E48 ForEachWith_165E48(unused, list, x, y): runs func_165D38 (0x165D38) on each entry of list with the pair
// {x, y} (func_255168 (0x255168)(list, 0x165D38, &pair))
#include "ps2x_decomp.h"
namespace fn_00165e48 {
PS2X_DECOMP(0x165E48, ForEachWith_165E48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 1), x = arg(ctx, 2), y = arg(ctx, 3);
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x3124F4u, {frame.at(0), 0, 8});
    g.st32(frame.at(0), x);
    g.st32(frame.at(4), y);
    call(rdram, ctx, runtime, 0x255168u, {list, 0x165D38u, frame.at(0)});
    retVoid(ctx);
}
} // namespace fn_00165e48

// ===== 0x165EB0 StaticConstructors_165EB0 (was 00165eb0_StaticConstructors_165EB0.cpp) =====
// 0x165EB0 StaticConstructors_165EB0(): runs the static constructors of one source file: func_164EC0 (0x164EC0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00165eb0 {
PS2X_DECOMP(0x165EB0, StaticConstructors_165EB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x164EC0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00165eb0

// ===== 0x165ED0 StaticDestructors_165ED0 (was 00165ed0_StaticDestructors_165ED0.cpp) =====
// 0x165ED0 StaticDestructors_165ED0(): runs the static destructors of one source file: func_164EC0 (0x164EC0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00165ed0 {
PS2X_DECOMP(0x165ED0, StaticDestructors_165ED0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x164EC0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00165ed0

// ===== 0x165EF0 Construct_165EF0 (was 00165ef0_Construct_165EF0.cpp) =====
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
namespace fn_00165ef0 {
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
} // namespace fn_00165ef0

// ===== 0x166278 DrawShadow_166278 (was 00166278_DrawShadow_166278.cpp) =====
// 0x166278 DrawShadow_166278(shadow): when the shadow has a texture (+0x18), draws eight flat grey quads (half size
// +0x50 by +0x4C around the origin, nudged around a circle of radius 0.05 when 0x33869C is set) with grey level
// +0x54 * 0x338698 * 1.4 * 31.875 (capped at 255) as one GS packet of 32 vertices and 48 indices on the stack
// (SendPacketToGs (0x247FA8)(packet, 32, +0x38, 0x19), func_2480A8(3, indices, 48), ClearCurrentRecord48). The render
// states 0x1E, 8, 6, 7, 9, 0xC, 0x14, 0xA, 0xB are saved (RwEngine 0x730FD8 +0x14) and set (+0x10: 0x1E / 8 off, 6 /
// 0x14 / 0xC on, 9 = 2, texture 1 = +0x58) around it, with func_2312A8(2, 0x42 / 0x44). Returns what the last render
// state call leaves, or 0 without a texture.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstdlib>

// port 5544: PSP SHADOWS (sho patch 0159) for this hand-written copy (ps2_runtime.cpp)
bool ps2xPspShadowQuad5544(const uint8_t *rdram, uint32_t self, uint32_t *colour);

PS2X_DECOMP(0x166278, DrawShadow_166278, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t shadow = arg(ctx, 0);
    const Frame frame(ctx, 0x5F0);
    const uint32_t packet = frame.at(0), indices = frame.at(0x480), saved = frame.at(0x4F0);
    const uint32_t engine = 0x730FD8u;
    const auto getState = [&](uint32_t state, uint32_t to) { call(rdram, ctx, runtime, g.ld32(engine + 0x14), {state, to}); };
    const auto setState = [&](uint32_t state, uint32_t value) { return call(rdram, ctx, runtime, g.ld32(engine + 0x10), {state, value}); };

    if (g.ld32(shadow + 0x18) == 0)
        return ret(ctx, 0);
    static constexpr uint32_t kStates[9] = {0x1E, 8, 6, 7, 9, 0xC, 0x14, 0xA, 0xB};
    for (uint32_t k = 0; k < 9; ++k)
        getState(kStates[k], saved + 4 * k);
    setState(0x1E, 0);
    setState(8, 0);
    setState(6, 1);
    setState(0x14, 1);
    setState(0xC, 1);
    setState(9, 2);
    setState(1, g.ld32(shadow + 0x58));
    call(rdram, ctx, runtime, 0x2312A8u, {2, 0x42});

    // PS2RECOMP-QUIRK: mul.s / add.s / neg.s / cvt.w.s go through the recompiler's FPU helpers.
    const float one = fbits(0x3F800000u);
    const float level = mul_s(mul_s(mul_s(g.ldf(shadow + 0x54), g.ldf(0x338698u)), fbits(0x3FB33333u)), fbits(0x41FF0000u));
    int32_t grey = cvtws(level);
    if (!(grey < 0x100))
        grey = 0xFF;
    float wobble = g.ld32(0x33869Cu) != 0 ? fbits(0x3D4CCCCDu) : 0.0f; // 0.05
    // port 5544: PSP SHADOWS: one quad in the middle (no 5 cm nudge) of colour 64 x fade x strength, as 0159 makes the
    // recompiled code do by changing s1 / f25 at the first sinf call (here they are this function's own variables).
    // The 48 indices become 6 at the draw call (0159, unchanged). PS2X_5544_OFF=1: as before.
    static const bool s_off5544 = [] { const char *e = std::getenv("PS2X_5544_OFF"); return e && e[0] == '1'; }();
    if (uint32_t psp = 0; !s_off5544 && ps2xPspShadowQuad5544(rdram, shadow, &psp))
    {
        grey = static_cast<int32_t>(psp);
        wobble = 0.0f;
    }
    const float halfX = g.ldf(shadow + 0x50), halfZ = g.ldf(shadow + 0x4C);
    float angle = fbits(0x3E0C49BAu);
    for (uint32_t q = 0; q < 8; ++q)
    {
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, 0x26C590u, {}); // Sinf26C590
        const float dx = mul_s(mul_s(ctx->f[0], wobble), halfX);
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, 0x26C3A0u, {}); // Cosf26C3A0
        const float dz = mul_s(mul_s(ctx->f[0], wobble), halfZ);
        const float x0 = add_s(neg_s(halfX), dx), z0 = add_s(neg_s(halfZ), dz);
        const float x1 = add_s(halfX, dx), z1 = add_s(halfZ, dz);
        const uint32_t v = packet + 0x90 * q;
        const float corners[4][2] = {{x0, z0}, {x1, z0}, {x1, z1}, {x0, z1}};
        for (uint32_t c = 0; c < 4; ++c)
        {
            g.stf(v + 0x24 * c, corners[c][0]);
            g.st32(v + 0x24 * c + 4, 0);
            g.stf(v + 0x24 * c + 8, corners[c][1]);
        }
        g.stf(v + 0x1C, one);
        g.stf(v + 0x20, one);
        g.st32(v + 0x40, 0);
        g.stf(v + 0x44, one);
        g.st32(v + 0x64, 0);
        g.st32(v + 0x68, 0);
        g.stf(v + 0x88, one);
        g.st32(v + 0x8C, 0);
        for (uint32_t c = 0; c < 4; ++c)
        {
            const uint32_t colour = v + 0x24 * c + 0xC;
            g.st8(colour, uint8_t(grey));
            g.st8(colour + 1, uint8_t(grey));
            g.st8(colour + 2, uint8_t(grey));
            g.st8(colour + 3, 0xFF);
        }
        const uint32_t first = 4 * q, at = indices + 0xC * q;
        const uint16_t order[6] = {0, 1, 2, 0, 2, 3};
        for (uint32_t i = 0; i < 6; ++i)
            g.st16(at + 2 * i, uint16_t(first + order[i]));
        ctx->f[0] = fbits(0x3F490F87u);
        angle = add_s(angle, ctx->f[0]); // 45 degrees
    }

    if (call(rdram, ctx, runtime, 0x247FA8u, {packet, 0x20, g.ld32(shadow + 0x38), 0x19}) != 0) // SendPacketToGs
    {
        call(rdram, ctx, runtime, 0x2480A8u, {3, indices, 0x30});
        call(rdram, ctx, runtime, 0x248058u, {}); // ClearCurrentRecord48
    }
    for (uint32_t k = 1; k < 9; ++k)
        setState(kStates[k], g.ld32(saved + 4 * k));
    call(rdram, ctx, runtime, 0x2312A8u, {2, 0x44});
    ret(ctx, setState(0x1E, g.ld32(saved)));
}

// ===== 0x1666F8 ReadClump_1666F8 (was 001666f8_ReadClump_1666F8.cpp) =====
// 0x1666F8 ReadClump_1666F8(obj, src, value): obj->+0x44 = 0, +0x4C = +0x50 = 0.5, +0x48 = value; walks the chunk
// records of src (InitPair_1FC320 0x1FC700 with the word 0x701A68; SkipToNextChunk 0x1FC320) and for each type-0
// record looks its data up (FindByKey16 0x2018F0 with two stack words); on the second "rwID_CLUMP" (0x693F00, strcmp
// 0x31287C) it clones the clump found->+0x18 (RpClumpClone 0x255658) into +0x24, with its frame (+4) in +0x30 and
// the frame's matrix (+0x10) in +0x3C. v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_001666f8 {
PS2X_DECOMP(0x1666F8, ReadClump_1666F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t reader = frame.at(0), name = frame.at(0x10), extra = frame.at(0x14);
    ctx->f[0] = 0.5f;
    g.st32(obj + 0x44, 0);
    g.stf(obj + 0x50, 0.5f);
    g.stf(obj + 0x4C, 0.5f);
    g.st32(obj + 0x48, arg(ctx, 2));
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 4, reader);
    setReg(ctx, 6, g.ld32(0x701A68u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0u);
    uint32_t clumps = 0, cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        if (g.ld32(record + 4) == 0)
        {
            g.st32(name, 0);
            g.st32(extra, 0);
            const uint32_t found = call(rdram, ctx, runtime, 0x2018F0u, {record + 8, name, 0, extra});
            const uint32_t text = g.ld32(name);
            setReg(ctx, 5, text);
            if (found != 0 && text != 0 && call(rdram, ctx, runtime, 0x31287Cu, {0x693F00u, text}) == 0 &&
                ++clumps == 2)
            {
                const uint32_t clone = call(rdram, ctx, runtime, 0x255658u, {g.ld32(found + 0x18)});
                g.st32(obj + 0x24, clone);
                g.st32(obj + 0x30, g.ld32(clone + 4));
                const uint32_t frameObj = g.ld32(clone + 4);
                g.st32(obj + 0x30, frameObj);
                g.st32(obj + 0x3C, frameObj + 0x10);
            }
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_001666f8

// ===== 0x166828 PlaceOnGround_166828 (was 00166828_PlaceOnGround_166828.cpp) =====
// 0x166828 PlaceOnGround_166828(obj, source, extra): puts an object's frames on the ground below a source matrix.
// When the scene's world (0x33870C -> +0xC, GetField80_178E58) is there, a ray from 1 above to 2 below the source's
// position (0x218558) that hits (answer 1) gives the ground plane (obj+0, normal and distance, from the hit's +0x10).
// The position is dropped onto that plane along the direction at 0x693F10 and raised by 0.01. The main frame
// (obj+0x38) gets up = the plane normal, at = the source's at row, right = up x at, at = right x up (both
// normalized) and the new position; the distance it moved plus `extra` is added to obj+0x10. With obj+0x24 set the
// frame obj+0x3C copies the matrix of obj+0x48 -> +4. The frame obj+0x40 copies the main one, 50 higher, looking
// down (up = the main at, at = (0, -1, 0)), its right and up rebuilt and normalized. Each frame's flags are cleared
// (ClearFlags20003) and its node (+0x2C / +0x30 / +0x34) linked (LinkIntoList731084); returns what the last leaves.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00166828 {
PS2X_DECOMP(0x166828, PlaceOnGround_166828, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), source = arg(ctx, 1);
    const float extra = farg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const uint32_t pos = frame.at(0), hit = frame.at(0x10), delta = frame.at(0x20), from = frame.at(0x40), to = frame.at(0x50);
    const auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    const auto copy64 = [&](uint32_t dst, uint32_t src) {
        for (uint32_t k = 0; k < 0x40; k += 8)
            g.stu64(dst + k, g.ldu64(src + k));
    };
    // out = a x b, as the game writes it: out.x = a.y b.z - a.z b.y and so on
    const auto crossInto = [&](uint32_t m, uint32_t out, uint32_t a, uint32_t b) {
        g.stf(m + out, sub_s(mul_s(g.ldf(m + a + 4), g.ldf(m + b + 8)), mul_s(g.ldf(m + a + 8), g.ldf(m + b + 4))));
        g.stf(m + out + 4, sub_s(mul_s(g.ldf(m + a + 8), g.ldf(m + b)), mul_s(g.ldf(m + a), g.ldf(m + b + 8))));
        g.stf(m + out + 8, sub_s(mul_s(g.ldf(m + a), g.ldf(m + b + 4)), mul_s(g.ldf(m + a + 4), g.ldf(m + b))));
    };
    const auto normalize = [&](uint32_t v) { call(rdram, ctx, runtime, 0x24EA20u, {v, v}); }; // Vec3Normalize
    const auto finish = [&](uint32_t m, uint32_t node) {
        call(rdram, ctx, runtime, 0x24B650u, {m}); // ClearFlags20003
        return call(rdram, ctx, runtime, 0x2264B8u, {node}); // LinkIntoList731084
    };

    // PS2RECOMP-QUIRK: mul.s / add.s / sub.s / div.s / neg.s go through the recompiler's FPU helpers.
    copy3(pos, source + 0x30);
    if (const uint32_t world = g.ld32(g.ld32(0x33870Cu) + 0xC); world != 0)
        if (const uint32_t ground = call(rdram, ctx, runtime, 0x178E58u, {world}); ground != 0) // GetField80_178E58
        {
            copy3(to, source + 0x30);
            copy3(from, to);
            g.stf(from + 4, add_s(g.ldf(from + 4), fbits(0x3F800000u)));
            g.stf(to + 4, sub_s(g.ldf(to + 4), fbits(0x40000000u)));
            if (call(rdram, ctx, runtime, 0x218558u, {ground, from, to, hit}) == 1)
            {
                copy3(obj, hit + 0x10);
                g.st32(obj + 0xC, g.ld32(hit + 0x1C));
            }
        }

    // drop the position onto the plane along the direction at 0x693F10
    copy3(hit, 0x693F10u);
    const float nx = g.ldf(obj), ny = g.ldf(obj + 4), nz = g.ldf(obj + 8);
    const float px = g.ldf(pos), py = g.ldf(pos + 4), pz = g.ldf(pos + 8);
    const float dx = g.ldf(hit), dy = g.ldf(hit + 4), dz = g.ldf(hit + 8);
    const float side = add_s(add_s(add_s(mul_s(px, nx), mul_s(py, ny)), mul_s(pz, nz)), g.ldf(obj + 0xC));
    const float facing = add_s(add_s(mul_s(dx, nx), mul_s(dy, ny)), mul_s(dz, nz));
    const float t = div_s(neg_s(side), facing);
    g.stf(pos, add_s(px, mul_s(dx, t)));
    g.stf(pos + 8, add_s(pz, mul_s(dz, t)));
    g.stf(pos + 4, add_s(add_s(py, mul_s(dy, t)), fbits(0x3C23D70Au)));

    const uint32_t main = g.ld32(obj + 0x38);
    copy3(main + 0x10, obj);
    copy3(main + 0x20, source + 0x20);
    crossInto(main, 0, 0x10, 0x20);
    crossInto(main, 0x20, 0, 0x10); // at = right x up
    normalize(g.ld32(obj + 0x38) + 0x20);
    normalize(g.ld32(obj + 0x38));
    copy3(delta, g.ld32(obj + 0x38) + 0x30);
    for (uint32_t c = 0; c < 12; c += 4)
        g.stf(delta + c, sub_s(g.ldf(delta + c), g.ldf(pos + c)));
    call(rdram, ctx, runtime, 0x24EAA0u, {delta}); // Vec3Length
    g.stf(obj + 0x10, add_s(add_s(g.ldf(obj + 0x10), ctx->f[0]), extra));
    copy3(g.ld32(obj + 0x38) + 0x30, pos);
    finish(g.ld32(obj + 0x38), g.ld32(obj + 0x2C));

    if (g.ld32(obj + 0x24) != 0)
    {
        copy64(g.ld32(obj + 0x3C), g.ld32(g.ld32(obj + 0x48) + 4) + 0x10);
        call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x30)}); // LinkIntoList731084
    }

    // the overhead frame: the main one, 50 higher, looking down
    copy64(g.ld32(obj + 0x40), g.ld32(obj + 0x38));
    {
        const uint32_t top = g.ld32(obj + 0x40);
        g.stf(top + 0x34, add_s(g.ldf(top + 0x34), fbits(0x42480000u)));
    }
    copy3(g.ld32(obj + 0x40) + 0x10, g.ld32(obj + 0x38) + 0x20);
    g.st32(g.ld32(obj + 0x40) + 0x20, 0);
    g.st32(g.ld32(obj + 0x40) + 0x24, 0xBF800000u);
    g.st32(g.ld32(obj + 0x40) + 0x28, 0);
    const uint32_t top = g.ld32(obj + 0x40);
    crossInto(top, 0, 0x10, 0x20);
    crossInto(top, 0x10, 0x20, 0);
    normalize(g.ld32(obj + 0x40) + 0x10);
    normalize(g.ld32(obj + 0x40));
    ret(ctx, finish(g.ld32(obj + 0x40), g.ld32(obj + 0x34)));
}
} // namespace fn_00166828

// ===== 0x166E28 RandomPoint_166E28 (was 00166e28_RandomPoint_166E28.cpp) =====
// 0x166E28 RandomPoint_166E28(point, count): takes up to 16 nodes of the list 0x338670 (next at +0x6C; v0 = 0 when
// it is empty), picks one by rand (0x316030) % n, copies its record's (+0x38) point +0x30..+0x3B to point, moves x
// and z by a random amount in [-1, 1) (rand * 2^-31 - 0.5, doubled), stores n in *count and projects the point onto
// the node's plane {nx, ny, nz, d} at +0: point += n * -(n . point + d). v0 = 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00166e28 {
PS2X_DECOMP(0x166E28, RandomPoint_166E28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t point = arg(ctx, 0), countOut = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    uint32_t node = g.ld32(0x338670u);
    if (node == 0)
        return ret(ctx, 0);
    const uint32_t nodes = frame.at(0);
    int32_t n = 0;
    do
    {
        g.st32(nodes + 4 * n, node);
        ++n;
        node = g.ld32(node + 0x6C);
    } while (node != 0 && n < 16);
    const int32_t r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u));
    const int32_t pick = r % n;
    ctx->lo = sext(static_cast<uint32_t>(r / n));
    ctx->hi = sext(static_cast<uint32_t>(pick));
    const float kScale = fbits(0x30000000u); // 2^-31
    const uint32_t plane = g.ld32(nodes + 4 * static_cast<uint32_t>(pick));
    const uint32_t record = g.ld32(plane + 0x38);
    const uint64_t xy = g.ldu64(record + 0x30);
    const uint32_t z = g.ld32(record + 0x38);
    g.stu64(point, xy);
    g.st32(point + 8, z);
    setReg(ctx, 4, z);
    const float dx = cvtsw(call(rdram, ctx, runtime, 0x316030u));
    const float jitterX = mul_s(dx, kScale);
    float t = sub_s(jitterX, 0.5f);
    g.stf(point, add_s(g.ldf(point), add_s(t, t)));
    const float dz = cvtsw(call(rdram, ctx, runtime, 0x316030u));
    t = sub_s(mul_s(dz, kScale), 0.5f);
    const float pz = add_s(g.ldf(point + 8), add_s(t, t));
    const float px = g.ldf(point), py = g.ldf(point + 4);
    g.stf(point + 8, pz);
    const float a = mul_s(g.ldf(plane + 0), px);
    const float b = mul_s(g.ldf(plane + 4), py);
    const float c = mul_s(g.ldf(plane + 8), pz);
    const float d4 = g.ldf(plane + 0xC);
    g.st32(countOut, static_cast<uint32_t>(n));
    const float dist = -add_s(add_s(add_s(a, b), c), d4);
    const float x0 = g.ldf(point), y0 = g.ldf(point + 4), z0 = g.ldf(point + 8);
    const float x1 = add_s(x0, mul_s(g.ldf(plane + 0), dist));
    g.stf(point, x1);
    const float y1 = add_s(y0, mul_s(g.ldf(plane + 4), dist));
    g.stf(point + 4, y1);
    const float nz = mul_s(g.ldf(plane + 8), dist);
    const float z1 = add_s(z0, nz);
    g.stf(point + 8, z1);
    ctx->f[0] = nz;
    ctx->f[1] = x1;
    ctx->f[2] = y1;
    ctx->f[3] = dist;
    ctx->f[4] = z1;
    ctx->f[5] = py;
    ret(ctx, 1);
}
} // namespace fn_00166e28

// ===== 0x166FD8 DoNothing_166FD8 (was 00166fd8_DoNothing_166FD8.cpp) =====
// 0x166FD8 DoNothing_166FD8(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00166fd8 {
PS2X_DECOMP(0x166FD8, DoNothing_166FD8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00166fd8

// ===== 0x166FE0 SetAtOffsetThenHighByte10 (was 00166fe0_SetAtOffsetThenHighByte10.cpp) =====
// 0x166FE0 SetAtOffsetThenHighByte10(obj, ...): SetAtOffset67E6E4 (0x282DB8) with the arguments as they
// came, then SetHighByte62 (0x25EC60)(obj, 0x10); returns obj (the whole register)
#include "ps2x_decomp.h"
namespace fn_00166fe0 {
PS2X_DECOMP(0x166FE0, SetAtOffsetThenHighByte10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t objWhole = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x282DB8u);
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, 0x10u);
    call(rdram, ctx, runtime, 0x25EC60u);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_00166fe0

// ===== 0x167018 Destroy_167018 (was 00167018_Destroy_167018.cpp) =====
// 0x167018 Destroy_167018(obj, flags): Apply_167260 (0x167260)(obj, 0), destroys the atomic +0x20 (RpAtomicSetFrame
// 0x255FC0 with 0, RpAtomicDestroy 0x2554D0) and its frame +0x2C (RwFrameDestroy 0x226348), func_2557E0 (0x2557E0) on
// +0x24 when set, frees its slot +0x1C in the table 0x338678 (unless 8), destroys the camera +0x28
// (RwObjectHasFrameSetFrame 0x22B5A8 with 0, RwCameraDestroy 0x225210) and its frame +0x34, the texture +0x5C
// (RwTextureDestroy 0x22ADD0), the world +0x60 (UnlinkOwner34 (0x25E898)(world, light), RpWorldDestroy 0x25C730) and
// the light +0x64 (RpLightDestroy 0x2577D0), takes obj out of the list 0x338670 (next +0x6C; rebuilt in reverse order
// without it) and with flags bit 0 deletes it (OperatorDelete 0x2022E0).
#include "ps2x_decomp.h"
namespace fn_00167018 {
PS2X_DECOMP(0x167018, Destroy_167018, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x167260u, {obj, 0});
    call(rdram, ctx, runtime, 0x255FC0u, {g.ld32(obj + 0x20), 0});
    call(rdram, ctx, runtime, 0x2554D0u, {g.ld32(obj + 0x20)});
    call(rdram, ctx, runtime, 0x226348u, {g.ld32(obj + 0x2C)});
    if (const uint32_t lists = g.ld32(obj + 0x24); lists != 0)
        call(rdram, ctx, runtime, 0x2557E0u, {lists});
    const uint32_t slot = g.ld32(obj + 0x1C);
    setReg(ctx, 2, 0x340000u);
    if (slot != 8)
    {
        setReg(ctx, 2, 0x338678u);
        g.st32(0x338678u + slot * 4, 0);
    }
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x28), 0});
    call(rdram, ctx, runtime, 0x225210u, {g.ld32(obj + 0x28)});
    call(rdram, ctx, runtime, 0x226348u, {g.ld32(obj + 0x34)});
    const uint32_t texture = g.ld32(obj + 0x5C);
    g.st32(obj + 0x28, 0);
    if (texture != 0)
        call(rdram, ctx, runtime, 0x22ADD0u, {texture});
    if (const uint32_t world = g.ld32(obj + 0x60); world != 0)
    {
        call(rdram, ctx, runtime, 0x25E898u, {world, g.ld32(obj + 0x64)});
        call(rdram, ctx, runtime, 0x25C730u, {g.ld32(obj + 0x60)});
    }
    call(rdram, ctx, runtime, 0x2577D0u, {g.ld32(obj + 0x64)});
    uint32_t left = 0x340000u; // v0 as the game leaves it
    uint32_t node = g.ld32(0x338670u);
    g.st32(0x338670u, 0);
    while (node != 0)
    {
        const uint32_t next = g.ld32(node + 0x6C);
        if (node != obj)
        {
            left = g.ld32(0x338670u);
            g.st32(node + 0x6C, left);
            g.st32(0x338670u, node);
        }
        node = next;
    }
    setReg(ctx, 2, left);
    setReg(ctx, 5, flags & 1);
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_00167018

// ===== 0x167138 Remove_167138 (was 00167138_Remove_167138.cpp) =====
// 0x167138 Remove_167138(x): finds the node of the list at the word 0x338670 (node +0x20 item, +0x6C next)
// whose item is x (it must be there) and calls func_166278 (0x166278)(node); returns x
#include "ps2x_decomp.h"
namespace fn_00167138 {
PS2X_DECOMP(0x167138, Remove_167138, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 4);
    uint32_t node = g.ld32(0x338670u);
    while (sext(g.ld32(node + 0x20)) != x)
        node = g.ld32(node + 0x6C);
    call(rdram, ctx, runtime, 0x166278u, {node});
    setReg64(ctx, 2, x);
    retVoid(ctx);
}
} // namespace fn_00167138

// ===== 0x167198 CallOnField24_167198 (was 00167198_CallOnField24_167198.cpp) =====
// 0x167198 CallOnField24_167198(obj): when obj->+0x24 is set, func_255168 (0x255168)(it,
// ClearByte62_1674B0 (0x1674B0), 0)
#include "ps2x_decomp.h"
namespace fn_00167198 {
PS2X_DECOMP(0x167198, CallOnField24_167198, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t child = g.ld32(arg(ctx, 0) + 0x24);
    setReg(ctx, 4, child);
    setReg(ctx, 6, 0);
    if (child != 0)
        call(rdram, ctx, runtime, 0x255168u, {child, 0x1674B0u, 0});
    retVoid(ctx);
}
} // namespace fn_00167198

// ===== 0x1671C8 SetField48_1671C8 (was 001671c8_SetField48_1671C8.cpp) =====
// 0x1671C8 SetField48_1671C8(obj, value): the word at +0x48 of the object = value.
#include "ps2x_decomp.h"
namespace fn_001671c8 {
PS2X_DECOMP(0x1671C8, SetField48_1671C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x48, value);
    retVoid(ctx);
}
} // namespace fn_001671c8

// ===== 0x1671D0 AttachToPlayerClump_1671D0 (was 001671d0_AttachToPlayerClump_1671D0.cpp) =====
// 0x1671D0 AttachToPlayerClump_1671D0(obj): picks the player's (the word 0x33870C ->+0xC) clump: its +0x5C, not in
// mode 3 (+0xC0), else its +0x58; obj->+0x68 = it and AttachTo0AtGp7A04 (0x25E4B0)(it, obj->+0x20); then when
// obj->+0x24 is set, func_25E578 (0x25E578)(the player's +0x5C or, when that is 0, obj->+0x60, obj->+0x24)
#include "ps2x_decomp.h"
namespace fn_001671d0 {
PS2X_DECOMP(0x1671D0, AttachToPlayerClump_1671D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t player = g.ld32(g.ld32(0x33870Cu) + 0xC);
    g.st32(obj + 0x68, g.ld32(player + 0x5C));
    if (g.ld32(player + 0xC0) == 3)
        g.st32(obj + 0x68, 0);
    if (g.ld32(obj + 0x68) == 0)
        g.st32(obj + 0x68, g.ld32(player + 0x58));
    call(rdram, ctx, runtime, 0x25E4B0u, {g.ld32(obj + 0x68), g.ld32(obj + 0x20)});
    const uint32_t extra = g.ld32(obj + 0x24);
    if (extra == 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t target = g.ld32(player + 0x5C);
    if (target == 0)
        target = g.ld32(obj + 0x60);
    call(rdram, ctx, runtime, 0x25E578u, {target, extra});
    retVoid(ctx);
}
} // namespace fn_001671d0

// ===== 0x167260 Apply_167260 (was 00167260_Apply_167260.cpp) =====
// 0x167260 Apply_167260(obj): func_25E4F8 (0x25E4F8)(obj->+0x68, obj->+0x20); then when obj->+0x24 is set,
// func_25E668 (0x25E668)(the player's +0xC->+0x5C, or obj->+0x60 when that is 0, obj->+0x24)
#include "ps2x_decomp.h"
namespace fn_00167260 {
PS2X_DECOMP(0x167260, Apply_167260, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x25E4F8u, {g.ld32(obj + 0x68), g.ld32(obj + 0x20)});
    const uint32_t what = g.ld32(obj + 0x24);
    setReg(ctx, 2, 0x340000u);
    if (what != 0)
    {
        uint32_t to = g.ld32(g.ld32(g.ld32(0x33870Cu) + 0xC) + 0x5C);
        if (to == 0)
            to = g.ld32(obj + 0x60);
        call(rdram, ctx, runtime, 0x25E668u, {to, what});
    }
    retVoid(ctx);
}
} // namespace fn_00167260

// ===== 0x1672B8 SetField18AndNotify_1672B8 (was 001672b8_SetField18AndNotify_1672B8.cpp) =====
// 0x1672B8 SetField18AndNotify_1672B8(obj, value): obj->+0x18 = value; when obj->+0x24 is set,
// func_255168 (0x255168)(it, 0x167468, value) and returns what that returns; else returns 0
#include "ps2x_decomp.h"
namespace fn_001672b8 {
PS2X_DECOMP(0x1672B8, SetField18AndNotify_1672B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 6, reg64(ctx, 5));
    g.st32(obj + 0x18, arg(ctx, 2));
    const uint32_t target = g.ld32(obj + 0x24);
    setReg(ctx, 2, target);
    setReg(ctx, 4, target);
    if (target != 0)
    {
        setReg(ctx, 5, 0x167468u);
        call(rdram, ctx, runtime, 0x255168u);
    }
    retVoid(ctx);
}
} // namespace fn_001672b8

// ===== 0x1672F0 SetPoint4C50 (was 001672f0_SetPoint4C50.cpp) =====
// 0x1672F0 SetPoint4C50(obj, f12, f13): obj->+0x50 = f12, obj->+0x4C = f13; with obj->+0x28 set:
// 0x225158(it, {f12, f13} on the stack) and returns what that returns, else returns 0
#include "ps2x_decomp.h"
namespace fn_001672f0 {
PS2X_DECOMP(0x1672F0, SetPoint4C50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float x = farg(ctx, 0), y = farg(ctx, 1);
    g.stf(obj + 0x50, x);
    const uint32_t target = g.ld32(obj + 0x28);
    g.stf(obj + 0x4C, y);
    if (target == 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0x20);
    g.stf(frame.at(0), x);
    g.stf(frame.at(4), y);
    call(rdram, ctx, runtime, 0x225158u, {target, frame.at(0)});
    retVoid(ctx);
}
} // namespace fn_001672f0

// ===== 0x167328 SetFloat54AtMost1 (was 00167328_SetFloat54AtMost1.cpp) =====
// 0x167328 SetFloat54AtMost1(obj, f12): the float obj+0x54 = f12, at most 1.0 (f0 = 1.0).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00167328 {
PS2X_DECOMP(0x167328, SetFloat54AtMost1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ctx->f[0] = 1.0f;
    if (setCC(ctx, FPU_C_LT_S(1.0f, ctx->f[12])))
        ctx->f[12] = 1.0f;
    g.stf(arg(ctx, 0) + 0x54, ctx->f[12]);
    retVoid(ctx);
}
} // namespace fn_00167328

// ===== 0x167350 DoNothing_167350 (was 00167350_DoNothing_167350.cpp) =====
// 0x167350 DoNothing_167350(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00167350 {
PS2X_DECOMP(0x167350, DoNothing_167350, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00167350

// ===== 0x167358 RenderNearest_167358 (was 00167358_RenderNearest_167358.cpp) =====
// 0x167358 RenderNearest_167358(): when the player (word 0x33870C) has +0x28 and func_1D8800 (0x1D8800)(it) is set,
// the list at the word 0x338670 (next at +0x6C) is searched for the entry with the biggest float +0x10 above 0.07;
// that one is drawn (RenderClumpToCamera_1673F0 (0x1673F0)(it)) and its +0x10 cleared
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00167358 {
PS2X_DECOMP(0x167358, RenderNearest_167358, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t thing = g.ld32(g.ld32(0x33870Cu) + 0x28);
    if (thing == 0)
        return ret(ctx, 0x340000u);
    call(rdram, ctx, runtime, 0x1D8800u, {thing});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0x340000u);
    float best = asFloat(0x3D8F5C29u); // 0.07
    uint32_t pick = 0;
    for (uint32_t e = g.ld32(0x338670u); e != 0; e = g.ld32(e + 0x6C))
    {
        const float value = g.ldf(e + 0x10);
        ctx->f[0] = value;
        if (setCC(ctx, lt_s(best, value)))
        {
            best = value;
            pick = e;
        }
    }
    ctx->f[1] = best;
    setReg(ctx, 2, 0);
    if (pick == 0)
        return retVoid(ctx);
    call(rdram, ctx, runtime, 0x1673F0u, {pick});
    g.st32(pick + 0x10, 0);
    retVoid(ctx);
}
} // namespace fn_00167358

// ===== 0x1673F0 RenderClumpToCamera_1673F0 (was 001673f0_RenderClumpToCamera_1673F0.cpp) =====
// 0x1673F0 RenderClumpToCamera_1673F0(obj): when obj->+0x24 (a clump) is set: RwCameraClear (0x225070)(camera
// obj->+0x28, &black, 1), RwCameraBeginUpdate (0x224E88)(camera), func_1D8340 (0x1D8340)(), RpClumpRender
// (0x2550E0)(clump), RwCameraEndUpdate (0x224E68)(camera)
#include "ps2x_decomp.h"
namespace fn_001673f0 {
PS2X_DECOMP(0x1673F0, RenderClumpToCamera_1673F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t clump = g.ld32(obj + 0x24);
    setReg(ctx, 2, clump);
    if (clump == 0)
    {
        retVoid(ctx);
        return;
    }
    for (uint32_t i = 0; i < 4; ++i)
        g.st8(frame.at(i), 0); // RwRGBA {0, 0, 0, 0}
    call(rdram, ctx, runtime, 0x225070u, {g.ld32(obj + 0x28), frame.at(0), 1});
    call(rdram, ctx, runtime, 0x224E88u, {g.ld32(obj + 0x28)});
    call(rdram, ctx, runtime, 0x1D8340u); // a0 left as RwCameraBeginUpdate left it
    for (uint32_t i = 0; i < 4; ++i)
        g.st8(frame.at(0x10 + i), 0); // a second RwRGBA {0, 0, 0, 0}, not used
    call(rdram, ctx, runtime, 0x2550E0u, {g.ld32(obj + 0x24)});
    call(rdram, ctx, runtime, 0x224E68u, {g.ld32(obj + 0x28)});
    retVoid(ctx);
}
} // namespace fn_001673f0

// ===== 0x167468 SetHighByte62OnOff (was 00167468_SetHighByte62OnOff.cpp) =====
// 0x167468 SetHighByte62OnOff(obj, on): SetHighByte62 (0x25EC60)(obj, on ? 0x10 : 0) (on tested as a whole
// register); returns obj (the whole register)
#include "ps2x_decomp.h"
namespace fn_00167468 {
PS2X_DECOMP(0x167468, SetHighByte62OnOff, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t objWhole = reg64(ctx, 4);
    setReg(ctx, 5, reg64(ctx, 5) != 0 ? 0x10u : 0u);
    call(rdram, ctx, runtime, 0x25EC60u);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_00167468

// ===== 0x1674B0 ClearByte62_1674B0 (was 001674b0_ClearByte62_1674B0.cpp) =====
// 0x1674B0 ClearByte62_1674B0(obj): SetHighByte62 (0x25EC60)(obj, 0); returns obj
#include "ps2x_decomp.h"
namespace fn_001674b0 {
PS2X_DECOMP(0x1674B0, ClearByte62_1674B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    setReg(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x25EC60u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001674b0

// ===== 0x1674E0 CallDoNothing_1674E0 (was 001674e0_CallDoNothing_1674E0.cpp) =====
// 0x1674E0 CallDoNothing_1674E0(): DoNothing_166FD8 (0x166FD8)(1, 0xFFFF); returns what that returns
#include "ps2x_decomp.h"
namespace fn_001674e0 {
PS2X_DECOMP(0x1674E0, CallDoNothing_1674E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x166FD8u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001674e0

// ===== 0x167500 ReadRecords_167500 (was 00167500_ReadRecords_167500.cpp) =====
// 0x167500 ReadRecords_167500(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF5F8)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x693FB0): type 0 keeps the data's address in obj+0x44, types 1-11 copy the data float to
// obj+0x4C + 4*(type-1). Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1).
// v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_00167500 {
PS2X_DECOMP(0x167500, ReadRecords_167500, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF5F8u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        if (type == 0)
            g.st32(obj + 0x44, record + 8);
        else if (type < 12)
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + 0x4C + (type - 1) * 4, ctx->f[0]);
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00167500

// ===== 0x167668 UpdateDustEffect_167668 (was 00167668_UpdateDustEffect_167668.cpp) =====
// 0x167668 UpdateDustEffect(effect, dt f12): the dust / smoke screen effect. The spawn rate (+0x50 per second
// since +0x4C on the clock [0x3386A4]) adds to +0x78; its whole part (at most 8, none when dt is 0) makes that many
// random specks this frame: quads of random size (+0x54) and angle at a random spot of the 448 x 512 screen, one of
// 16 texture rows, alpha from [0x3386A8]. The puff rate (+0x5C since +0x58) adds to +0x7C. Up to six puffs (0x24
// bytes from +0x80: alive, x, -, cell, alpha, size, -size... and two wobble angles) drift (+0x70 / +0x74) until
// they leave the top (128) and are drawn as wobbling full-height quads. Everything goes out in one indexed draw
// (the hook at [0x730FFC], texture +0x48, additive states). While +0x7C is above 1, one puff per unit is started in
// a free slot with random values. Leaves the registers, lo / hi and f0 as the game does.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include "decomp_d.h"
namespace fn_00167668 {
PS2X_DECOMP(0x167668, UpdateDustEffect, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    using ps2x_decomp_d::divuLo;
    const Guest g{rdram, ctx, runtime};
    const uint32_t effect = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xFC0);
    const uint32_t sp = frame.at(0);
    const auto saveArea = [&](int r) {
        return frame.at(r == 31 ? 0xEC0u : r == 30 ? 0xED0u : 0xF50u - static_cast<uint32_t>(r - 16) * 0x10u);
    };
    for (int r : {17, 19, 20, 21, 30, 16, 18, 22, 23})
        std::memcpy(mem(rdram, saveArea(r)), &ctx->r[r], 16);
    std::memcpy(mem(rdram, saveArea(31)), &ctx->r[31], 8);
    for (int k = 20; k <= 31; ++k)
        g.stf(frame.at(0xF60u + static_cast<uint32_t>(k - 20) * 8u), ctx->f[k]);
    const auto finish = [&]() {
        for (int r : {16, 17, 18, 19, 20, 21, 22, 23, 30})
            std::memcpy(&ctx->r[r], mem(rdram, saveArea(r)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, saveArea(31)), 8);
        for (int k = 20; k <= 31; ++k)
            ctx->f[k] = g.ldf(frame.at(0xF60u + static_cast<uint32_t>(k - 20) * 8u));
        retVoid(ctx);
    };

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4];
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    const auto random = [&]() { return callAt(0x281D28u); }; // RandomNext
    const auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto ldf = [&](uint32_t off) { return g.ldf(effect + off); };
    const auto stf = [&](uint32_t off, float v) { g.stf(effect + off, v); };
    const auto intToFloat = [&](uint32_t at) { return cvtsw(static_cast<int32_t>(g.ld32(at))); };
    constexpr uint32_t kClock = 0x3386A4u, kAlphaScale = 0x3386A8u, kFullAlpha = 0x693FE0u;
    constexpr float kSpeckSize = 0.2f, kDepth = 5.0f;
    reload();

    // PS2RECOMP-QUIRK: add.s / sub.s / mul.s / div.s / cvt.w.s / cvt.s.w / c.lt.s / c.eq.s with host float rules
    float rate = mul_s(sub_s(g.ldf(kClock), ldf(0x4Cu)), ldf(0x50u));
    if (lt_s(rate, 0.0f))
        rate = 0.0f;
    const float pending = add_s(ldf(0x78u), rate);
    stf(0x78u, pending);
    float puffRate = mul_s(sub_s(g.ldf(kClock), ldf(0x58u)), ldf(0x5Cu));
    if (lt_s(puffRate, 0.0f))
        puffRate = 0.0f;
    int32_t specks = cvtws(pending);
    stf(0x7Cu, add_s(ldf(0x7Cu), mul_s(dt, puffRate)));
    stf(0x78u, sub_s(pending, cvtsw(specks)));
    if (!(specks < 9))
        specks = 8;
    if (eq_s(dt, 0.0f))
        specks = 0;
    a0 = sext(static_cast<uint32_t>(specks));
    const float aspect = g.ld32(g.ld32(0x33830Cu) + 0x198u) != 0 ? fbits(0x3F24924Au) : fbits(0x3F5B6DB7u);
    g.stf(sp + 0xEB0u, aspect);

    uint32_t vertex = sp, index = sp + 0xE00u, first = 0, quads = 0;
    const uint32_t alive = effect + 0x80u;
    // one vertex {x y z, -, u v, depth, -, r g b a} of the 0x40-byte layout
    const auto put = [&](float x, float y, float u, float v, float shade, float alpha) {
        g.stf(vertex + 8u, kSpeckSize);
        g.stf(vertex + 0x18u, kDepth);
        g.stf(vertex + 0x10u, u);
        g.stf(vertex + 0x14u, v);
        g.stf(vertex, x);
        g.stf(vertex + 4u, y);
        g.stf(vertex + 0x20u, shade);
        g.stf(vertex + 0x24u, shade);
        g.stf(vertex + 0x28u, shade);
        g.stf(vertex + 0x2Cu, alpha);
        vertex += 0x40u;
    };
    const auto triangles = [&](const uint32_t (&order)[6]) {
        for (uint32_t k = 0; k < 6; ++k)
            g.st16(index + k * 2u, static_cast<uint16_t>(first + order[k]));
        a0 = sext(first + (order[2] == 1 ? 2u : 3u));
        ++quads;
        first += 4u;
        index += 0xCu;
    };
    for (int32_t left = specks; left > 0; --left) // the specks
    {
        const uint32_t row = (random() & 0xFu) << 3;
        const float sx = cvtsw(static_cast<int32_t>(random() & 0x1FFu));
        const uint32_t r3 = random();
        divuLo(ctx, r3, 0x1C0u);
        const float sy = cvtsw(static_cast<int32_t>(static_cast<uint32_t>(ctx->hi)));
        const float size = mul_s(mul_s(div_s(cvtsw(static_cast<int32_t>(random() & 0xFFu)), 255.0f), ldf(0x54u)),
                                 fbits(0x3FD2D2D3u));
        const uint32_t r5 = random();
        const float wide = mul_s(size, g.ldf(sp + 0xEB0u));
        const float angle = mul_s(cvtsw(static_cast<int32_t>(r5 & 0xFFu)), fbits(0x3CC90FDBu));
        ctx->f[12] = angle;
        callAt(0x26C590u); // Sinf26C590
        const float s = ctx->f[0];
        ctx->f[12] = angle;
        callAt(0x26C3A0u); // Cosf26C3A0
        const float c = ctx->f[0];
        const uint32_t r6 = random();
        const float v0 = mul_s(cvtsw(static_cast<int32_t>(row)), 0.0625f), v1 = add_s(v0, 0.0625f);
        const float sw = mul_s(s, wide), ch = mul_s(c, size);
        const float shade = cvtsw(cvtws(mul_s(cvtsw(static_cast<int32_t>((r6 & 0x7Fu) + 0x40u)), g.ldf(kAlphaScale))));
        const float full = intToFloat(kFullAlpha);
        const float cw = mul_s(c, wide), sh = mul_s(s, size);
        put(add_s(sx, sw), add_s(sy, ch), 0.75f, v0, shade, 255.0f);
        put(add_s(sx, cw), sub_s(sy, sh), 1.0f, v0, shade, full);
        put(sub_s(sx, sw), sub_s(sy, ch), 1.0f, v1, shade, full);
        put(sub_s(sx, cw), add_s(sy, sh), 0.75f, v1, shade, full);
        triangles({0, 2, 1, 0, 3, 2});
    }

    // the puffs drift up
    int32_t drifting = 0;
    a1 = 0;
    a2 = sext(alive + 0xD8u);
    for (uint32_t k = 0; k < 6; ++k)
    {
        const uint32_t on = alive + k * 0x24u, p = effect + 0x84u + k * 0x24u;
        a0 = sext(on + 0x24u);
        if (g.ld32(on) == 0)
            continue;
        const float rise = mul_s(dt, ldf(0x70u));
        const float y = add_s(g.ldf(p + 0x14u), rise);
        const float x = add_s(g.ldf(p), mul_s(g.ldf(p + 4u), dt));
        g.stf(p + 0x14u, y);
        g.stf(p + 0x18u, add_s(g.ldf(p + 0x18u), mul_s(mul_s(dt, fbits(0x40D66666u)), ldf(0x74u))));
        g.stf(p, x);
        g.stf(p + 0x1Cu, add_s(g.ldf(p + 0x1Cu), mul_s(mul_s(dt, fbits(0x404AE148u)), ldf(0x74u))));
        if (lt_s(y, 128.0f))
            a1 = sext(static_cast<uint32_t>(++drifting));
        else
            g.st32(on, 0u);
    }
    setReg(ctx, 2, 0x24u);
    if (drifting > 0)
        for (uint32_t k = 0; k < 6; ++k)
        {
            const uint32_t off = mult(k, 0x24u);
            if (g.ld32(alive + off) == 0)
                continue;
            const uint32_t p = effect + off;
            const float u0 = mul_s(cvtsw(static_cast<int32_t>(g.ld32(p + 0x8Cu))), 0.25f);
            ctx->f[12] = g.ldf(p + 0x9Cu);
            callAt(0x26C590u);
            float wobble = ctx->f[0];
            const float u1 = add_s(u0, 0.25f);
            ctx->f[12] = g.ldf(p + 0xA0u);
            callAt(0x26C590u);
            wobble = mul_s(mul_s(wobble, ctx->f[0]), ldf(0x6Cu));
            const float half = mul_s(mul_s(ldf(0x68u), 0.5f), g.ldf(sp + 0xEB0u));
            const float centre = add_s(g.ldf(effect + 0x84u + off), wobble);
            const float top = g.ldf(p + 0x98u);
            const float v0 = mul_s(top, 0.0078125f), v1 = mul_s(add_s(top, g.ldf(p + 0x94u)), 0.0078125f);
            const int32_t a = static_cast<int32_t>(g.ld32(p + 0x90u));
            const float shade = cvtsw((a + static_cast<int32_t>(static_cast<uint32_t>(a) >> 31)) >> 1);
            const float full = intToFloat(kFullAlpha);
            const float leftX = sub_s(centre, half), rightX = add_s(centre, half);
            put(leftX, 0.0f, u0, v0, shade, full);
            put(rightX, 0.0f, u1, v0, shade, full);
            put(leftX, 448.0f, u0, v1, shade, full);
            put(rightX, 448.0f, 0.75f, v1, shade, full);
            g.st32(vertex - 0x100u + 4u, 0u);
            g.st32(vertex - 0xC0u + 4u, 0u);
            triangles({0, 1, 3, 0, 3, 2});
        }

    if (quads != 0) // draw it all
    {
        const auto state = [&](uint32_t which, uint64_t value) {
            a0 = which;
            a1 = value;
            callAt(g.ld32(0x730FE8u));
        };
        state(7u, 2u);
        state(14u, 0u);
        state(6u, 0u);
        state(8u, 0u);
        state(1u, sext(g.ld32(effect + 0x48u)));
        state(12u, 1u);
        state(20u, 2u);
        state(21u, 1u);
        state(10u, 5u);
        state(11u, 2u);
        a0 = 2;
        a1 = 0x42u;
        callAt(0x2312A8u); // SetRenderState2312A8
        state(20u, 1u);
        t0 = mult(quads, 6u);
        a0 = 3;
        a1 = sext(sp);
        a3 = sext(sp + 0xE00u);
        a2 = quads << 2;
        callAt(g.ld32(0x730FFCu)); // the indexed draw
        a0 = 2;
        a1 = 0x44u;
        callAt(0x2312A8u);
    }

    // new puffs, one per whole unit of +0x7C
    ctx->f[0] = ldf(0x7Cu);
    while (lt_s(1.0f, ctx->f[0]))
    {
        stf(0x7Cu, sub_s(ctx->f[0], 1.0f));
        int32_t slot = -1;
        a0 = 0;
        for (uint32_t k = 0; k < 6; ++k)
        {
            if (g.ld32(alive + k * 0x24u) == 0)
            {
                slot = static_cast<int32_t>(k);
                a0 = 7;
                break;
            }
            a0 = k + 1u;
        }
        const uint32_t off = mult(static_cast<uint32_t>(slot), 0x24u);
        if (slot == -1)
            setReg(ctx, 2, 0xFFFFFFFFu);
        else
        {
            g.st32(alive + off, 1u);
            a0 = random();
            a1 = sext(effect + 0x84u + off);
            g.stf(effect + 0x84u + off, cvtsw(static_cast<int32_t>(static_cast<uint32_t>(a0) & 0x1FFu)));
            const uint32_t r2 = random();
            divuLo(ctx, r2, 3u);
            a1 = ctx->hi;
            mult(static_cast<uint32_t>(slot), 0x24u);
            const uint32_t p = effect + off;
            g.st32(p + 0x8Cu, static_cast<uint32_t>(a1));
            a0 = sext(p);
            const float spread = ldf(0x64u);
            g.stf(p + 0x94u, spread);
            g.stf(p + 0x98u, sub_s(0.0f, spread));
            a0 = random();
            a1 = sext(effect + 0x9Cu + off);
            g.stf(effect + 0x9Cu + off, mul_s(cvtsw(static_cast<int32_t>(static_cast<uint32_t>(a0) & 0xFFu)), fbits(0x3CC90FDBu)));
            const uint32_t r4 = random();
            mult(static_cast<uint32_t>(slot), 0x24u);
            a1 = sext(r4);
            a0 = r4 & 0xFFu;
            a2 = sext(effect + 0xA0u + off);
            g.stf(effect + 0xA0u + off, mul_s(cvtsw(static_cast<int32_t>(r4 & 0xFFu)), fbits(0x3CC90FDBu)));
            const uint32_t r5 = random();
            mult(static_cast<uint32_t>(slot), 0x24u);
            a1 = sext(r5);
            a0 = r5 & 0xFFu;
            a2 = sext(effect + 0x88u + off);
            g.stf(effect + 0x88u + off,
                  mul_s(sub_s(mul_s(cvtsw(static_cast<int32_t>(r5 & 0xFFu)), fbits(0x3C008081u)), 1.0f), ldf(0x60u)));
            const uint32_t r6 = random();
            mult(static_cast<uint32_t>(slot), 0x24u);
            g.st32(effect + 0x90u + off, (r6 & 0x7Fu) + 0x40u);
            const uint32_t r7 = random();
            const uint32_t alpha = (r7 & 0x7Fu) + 0x40u;
            setReg(ctx, 2, alpha);
            g.st32(effect + 0x90u + off,
                   static_cast<uint32_t>(cvtws(mul_s(cvtsw(static_cast<int32_t>(alpha)), g.ldf(kAlphaScale)))));
        }
        ctx->f[0] = ldf(0x7Cu);
    }
    finish();
}
} // namespace fn_00167668

// ===== 0x168170 FileStatics_168170 (was 00168170_FileStatics_168170.cpp) =====
// 0x168170 FileStatics_168170(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF5F8 = func_1FC9A8 (0x1FC9A8)(0x694050) and the
// pool
// at 0x6BF600 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x694050, New168240_1681E8 (0x1681E8), 0x158));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00168170 {
PS2X_DECOMP(0x168170, FileStatics_168170, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF5F8u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x694050u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF600u, 0x694050u, 0x1681E8u, 0x158});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF600u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00168170

// ===== 0x1681E8 New168240_1681E8 (was 001681e8_New168240_1681E8.cpp) =====
// 0x1681E8 New168240_1681E8(owner): allocates 0x158 bytes (func_2023C0 (0x2023C0)(0x158, 2)),
// constructs it with func_168240 (0x168240)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_001681e8 {
PS2X_DECOMP(0x1681E8, New168240_1681E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x158, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x168240u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_001681e8

// ===== 0x168240 Construct_168240 (was 00168240_Construct_168240.cpp) =====
// 0x168240 Construct_168240(obj): base constructor Construct_13C168 (0x13C168), vtables 0x693FE8 (+0x3C) / 0x694008
// (+0x34), the default numbers (+0x4C 0.25, +0x50 10, +0x54 24, +0x58 0.25, +0x5C 5, +0x60 128, +0x64 33, +0x68 8,
// +0x6C 11, +0x70 93, +0x74 1; +0x44/+0x48/+0x78/+0x7C 0), registers for 0x6F8880 (Call1FECD8IfNot701A70
// (0x1FF260)(obj + 0x38, id, 0, 0x8000)), becomes 0x3386A0 when that is empty and clears the 6 words +0x134 -
// k * 0x24. Returns obj.
#include "ps2x_decomp.h"
namespace fn_00168240 {
PS2X_DECOMP(0x168240, Construct_168240, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    call(rdram, ctx, runtime, 0x13C168u);
    // the constants stay in f0-f9 as the game leaves them
    ctx->f[9] = 0.25f;
    ctx->f[6] = 10.0f;
    ctx->f[7] = 24.0f;
    ctx->f[8] = 5.0f;
    ctx->f[5] = 128.0f;
    ctx->f[4] = 33.0f;
    ctx->f[3] = 8.0f;
    ctx->f[2] = 11.0f;
    ctx->f[1] = 93.0f;
    ctx->f[0] = 1.0f;
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x48, 0);
    g.st32(obj + 0x78, 0);
    g.st32(obj + 0x7C, 0);
    g.st32(obj + 0x3C, 0x693FE8u);
    g.st32(obj + 0x34, 0x694008u);
    setReg(ctx, 2, 0x693FE8u);
    setReg(ctx, 3, 0x694008u);
    g.stf(obj + 0x50, 10.0f);
    g.stf(obj + 0x54, 24.0f);
    g.stf(obj + 0x58, 0.25f);
    g.stf(obj + 0x5C, 5.0f);
    g.stf(obj + 0x60, 128.0f);
    g.stf(obj + 0x64, 33.0f);
    g.stf(obj + 0x68, 8.0f);
    g.stf(obj + 0x6C, 11.0f);
    g.stf(obj + 0x70, 93.0f);
    g.stf(obj + 0x74, 1.0f);
    g.stf(obj + 0x4C, 0.25f);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000u});
    if (g.ld32(0x3386A0u) == 0)
        g.st32(0x3386A0u, obj);
    for (uint32_t k = 0; k < 6; ++k)
        g.st32(obj + 0x134 - k * 0x24, 0);
    setReg(ctx, 3, 0xFFFFFFFFu);
    ret(ctx, obj);
}
} // namespace fn_00168240

// ===== 0x168358 Destruct_168358 (was 00168358_Destruct_168358.cpp) =====
// 0x168358 Destruct_168358(obj, flags): vtables +0x3C = 0x693FE8 and +0x34 = 0x694008; clears the word 0x3386A0
// when it points at obj; func_1FEC30 (0x1FEC30)(obj + 0x38, 0x6F8880); then the base func_13C210 (0x13C210)(obj,
// flags)
#include "ps2x_decomp.h"
namespace fn_00168358 {
PS2X_DECOMP(0x168358, Destruct_168358, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x693FE8u);
    g.st32(obj + 0x34, 0x694008u);
    if (sext(g.ld32(0x3386A0u)) == objWhole)
        g.st32(0x3386A0u, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_00168358

// ===== 0x1683C8 Call168450IfKey6F8880 (was 001683c8_Call168450IfKey6F8880.cpp) =====
// 0x1683C8 Call168450IfKey6F8880(obj, p): DoNothing_13C2F0 (0x13C2F0) with the arguments as they came; when
// *p == the word at 0x6F8880: returns 0x168450(obj, p->+4), else returns 0x700000 (that address's upper half, as
// the code leaves it)
#include "ps2x_decomp.h"
namespace fn_001683c8 {
PS2X_DECOMP(0x1683C8, Call168450IfKey6F8880, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    if (g.ld32(p) != g.ld32(0x6F8880u))
    {
        ret(ctx, 0x700000u);
        return;
    }
    call(rdram, ctx, runtime, 0x168450u, {obj, g.ld32(p + 4)});
    retVoid(ctx);
}
} // namespace fn_001683c8

// ===== 0x168418 LookUpByField44_168418 (was 00168418_LookUpByField44_168418.cpp) =====
// 0x168418 LookUpByField44_168418(obj): when obj->+0x44 is set, obj->+0x48 =
// func_1FC8A0 (0x1FC8A0)(obj + 4, obj->+0x44); returns what that returns, else 0
#include "ps2x_decomp.h"
namespace fn_00168418 {
PS2X_DECOMP(0x168418, LookUpByField44_168418, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t key = g.ld32(obj + 0x44);
    setReg(ctx, 5, key);
    if (key != 0)
    {
        const uint32_t found = call(rdram, ctx, runtime, 0x1FC8A0u, {obj + 4});
        g.st32(obj + 0x48, found);
    }
    retVoid(ctx);
}
} // namespace fn_00168418

// ===== 0x168450 DoNothing_168450 (was 00168450_DoNothing_168450.cpp) =====
// 0x168450 DoNothing_168450(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00168450 {
PS2X_DECOMP(0x168450, DoNothing_168450, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00168450

// ===== 0x168458 CallIfGlobal3386A0_168458 (was 00168458_CallIfGlobal3386A0_168458.cpp) =====
// 0x168458 CallIfGlobal3386A0_168458(): func_167668 (0x167668)(the word at 0x3386A0) when that is set;
// returns what that returns (v0 is left as it was when it isn't)
#include "ps2x_decomp.h"
namespace fn_00168458 {
PS2X_DECOMP(0x168458, CallIfGlobal3386A0_168458, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(0x3386A0u);
    setReg(ctx, 2, 0x340000u);
    setReg(ctx, 4, p);
    if (p != 0)
        call(rdram, ctx, runtime, 0x167668u);
    retVoid(ctx);
}
} // namespace fn_00168458

// ===== 0x168480 StaticConstructors_168480 (was 00168480_StaticConstructors_168480.cpp) =====
// 0x168480 StaticConstructors_168480(): runs the static constructors of one source file: func_168170 (0x168170)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00168480 {
PS2X_DECOMP(0x168480, StaticConstructors_168480, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x168170u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00168480

// ===== 0x1684A0 StaticDestructors_1684A0 (was 001684a0_StaticDestructors_1684A0.cpp) =====
// 0x1684A0 StaticDestructors_1684A0(): runs the static destructors of one source file: func_168170 (0x168170)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001684a0 {
PS2X_DECOMP(0x1684A0, StaticDestructors_1684A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x168170u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001684a0

// ===== 0x1684C0 ReadRecords_1684C0 (was 001684c0_ReadRecords_1684C0.cpp) =====
// 0x1684C0 ReadRecords_1684C0(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF608)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x694060): types 0-3 copy the float to obj+0x54 / +0x58 / +0x60 / +0x64, type 4 sets
// obj+0x50 = 1, +0x5C = 1.0 for a set first data word (else both 0), 5 / 6 AssignRef1FECD8 (0x1FF3D0)(obj + 0x38,
// obj + 0x74 / +0x7C, data, 0). Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the
// last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_001684c0 {
PS2X_DECOMP(0x1684C0, ReadRecords_1684C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF608u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        constexpr uint32_t kFloatField[4] = {0x54u, 0x58u, 0x60u, 0x64u};
        switch (type)
        {
        case 4:
            if (g.ld32(record + 8) != 0)
            {
                ctx->f[0] = 1.0f;
                g.st32(obj + 0x50, 1);
                g.stf(obj + 0x5C, 1.0f);
            }
            else
            {
                g.st32(obj + 0x50, 0);
                g.st32(obj + 0x5C, 0);
            }
            break;
        case 5: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x74, record + 8, 0}); break;
        case 6: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x7C, record + 8, 0}); break;
        case 0:
        case 1:
        case 2:
        case 3:
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + kFloatField[type], ctx->f[0]);
            break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_001684c0

// ===== 0x168608 FileStatics_168608 (was 00168608_FileStatics_168608.cpp) =====
// 0x168608 FileStatics_168608(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF608 = func_1FC9A8 (0x1FC9A8)(0x6940E8) and the
// pool
// at 0x6BF610 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x6940E8, New1686C8_168680 (0x168680), 0x84));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00168608 {
PS2X_DECOMP(0x168608, FileStatics_168608, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF608u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6940E8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF610u, 0x6940E8u, 0x168680u, 0x84});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF610u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00168608

// ===== 0x168680 New1686C8_168680 (was 00168680_New1686C8_168680.cpp) =====
// 0x168680 New1686C8_168680(owner): allocates 0x84 bytes (func_2023C0 (0x2023C0)(0x84, 2)),
// constructs it with func_1686C8 (0x1686C8)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00168680 {
PS2X_DECOMP(0x168680, New1686C8_168680, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x84, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x1686C8u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00168680

// ===== 0x1686C8 Construct_1686C8 (was 001686c8_Construct_1686C8.cpp) =====
// 0x1686C8 Construct_1686C8(obj): base constructor Construct_13C168 (0x13C168), ReturnArg0_1E4928 (0x1E4928)(obj +
// 0x44), vtables 0x694080 (+0x3C) and 0x6940A0 (+0x34), clears the refs +0x74 / +0x7C (ClearRef 0x1FEF98, SetWord
// 0x1FEFE0 with 0), sets +0x54..+0x64 to 1.0 and the rest to 0, puts obj at the front of the list at 0x3386AC (next
// +0x4C) and registers it twice (Call1FECD8IfNot701A70 (0x1FF260)(obj + 0x38, 0x6F8880 / 0x6F8898, 0, 0x8000)).
// Returns obj.
#include "ps2x_decomp.h"
namespace fn_001686c8 {
PS2X_DECOMP(0x1686C8, Construct_1686C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x13C168u);
    call(rdram, ctx, runtime, 0x1E4928u, {obj + 0x44});
    g.st32(obj + 0x3C, 0x694080u);
    setReg(ctx, 3, 0x694080u);
    setReg(ctx, 2, 0x6940A0u);
    g.st32(obj + 0x34, 0x6940A0u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x74});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x7C});
    g.st32(obj + 0x50, 0);
    g.st32(obj + 0x5C, 0);
    for (uint32_t off : {0x64u, 0x54u, 0x58u, 0x60u})
        g.stf(obj + off, 1.0f);
    ctx->f[0] = 1.0f;
    call(rdram, ctx, runtime, 0x1FEFE0u, {obj + 0x74, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {obj + 0x7C, 0});
    g.st32(obj + 0x68, 0);
    g.st32(obj + 0x6C, 0);
    g.st32(obj + 0x70, 0);
    const uint32_t head = g.ld32(0x3386ACu);
    g.st32(obj + 0x4C, head);
    g.st32(0x3386ACu, obj);
    setReg(ctx, 2, head);
    setReg(ctx, 3, 0x340000u);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8898u, 0, 0x8000u});
    ret(ctx, obj);
}
} // namespace fn_001686c8

// ===== 0x1687C8 Destruct_1687C8 (was 001687c8_Destruct_1687C8.cpp) =====
// 0x1687C8 Destruct_1687C8(obj, flags): vtables 0x694080 (+0x3C) / 0x6940A0 (+0x34), unregisters +0x38 from 0x6F8898,
// 0x6F8880 and its refs +0x74 / +0x7C (ReleaseRef 0x1FEC30, func_1FEB08 0x1FEB08), takes obj out of the list at
// 0x3386AC (next +0x4C; the list is rebuilt, in reverse order, without it), deletes the refs (DeletingDtor_1FEFB0
// 0x1FEFB0 with 2) and +0x44 (DeletingDtor_1E4930 0x1E4930 with 0) and ends with Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_001687c8 {
PS2X_DECOMP(0x1687C8, Destruct_1687C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x60);
    const uint32_t listener = obj + 0x38, first = obj + 0x74, second = obj + 0x7C;
    g.st32(obj + 0x3C, 0x694080u);
    g.st32(obj + 0x34, 0x6940A0u);
    setReg(ctx, 2, 0x694080u);
    setReg(ctx, 3, 0x6940A0u);
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6F8898u});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, first});
    call(rdram, ctx, runtime, 0x1FEB08u, {first});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, second});
    call(rdram, ctx, runtime, 0x1FEB08u, {second});
    uint32_t node = g.ld32(0x3386ACu);
    g.st32(0x3386ACu, 0);
    while (node != 0)
    {
        const uint32_t next = g.ld32(node + 0x4C);
        if (node != obj)
        {
            g.st32(node + 0x4C, g.ld32(0x3386ACu));
            g.st32(0x3386ACu, node);
        }
        node = next;
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {second, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {first, 2});
    call(rdram, ctx, runtime, 0x1E4930u, {obj + 0x44, 0});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_001687c8

// ===== 0x1688E0 OnEvent1688E0 (was 001688e0_OnEvent1688E0.cpp) =====
// 0x1688E0 OnEvent1688E0(obj, p): DoNothing_13C2F0 (0x13C2F0) with the arguments as they came; obj->+0x50 =
// 1 when *p == obj->+0x74, then = 0 when *p == obj->+0x7C; when *p is the word at 0x6F8880 or at 0x6F8898: returns
// 0x168968(obj, f12 = (p->+4)->+8 (float)), else returns 0x700000 (an address's upper half, as the code leaves it)
#include "ps2x_decomp.h"
namespace fn_001688e0 {
PS2X_DECOMP(0x1688E0, OnEvent1688E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    if (g.ld32(p) == g.ld32(obj + 0x74))
        g.st32(obj + 0x50, 1);
    if (g.ld32(p) == g.ld32(obj + 0x7C))
        g.st32(obj + 0x50, 0);
    const uint32_t key = g.ld32(p);
    if (key != g.ld32(0x6F8880u) && key != g.ld32(0x6F8898u))
    {
        ret(ctx, 0x700000u);
        return;
    }
    ctx->f[12] = g.ldf(g.ld32(p + 4) + 8);
    call(rdram, ctx, runtime, 0x168968u, {obj});
    retVoid(ctx);
}
} // namespace fn_001688e0

// ===== 0x168968 StepLevel5C (was 00168968_StepLevel5C.cpp) =====
// 0x168968 StepLevel5C(obj, f12): the float obj+0x5C goes up by f12 * +0x60 (at most 1.0) when obj+0x50 is set, else
// down by f12 * +0x64 (at least 0). Then +0x6C = +0x58 * it, +0x68 = +0x54 * it and +0x70 = (int)(+0x6C * 1024).
// Returns obj+0x50.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00168968 {
PS2X_DECOMP(0x168968, StepLevel5C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t up = g.ld32(obj + 0x50);
    if (up != 0)
    {
        ctx->f[0] = g.ldf(obj + 0x60);
        ctx->f[1] = g.ldf(obj + 0x5C);
        ctx->f[0] = FPU_MUL_S(ctx->f[12], ctx->f[0]);
        ctx->f[2] = 1.0f;
        ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[0]);
        const bool over = setCC(ctx, FPU_C_LT_S(ctx->f[2], ctx->f[1]));
        g.stf(obj + 0x5C, ctx->f[1]);
        if (over)
            g.stf(obj + 0x5C, ctx->f[2]);
    }
    else
    {
        ctx->f[0] = g.ldf(obj + 0x64);
        ctx->f[1] = g.ldf(obj + 0x5C);
        ctx->f[0] = FPU_MUL_S(ctx->f[12], ctx->f[0]);
        ctx->f[2] = 0.0f;
        ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[0]);
        const bool under = setCC(ctx, FPU_C_LT_S(ctx->f[1], ctx->f[2]));
        g.stf(obj + 0x5C, ctx->f[1]);
        if (under)
            g.stf(obj + 0x5C, ctx->f[2]);
    }
    ctx->f[3] = g.ldf(obj + 0x5C);
    ctx->f[1] = g.ldf(obj + 0x58);
    ctx->f[0] = g.ldf(obj + 0x54);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[3]);
    ctx->f[2] = 1024.0f;
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[3]);
    ctx->f[2] = FPU_MUL_S(ctx->f[1], ctx->f[2]);
    g.stf(obj + 0x6C, ctx->f[1]);
    g.stf(obj + 0x68, ctx->f[0]);
    const uint32_t fixed = static_cast<uint32_t>(cvtWS(ctx->f[2]));
    ctx->f[0] = asFloat(fixed);
    g.st32(obj + 0x70, fixed);
    ret(ctx, up);
}
} // namespace fn_00168968

// ===== 0x1689F0 TotalFloat68 (was 001689f0_TotalFloat68.cpp) =====
// 0x1689F0 TotalFloat68(): the sum of the float +0x68 of every node of the list at 0x3386AC (next at +0x4C), at most
// 1.0 (f0). Returns 0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001689f0 {
PS2X_DECOMP(0x1689F0, TotalFloat68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ctx->f[1] = 0.0f;
    for (uint32_t n = g.ld32(0x3386ACu); n != 0;)
    {
        ctx->f[0] = g.ldf(n + 0x68);
        n = g.ld32(n + 0x4C);
        ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[0]);
    }
    ctx->f[0] = 1.0f;
    if (setCC(ctx, FPU_C_LT_S(ctx->f[0], ctx->f[1])))
        ctx->f[1] = ctx->f[0];
    ctx->f[0] = ctx->f[1];
    ret(ctx, 0);
}
} // namespace fn_001689f0

// ===== 0x168A50 TotalSize3386B4 (was 00168a50_TotalSize3386B4.cpp) =====
// 0x168A50 TotalSize3386B4(): the word at 0x3386B4 plus +0x70 of every node of the list at 0x3386AC (next at +0x4C),
// at most 0x3FF (signed).
#include "ps2x_decomp.h"
namespace fn_00168a50 {
PS2X_DECOMP(0x168A50, TotalSize3386B4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t total = g.ld32(0x3386B4u);
    for (uint32_t n = g.ld32(0x3386ACu); n != 0;)
    {
        const uint32_t v = g.ld32(n + 0x70);
        n = g.ld32(n + 0x4C);
        total += v;
    }
    ret(ctx, static_cast<int32_t>(total) < 0x400 ? total : 0x3FFu);
}
} // namespace fn_00168a50

// ===== 0x168A90 SetFloat3386B0Fixed (was 00168a90_SetFloat3386B0Fixed.cpp) =====
// 0x168A90 SetFloat3386B0Fixed(f12): the float at 0x3386B0 = f12 and the word at 0x3386B4 = (int)(f12 * 1024) (the
// EE's truncating, saturating convert).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00168a90 {
PS2X_DECOMP(0x168A90, SetFloat3386B0Fixed, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.stf(0x3386B0u, farg(ctx, 0));
    const float t1 = FPU_MUL_S(farg(ctx, 0), 1024.0f);
    const uint32_t t2 = static_cast<uint32_t>(cvtWS(t1));
    g.st32(0x3386B4u, t2);
    ctx->f[0] = t1;
    ret(ctx, 0x340000u);
}
} // namespace fn_00168a90

// ===== 0x168AB8 StaticConstructors_168AB8 (was 00168ab8_StaticConstructors_168AB8.cpp) =====
// 0x168AB8 StaticConstructors_168AB8(): runs the static constructors of one source file: func_168608 (0x168608)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00168ab8 {
PS2X_DECOMP(0x168AB8, StaticConstructors_168AB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x168608u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00168ab8

// ===== 0x168AD8 StaticDestructors_168AD8 (was 00168ad8_StaticDestructors_168AD8.cpp) =====
// 0x168AD8 StaticDestructors_168AD8(): runs the static destructors of one source file: func_168608 (0x168608)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00168ad8 {
PS2X_DECOMP(0x168AD8, StaticDestructors_168AD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x168608u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00168ad8

// ===== 0x168B08 Construct_168B08 (was 00168b08_Construct_168B08.cpp) =====
// 0x168B08 Construct_168B08(obj, x): +0 = 1, vtable +4 = 0x694110, +8 = 0, +0xC = 1, +0x10 = x; then
// func_1FF260 (0x1FF260)(obj, 0x6F8878, 0, 0x8000); returns obj
#include "ps2x_decomp.h"
namespace fn_00168b08 {
PS2X_DECOMP(0x168B08, Construct_168B08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x10, arg(ctx, 1));
    g.st32(o + 8, 0);
    g.st32(o + 4, 0x694110u);
    g.st32(o + 0xC, 1);
    g.st32(o, 1);
    call(rdram, ctx, runtime, 0x1FF260u, {o, 0x6F8878u, 0, 0x8000});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00168b08

// ===== 0x168B60 Construct_168B60 (was 00168b60_Construct_168B60.cpp) =====
// 0x168B60 Construct_168B60(obj, x): vtable +4 = 0x694110, func_1FEC30 (0x1FEC30)(obj, 0x6F8878), then returns
// func_1FF188 (0x1FF188)(obj, x)
#include "ps2x_decomp.h"
namespace fn_00168b60 {
PS2X_DECOMP(0x168B60, Construct_168B60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), x = reg64(ctx, 5);
    g.st32(static_cast<uint32_t>(obj) + 4, 0x694110u);
    call(rdram, ctx, runtime, 0x1FEC30u, {static_cast<uint32_t>(obj), 0x6F8878u});
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, x);
    call(rdram, ctx, runtime, 0x1FF188u);
    retVoid(ctx);
}
} // namespace fn_00168b60

// ===== 0x168BB0 SendPartMessage_168BB0 (was 00168bb0_SendPartMessage_168BB0.cpp) =====
// 0x168BB0 SendPartMessage_168BB0(obj, msg): when obj has a part id +8 and is on (+0xC), the flag word 0x3386B8 is
// set, msg's first word is the one at 0x6F8878 and the sound entry obj->+0x10 has a positive count (int16 +6): the
// part GetPart40 (0x13C330)(id) is copied into a message on the stack {obj, its 12 bytes, ..., 2 at +0x1C} that goes
// to the entry's sound handle as {handle, &message} through func_1FF460 (0x1FF460) (unless the handle is the null
// one at 0x701A70 or empty). v0 on the early returns is what the game leaves there.
#include "ps2x_decomp.h"
namespace fn_00168bb0 {
PS2X_DECOMP(0x168BB0, SendPartMessage_168BB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t part = g.ld32(obj + 8);
    if (part == 0)
        return retVoid(ctx);
    if (g.ld32(obj + 0xC) == 0)
        return ret(ctx, 0x340000u);
    if (g.ld32(0x3386B8u) == 0)
        return ret(ctx, 0x700000u);
    if (g.ld32(msg) != g.ld32(0x6F8878u))
        return ret(ctx, 0x700000u);
    const uint32_t entry = g.ld32(obj + 0x10);
    if (static_cast<int16_t>(g.ld16(entry + 6)) <= 0)
        return ret(ctx, entry);
    const uint32_t found = call(rdram, ctx, runtime, 0x13C330u, {part});
    if (reg64(ctx, 2) == 0)
        return retVoid(ctx);
    const uint32_t message = frame.at(0), pair = frame.at(0x20);
    g.st32(message, obj);
    g.stu64(message + 4, g.ldu64(found));
    g.st32(message + 0xC, g.ld32(found + 8));
    g.st32(message + 0x1C, 2);
    const uint32_t handle = g.ld32(g.ld32(obj + 0x10));
    if (handle == g.ld32(0x701A70u))
        return ret(ctx, g.ld32(obj + 0x10));
    if (g.ld32(handle) == 0)
        return ret(ctx, pair);
    g.st32(pair, handle);
    g.st32(pair + 4, message);
    call(rdram, ctx, runtime, 0x1FF460u, {pair});
    retVoid(ctx);
}
} // namespace fn_00168bb0

// ===== 0x168C78 HandleMessage_168C78 (was 00168c78_HandleMessage_168C78.cpp) =====
// 0x168C78 HandleMessage_168C78(obj, msg): after the base DoNothing_13C2F0 (0x13C2F0), the message id *msg turns
// obj+0xF0 on (id obj+0xF8) or off (id obj+0x100), or stores the word behind msg+4 in obj+0xF4 (id in 0x6B46C8).
// The id of the object behind obj+0x44 copies the vector at msg+4 (+4..+0xF) to obj+0x58; when +0xF0 and +0xF4 are
// both on, it reads the ref at obj+0x50 (NotifyAndRelease (0x1FF460) on a live one), and when the answer word is
// above 0.2 it runs ModuleHookC (0x24EBE8)(sp+0x10, obj+0x58, 1, obj+0xB0); with all three answers inside
// (-0.5, 0.5) it fires the vtable entry at obj+0x34 (+0x40 offset, +0x44 function) with the ref obj+0x48, releases
// what that leaves, and logs VarArgsStub1691F0 (0x1691F0)(4, 0x6941B0, 0, *(obj+0x48) ? its +0x14 : 0). Returns the
// value left in v0
// (0x6B0000 / 0x700000 from a lui in a delay slot on two paths).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00168c78 {
PS2X_DECOMP(0x168C78, HandleMessage_168C78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0xF8))
    {
        g.st32(obj + 0xF0, 1);
        ret(ctx, 1);
        return;
    }
    if (id == g.ld32(obj + 0x100))
    {
        g.st32(obj + 0xF0, 0);
        ret(ctx, 0x6B0000u); // the lui left in v0
        return;
    }
    if (id == g.ld32(0x6B46C8u))
    {
        const uint32_t data = g.ld32(msg + 4);
        const uint32_t value = data != 0 ? g.ld32(data) : 0;
        g.st32(obj + 0xF4, value);
        ret(ctx, value);
        return;
    }
    const uint32_t target = g.ld32(obj + 0x44);
    if (target == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t targetId = g.ld32(target);
    const uint32_t data = g.ld32(msg + 4);
    if (id != targetId || data == 0)
    {
        ret(ctx, targetId);
        return;
    }
    g.stu64(obj + 0x58, g.ldu64(data + 4));
    g.st32(obj + 0x60, g.ld32(data + 0xC));
    if (g.ld32(obj + 0xF0) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(obj + 0xF4) == 0)
    {
        ret(ctx, 0x700000u); // the lui left in v0
        return;
    }

    // read the ref at obj+0x50 into a {ref, answer} pair on the stack
    const uint32_t pair = frame.at(0);
    const uint32_t ref = g.ld32(obj + 0x50);
    g.st32(pair, ref);
    g.st32(pair + 4, 0);
    if (ref != g.ld32(0x701A70u) && g.ld32(ref) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {pair, data});
    const uint32_t answer = g.ld32(pair + 4);
    // PS2RECOMP-QUIRK: c.lt.s goes through the recompiler's FPU helpers.
    if (answer == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = fbits(0x3E4CCCCDu); // 0.2
    if (!lt_s(ctx->f[0], g.ldf(pair + 4)))
    {
        ret(ctx, answer);
        return;
    }
    const uint32_t out = frame.at(0x10);
    const uint32_t hooked = call(rdram, ctx, runtime, 0x24EBE8u, {out, obj + 0x58, 1, obj + 0xB0});
    const auto inside = [&](float v) { return lt_s(v, 0.5f) && lt_s(-0.5f, v); };
    ctx->f[0] = g.ldf(out);
    if (!lt_s(ctx->f[0], 0.5f))
        return ret(ctx, hooked);
    const float x = ctx->f[0];
    ctx->f[0] = g.ldf(out + 4);
    if (!lt_s(-0.5f, x) || !lt_s(ctx->f[0], 0.5f))
        return ret(ctx, hooked);
    const float y = ctx->f[0];
    ctx->f[0] = g.ldf(out + 8);
    if (!lt_s(-0.5f, y) || !inside(ctx->f[0]))
        return ret(ctx, hooked);

    const uint32_t slot = frame.at(0x20);
    g.st32(slot + 4, 0);
    g.st32(slot, g.ld32(obj + 0x48));
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int16_t adjust = int16_t(g.ld16(vtable + 0x40));
    call(rdram, ctx, runtime, g.ld32(vtable + 0x44), {obj + uint32_t(int32_t(adjust)), slot});
    const uint32_t left = g.ld32(slot);
    if (left != g.ld32(0x701A70u) && g.ld32(left) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {slot});
    const uint32_t named = g.ld32(obj + 0x48);
    const uint32_t name = named != 0 ? g.ld32(named + 0x14) : 0;
    (static_cast<void>(call(rdram, ctx, runtime, 0x1691F0u, {4, 0x6941B0u, 0, name})), retVoid(ctx));
}
} // namespace fn_00168c78

// ===== 0x168EB0 ReadRecords_168EB0 (was 00168eb0_ReadRecords_168EB0.cpp) =====
// 0x168EB0 ReadRecords_168EB0(obj, src): func_13BF68 (0x13BF68)(obj, src), then two passes over src with the chunk
// reader (InitPair_1FC320 (0x1FC700)(&reader, src, tag)). Pass 1 (tag = the word 0x701A68) stops at the first type 1
// record: its 0x40-byte matrix goes to obj+0x70 (MatrixOptimize24B528 (0x24B528)(m, 0)) and a copy to obj+0xB0
// (CopyMatrixFast (0x24B9F0), then optimised too). Pass 2 (tag = the word 0x6BF61C; jump table 0x6941D0): types 0 / 1
// name the refs obj+0x50 / +0x48 (Call1FEB08Then1FE690 (0x1FF380)(ref, data, 0)); type 3 drops the ref obj+0x44
// (ReleaseRef from obj+0x38), picks 0x6BF738 / 0x6BF740 / 0x6BF748 by the data word 0 / 1 / 2 and subscribes obj+0x38
// to it (Call1FECD8IfNot701A70 (0x1FF260)(obj+0x38, ref, 0, 0x8000)); type 4 stores "data word set" in obj+0xF0;
// types 5 / 6 assign the refs obj+0xF8 / +0x100 (AssignRef1FECD8 (0x1FF3D0)(obj+0x38, ref, data, 0)). Each step
// moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor of pass 2
// (0 without records).
#include "ps2x_decomp.h"
namespace fn_00168eb0 {
PS2X_DECOMP(0x168EB0, ReadRecords_168EB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    call(rdram, ctx, runtime, 0x13BF68u);
    const auto next = [&](uint32_t reader) {
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        return g.ld32(reader);
    };
    const uint32_t subscriber = obj + 0x38;

    // pass 1: the matrix
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {reader, src, g.ld32(0x701A68u)});
    if (g.ld32(g.ld32(reader)) != 0)
    {
        uint32_t cursor;
        do
        {
            const uint32_t record = g.ld32(reader);
            if (g.ld32(record + 4) == 1)
            {
                const uint32_t matrix = obj + 0x70, copy = obj + 0xB0;
                // copied as the game does: two halves of four doublewords, each loaded before it is stored
                uint64_t half[4];
                for (uint32_t h = 0; h < 0x40; h += 0x20)
                {
                    for (uint32_t k = 0; k < 4; ++k)
                        half[k] = g.ldu64(record + 8 + h + 8 * k);
                    for (uint32_t k = 0; k < 4; ++k)
                        g.stu64(matrix + h + 8 * k, half[k]);
                }
                setReg64(ctx, 6, half[1]); // a2 / a3 / t0 still hold the last three copied doublewords
                setReg64(ctx, 7, half[2]);
                setReg64(ctx, 8, half[3]);
                call(rdram, ctx, runtime, 0x24B528u, {matrix, 0});
                call(rdram, ctx, runtime, 0x24B9F0u, {copy, matrix});
                call(rdram, ctx, runtime, 0x24B528u, {copy, 0});
                break;
            }
            cursor = next(reader);
        } while (g.ld32(cursor) != 0);
    }

    // pass 2: the refs and the flag
    const uint32_t reader2 = frame.at(0x10);
    call(rdram, ctx, runtime, 0x1FC700u, {reader2, src, g.ld32(0x6BF61Cu)});
    if (g.ld32(g.ld32(reader2)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader2);
        const uint32_t type = g.ld32(record + 4);
        const uint32_t data = record + 8;
        setReg(ctx, 2, 0x690000u);
        switch (type)
        {
        case 0:
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x50, data, 0});
            break;
        case 1:
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x48, data, 0});
            break;
        case 3:
        {
            if (g.ld32(obj + 0x44) != 0)
            {
                call(rdram, ctx, runtime, 0x1FEC30u, {subscriber, g.ld32(obj + 0x44)});
                g.st32(obj + 0x44, 0);
            }
            const uint32_t which = g.ld32(data);
            if (which == 0)
                g.st32(obj + 0x44, 0x6BF738u);
            else if (which == 1)
                g.st32(obj + 0x44, 0x6BF740u);
            else if (which == 2)
                g.st32(obj + 0x44, 0x6BF748u);
            const uint32_t ref = g.ld32(obj + 0x44);
            if (ref != 0)
                call(rdram, ctx, runtime, 0x1FF260u, {subscriber, ref, 0, 0x8000});
            break;
        }
        case 4:
            g.st32(obj + 0xF0, g.ld32(data) != 0 ? 1 : 0);
            break;
        case 5:
            call(rdram, ctx, runtime, 0x1FF3D0u, {subscriber, obj + 0xF8, data, 0});
            break;
        case 6:
            call(rdram, ctx, runtime, 0x1FF3D0u, {subscriber, obj + 0x100, data, 0});
            break;
        default: // 2 and above 6: nothing
            break;
        }
        cursor = next(reader2);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00168eb0

// ===== 0x169180 FileStatics_169180 (was 00169180_FileStatics_169180.cpp) =====
// 0x169180 FileStatics_169180(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the pool at 0x6BF618 is set up for the type 0x694260
// (func_1FE1A8 (0x1FE1A8)(pool, 0x694260, New169278_169228 (0x169228), 0x110)) and the word at 0x6BF61C =
// func_1FC9A8 (0x1FC9A8)(0x694260); else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00169180 {
PS2X_DECOMP(0x169180, FileStatics_169180, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF618u, 0x694260u, 0x169228u, 0x110});
            g.st32(0x6BF61Cu, call(rdram, ctx, runtime, 0x1FC9A8u, {0x694260u}));
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF618u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00169180

// ===== 0x1691F0 VarArgsStub1691F0 (was 001691f0_VarArgsStub1691F0.cpp) =====
// 0x1691F0 VarArgsStub1691F0(a, b, ...): an empty varargs function: stores a2-t3 and f12/f14/f16/f18 to its frame as
// gcc does, and returns.
#include "ps2x_decomp.h"
namespace fn_001691f0 {
PS2X_DECOMP(0x1691F0, VarArgsStub1691F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp = reg(ctx, 29) - 0x70;
    for (int r = 6; r <= 11; ++r)
        g.st64(sp + 0x40 + (r - 6) * 8, reg64(ctx, r));
    for (int i = 0; i < 4; ++i)
        g.stf(sp + 0x30 + i * 4, ctx->f[12 + 2 * i]);
    setReg(ctx, 29, sp + 0x70);
    retVoid(ctx);
}
} // namespace fn_001691f0

// ===== 0x169228 New169278_169228 (was 00169228_New169278_169228.cpp) =====
// 0x169228 New169278_169228(owner): allocates 0x110 bytes (func_2023C0 (0x2023C0)(0x110, 2)),
// constructs it with func_169278 (0x169278)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00169228 {
PS2X_DECOMP(0x169228, New169278_169228, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x110, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x169278u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00169228

// ===== 0x169270 DoNothing_169270 (was 00169270_DoNothing_169270.cpp) =====
// 0x169270 DoNothing_169270(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00169270 {
PS2X_DECOMP(0x169270, DoNothing_169270, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00169270

// ===== 0x169278 Construct_169278 (was 00169278_Construct_169278.cpp) =====
// 0x169278 Construct_169278(obj): base constructor func_13C168 (0x13C168)(obj), +0x44 = 0, vtables +0x3C = 0x6941F0
// and +0x34 = 0x694210, the refs +0x48, +0x50, +0xF8, +0x100 cleared (ClearRef (0x1FEF98)), +0xF4 = 1; func_1FE690
// (0x1FE690)(0x6B46C8, 0x694190, 0x6941A8) and joins that list (func_1FF260 (0x1FF260)(obj + 0x38, 0x6B46C8, 0,
// 0x8000)); returns obj
#include "ps2x_decomp.h"
namespace fn_00169278 {
PS2X_DECOMP(0x169278, Construct_169278, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x3C, 0x6941F0u);
    g.st32(obj + 0x34, 0x694210u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x48});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x50});
    g.st32(obj + 0xF4, 1);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xF8});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x100});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B46C8u, 0x694190u, 0x6941A8u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6B46C8u, 0, 0x8000});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_00169278

// ===== 0x169320 Destruct_169320 (was 00169320_Destruct_169320.cpp) =====
// 0x169320 Destruct_169320(obj, flags): vtables 0x6941F0 (+0x3C) / 0x694210 (+0x34); unregisters from the list at
// +0x38 (ReleaseRef 0x1FEC30) the object +0x44 (when set), the sound ref 0x6B46C8, 0x6F8880, +0xF8 and +0x100,
// clearing 0x6B46C8, +0x48, +0x50, +0xF8, +0x100 (func_1FEB08 0x1FEB08); deletes the refs (DeletingDtor_1FEFB0
// 0x1FEFB0 with 2) and ends with Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_00169320 {
PS2X_DECOMP(0x169320, Destruct_169320, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x80);
    const uint32_t list = obj + 0x38;
    setReg(ctx, 2, 0x6941F0u);
    setReg(ctx, 3, 0x694210u);
    g.st32(obj + 0x3C, 0x6941F0u);
    const uint32_t owner = g.ld32(obj + 0x44);
    g.st32(obj + 0x34, 0x694210u);
    setReg(ctx, 4, owner);
    if (owner != 0)
        call(rdram, ctx, runtime, 0x1FEC30u, {list, owner});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6B46C8u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6B46C8u});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x48});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x50});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0xF8});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xF8});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0x100});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x100});
    for (uint32_t off : {0x100u, 0xF8u, 0x50u, 0x48u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_00169320

// ===== 0x169458 StaticConstructors_169458 (was 00169458_StaticConstructors_169458.cpp) =====
// 0x169458 StaticConstructors_169458(): runs the static constructors of one source file: func_169180 (0x169180)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00169458 {
PS2X_DECOMP(0x169458, StaticConstructors_169458, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x169180u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00169458

// ===== 0x169478 StaticDestructors_169478 (was 00169478_StaticDestructors_169478.cpp) =====
// 0x169478 StaticDestructors_169478(): runs the static destructors of one source file: func_169180 (0x169180)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00169478 {
PS2X_DECOMP(0x169478, StaticDestructors_169478, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x169180u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00169478

// ===== 0x169498 HandleMessage_169498 (was 00169498_HandleMessage_169498.cpp) =====
// 0x169498 HandleMessage_169498(obj, msg): DoNothing_13C2F0 (0x13C2F0)(obj, msg), then by the message id: obj+0xEC's
// sets obj+0xE0, obj+0xF4's clears it, 0x6B46C8's keeps the data's first word (0 without data) in obj+0xE8; for
// 0x6F8880's, while +0xE0 and +0xE8 are set, it releases the ref obj+0x4C (NotifyAndRelease (0x1FF460)({ref, 0}))
// and, when the box's second word reads as more than 0.2 the first time (+0xE4), calls obj's handler (vtable +0x34:
// +0x44 at this + the half +0x40) with {obj+0x44's ref, 0}, releases that box's ref when live and logs 0x694300
// (VarArgsStub1691F0 (0x1691F0)(4, fmt, 0, ref ? ref+0x14 : 0)); +0xE4 tracks "already done".
// PS2RECOMP-QUIRK: float compares follow host IEEE rules (NaN, Inf, denormals), as PS2Recomp's c.cond.s does; the
// real EE FPU has no NaN/Inf/denormals, so odd inputs can compare differently (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00169498 {
PS2X_DECOMP(0x169498, HandleMessage_169498, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    constexpr uint32_t kEmptyRef = 0x701A70u;
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0xEC))
    {
        g.st32(obj + 0xE0, 1);
        return ret(ctx, 1u);
    }
    const uint32_t offId = g.ld32(obj + 0xF4);
    if (id == offId)
    {
        g.st32(obj + 0xE0, 0);
        return ret(ctx, 0x6B0000u);
    }
    if (id == g.ld32(0x6B46C8u))
    {
        const uint32_t data = g.ld32(msg + 4);
        const uint32_t value = data != 0 ? g.ld32(data) : 0;
        g.st32(obj + 0xE8, value);
        return ret(ctx, value);
    }
    if (id != g.ld32(0x6F8880u))
        return ret(ctx, 0x700000u);
    if (g.ld32(obj + 0xE0) == 0 || g.ld32(obj + 0xE8) == 0)
    {
        g.st32(obj + 0xE4, 1);
        return ret(ctx, 1u);
    }
    const uint32_t box = frame.at(0);
    const uint32_t ref = g.ld32(obj + 0x4C);
    g.st32(box, ref);
    g.st32(box + 4, 0);
    uint32_t last = 0x700000u;
    if (ref != g.ld32(kEmptyRef))
    {
        last = g.ld32(ref);
        if (last != 0)
            last = call(rdram, ctx, runtime, 0x1FF460u, {box});
    }
    ctx->f[1] = g.ldf(box + 4);
    ctx->f[0] = fbits(0x3E4CCCCDu);
    if (!setCC(ctx, lt_s(ctx->f[0], ctx->f[1])))
    {
        g.st32(obj + 0xE4, 0);
        return ret(ctx, last);
    }
    const uint32_t done = g.ld32(obj + 0xE4);
    if (done != 0)
        return ret(ctx, done);
    const uint32_t handled = frame.at(0x10);
    const uint32_t handledRef = g.ld32(obj + 0x44);
    g.st32(obj + 0xE4, 1);
    g.st32(handled, handledRef);
    g.st32(handled + 4, 0);
    const uint32_t vtable = g.ld32(obj + 0x34);
    const uint32_t self = obj + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0x40))));
    call(rdram, ctx, runtime, g.ld32(vtable + 0x44), {self, handled});
    const uint32_t back = g.ld32(handled);
    if (back != g.ld32(kEmptyRef) && g.ld32(back) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {handled});
    const uint32_t named = g.ld32(obj + 0x44);
    call(rdram, ctx, runtime, 0x1691F0u, {4, 0x694300u, 0, named != 0 ? g.ld32(named + 0x14) : 0});
    retVoid(ctx);
}
} // namespace fn_00169498

// ===== 0x169628 ReadRecords_169628 (was 00169628_ReadRecords_169628.cpp) =====
// 0x169628 ReadRecords_169628(obj, src): func_13BF68 (0x13BF68)(obj, src), then two passes over src with the chunk
// reader (InitPair_1FC320 (0x1FC700)(&reader, src, tag)). Pass 1 (tag = the word 0x701A68) stops at the first type 1
// record: its 0x40-byte matrix goes to obj+0x60 (MatrixOptimize24B528 (0x24B528)(m, 0)) and a copy to obj+0xA0
// (CopyMatrixFast (0x24B9F0), then optimised too). Pass 2 (tag = the word 0x6BF624; jump table 0x694320): types 0 / 1
// name the refs obj+0x4C / +0x44 (Call1FEB08Then1FE690 (0x1FF380)(ref, data, 0)), type 2 stores "data word set" in
// obj+0xE0, types 3 / 4 assign the refs obj+0xEC / +0xF4 (AssignRef1FECD8 (0x1FF3D0)(obj+0x38, ref, data, 0)). Each
// step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor of pass 2
// (0 without records).
#include "ps2x_decomp.h"
namespace fn_00169628 {
PS2X_DECOMP(0x169628, ReadRecords_169628, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    call(rdram, ctx, runtime, 0x13BF68u);
    const auto next = [&](uint32_t reader) {
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        return g.ld32(reader);
    };

    // pass 1: the matrix
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {reader, src, g.ld32(0x701A68u)});
    if (g.ld32(g.ld32(reader)) != 0)
    {
        uint32_t cursor;
        do
        {
            const uint32_t record = g.ld32(reader);
            if (g.ld32(record + 4) == 1)
            {
                const uint32_t matrix = obj + 0x60, copy = obj + 0xA0;
                // copied as the game does: two halves of four doublewords, each loaded before it is stored
                uint64_t half[4];
                for (uint32_t h = 0; h < 0x40; h += 0x20)
                {
                    for (uint32_t k = 0; k < 4; ++k)
                        half[k] = g.ldu64(record + 8 + h + 8 * k);
                    for (uint32_t k = 0; k < 4; ++k)
                        g.stu64(matrix + h + 8 * k, half[k]);
                }
                setReg64(ctx, 6, half[1]); // a2 / a3 / t0 still hold the last three copied doublewords
                setReg64(ctx, 7, half[2]);
                setReg64(ctx, 8, half[3]);
                call(rdram, ctx, runtime, 0x24B528u, {matrix, 0});
                call(rdram, ctx, runtime, 0x24B9F0u, {copy, matrix});
                call(rdram, ctx, runtime, 0x24B528u, {copy, 0});
                break;
            }
            cursor = next(reader);
        } while (g.ld32(cursor) != 0);
    }

    // pass 2: the refs and the flag
    const uint32_t reader2 = frame.at(0x10);
    call(rdram, ctx, runtime, 0x1FC700u, {reader2, src, g.ld32(0x6BF624u)});
    if (g.ld32(g.ld32(reader2)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader2);
        const uint32_t type = g.ld32(record + 4);
        const uint32_t data = record + 8;
        setReg(ctx, 2, 0x690000u);
        switch (type)
        {
        case 0:
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x4C, data, 0});
            break;
        case 1:
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x44, data, 0});
            break;
        case 2:
            g.st32(obj + 0xE0, g.ld32(data) != 0 ? 1 : 0);
            break;
        case 3:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xEC, data, 0});
            break;
        case 4:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xF4, data, 0});
            break;
        default:
            break;
        }
        cursor = next(reader2);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00169628

// ===== 0x169878 FileStatics_169878 (was 00169878_FileStatics_169878.cpp) =====
// 0x169878 FileStatics_169878(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the pool at 0x6BF620 is set up for the type 0x6943A8
// (func_1FE1A8 (0x1FE1A8)(pool, 0x6943A8, func_1698F0 (0x1698F0), 0x100)) and the word at 0x6BF624 =
// func_1FC9A8 (0x1FC9A8)(0x6943A8); else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00169878 {
PS2X_DECOMP(0x169878, FileStatics_169878, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF620u, 0x6943A8u, 0x1698F0u, 0x100});
            g.st32(0x6BF624u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6943A8u}));
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF620u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00169878

// ===== 0x1698F0 Create_1698F0 (was 001698f0_Create_1698F0.cpp) =====
// 0x1698F0 Create_1698F0(arg): factory: allocates 0x100 bytes (0x2023C0(0x100, 2)), builds the object in them
// (Construct_169940(obj, arg)) and returns its interface at obj+0x4, or 0 when there was no memory.
#include "ps2x_decomp.h"
namespace fn_001698f0 {
PS2X_DECOMP(0x1698F0, Create_1698F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t argReg = reg64(ctx, 4);
    setReg(ctx, 5, 2u);
    setReg64(ctx, 16, argReg);
    setReg(ctx, 4, 0x100u);
    call(rdram, ctx, runtime, 0x2023C0u, {}); // allocate 0x100 bytes from pool 2
    setReg64(ctx, 5, argReg);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x169940u, {}); // Construct_169940(obj, arg)
    const uint64_t obj = reg64(ctx, 2);
    const uint64_t face = obj == 0 ? 0u : sext(static_cast<uint32_t>(obj) + 0x4u);
    setReg64(ctx, 3, face);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    setReg64(ctx, 2, face);
    retVoid(ctx);
}
} // namespace fn_001698f0

// ===== 0x169938 DoNothing_169938 (was 00169938_DoNothing_169938.cpp) =====
// 0x169938 DoNothing_169938(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00169938 {
PS2X_DECOMP(0x169938, DoNothing_169938, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00169938

// ===== 0x169940 Construct_169940 (was 00169940_Construct_169940.cpp) =====
// 0x169940 Construct_169940(obj): the base Construct_13C168 (0x13C168)(obj), the vtables 0x694338 (+0x3C) and 0x694358
// (+0x34), the refs +0x44, +0x4C, +0xEC and +0xF4 cleared (ClearRef (0x1FEF98)) with +0xE8 = 1; obj's list +0x38 joins
// 0x6F8880 and the list 0x6B46C8 (set up first by func_1FE690 (0x1FE690)(0x6B46C8, 0x6942E0, 0x6942F8)) through
// Call1FECD8IfNot701A70 (0x1FF260)(obj + 0x38, list, 0, 0x8000); +0xE4 = 1. Returns obj.
#include "ps2x_decomp.h"
namespace fn_00169940 {
PS2X_DECOMP(0x169940, Construct_169940, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x694338u);
    g.st32(obj + 0x34, 0x694358u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x4C});
    g.st32(obj + 0xE8, 1);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xEC});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xF4});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B46C8u, 0x6942E0u, 0x6942F8u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6B46C8u, 0, 0x8000});
    g.st32(obj + 0xE4, 1);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_00169940

// ===== 0x169A18 Destruct_169A18 (was 00169a18_Destruct_169A18.cpp) =====
// 0x169A18 Destruct_169A18(obj, flags): vtables 0x694338 (+0x3C) / 0x694358 (+0x34); unregisters 0x6F8880, the sound
// ref 0x6B46C8, 0x6F8880 again, +0xEC and +0xF4 from the list +0x38 (ReleaseRef 0x1FEC30), clearing 0x6B46C8, +0x44,
// +0x4C, +0xEC, +0xF4 (func_1FEB08 0x1FEB08); deletes the refs (DeletingDtor_1FEFB0 0x1FEFB0 with 2) and ends with
// Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_00169a18 {
PS2X_DECOMP(0x169A18, Destruct_169A18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0xA0);
    const uint32_t list = obj + 0x38;
    setReg(ctx, 2, 0x694338u);
    setReg(ctx, 3, 0x694358u);
    g.st32(obj + 0x3C, 0x694338u);
    g.st32(obj + 0x34, 0x694358u);
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6B46C8u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6B46C8u});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x4C});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8880u});
    for (uint32_t off : {0xECu, 0xF4u})
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + off});
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + off});
    }
    for (uint32_t off : {0xF4u, 0xECu, 0x4Cu, 0x44u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_00169a18

// ===== 0x169B58 StaticConstructors_169B58 (was 00169b58_StaticConstructors_169B58.cpp) =====
// 0x169B58 StaticConstructors_169B58(): runs the static constructors of one source file: func_169878 (0x169878)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00169b58 {
PS2X_DECOMP(0x169B58, StaticConstructors_169B58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x169878u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00169b58

// ===== 0x169B78 StaticDestructors_169B78 (was 00169b78_StaticDestructors_169B78.cpp) =====
// 0x169B78 StaticDestructors_169B78(): runs the static destructors of one source file: func_169878 (0x169878)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00169b78 {
PS2X_DECOMP(0x169B78, StaticDestructors_169B78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x169878u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00169b78
