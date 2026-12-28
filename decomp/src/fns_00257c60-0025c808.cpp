// Hand-written game functions 0x257C60 to 0x25C808 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x257C60 NewMaterial257C60
//   0x257D20 RpMaterialDestroy
//   0x257DA8 RpMaterialSetTexture
//   0x257E00 RpMaterialRegisterPlugin
//   0x257E48 PrintTo5C1240
//   0x257E88 RpMaterialSetStreamRightsCallBack
//   0x257EB0 RpMaterialGetPluginOffset
//   0x257ED8 StreamReadCamera257ED8
//   0x2580C8 MaterialListDeinitialize
//   0x258158 Clear12_RetObj
//   0x258170 AllocPointerArray
//   0x2581A0 GetArrayEntry
//   0x2581B8 EnsureWordArray2581B8
//   0x258280 ArrayAppend258280
//   0x258380 FindLastIndexOf
//   0x2583C0 MaterialListStreamRead2583C0
//   0x258660 CloseFreeList12
//   0x258688 OpenFreeList12
//   0x2586C0 RwFreeCall
//   0x2586E8 MallocWithHint30502
//   0x258710 ReleaseRef6B41AC
//   0x258758 OpenDefaultStates258758
//   0x258838 NewMeshArray258838
//   0x258930 FreeList12Destroy
//   0x258990 FreeIfAnyHeaderWord
//   0x2589E0 AppendTriangleEntry2589E0
//   0x258BC0 ForAllTwelveByteEntries
//   0x258C50 IsPlainRaster
//   0x258CA8 StreamWriteStringTable258CA8
//   0x258E30 ReadIndexedSets
//   0x259018 RasterHeaderSize
//   0x259070 CompareDrawItems
//   0x2591C8 ReorderTriangles
//   0x259470 FindOrAddLink259470
//   0x259570 DestroyFreeLists259570
//   0x259660 BuildTriangleLinks259660
//   0x2597F8 FindEdge3
//   0x2598A0 MarkTriangleUsed2598A0
//   0x259A38 GrowTriangleStrip
//   0x259DC8 StripifyTriangles
//   0x25A8E0 TriStripJoin25A8E0
//   0x25AD00 BuildTriStripMesh
//   0x25B370 BuildTriStripMeshOnce
//   0x25B3B0 GetWorldPluginSizes
//   0x25B3D8 BuildSortedMesh
//   0x25B698 StreamWorldObject
//   0x25B738 IncCount3FDC
//   0x25B758 DecCount3FDC
//   0x25B778 CallCurrentWorldHandler68
//   0x25B7A8 RegisterPlugin5C1280
//   0x25B7F0 SetEntry5C1280
//   0x25B828 SetEntry5C1280Field18
//   0x25B850 SetEntry5C1280Field1C
//   0x25B880 MatchObjectCallback
//   0x25B8A0 SyncObjectsToFrame
//   0x25B950 Call25B8A0If25B778
//   0x25B988 BuildTriangleMeshes25B988
//   0x25BC40 DestroySectorTree25BC40
//   0x25BD50 DestroyWorldNode
//   0x25BF58 ReleaseCurrentSlot6B3FE0
//   0x25BFD8 CreateSlot6B3FE0
//   0x25C078 DestroySectorIfUsed
//   0x25C0F0 ForAllClumpsInCurrentWorld
//   0x25C170 ForAllListItemsUntil
//   0x25C1F8 WalkChannelTree
//   0x25C348 AddTieEntry
//   0x25C408 RemoveListEntryForKey
//   0x25C498 ReleaseSectorData78
//   0x25C540 ForAllSectorsLoad25C540
//   0x25C620 FindObjectContaining25C620
//   0x25C6F0 ForCurrentCamera25B950
//   0x25C730 RpWorldDestroy
//   0x25C7E0 SetHandler68
//   0x25C800 GetField68_25C800
//   0x25C808 WorldCreate25C808

// ===== 0x257C60 NewMaterial257C60 (was 00257c60_NewMaterial257C60.cpp) =====
// 0x257C60 NewMaterial257C60(): allocates a material from the free list in the engine-globals word at the offset in
// 0x6B3FC8 (RwFreeList alloc hook, hint 0x30007): refcount halfword +0x18 = 1, colour +4 = {255, 255, 255, 255},
// texture +0 and pipeline +8 = 0, surface properties +0xC..+0x17 copied from the 12 bytes at 0x5C1258 (unaligned
// moves as in the game), then 0x24E560(0x5C1240, material). Returns it, or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00257c60 {
PS2X_DECOMP(0x257C60, NewMaterial257C60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint32_t slot = g.ld32(0x6B3FC8u) + rw_engine::kGlobals;
    setReg(ctx, 3, slot);
    const uint32_t fn = g.ld32(rw_engine::kFreeListAlloc);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {g.ld32(slot), 0x30007});
    const uint64_t matv = reg64(ctx, 2);
    const uint32_t mat = static_cast<uint32_t>(matv);
    setReg(ctx, 3, 1);
    if (matv == 0)
        return ret(ctx, 0);
    g.st16(mat + 0x18, 1);
    const uint32_t colour = stackFrame.at(0);
    for (uint32_t i = 0; i < 4; ++i)
        g.st8(colour + i, 0xFF);
    for (uint32_t i = 0; i < 4; ++i)
        g.st8(mat + 4 + i, g.ld8(colour + i));
    g.st32(mat, 0);
    g.st32(mat + 8, 0);
    uint64_t props = 0;
    for (uint32_t i = 0; i < 8; ++i)
        props |= static_cast<uint64_t>(g.ld8(0x5C1258u + i)) << (i * 8);
    const uint32_t last = g.ld32(0x5C1260u);
    for (uint32_t i = 0; i < 8; ++i)
        g.st8(mat + 0xC + i, static_cast<uint8_t>(props >> (i * 8)));
    g.st32(mat + 0x14, last);
    setReg(ctx, 8, 0x5C1258u);
    call(rdram, ctx, runtime, 0x24E560u, {0x5C1240u, mat});
    setReg64(ctx, 2, matv);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00257c60

// ===== 0x257D20 RpMaterialDestroy (was 00257d20_RpMaterialDestroy.cpp) =====
// 0x257D20 RpMaterialDestroy(material) (RenderWare): drops one reference (refCount, halfword +0x18). The last one
// tears down its plugin data (0x24E5F8 RwPluginRegistryDeInitObject on the material registry 0x5C1240), clears its
// texture (0x257DA8 RpMaterialSetTexture(material, NULL)) and gives it back to the material free list
// (RwEngineInstance + the offset in 0x6B3FC8) through memoryFuncs freeListFree. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00257d20 {
PS2X_DECOMP(0x257D20, RpMaterialDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kMaterialRegistry = 0x5C1240u, kFreeListOffset = 0x6B3FC8u;
    const uint64_t material = reg64(ctx, 4);
    const uint32_t m = static_cast<uint32_t>(material);
    const uint16_t refCount = g.ld16(m + 0x18u);
    if (static_cast<int16_t>(refCount) != 1)
    {
        g.st16(m + 0x18u, static_cast<uint16_t>(refCount - 1u));
        setReg(ctx, 3, 1);
        return ret(ctx, 1);
    }
    setReg64(ctx, 5, material);
    call(rdram, ctx, runtime, 0x24E5F8u, {kMaterialRegistry});
    setReg64(ctx, 4, material);
    setReg64(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x257DA8u);
    const uint32_t freeListSlot = g.ld32(kFreeListOffset) + rw_engine::kGlobals;
    setReg64(ctx, 5, material);
    setReg(ctx, 6, freeListSlot);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {g.ld32(freeListSlot)});
    return ret(ctx, 1);
}
} // namespace fn_00257d20

// ===== 0x257DA8 RpMaterialSetTexture (was 00257da8_RpMaterialSetTexture.cpp) =====
// 0x257DA8 RpMaterialSetTexture(material, texture) (RenderWare): takes a reference on the new texture (refCount at
// +0x54, when texture is not NULL), drops the old one (0x22ADD0 RwTextureDestroy(material->texture), when there is
// one), then material->texture (+0) = texture. Returns material (whole register).
#include "ps2x_decomp.h"
namespace fn_00257da8 {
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
} // namespace fn_00257da8

// ===== 0x257E00 RpMaterialRegisterPlugin (was 00257e00_RpMaterialRegisterPlugin.cpp) =====
// 0x257E00 RpMaterialRegisterPlugin(size, pluginID, constructCB, destructCB, copyCB) (RenderWare): adds a plugin to the
// material plugin registry (0x5C1240) with 0x24E278 _rwPluginRegistryAddPlugin(registry, size, pluginID,
// constructCB, destructCB, copyCB). Returns the plugin's offset in the material (or -1).
#include "ps2x_decomp.h"
namespace fn_00257e00 {
PS2X_DECOMP(0x257E00, RpMaterialRegisterPlugin, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    // the five arguments move up one register to make room for the registry
    const uint64_t size = reg64(ctx, 4), pluginId = reg64(ctx, 5), construct = reg64(ctx, 6), destruct = reg64(ctx, 7),
                   copy = reg64(ctx, 8);
    setReg64(ctx, 4, 0x5C1240u);
    setReg64(ctx, 5, size);
    setReg64(ctx, 6, pluginId);
    setReg64(ctx, 7, construct);
    setReg64(ctx, 8, destruct);
    setReg64(ctx, 9, copy);
    call(rdram, ctx, runtime, 0x24E278u);
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_00257e00

// ===== 0x257E48 PrintTo5C1240 (was 00257e48_PrintTo5C1240.cpp) =====
// 0x257E48 PrintTo5C1240(a, b, c, d): 0x24DB70(0x5C1240, a, b, c) (a / b / c moved up one register; d stays in t0).
#include "ps2x_decomp.h"
namespace fn_00257e48 {
PS2X_DECOMP(0x257E48, PrintTo5C1240, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5), c = reg64(ctx, 6), d = reg64(ctx, 7);
    setReg64(ctx, 3, b);
    setReg64(ctx, 9, c);
    setReg64(ctx, 8, d);
    setReg(ctx, 2, 0x5C0000u);
    setReg64(ctx, 5, a);
    setReg64(ctx, 6, b);
    setReg64(ctx, 7, c);
    setReg(ctx, 4, 0x5C1240u);
    call(rdram, ctx, runtime, 0x24DB70u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00257e48

// ===== 0x257E88 RpMaterialSetStreamRightsCallBack (was 00257e88_RpMaterialSetStreamRightsCallBack.cpp) =====
// 0x257E88 RpMaterialSetStreamRightsCallBack(id, value): 0x24DBE8 _rwPluginRegistryAddPlgnStrmRightsCB(0x5C1240, id,
// value). (RenderWare: the material plugin registry is at 0x5C1240.)
#include "ps2x_decomp.h"
namespace fn_00257e88 {
PS2X_DECOMP(0x257E88, RpMaterialSetStreamRightsCallBack, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x24DBE8u, {0x5C1240u, arg(ctx, 0), arg(ctx, 1)});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_00257e88

// ===== 0x257EB0 RpMaterialGetPluginOffset (was 00257eb0_RpMaterialGetPluginOffset.cpp) =====
// 0x257EB0 RpMaterialGetPluginOffset(id): 0x24E248 _rwPluginRegistryGetPluginOffset(0x5C1240, id). (RenderWare: the
// material plugin registry is at 0x5C1240.)
#include "ps2x_decomp.h"
namespace fn_00257eb0 {
PS2X_DECOMP(0x257EB0, RpMaterialGetPluginOffset, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x24E248u, {0x5C1240u, arg(ctx, 0)});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_00257eb0

// ===== 0x257ED8 StreamReadCamera257ED8 (was 00257ed8_StreamReadCamera257ED8.cpp) =====
// 0x257ED8 StreamReadCamera257ED8(stream): finds chunk 1 (0x249C28) and, for versions 0x35000 ... 0x37002, reads
// its 0x1C-byte body (zeroed first, 0x3124F4 / 0x24D518). 0x257C60() makes the object; it gets body+4 at +4, the
// 8 bytes at body+0x10 at +0xC (any alignment), body+0x18 at +0x14 and 0 at +0. When body+0xC is not 0 a chunk 6
// (frame) must follow with a good version: +0 = 0x2233D0(stream). Then the plugin data is read with the registry
// at 0x5C1240 (0x24DC20, the words at 0x6B3FD0 / 0x6B3FD4 zeroed first) and, when the word at gp-0x70A0 is set,
// 0x24DDB0(0x5C1240, that word, object, the word at gp-0x709C) runs. Returns the object, or 0 (the object freed
// with 0x257D20 when made); a bad version reports error 0x80000004.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00257ed8 {
PS2X_DECOMP(0x257ED8, StreamReadCamera257ED8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0);
    const uint32_t body = frame.at(0), length = frame.at(0x40), version = frame.at(0x44);
    const uint32_t gp = reg(ctx, 28);

    auto badVersion = [&](uint32_t error)
    {
        g.st32(error, 2);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000004u}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    };

    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 1u, length, version}) == 0)
        return ret(ctx, 0);
    if (g.ld32(version) - 0x35000u >= 0x2003u)
    {
        setReg64(ctx, 5, 0);
        return badVersion(frame.at(0x20));
    }
    call(rdram, ctx, runtime, 0x3124F4u, {body, 0u, 0x1Cu});
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, body, g.ld32(length)}) != g.ld32(length))
        return ret(ctx, 0);
    // the game bounces body+4 through body+0x20 and back
    g.stu32(body + 0x20u, g.ldu32(body + 4u));
    g.stu32(body + 4u, g.ldu32(body + 0x20u));
    setReg(ctx, 2, g.ldu32(body + 4u));
    setReg(ctx, 3, g.ld32(length));
    const uint32_t object = call(rdram, ctx, runtime, 0x257C60u);
    if (object == 0)
        return ret(ctx, 0);
    g.stu32(object + 4u, g.ldu32(body + 4u));
    const uint64_t eight = g.ldu64(body + 0x10u);
    const uint32_t last = g.ld32(body + 0x18u);
    g.stu64(object + 0xCu, eight);
    g.st32(object + 0x14u, last);
    g.st32(object, 0);
    setReg(ctx, 7, version);
    if (g.ld32(body + 0xCu) != 0)
    {
        if (call(rdram, ctx, runtime, 0x249C28u, {stream, 6u, 0u, version}) == 0)
        {
            call(rdram, ctx, runtime, 0x257D20u, {object});
            return ret(ctx, 0);
        }
        if (g.ld32(version) - 0x35000u >= 0x2003u)
        {
            call(rdram, ctx, runtime, 0x257D20u, {object});
            return badVersion(frame.at(0x30));
        }
        g.st32(object, call(rdram, ctx, runtime, 0x2233D0u, {stream}));
    }
    const uint32_t registry = 0x5C1240u;
    g.st32(0x6B3FD0u, 0);
    g.st32(0x6B3FD4u, 0);
    if (call(rdram, ctx, runtime, 0x24DC20u, {registry, stream, object}) == 0)
    {
        call(rdram, ctx, runtime, 0x257D20u, {object});
        return ret(ctx, 0);
    }
    const uint32_t extra = g.ld32(gp - 0x70A0u);
    const uint32_t extraArg = g.ld32(gp - 0x709Cu);
    setReg(ctx, 5, extra);
    setReg(ctx, 7, extraArg);
    if (extra != 0)
        call(rdram, ctx, runtime, 0x24DDB0u, {registry, extra, object, extraArg});
    return ret(ctx, object);
}
} // namespace fn_00257ed8

// ===== 0x2580C8 MaterialListDeinitialize (was 002580c8_MaterialListDeinitialize.cpp) =====
// 0x2580C8 MaterialListDeinitialize(matList) (RenderWare, _rpMaterialListDeinitialize): if the list has a
// materials array (+0), destroys each of its count (+4) materials (0x257D20 RpMaterialDestroy), clearing each slot,
// frees the array (memoryFuncs rwfree) and clears materials. Count and space (+8) are zeroed either way. Returns matList.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002580c8 {
PS2X_DECOMP(0x2580C8, MaterialListDeinitialize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t matList = reg64(ctx, 4);
    const uint32_t list = static_cast<uint32_t>(matList);
    const uint32_t materials = g.ld32(list);
    if (materials != 0)
    {
        int32_t count = static_cast<int32_t>(g.ld32(list + 4u));
        setReg(ctx, 2, count);
        for (uint32_t slot = materials; count > 0; slot += 4u, --count)
        {
            call(rdram, ctx, runtime, 0x257D20u, {g.ld32(slot)});
            g.st32(slot, 0);
        }
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {materials});
        g.st32(list, 0);
    }
    g.st32(list + 4u, 0);
    g.st32(list + 8u, 0);
    setReg64(ctx, 2, matList);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002580c8

// ===== 0x258158 Clear12_RetObj (was 00258158_Clear12_RetObj.cpp) =====
// 0x258158 Clear12_RetObj(obj): zeroes 3 words (+8, +0, +4); returns obj.
#include "ps2x_decomp.h"
namespace fn_00258158 {
PS2X_DECOMP(0x258158, Clear12_RetObj, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 8, 0);
    g.st32(obj, 0);
    g.st32(obj + 4, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00258158

// ===== 0x258170 AllocPointerArray (was 00258170_AllocPointerArray.cpp) =====
// 0x258170 AllocPointerArray(count): count * 4 bytes from RenderWare's malloc (memoryFuncs.rwmalloc) with memory
// hint 0x1030008. Returns the block.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00258170 {
PS2X_DECOMP(0x258170, AllocPointerArray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10);
    const uint32_t rwMalloc = g.ld32(rw_engine::kMalloc);
    setReg(ctx, 2, rwMalloc);
    call(rdram, ctx, runtime, rwMalloc, {arg(ctx, 0) << 2, 0x1030008u});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00258170

// ===== 0x2581A0 GetArrayEntry (was 002581a0_GetArrayEntry.cpp) =====
// 0x2581A0 GetArrayEntry(obj, value): the index-th word of the array *obj points to.
#include "ps2x_decomp.h"
namespace fn_002581a0 {
PS2X_DECOMP(0x2581A0, GetArrayEntry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    ret(ctx, g.ld32(g.ld32(obj) + (value << 2)));
}
} // namespace fn_002581a0

// ===== 0x2581B8 EnsureWordArray2581B8 (was 002581b8_EnsureWordArray2581B8.cpp) =====
// 0x2581B8 EnsureWordArray(array, count): array = {words (+0), ?, capacity (+8)}. If capacity < count, grows the
// word buffer to count*4 bytes (RwRealloc when there is one, else RwMalloc; hint 0x1030008) and stores count as
// the new capacity. Out of memory: reports error {2, 0x24A120(0x80000013, bytes)} via 0x24A068 and returns NULL.
// Returns array otherwise.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002581b8 {
PS2X_DECOMP(0x2581B8, EnsureWordArray2581B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t array = arg(ctx, 0);
    const int64_t count = static_cast<int64_t>(reg64(ctx, 5));
    const int64_t capacity = static_cast<int32_t>(g.ld32(array + 8u));
    if (!(capacity < count))
        return ret(ctx, array);
    const uint32_t bytes = static_cast<uint32_t>(count) << 2;
    const uint32_t words = g.ld32(array);
    uint32_t grown;
    if (words != 0)
        grown = call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0x110u), {words, bytes, 0x1030008u}); // RwRealloc
    else
        grown = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {bytes, 0x1030008u});
    if (grown == 0) {
        const uint32_t error = stackFrame.at(0);
        g.st32(error, 2);
        setReg(ctx, 2, 2);
        call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, bytes});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    g.st32(array, grown);
    g.st32(array + 8u, static_cast<uint32_t>(count));
    return ret(ctx, array);
}
} // namespace fn_002581b8

// ===== 0x258280 ArrayAppend258280 (was 00258280_ArrayAppend258280.cpp) =====
// 0x258280 ArrayAppend(array, item): array = {items, count (+4), capacity (+8)}. When full, grows by 0x14 slots
// (RwRealloc, hint 0x1030008, or 0x258170(slots) for the first buffer); out of memory reports error
// {2, 0x24A120(0x80000013, bytes)} and returns -1. Stores item at the end, adds one to item's +0x18 reference
// count and returns the item's index.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00258280 {
PS2X_DECOMP(0x258280, ArrayAppend258280, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t array = arg(ctx, 0), item = arg(ctx, 1);
    const int32_t capacity = static_cast<int32_t>(g.ld32(array + 8u));
    const int32_t count = static_cast<int32_t>(g.ld32(array + 4u));
    if (count < capacity) {
        g.st32(g.ld32(array) + (static_cast<uint32_t>(count) << 2), item);
    } else {
        const uint32_t slots = static_cast<uint32_t>(capacity) + 0x14u;
        const uint32_t bytes = slots << 2;
        const uint32_t items = g.ld32(array);
        uint32_t grown;
        if (items != 0)
            grown = call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0x110u), {items, bytes, 0x1030008u}); // RwRealloc
        else
            grown = call(rdram, ctx, runtime, 0x258170u, {slots, 0});
        if (grown == 0) {
            const uint32_t error = stackFrame.at(0);
            g.st32(error, 2);
            setReg(ctx, 2, 2);
            call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, bytes});
            g.st32(error + 4u, reg(ctx, 2));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0xFFFFFFFFu);
        }
        const uint32_t newCapacity = g.ld32(array + 8u) + 0x14u;
        const uint32_t at = g.ld32(array + 4u) << 2;
        g.st32(array, grown);
        g.st32(array + 8u, newCapacity);
        g.st32(at + grown, item);
    }
    g.st16(item + 0x18u, static_cast<uint16_t>(g.ld16(item + 0x18u) + 1u));
    const uint32_t index = g.ld32(array + 4u);
    g.st32(array + 4u, index + 1u);
    setReg(ctx, 3, index + 1u);
    return ret(ctx, index);
}
} // namespace fn_00258280

// ===== 0x258380 FindLastIndexOf (was 00258380_FindLastIndexOf.cpp) =====
// 0x258380 FindLastIndexOf(array {entries, count}, value): searches from the end; the index of the last entry equal
// to value, or -1 (count - 1 when count is negative).
#include "ps2x_decomp.h"
namespace fn_00258380 {
PS2X_DECOMP(0x258380, FindLastIndexOf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t array = arg(ctx, 0), value = arg(ctx, 1);
    setReg64(ctx, 7, reg64(ctx, 4));
    int32_t i = static_cast<int32_t>(g.ld32(array + 4u));
    while (i > 0)
    {
        i--;
        const uint32_t at = g.ld32(array) + (static_cast<uint32_t>(i) << 2);
        const uint32_t entry = g.ld32(at);
        setReg(ctx, 3, at);
        setReg(ctx, 4, entry);
        if (entry == value)
        {
            setReg(ctx, 6, static_cast<uint32_t>(i));
            return ret(ctx, static_cast<uint32_t>(i));
        }
    }
    i--;
    setReg(ctx, 6, static_cast<uint32_t>(i));
    return ret(ctx, static_cast<uint32_t>(i));
}
} // namespace fn_00258380

// ===== 0x2583C0 MaterialListStreamRead2583C0 (was 002583c0_MaterialListStreamRead2583C0.cpp) =====
// 0x2583C0 MaterialListStreamRead2583C0(stream, list): reads a material list: a struct chunk (0x249C28 type 1,
// version 0x35000..0x37002 else error 0x80000004) with the material count and one index per material. The list is
// cleared (0x258158) and made room for (0x2581B8); an index >= 0 reuses that earlier material (its reference count
// +0x18 goes up), a negative one reads a new material chunk (type 7, 0x257ED8). Each material is appended (0x258280)
// and its own reference dropped (0x257D20). On any failure the index block is freed, the list deinitialised
// (0x2580C8) and 0 returned; else the list. A count of 0 returns the list before anything is allocated.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_002583c0 {
PS2X_DECOMP(0x2583C0, MaterialListStreamRead2583C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0xB0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0), list = arg(ctx, 1);
    const uint32_t error = frame.at(0), length = frame.at(0x10), version = frame.at(0x14), count = frame.at(0x18);
    auto goodVersion = [&] { return g.ld32(version) - 0x35000u < 0x2003u; };
    auto reportBadVersion = [&](uint32_t a1)
    {
        g.st32(error, 2);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000004u, a1}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
    };

    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 1, length, version}) == 0)
        return ret(ctx, 0);
    if (!goodVersion())
    {
        reportBadVersion(count);
        return ret(ctx, 0);
    }
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, count, 4}) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x258158u, {list});
    if (g.ld32(count) == 0)
        return ret(ctx, list);
    if (call(rdram, ctx, runtime, 0x2581B8u, {list, g.ld32(count)}) == 0)
    {
        call(rdram, ctx, runtime, 0x2580C8u, {list});
        return ret(ctx, 0);
    }

    const uint32_t indexes = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {g.ld32(count) << 2, 0x10501u});
    auto fail = [&]
    {
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {indexes});
        call(rdram, ctx, runtime, 0x2580C8u, {list});
        return ret(ctx, 0);
    };
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, indexes, g.ld32(count) << 2}) == 0)
        return fail();

    uint32_t at = indexes;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(count)); ++i, at += 4u)
    {
        const int32_t index = static_cast<int32_t>(g.ld32(at));
        uint32_t material;
        if (index >= 0)
        {
            material = call(rdram, ctx, runtime, 0x2581A0u, {list, static_cast<uint32_t>(index)});
            g.st16(material + 0x18u, static_cast<uint16_t>(g.ld16(material + 0x18u) + 1u));
        }
        else
        {
            if (call(rdram, ctx, runtime, 0x249C28u, {stream, 7, 0, version}) == 0)
                return fail();
            if (!goodVersion())
            {
                reportBadVersion(arg(ctx, 1)); // a1 as 0x249C28 left it
                return fail();
            }
            material = call(rdram, ctx, runtime, 0x257ED8u, {stream});
            if (material == 0)
                return fail();
        }
        call(rdram, ctx, runtime, 0x258280u, {list, material});
        call(rdram, ctx, runtime, 0x257D20u, {material});
    }
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {indexes});
    return ret(ctx, list);
}
} // namespace fn_002583c0

// ===== 0x258660 CloseFreeList12 (was 00258660_CloseFreeList12.cpp) =====
// 0x258660 CloseFreeList12(): if the free list at gp-0x7A10 (made by 0x258688 OpenFreeList12) exists, destroys it
// (0x24C418 RwFreeListDestroy) and clears the word. v0 as the callee leaves it; unchanged when there was none.
#include "ps2x_decomp.h"
namespace fn_00258660 {
PS2X_DECOMP(0x258660, CloseFreeList12, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const uint32_t freeList = g.ld32(reg(ctx, 28) - 0x7A10u);
    if (freeList == 0)
        return retVoid(ctx);
    call(rdram, ctx, runtime, 0x24C418u, {freeList});
    g.st32(reg(ctx, 28) - 0x7A10u, 0);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00258660

// ===== 0x258688 OpenFreeList12 (was 00258688_OpenFreeList12.cpp) =====
// 0x258688 OpenFreeList12(): creates the module's free list of 12-byte entries (50 per block, 4-byte aligned, hint
// 0x40502) with 0x24C310 RwFreeListCreate and keeps it in the word at gp-0x7A10. Returns whether it was created.
#include "ps2x_decomp.h"
namespace fn_00258688 {
PS2X_DECOMP(0x258688, OpenFreeList12, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x24C310u, {12, 50, 4, 0x40502u});
    const uint64_t freeList = reg64(ctx, 2);
    g.st32(reg(ctx, 28) - 0x7A10u, static_cast<uint32_t>(freeList));
    ret(ctx, freeList != 0 ? 1 : 0);
}
} // namespace fn_00258688

// ===== 0x2586C0 RwFreeCall (was 002586c0_RwFreeCall.cpp) =====
// 0x2586C0 RwFreeCall(p): frees p with RenderWare's free function (RwEngineInstance memoryFuncs.rwfree). Returns
// what that returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002586c0 {
PS2X_DECOMP(0x2586C0, RwFreeCall, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10);
    const uint32_t rwFree = g.ld32(rw_engine::kFree);
    setReg(ctx, 2, rwFree);
    call(rdram, ctx, runtime, rwFree);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002586c0

// ===== 0x2586E8 MallocWithHint30502 (was 002586e8_MallocWithHint30502.cpp) =====
// 0x2586E8 MallocWithHint30502(size): allocates through memoryFuncs rwmalloc with the hint 0x30502 and returns
// what that returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002586e8 {
PS2X_DECOMP(0x2586E8, MallocWithHint30502, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 5, 0x30502u);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002586e8

// ===== 0x258710 ReleaseRef6B41AC (was 00258710_ReleaseRef6B41AC.cpp) =====
// 0x258710 ReleaseRef6B41AC(x): counts down the reference count at 0x6B41AC and runs 0x258660(x) when it reaches 0;
// returns x.
#include "ps2x_decomp.h"
namespace fn_00258710 {
PS2X_DECOMP(0x258710, ReleaseRef6B41AC, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    const uint32_t count = g.ld32(0x6B41ACu) - 1u;
    g.st32(0x6B41ACu, count);
    setReg(ctx, 1, 0x6B0000u);
    setReg(ctx, 2, count);
    if (count == 0)
        call(rdram, ctx, runtime, 0x258660u);
    return ret(ctx, x);
}
} // namespace fn_00258710

// ===== 0x258758 OpenDefaultStates258758 (was 00258758_OpenDefaultStates258758.cpp) =====
// 0x258758 OpenDefaultStates(x, slot): stores slot at gp-0x6EC8. The first opener (count 0x6B41AC == 0) runs
// 0x258688 and, if that fails, 0x258660 and returns 0. Then fills the default state block at the engine globals
// + offset (the offset is *0x6B41A8, or on the first open the slot word just stored, as the game reads it) and
// counts the open. Returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00258758 {
PS2X_DECOMP(0x258758, OpenDefaultStates258758, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    g.st32(gp - 0x6EC8u, arg(ctx, 1));
    uint32_t offset;
    if (g.ld32(0x6B41ACu) == 0) {
        if (call(rdram, ctx, runtime, 0x258688u) == 0) {
            call(rdram, ctx, runtime, 0x258660u);
            return ret(ctx, 0);
        }
        offset = g.ld32(gp - 0x6EC8u);
    } else {
        offset = g.ld32(0x6B41A8u);
    }
    const uint32_t block = offset + rw_engine::kGlobals;
    g.st8(block + 0x4Eu, 0x20);
    g.st32(0x6B41ACu, g.ld32(0x6B41ACu) + 1u);
    g.st8(block + 0x08u, 3);
    g.st8(block + 0x0Au, 5);
    g.st8(block + 0x18u, 6);
    g.st8(block + 0x28u, 7);
    g.st8(block + 0x48u, 4);
    g.st8(block + 0x49u, 8);
    g.st8(block + 0x4Bu, 1);
    g.st8(block + 0x4Cu, 2);
    g.st8(block + 0x4Du, 0x10);
    g.st16(block, 1);
    g.st8(block + 0x09u, 4);
    g.st8(block + 0x0Cu, 1);
    g.st8(block + 0x10u, 2);
    g.st8(block + 0x4Au, 0);
    setReg(ctx, 3, block);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00258758

// ===== 0x258838 NewMeshArray258838 (was 00258838_NewMeshArray258838.cpp) =====
// 0x258838 NewMeshArray(count): a header from the free list at gp-0x7A10 (RwFreeListAlloc, hint 0x30502) =
// {count, 0, entries}, entries = count * 0x14 bytes (RwMalloc, hint 0x1030502; none for count 0). Out of
// memory reports error {2, 0x24A120(0x80000013, bytes)} (giving the header back first) and returns NULL;
// a failed header reports bytes 0xC. Returns the header.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00258838 {
PS2X_DECOMP(0x258838, NewMeshArray258838, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t count = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);
    const uint32_t error = stackFrame.at(0);
    const auto fail = [&](uint32_t bytes) {
        g.st32(error, 2);
        setReg(ctx, 2, 2);
        call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, bytes});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    };
    const uint32_t header = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc),
                                 {g.ld32(gp - 0x7A10u), 0x30502u});
    if (header == 0)
        return fail(0xC);
    g.st32(header + 4u, 0);
    if (count == 0) {
        g.st32(header + 8u, 0);
        g.st32(header, 0);
        return ret(ctx, header);
    }
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(count)) * 0x14; // mult: lo/hi
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    const uint32_t bytes = static_cast<uint32_t>(product);
    const uint32_t entries = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc),
                                  {bytes, 0x1030502u});
    g.st32(header + 8u, entries);
    if (entries != 0) {
        g.st32(header, count);
        return ret(ctx, header);
    }
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {g.ld32(gp - 0x7A10u), header});
    return fail(bytes);
}
} // namespace fn_00258838

// ===== 0x258930 FreeList12Destroy (was 00258930_FreeList12Destroy.cpp) =====
// 0x258930 FreeList12Destroy(obj): frees obj's buffer at +8 with RwFree (clearing the word) when set, then gives obj
// back to the free list at gp-0x7A10 (made by 0x258688 OpenFreeList12) with RwFreeListFree. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00258930 {
PS2X_DECOMP(0x258930, FreeList12Destroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t buffer = g.ld32(obj + 8u);
    setReg(ctx, 4, buffer);
    if (buffer != 0)
    {
        const uint32_t rwFree = g.ld32(rw_engine::kFree);
        setReg(ctx, 2, rw_engine::kGlobals);
        setReg(ctx, 3, rwFree);
        call(rdram, ctx, runtime, rwFree);
        g.st32(obj + 8u, 0);
    }
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 2, freeListFree);
    call(rdram, ctx, runtime, freeListFree, {g.ld32(reg(ctx, 28) - 0x7A10u), obj});
    ret(ctx, 1);
}
} // namespace fn_00258930

// ===== 0x258990 FreeIfAnyHeaderWord (was 00258990_FreeIfAnyHeaderWord.cpp) =====
// 0x258990 FreeIfAnyHeaderWord(p): if any of the four words at p is nonzero, frees p (0x2586C0 RwFreeCall).
// Always returns 1.
#include "ps2x_decomp.h"
namespace fn_00258990 {
PS2X_DECOMP(0x258990, FreeIfAnyHeaderWord, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t p = arg(ctx, 0);
    bool any = false;
    for (uint32_t i = 0; i < 4 && !any; ++i)
    {
        const uint32_t word = g.ld32(p + i * 4);
        setReg(ctx, 2, word);
        any = word != 0;
    }
    if (any)
        call(rdram, ctx, runtime, 0x2586C0u);
    ret(ctx, 1);
}
} // namespace fn_00258990

// ===== 0x2589E0 AppendTriangleEntry2589E0 (was 002589e0_AppendTriangleEntry2589E0.cpp) =====
// 0x2589E0 AppendTriangleEntry2589E0(list, word, h0, h1, h2, h3, h4, h5, h6): appends a 20-byte entry to the list
// {capacity +0, count +4, entries +8}: the halfwords h0 ... h2 at +0 ... +4, word at +8, h3 ... h6 at +0xC ... +0x12
// (h3 ... h5 in t1 ... t3, h6 on the stack). A full list grows by one entry (0x7310D0 alloc when empty, else
// 0x7310D8 realloc, hint 0x1030502); if that fails, error 0x80000013 (size) is reported and 0 returned.
// Returns the list.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002589e0 {
PS2X_DECOMP(0x2589E0, AppendTriangleEntry2589E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t extra = g.ld16(reg(ctx, 29)); // the 9th argument
    Frame frame(ctx, 0xC0);
    std::memcpy(mem(rdram, frame.at(0xB0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[30], 16);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    g.st32(frame.at(0x10), extra);

    const uint32_t list = arg(ctx, 0), word = arg(ctx, 1);
    const uint16_t h0 = static_cast<uint16_t>(arg(ctx, 2)), h1 = static_cast<uint16_t>(arg(ctx, 3));
    const uint16_t h2 = static_cast<uint16_t>(reg(ctx, 8)), h3 = static_cast<uint16_t>(reg(ctx, 9));
    const uint16_t h4 = static_cast<uint16_t>(reg(ctx, 10)), h5 = static_cast<uint16_t>(reg(ctx, 11));
    const uint32_t count = g.ld32(list + 4u);
    if (count >= g.ld32(list))
    {
        const uint32_t size = (count + 1u) * 20u;
        const uint32_t entries = count == 0
            ? call(rdram, ctx, runtime, g.ld32(0x7310D0u), {size, 0x1030502u})
            : call(rdram, ctx, runtime, g.ld32(0x7310D8u), {g.ld32(list + 8u), size, 0x1030502u});
        if (entries == 0)
        {
            const uint32_t error = frame.at(0);
            g.st32(error, 2);
            g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
        g.st32(list + 8u, entries);
        g.st32(list, g.ld32(list + 4u) + 1u);
    }
    // the game works out the entry address again for every field
    auto entry = [&]() { return g.ld32(list + 4u) * 20u + g.ld32(list + 8u); };
    g.st32(entry() + 8u, word);
    g.st16(entry(), h0);
    g.st16(entry() + 2u, h1);
    g.st16(entry() + 4u, h2);
    g.st16(entry() + 0xCu, h3);
    g.st16(entry() + 0xEu, h4);
    g.st16(entry() + 0x10u, h5);
    g.st16(entry() + 0x12u, static_cast<uint16_t>(g.ld32(frame.at(0x10))));
    g.st32(list + 4u, g.ld32(list + 4u) + 1u);
    return ret(ctx, list);
}
} // namespace fn_002589e0

// ===== 0x258BC0 ForAllTwelveByteEntries (was 00258bc0_ForAllTwelveByteEntries.cpp) =====
// 0x258BC0 ForAllTwelveByteEntries(object, callBack, data): the object holds count (halfword +4) entries of 12 bytes
// starting at object + 0x10 + the offset in +0xC. Calls callBack(entry, object, data) for each in order, stopping
// when it returns NULL. Returns object.
#include "ps2x_decomp.h"
namespace fn_00258bc0 {
PS2X_DECOMP(0x258BC0, ForAllTwelveByteEntries, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint64_t object = reg64(ctx, 4), callBack = reg64(ctx, 5), data = reg64(ctx, 6);
    const uint32_t o = static_cast<uint32_t>(object);
    const uint32_t count = g.ld16(o + 4u);
    uint32_t entry = o + g.ld32(o + 0xCu) + 0x10u;
    setReg(ctx, 2, g.ld32(o + 0xCu) + 0x10u);
    setReg(ctx, 3, count);
    for (uint32_t i = 0; i < count; ++i, entry += 0xCu)
    {
        setReg(ctx, 4, entry);
        setReg64(ctx, 5, object);
        setReg64(ctx, 6, data);
        call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
        if (reg64(ctx, 2) == 0)
            break;
    }
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00258bc0

// ===== 0x258C50 IsPlainRaster (was 00258c50_IsPlainRaster.cpp) =====
// 0x258C50 IsPlainRaster(r): 0 when the type byte (+0) is 8 or 7 and flag 0x1000000 of +8 is set, else 1.
#include "ps2x_decomp.h"
namespace fn_00258c50 {
PS2X_DECOMP(0x258C50, IsPlainRaster, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = arg(ctx, 0);
    const uint32_t type = g.ld8(r);
    setReg(ctx, 5, type);
    if (type == 8)
    {
        setReg(ctx, 3, 0x1000000u);
        if (g.ld32(r + 8u) & 0x1000000u)
            return ret(ctx, 0);
        return ret(ctx, 1);
    }
    if (type == 7)
    {
        const uint32_t flag = g.ld32(r + 8u) & 0x1000000u;
        setReg(ctx, 3, flag);
        setReg(ctx, 4, 0x1000000u);
        return ret(ctx, flag != 0 ? 0u : 1u);
    }
    return ret(ctx, 1);
}
} // namespace fn_00258c50

// ===== 0x258CA8 StreamWriteStringTable258CA8 (was 00258ca8_StreamWriteStringTable258CA8.cpp) =====
// 0x258CA8 StreamWriteStringTable258CA8(table, filter, stream, map): writes a table to the stream (0x249E08): a
// 12-byte header (+0 word, +4 count as a halfword widened to a word, +8 word), then for each of the count entries at
// table+0x10 (12 bytes: +0 halfword text, +4 length, +8 key) an 8-byte record {length, 0x258380(map, key), negative
// made 0}. When 0x258C50(filter) says so, the text follows as one word per halfword, at most 256 at a time.
// Returns the stream, or NULL when a write fails.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00258ca8 {
PS2X_DECOMP(0x258CA8, StreamWriteStringTable258CA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), filter = arg(ctx, 1), stream = arg(ctx, 2), map = arg(ctx, 3);
    Frame frame(ctx, 0x4D0);
    // the game's own frame holds what its prologue saved (the writes get pointers into it)
    const int saved[] = {16, 22, 17, 18, 19, 20, 21, 23, 30};
    const uint32_t at[] = {0x4C0, 0x460, 0x4B0, 0x4A0, 0x490, 0x480, 0x470, 0x450, 0x440};
    for (int i = 0; i < 9; ++i)
        std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
    st<uint64_t>(rdram, frame.at(0x430), reg64(ctx, 31));
    g.st32(frame.at(0x420), filter);
    g.st32(frame.at(0x424), map);
    const uint32_t header = frame.at(0), record = frame.at(0x10), text = frame.at(0x20);
    const uint32_t word8 = g.ld32(table + 8u);
    g.st32(header, g.ld32(table));
    g.st32(header + 4u, g.ld16(table + 4u));
    g.st32(header + 8u, word8);
    setReg(ctx, 7, word8);
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, header, 12u}) == 0)
        return ret(ctx, 0);
    uint32_t a2 = 12; // what a2 still holds when 0x258380 is called
    uint32_t entry = table + 0x10u;
    for (uint32_t left = g.ld16(table + 4u); left != 0; --left, entry += 12u)
    {
        g.st32(record, g.ld32(entry + 4u));
        setReg(ctx, 6, a2);
        const int32_t id = static_cast<int32_t>(call(rdram, ctx, runtime, 0x258380u, {g.ld32(frame.at(0x424)), g.ld32(entry + 8u)}));
        g.st32(record + 4u, id < 0 ? 0u : static_cast<uint32_t>(id));
        if (call(rdram, ctx, runtime, 0x249E08u, {stream, record, 8u}) == 0)
            return ret(ctx, 0);
        a2 = 8;
        if (call(rdram, ctx, runtime, 0x258C50u, {g.ld32(frame.at(0x420))}) == 0)
            continue;
        uint32_t length = g.ld32(entry + 4u);
        uint32_t chars = g.ld32(entry);
        while (length != 0)
        {
            const uint32_t chunk = length < 0x101u ? length : 0x100u;
            for (uint32_t i = 0; i < chunk; ++i, chars += 2u)
                g.st32(text + 4u * i, g.ld16(chars));
            a2 = chunk << 2;
            if (call(rdram, ctx, runtime, 0x249E08u, {stream, text, a2}) == 0)
                return ret(ctx, 0);
            length -= chunk;
        }
    }
    return ret(ctx, stream);
}
} // namespace fn_00258ca8

// ===== 0x258E30 ReadIndexedSets (was 00258e30_ReadIndexedSets.cpp) =====
// 0x258E30 ReadIndexedSets(stream, ctxA, ctxB): reads a 12-byte header {id, count (u16 used), n} with 0x249EF8(stream,
// buf, size); allocates 0x2586E8(count*16 + 16, + n*2 when 0x258C50(ctxA)) and fills {id, count, the engine's
// counter (u16 at 0x730FC8 + word 0x6B41A8, then bumped), n, 0} plus count 12-byte entries after it: each read as an
// 8-byte chunk {words, key}: {u16 data pointer, words, 0x2581A0(ctxB, key)}; when 0x258C50(ctxA), the chunk's
// words follow in pieces of up to 256 and their low halves are stored as u16s. Returns the block, or 0 when a read
// fails (the block is then left as it is) or the allocation fails.
// 0x4D0-byte frame: header at +0, chunk at +0x10, word buffer at +0x20, the arguments at +0x420/+0x424/+0x428, ra at
// +0x430, fp at +0x440, s7..s0 at +0x450..+0x4C0.
#include "ps2x_decomp.h"
namespace fn_00258e30 {
PS2X_DECOMP(0x258E30, ReadIndexedSets, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    Frame f(ctx, 0x4D0);
    const uint32_t sp = f.at(0);
    const uint32_t stream = arg(ctx, 0), ctxA = arg(ctx, 1), ctxB = arg(ctx, 2);
    g.st32(sp + 0x424u, ctxA);
    g.st32(sp + 0x428u, ctxB);
    g.st32(sp + 0x420u, stream);
    uint64_t s[18]; // s0-s7, then fp
    std::memcpy(s, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(s + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x4C0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x4C8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x440u), s[16]);
    g.st64(f.at(0x448u), s[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x430u), ra);
    uint64_t v1 = 0;
    bool v1Set = false; // v1 as the original leaves it (else what the last callee left)
    const auto finish = [&](uint64_t v0) {
        std::memcpy(&ctx->r[16], s, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], s + 16, 2 * sizeof(uint64_t));
        if (v1Set)
            setReg64(ctx, 3, v1);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, v0);
        retVoid(ctx);
    };
    const auto read = [&](uint32_t buf, uint32_t size) {
        call(rdram, ctx, runtime, 0x249EF8u, {g.ld32(sp + 0x420u), buf, size});
        v1Set = false;
        return reg64(ctx, 2) != 0;
    };
    if (!read(sp, 0xCu))
    {
        finish(0);
        return;
    }
    uint32_t size = (g.ld32(sp + 4u) << 4) + 0x10u;
    call(rdram, ctx, runtime, 0x258C50u, {g.ld32(sp + 0x424u)});
    v1Set = false;
    if (reg64(ctx, 2) != 0)
        size += g.ld32(sp + 8u) << 1;
    setReg(ctx, 16, size);
    call(rdram, ctx, runtime, 0x2586E8u, {size});
    v1Set = false;
    const uint64_t block64 = reg64(ctx, 2);
    const uint32_t block = static_cast<uint32_t>(block64);
    if (block64 == 0)
    {
        finish(0);
        return;
    }
    const uint32_t count = g.ld32(sp + 4u);
    g.st32(block, g.ld32(sp));
    uint32_t entry = block + 0x10u;
    uint32_t data = entry + count * 0xCu;
    g.st16(block + 4u, g.ld16(sp + 4u));
    const auto counter = [&]() { return g.ld32(0x6B41A8u) + 0x730FC8u; };
    g.st16(block + 6u, g.ld16(counter()));
    g.st32(block + 0xCu, 0);
    g.st32(block + 8u, g.ld32(sp + 8u));
    {
        const uint32_t at = counter();
        g.st16(at, static_cast<uint16_t>(g.ld16(at) + 1u));
        v1 = sx(at);
        v1Set = true;
    }
    setReg64(ctx, 23, block64);
    for (uint32_t left = g.ld16(block + 4u); left != 0; --left)
    {
        setReg(ctx, 22, left - 1u);
        setReg(ctx, 21, entry);
        setReg(ctx, 20, data);
        if (!read(sp + 0x10u, 8u))
        {
            finish(0);
            return;
        }
        g.st32(entry + 4u, g.ld32(sp + 0x10u));
        call(rdram, ctx, runtime, 0x2581A0u, {g.ld32(sp + 0x428u), g.ld32(sp + 0x14u)});
        const uint32_t key = reg(ctx, 2);
        g.st32(entry, data);
        g.st32(entry + 8u, key);
        call(rdram, ctx, runtime, 0x258C50u, {g.ld32(sp + 0x424u)});
        v1Set = false;
        if (reg64(ctx, 2) != 0)
        {
            uint32_t words = g.ld32(entry + 4u);
            setReg(ctx, 30, 0x100u);
            while (words != 0)
            {
                const uint32_t piece = words < 0x101u ? words : 0x100u;
                setReg(ctx, 19, piece);
                words -= piece;
                setReg(ctx, 18, words);
                if (!read(sp + 0x20u, piece << 2))
                {
                    finish(0);
                    return;
                }
                for (uint32_t k = 0; k < piece; ++k)
                {
                    g.st16(data, g.ld16(sp + 0x20u + k * 4u));
                    data += 2u;
                }
                v1 = 0; // the copy loop's last count
                v1Set = true;
            }
        }
        entry += 0xCu;
    }
    finish(block64);
}
} // namespace fn_00258e30

// ===== 0x259018 RasterHeaderSize (was 00259018_RasterHeaderSize.cpp) =====
// 0x259018 RasterHeaderSize(list, r): 0xC + 8 * the count at list+4, plus 4 * list's +8 when 0x258C50(r) says the
// raster is plain.
#include "ps2x_decomp.h"
namespace fn_00259018 {
PS2X_DECOMP(0x259018, RasterHeaderSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t list = arg(ctx, 0);
    setReg64(ctx, 4, reg64(ctx, 5));
    call(rdram, ctx, runtime, 0x258C50u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, (g.ld16(list + 4u) << 3) + 0xCu);
    const uint32_t extra = g.ld32(list + 8u);
    const uint32_t entries = g.ld16(list + 4u) << 3;
    setReg(ctx, 3, entries);
    return ret(ctx, entries + (extra << 2) + 0xCu);
}
} // namespace fn_00259018

// ===== 0x259070 CompareDrawItems (was 00259070_CompareDrawItems.cpp) =====
// 0x259070 CompareDrawItems(pa, pb): a sort comparison of the items *pa and *pb. Items with the same +8 record
// compare equal (0). Otherwise each item scores 0x10 when its record (+8, not 0) has +7 not 0xFF or, with a first
// word, a type (byte +0x23 of that word's first word, as (byte << 8) & 0xF00) of 0x100, 0x300 or 0x500; then the
// halves +0x10, +0x12, +0xE and +0xC are compared in turn, the larger one adding 8, 4, 2 and 1 to its item's score.
// Returns a's score minus b's. Leaf, no frame.
#include "ps2x_decomp.h"
namespace fn_00259070 {
PS2X_DECOMP(0x259070, CompareDrawItems, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pa = reg(ctx, 4), pb = reg(ctx, 5);
    const uint32_t recA = g.ld32(g.ld32(pa) + 8u), recB = g.ld32(g.ld32(pb) + 8u);
    if (recA == recB)
        return ret(ctx, 0);
    const auto score = [&](uint32_t rec) -> uint32_t {
        if (rec == 0)
            return 0;
        bool high = false;
        const uint32_t first = g.ld32(rec);
        if (first != 0)
        {
            const uint32_t type = (g.ld8(g.ld32(first) + 0x23u) << 8) & 0xF00u;
            high = type == 0x100u || type == 0x300u || type == 0x500u;
        }
        if (g.ld8(rec + 7u) != 0xFFu)
            high = true;
        return high ? 0x10u : 0u;
    };
    uint32_t a = score(recA), b = score(recB);
    const uint32_t itemA = g.ld32(pa), itemB = g.ld32(pb);
    const uint32_t offsets[4] = {0x10u, 0x12u, 0xEu, 0xCu}, bits[4] = {8u, 4u, 2u, 1u};
    for (int i = 0; i < 4; ++i)
    {
        const uint32_t ha = g.ld16(itemA + offsets[i]), hb = g.ld16(itemB + offsets[i]);
        if (ha < hb)
            b |= bits[i];
        if (hb < ha)
            a |= bits[i];
    }
    ret(ctx, a - b);
}
} // namespace fn_00259070

// ===== 0x2591C8 ReorderTriangles (was 002591c8_ReorderTriangles.cpp) =====
// 0x2591C8 ReorderTriangles(mesh): rewrites the mesh's triangle list (+0 indices, 16 bits, +4 the count) in passes so
// that within a pass no two triangles share a vertex. A bitmap of (the indices or'ed together + 0x1F) / 8 bytes and a
// copy of the list come from the allocator at 0x7310D0 (hint 0x10502); without them nothing changes (the bitmap is
// still freed). Each pass clears the bitmap, then takes in order every copied triangle not yet taken (taken ones are
// 0xFFFF, 0xFFFF, 0xFFFF) none of whose vertices is marked: its vertices are marked, it is written out and marked
// taken. Passes repeat until every triangle is out (count / 3 of them). Both blocks are freed with 0x7310D4.
// Returns mesh. 0x90-byte frame: ra +0, s7..s0 +0x10..+0x80. Reached only through a pointer.
#include "ps2x_decomp.h"
namespace fn_002591c8 {
PS2X_DECOMP(0x2591C8, ReorderTriangles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t meshReg = reg64(ctx, 4);
    Frame f(ctx, 0x90);
    const uint32_t sp = f.at(0);
    uint64_t saved[16]; // s0-s7
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[8] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u, 0x10u}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp, reg64(ctx, 31));
    const uint32_t mesh = static_cast<uint32_t>(meshReg), heap = 0x730FC8u;
    const uint32_t count = g.ld32(mesh + 4u), triangles = count / 3u;
    uint32_t out = g.ld32(mesh);
    uint32_t all = 0, seen = 0;
    for (; seen < count; ++seen)
        all |= g.ld16(out + seen * 2u);
    const uint32_t bitmapBytes = all + 0x1Fu;
    const auto release = [&](uint32_t block) {
        setReg(ctx, 4, block);
        call(rdram, ctx, runtime, g.ld32(heap + 0x10Cu));
    };
    setReg(ctx, 4, bitmapBytes >> 3);
    setReg(ctx, 5, 0x10502u);
    setReg(ctx, 6, count);
    setReg(ctx, 7, seen);
    call(rdram, ctx, runtime, g.ld32(heap + 0x108u));
    const uint32_t bitmap = reg(ctx, 2);
    if (bitmap != 0)
    {
        const uint32_t listBytes = g.ld32(mesh + 4u) << 1;
        setReg(ctx, 4, listBytes);
        setReg(ctx, 5, 0x10502u);
        call(rdram, ctx, runtime, g.ld32(heap + 0x108u));
        const uint32_t copy = reg(ctx, 2);
        if (copy == 0)
            setReg(ctx, 6, listBytes);
        else
        {
            setReg(ctx, 4, copy);
            setReg(ctx, 5, out);
            setReg(ctx, 6, listBytes);
            call(rdram, ctx, runtime, 0x1D7F70u);
            if (triangles != 0)
            {
                // the temporaries the last pass leaves (seen again at the release call)
                uint64_t a2 = 0, a3 = reg64(ctx, 7), t0 = reg64(ctx, 8), t1 = reg64(ctx, 9), t2 = reg64(ctx, 10);
                uint32_t written = 0;
                do
                {
                    for (uint32_t i = 0; i < (bitmapBytes >> 3); ++i)
                        g.st8(bitmap + i, 0);
                    for (uint32_t t = 0; t < triangles; ++t)
                    {
                        const uint32_t tri = copy + t * 6u;
                        const uint32_t i0 = g.ld16(tri), i1 = g.ld16(tri + 2u), i2 = g.ld16(tri + 4u);
                        a2 = i2;
                        if ((i0 & i1 & i2) == 0xFFFFu)
                            continue;
                        const uint32_t word0 = bitmap + (i0 >> 5) * 4u, bit0 = 1u << (i0 & 0x1Fu);
                        const uint32_t old0 = g.ld32(word0);
                        t2 = 1;
                        t0 = sext(bit0);
                        t1 = sext(word0);
                        a3 = sext(old0);
                        if ((old0 & bit0) != 0)
                            continue;
                        if ((g.ld32(bitmap + (i1 >> 5) * 4u) & (1u << (i1 & 0x1Fu))) != 0)
                            continue;
                        if ((g.ld32(bitmap + (i2 >> 5) * 4u) & (1u << (i2 & 0x1Fu))) != 0)
                            continue;
                        g.st32(word0, old0 | bit0);
                        ++written;
                        for (uint32_t k = 1; k < 3u; ++k)
                        {
                            const uint32_t v = g.ld16(tri + k * 2u), word = bitmap + (v >> 5) * 4u;
                            g.st32(word, g.ld32(word) | (1u << (v & 0x1Fu)));
                        }
                        for (uint32_t k = 0; k < 3u; ++k)
                        {
                            g.st16(out, g.ld16(tri + k * 2u));
                            out += 2u;
                        }
                        g.st16(tri + 4u, 0xFFFF);
                        g.st16(tri + 2u, 0xFFFF);
                        g.st16(tri, 0xFFFF);
                    }
                } while (written < triangles);
                setReg(ctx, 5, copy + triangles * 6u);
                setReg64(ctx, 6, a2);
                setReg64(ctx, 7, a3);
                setReg64(ctx, 8, t0);
                setReg64(ctx, 9, t1);
                setReg64(ctx, 10, t2);
                setReg(ctx, 11, triangles);
            }
            release(copy);
        }
        release(bitmap);
    }
    setReg64(ctx, 2, meshReg);
    for (int i = 0; i < 8; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_002591c8

// ===== 0x259470 FindOrAddLink259470 (was 00259470_FindOrAddLink259470.cpp) =====
// 0x259470 FindOrAddLink259470(freeList, &head, idA, idB, index, targets[]): looks along the list (next +0xC) for
// a link with ids (+2 == idA, +0 == idB, compared as 16-bit) that is not attached yet (+8 == 0). Found: attaches
// it to targets[index] (+8) and bumps the use bytes (+0x20) of both its source (+4) and that target. Otherwise a new
// link comes off the free list (engine free-list alloc, hint 0x30502) with +0 = idA, +2 = idB (the other way round
// from the search: the game's own quirk), +4 = targets[index], +8 = 0, and goes on the front of the list. Gives the
// link.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00259470 {
PS2X_DECOMP(0x259470, FindOrAddLink259470, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    const uint32_t freeList = arg(ctx, 0), head = arg(ctx, 1);
    const uint32_t idA = arg(ctx, 2) & 0xFFFFu, idB = arg(ctx, 3) & 0xFFFFu;
    const uint32_t index = arg(ctx, 4), targets = arg(ctx, 5);
    uint32_t link = g.ld32(head);
    if (link != 0)
    {
        const uint32_t target = (index << 2) + targets;
        for (; link != 0; link = g.ld32(link + 0xCu))
        {
            if (g.ld16(link + 2u) != idA || g.ld16(link) != idB || g.ld32(link + 8u) != 0)
                continue;
            const uint32_t source = g.ld32(link + 4u);
            g.st8(source + 0x20u, static_cast<uint8_t>(g.ld8(source + 0x20u) + 1u));
            const uint32_t to = g.ld32(target);
            g.st8(to + 0x20u, static_cast<uint8_t>(g.ld8(to + 0x20u) + 1u));
            g.st32(link + 8u, g.ld32(target));
            return ret(ctx, link);
        }
        setReg(ctx, 6, target); // the game leaves this in a2 for the allocator
    }
    const uint32_t made = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {freeList, 0x30502u});
    g.st16(made, static_cast<uint16_t>(idA));
    g.st16(made + 2u, static_cast<uint16_t>(idB));
    g.st32(made + 8u, 0);
    g.st32(made + 4u, g.ld32((index << 2) + targets));
    g.st32(made + 0xCu, g.ld32(head));
    g.st32(head, made);
    return ret(ctx, made);
}
} // namespace fn_00259470

// ===== 0x259570 DestroyFreeLists259570 (was 00259570_DestroyFreeLists259570.cpp) =====
// 0x259570 DestroyFreeLists(count, owner, chain, array): gives every item of chain (linked by +0xC) back to
// owner's second free list (+4; RwFreeListFree) and destroys that list (0x24C418); then gives array's count
// entries back to owner's first free list (+0), clearing each, destroys it too and RwFrees array. Clears both
// list pointers. Returns 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00259570 {
PS2X_DECOMP(0x259570, DestroyFreeLists259570, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x80); // the game's stack frame: callees see the same stack addresses
    const uint64_t count = reg64(ctx, 4);
    const uint32_t owner = arg(ctx, 1), array = arg(ctx, 3);
    const uint64_t array64 = reg64(ctx, 7); // the game hands its whole register copy to RwFree
    // the first item goes on as the whole a2 register, the rest as loaded words
    for (uint64_t item = reg64(ctx, 6); item != 0;) {
        const uint32_t next = g.ld32(static_cast<uint32_t>(item) + 0xCu);
        setReg(ctx, 4, g.ld32(owner + 4u));
        setReg64(ctx, 5, item);
        setReg64(ctx, 6, item); // the walk's own register (a2), which the callee sees too
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {});
        item = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(next)));
    }
    setReg(ctx, 6, 0); // the walk ends with a2 = 0
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(owner + 4u)});
    g.st32(owner + 4u, 0);
    if (count != 0) {
        uint64_t i = 0;
        uint32_t entry = array;
        do {
            const uint32_t value = g.ld32(entry);
            ++i;
            call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {g.ld32(owner), value});
            g.st32(entry, 0);
            entry += 4u;
        } while (i < count);
    }
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(owner)});
    g.st32(owner, 0);
    setReg64(ctx, 4, array64);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {});
    return ret(ctx, 0);
}
} // namespace fn_00259570

// ===== 0x259660 BuildTriangleLinks259660 (was 00259660_BuildTriangleLinks259660.cpp) =====
// 0x259660 BuildTriangleLinks259660(count, pools, edges, triangles): sets up triangle adjacency: an array of count
// triangle-node pointers (RwMalloc, hint 0x30502), a pool of 0x24-byte nodes (pools[0]) and one of 0x10-byte edges
// for count / 2 + 1 (pools[1], both 0x24C310, alignment 4). Each triangle (0x14 bytes, three halfword vertex indices)
// gets a node {+0 index, +4/+8/+0xC its edges a-b, b-c, c-a from 0x259470(pools[1], edges, from, to, index,
// nodes), +0x10/+0x14/+0x18 0, +0x20 byte 0}. Returns the node array.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_00259660 {
PS2X_DECOMP(0x259660, BuildTriangleLinks259660, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t count = arg(ctx, 0), pools = arg(ctx, 1), edges = arg(ctx, 2), triangles = arg(ctx, 3);
    Frame frame(ctx, 0x90);
    const int saved[] = {16, 17, 18, 19, 20, 21, 22, 23};
    const uint32_t at[] = {0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20, 0x10};
    for (int i = 0; i < 8; ++i)
        std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t hint = 0x30502u;
    const uint32_t nodes = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {count << 2, hint});
    g.st32(pools, call(rdram, ctx, runtime, 0x24C310u, {0x24u, count, 4u, hint}));
    g.st32(pools + 4u, call(rdram, ctx, runtime, 0x24C310u, {0x10u, (count >> 1) + 1u, 4u, hint}));
    uint32_t triangle = triangles, slot = nodes;
    for (uint32_t i = 0; i < count; ++i, triangle += 0x14u, slot += 4u)
    {
        const uint32_t node = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(pools), hint});
        g.st32(slot, node);
        g.st8(node + 0x20u, 0);
        g.st32(g.ld32(slot), i);
        g.st32(g.ld32(slot) + 0x14u, 0);
        g.st32(g.ld32(slot) + 0x10u, 0);
        g.st32(g.ld32(slot) + 0x18u, 0);
        static const uint32_t from[] = {0, 2, 4}, to[] = {2, 4, 0};
        for (uint32_t e = 0; e < 3; ++e)
        {
            const uint32_t edge = call(rdram, ctx, runtime, 0x259470u,
                                       {g.ld32(pools + 4u), edges, g.ld16(triangle + from[e]), g.ld16(triangle + to[e]),
                                        i, nodes});
            g.st32(g.ld32(slot) + 4u + 4u * e, edge);
        }
    }
    return ret(ctx, nodes);
}
} // namespace fn_00259660

// ===== 0x2597F8 FindEdge3 (was 002597f8_FindEdge3.cpp) =====
// 0x2597F8 FindEdge3(face, a, b): of face's three edge pointers (+4, +8, +0xC; each edge = {u16, u16}), the first
// whose pair is {a, b} in either order (a and b as 16-bit), or 0.
#include "ps2x_decomp.h"
namespace fn_002597f8 {
PS2X_DECOMP(0x2597F8, FindEdge3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t face = arg(ctx, 0);
    const uint16_t a = static_cast<uint16_t>(arg(ctx, 1)), b = static_cast<uint16_t>(arg(ctx, 2));
    for (uint32_t k = 0; k < 3; ++k)
    {
        const uint32_t e = g.ld32(face + 4 + k * 4);
        const uint16_t x = g.ld16(e);
        if ((x == a && g.ld16(e + 2) == b) || (x == b && g.ld16(e + 2) == a))
            return ret(ctx, k == 0 ? g.ld32(face + 4) : e);
    }
    ret(ctx, 0);
}
} // namespace fn_002597f8

// ===== 0x2598A0 MarkTriangleUsed2598A0 (was 002598a0_MarkTriangleUsed2598A0.cpp) =====
// 0x2598A0 MarkTriangleUsed2598A0(node, buckets, sides): with fewer than 4 sides it only sets node+0x1C. Otherwise
// the triangle node (see 0x259660) is marked used (+0x18 = 1) and taken out of its bucket list (buckets[byte +0x20],
// linked by +0x10 next / +0x14 prev); then, for each of its three edges, the first unused neighbour on that edge
// (edge+4, then edge+8) moves from its bucket to the head of the next lower one (its +0x20 count drops by one).
#include "ps2x_decomp.h"
namespace fn_002598a0 {
namespace
{
// takes node out of the list in buckets[node's +0x20 byte]
void unlink(const ps2x_decomp::Guest &g, uint32_t node, uint32_t buckets)
{
    const uint32_t head = buckets + 4u * g.ld8(node + 0x20u);
    if (g.ld32(head) == node)
    {
        g.st32(head, g.ld32(node + 0x10u));
        const uint32_t first = g.ld32(buckets + 4u * g.ld8(node + 0x20u));
        if (first != 0)
            g.st32(first + 0x14u, 0);
        return;
    }
    const uint32_t next = g.ld32(node + 0x10u);
    if (next != 0)
        g.st32(next + 0x14u, g.ld32(node + 0x14u));
    const uint32_t prev = g.ld32(node + 0x14u);
    if (prev != 0)
        g.st32(prev + 0x10u, g.ld32(node + 0x10u));
}
} // namespace

PS2X_DECOMP(0x2598A0, MarkTriangleUsed2598A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0), buckets = arg(ctx, 1);
    if (static_cast<int32_t>(arg(ctx, 2)) < 4)
    {
        g.st32(node + 0x1Cu, 1);
        return ret(ctx, 1);
    }
    g.st32(node + 0x18u, 1);
    unlink(g, node, buckets);
    for (uint32_t side = 0; side < 3; ++side)
    {
        const uint32_t edge = g.ld32(node + 4u + 4u * side);
        uint32_t other = 0;
        const uint32_t a = g.ld32(edge + 4u);
        if (a != 0 && a != node && g.ld32(a + 0x18u) == 0)
            other = a;
        else
        {
            const uint32_t b = g.ld32(g.ld32(node + 4u + 4u * side) + 8u);
            if (b != 0 && g.ld32(b + 0x18u) == 0)
                other = b;
        }
        if (other == 0)
            continue;
        unlink(g, other, buckets);
        const uint8_t count = static_cast<uint8_t>(g.ld8(other + 0x20u) - 1u);
        g.st8(other + 0x20u, count);
        const uint32_t first = g.ld32(buckets + 4u * count);
        g.st32(other + 0x10u, first);
        if (first != 0)
            g.st32(first + 0x14u, other);
        g.st32(buckets + 4u * g.ld8(other + 0x20u), other);
        g.st32(other + 0x14u, 0);
    }
    return ret(ctx, 3);
}
} // namespace fn_002598a0

// ===== 0x259A38 GrowTriangleStrip (was 00259a38_GrowTriangleStrip.cpp) =====
// 0x259A38 GrowTriangleStrip(strip, tri, user, mode): grows a triangle strip (strip: u16 indices +0, count +4) from
// tri across unused neighbours. Neighbours are tri+4 / +8 / +0xC (the first two are the candidates); "unused" is
// the word +0x1C when mode < 4, else +0x18. Each step takes the first unused candidate next of the current triangle,
// marks it (0x2598A0(next, user, mode); the steps are counted at sp+8 and returned), finds its vertex across from
// the shared edge (edges +4.. as {u16 a, u16 b, owner +4}: the side after the one facing the previous triangle) and
// asks 0x2597F8(next, last index, vertex) for the following triangle. When that one is missing or has no unused
// candidate, another neighbour of next (not the previous one, not that one) is tried; if it is usable and the count
// is even, the index two back is repeated (a swap) and the strip goes on from it, else the strip ends. The vertex is
// appended each step. Registers are mirrored as the original leaves them.
// 0xB0-byte frame: user +0, mode +4, steps +8, ra +0x10, fp +0x20, s7..s0 +0x30..+0xA0.
#include "ps2x_decomp.h"
namespace fn_00259a38 {
PS2X_DECOMP(0x259A38, GrowTriangleStrip, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const auto lw = [&](uint64_t a) { return sx(g.ld32(static_cast<uint32_t>(a))); };
    const uint64_t strip64 = reg64(ctx, 4);
    const uint32_t strip = static_cast<uint32_t>(strip64);
    Frame f(ctx, 0xB0);
    const uint32_t sp = f.at(0);
    uint64_t s[18]; // s0-s7, then fp
    std::memcpy(s, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(s + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xA0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xA8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x20u), s[16]);
    g.st64(f.at(0x28u), s[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x10u), ra);
    g.st32(sp, reg(ctx, 6));
    g.st32(sp + 4u, reg(ctx, 8));
    g.st32(sp + 8u, 0);
    // the registers the original works in
    uint64_t v0 = reg64(ctx, 2), v1 = reg64(ctx, 3), a0 = reg64(ctx, 4), a1 = reg64(ctx, 5), a2 = reg64(ctx, 6);
    const auto load = [&]() {
        v0 = reg64(ctx, 2), v1 = reg64(ctx, 3), a0 = reg64(ctx, 4), a1 = reg64(ctx, 5), a2 = reg64(ctx, 6);
    };
    uint64_t cur = reg64(ctx, 5); // s0
    uint64_t alt = 0;             // s5
    bool lowMode = false;         // s7
    const auto usedFlag = [&]() { return lowMode ? 0x1Cu : 0x18u; };
    // 1 when t is missing or neither candidate of it is unused (a0 / v1 / v0 as the original computes them)
    const auto deadEnd = [&](uint64_t t) -> uint64_t {
        if (t == 0)
            return 1;
        a0 = 0;
        v0 = lw(t + 4u);
        if (v0 != 0)
        {
            v0 = lw(v0 + usedFlag());
            a0 = v0 != 0 ? 0u : 1u;
        }
        v1 = 0;
        v0 = lw(t + 8u);
        if (v0 != 0)
        {
            v0 = lw(v0 + usedFlag());
            v1 = v0 != 0 ? 0u : 1u;
        }
        v0 = sx(static_cast<uint32_t>(a0 + v1));
        return v0 == 0 ? 1u : 0u;
    };
    if (cur != 0)
    {
        do
        {
            v0 = lw(sp + 4u);
            lowMode = static_cast<int64_t>(v0) < 4;
            // the next triangle: the first unused candidate
            uint64_t next = 0, prevSide = ~0ull; // s2, s3
            v1 = lw(cur + 4u);
            if (v1 != 0)
            {
                v0 = lw(v1 + usedFlag());
                if (v0 == 0)
                    next = v1;
            }
            if (next == 0 && (v1 == 0 || v0 != 0))
            {
                v1 = lw(cur + 8u);
                if (v1 != 0)
                {
                    v0 = lw(v1 + usedFlag());
                    next = v0 != 0 ? 0u : v1;
                }
            }
            v0 = lw(sp + 8u);
            if (next == 0)
                break;
            g.st32(sp + 8u, static_cast<uint32_t>(v0) + 1u);
            setReg64(ctx, 4, next);
            setReg64(ctx, 5, lw(sp));
            setReg64(ctx, 6, lw(sp + 4u));
            setReg64(ctx, 2, sx(static_cast<uint32_t>(v0) + 1u));
            call(rdram, ctx, runtime, 0x2598A0u);
            load();
            // which side of next faces cur
            v0 = lw(next + 4u);
            if (cur == v0)
                prevSide = 0;
            else
            {
                v0 = lw(next + 8u);
                if (cur == v0)
                    prevSide = 1;
                else
                {
                    v0 = lw(next + 0xCu);
                    v1 = 2;
                    v0 = cur ^ v0;
                    if (v0 == 0)
                        prevSide = 2;
                }
            }
            const int32_t side = static_cast<int32_t>(static_cast<uint32_t>(prevSide) + 1u) % 3;
            a2 = lw(next + 4u + static_cast<uint32_t>(side) * 4u);
            v1 = lw(a2 + 4u);
            const uint32_t vertex = v1 != next ? g.ld16(static_cast<uint32_t>(a2)) : g.ld16(static_cast<uint32_t>(a2) + 2u);
            v0 = sx(g.ld32(strip + 4u) << 1) ;
            v1 = lw(strip);
            v0 = sx(static_cast<uint32_t>(v0) + static_cast<uint32_t>(v1));
            const uint64_t prev = cur; // s3
            setReg64(ctx, 4, next);
            setReg(ctx, 5, g.ld16(static_cast<uint32_t>(v0) - 2u));
            setReg(ctx, 6, vertex);
            setReg64(ctx, 2, v0);
            setReg64(ctx, 3, v1);
            call(rdram, ctx, runtime, 0x2597F8u);
            load();
            cur = v0;
            a1 = deadEnd(cur);
            if (a1 == 0)
                v0 = lw(strip + 4u);
            else
            {
                // try another neighbour of next
                v0 = lw(next + 4u);
                bool picked = false;
                if (v0 != prev)
                {
                    if (v0 != cur)
                    {
                        alt = v0;
                        picked = true;
                    }
                    else
                        v0 = lw(next + 8u);
                }
                else
                    v0 = lw(next + 8u);
                if (!picked)
                {
                    if (v0 == prev || v0 == cur)
                    {
                        a0 = lw(next + 0xCu);
                        v0 = a0 ^ cur;
                        if (a0 != prev && v0 != 0)
                            alt = a0;
                    }
                    else
                        alt = v0;
                }
                a1 = deadEnd(alt) ? 0u : 1u;
                if (alt == 0)
                    a1 = 0;
                if (a1 == 0)
                {
                    v0 = lw(strip + 4u);
                    cur = 0;
                }
                else
                {
                    // an odd count ends the strip; an even one repeats the index two back (a swap) and goes on from alt
                    v1 = lw(strip + 4u);
                    v0 = v1 & 1u;
                    cur = 0;
                    if (v0 != 0)
                    {
                        v0 = lw(strip);
                        v1 = sx(static_cast<uint32_t>(v1) << 1);
                    }
                    else
                    {
                        a0 = lw(strip);
                        v1 = sx(static_cast<uint32_t>(v1) << 1);
                        cur = alt;
                        v1 = sx(static_cast<uint32_t>(v1) + static_cast<uint32_t>(a0));
                        v0 = g.ld16(static_cast<uint32_t>(v1) - 4u);
                        g.st16(static_cast<uint32_t>(v1), static_cast<uint16_t>(v0));
                        a0 = sx(g.ld32(strip + 4u) + 1u);
                        v0 = lw(strip);
                        v1 = sx(static_cast<uint32_t>(a0) << 1);
                        g.st32(strip + 4u, static_cast<uint32_t>(a0));
                    }
                    v1 = sx(static_cast<uint32_t>(v1) + static_cast<uint32_t>(v0));
                    g.st16(static_cast<uint32_t>(v1), static_cast<uint16_t>(vertex));
                    v0 = sx(g.ld32(strip + 4u) + 1u);
                    g.st32(strip + 4u, static_cast<uint32_t>(v0));
                    continue;
                }
            }
            // append the vertex
            v1 = lw(strip);
            v0 = sx((static_cast<uint32_t>(v0) << 1) + static_cast<uint32_t>(v1));
            g.st16(static_cast<uint32_t>(v0), static_cast<uint16_t>(vertex));
            v1 = sx(g.ld32(strip + 4u) + 1u);
            g.st32(strip + 4u, static_cast<uint32_t>(v1));
        } while (cur != 0);
    }
    v0 = lw(sp + 8u);
    setReg64(ctx, 3, v1);
    setReg64(ctx, 4, a0);
    setReg64(ctx, 5, a1);
    setReg64(ctx, 6, a2);
    std::memcpy(&ctx->r[16], s, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], s + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    setReg64(ctx, 2, v0);
    retVoid(ctx);
}
} // namespace fn_00259a38

// ===== 0x259DC8 StripifyTriangles (was 00259dc8_StripifyTriangles.cpp) =====
// 0x259DC8 StripifyTriangles(tris, count, &strips, tryAll): cuts `count` triangles (0x14 bytes each, the three
// indices first) into strips. 0x259660 builds their adjacency (a face per triangle: its triangle +0, its three
// edges +4/+8/+0xC (each with the faces either side, +4/+8), list links +0x10/+0x14, used +0x18, used while
// trying +0x1C, its count of free neighbours +0x20), and the faces are put in four buckets by that count. Two
// growing index lists come from the engine's pool (0x730FC8+0x118, their buffers (2 count + 2) * 4 bytes from
// +0x108). Until every triangle is used: a face with no free neighbour becomes a strip of its own; else the
// first face of the lowest nonempty bucket starts one. Its first edge is picked from how many free faces each
// edge touches; with tryAll the strip is tried from each of the three edges (0x2598A0 marks the face, 0x259A38
// grows the strip forward, and from the other side into the second list when that edge has free faces) and the
// edge giving the longest strip kept, then built for real. Each strip {indices +0, length +4, capacity +8,
// next +0xC} is pushed on `strips` (the backward part reversed in front, an odd one padded). Last the lists go
// back and 0x259570 frees the adjacency. Returns 1.
// 0x100-byte frame: the buckets +0..+0xC, the adjacency's outputs +0x10 / +0x20, the arguments +0x24..+0x30,
// the edges +0x3C / +0x40, the faces +0x38, the made count at the start +0x34, the best edge +0x44, the try
// +0x48, the best length +0x4C, t5 +0x50, ra +0x60, fp +0x70, s7..s0 +0x80..+0xF0.
#include "ps2x_decomp.h"
namespace fn_00259dc8 {
PS2X_DECOMP(0x259DC8, StripifyTriangles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    Frame f(ctx, 0x100);
    const uint32_t sp = f.at(0);
    g.st32(sp + 0x24u, reg(ctx, 4));
    g.st32(sp + 0x28u, reg(ctx, 5));
    g.st32(sp + 0x30u, reg(ctx, 7));
    g.st32(sp + 0x2Cu, reg(ctx, 6));
    uint64_t s[16], fpSave[2]; // s0-s7, fp
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        const uint32_t at = i == 7 ? 0x80u : 0xF0u - 0x10u * i; // s0..s6 at 0xF0..0x90, s7 at 0x80
        g.st64(f.at(at), s[2 * i]);
        g.st64(f.at(at + 8u), s[2 * i + 1]);
    }
    g.st64(f.at(0x70u), fpSave[0]);
    g.st64(f.at(0x78u), fpSave[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x60u), ra);
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const uint32_t engine = 0x730FC8u;
    const auto pool = [&]() { return g.ld32(engine + g.ld32(0x6B41A8u) + 4u); }; // the free list for the nodes
    const auto alloc = [&](uint32_t size, uint32_t flags) {
        setReg(ctx, 4, size);
        setReg(ctx, 5, flags);
        return static_cast<uint32_t>(fn(g.ld32(engine + 0x108u)));
    };
    const auto poolAlloc = [&](uint32_t flags) {
        setReg(ctx, 4, pool());
        setReg(ctx, 5, flags);
        return static_cast<uint32_t>(fn(g.ld32(engine + 0x118u)));
    };
    const auto poolFree = [&](uint32_t node) {
        setReg(ctx, 5, node);
        setReg(ctx, 4, pool());
        fn(g.ld32(engine + 0x11Cu));
    };
    const auto memcpyCall = [&](uint32_t to, uint32_t from, uint32_t bytes) {
        setReg(ctx, 4, to);
        setReg(ctx, 5, from);
        setReg(ctx, 6, bytes);
        fn(0x1D7F70u);
    };
    const uint32_t tris = g.ld32(sp + 0x24u), count = g.ld32(sp + 0x28u);
    const auto bucket = [&](uint32_t k) { return sp + k * 4u; };
    // the adjacency, and the faces in their buckets
    g.st32(sp + 0x20u, 0);
    for (uint32_t k = 0; k < 6; ++k)
        g.st32(sp + k * 4u, 0);
    g.st32(sp + 0x3Cu, 0);
    setReg(ctx, 4, count);
    setReg(ctx, 5, sp + 0x10u);
    setReg(ctx, 6, sp + 0x20u);
    setReg(ctx, 7, tris);
    g.st32(sp + 0x38u, static_cast<uint32_t>(fn(0x259660u)));
    g.st32(sp + 0x40u, 0);
    const uint32_t faces = g.ld32(sp + 0x38u);
    uint32_t i = 0;
    for (; i < g.ld32(sp + 0x28u) && g.ld32(sp + 0x28u) != 0; ++i)
    {
        const uint32_t face = g.ld32(faces + i * 4u);
        g.st32(face + 0x10u, g.ld32(bucket(g.ld8(face + 0x20u))));
        const uint32_t next = g.ld32(g.ld32(faces + i * 4u) + 0x10u);
        if (next != 0)
            g.st32(next + 0x14u, g.ld32(faces + i * 4u));
        g.st32(bucket(g.ld8(g.ld32(faces + i * 4u) + 0x20u)), g.ld32(faces + i * 4u));
        g.st32(g.ld32(faces + i * 4u) + 0x14u, 0);
    }
    if (i != 0)
        setReg(ctx, 6, faces + i * 4u);
    setReg(ctx, 7, i);
    // the two lists: forward (s4) and backward (s3)
    const uint32_t capacity = count * 2u + 2u;
    const uint32_t fwd = poolAlloc(0x10502u);
    g.st32(fwd + 4u, 0);
    g.st32(fwd + 8u, capacity);
    g.st32(fwd, alloc(capacity << 2, 0x10502u));
    const uint32_t back = poolAlloc(0x10502u);
    g.st32(back + 8u, capacity);
    g.st32(back + 4u, 0);
    g.st32(back, alloc(capacity << 2, 0x10502u));
    const auto pushStrip = [&]() { // a new strip node on the list
        const uint32_t node = poolAlloc(0x30502u);
        const uint32_t head = g.ld32(sp + 0x2Cu);
        g.st32(node + 0xCu, g.ld32(head));
        g.st32(head, node);
        return node;
    };
    // how many of an edge's faces are still free (flag +0x18 used, +0x1C used while trying)
    const auto freeFaces = [&](uint32_t edge, uint32_t flag) {
        uint32_t n = 0;
        for (uint32_t side = 4u; side <= 8u; side += 4u)
        {
            const uint32_t face = g.ld32(edge + side);
            if (face != 0 && g.ld32(face + flag) == 0)
                ++n;
        }
        return n;
    };
    uint32_t made = 0; // s7
    uint32_t lastSingle = 0; // a strip buffer left in a1 by a lone triangle
    bool lastWasSingle = false;
    while (count != 0)
    {
        g.st32(sp + 0x4Cu, 0);
        g.st32(sp + 0x48u, g.ld32(sp + 0x30u) != 0 ? 0u : 3u);
        const uint32_t lone = g.ld32(bucket(0));
        if (lone != 0) // a triangle with no free neighbour: a strip of its own
        {
            const uint32_t index = g.ld32(lone);
            const uint32_t node = pushStrip();
            g.st32(node + 8u, 3);
            g.st32(node + 4u, 3);
            const uint32_t buf = alloc(0xC, 0x30502u);
            g.st32(node, buf);
            const uint32_t tri = tris + index * 0x14u;
            g.st16(buf, g.ld16(tri));
            g.st16(g.ld32(node) + 2u, g.ld16(tri + 2u));
            g.st16(g.ld32(node) + 4u, g.ld16(tri + 4u));
            g.st32(g.ld32(bucket(0)) + 0x18u, 1);
            g.st32(g.ld32(bucket(0)) + 0x1Cu, 1);
            const uint32_t next = g.ld32(g.ld32(bucket(0)) + 0x10u);
            g.st32(bucket(0), next);
            if (next != 0)
                g.st32(next + 0x14u, 0);
            lastSingle = g.ld32(node);
            lastWasSingle = true;
            ++made;
        }
        else
        {
            lastWasSingle = false;
            uint32_t b = 1;
            while (g.ld32(bucket(b)) == 0)
                ++b;
            const uint32_t t5 = b << 2;
            const uint32_t face = g.ld32(sp + t5);
            const uint32_t e1 = g.ld32(face + 4u), e2 = g.ld32(face + 8u), e3 = g.ld32(face + 0xCu);
            // the first edge
            uint32_t start;
            if (freeFaces(e3, 0x18u) >= 2 && freeFaces(e2, 0x18u) >= 2)
                start = 1;
            else if (freeFaces(e1, 0x18u) >= 2 && freeFaces(e3, 0x18u) >= 2)
                start = 2;
            else if (freeFaces(e2, 0x18u) >= 2 && freeFaces(e1, 0x18u) >= 2)
                start = 0;
            else if (freeFaces(e2, 0x18u) < freeFaces(e1, 0x18u))
                start = freeFaces(e3, 0x18u) < freeFaces(e1, 0x18u) ? 2u : 1u;
            else
                start = (freeFaces(e3, 0x18u) < freeFaces(e2, 0x18u)) ? 0u : 1u;
            const uint32_t first = start; // s6
            g.st32(sp + 0x34u, made);
            g.st32(sp + 0x44u, first);
            bool trying;
            do
            {
                const uint32_t attempt = g.ld32(sp + 0x48u);
                const uint32_t nextAttempt = attempt + 1u; // s1
                const uint32_t restart = g.ld32(sp + 0x34u) + 1u;
                for (uint32_t k = 0; k < g.ld32(sp + 0x28u) && g.ld32(sp + 0x28u) != 0; ++k)
                {
                    const uint32_t fk = g.ld32(faces + k * 4u);
                    g.st32(fk + 0x1Cu, g.ld32(fk + 0x18u));
                }
                g.st32(sp + 0x48u, nextAttempt);
                uint32_t edge; // s0
                if (attempt == 1u)
                    edge = (first + 1u) % 3u;
                else if (static_cast<int32_t>(attempt) < 2)
                    edge = attempt == 0 ? first % 3u : g.ld32(sp + 0x44u);
                else if (attempt == 2u)
                    edge = (first + 2u) % 3u;
                else
                    edge = g.ld32(sp + 0x44u);
                const uint32_t fc = g.ld32(sp + t5);
                if (edge == 1u)
                {
                    g.st32(sp + 0x40u, g.ld32(fc + 8u));
                    g.st32(sp + 0x3Cu, g.ld32(fc + 0xCu));
                }
                else if (edge == 0u)
                {
                    g.st32(sp + 0x40u, g.ld32(fc + 4u));
                    g.st32(sp + 0x3Cu, g.ld32(fc + 8u));
                }
                else if (edge == 2u)
                {
                    g.st32(sp + 0x40u, g.ld32(fc + 0xCu));
                    g.st32(sp + 0x3Cu, g.ld32(fc + 4u));
                }
                made = restart;
                trying = static_cast<int32_t>(nextAttempt) < 4;
                // the strip starts with the face's triangle turned to that edge
                const uint32_t tri = tris + g.ld32(g.ld32(sp + t5)) * 0x14u;
                const uint32_t i0 = tri + (edge % 3u) * 2u, i1 = tri + ((edge + 1u) % 3u) * 2u, i2 = tri + ((edge + 2u) % 3u) * 2u;
                const uint32_t buf = g.ld32(fwd);
                g.st16(buf, g.ld16(i0));
                g.st16(g.ld32(fwd) + 2u, g.ld16(i1));
                g.st16(g.ld32(fwd) + 4u, g.ld16(i2));
                g.st32(fwd + 4u, 3);
                const uint64_t t5Full[2] = {sx(t5), [&] { uint64_t w[2]; std::memcpy(w, &ctx->r[13], 16); return w[1]; }()};
                setReg(ctx, 4, g.ld32(sp + t5));
                setReg(ctx, 5, sp);
                setReg(ctx, 6, nextAttempt);
                setReg(ctx, 7, i1);
                setReg(ctx, 8, ((edge + 2u) % 3u) * 2u);
                setReg(ctx, 9, edge + 2u);
                setReg(ctx, 10, 0x14);
                setReg(ctx, 11, buf);
                setReg64(ctx, 13, t5Full[0]);
                g.st64(sp + 0x50u, t5Full[0]);
                g.st64(sp + 0x58u, t5Full[1]);
                fn(0x2598A0u); // the face is used
                setReg(ctx, 4, fwd);
                setReg(ctx, 5, g.ld32(sp + 0x3Cu));
                setReg(ctx, 6, sp);
                setReg(ctx, 7, tris);
                setReg(ctx, 8, nextAttempt);
                made += static_cast<uint32_t>(fn(0x259A38u)); // forward
                std::memcpy(&ctx->r[13], t5Full, 16);
                const uint32_t other = g.ld32(sp + 0x40u);
                const bool backward = freeFaces(other, trying ? 0x1Cu : 0x18u) != 0;
                setReg(ctx, 8, nextAttempt);
                if (backward)
                {
                    // the other way: the first two indices swapped, grown into the second list
                    const uint32_t bbuf = g.ld32(back);
                    g.st16(bbuf, g.ld16(g.ld32(fwd) + 2u));
                    g.st16(g.ld32(back) + 2u, g.ld16(g.ld32(fwd)));
                    g.st32(back + 4u, 2);
                    setReg(ctx, 4, back);
                    setReg(ctx, 5, g.ld32(sp + 0x40u));
                    setReg(ctx, 6, sp);
                    setReg(ctx, 7, tris);
                    setReg(ctx, 9, g.ld32(back));
                    setReg(ctx, 10, g.ld32(back));
                    g.st64(sp + 0x50u, t5Full[0]);
                    g.st64(sp + 0x58u, t5Full[1]);
                    made += static_cast<uint32_t>(fn(0x259A38u));
                    std::memcpy(&ctx->r[13], t5Full, 16);
                    const uint32_t len = g.ld32(back + 4u);
                    if (len & 1u) // keep the winding: pad an odd backward part
                    {
                        const uint32_t at = g.ld32(back) + len * 2u;
                        g.st16(at, g.ld16(at - 4u));
                        g.st32(back + 4u, g.ld32(back + 4u) + 1u);
                    }
                }
                if (g.ld32(sp + 0x4Cu) < made)
                {
                    g.st32(sp + 0x44u, edge);
                    g.st32(sp + 0x4Cu, made);
                }
                if (trying)
                    continue;
                // built for real: the strip node
                const uint32_t node = pushStrip();
                if (backward)
                {
                    g.st32(node + 4u, 0);
                    const uint32_t total = g.ld32(fwd + 4u) + g.ld32(back + 4u) - 2u;
                    g.st32(node + 8u, total);
                    g.st32(node, alloc(total << 2, 0x30502u));
                    // the backward part reversed (down to its third index), then the forward part
                    while (g.ld32(back + 4u) >= 3u)
                    {
                        const uint32_t len = g.ld32(back + 4u);
                        g.st16(g.ld32(node) + g.ld32(node + 4u) * 2u, g.ld16(g.ld32(back) + len * 2u - 2u));
                        g.st32(node + 4u, g.ld32(node + 4u) + 1u);
                        g.st32(back + 4u, len - 1u);
                    }
                    memcpyCall(g.ld32(node) + g.ld32(node + 4u) * 2u, g.ld32(fwd), g.ld32(fwd + 4u) << 2);
                    g.st32(node + 4u, g.ld32(node + 8u));
                }
                else
                {
                    g.st32(node + 8u, g.ld32(fwd + 4u));
                    g.st32(node + 4u, g.ld32(fwd + 4u));
                    g.st32(node, alloc(g.ld32(fwd + 4u) << 2, 0x30502u));
                    memcpyCall(g.ld32(node), g.ld32(fwd), g.ld32(fwd + 4u) << 2);
                }
            } while (trying);
        }
        if (!(made < g.ld32(sp + 0x28u)))
            break;
    }
    // the lists go back, then the adjacency
    if (lastWasSingle)
        setReg(ctx, 5, lastSingle);
    setReg(ctx, 4, g.ld32(back));
    fn(g.ld32(engine + 0x10Cu));
    g.st32(back, 0);
    poolFree(back);
    setReg(ctx, 4, g.ld32(fwd));
    fn(g.ld32(engine + 0x10Cu));
    g.st32(fwd, 0);
    poolFree(fwd);
    setReg(ctx, 4, g.ld32(sp + 0x28u));
    setReg(ctx, 5, sp + 0x10u);
    setReg(ctx, 6, g.ld32(sp + 0x20u));
    setReg(ctx, 7, g.ld32(sp + 0x38u));
    fn(0x259570u);
    std::memcpy(&ctx->r[16], s, sizeof s);
    std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
    setReg64(ctx, 31, ra);
    setReg64(ctx, 2, 1);
    retVoid(ctx);
}
} // namespace fn_00259dc8

// ===== 0x25A8E0 TriStripJoin25A8E0 (was 0025a8e0_TriStripJoin25A8E0.cpp) =====
// 0x25A8E0 TriStripJoin25A8E0(list, keepWinding) (RenderWare tristrip builder): joins the strips of *list (each
// {+0 u16 indices, +4 count, +0xC next}) into one new strip from the free list (module offset at 0x6B41A8, the alloc
// hook 0x7310E0, hint 0x30502) with an index array of 4 * (sum of counts + 6 per strip) bytes (malloc). The first strip
// is copied; then, again and again, the first remaining strip that starts with the last index is taken (on an odd count
// with keepWinding that index is first doubled), else the first that starts with the index before it (that index goes
// in; on an even count with keepWinding, the start is put in twice, else the count only counts it once), else the head
// strip with a degenerate join (the last index repeated, then its start; once more with an odd count and keepWinding).
// The taken strip is appended whole, its indices are freed (free hook 0x7310D4) and it goes back to the free list
// (0x7310E4) after being unlinked. *list becomes the new strip (next 0). Returns 1, or 0 for an empty list.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_0025a8e0 {
PS2X_DECOMP(0x25A8E0, TriStripJoin25A8E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    static const uint32_t kAt[8] = {0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20, 0x10}; // s0-s7
    for (int i = 0; i < 8; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t v)
    {
        for (int i = 0; i < 8; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        ret(ctx, v);
    };

    const uint32_t list = reg(ctx, 4);
    const bool keepWinding = reg64(ctx, 5) != 0;
    if (g.ld32(list) == 0)
        return finish(0);
    using namespace rw_engine;
    auto module = [&]() { return g.ld32(0x6B41A8u) + kGlobals; };
    setReg(ctx, 3, kGlobals);
    const uint32_t out = call(rdram, ctx, runtime, g.ld32(kFreeListAlloc), {g.ld32(module() + 4u), 0x30502u});
    g.st32(out + 4u, 0);
    g.st32(out + 8u, 0);
    for (uint32_t s = g.ld32(list); s != 0; s = g.ld32(s + 0xCu))
        g.st32(out + 8u, g.ld32(out + 8u) + 6u + g.ld32(s + 4u));
    g.st32(out, call(rdram, ctx, runtime, g.ld32(kMalloc), {g.ld32(out + 8u) << 2, 0x30502u}));

    // out's index i, read and written as the game does (base and count are re-read every time)
    auto count = [&]() { return g.ld32(out + 4u); };
    auto at = [&](int32_t i) { return g.ld32(out) + (count() << 1) + static_cast<uint32_t>(i * 2); };
    auto append = [&](uint32_t strip) // the whole strip onto the end; a1 / a2 end as the copy loop leaves them
    {
        uint32_t i = 0;
        if (g.ld32(strip + 4u) != 0)
            do
            {
                const uint16_t index = g.ld16(g.ld32(strip) + (i << 1));
                ++i;
                g.st16(g.ld32(out) + (count() << 1), index);
                g.st32(out + 4u, count() + 1u);
                setReg(ctx, 5, index);
            } while (i < g.ld32(strip + 4u));
        setReg(ctx, 6, i);
    };

    uint32_t head = g.ld32(list);
    append(head);
    call(rdram, ctx, runtime, g.ld32(kFree), {g.ld32(head)});
    g.st32(head, 0);
    {
        const uint32_t old = head;
        head = g.ld32(old + 0xCu);
        setReg(ctx, 5, old);
        call(rdram, ctx, runtime, g.ld32(kFreeListFree), {g.ld32(module() + 4u)});
    }
    while (head != 0)
    {
        uint32_t s = head;
        bool found = false;
        // a strip that starts with the last index
        for (; s != 0; s = g.ld32(s + 0xCu))
        {
            const uint32_t n = count();
            setReg(ctx, 5, n & 1u);
            if (g.ld16(at(-1)) == g.ld16(g.ld32(s)))
            {
                if ((n & 1u) != 0 && keepWinding)
                {
                    g.st16(at(0), g.ld16(g.ld32(s)));
                    g.st32(out + 4u, count() + 1u);
                }
                found = true;
                break;
            }
        }
        if (!found) // a strip that starts with the index before the last
            for (s = head; s != 0; s = g.ld32(s + 0xCu))
            {
                const uint32_t n = count();
                setReg(ctx, 5, n & 1u);
                const uint16_t first = g.ld16(g.ld32(s));
                if (g.ld16(at(-2)) == first)
                {
                    g.st16(at(0), first);
                    if ((n & 1u) == 0 && keepWinding)
                    {
                        setReg(ctx, 5, g.ld32(out));
                        g.st16(at(1), g.ld16(g.ld32(s)));
                        g.st32(out + 4u, count() + 2u);
                    }
                    else
                        g.st32(out + 4u, count() + 1u);
                    found = true;
                    break;
                }
            }
        if (!found) // the head strip, joined with degenerate triangles
        {
            s = head;
            const bool three = (count() & 1u) != 0 && keepWinding;
            g.st16(at(0), g.ld16(at(-1)));
            g.st16(at(1), g.ld16(g.ld32(head)));
            if (three)
                g.st16(at(2), g.ld16(g.ld32(head)));
            setReg(ctx, 5, g.ld32(out));
            g.st32(out + 4u, count() + (three ? 3u : 2u));
        }
        append(s);
        call(rdram, ctx, runtime, g.ld32(kFree), {g.ld32(s)});
        g.st32(s, 0);
        if (s == head)
        {
            head = g.ld32(head + 0xCu);
            setReg(ctx, 5, s);
            call(rdram, ctx, runtime, g.ld32(kFreeListFree), {g.ld32(module() + 4u)});
        }
        else
        {
            const uint32_t next = g.ld32(s + 0xCu);
            uint32_t prev = head;
            if (g.ld32(prev + 0xCu) != s)
                do
                    prev = g.ld32(prev + 0xCu);
                while (g.ld32(prev + 0xCu) != s);
            g.st32(prev + 0xCu, next);
            setReg(ctx, 5, s);
            call(rdram, ctx, runtime, g.ld32(kFreeListFree), {g.ld32(module() + 4u)});
        }
    }
    g.st32(list, out);
    g.st32(out + 0xCu, 0);
    finish(1);
}
} // namespace fn_0025a8e0

// ===== 0x25AD00 BuildTriStripMesh (was 0025ad00_BuildTriStripMesh.cpp) =====
// 0x25AD00 BuildTriStripMesh(geometry, stripArg, joinArg): builds a geometry's triangle-strip mesh. The triangles
// (geometry+8, 0x14 each, count +4) are sorted by material (+8) through pointers (0x315650 with 0x259070) and cut
// into runs of one material {start/count, material} (0xC each). Each run's triangles are copied out and handed to
// the stripifier 0x259DC8(tris, count, &strips, stripArg) and 0x25A8E0(&strips, joinArg); each resulting strip
// {indices +0, length +4, next +0xC} becomes a record {indices (following it), length, material} (the strip nodes
// themselves are freed, then returned to the free list 0x24C310 made for them). Last the mesh: 0x2586E8(0x10 +
// 0xC per strip + 2 per index) {1, strip count (u16), the engine counter (u16, then +1), total indices, 0}, then
// the strip headers and their indices. Memory comes from the engine's allocator (0x730FC8+0x108, flags 0x10502 /
// 0x1010502) and goes back with its free (+0x10C). Returns the mesh, or 0 when the first allocation fails.
// 0xC0-byte frame: the strip list +0, the arguments +4 / +8, the sorted pointers +0xC, the strip count +0x10, the
// strip records +0x14, ra +0x20, fp +0x30, s7..s0 +0x40..+0xB0.
#include "ps2x_decomp.h"
namespace fn_0025ad00 {
PS2X_DECOMP(0x25AD00, BuildTriStripMesh, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint32_t geo = reg(ctx, 4);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    uint64_t s[16], fpSave[2]; // s0-s7, fp
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xB0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xB8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x30u), fpSave[0]);
    g.st64(f.at(0x38u), fpSave[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x20u), ra);
    g.st32(sp + 4u, reg(ctx, 5));
    g.st32(sp + 8u, reg(ctx, 6));
    g.st32(sp + 0x10u, 0);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const uint32_t engine = 0x730FC8u;
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto alloc = [&](uint32_t size, uint32_t flags) {
        setReg(ctx, 4, size);
        setReg(ctx, 5, flags);
        return static_cast<uint32_t>(fn(g.ld32(engine + 0x108u)));
    };
    const auto release = [&](uint32_t p) {
        setReg(ctx, 4, p);
        fn(g.ld32(engine + 0x10Cu));
    };
    const auto slot = [&]() { return engine + g.ld32(0x6B41A8u); }; // the engine's per-module block
    // the triangle pointers, sorted by material
    const uint32_t sorted = alloc(g.ld32(geo + 4u) << 2, 0x10502u);
    g.st32(sp + 0xCu, sorted);
    if (reg64(ctx, 2) == 0)
        return finish(0);
    for (uint32_t i = 0; i < g.ld32(geo + 4u); ++i)
        g.st32(sorted + i * 4u, g.ld32(geo + 8u) + i * 0x14u);
    setReg(ctx, 4, sorted);
    setReg(ctx, 5, g.ld32(geo + 4u));
    setReg(ctx, 6, 4);
    setReg(ctx, 7, 0x259070u);
    fn(0x315650u);
    // the runs of one material
    uint32_t runs = 1; // s7
    const uint32_t n = g.ld32(geo + 4u);
    setReg(ctx, 8, 0x730000u);
    if (n >= 2)
    {
        uint32_t mat = g.ld32(g.ld32(sorted) + 8u);
        setReg(ctx, 7, sorted);
        for (uint32_t i = 1; i < n; ++i)
        {
            const uint32_t m = g.ld32(g.ld32(sorted + i * 4u) + 8u);
            if (m != mat)
            {
                mat = m;
                ++runs;
            }
        }
    }
    const uint32_t records = alloc(runs << 2, 0x1010502u);
    g.st32(sp + 0x14u, records);
    const uint64_t runBytes = static_cast<uint64_t>(runs) * 0xCu;
    ctx->lo = sx(static_cast<uint32_t>(runBytes));
    ctx->hi = 0;
    const uint32_t runList = alloc(static_cast<uint32_t>(runBytes), 0x10502u); // s6
    runs = 1;
    g.st32(runList + 4u, 0);
    g.st32(runList + 8u, g.ld32(g.ld32(sorted) + 8u));
    g.st32(runList, 0);
    if (g.ld32(geo + 4u) >= 2)
    {
        uint32_t r = runList;
        for (uint32_t i = 0; i < g.ld32(geo + 4u) - 1u; ++i)
        {
            const uint32_t cur = g.ld32(g.ld32(sorted + i * 4u) + 8u), next = g.ld32(g.ld32(sorted + i * 4u + 4u) + 8u);
            if (cur == next)
                continue;
            ++runs;
            g.st32(r + 0x14u, next);
            g.st32(r + 0x10u, i + 1u);
            g.st32(r + 0xCu, 0);
            g.st32(r + 4u, i - (g.ld32(r + 4u) - 1u)); // the start becomes the count
            r += 0xCu;
        }
    }
    const uint32_t last = runList + runs * 0xCu - 0xCu;
    ctx->lo = sx(runs * 0xCu);
    g.st32(last + 4u, g.ld32(geo + 4u) - g.ld32(last + 4u));
    // the free list for the strip nodes
    const uint32_t tris = g.ld32(geo + 4u);
    ctx->lo = sx(tris / 10u);
    ctx->hi = sx(tris % 10u);
    setReg(ctx, 4, 0x10);
    setReg(ctx, 5, tris / 10u + 5u);
    setReg(ctx, 6, 4);
    setReg(ctx, 7, 0x10502u);
    setReg(ctx, 8, 0xA);
    fn(0x24C310u);
    g.st32(sp, 0);
    g.st32(slot() + 4u, reg(ctx, 2));
    uint32_t src = sorted; // s5
    for (uint32_t k = 0; k < runs; ++k)
    {
        const uint32_t run = runList + k * 0xCu;
        const uint32_t count = g.ld32(run + 4u);
        ctx->lo = sx(count * 0x14u);
        const uint32_t copy = alloc(count * 0x14u, 0x10502u); // s3
        // this run's triangles, copied out
        for (uint32_t i = 0; i < g.ld32(run + 4u); ++i)
        {
            const uint32_t t = g.ld32(src);
            src += 4u;
            const uint32_t to = copy + i * 0x14u;
            const uint64_t w0 = g.ld64(t), w1 = g.ld64(t + 8u);
            const uint32_t w2 = g.ld32(t + 0x10u);
            g.st64(to, w0);
            g.st64(to + 8u, w1);
            g.st32(to + 0x10u, w2);
            setReg64(ctx, 5, w0);
            setReg64(ctx, 7, w1);
            setReg(ctx, 8, w2);
        }
        setReg(ctx, 4, copy);
        setReg(ctx, 5, g.ld32(run + 4u));
        setReg(ctx, 6, sp);
        setReg(ctx, 7, g.ld32(sp + 4u));
        fn(0x259DC8u);
        setReg(ctx, 4, sp);
        setReg(ctx, 5, g.ld32(sp + 8u));
        fn(0x25A8E0u);
        // each strip becomes a record
        for (uint32_t node = g.ld32(sp); node != 0; node = g.ld32(node + 0xCu))
        {
            const uint32_t rec = alloc((g.ld32(node + 4u) << 1) + 0xCu, 0x10502u);
            const uint32_t total = g.ld32(sp + 0x10u);
            g.st32(rec + 8u, g.ld32(run + 8u));
            g.st32(rec, rec + 0xCu);
            g.st32(rec + 4u, g.ld32(node + 4u));
            uint32_t i = 0;
            for (; i < g.ld32(rec + 4u); ++i)
                g.st16(g.ld32(rec) + i * 2u, g.ld16(g.ld32(node) + i * 2u));
            setReg(ctx, 5, g.ld32(sp + 0x14u));
            setReg(ctx, 6, i);
            setReg(ctx, 7, total << 2);
            setReg(ctx, 8, (total + 1u) & 0xFFFFu);
            g.st32(sp + 0x10u, (total + 1u) & 0xFFFFu);
            g.st32(g.ld32(sp + 0x14u) + (total << 2), rec);
        }
        // the strip nodes go back
        setReg(ctx, 7, 0x730000u);
        while (g.ld32(sp) != 0)
        {
            const uint32_t node = g.ld32(sp);
            g.st32(sp, g.ld32(node + 0xCu));
            release(g.ld32(node));
            g.st32(node, 0);
            setReg(ctx, 5, node);
            setReg(ctx, 4, g.ld32(slot() + 4u));
            fn(g.ld32(engine + 0x11Cu));
        }
        setReg(ctx, 8, engine);
        release(copy);
    }
    setReg(ctx, 9, 0x730000u);
    setReg(ctx, 4, g.ld32(slot() + 4u));
    fn(0x24C418u);
    g.st32(slot() + 4u, 0);
    // the mesh
    uint32_t indices = 0, size = 0x10u; // s5, a1
    setReg(ctx, 5, size);
    for (uint32_t i = 0; i < g.ld32(sp + 0x10u); ++i)
    {
        const uint32_t len = g.ld32(g.ld32(g.ld32(sp + 0x14u) + i * 4u) + 4u);
        indices += len;
        size += 0xCu + (len << 1);
        setReg(ctx, 6, g.ld32(sp + 0x14u) + (i + 1u) * 4u);
        setReg(ctx, 5, size);
        setReg(ctx, 3, len << 1);
        setReg(ctx, 4, i + 1u < g.ld32(sp + 0x10u) ? 1u : 0u);
    }
    setReg(ctx, 4, size);
    const uint64_t mesh64 = fn(0x2586E8u);
    const uint32_t mesh = static_cast<uint32_t>(mesh64);
    const uint32_t strips = g.ld32(sp + 0x10u);
    setReg(ctx, 5, engine);
    g.st16(mesh + 4u, static_cast<uint16_t>(strips));
    g.st32(mesh, 1);
    uint32_t header = mesh + 0x10u, data = header + strips * 0xCu;
    g.st32(mesh + 8u, indices);
    g.st16(mesh + 6u, g.ld16(slot()));
    g.st32(mesh + 0xCu, 0);
    g.st16(slot(), static_cast<uint16_t>(g.ld16(slot()) + 1u));
    setReg(ctx, 7, strips);
    for (uint32_t i = 0; i < strips; ++i)
    {
        const uint32_t at = g.ld32(sp + 0x14u) + i * 4u;
        g.st32(header, data);
        g.st32(header + 4u, g.ld32(g.ld32(at) + 4u));
        g.st32(header + 8u, g.ld32(g.ld32(at) + 8u));
        setReg(ctx, 4, data);
        setReg(ctx, 5, g.ld32(g.ld32(at)));
        setReg(ctx, 6, g.ld32(g.ld32(at) + 4u) << 1);
        fn(0x1D7F70u); // memcpy
        const uint32_t len = g.ld32(header + 4u);
        header += 0xCu;
        data += len << 1;
        release(g.ld32(at));
        g.st32(at, 0);
        setReg(ctx, 8, g.ld32(sp + 0x10u));
    }
    setReg(ctx, 9, 0x730000u);
    release(g.ld32(sp + 0xCu));
    release(g.ld32(sp + 0x14u));
    release(runList);
    finish(mesh64);
}
} // namespace fn_0025ad00

// ===== 0x25B370 BuildTriStripMeshOnce (was 0025b370_BuildTriStripMeshOnce.cpp) =====
// 0x25B370 BuildTriStripMeshOnce(mesh): BuildTriStripMesh 0x25AD00(mesh, 0, 1); returns what that returns.
// 0x10-byte frame: ra +0. Reached only through a pointer; its funcs2 entry 0x25B320 starts with twenty dead
// instructions of the functions before.
#include "ps2x_decomp.h"
namespace fn_0025b370 {
PS2X_DECOMP(0x25B370, BuildTriStripMeshOnce, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x25AD00u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_0025b370

// ===== 0x25B3B0 GetWorldPluginSizes (was 0025b3b0_GetWorldPluginSizes.cpp) =====
// 0x25B3B0 GetWorldPluginSizes(first, second): stores the words at 0x5C1278 and 0x5C127C through the pointers that
// are not NULL. Returns 1.
#include "ps2x_decomp.h"
namespace fn_0025b3b0 {
PS2X_DECOMP(0x25B3B0, GetWorldPluginSizes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t first = reg64(ctx, 4), second = reg64(ctx, 5);
    setReg(ctx, 2, 0x5C0000u);
    if (first != 0)
    {
        setReg(ctx, 3, g.ld32(0x5C1278u));
        g.st32(static_cast<uint32_t>(first), g.ld32(0x5C1278u));
    }
    if (second != 0)
    {
        setReg(ctx, 3, g.ld32(0x5C127Cu));
        g.st32(static_cast<uint32_t>(second), g.ld32(0x5C127Cu));
    }
    return ret(ctx, 1);
}
} // namespace fn_0025b3b0

// ===== 0x25B3D8 BuildSortedMesh (was 0025b3d8_BuildSortedMesh.cpp) =====
// 0x25B3D8 BuildSortedMesh(geometry): builds a mesh from the geometry's triangles (+4 the count, +8 the array of 0x14-
// byte triangles: indices +0 / +2 / +4, the material +8). A table of pointers to them (from the allocator at
// 0x7310D0, hint 0x10502) is sorted with qsort 0x315650(table, count, 4, CompareDrawItems 0x259070); the materials in
// a row are counted, and the mesh (0x2586E8(materials * 0xC + count * 6 + 0x10)) gets +0 = 0, the half +4 = the
// material count, +6 = the half at (word 0x6B41A8) + 0x730FC8 (which then goes up by one), +8 = count * 3, +0xC = 0,
// one {indices, count, material} entry per material at +0x10 and the indices after them (+0x10 points there). Then
// 0x258BC0(mesh, ReorderTriangles 0x2591C8, 0) and the table is freed (0x7310D4).
// Returns the mesh, or 0 when either block is missing (error 0x80000013 with the size: 0x24A120, then 0x24A068 with
// {2, that} on the frame; a missing mesh frees the table first). 0x80-byte frame: the error +0, ra +0x10, s5..s0
// +0x20..+0x70. Reached only through a pointer.
#include "ps2x_decomp.h"
namespace fn_0025b3d8 {
PS2X_DECOMP(0x25B3D8, BuildSortedMesh, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t geoReg = reg64(ctx, 4);
    Frame f(ctx, 0x80);
    const uint32_t sp = f.at(0);
    uint64_t saved[12]; // s0-s5
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[6] = {0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0..s5
    for (int i = 0; i < 6; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x10u, reg64(ctx, 31));
    const uint32_t geo = static_cast<uint32_t>(geoReg), heap = 0x730FC8u;
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        for (int i = 0; i < 6; ++i)
        {
            saved[2 * i] = g.ld64(sp + slotOf[i]);
            saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
        }
        std::memcpy(&ctx->r[16], saved, sizeof saved);
        setReg64(ctx, 31, g.ld64(sp + 0x10u));
        retVoid(ctx);
    };
    const auto fail = [&](uint32_t size) {
        g.st32(sp, 2);
        setReg(ctx, 4, 0x80000013u);
        setReg(ctx, 5, size);
        call(rdram, ctx, runtime, 0x24A120u);
        g.st32(sp + 4u, reg(ctx, 2));
        setReg64(ctx, 4, reg64(ctx, 29));
        call(rdram, ctx, runtime, 0x24A068u);
        finish(0);
    };
    setReg(ctx, 4, g.ld32(geo + 4u) << 2);
    setReg(ctx, 5, 0x10502u);
    call(rdram, ctx, runtime, g.ld32(heap + 0x108u));
    const uint32_t table = reg(ctx, 2);
    if (table == 0)
        return fail(g.ld32(geo + 4u) << 2);
    uint32_t i = 0;
    for (; i < g.ld32(geo + 4u); ++i)
        g.st32(table + i * 4u, g.ld32(geo + 8u) + i * 0x14u);
    setReg(ctx, 4, table);
    setReg(ctx, 5, g.ld32(geo + 4u));
    setReg(ctx, 6, 4);
    setReg(ctx, 7, 0x259070u);
    setReg(ctx, 8, i);
    call(rdram, ctx, runtime, 0x315650u);
    const uint32_t count = g.ld32(geo + 4u);
    uint32_t materials = 1;
    if (count >= 2u)
    {
        uint32_t material = g.ld32(g.ld32(table) + 8u), k = 1;
        for (; k < count; ++k)
        {
            const uint32_t m = g.ld32(g.ld32(table + k * 4u) + 8u);
            if (m != material)
            {
                material = m;
                ++materials;
            }
        }
        setReg(ctx, 5, material);
        setReg(ctx, 8, k);
    }
    setReg(ctx, 6, materials);
    const uint32_t entriesBytes = materials * 0xCu;
    const uint32_t size = entriesBytes + (g.ld32(geo + 4u) * 6u + 0x10u);
    setReg(ctx, 4, size);
    call(rdram, ctx, runtime, 0x2586E8u);
    const uint64_t meshReg = reg64(ctx, 2);
    const uint32_t mesh = static_cast<uint32_t>(meshReg);
    const auto release = [&]() {
        setReg(ctx, 4, table);
        call(rdram, ctx, runtime, g.ld32(heap + 0x10Cu));
    };
    if (mesh == 0)
    {
        release();
        return fail(size);
    }
    g.st32(mesh, 0);
    g.st16(mesh + 4u, 1);
    uint32_t entry = mesh + 0x10u, out = entry + entriesBytes, at = table;
    const uint32_t counter = g.ld32(0x6B41A8u) + heap;
    const uint32_t serial = g.ld16(counter);
    g.st32(mesh + 0xCu, 0);
    g.st16(mesh + 6u, serial);
    g.st32(mesh + 8u, g.ld32(geo + 4u) * 3u);
    {
        const uint32_t c = g.ld32(0x6B41A8u) + heap;
        g.st16(c, g.ld16(c) + 1u);
    }
    g.st32(entry + 4u, 0);
    g.st32(entry + 8u, g.ld32(g.ld32(table) + 8u));
    g.st32(mesh + 0x10u, out);
    uint32_t done = 0;
    do
    {
        if (g.ld32(g.ld32(at) + 8u) != g.ld32(entry + 8u))
        {
            entry += 0xCu;
            g.st32(entry + 4u, 0);
            const uint32_t m = g.ld32(g.ld32(at) + 8u);
            g.st32(entry, out);
            g.st32(entry + 8u, m);
            g.st16(mesh + 4u, g.ld16(mesh + 4u) + 1u);
        }
        ++done;
        for (uint32_t k = 0; k < 3u; ++k)
        {
            g.st16(out, g.ld16(g.ld32(at) + k * 2u));
            out += 2u;
        }
        at += 4u;
        g.st32(entry + 4u, g.ld32(entry + 4u) + 3u);
    } while (done < g.ld32(geo + 4u));
    setReg64(ctx, 4, meshReg);
    setReg(ctx, 5, 0x2591C8u);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, entry);
    setReg(ctx, 8, done);
    setReg(ctx, 9, at);
    call(rdram, ctx, runtime, 0x258BC0u);
    release();
    finish(meshReg);
}
} // namespace fn_0025b3d8

// ===== 0x25B698 StreamWorldObject (was 0025b698_StreamWorldObject.cpp) =====
// 0x25B698 StreamWorldObject(obj, flags): NULL obj returns 0. An object with nothing at +4 just gets 0x258930(obj)
// and returns 0x5C1268. Otherwise calls the handler (flags bit 0 set: the word at 0x5C1278 with the word at 0x5C127C;
// clear: 0x25B3D8 with 0) as handler(obj, that value); if it returns non-zero, calls 0x258930(obj) and returns the
// handler's result, else 0.
#include "ps2x_decomp.h"
namespace fn_0025b698 {
PS2X_DECOMP(0x25B698, StreamWorldObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 3, 0);
    if (obj == 0)
        return ret(ctx, 0);
    if (g.ld32(obj + 4) == 0)
    {
        call(rdram, ctx, runtime, 0x258930u);
        return ret(ctx, 0x5C1268);
    }
    uint32_t handler, value;
    if ((arg(ctx, 1) & 1) != 0)
    {
        value = g.ld32(0x5C127Cu);
        handler = g.ld32(0x5C1278u);
    }
    else
    {
        value = 0;
        handler = 0x25B3D8u;
    }
    setReg(ctx, 3, value);
    setReg(ctx, 2, handler);
    call(rdram, ctx, runtime, handler, {obj, value});
    const uint64_t result = reg64(ctx, 2);
    if (result == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x258930u, {obj});
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025b698

// ===== 0x25B738 IncCount3FDC (was 0025b738_IncCount3FDC.cpp) =====
// 0x25B738 IncCount3FDC(a0): 0x6B3FDC += 1; returns a0.
#include "ps2x_decomp.h"
namespace fn_0025b738 {
PS2X_DECOMP(0x25B738, IncCount3FDC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = g.ld32(0x6B3FDCu) + 1u;
    setReg(ctx, 3, n);
    g.st32(0x6B3FDCu, n);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns a0 (the whole register)
    retVoid(ctx);
}
} // namespace fn_0025b738

// ===== 0x25B758 DecCount3FDC (was 0025b758_DecCount3FDC.cpp) =====
// 0x25B758 DecCount3FDC(a0): 0x6B3FDC -= 1; returns a0.
#include "ps2x_decomp.h"
namespace fn_0025b758 {
PS2X_DECOMP(0x25B758, DecCount3FDC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = g.ld32(0x6B3FDCu) - 1u;
    setReg(ctx, 3, n);
    g.st32(0x6B3FDCu, n);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns a0 (the whole register)
    retVoid(ctx);
}
} // namespace fn_0025b758

// ===== 0x25B778 CallCurrentWorldHandler68 (was 0025b778_CallCurrentWorldHandler68.cpp) =====
// 0x25B778 CallCurrentWorldHandler68(...): calls the function at +0x68 of the current world (0x730FCC) with the
// same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0025b778 {
PS2X_DECOMP(0x25B778, CallCurrentWorldHandler68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t world = g.ld32(0x730FCCu);
    setReg(ctx, 3, world);
    call(rdram, ctx, runtime, g.ld32(world + 0x68u));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025b778

// ===== 0x25B7A8 RegisterPlugin5C1280 (was 0025b7a8_RegisterPlugin5C1280.cpp) =====
// 0x25B7A8 RegisterPlugin5C1280(size, pluginID, constructCB, destructCB, copyCB) (RenderWare): adds a plugin to the
// plugin registry at 0x5C1280 with 0x24E278 _rwPluginRegistryAddPlugin(registry, size, pluginID, constructCB,
// destructCB, copyCB). Returns the plugin's offset (or -1).
#include "ps2x_decomp.h"
namespace fn_0025b7a8 {
PS2X_DECOMP(0x25B7A8, RegisterPlugin5C1280, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    // the five arguments move up one register to make room for the registry
    const uint64_t size = reg64(ctx, 4), pluginId = reg64(ctx, 5), construct = reg64(ctx, 6), destruct = reg64(ctx, 7),
                   copy = reg64(ctx, 8);
    setReg64(ctx, 2, size); // the game's own copies, left for the callee
    setReg64(ctx, 3, pluginId);
    setReg64(ctx, 10, construct);
    setReg64(ctx, 11, destruct);
    setReg64(ctx, 4, 0x5C1280u);
    setReg64(ctx, 5, size);
    setReg64(ctx, 6, pluginId);
    setReg64(ctx, 7, construct);
    setReg64(ctx, 8, destruct);
    setReg64(ctx, 9, copy);
    call(rdram, ctx, runtime, 0x24E278u);
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_0025b7a8

// ===== 0x25B7F0 SetEntry5C1280 (was 0025b7f0_SetEntry5C1280.cpp) =====
// 0x25B7F0 SetEntry5C1280(id, a, b, c): 0x24DB70 _rwPluginRegistryAddPluginStream(0x5C1280, id, a, b, c).
#include "ps2x_decomp.h"
namespace fn_0025b7f0 {
PS2X_DECOMP(0x25B7F0, SetEntry5C1280, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x24DB70u, {0x5C1280u, arg(ctx, 0), arg(ctx, 1), arg(ctx, 2), arg(ctx, 3)});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_0025b7f0

// ===== 0x25B828 SetEntry5C1280Field18 (was 0025b828_SetEntry5C1280Field18.cpp) =====
// 0x25B828 SetEntry5C1280Field18(id, value): 0x24DBB0 _rwPluginRegistryAddPlgnStrmlwysCB(0x5C1280, id, value).
#include "ps2x_decomp.h"
namespace fn_0025b828 {
PS2X_DECOMP(0x25B828, SetEntry5C1280Field18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x24DBB0u, {0x5C1280u, arg(ctx, 0), arg(ctx, 1)});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_0025b828

// ===== 0x25B850 SetEntry5C1280Field1C (was 0025b850_SetEntry5C1280Field1C.cpp) =====
// 0x25B850 SetEntry5C1280Field1C(id, value): 0x24DBE8 _rwPluginRegistryAddPlgnStrmRightsCB(0x5C1280, id, value).
#include "ps2x_decomp.h"
namespace fn_0025b850 {
PS2X_DECOMP(0x25B850, SetEntry5C1280Field1C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x24DBE8u, {0x5C1280u, arg(ctx, 0), arg(ctx, 1)});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_0025b850

// ===== 0x25B880 MatchObjectCallback (was 0025b880_MatchObjectCallback.cpp) =====
// 0x25B880 MatchObjectCallback(object, search): a for-each callback: when search+0 holds object, search+4 = 1 and
// 0 is returned (stop); otherwise object (go on). The compare is of whole registers, as the game's beq: the word
// sign-extended against all 64 bits of a0, and the result is a0 whole.
// Reached only through a pointer; its funcs2 entry 0x25B878 starts with two dead instructions of the function before.
#include "ps2x_decomp.h"
namespace fn_0025b880 {
PS2X_DECOMP(0x25B880, MatchObjectCallback, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    const uint32_t search = reg(ctx, 5);
    if (sext(g.ld32(search)) == object)
    {
        g.st32(search + 4u, 1);
        setReg(ctx, 2, 0);
    }
    else
        setReg64(ctx, 2, object);
    retVoid(ctx);
}
} // namespace fn_0025b880

// ===== 0x25B8A0 SyncObjectsToFrame (was 0025b8a0_SyncObjectsToFrame.cpp) =====
// 0x25B8A0 SyncObjectsToFrame(world): walks the circular list headed at world +0x38 (item at link +8). For each
// item with flag 4 (+2) whose stamp (+0x60) differs from the engine's frame counter (halfword at engine globals +8):
// if 0x224F70(the current camera (engine globals +0), 0x254CF0(item)) is non-zero, calls the item's handler +0x48
// (item); then stamps it. v0 is left as the game leaves it.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025b8a0 {
PS2X_DECOMP(0x25B8A0, SyncObjectsToFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60);
    const uint32_t head = arg(ctx, 0) + 0x38;
    const uint32_t frame = rw_engine::kGlobals + 8;
    for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link))
    {
        const uint32_t item = g.ld32(link + 8);
        const uint32_t flag = g.ld8(item + 2) & 4;
        setReg(ctx, 2, flag);
        if (flag == 0)
            continue;
        const uint32_t stamp = g.ld16(item + 0x60), now = g.ld16(frame);
        setReg(ctx, 3, stamp);
        setReg(ctx, 2, now);
        if (stamp == now)
            continue;
        const uint32_t box = call(rdram, ctx, runtime, 0x254CF0u, {item});
        call(rdram, ctx, runtime, 0x224F70u, {g.ld32(rw_engine::kGlobals), box});
        if (reg64(ctx, 2) != 0)
        {
            const uint32_t fn = g.ld32(item + 0x48);
            setReg(ctx, 2, fn);
            call(rdram, ctx, runtime, fn, {item});
        }
        const uint32_t now2 = g.ld16(frame);
        setReg(ctx, 2, now2);
        g.st16(item + 0x60, static_cast<uint16_t>(now2));
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025b8a0

// ===== 0x25B950 Call25B8A0If25B778 (was 0025b950_Call25B8A0If25B778.cpp) =====
// 0x25B950 Call25B8A0If25B778(obj): 0x25B8A0(obj) when 0x25B778(obj) gives non-zero; returns obj.
#include "ps2x_decomp.h"
namespace fn_0025b950 {
PS2X_DECOMP(0x25B950, Call25B8A0If25B778, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x25B778u);
    const bool go = reg64(ctx, 2) != 0;
    setReg(ctx, 2, obj);
    if (go)
        call(rdram, ctx, runtime, 0x25B8A0u, {obj});
    return ret(ctx, obj);
}
} // namespace fn_0025b950

// ===== 0x25B988 BuildTriangleMeshes25B988 (was 0025b988_BuildTriangleMeshes25B988.cpp) =====
// 0x25B988 BuildTriangleMeshes25B988(geometry, list, source, materials): with geometry +0x14 > 0, three scratch
// lists of that many words (engine malloc, hints 0x10006 / 0x10507 / 0x10507) collect the distinct textures,
// rasters and the materials' +8 words met; every triangle of source {+4 triangles of 4 halfwords, +0x84 count}
// is appended to list (0x2589E0) with its halfwords, its material (from materials by the 4th halfword) and its
// index in each of the three lists (found by a linear search, appended when new). The scratch lists are freed.
// Then the list is streamed (0x25B698, flag = geometry +8 bit 0): on success the result goes to source +0x78 and
// the geometry is returned; else the list is destroyed (0x258930) and 0 returned.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_0025b988 {
PS2X_DECOMP(0x25B988, BuildTriangleMeshes25B988, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[30], 16);
    std::memcpy(mem(rdram, frame.at(0xB0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    g.st32(frame.at(0x10), arg(ctx, 0));
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[17], 16);
    g.st32(frame.at(0x14), arg(ctx, 3));
    const uint32_t list = arg(ctx, 1), source = arg(ctx, 2);
    const uint32_t geometryAt = frame.at(0x10), materialsAt = frame.at(0x14);

    const uint32_t words = g.ld32(g.ld32(geometryAt) + 0x14u);
    if (words != 0)
    {
        const uint32_t bytes = words << 2;
        const uint32_t textures = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {bytes, 0x10006u});
        const uint32_t rasters = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {bytes, 0x10507u});
        const uint32_t others = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {bytes, 0x10507u});
        uint32_t textureCount = 0, rasterCount = 0, otherCount = 0; // halfword counters, as in the game
        // index of value in the first count words of at; appended there when missing
        auto findOrAdd = [&](uint32_t at, uint32_t &count, uint32_t value)
        {
            uint32_t i = 0;
            while (i < count && g.ld32(at + 4u * i) != value)
                i = (i + 1u) & 0xFFFFu;
            if (i == count)
            {
                g.st32(at + 4u * i, value);
                count = (i + 1u) & 0xFFFFu;
            }
            return i;
        };
        for (uint32_t t = 0; t < g.ld16(source + 0x84u); ++t)
        {
            const uint32_t triangle = g.ld32(source + 4u) + 8u * t;
            const uint32_t material = g.ld32(g.ld32(materialsAt) + 4u * g.ld16(triangle + 6u));
            const uint32_t texture = g.ld32(material);
            const uint32_t textureIndex = findOrAdd(textures, textureCount, texture);
            const uint32_t raster = texture != 0 ? g.ld32(texture) : 0u;
            const uint32_t rasterIndex = findOrAdd(rasters, rasterCount, raster);
            const uint32_t otherIndex = findOrAdd(others, otherCount, g.ld32(material + 8u));
            g.st32(frame.at(0), otherIndex);
            setReg(ctx, 8, g.ld16(triangle + 4u));
            setReg(ctx, 9, g.ld16(triangle + 6u));
            setReg(ctx, 10, textureIndex);
            setReg(ctx, 11, rasterIndex);
            call(rdram, ctx, runtime, 0x2589E0u, {list, material, g.ld16(triangle), g.ld16(triangle + 2u)});
        }
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {textures});
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {rasters});
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {others});
    }

    const uint32_t streamed = call(rdram, ctx, runtime, 0x25B698u, {list, (g.ld32(g.ld32(geometryAt) + 8u) & 1u) ? 1u : 0u});
    if (streamed != 0)
    {
        g.st32(source + 0x78u, streamed);
        return ret(ctx, g.ld32(geometryAt));
    }
    call(rdram, ctx, runtime, 0x258930u, {list});
    return ret(ctx, 0);
}
} // namespace fn_0025b988

// ===== 0x25BC40 DestroySectorTree25BC40 (was 0025bc40_DestroySectorTree25BC40.cpp) =====
// 0x25BC40 DestroySectorTree25BC40(node) (RenderWare world BSP teardown): type -2 does nothing. A plane (any type
// but -1) destroys its two children (+8, +0xC) first. A sector (-1) releases its +0x34 data (0x24CD58), every entry
// of its two rings (+0x38 with 0x25D378, +0x40 with 0x25D308; the next link is read before each call), runs the
// sector plugin destructors (0x24E5F8(0x5C1280, sector)) and frees its +0x78 data (0x258990, then cleared).
#include "ps2x_decomp.h"
namespace fn_0025bc40 {
PS2X_DECOMP(0x25BC40, DestroySectorTree25BC40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    const uint32_t node = arg(ctx, 0);
    const uint32_t type = g.ld32(node);
    setReg(ctx, 2, 0xFFFFFFFFu); // the branch's delay slot
    if (type == 0xFFFFFFFEu)
        return retVoid(ctx);
    if (type != 0xFFFFFFFFu)
    {
        if (g.ld32(node + 8u) != 0)
            call(rdram, ctx, runtime, 0x25BC40u, {g.ld32(node + 8u)});
        if (g.ld32(node + 0xCu) != 0)
            call(rdram, ctx, runtime, 0x25BC40u, {g.ld32(node + 0xCu)});
        else
            setReg(ctx, 4, 0);
        return retVoid(ctx);
    }
    if (g.ld32(node + 0x34u) != 0)
        call(rdram, ctx, runtime, 0x24CD58u, {g.ld32(node + 0x34u)});
    const auto drain = [&](uint32_t ring, uint32_t fn) {
        for (uint32_t e = g.ld32(ring); e != ring;)
        {
            const uint32_t next = g.ld32(e);
            call(rdram, ctx, runtime, fn, {e});
            e = next;
        }
    };
    drain(node + 0x38u, 0x25D378u);
    drain(node + 0x40u, 0x25D308u);
    call(rdram, ctx, runtime, 0x24E5F8u, {0x5C1280u, node});
    const uint32_t data = g.ld32(node + 0x78u);
    if (data != 0)
    {
        call(rdram, ctx, runtime, 0x258990u, {data});
        g.st32(node + 0x78u, 0);
    }
    else
        setReg(ctx, 4, 0);
    return retVoid(ctx);
}
} // namespace fn_0025bc40

// ===== 0x25BD50 DestroyWorldNode (was 0025bd50_DestroyWorldNode.cpp) =====
// 0x25BD50 DestroyWorldNode(node): frees a world tree node by its kind (+0).
//  -2: handed to the free hook at 0x7310D4.
//  -1 (a sector): 0x24CD58(+0x34) when set; each entry of the two lists +0x38 (0x25D378) and +0x40 (0x25D308)
//      (the next link is read before each call); 0x24E5F8(0x5C1280, node); the blocks +8, +0xC, +0x30, +4 and the
//      eight +0x10..+0x2C freed with the engine's free (the word at 0x730FC8+0x10C) and cleared; +0x78 with
//      0x258990 and cleared; then the node itself with the engine's free.
//  else (a split): both children +8 / +0xC destroyed (each cleared after, +8 even when there was none), then the
//      node with the hook at 0x7310D4.
// 0x70-byte frame: ra +0, s5..s0 +0x10..+0x60.
#include "ps2x_decomp.h"
namespace fn_0025bd50 {
static void destroyWorldNode(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t node64 = reg64(ctx, 4);
    const uint32_t node = static_cast<uint32_t>(node64);
    Frame f(ctx, 0x70);
    uint64_t s[12]; // s0-s5
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 6; ++i)
    {
        g.st64(f.at(0x60u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x68u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    setReg64(ctx, 17, node64);
    const uint32_t engine = 0x730FC8u;
    const auto engineFree = [&](uint32_t block) {
        setReg(ctx, 4, block);
        call(rdram, ctx, runtime, g.ld32(engine + 0x10Cu));
    };
    const int32_t kind = static_cast<int32_t>(g.ld32(node));
    if (kind == -2)
    {
        setReg(ctx, 4, node);
        call(rdram, ctx, runtime, g.ld32(0x7310D4u));
    }
    else if (kind == -1)
    {
        if (const uint32_t p = g.ld32(node + 0x34u))
        {
            setReg(ctx, 4, p);
            call(rdram, ctx, runtime, 0x24CD58u);
        }
        // the two lists: each entry's next link is read before the entry is handed on
        const uint32_t list1 = node + 0x38u, list2 = node + 0x40u;
        for (uint32_t e = g.ld32(list1); e != list1;)
        {
            setReg(ctx, 4, e);
            e = g.ld32(e);
            call(rdram, ctx, runtime, 0x25D378u);
        }
        for (uint32_t e = g.ld32(list2); e != list2;)
        {
            setReg(ctx, 4, e);
            e = g.ld32(e);
            call(rdram, ctx, runtime, 0x25D308u);
        }
        setReg(ctx, 4, 0x5C1280u);
        setReg64(ctx, 5, node64);
        call(rdram, ctx, runtime, 0x24E5F8u);
        for (const uint32_t field : {0x8u, 0xCu, 0x30u, 0x4u})
            if (const uint32_t p = g.ld32(node + field))
            {
                engineFree(p);
                g.st32(node + field, 0);
            }
        for (uint32_t k = 0; k < 8; ++k)
            if (const uint32_t p = g.ld32(node + 0x10u + k * 4u))
            {
                engineFree(p);
                g.st32(node + 0x10u + k * 4u, 0);
            }
        if (const uint32_t p = g.ld32(node + 0x78u))
        {
            setReg(ctx, 4, p);
            call(rdram, ctx, runtime, 0x258990u);
            g.st32(node + 0x78u, 0);
        }
        engineFree(node);
    }
    else
    {
        if (const uint32_t left = g.ld32(node + 8u))
        {
            setReg(ctx, 4, left);
            setReg(ctx, 31, 0x25BF0Cu);
            destroyWorldNode(rdram, ctx, runtime);
        }
        const uint32_t right = g.ld32(node + 0xCu);
        g.st32(node + 8u, 0);
        if (right != 0)
        {
            setReg(ctx, 4, right);
            setReg(ctx, 31, 0x25BF20u);
            destroyWorldNode(rdram, ctx, runtime);
        }
        g.st32(node + 0xCu, 0);
        setReg(ctx, 4, node);
        call(rdram, ctx, runtime, g.ld32(0x7310D4u));
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}

PS2X_DECOMP(0x25BD50, DestroyWorldNode, ps2x_decomp::Calls)
{
    destroyWorldNode(rdram, ctx, runtime);
}
} // namespace fn_0025bd50

// ===== 0x25BF58 ReleaseCurrentSlot6B3FE0 (was 0025bf58_ReleaseCurrentSlot6B3FE0.cpp) =====
// 0x25BF58 ReleaseCurrentSlot6B3FE0(x): if the engine-globals word at the offset in 0x6B3FE0 is set, frees it
// (0x24C418) and clears it; then calls 0x25EEB8 and decrements the counter at 0x6B3FE4. Returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025bf58 {
PS2X_DECOMP(0x25BF58, ReleaseCurrentSlot6B3FE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t x = reg64(ctx, 4);
    const uint32_t obj = g.ld32(g.ld32(0x6B3FE0u) + rw_engine::kGlobals);
    setReg(ctx, 4, obj);
    if (obj != 0)
    {
        call(rdram, ctx, runtime, 0x24C418u);
        g.st32(g.ld32(0x6B3FE0u) + rw_engine::kGlobals, 0);
    }
    call(rdram, ctx, runtime, 0x25EEB8u);
    g.st32(0x6B3FE4u, g.ld32(0x6B3FE4u) - 1);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025bf58

// ===== 0x25BFD8 CreateSlot6B3FE0 (was 0025bfd8_CreateSlot6B3FE0.cpp) =====
// 0x25BFD8 CreateSlot6B3FE0(x, offset): stores offset at 0x6B3FE0. If 0x25EEF0() succeeds, creates a free list
// with 0x24C338(0x10, 8, 4, 1, 0x704338, 0x4000B) into the engine-globals word at that offset and, if that worked,
// counts it at 0x6B3FE4 and makes the list head right after it empty (pointing at itself); returns x. Else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025bfd8 {
PS2X_DECOMP(0x25BFD8, CreateSlot6B3FE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t x = reg64(ctx, 4);
    g.st32(0x6B3FE0u, arg(ctx, 1));
    call(rdram, ctx, runtime, 0x25EEF0u);
    setReg(ctx, 8, 0x700000);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    const uint32_t list = call(rdram, ctx, runtime, 0x24C338u, {0x10, 8, 4, 1, 0x704338u, 0x4000Bu});
    const uint64_t ok = reg64(ctx, 2);
    const uint32_t offset = g.ld32(0x6B3FE0u);
    g.st32(offset + rw_engine::kGlobals, list);
    setReg(ctx, 5, offset);
    setReg(ctx, 6, rw_engine::kGlobals);
    setReg(ctx, 3, offset + rw_engine::kGlobals);
    if (ok == 0)
        return ret(ctx, 0);
    const uint32_t count = g.ld32(0x6B3FE4u) + 1;
    const uint32_t head = offset + rw_engine::kGlobals + 4;
    g.st32(head + 4, head);
    g.st32(0x6B3FE4u, count);
    g.st32(head, head);
    setReg(ctx, 4, count);
    setReg(ctx, 3, head);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025bfd8

// ===== 0x25C078 DestroySectorIfUsed (was 0025c078_DestroySectorIfUsed.cpp) =====
// 0x25C078 DestroySectorIfUsed(obj): when the count at +0x84 is not 0, 0x249038(owner, obj, 1) with owner = obj's
// +0x7C, else the current world's (0x730FCC) +0x6C, else the default at +0x40 of the engine block 0x730FC8 + (the
// offset at 0x6B4190); returns obj when that worked (or nothing was done), else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025c078 {
PS2X_DECOMP(0x25C078, DestroySectorIfUsed, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    if (g.ld16(obj + 0x84u) == 0)
        return ret(ctx, obj);
    uint32_t owner = g.ld32(obj + 0x7Cu);
    if (owner == 0)
    {
        const uint32_t world = g.ld32(rw_engine::kGlobals + 4u);
        setReg(ctx, 3, world);
        setReg(ctx, 2, 0x730000u);
        owner = g.ld32(world + 0x6Cu);
        if (owner == 0)
        {
            const uint32_t block = g.ld32(0x6B4190u) + rw_engine::kGlobals;
            setReg(ctx, 2, block);
            owner = g.ld32(block + 0x40u);
        }
    }
    call(rdram, ctx, runtime, 0x249038u, {owner, obj, 1});
    return ret(ctx, reg64(ctx, 2) != 0 ? obj : 0u);
}
} // namespace fn_0025c078

// ===== 0x25C0F0 ForAllClumpsInCurrentWorld (was 0025c0f0_ForAllClumpsInCurrentWorld.cpp) =====
// 0x25C0F0 ForAllClumpsInCurrentWorld(callBack, data) (RenderWare): walks the clump list of the current world
// (RwEngineInstance's second word, list head at world+0x3C, a clump's link at clump+0x34, next read first) and calls
// callBack(clump, data) for each (skipping a NULL clump), stopping when it returns NULL. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025c0f0 {
PS2X_DECOMP(0x25C0F0, ForAllClumpsInCurrentWorld, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t callBack = reg64(ctx, 4), data = reg64(ctx, 5);
    const uint32_t world = g.ld32(rw_engine::kGlobals + 4u);
    setReg(ctx, 3, world);
    const uint32_t head = world + 0x3Cu;
    uint32_t link = g.ld32(head);
    setReg(ctx, 4, link);
    while (link != head)
    {
        const uint32_t next = g.ld32(link);
        const uint32_t clump = link - 0x34u;
        setReg(ctx, 4, clump);
        if (clump != 0)
        {
            setReg64(ctx, 5, data);
            call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
            if (reg64(ctx, 2) == 0)
                return ret(ctx, 1);
        }
        link = next;
        setReg(ctx, 4, next);
    }
    ret(ctx, 1);
}
} // namespace fn_0025c0f0

// ===== 0x25C170 ForAllListItemsUntil (was 0025c170_ForAllListItemsUntil.cpp) =====
// 0x25C170 ForAllListItemsUntil(owner, callback, data): walks the circular list headed at owner +0x40 and calls
// callback(item, data) for each link whose item (+8) is set; stops at the first callback that returns 0. Returns
// owner.
#include "ps2x_decomp.h"
namespace fn_0025c170 {
PS2X_DECOMP(0x25C170, ForAllListItemsUntil, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60);
    const uint64_t owner = reg64(ctx, 4), data = reg64(ctx, 6);
    const uint32_t head = static_cast<uint32_t>(owner) + 0x40, callback = arg(ctx, 1);
    for (uint32_t link = g.ld32(head); link != head;)
    {
        const uint32_t next = g.ld32(link);
        const uint32_t item = g.ld32(link + 8);
        if (item != 0)
        {
            setReg(ctx, 4, item);
            setReg64(ctx, 5, data);
            call(rdram, ctx, runtime, callback);
            if (reg64(ctx, 2) == 0)
                break;
        }
        link = next;
    }
    setReg64(ctx, 2, owner);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025c170

// ===== 0x25C1F8 WalkChannelTree (was 0025c1f8_WalkChannelTree.cpp) =====
// 0x25C1F8 WalkChannelTree(root): walks the node tree from root->+0x1C carrying 6 words of state (from root+0x50).
// A node with +0 >= 0 (a byte offset into the state) saves the state with its +0x14 at offset +0xC + its +0 in the
// saved copy, sets state[+0] = its +0x10, and goes down to +8 (coming back to +0xC later); a node with +0 < 0 gets
// the state at +0x48 and goes back up one level. Ends when it goes back up from the top. Returns root.
// The original keeps its two stacks (nodes, saved states) in a 0x720-byte frame on the guest stack; so does this, so
// even a tree deeper than they hold behaves the same.
#include "ps2x_decomp.h"
namespace fn_0025c1f8 {
PS2X_DECOMP(0x25C1F8, WalkChannelTree, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t root = arg(ctx, 0);
    const Frame f(ctx, 0x720);
    const uint32_t sp = f.base, cur = sp + 0x100;
    auto copy24 = [&](uint32_t to, uint32_t from) // 24 bytes read, then written
    {
        uint8_t b[24];
        for (uint32_t i = 0; i < 24; ++i)
            b[i] = g.ld8(from + i);
        for (uint32_t i = 0; i < 24; ++i)
            g.st8(to + i, b[i]);
    };
    uint32_t node = g.ld32(root + 0x1C);
    copy24(cur, root + 0x50);
    int32_t depth = 0;
    uint32_t base = sp, saved = sp + 0x120, nodes = sp;
    do
    {
        if (static_cast<int32_t>(g.ld32(node)) >= 0)
        {
            const uint32_t back = g.ld32(node + 0xC);
            nodes += 4;
            saved += 0x18;
            base += 0x18;
            g.st32(nodes, back);
            ++depth;
            copy24(saved, cur);
            const uint32_t f14 = g.ld32(node + 0x14);
            g.st32(base + g.ld32(node) + 0x12C, f14);
            const uint32_t f10 = g.ld32(node + 0x10);
            g.st32(cur + g.ld32(node), f10);
            std::memcpy(&ctx->f[0], &f10, 4);
            node = g.ld32(node + 8);
        }
        else
        {
            copy24(node + 0x48, cur);
            base -= 0x18;
            node = g.ld32(nodes);
            --depth;
            copy24(cur, saved);
            nodes -= 4;
            saved -= 0x18;
        }
    } while (depth >= 0);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_0025c1f8

// ===== 0x25C348 AddTieEntry (was 0025c348_AddTieEntry.cpp) =====
// 0x25C348 AddTieEntry(a, b): allocates a 16-byte entry {a, b, link} from the free list in the engine-globals word
// at the offset in 0x6B3FE0 (RwFreeList alloc hook, hint 0x40507) and inserts its link (+8) at the front of the list
// headed right after that word. Returns 0 when the allocation failed; else v0 is left as the head's address.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025c348 {
PS2X_DECOMP(0x25C348, AddTieEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const uint32_t fn = g.ld32(rw_engine::kFreeListAlloc);
    setReg(ctx, 2, fn);
    const uint32_t entry = call(rdram, ctx, runtime, fn, {g.ld32(g.ld32(0x6B3FE0u) + rw_engine::kGlobals), 0x40507});
    const uint64_t ok = reg64(ctx, 2);
    const uint32_t heads = rw_engine::kGlobals + 4;
    setReg(ctx, 5, heads);
    if (ok == 0)
        return ret(ctx, 0);
    g.st32(entry, a);
    g.st32(entry + 4, b);
    const uint32_t link = entry + 8;
    const uint32_t first = g.ld32(g.ld32(0x6B3FE0u) + heads);
    g.st32(entry + 8, first);
    g.st32(entry + 0xC, g.ld32(0x6B3FE0u) + heads);
    const uint32_t now = g.ld32(g.ld32(0x6B3FE0u) + heads);
    g.st32(now + 4, link);
    const uint32_t head = g.ld32(0x6B3FE0u) + heads;
    g.st32(head, link);
    setReg(ctx, 6, link);
    setReg(ctx, 4, now);
    setReg(ctx, 3, g.ld32(0x6B3FE0u) + heads);
    ret(ctx, head);
}
} // namespace fn_0025c348

// ===== 0x25C408 RemoveListEntryForKey (was 0025c408_RemoveListEntryForKey.cpp) =====
// 0x25C408 RemoveListEntryForKey(key): looks through a module's list (module at RwEngineInstance + the offset in
// 0x6B3FE0: free list at +0, list head at +4; an entry's link at entry+8, its key at entry+0) for the first entry
// whose key equals key (all 64 bits, key word sign-extended), takes it off the list and gives it back to the free
// list through memoryFuncs freeListFree, returning what that returns. With no match, v0 is left as the game leaves
// it: the last key read (or the head's address when the list is empty).
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025c408 {
PS2X_DECOMP(0x25C408, RemoveListEntryForKey, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kModuleOffset = 0x6B3FE0u;
    const uint64_t key = reg64(ctx, 4);
    const uint32_t head = g.ld32(kModuleOffset) + rw_engine::kGlobals + 4u;
    setReg(ctx, 2, rw_engine::kGlobals + 4u);
    setReg(ctx, 3, head);
    for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link))
    {
        const uint32_t entry = link - 8u;
        setReg(ctx, 2, g.ld32(entry));
        if (reg64(ctx, 2) != key)
            continue;
        g.st32(g.ld32(entry + 0xCu), g.ld32(entry + 8u));
        g.st32(g.ld32(entry + 8u) + 4u, g.ld32(entry + 0xCu));
        const uint32_t freeList = g.ld32(g.ld32(kModuleOffset) + rw_engine::kGlobals);
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {freeList, entry, entry, rw_engine::kGlobals});
        ctx->pc = reg(ctx, 31);
        return;
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025c408

// ===== 0x25C498 ReleaseSectorData78 (was 0025c498_ReleaseSectorData78.cpp) =====
// 0x25C498 ReleaseSectorData78(world) (RenderWare): walks the world's BSP tree from its root (+0x1C; NULL returns
// NULL) the same way as RpWorldForAllWorldSectors (left +8 before right +0xC, pending right children on an
// unchecked 0x100-byte stack in its frame) and, for every sector (type +0 negative) holding something at +0x78,
// releases it with 0x258990 and clears the pointer. Returns world.
#include "ps2x_decomp.h"
namespace fn_0025c498 {
PS2X_DECOMP(0x25C498, ReleaseSectorData78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x150); // the game's stack frame: callees see the same stack addresses
    const uint64_t world = reg64(ctx, 4);
    uint32_t node = g.ld32(static_cast<uint32_t>(world) + 0x1Cu);
    if (node == 0)
        return ret(ctx, 0);
    uint32_t top = stackFrame.at(0);
    int32_t pending = 0;
    do
    {
        if (static_cast<int32_t>(g.ld32(node)) < 0)
        {
            const uint32_t held = g.ld32(node + 0x78u);
            if (held != 0)
            {
                call(rdram, ctx, runtime, 0x258990u, {held});
                g.st32(node + 0x78u, 0);
            }
            node = g.ld32(top);
            --pending;
            top -= 4u;
        }
        else
        {
            top += 4u;
            ++pending;
            g.st32(top, g.ld32(node + 0xCu));
            node = g.ld32(node + 8u);
        }
    } while (pending >= 0);
    setReg64(ctx, 2, world);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025c498

// ===== 0x25C540 ForAllSectorsLoad25C540 (was 0025c540_ForAllSectorsLoad25C540.cpp) =====
// 0x25C540 ForAllSectorsLoad25C540(world) (RenderWare world): walks the world's BSP tree (+0x1C) with a stack of
// up to 64 far children in its own frame: plane nodes (+0 >= 0) go to the near child (+8) and push the far one
// (+0xC). A sector (+0 < 0) without data (+0x78) gets 0x258838(+0x84) and 0x25B988(world, that, sector, world +0x10
// table entry +0x80 * 4), which gives the world to go on with; a NULL from either (or an empty tree) gives NULL.
// Returns the world.
#include "ps2x_decomp.h"
namespace fn_0025c540 {
PS2X_DECOMP(0x25C540, ForAllSectorsLoad25C540, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x160);
    uint32_t world = arg(ctx, 0);
    uint32_t node = g.ld32(world + 0x1Cu);
    if (node == 0)
        return ret(ctx, 0);
    uint32_t top = frame.at(0); // the stack of far children, one word above the frame's start each
    int32_t depth = 0;
    do
    {
        if (static_cast<int32_t>(g.ld32(node)) >= 0)
        {
            top += 4u;
            ++depth;
            g.st32(top, g.ld32(node + 0xCu));
            node = g.ld32(node + 8u);
            continue;
        }
        const uint32_t entry = g.ld32(world + 0x10u) + (static_cast<uint32_t>(g.ld16(node + 0x80u)) << 2);
        if (g.ld32(node + 0x78u) == 0)
        {
            const uint32_t data = call(rdram, ctx, runtime, 0x258838u, {g.ld16(node + 0x84u)});
            if (data == 0)
                return ret(ctx, 0);
            world = call(rdram, ctx, runtime, 0x25B988u, {world, data, node, entry});
            if (world == 0)
                return ret(ctx, 0);
        }
        node = g.ld32(top);
        --depth;
        top -= 4u;
    } while (depth >= 0);
    return ret(ctx, world);
}
} // namespace fn_0025c540

// ===== 0x25C620 FindObjectContaining25C620 (was 0025c620_FindObjectContaining25C620.cpp) =====
// 0x25C620 FindObjectContaining(address): walks the list at 0x730FCC + *0x6B3FE0 (links 8 bytes into each
// entry {object, size, link}). An object with flag bit 0 at byte +3 is a match when object <= address <
// object + size; any other object is asked through 0x25CBC8(object, 0x25B880, &query{address, found = 0}) and
// matches when found is set. Returns the first matching object, or NULL.
#include "ps2x_decomp.h"
namespace fn_0025c620 {
PS2X_DECOMP(0x25C620, FindObjectContaining25C620, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint64_t address = reg64(ctx, 4);
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint32_t head = g.ld32(0x6B3FE0u) + 0x730FCCu;
    for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link)) {
        const uint32_t object = g.ld32(link - 8u);
        if (g.ld8(object + 3u) & 1u) {
            if (address < sx(object))
                continue;
            if (address < sx(object + g.ld32(link - 4u)))
                return ret(ctx, object);
            continue;
        }
        const uint32_t query = stackFrame.at(0);
        g.st32(query, static_cast<uint32_t>(address));
        g.st32(query + 4u, 0);
        call(rdram, ctx, runtime, 0x25CBC8u, {object, 0x25B880u, query});
        if (g.ld32(query + 4u) != 0)
            return ret(ctx, g.ld32(link - 8u));
    }
    return ret(ctx, 0);
}
} // namespace fn_0025c620

// ===== 0x25C6F0 ForCurrentCamera25B950 (was 0025c6f0_ForCurrentCamera25B950.cpp) =====
// 0x25C6F0 ForCurrentCamera25B950(obj): 0x25E758(RwEngineInstance's first word (the current camera), 0x25B950, obj)
// and returns obj (the whole register).
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025c6f0 {
PS2X_DECOMP(0x25C6F0, ForCurrentCamera25B950, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    setReg(ctx, 2, 0x730000u);
    setReg64(ctx, 6, obj);
    setReg(ctx, 5, 0x25B950u);
    setReg(ctx, 4, g.ld32(rw_engine::kGlobals));
    call(rdram, ctx, runtime, 0x25E758u);
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025c6f0

// ===== 0x25C730 RpWorldDestroy (was 0025c730_RpWorldDestroy.cpp) =====
// 0x25C730 RpWorldDestroy(world) (RenderWare): takes the world off the module's list (0x25C408), releases its
// sectors' data (0x25C498), clears its material list (+0x10, 0x2580C8), destroys its BSP tree from the root (+0x1C,
// if any) with 0x25BC40 when flags (+3) bit 1 is set, else with 0x25BD50, tears down its plugin data (0x24E5F8 on the
// world registry 0x5C1298) and frees it (memoryFuncs rwfree). Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025c730 {
PS2X_DECOMP(0x25C730, RpWorldDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kWorldRegistry = 0x5C1298u;
    const uint64_t world = reg64(ctx, 4);
    const uint32_t w = static_cast<uint32_t>(world);
    call(rdram, ctx, runtime, 0x25C408u);
    setReg64(ctx, 4, world);
    call(rdram, ctx, runtime, 0x25C498u);
    call(rdram, ctx, runtime, 0x2580C8u, {w + 0x10u});
    const uint32_t root = g.ld32(w + 0x1Cu);
    setReg(ctx, 4, root);
    if (root != 0)
        call(rdram, ctx, runtime, (g.ld8(w + 3u) & 1u) ? 0x25BC40u : 0x25BD50u);
    setReg64(ctx, 5, world);
    call(rdram, ctx, runtime, 0x24E5F8u, {kWorldRegistry});
    setReg(ctx, 3, 0x730000u);
    setReg64(ctx, 4, world);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree));
    return ret(ctx, 1);
}
} // namespace fn_0025c730

// ===== 0x25C7E0 SetHandler68 (was 0025c7e0_SetHandler68.cpp) =====
// 0x25C7E0 SetHandler68(obj, fn): obj+0x68 = fn, or the default 0x25C078 when fn is 0; returns obj.
#include "ps2x_decomp.h"
namespace fn_0025c7e0 {
PS2X_DECOMP(0x25C7E0, SetHandler68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x68, reg64(ctx, 5) != 0 ? arg(ctx, 1) : 0x25C078u);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_0025c7e0

// ===== 0x25C800 GetField68_25C800 (was 0025c800_GetField68_25C800.cpp) =====
// 0x25C800 GetField68_25C800(obj): the word at +0x68 of the object.
#include "ps2x_decomp.h"
namespace fn_0025c800 {
PS2X_DECOMP(0x25C800, GetField68_25C800, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x68));
}
} // namespace fn_0025c800

// ===== 0x25C808 WorldCreate25C808 (was 0025c808_WorldCreate25C808.cpp) =====
// 0x25C808 WorldCreate25C808(box) (RenderWare RpWorldCreate): makes a world (engine malloc of the size at 0x5C1298,
// hint 0x3000B) {type 7, empty lists, flags 2} and its one empty world sector (size at 0x5C1280): both get the
// bounding box (supremum at box +0, infimum at +0xC, 12 bytes each) where they keep it, the world's origin 0.0.
// Then 0x25C7E0(world, 0), the clump list cleared (+0x6C), 0x25C348(world, world size), the plugin constructors
// for both (0x24E560 with the registries at 0x5C1298 / 0x5C1280) and 0x25C540(world); its failure destroys the
// world (0x25C730) and gives 0. A failed malloc reports error 0x80000013 and gives 0 (the sector's with 4 as the
// size, and frees the world).
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_0025c808 {
PS2X_DECOMP(0x25C808, WorldCreate25C808, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[22], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    // the game's s0-s6 are kept in the registers too: the callees save them in the stack below, where 0x25C540
    // reads an unset slot of its own frame; the caller's values come back from the frame on return
    struct Restore
    {
        uint8_t *rdram;
        R5900Context *ctx;
        uint32_t base;
        ~Restore()
        {
            static const uint32_t kAt[7] = {0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20};
            for (int i = 0; i < 7; ++i)
                std::memcpy(&ctx->r[16 + i], ps2x_decomp::mem(rdram, base + kAt[i]), 16);
        }
    } restoreSaved{rdram, ctx, frame.at(0)};
    auto keep = [&](int s, uint32_t v) { setReg(ctx, 16 + s, v); };
    const uint32_t box = arg(ctx, 0), error = frame.at(0);
    constexpr uint32_t kWorldRegistry = 0x5C1298u, kSectorRegistry = 0x5C1280u, kHint = 0x3000Bu;
    keep(3, box);
    keep(4, rw_engine::kGlobals);
    keep(5, 0x5C0000u);

    const uint32_t world = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {g.ld32(kWorldRegistry), kHint});
    keep(1, world);
    if (world == 0)
    {
        g.st32(error, 2);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, g.ld32(kWorldRegistry)}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    g.st8(world + 1u, 0);
    g.st8(world, 7);
    g.st8(world + 2u, 0);
    g.st8(world + 3u, 0);
    g.st32(world + 4u, 0);
    call(rdram, ctx, runtime, 0x258158u, {world + 0x10u});
    keep(0, 2);
    keep(6, kSectorRegistry);
    g.st32(world + 0xCu, 2);
    g.st32(world + 8u, 0);

    const uint32_t sector = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {g.ld32(kSectorRegistry), kHint});
    setReg64(ctx, 7, ~0ull); // a3 = -1 (the game's delay slot; it is also the sector's first word)
    keep(2, sector);
    if (sector == 0)
    {
        g.st32(error, 2);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, 4}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {world});
        return ret(ctx, 0);
    }
    keep(0, kWorldRegistry);
    g.st32(sector + 0x34u, 0);
    g.st32(sector + 0x78u, 0);
    g.st16(sector + 0x82u, 0);
    g.st16(sector + 0x84u, 0);
    g.st32(sector + 8u, 0);
    g.st32(sector + 4u, 0);
    g.st32(sector + 0xCu, 0);
    g.st32(sector, 0xFFFFFFFFu);
    g.st32(sector + 0x44u, sector + 0x40u);
    g.st32(sector + 0x40u, sector + 0x40u);
    g.st32(sector + 0x3Cu, sector + 0x38u);
    g.st32(sector + 0x38u, sector + 0x38u);
    call(rdram, ctx, runtime, 0x3124F4u, {sector + 0x10u, 0, 0x20});
    g.st32(sector + 0x30u, 0);

    // a 12-byte vector copied as an unaligned doubleword (ldl / ldr) and a word; the last values copied are
    // kept as the game's registers keep them (a test allocation may overlap the box, so they are not re-read)
    uint64_t lo = 0;
    uint32_t hi = 0;
    auto copy12 = [&](uint32_t to, uint32_t from)
    {
        lo = g.ldu64(from);
        hi = g.ld32(from + 8u);
        g.stu64(to, lo);
        g.st32(to + 8u, hi);
    };
    copy12(sector + 0x54u, box + 0xCu);
    copy12(sector + 0x48u, box);
    const uint64_t a3 = lo;
    const uint32_t t0 = hi;
    copy12(sector + 0x6Cu, box + 0xCu);
    copy12(sector + 0x60u, box);
    g.st32(sector + 0x7Cu, 0);
    g.stf(world + 0x44u, 0.0f);
    g.stf(world + 0x4Cu, 0.0f);
    g.stf(world + 0x48u, 0.0f);
    g.st32(world + 0x1Cu, sector);
    g.st32(world + 0x20u, 0);
    copy12(world + 0x5Cu, box + 0xCu);
    copy12(world + 0x50u, box);
    g.st32(world + 0x24u, 0);
    g.st32(world + 0x38u, world + 0x34u);
    g.st32(world + 0x40u, world + 0x3Cu);
    g.st32(world + 0x34u, world + 0x34u);
    g.st32(world + 0x3Cu, world + 0x3Cu);
    g.st32(world + 0x28u, world + 0x2Cu);
    g.st32(world + 0x2Cu, world + 0x2Cu);
    g.st32(world + 0x30u, world + 0x2Cu);

    // registers as the copies leave them (the callees see them)
    ctx->f[0] = 0.0f;
    setReg(ctx, 6, world + 0x34u);
    setReg64(ctx, 7, a3);
    setReg(ctx, 8, t0);
    setReg64(ctx, 9, lo);
    setReg(ctx, 10, hi);
    call(rdram, ctx, runtime, 0x25C7E0u, {world, 0});
    g.st32(world + 0x6Cu, 0);
    call(rdram, ctx, runtime, 0x25C348u, {world, g.ld32(kWorldRegistry)});
    call(rdram, ctx, runtime, 0x24E560u, {kWorldRegistry, world});
    call(rdram, ctx, runtime, 0x24E560u, {kSectorRegistry, sector});
    if (call(rdram, ctx, runtime, 0x25C540u, {world}) != 0)
        return ret(ctx, world);
    call(rdram, ctx, runtime, 0x25C730u, {world});
    return ret(ctx, 0);
}
} // namespace fn_0025c808
