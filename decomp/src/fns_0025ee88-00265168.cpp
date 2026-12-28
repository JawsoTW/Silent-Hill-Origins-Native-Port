// Hand-written game functions 0x25EE88 to 0x265168 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x25EE88 SetSlotField44
//   0x25EEB8 RunFourSteps
//   0x25EEF0 PipelineModuleOpen
//   0x25EF88 ReturnOne25EF88
//   0x25EF90 SetCurrentFrameAndNotify
//   0x25EFE8 Address5C12D0
//   0x25EFF8 CreateGsPacketBuffer
//   0x25F0B8 SetupRenderStateGroups25F0B8
//   0x25F1C0 ResetGsState25F1C0
//   0x25F280 PointersToOffsets25F280
//   0x25F310 OffsetsToPointers25F310
//   0x25F3A8 StreamWriteItemList25F3A8
//   0x25F538 NativeDataStreamRead25F538
//   0x25F7A8 MorphDataSize
//   0x25F820 StreamWriteItemList25F820
//   0x25F9B0 NativeDataStreamReadB25F9B0
//   0x25FC28 InstanceDataSize
//   0x25FCC0 RenderIfFlagged
//   0x25FD40 Call261F38WithFloats50
//   0x25FD80 EnsureInstanceMatrices
//   0x25FE40 DoNothing_25FE40
//   0x25FE48 CopyCountAndArea
//   0x25FE80 UpdateMeshDirtyFlags25FE80
//   0x25FFA8 ClearChildCAndBit0
//   0x25FFC8 TransformByParentLTM
//   0x260018 SphereInFrustum260018
//   0x260110 SetPrimitiveMode
//   0x2601D8 CopyFlagBit6
//   0x2601F0 LightAtomic2601F0
//   0x260438 OpenInstanceBuffer260438
//   0x260510 InstanceAtomic260510
//   0x2605B8 CheckInstanceDirty
//   0x260648 OpenGeometryBuffer260648
//   0x260728 Dispatch260F58Or262880
//   0x260770 BeginTexturedMaterialPacket
//   0x260F58 InstanceMorphStripVertices
//   0x261F38 PushLightConstants
//   0x262460 ResetScaleIfFlag2
//   0x2624A8 LookupEntryForObject
//   0x262528 DoNothing_262528
//   0x262530 UpdateMaterialState
//   0x2625C8 GetSlot730FC8Plus20
//   0x2625E0 BoxOutsidePlanes
//   0x2626B8 CopyFlagBit6From730FCC
//   0x2626D8 ResetScalesIfFlag20
//   0x262748 SetupDrawFlags262748
//   0x262880 InstanceStripVertices
//   0x263260 ClearWordAt_263260
//   0x263270 DestroyPluginResources
//   0x2632B0 EnsureArrayFor54
//   0x263338 EnsureArrayForSkin
//   0x2633D0 EnsureArrayFor78
//   0x263458 EnsureMatchingInstance263458
//   0x263528 PipelineCacheValid
//   0x263590 SkinGeometryPluginAttach263590
//   0x263678 ClearSlotField44
//   0x263698 SetupPipeline1001
//   0x263720 ClearSlotField40
//   0x263740 SetupPipeline1003
//   0x2637C8 ClearSlotField3C
//   0x2637E8 OpenEngineModule2637E8
//   0x263888 RunTwiceIfSet18
//   0x2638B8 SetupPacketLayout2638B8
//   0x263FC0 PacketSize263FC0
//   0x264600 BuildInstanceDmaPacket
//   0x264DD8 DestroyResourceArray
//   0x264E90 NewPointerArray
//   0x264F10 AddPipelineRef
//   0x264F60 ReleasePipelineRefs
//   0x264FA8 SetPipelineFromId08
//   0x264FD8 SetPipelineFromId6C
//   0x265008 SetPipelineFromId7C
//   0x265038 SkinPluginAttach265038
//   0x265118 AddToGlobalList5C1424
//   0x265168 Find5C1424Field10

// ===== 0x25EE88 SetSlotField44 (was 0025ee88_SetSlotField44.cpp) =====
// 0x25EE88 SetSlotField44(value): +0x44 of the slot (block 0x730FC8) at the offset held at 0x6B4190 = value, or that
// slot's +0x5C when value is 0; returns it.
#include "ps2x_decomp.h"
namespace fn_0025ee88 {
PS2X_DECOMP(0x25EE88, SetSlotField44, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t off = g.ld32(0x6B4190u);
    uint64_t value = reg64(ctx, 4);
    if (value == 0)
        value = sext(g.ld32(0x730FC8u + off + 0x5C));
    g.st32(0x730FC8u + off + 0x44, static_cast<uint32_t>(value));
    setReg64(ctx, 2, value);
    retVoid(ctx);
}
} // namespace fn_0025ee88

// ===== 0x25EEB8 RunFourSteps (was 0025eeb8_RunFourSteps.cpp) =====
// 0x25EEB8 RunFourSteps(...): calls 0x25F1C0, 0x263720, 0x2637C8 and 0x263678 one after the other (each gets the
// registers the one before left). v0 as the last one leaves it.
#include "ps2x_decomp.h"
namespace fn_0025eeb8 {
PS2X_DECOMP(0x25EEB8, RunFourSteps, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x25F1C0u);
    call(rdram, ctx, runtime, 0x263720u);
    call(rdram, ctx, runtime, 0x2637C8u);
    call(rdram, ctx, runtime, 0x263678u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025eeb8

// ===== 0x25EEF0 PipelineModuleOpen (was 0025eef0_PipelineModuleOpen.cpp) =====
// 0x25EEF0 PipelineModuleOpen() (RenderWare, default pipelines start-up): clears the module's pipeline slots
// (RwEngineInstance + the offset in 0x6B4190, +0x3C..+0x5C), then sets up each default pipeline in turn
// (0x263698, 0x2637E8, 0x263740, 0x25F0B8). Returns 1 if all of them work; at the first failure tears down again
// (0x25EEB8) and returns 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025eef0 {
PS2X_DECOMP(0x25EEF0, PipelineModuleOpen, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kModuleOffset = 0x6B4190u;
    const uint32_t module = g.ld32(kModuleOffset) + rw_engine::kGlobals;
    setReg(ctx, 2, rw_engine::kGlobals);
    setReg(ctx, 3, module);
    g.st32(module + 0x5Cu, 0);
    for (uint32_t slot = 0x3Cu; slot <= 0x58u; slot += 4u)
        g.st32(module + slot, 0);
    for (const uint32_t setup : {0x263698u, 0x2637E8u, 0x263740u, 0x25F0B8u})
    {
        call(rdram, ctx, runtime, setup);
        if (reg64(ctx, 2) == 0)
        {
            call(rdram, ctx, runtime, 0x25EEB8u);
            return ret(ctx, 0);
        }
    }
    return ret(ctx, 1);
}
} // namespace fn_0025eef0

// ===== 0x25EF88 ReturnOne25EF88 (was 0025ef88_ReturnOne25EF88.cpp) =====
// 0x25EF88 ReturnOne25EF88(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_0025ef88 {
PS2X_DECOMP(0x25EF88, ReturnOne25EF88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, 1);
}
} // namespace fn_0025ef88

// ===== 0x25EF90 SetCurrentFrameAndNotify (was 0025ef90_SetCurrentFrameAndNotify.cpp) =====
// 0x25EF90 SetCurrentFrameAndNotify(unused, holder): with r = *holder: 0 when r's short at +0 is 0; else r+0x18 =
// r+4 and, unless bit 0 of r+0xC is set, the engine's callback at 0x730FE8(1, 0); returns 1.
#include "ps2x_decomp.h"
namespace fn_0025ef90 {
PS2X_DECOMP(0x25EF90, SetCurrentFrameAndNotify, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t r = g.ld32(arg(ctx, 1));
    setReg(ctx, 5, r);
    if (g.ld16(r) == 0)
        return ret(ctx, 0);
    const uint32_t bit = g.ld32(r + 0xCu) & 1u;
    const uint32_t w4 = g.ld32(r + 4u);
    g.st32(r + 0x18u, w4);
    setReg(ctx, 3, w4);
    if (bit != 0)
        return ret(ctx, 1);
    const uint32_t fn = g.ld32(0x730FE8u);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {1, 0});
    return ret(ctx, 1);
}
} // namespace fn_0025ef90

// ===== 0x25EFE8 Address5C12D0 (was 0025efe8_Address5C12D0.cpp) =====
// 0x25EFE8 Address5C12D0(): returns 0x5C12D0 (the address of a game table).
#include "ps2x_decomp.h"
namespace fn_0025efe8 {
PS2X_DECOMP(0x25EFE8, Address5C12D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x5C12D0u);
}
} // namespace fn_0025efe8

// ===== 0x25EFF8 CreateGsPacketBuffer (was 0025eff8_CreateGsPacketBuffer.cpp) =====
// 0x25EFF8 CreateGsPacketBuffer(): chain = 0x249108(); marks it (+0x2C = 1), then builds it with 0x304878(chain),
// 0x304B30(that, 0, 0x25EFE8(), 0) and 0x304360(that). Returns the chain when every step worked. If 0x249108 fails it
// only reports error {2, 0x24A120(0x80000006, 0x6AB7C0)} (0x24A068) and returns 0; if a later step fails it also
// destroys the chain (0x249198) first.
#include "ps2x_decomp.h"
namespace fn_0025eff8 {
PS2X_DECOMP(0x25EFF8, CreateGsPacketBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t chain = call(rdram, ctx, runtime, 0x249108u);
    const uint64_t chainv = reg64(ctx, 2);
    if (chainv != 0)
    {
        g.st32(chain + 0x2C, 1);
        setReg(ctx, 2, 1);
        const uint32_t a = call(rdram, ctx, runtime, 0x304878u, {chain});
        if (reg64(ctx, 2) != 0)
        {
            const uint32_t size = call(rdram, ctx, runtime, 0x25EFE8u);
            const uint32_t b = call(rdram, ctx, runtime, 0x304B30u, {a, 0, size, 0});
            if (reg64(ctx, 2) != 0)
            {
                call(rdram, ctx, runtime, 0x304360u, {b});
                if (reg64(ctx, 2) != 0)
                {
                    setReg64(ctx, 2, chainv);
                    ctx->pc = reg(ctx, 31);
                    return;
                }
            }
        }
        call(rdram, ctx, runtime, 0x249198u, {chain});
    }
    const uint32_t error = stackFrame.at(0);
    g.st32(error, 2);
    setReg(ctx, 2, 2);
    g.st32(error + 4, call(rdram, ctx, runtime, 0x24A120u, {0x80000006u, 0x6AB7C0u}));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    ret(ctx, 0);
}
} // namespace fn_0025eff8

// ===== 0x25F0B8 SetupRenderStateGroups25F0B8 (was 0025f0b8_SetupRenderStateGroups25F0B8.cpp) =====
// 0x25F0B8 SetupRenderStateGroups25F0B8(): fills the module's state table (module offset at 0x6B4188 into the engine
// globals) with the default object (0x25EFF8) and the four shared groups 0x265168(4 / 5 / 6 / 7), hands the default
// to 0x248558 and sets up group 6 (with 3, 5, 4) and group 7 (with 1, 2, 7) through 0x2485B8. Always 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025f0b8 {
PS2X_DECOMP(0x25F0B8, SetupRenderStateGroups25F0B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    const uint32_t standard = call(rdram, ctx, runtime, 0x25EFF8u, {});
    const uint32_t group4 = call(rdram, ctx, runtime, 0x265168u, {4u});
    const uint32_t group6 = call(rdram, ctx, runtime, 0x265168u, {6u});
    const uint32_t group5 = call(rdram, ctx, runtime, 0x265168u, {5u});
    const uint32_t group7 = call(rdram, ctx, runtime, 0x265168u, {7u});
    const uint32_t table = g.ld32(0x6B4188u) + rw_engine::kGlobals;
    g.st32(table + 0x44u, group5);
    g.st32(table + 0x40u, group4);
    g.st32(table + 0x20u, standard);
    g.st32(table + 0x24u, group6);
    g.st32(table + 0x28u, group6);
    g.st32(table + 0x2Cu, group6);
    g.st32(table + 0x30u, group7);
    g.st32(table + 0x34u, group7);
    g.st32(table + 0x3Cu, group7);
    call(rdram, ctx, runtime, 0x248558u, {standard, table});
    for (const uint32_t state : {3u, 5u, 4u})
        call(rdram, ctx, runtime, 0x2485B8u, {group6, state});
    for (const uint32_t state : {1u, 2u, 7u})
        call(rdram, ctx, runtime, 0x2485B8u, {group7, state});
    return ret(ctx, 1);
}
} // namespace fn_0025f0b8

// ===== 0x25F1C0 ResetGsState25F1C0 (was 0025f1c0_ResetGsState25F1C0.cpp) =====
// 0x25F1C0 ResetGsState25F1C0(): 0x2485B8(0, n) for n = 2, 1, 4, 5, 3 and 0x248558(0); then clears the words
// +0x24..+0x44 used by the engine-globals block at the offset in 0x6B4188, releases its +0x20 object (0x249198) and
// clears that too. v0 = the block's address.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025f1c0 {
PS2X_DECOMP(0x25F1C0, ResetGsState25F1C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    for (const uint32_t n : {2u, 1u, 4u, 5u, 3u})
        call(rdram, ctx, runtime, 0x2485B8u, {0, n});
    call(rdram, ctx, runtime, 0x248558u, {0});
    const uint32_t block = g.ld32(0x6B4188u) + rw_engine::kGlobals;
    setReg(ctx, 3, block);
    const uint32_t object = g.ld32(block + 0x20);
    for (const uint32_t at : {0x44u, 0x40u, 0x34u, 0x30u, 0x28u, 0x2Cu, 0x24u, 0x3Cu})
        g.st32(block + at, 0);
    call(rdram, ctx, runtime, 0x249198u, {object});
    const uint32_t b2 = g.ld32(0x6B4188u) + rw_engine::kGlobals;
    g.st32(b2 + 0x20, 0);
    ret(ctx, b2);
}
} // namespace fn_0025f1c0

// ===== 0x25F280 PointersToOffsets25F280 (was 0025f280_PointersToOffsets25F280.cpp) =====
// 0x25F280 PointersToOffsets25F280(obj): walks the command stream at obj+8 (words, kind in bits 28-30, count in the low 16 bits). Kind 1
// skips count + 1 16-byte units; kind 3 turns the word after it into (pointer - base) >> 4 (arithmetic), the index of the 16-byte unit it points at, base = obj+8's
// value, and steps 16 bytes; kinds 0, 6 and 7 end the walk; kinds 2, 4 and 5 don't advance (the game then loops
// for ever on the same word, as here). Returns 0 when a kind 3 entry was converted, else 1.
#include "ps2x_decomp.h"
namespace fn_0025f280 {
PS2X_DECOMP(0x25F280, PointersToOffsets25F280, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t at = g.ld32(obj + 8u);
    uint32_t result = 1;
    for (bool done = false; !done;)
    {
        const uint32_t command = g.ld32(at);
        switch ((command >> 28) & 7u)
        {
        case 1:
            at += ((command & 0xFFFFu) + 1u) << 4;
            break;
        case 3:
        {
            const uint32_t word = at + 4u, base = g.ld32(obj + 8u);
            g.st32(word, static_cast<uint32_t>(static_cast<int32_t>(g.ld32(word) - base) >> 4));
            result = 0;
            at = word + 0xCu;
            break;
        }
        case 0: case 6: case 7:
            done = true;
            break;
        default:
            break;
        }
    }
    return ret(ctx, result);
}
} // namespace fn_0025f280

// ===== 0x25F310 OffsetsToPointers25F310 (was 0025f310_OffsetsToPointers25F310.cpp) =====
// 0x25F310 OffsetsToPointers25F310(obj): walks the command stream at obj+8 (words, kind in bits 28-30, count in the low 16 bits). Kind 1
// skips count + 1 16-byte units; kind 3 turns the word after it into base + (index << 4), the pointer back, base = obj+8's
// value, and steps 16 bytes; kinds 0, 6 and 7 end the walk; kinds 2, 4 and 5 don't advance (the game then loops
// for ever on the same word, as here). Returns 0 when a kind 3 entry was converted, else 1.
#include "ps2x_decomp.h"
namespace fn_0025f310 {
PS2X_DECOMP(0x25F310, OffsetsToPointers25F310, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t at = g.ld32(obj + 8u);
    uint32_t result = 1;
    for (bool done = false; !done;)
    {
        const uint32_t command = g.ld32(at);
        switch ((command >> 28) & 7u)
        {
        case 1:
            at += ((command & 0xFFFFu) + 1u) << 4;
            break;
        case 3:
        {
            const uint32_t word = at + 4u, base = g.ld32(obj + 8u);
            g.st32(word, base + (g.ld32(word) << 4));
            result = 0;
            at = word + 0xCu;
            break;
        }
        case 0: case 6: case 7:
            done = true;
            break;
        default:
            break;
        }
    }
    return ret(ctx, result);
}
} // namespace fn_0025f310

// ===== 0x25F3A8 StreamWriteItemList25F3A8 (was 0025f3a8_StreamWriteItemList25F3A8.cpp) =====
// 0x25F3A8 StreamWriteItemList25F3A8(stream, object): writes an object's item-list extension (one of two twins, see 0x25F820). Only when the flags word
// (+8 of the object) has bit 24 set: every item in the object's list (object + [0x6B41B0]: a count, then pointers) is first
// prepared (0x263888); then a chunk header is written (0x249BD0: type 1, length 0x25F7A8(object) - 12, version 0x37002,
// build 0x65) and the word at [gp-0x79B8], and for each item its data length, 0x25F280(item + 0x18), the data
// itself, 0x25F310(item + 0x18) and 0x321B90(item, the end of its data). Returns the stream (also when the flag is
// clear), NULL when a write fails.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0025f3a8 {
PS2X_DECOMP(0x25F3A8, StreamWriteItemList25F3A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), object = arg(ctx, 1), gp = reg(ctx, 28);
    Frame frame(ctx, 0x80);
    const int saved[] = {19, 20, 16, 17, 18, 21};
    const uint32_t at[] = {0x40, 0x30, 0x70, 0x60, 0x50, 0x20};
    for (int i = 0; i < 6; ++i)
        std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    if ((g.ld32(object + 8u) & 0x1000000u) == 0)
        return ret(ctx, stream);
    const uint32_t list = g.ld32(object + g.ld32(0x6B41B0u));
    const uint32_t sizeFn = 0x25F7A8u, word = gp - 0x79B8u;
    const uint32_t count = g.ld32(list);
    for (uint32_t i = 0; i < count; ++i)
        call(rdram, ctx, runtime, 0x263888u, {g.ld32(list + 4u + 4u * i)});
    const uint32_t size = call(rdram, ctx, runtime, sizeFn, {object});
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 1u, size - 12u, 0x37002u, 0x65u}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, word, 4u}) == 0)
        return ret(ctx, 0);
    const uint32_t length = frame.at(0), tag = frame.at(4);
    for (uint32_t i = 0; i < g.ld32(list); ++i)
    {
        const uint32_t item = g.ld32(list + 4u + 4u * i), body = item + 0x18u;
        g.st32(length, g.ld32(item + 8u) - (g.ld32(body + 8u) - item));
        if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, length, 4u}) == 0)
            return ret(ctx, 0);
        g.st32(tag, call(rdram, ctx, runtime, 0x25F280u, {body}));
        if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, tag, 4u}) == 0)
            return ret(ctx, 0);
        if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, g.ld32(body + 8u), g.ld32(length)}) == 0)
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x25F310u, {body});
        call(rdram, ctx, runtime, 0x321B90u, {item, item + g.ld32(item + 8u) + 0x18u});
    }
    return ret(ctx, stream);
}
} // namespace fn_0025f3a8

// ===== 0x25F538 NativeDataStreamRead25F538 (was 0025f538_NativeDataStreamRead25F538.cpp) =====
// 0x25F538 NativeDataStreamRead25F538(stream, object): reads an object's PS2 native data blocks: a struct chunk
// (0x249C28 type 1, version 0x35000..0x37002 else error 0x80000004) whose first word must be 4; the object's block
// list (at the offset in 0x6B41B0) is the one already there when its first word matches +0x24, else made (0x264E90).
// For each of its count blocks: a size, a block of size + 0x247 bytes (engine malloc, hint 0x3050D) headed {0, 0,
// size + 0x22F, object, &slot, 0x263888}, an alignment flag (data at 64 bytes past the header, or 128 when the flag
// is set), the 0x1B0-byte state after the header cleared, the data read, set up (0x25F310) and flushed from the data
// cache (0x321B90). Any short read or failed malloc returns 0; else the object.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_0025f538 {
PS2X_DECOMP(0x25F538, NativeDataStreamRead25F538, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0xB0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0), object = arg(ctx, 1);
    const uint32_t error = frame.at(0), version = frame.at(0x10), word = frame.at(0x14);
    const uint32_t size = frame.at(0x18), aligned = frame.at(0x1C);

    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 1, 0, version}) == 0)
        return ret(ctx, 0);
    if (g.ld32(version) - 0x35000u >= 0x2003u)
    {
        g.st32(error, 2);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000004u}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, word, 4}) != 4 || g.ld32(word) != 4)
        return ret(ctx, 0);

    const uint32_t offset = g.ld32(0x6B41B0u);
    uint32_t slot = object + offset;
    const uint32_t list = g.ld32(slot);
    if (list == 0 || g.ld32(list) != g.ld32(object + 0x24u))
        slot = call(rdram, ctx, runtime, 0x264E90u, {object + offset, g.ld32(object + 0x24u)});
    const uint32_t blocks = g.ld32(slot);
    const int32_t count = static_cast<int32_t>(g.ld32(blocks));
    uint32_t at = blocks + 4u;
    for (int32_t i = 0; i < count; ++i, at += 4u)
    {
        if (call(rdram, ctx, runtime, 0x24D518u, {stream, size, 4}) != 4)
            return ret(ctx, 0);
        const uint32_t block = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {g.ld32(size) + 0x247u, 0x3050Du});
        g.st32(at, block);
        if (block == 0)
            return ret(ctx, 0);
        g.st32(block, 0);
        g.st32(g.ld32(at) + 4u, 0);
        g.st32(g.ld32(at) + 0xCu, object);
        g.st32(g.ld32(at) + 8u, g.ld32(size) + 0x22Fu);
        g.st32(g.ld32(at) + 0x10u, at);
        g.st32(g.ld32(at) + 0x14u, 0x263888u);
        const uint32_t header = g.ld32(at), state = header + 0x18u;
        if (call(rdram, ctx, runtime, 0x24D518u, {stream, aligned, 4}) != 4)
            return ret(ctx, 0);
        g.st32(header + 0x18u, 0);
        g.st32(state + 4u, 0);
        call(rdram, ctx, runtime, 0x3124F4u, {state, 0, 0x1B0});
        uint32_t data = (header + 0x207u) & ~0x3Fu;
        g.st32(state + 8u, data);
        if (g.ld32(aligned) != 0)
        {
            data = (data + 0x7Fu) & ~0x7Fu;
            g.st32(state + 8u, data);
        }
        if (call(rdram, ctx, runtime, 0x24D518u, {stream, g.ld32(state + 8u), g.ld32(size)}) != g.ld32(size))
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x25F310u, {state});
        const uint32_t written = g.ld32(at);
        call(rdram, ctx, runtime, 0x321B90u, {written, written + g.ld32(written + 8u) + 0x18u});
    }
    return ret(ctx, object);
}
} // namespace fn_0025f538

// ===== 0x25F7A8 MorphDataSize (was 0025f7a8_MorphDataSize.cpp) =====
// 0x25F7A8 MorphDataSize(obj): 0 without flag 0x1000000 at +8; else 0x10 plus, for each entry of the list at obj + the
// offset in 0x6B41B0 ({count, entries...}), 8 + entry's +8 - (entry's +0x20 - entry).
#include "ps2x_decomp.h"
namespace fn_0025f7a8 {
PS2X_DECOMP(0x25F7A8, MorphDataSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flag = g.ld32(obj + 8u) & 0x1000000u;
    setReg(ctx, 3, 0x1000000u);
    setReg(ctx, 6, 0);
    if (flag == 0)
        return ret(ctx, 0);
    const uint32_t list = g.ld32(obj + g.ld32(0x6B41B0u));
    const uint32_t count = g.ld32(list);
    setReg(ctx, 9, count);
    setReg(ctx, 8, 0);
    uint32_t size = 0x10u;
    if (count == 0)
    {
        setReg(ctx, 2, list);
        setReg(ctx, 6, size);
        return ret(ctx, size);
    }
    uint32_t at = list + 4u, i = 0;
    for (;;)
    {
        const uint32_t entry = g.ld32(at);
        size += 8u;
        i++;
        at += 4u;
        const uint32_t start = g.ld32(entry + 0x20u) - entry;
        const uint32_t part = g.ld32(entry + 8u) - start;
        size += part;
        setReg(ctx, 4, entry);
        setReg(ctx, 3, start);
        setReg(ctx, 2, part);
        setReg(ctx, 5, i < count ? 1u : 0u);
        if (!(i < count))
            break;
    }
    setReg(ctx, 8, i);
    setReg(ctx, 7, at);
    setReg(ctx, 6, size);
    return ret(ctx, size);
}
} // namespace fn_0025f7a8

// ===== 0x25F820 StreamWriteItemList25F820 (was 0025f820_StreamWriteItemList25F820.cpp) =====
// 0x25F820 StreamWriteItemList25F820(stream, object): writes an object's item-list extension (the twin of 0x25F3A8 for another object type). Only when the flags word
// (+8 of 0x25C620(object)) has bit 24 set: every item in the object's list (object + [gp-0x6EBC]: a count, then pointers) is first
// prepared (0x263888); then a chunk header is written (0x249BD0: type 1, length 0x25FC28(object) - 12, version 0x37002,
// build 0x65) and the word at [gp-0x79B4], and for each item its data length, 0x25F280(item + 0x18), the data
// itself, 0x25F310(item + 0x18) and 0x321B90(item, the end of its data). Returns the stream (also when the flag is
// clear), NULL when a write fails.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0025f820 {
PS2X_DECOMP(0x25F820, StreamWriteItemList25F820, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), object = arg(ctx, 1), gp = reg(ctx, 28);
    Frame frame(ctx, 0x80);
    const int saved[] = {19, 20, 16, 17, 18, 21};
    const uint32_t at[] = {0x40, 0x30, 0x70, 0x60, 0x50, 0x20};
    for (int i = 0; i < 6; ++i)
        std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t flags = g.ld32(call(rdram, ctx, runtime, 0x25C620u, {object}) + 8u);
    const uint32_t offset = g.ld32(gp - 0x6EBCu);
    if ((flags & 0x1000000u) == 0)
        return ret(ctx, stream);
    const uint32_t list = g.ld32(object + offset);
    const uint32_t sizeFn = 0x25FC28u, word = gp - 0x79B4u;
    const uint32_t count = g.ld32(list);
    for (uint32_t i = 0; i < count; ++i)
        call(rdram, ctx, runtime, 0x263888u, {g.ld32(list + 4u + 4u * i)});
    const uint32_t size = call(rdram, ctx, runtime, sizeFn, {object});
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 1u, size - 12u, 0x37002u, 0x65u}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, word, 4u}) == 0)
        return ret(ctx, 0);
    const uint32_t length = frame.at(0), tag = frame.at(4);
    for (uint32_t i = 0; i < g.ld32(list); ++i)
    {
        const uint32_t item = g.ld32(list + 4u + 4u * i), body = item + 0x18u;
        g.st32(length, g.ld32(item + 8u) - (g.ld32(body + 8u) - item));
        if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, length, 4u}) == 0)
            return ret(ctx, 0);
        g.st32(tag, call(rdram, ctx, runtime, 0x25F280u, {body}));
        if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, tag, 4u}) == 0)
            return ret(ctx, 0);
        if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, g.ld32(body + 8u), g.ld32(length)}) == 0)
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x25F310u, {body});
        call(rdram, ctx, runtime, 0x321B90u, {item, item + g.ld32(item + 8u) + 0x18u});
    }
    return ret(ctx, stream);
}
} // namespace fn_0025f820

// ===== 0x25F9B0 NativeDataStreamReadB25F9B0 (was 0025f9b0_NativeDataStreamReadB25F9B0.cpp) =====
// 0x25F9B0 NativeDataStreamReadB25F9B0(stream, object): the same reader as 0x25F538 for the other object kind:
// first 0x25C620(object), then the struct chunk (0x249C28 type 1, version 0x35000..0x37002 else error 0x80000004)
// whose first word must be 4; the block list sits at the offset in 0x6B41B4 and must hold the halfword at +4 of
// the object's +0x78 (else it is made, 0x264E90). Each block: a size, size + 0x247 bytes (engine malloc, hint
// 0x3050D) headed {0, 0, size + 0x22F, object, &slot, 0x263888}, an alignment flag, the state cleared, the data
// read, set up (0x25F310) and flushed (0x321B90). Any short read or failed malloc returns 0; else the object.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_0025f9b0 {
PS2X_DECOMP(0x25F9B0, NativeDataStreamReadB25F9B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0xB0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0), object = arg(ctx, 1);
    const uint32_t error = frame.at(0), version = frame.at(0x10), word = frame.at(0x14);
    const uint32_t size = frame.at(0x18), aligned = frame.at(0x1C);

    call(rdram, ctx, runtime, 0x25C620u, {object});
    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 1, 0, version}) == 0)
        return ret(ctx, 0);
    if (g.ld32(version) - 0x35000u >= 0x2003u)
    {
        g.st32(error, 2);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000004u}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, word, 4}) != 4 || g.ld32(word) != 4)
        return ret(ctx, 0);

    const uint32_t offset = g.ld32(0x6B41B4u);
    uint32_t slot = object + offset;
    const uint32_t list = g.ld32(slot);
    if (list == 0 || g.ld32(list) != g.ld16(g.ld32(object + 0x78u) + 4u))
        slot = call(rdram, ctx, runtime, 0x264E90u, {object + offset, g.ld16(g.ld32(object + 0x78u) + 4u)});
    const uint32_t blocks = g.ld32(slot);
    const int32_t count = static_cast<int32_t>(g.ld32(blocks));
    uint32_t at = blocks + 4u;
    for (int32_t i = 0; i < count; ++i, at += 4u)
    {
        if (call(rdram, ctx, runtime, 0x24D518u, {stream, size, 4}) != 4)
            return ret(ctx, 0);
        const uint32_t block = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {g.ld32(size) + 0x247u, 0x3050Du});
        g.st32(at, block);
        if (block == 0)
            return ret(ctx, 0);
        g.st32(block, 0);
        g.st32(g.ld32(at) + 4u, 0);
        g.st32(g.ld32(at) + 0xCu, object);
        g.st32(g.ld32(at) + 8u, g.ld32(size) + 0x22Fu);
        g.st32(g.ld32(at) + 0x10u, at);
        g.st32(g.ld32(at) + 0x14u, 0x263888u);
        const uint32_t header = g.ld32(at), state = header + 0x18u;
        if (call(rdram, ctx, runtime, 0x24D518u, {stream, aligned, 4}) != 4)
            return ret(ctx, 0);
        g.st32(header + 0x18u, 0);
        g.st32(state + 4u, 0);
        call(rdram, ctx, runtime, 0x3124F4u, {state, 0, 0x1B0});
        uint32_t data = (header + 0x207u) & ~0x3Fu;
        g.st32(state + 8u, data);
        if (g.ld32(aligned) != 0)
        {
            data = (data + 0x7Fu) & ~0x7Fu;
            g.st32(state + 8u, data);
        }
        if (call(rdram, ctx, runtime, 0x24D518u, {stream, g.ld32(state + 8u), g.ld32(size)}) != g.ld32(size))
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x25F310u, {state});
        const uint32_t written = g.ld32(at);
        call(rdram, ctx, runtime, 0x321B90u, {written, written + g.ld32(written + 8u) + 0x18u});
    }
    return ret(ctx, object);
}
} // namespace fn_0025f9b0

// ===== 0x25FC28 InstanceDataSize (was 0025fc28_InstanceDataSize.cpp) =====
// 0x25FC28 InstanceDataSize(obj): 0 unless the geometry from 0x25C620(obj) has flag 0x1000000 (+8). Otherwise
// 16 plus, for each entry in the list in obj's plugin data (offset at 0x6B41B4; count first, then pointers), 8 plus
// the entry's size (+8) minus the gap between the entry and its data (+0x20).
#include "ps2x_decomp.h"
namespace fn_0025fc28 {
PS2X_DECOMP(0x25FC28, InstanceDataSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint32_t obj = arg(ctx, 0);
    const uint32_t geometry = call(rdram, ctx, runtime, 0x25C620u);
    if ((g.ld32(geometry + 8) & 0x1000000u) == 0)
    {
        setReg(ctx, 3, 0);
        return ret(ctx, 0);
    }
    uint32_t size = 0x10;
    const uint32_t list = g.ld32(obj + g.ld32(0x6B41B4u));
    const uint32_t count = g.ld32(list);
    if (count != 0)
    {
        uint32_t i = 0, at = list + 4;
        do
        {
            const uint32_t entry = g.ld32(at);
            ++i;
            at += 4;
            const uint32_t gap = g.ld32(entry + 0x20) - entry;
            size = size + 8 + (g.ld32(entry + 8) - gap);
        } while (i < count);
    }
    ret(ctx, size);
}
} // namespace fn_0025fc28

// ===== 0x25FCC0 RenderIfFlagged (was 0025fcc0_RenderIfFlagged.cpp) =====
// 0x25FCC0 RenderIfFlagged(obj, frame): when the object's flag byte (+2) shares a bit with the current camera's
// byte +0x62 (camera at 0x6B3630), or, with no camera, has bit 0 set, calls 0x261F38(obj, frame + 0x10) with
// f12 / f13 = the frame's floats +0x50 / +0x54. Returns obj.
#include "ps2x_decomp.h"
namespace fn_0025fcc0 {
PS2X_DECOMP(0x25FCC0, RenderIfFlagged, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), frame = arg(ctx, 1);
    const uint32_t camera = g.ld32(0x6B3630u);
    const bool draw = camera != 0 ? (g.ld8(o + 2) & g.ld8(camera + 0x62)) != 0 : (g.ld8(o + 2) & 1) != 0;
    if (draw)
    {
        ctx->f[13] = g.ldf(frame + 0x54);
        ctx->f[12] = g.ldf(frame + 0x50);
        setReg64(ctx, 4, obj);
        call(rdram, ctx, runtime, 0x261F38u, {o, frame + 0x10});
    }
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025fcc0

// ===== 0x25FD40 Call261F38WithFloats50 (was 0025fd40_Call261F38WithFloats50.cpp) =====
// 0x25FD40 Call261F38WithFloats50(dst, src): 0x261F38(dst, src + 0x10) with f12 / f13 = the floats at src + 0x50 /
// src + 0x54; returns dst.
#include "ps2x_decomp.h"
namespace fn_0025fd40 {
PS2X_DECOMP(0x25FD40, Call261F38WithFloats50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    ctx->f[13] = g.ldf(src + 0x54u);
    ctx->f[12] = g.ldf(src + 0x50u);
    setReg(ctx, 5, src + 0x10u);
    call(rdram, ctx, runtime, 0x261F38u);
    return ret(ctx, dst);
}
} // namespace fn_0025fd40

// ===== 0x25FD80 EnsureInstanceMatrices (was 0025fd80_EnsureInstanceMatrices.cpp) =====
// 0x25FD80 EnsureInstanceMatrices(atomic, inst): inst +0xC = the skin object (+0x54 of atomic's geometry, atomic
// +0x18). Makes sure the word array for it has as many entries as the skin's halfword +4 (0x264E90 ResizeWordArray
// when missing or different): in the geometry's plugin data (offset at 0x6B41B0) when the geometry's count (+0x18)
// is 1, else in atomic's plugin data (offset at gp-0x6EB8). inst +0x10 = the array pointer, also returned.
#include "ps2x_decomp.h"
namespace fn_0025fd80 {
PS2X_DECOMP(0x25FD80, EnsureInstanceMatrices, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint32_t atomic = arg(ctx, 0), inst = arg(ctx, 1);
    const uint32_t geometry = g.ld32(atomic + 0x18);
    g.st32(inst + 0xC, g.ld32(geometry + 0x54));
    const uint32_t gpOffset = g.ld32(reg(ctx, 28) - 0x6EB8u);
    const bool single = g.ld32(geometry + 0x18) == 1;
    const uint32_t offset = single ? g.ld32(0x6B41B0u) : gpOffset;
    const uint32_t owner = single ? geometry : atomic;
    const uint32_t skin = g.ld32(geometry + 0x54);
    const uint32_t holder = owner + offset;
    const uint32_t array = g.ld32(holder);
    setReg(ctx, 4, skin);
    setReg(ctx, 5, holder);
    setReg(ctx, single ? 7 : 6, offset);
    if (single)
        setReg(ctx, 6, geometry);
    bool resize = array == 0;
    if (!resize)
    {
        const uint32_t count = g.ld32(array), wanted = g.ld16(skin + 4);
        setReg(ctx, 3, count);
        setReg(ctx, 2, wanted);
        resize = count != wanted;
    }
    uint32_t result = holder;
    if (resize)
        result = call(rdram, ctx, runtime, 0x264E90u, {owner + offset, g.ld16(skin + 4)});
    const uint32_t value = g.ld32(result);
    g.st32(inst + 0x10, value);
    ret(ctx, value);
}
} // namespace fn_0025fd80

// ===== 0x25FE40 DoNothing_25FE40 (was 0025fe40_DoNothing_25FE40.cpp) =====
// 0x25FE40 DoNothing_25FE40(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0025fe40 {
PS2X_DECOMP(0x25FE40, DoNothing_25FE40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0025fe40

// ===== 0x25FE48 CopyCountAndArea (was 0025fe48_CopyCountAndArea.cpp) =====
// 0x25FE48 CopyCountAndArea(src, dst): dst+0x20 = the count at +0x18 of src's +0x18; when that is 2 or more, also
// dst+0x1C = src's floats +0x58 * +0x5C.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_0025fe48 {
PS2X_DECOMP(0x25FE48, CopyCountAndArea, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0), dst = arg(ctx, 1);
    const uint32_t inner = g.ld32(src + 0x18u);
    const int32_t count = static_cast<int32_t>(g.ld32(inner + 0x18u));
    setReg64(ctx, 6, reg64(ctx, 4));
    setReg(ctx, 2, inner);
    setReg(ctx, 3, static_cast<uint32_t>(count));
    setReg(ctx, 4, count < 2 ? 1u : 0u);
    g.st32(dst + 0x20u, static_cast<uint32_t>(count));
    if (count < 2)
    {
        ctx->pc = reg(ctx, 31);
        return;
    }
    setReg(ctx, 2, src + 0x4Cu);
    ctx->f[1] = g.ldf(src + 0x5Cu);
    ctx->f[0] = mul_s(g.ldf(src + 0x58u), ctx->f[1]);
    g.stf(dst + 0x1Cu, ctx->f[0]);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025fe48

// ===== 0x25FE80 UpdateMeshDirtyFlags25FE80 (was 0025fe80_UpdateMeshDirtyFlags25FE80.cpp) =====
// 0x25FE80 UpdateMeshDirtyFlags25FE80(atomic, inst): rebuilds the instance key (+0x18) from the geometry
// (mesh-header short +6, geometry flag byte & 0x9F, geometry byte +0x18) and clears bit 0 of the instance flags
// (+0x14). With a cached copy (inst+0x10 -> +4, +0x18 in), a changed key sets 8 (format bytes differ) or 4,
// a geometry with locked lists (+0xC) sets 8 or 2 | count << 3, and a moved atomic (+0x4C bit 0, shorts
// +0x52/+0x50 against copy +0x28/+0x24) sets 4. Native geometry (flag 0x1000000) is left alone.
#include "ps2x_decomp.h"
namespace fn_0025fe80 {
PS2X_DECOMP(0x25FE80, UpdateMeshDirtyFlags25FE80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t atomic = arg(ctx, 0), inst = arg(ctx, 1);
    const uint32_t geom = g.ld32(atomic + 0x18u);
    const uint32_t native = g.ld32(geom + 8u) & 0x1000000u;
    if (native != 0)
        return ret(ctx, native);
    const uint32_t key = g.ld16(g.ld32(inst + 0xCu) + 6u) | ((g.ld8(geom + 8u) & 0x9Fu) << 16) |
                         (static_cast<uint32_t>(g.ld8(geom + 0x18u)) << 24);
    const uint32_t flags = g.ld32(inst + 0x14u) & 0xFFFFFFFEu;
    g.st32(inst + 0x18u, key);
    g.st32(inst + 0x14u, flags);
    const uint32_t cachedBase = g.ld32(g.ld32(inst + 0x10u) + 4u);
    if (cachedBase == 0)
        return ret(ctx, 0);
    const uint32_t cached = cachedBase + 0x18u;
    const uint32_t oldKey = g.ld32(cached + 0x10u);
    if (key != oldKey)
    {
        const bool formatChanged = ((key >> 16) & 0xFFu) != ((oldKey >> 16) & 0xFFu) || (key >> 24) != (oldKey >> 24);
        g.st32(inst + 0x14u, flags | (formatChanged ? 8u : 4u));
    }
    const uint32_t locked = g.ld16(geom + 0xCu);
    if (locked != 0)
    {
        if ((locked & 1u) != 0)
            g.st32(inst + 0x14u, g.ld32(inst + 0x14u) | 8u);
        else
        {
            uint32_t f = g.ld32(inst + 0x14u) | 2u;
            g.st32(inst + 0x14u, f);
            f |= static_cast<uint32_t>(g.ld16(geom + 0xCu)) << 3;
            g.st32(inst + 0x14u, f);
        }
    }
    const uint32_t moved = g.ld32(atomic + 0x4Cu) & 1u;
    if (moved == 0)
        return ret(ctx, 0);
    if (g.ld32(cached + 0x28u) != static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(atomic + 0x52u)))))
    {
        const uint32_t f = g.ld32(inst + 0x14u) | 4u;
        g.st32(inst + 0x14u, f);
        return ret(ctx, f);
    }
    const uint32_t y = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(atomic + 0x50u))));
    if (g.ld32(cached + 0x24u) == y)
        return ret(ctx, y);
    const uint32_t f = g.ld32(inst + 0x14u) | 4u;
    g.st32(inst + 0x14u, f);
    return ret(ctx, f);
}
} // namespace fn_0025fe80

// ===== 0x25FFA8 ClearChildCAndBit0 (was 0025ffa8_ClearChildCAndBit0.cpp) =====
// 0x25FFA8 ClearChildCAndBit0(obj): obj->+0x18->+0xC (16-bit) = 0 and bit 0 of obj+0x4C cleared; returns the flags.
#include "ps2x_decomp.h"
namespace fn_0025ffa8 {
PS2X_DECOMP(0x25FFA8, ClearChildCAndBit0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0x18);
    g.st16(t1 + 0xC, 0);
    const uint32_t t2 = g.ld32(obj + 0x4C) & 0xFFFFFFFEu;
    g.st32(obj + 0x4C, t2);
    ret(ctx, t2);
}
} // namespace fn_0025ffa8

// ===== 0x25FFC8 TransformByParentLTM (was 0025ffc8_TransformByParentLTM.cpp) =====
// 0x25FFC8 TransformByParentLTM(object, request): 0x24B670(request->word_0, RwFrameGetLTM(object's frame at +4),
// the current camera (RwEngineInstance's first word) + 0x20). Returns what that returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025ffc8 {
PS2X_DECOMP(0x25FFC8, TransformByParentLTM, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0), request = arg(ctx, 1);
    const uint32_t cameraPart = g.ld32(rw_engine::kGlobals) + 0x20u;
    const uint32_t ltm = call(rdram, ctx, runtime, 0x226528u, {g.ld32(object + 4u)});
    call(rdram, ctx, runtime, 0x24B670u, {g.ld32(request), ltm, cameraPart});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025ffc8

// ===== 0x260018 SphereInFrustum260018 (was 00260018_SphereInFrustum260018.cpp) =====
// 0x260018 SphereInFrustum(object, out): *out = 2 (outside); takes object's bounding sphere (0x254CF0) and tests
// it against the six planes (stride 0x14: normal, distance) of the current camera (RwEngineInstance +0, plugin
// offset *0x6B4170, planes at +0x60). The first plane whose signed distance is above -radius sets *out = 1 and
// stops. Returns 5 - that plane's index, or -1 when none did.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include "upper_fpu.h"
namespace fn_00260018 {
PS2X_DECOMP(0x260018, SphereInFrustum260018, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t out = arg(ctx, 1);
    g.st32(out, 2);
    const uint32_t sphere = call(rdram, ctx, runtime, 0x254CF0u);
    const uint32_t camera = g.ld32(rw_engine::kGlobals) + g.ld32(0x6B4170u);
    uint32_t plane = camera + 0x60u;
    // plane 0 keeps the distance in f1 and -radius in f0; the later ones swap them, as the game's code does
    float f1 = mul_s(g.ldf(sphere), g.ldf(camera + 0x60u));
    float f5 = g.ldf(plane + 4u);
    float f4 = mul_s(g.ldf(sphere + 4u), f5);
    float f2 = g.ldf(plane + 8u);
    float f3 = mul_s(g.ldf(sphere + 8u), f2);
    f5 = g.ldf(plane + 0xCu);
    float f0 = neg_s(g.ldf(sphere + 0xCu));
    f1 = add_s(f1, f4);
    f1 = add_s(f1, f3);
    f1 = sub_s(f1, f5);
    bool inside = lt_s(f0, f1);
    int32_t left = 5;
    while (!inside) {
        --left;
        if (left == -1)
            break;
        plane += 0x14u;
        f1 = g.ldf(plane);
        f5 = g.ldf(plane + 4u);
        f0 = mul_s(g.ldf(sphere), f1);
        f4 = mul_s(g.ldf(sphere + 4u), f5);
        f2 = g.ldf(plane + 8u);
        f5 = g.ldf(plane + 0xCu);
        f3 = mul_s(g.ldf(sphere + 8u), f2);
        f1 = neg_s(g.ldf(sphere + 0xCu));
        f0 = add_s(f0, f4);
        f0 = add_s(f0, f3);
        f0 = sub_s(f0, f5);
        inside = lt_s(f1, f0);
    }
    ctx->f[0] = f0; ctx->f[1] = f1; ctx->f[2] = f2; ctx->f[3] = f3; ctx->f[4] = f4; ctx->f[5] = f5;
    if (inside)
        g.st32(out, 1);
    return ret(ctx, static_cast<uint32_t>(left));
}
} // namespace fn_00260018

// ===== 0x260110 SetPrimitiveMode (was 00260110_SetPrimitiveMode.cpp) =====
// 0x260110 SetPrimitiveMode(obj, kind): picks a primitive mode for obj from the flags word at *obj->info (+0xC)
// and writes it to obj+0x29, with a flag byte built from the global byte at 0x6B3550 at obj+0x28:
//   bit 0 -> 4 / g; low byte 0 or bit 1 -> 3 / g|4; bit 4 -> 4 / g; bit 3 -> 2 / g|0x10;
//   otherwise (bit 5 ? 6 : 1) / g|0x14. Unless kind == 2, bit 1 is then ORed into obj+0x28. Returns 2 when
// kind == 2, else the new +0x28 byte.
#include "ps2x_decomp.h"
namespace fn_00260110 {
PS2X_DECOMP(0x260110, SetPrimitiveMode, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flags = g.ld32(g.ld32(obj + 0xCu));
    const uint8_t global = g.ld8(0x6B3550u);
    uint8_t mode, bits;
    if (flags & 1u) {
        mode = 4; bits = global;
    } else if ((flags & 0xFFu) == 0 || (flags & 2u)) {
        mode = 3; bits = global | 4u;
    } else if (flags & 0x10u) {
        mode = 4; bits = global;
    } else if (flags & 8u) {
        mode = 2; bits = global | 0x10u;
    } else {
        mode = (flags & 0x20u) ? 6 : 1; bits = global | 0x14u;
    }
    g.st8(obj + 0x29u, mode);
    g.st8(obj + 0x28u, bits);
    if (reg64(ctx, 5) == 2)
        return ret(ctx, 2);
    const uint8_t updated = g.ld8(obj + 0x28u) | 2u;
    g.st8(obj + 0x28u, updated);
    return ret(ctx, updated);
}
} // namespace fn_00260110

// ===== 0x2601D8 CopyFlagBit6 (was 002601d8_CopyFlagBit6.cpp) =====
// 0x2601D8 CopyFlagBit6(obj, p): p+0x2A (byte) = bit 6 of obj->+0x18->+8; returns it.
#include "ps2x_decomp.h"
namespace fn_002601d8 {
PS2X_DECOMP(0x2601D8, CopyFlagBit6, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 0x18);
    const uint32_t t2 = (g.ld32(t1 + 8) >> 6) & 1;
    g.st8(p + 0x2A, static_cast<uint8_t>(t2));
    ret(ctx, t2);
}
} // namespace fn_002601d8

// ===== 0x2601F0 LightAtomic2601F0 (was 002601f0_LightAtomic2601F0.cpp) =====
// 0x2601F0 LightAtomic2601F0(data) (RenderWare's per-atomic lighting setup): for the atomic at data +8 whose geometry
// (atomic +0x18) has the light flag (+8 bit 0x20): the engine's light pass counter (0x730FD2) goes up; the atomic's
// frame matrix (0x226528 RwFrameGetLTM) is copied to sp + 0x10 (0x24B9F0) and its inverse scale (1 / length of the
// matrix's first row, 1 when the matrix flags +0xC say orthonormal (3)) put at sp + 0x50 / 0x54; the world's
// directional lights are applied through 0x25C0F0 with the callback 0x25FCC0 (data block sp, sp + 0 = the world's
// ambient colour); then, for each world sector the atomic is in (list at atomic +0x64, each entry's sector +8 with its
// light list at +0x40), each local light not done this pass (+0x3C), whose type mask (+2) matches the atomic's
// (+0x62), is marked done and applied (0x25FD40) when the atomic's bounding sphere (0x254CF0) reaches it (distance
// under sphere radius + light radius +0x14). The light-to-sphere vector is left at sp + 0x60.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_002601f0 {
PS2X_DECOMP(0x2601F0, LightAtomic2601F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x100);
    static const uint32_t kAt[8] = {0xF0, 0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80}; // s0-s7
    for (int i = 0; i < 8; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x70), reg64(ctx, 31));
    auto finish = [&]()
    {
        for (int i = 0; i < 8; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t sp = frame.at(0);
    float *f = ctx->f;

    const uint32_t atomic = g.ld32(reg(ctx, 4) + 8u);
    const uint32_t geometry = g.ld32(atomic + 0x18u);
    if ((g.ld32(geometry + 8u) & 0x20u) == 0)
    {
        setReg(ctx, 2, 0);
        return finish();
    }
    const uint32_t engine = 0x730FC8u;
    g.st16(engine + 0xAu, static_cast<uint16_t>(g.ld16(engine + 0xAu) + 1u));
    const uint32_t ltm = call(rdram, ctx, runtime, 0x226528u, {g.ld32(atomic + 4u)});
    setReg64(ctx, 16, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x24B9F0u, {sp + 0x10u, ltm});
    setReg64(ctx, 5, reg64(ctx, 16));
    f[0] = g.ldf(sp + 0x30u);
    if ((g.ld32(ltm + 0xCu) & 3u) == 3u) // orthonormal: scale 1
    {
        f[0] = 1.0f;
        g.stf(sp + 0x54u, f[0]);
        g.stf(sp + 0x50u, f[0]);
    }
    else
    {
        f[2] = g.ldf(sp + 0x34u);
        f[0] = mul_s(f[0], f[0]);
        f[1] = g.ldf(sp + 0x38u);
        f[2] = mul_s(f[2], f[2]);
        f[1] = mul_s(f[1], f[1]);
        f[0] = add_s(f[0], f[2]);
        f[0] = add_s(f[0], f[1]);
        f[2] = sqrt_s(f[0]);
        f[1] = 0.0f;
        const bool positive = setCC(ctx, lt_s(f[1], f[2]));
        g.stf(sp + 0x50u, f[2]);
        if (positive)
        {
            f[0] = div_s(1.0f, f[2]);
            g.stf(sp + 0x54u, f[0]);
        }
        else
            g.stf(sp + 0x54u, f[2]);
    }

    const uint32_t world = g.ld32(geometry + 0x54u);
    g.st32(sp, g.ld32(g.ld32(world + 0xCu) + world + 0x18u) + 0xCu);
    setReg(ctx, 3, g.ld32(world + 0xCu) + world);
    const uint32_t sectors = atomic + 0x64u; // the list head (and its end)
    setReg(ctx, 21, sectors);
    call(rdram, ctx, runtime, 0x25C0F0u, {0x25FCC0u, sp, world});
    setReg(ctx, 23, 0x730000u);
    for (uint32_t link = g.ld32(sectors); link != sectors; link = g.ld32(link))
    {
        setReg(ctx, 18, link);
        const uint32_t sector = g.ld32(link + 8u);
        setReg(ctx, 2, sector);
        const uint32_t lights = sector + 0x40u;
        setReg(ctx, 20, lights);
        for (uint32_t l = g.ld32(lights); l != lights; l = g.ld32(l))
        {
            setReg(ctx, 17, l);
            setReg(ctx, 22, engine);
            const uint32_t light = g.ld32(l + 8u);
            if (light == 0)
                continue;
            const uint32_t pass = g.ld16(engine + 0xAu);
            setReg(ctx, 5, pass);
            setReg(ctx, 2, g.ld16(light + 0x3Cu));
            if (g.ld16(light + 0x3Cu) == pass)
                continue;
            setReg(ctx, 2, g.ld8(atomic + 0x62u));
            if ((g.ld8(light + 2u) & g.ld8(atomic + 0x62u)) == 0)
                continue;
            g.st16(light + 0x3Cu, static_cast<uint16_t>(pass));
            const uint32_t pos = call(rdram, ctx, runtime, 0x226528u, {g.ld32(g.ld32(l + 8u) + 4u)}) + 0x30u;
            setReg64(ctx, 16, reg64(ctx, 2));
            const uint32_t sphere = call(rdram, ctx, runtime, 0x254CF0u, {atomic});
            setReg(ctx, 3, pos);
            f[4] = sub_s(g.ldf(sphere), g.ldf(pos));
            g.stf(sp + 0x60u, f[4]);
            f[0] = g.ldf(pos + 4u);
            f[2] = sub_s(g.ldf(sphere + 4u), f[0]);
            g.stf(sp + 0x64u, f[2]);
            f[1] = g.ldf(pos + 8u);
            f[0] = sub_s(g.ldf(sphere + 8u), f[1]);
            g.stf(sp + 0x68u, f[0]);
            f[4] = mul_s(f[4], f[4]);
            const uint32_t lightNow = g.ld32(l + 8u);
            f[2] = mul_s(f[2], f[2]);
            f[1] = g.ldf(sphere + 0xCu);
            f[0] = mul_s(f[0], f[0]);
            f[3] = g.ldf(lightNow + 0x14u);
            f[4] = add_s(f[4], f[2]);
            f[1] = add_s(f[1], f[3]);
            f[4] = add_s(f[4], f[0]);
            f[1] = mul_s(f[1], f[1]);
            if (setCC(ctx, lt_s(f[4], f[1])))
                call(rdram, ctx, runtime, 0x25FD40u, {lightNow, sp});
            else
                setReg(ctx, 4, lightNow);
        }
    }
    finish();
}
} // namespace fn_002601f0

// ===== 0x260438 OpenInstanceBuffer260438 (was 00260438_OpenInstanceBuffer260438.cpp) =====
// 0x260438 OpenInstanceBuffer(object, out, size, user): when object+0x24 is set, or the geometry
// (*(object+8)+0x18) lacks flag 0x2000000 at +8, *out = 0x24CE90(that object or geometry, out, size, user).
// Otherwise *out = a new block of size + 0x18 bytes (RwMalloc, hint 0x3050D) holding {0, 0, size, geometry,
// out, user}. Returns *out.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00260438 {
PS2X_DECOMP(0x260438, OpenInstanceBuffer260438, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0), out = arg(ctx, 1), size = arg(ctx, 2), user = arg(ctx, 3);
    if (g.ld32(object + 0x24u) != 0) {
        g.st32(out, call(rdram, ctx, runtime, 0x24CE90u, {g.ld32(object + 8u)}));
        return ret(ctx, g.ld32(out));
    }
    const uint32_t geometry = g.ld32(g.ld32(object + 8u) + 0x18u);
    if ((g.ld32(geometry + 8u) & 0x2000000u) == 0) {
        const uint32_t r = call(rdram, ctx, runtime, 0x24CE90u, {geometry, out, size, user});
        g.st32(out, r);
        return ret(ctx, r);
    }
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc),
                                {size + 0x18u, 0x3050Du});
    g.st32(out, block);
    g.st32(block, 0);
    g.st32(g.ld32(out) + 4u, 0);
    g.st32(g.ld32(out) + 0xCu, geometry);
    g.st32(g.ld32(out) + 8u, size);
    g.st32(g.ld32(out) + 0x10u, out);
    const uint32_t result = g.ld32(out);
    g.st32(result + 0x14u, user);
    return ret(ctx, result);
}
} // namespace fn_00260438

// ===== 0x260510 InstanceAtomic260510 (was 00260510_InstanceAtomic260510.cpp) =====
// 0x260510 InstanceAtomic260510(inst, extra): runs the instancing steps on inst's pipeline data (inst +8):
// 0x25FD80(data, inst), 0x25FE40(data), 0x25FE48(data, inst), 0x25FE80(data, inst), 0x25FFA8(data),
// 0x25FFC8(data, extra), 0x260018(data, &word) (a stack word), 0x260110(inst, word), 0x2601D8(data, inst) and
// 0x2601F0(inst). Returns 1.
#include "ps2x_decomp.h"
namespace fn_00260510 {
PS2X_DECOMP(0x260510, InstanceAtomic260510, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50);
    const uint32_t inst = arg(ctx, 0), extra = arg(ctx, 1);
    const uint32_t data = g.ld32(inst + 8);
    call(rdram, ctx, runtime, 0x25FD80u, {data, inst});
    call(rdram, ctx, runtime, 0x25FE40u, {data});
    call(rdram, ctx, runtime, 0x25FE48u, {data, inst});
    call(rdram, ctx, runtime, 0x25FE80u, {data, inst});
    call(rdram, ctx, runtime, 0x25FFA8u, {data});
    call(rdram, ctx, runtime, 0x25FFC8u, {data, extra});
    const uint32_t word = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x260018u, {data, word});
    call(rdram, ctx, runtime, 0x260110u, {inst, g.ld32(word)});
    call(rdram, ctx, runtime, 0x2601D8u, {data, inst});
    call(rdram, ctx, runtime, 0x2601F0u, {inst});
    ret(ctx, 1);
}
} // namespace fn_00260510

// ===== 0x2605B8 CheckInstanceDirty (was 002605b8_CheckInstanceDirty.cpp) =====
// 0x2605B8 CheckInstanceDirty(inst): sets the dirty bit 8 of inst +0x34 when the vertex count expected from the
// mesh (inst +0x2C -> +4, or (that - 2) * 3 when the header at inst +0xC has flag 2) differs from the one in the
// instance data (inst +0x30 -> +0 -> +0x24), or, when not already dirty, when the header's first word (also saved at
// inst +0x38) differs from the one at +0x2C of inst +0x30's first word. Always returns 1.
#include "ps2x_decomp.h"
namespace fn_002605b8 {
PS2X_DECOMP(0x2605B8, CheckInstanceDirty, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inst = arg(ctx, 0);
    const uint32_t data = g.ld32(g.ld32(inst + 0x30)) + 0x18;
    const uint32_t header = g.ld32(inst + 0xC);
    uint32_t expected = g.ld32(g.ld32(inst + 0x2C) + 4);
    if ((g.ld32(header) & 2) != 0)
        expected = (expected - 2) * 3;
    if (expected != g.ld32(data + 0xC))
        g.st32(inst + 0x34, g.ld32(inst + 0x34) | 8);
    const uint32_t flags = g.ld32(inst + 0x34);
    setReg(ctx, 6, inst);
    setReg(ctx, 7, flags);
    if ((flags & 8) != 0)
    {
        setReg(ctx, 5, data);
        setReg(ctx, 4, header);
        setReg(ctx, 3, expected);
        return ret(ctx, 1);
    }
    const uint32_t h = g.ld32(inst + 0xC);
    const uint32_t list = g.ld32(inst + 0x30);
    const uint32_t first = g.ld32(h);
    const uint32_t other = g.ld32(list);
    g.st32(inst + 0x38, first);
    if (first != g.ld32(other + 0x2C))
        g.st32(inst + 0x34, flags | 8);
    setReg(ctx, 5, first);
    setReg(ctx, 4, other);
    setReg(ctx, 3, list);
    ret(ctx, 1);
}
} // namespace fn_002605b8

// ===== 0x260648 OpenGeometryBuffer260648 (was 00260648_OpenGeometryBuffer260648.cpp) =====
// 0x260648 OpenGeometryBuffer(object, out, size, user): for a geometry whose first byte (at *(object+8)) is not
// 0xFF it defers to 0x260438 OpenInstanceBuffer(object, out, size, user). For an 0xFF one: when the current
// engine object (RwEngineInstance globals +4) lacks flag 0x2000000 at +8, *out = 0x24CE90(geometry, out, size,
// user); otherwise *out = a new block of size + 0x18 bytes (RwMalloc, hint 0x3050D) holding {0, 0, size,
// geometry, out, user}. Returns *out.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00260648 {
PS2X_DECOMP(0x260648, OpenGeometryBuffer260648, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0), out = arg(ctx, 1), size = arg(ctx, 2), user = arg(ctx, 3);
    const uint32_t geometry = g.ld32(object + 8u);
    if (g.ld8(geometry) != 0xFF) {
        call(rdram, ctx, runtime, 0x260438u, {object, out, size, user});
        return ret(ctx, g.ld32(out));
    }
    if ((g.ld32(g.ld32(rw_engine::kGlobals + 4u) + 8u) & 0x2000000u) == 0) {
        g.st32(out, call(rdram, ctx, runtime, 0x24CE90u, {geometry, out}));
        return ret(ctx, g.ld32(out));
    }
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc),
                                {size + 0x18u, 0x3050Du});
    g.st32(out, block);
    g.st32(block, 0);
    g.st32(g.ld32(out) + 4u, 0);
    g.st32(g.ld32(out) + 0xCu, geometry);
    g.st32(g.ld32(out) + 8u, size);
    g.st32(g.ld32(out) + 0x10u, out);
    g.st32(g.ld32(out) + 0x14u, user);
    return ret(ctx, g.ld32(out));
}
} // namespace fn_00260648

// ===== 0x260728 Dispatch260F58Or262880 (was 00260728_Dispatch260F58Or262880.cpp) =====
// 0x260728 Dispatch260F58Or262880(obj): 0x262880(obj) when the first byte of obj's data (+8) is 0xFF, else
// 0x260F58(obj); returns what it gives.
#include "ps2x_decomp.h"
namespace fn_00260728 {
PS2X_DECOMP(0x260728, Dispatch260F58Or262880, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t data = g.ld32(obj + 8u);
    setReg64(ctx, 5, reg64(ctx, 4));
    setReg(ctx, 2, 0xFF);
    setReg(ctx, 3, data);
    const bool isFF = g.ld8(data) == 0xFFu;
    call(rdram, ctx, runtime, isFF ? 0x262880u : 0x260F58u, {obj});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00260728

// ===== 0x260770 BeginTexturedMaterialPacket (was 00260770_BeginTexturedMaterialPacket.cpp) =====
// 0x260770 BeginTexturedMaterialPacket(mat): as 0x2657B8 BeginMaterialPacket, for a material with a texture
// link at mat+0x40 (link+0 the raster r, link+0x50 its filter / wrap word), and sending the GS test, clamp and
// texture-filter registers. In order:
// - with a link, 0x246A20(*link) first. gp-0x6F3C = 0; with a raster, 0x6B4134 = (its +0x23 low nibble is 1 or
//   5). When r is not the raster in 0x6B4138: with one, gp-0x7B60 |= 0x10, 0x246AF8(r, 0), gp-0x6F38 = r; without,
//   0x6B3510 = gp-0x7B60 without 0x10 and 0x6B4138 = 0. Then with a link 0x6B34F8 = gp-0x7B78 with bits 5-8 set
//   from link+0x50 (6 -> 0x160, 5 -> 0xC0, 4 -> 0x120, 3 -> 0x80, 2 -> 0x60, else 0) and 0x6B34F0 = 1 when
//   link+0x50 bits 8-11 are 3, | 4 when bits 12-15 are 3 too.
// - 0x6B34D0 = gp-0x7BA0 with bit 0 from 0x6B4134, or from gp-0x6F3C (just cleared) when r was the cached raster
//   or bits 12-15 are not 3. (In the game gp-0x7B60, gp-0x7B78 and gp-0x7BA0 are 0x6B3510, 0x6B34F8, 0x6B34D0.)
// - after 0x22EF58(0, 0x12): the tag {0x1000000F, 0}, then the 0x2657B8 packet from its first GIF tag (but
//   mat+0x47 is not changed) up to the blend quad.
// - with a link: DIRECT 4 {0, 0x5000000400000000}, the GIF tag {0x1000000000008003, 0xE} and 0x6B34D0 / 0x6B34F8
//   / 0x6B34F0 to registers 0x47 / 0x14 / 8; without: two zero quads, DIRECT 2 {0, 0x5000000200000000}, the
//   tag {0x1000000000008001, 0xE} and 0x6B34D0 to 0x47.
// - mat+0x2B = (mat+0x28 bits 3-4) >> 2 | bit 5 >> 5 picks the texture word (as 0x2657B8); the buffer b =
//   *(mat+0x30) quad, b+0x18 += 1 with interrupts off and b+0x1C += 1; when it becomes 1, 0x22E5F8(b+0x18, b,
//   0x3000000, 0x2000000, 0x50000000, b+0x18). Returns 1.
// 0x40-byte frame: ra +0, s2 +0x10, s1 +0x20, s0 +0x30.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include "mpeg_mmi.h"
namespace fn_00260770 {
namespace
{
const uint32_t kPacketPtr = 0x6B412Cu;

void pushQuad(const ps2x_decomp::Guest &g, uint64_t lo, uint64_t hi)
{
    const uint32_t at = g.ld32(kPacketPtr);
    g.st64(at, lo);
    g.st64(at + 8u, hi);
    g.st32(kPacketPtr, at + 0x10u);
}
void pushCopy(const ps2x_decomp::Guest &g, uint32_t from)
{
    const uint64_t lo = g.ld64(from), hi = g.ld64(from + 8u);
    pushQuad(g, lo, hi);
}
uint64_t pair(float x, float y)
{
    return static_cast<uint64_t>(std::bit_cast<uint32_t>(x)) |
           static_cast<uint64_t>(std::bit_cast<uint32_t>(y)) << 32;
}
}

PS2X_DECOMP(0x260770, BeginTexturedMaterialPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mat = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    const int savedRegs[3] = {18, 16, 17};
    const uint32_t savedAt[3] = {0x10u, 0x30u, 0x20u};
    for (int i = 0; i < 3; ++i)
    {
        mpeg_mmi::Quad q;
        std::memcpy(q.b, &ctx->r[savedRegs[i]], 16);
        mpeg_mmi::sq(g, sp + savedAt[i], q);
    }
    g.st64(sp, reg64(ctx, 31));
    setReg(ctx, 18, mat);

    // The texture and its sampling state.
    if (const uint32_t first = g.ld32(mat + 0x40u); first != 0)
    {
        setReg(ctx, 4, g.ld32(first));
        call(rdram, ctx, runtime, 0x246A20u);
    }
    const uint32_t link = g.ld32(mat + 0x40u);
    setReg(ctx, 17, link);
    const uint32_t raster = link != 0 ? g.ld32(link) : 0u;
    setReg(ctx, 16, raster);
    g.st32(gp - 0x6F3Cu, 0);
    if (raster != 0)
    {
        const uint32_t kind = g.ld8(raster + 0x23u) & 0xFu;
        g.st32(0x6B4134u, (kind == 1u) | (kind == 5u));
    }
    bool useLinkFlag = false;
    if (raster != g.ld32(0x6B4138u))
    {
        if (raster != 0)
        {
            g.st64(gp - 0x7B60u, g.ld64(gp - 0x7B60u) | 0x10u);
            setReg(ctx, 4, raster);
            setReg(ctx, 5, 0);
            call(rdram, ctx, runtime, 0x246AF8u);
            g.st32(gp - 0x6F38u, raster);
        }
        else
        {
            g.st64(0x6B3510u, g.ld64(gp - 0x7B60u) & ~0x10ull);
            g.st32(0x6B4138u, raster);
        }
        if (link == 0)
            useLinkFlag = true;
        else
        {
            uint64_t filter = g.ld64(gp - 0x7B78u) & ~0x1E0ull;
            switch (g.ld8(link + 0x50u))
            {
            case 6: filter |= 0x160u; break;
            case 5: filter |= 0xC0u; break;
            case 4: filter |= 0x120u; break;
            case 3: filter |= 0x80u; break;
            case 2: filter |= 0x60u; break;
            default: break;
            }
            g.st64(0x6B34F8u, filter);
            g.st64(0x6B34F0u, 0);
            if (((g.ld32(link + 0x50u) & 0xF00u) >> 8) == 3u)
                g.st64(0x6B34F0u, 1);
            if (((g.ld32(link + 0x50u) & 0xF000u) >> 12) == 3u)
            {
                g.st64(0x6B34F0u, g.ld64(0x6B34F0u) | 4u);
                useLinkFlag = true;
            }
        }
    }
    const uint32_t alphaTest = useLinkFlag ? g.ld32(0x6B4134u) : g.ld32(gp - 0x6F3Cu);
    uint64_t test = g.ld64(gp - 0x7BA0u);
    if (alphaTest != 0)
        test |= 1u;
    else
        test &= ~1ull;
    g.st64(0x6B34D0u, test);

    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0x12);
    call(rdram, ctx, runtime, 0x22EF58u);

    // The material packet, as 0x2657B8.
    pushQuad(g, 0x1000000Fu, 0);
    pushQuad(g, 0, 0x6c0103fa01000404ull);
    const uint32_t notOpaque = g.ld8(mat + 0x47u) != 0xFFu;
    g.st32(gp - 0x6F34u, notOpaque);
    uint64_t state = g.ld64(0x6B3510u);
    if ((notOpaque | g.ld32(0x6B4134u)) != 0)
        state |= 0x40u;
    else
        state &= ~0x40ull;
    g.st64(0x6B3510u, state);

    const uint64_t bits = (g.ld32(0x6B3510u) | g.ld8(mat + 0x29u)) & 0x7FFu;
    const uint64_t lo = (g.ld64(0x5C0F90u) & 0xfc007fffffffffffull) | bits << 47;
    const uint64_t hi = g.ld64(0x5C0F98u);
    g.st64(0x5C0F90u, lo);
    g.st64(0x5C0F98u, hi);
    pushQuad(g, lo, hi);

    pushQuad(g, 0, 0x6c0103fb01000404ull);
    const float k = (g.ld64(0x6B3510u) & 0x10u) ? fbits(0x3B011B50u) : fbits(0x3B808081u);
    const float r = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x44u)));
    const float gr = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x45u)));
    const float b = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x46u)));
    const float a = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x47u)));
    const float alpha = mul_s(a, fbits(0x3B011B50u));
    const float green = mul_s(gr, k);
    const float blue = mul_s(b, k);
    const float red = mul_s(r, k);
    pushQuad(g, pair(red, green), pair(blue, alpha));

    pushQuad(g, 0, 0x6c0103fc01000404ull);
    const uint32_t v = g.ld32(mat + 0x3Cu);
    const float scale = fbits(0x437F0001u);
    const float vz = g.ldf(v + 8u), vx = g.ldf(v), vy = g.ldf(v + 4u);
    const float w = g.ldf(mat + 0x1Cu);
    const float y = mul_s(vy, scale);
    const float z = mul_s(vz, scale);
    const float x = mul_s(vx, scale);
    pushQuad(g, pair(x, y), pair(z, w));
    ctx->f[0] = w;

    uint32_t mode = g.ld8(mat + 0x28u) & 7u;
    pushQuad(g, 0, 0x6c0303fd01000404ull);
    const bool useAlt = (g.ld32(0x6B3560u) != 0 && !(mode & 4u)) || (g.ld32(0x6B3564u) != 0 && (mode & 4u));
    if (useAlt)
    {
        mode |= 8u;
        pushCopy(g, 0x5C1030u);
        pushCopy(g, 0x5C1040u);
    }
    else
    {
        pushCopy(g, 0x5C1010u);
        pushCopy(g, 0x5C1020u);
    }
    g.st32(gp - 0x7B18u, 0);
    if (g.ld32(0x6B4140u) == 3)
        g.st32(0x6B3558u, 0x20);
    const uint64_t blend = static_cast<uint64_t>(g.ld32(0x6B355Cu)) << 32 | g.ld32(0x6B3558u);
    pushQuad(g, mode, blend);

    // The GS registers.
    if (g.ld32(mat + 0x40u) != 0)
    {
        pushQuad(g, 0, 0x5000000400000000ull);
        pushQuad(g, 0x1000000000008003ull, 0xE);
        pushQuad(g, g.ld64(0x6B34D0u), 0x47);
        pushQuad(g, g.ld64(0x6B34F8u), 0x14);
        pushQuad(g, g.ld64(0x6B34F0u), 8);
    }
    else
    {
        pushQuad(g, 0, 0);
        pushQuad(g, 0, 0);
        pushQuad(g, 0, 0x5000000200000000ull);
        pushQuad(g, 0x1000000000008001ull, 0xE);
        pushQuad(g, g.ld64(0x6B34D0u), 0x47);
    }

    const uint32_t flags = g.ld8(mat + 0x28u);
    const uint32_t which = ((flags & 0x10u) | (flags & 8u)) >> 2 | (flags & 0x20u) >> 5;
    g.st8(mat + 0x2Bu, static_cast<uint8_t>(which));
    const uint32_t tex = g.ld32(g.ld32(g.ld32(mat + 4u) + 0x18u) + (which & 0xFFu) * 4u);
    if (tex != g.ld32(0x6B3554u))
    {
        pushQuad(g, static_cast<uint64_t>(tex) << 32 | 0x50000000u, 0);
        g.st32(0x6B3554u, tex);
    }

    const uint32_t buf = g.ld32(g.ld32(mat + 0x30u));
    const uint32_t counts = buf + 0x18u;
    const uint32_t size = g.ld32(g.ld32(mat + 4u) + 0x14u) | 0x2000000u;
    pushQuad(g, static_cast<uint64_t>(g.ld32(counts + 8u)) << 32 | 0x50000000u,
             static_cast<uint64_t>(size) << 32 | 0x3000000u);
    ctx->cop0_status &= ~0x10000u; // di
    g.st32(buf + 0x18u, g.ld32(buf + 0x18u) + 1u);
    ctx->cop0_status |= 0x10000u; // ei
    const uint32_t users = g.ld32(counts + 4u) + 1u;
    g.st32(counts + 4u, users);
    if (users == 1)
    {
        setReg(ctx, 4, counts);
        setReg(ctx, 5, buf);
        setReg(ctx, 6, 0x3000000);
        setReg(ctx, 7, 0x2000000);
        setReg(ctx, 8, 0x50000000);
        setReg(ctx, 9, counts);
        call(rdram, ctx, runtime, 0x22E5F8u);
    }

    for (int i = 0; i < 3; ++i)
    {
        const mpeg_mmi::Quad q = mpeg_mmi::lq(g, sp + savedAt[i]);
        std::memcpy(&ctx->r[savedRegs[i]], q.b, 16);
    }
    setReg(ctx, 2, 1);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_00260770

// ===== 0x260F58 InstanceMorphStripVertices (was 00260f58_InstanceMorphStripVertices.cpp) =====
// 0x260F58 InstanceMorphStripVertices(instance): the morph-target form of InstanceStripVertices (0x262880): writes
// an instance's vertex data into its DMA batches (a leaf; returns 1). The atomic is *(+8): its geometry G at +0x18
// (flags +8, morph target count +0x18, prelight +0x30, texture coordinates +0x34 / +0x38, morph targets of 0x1C
// bytes at +0x5C, each with vertices +0x14 and normals +0x18) and its interpolator at +0x4C (start target +4, end
// target +6). The strip pattern and batches are as in 0x262880; with two morph targets or more each stream's
// first qword, vertex count and stride come from the second set of fields (+4, +4, +2). From the start target:
// positions (0x10, 12 bytes), the same as 16 bytes with w = 0, normals (0x20) packed to bytes as n * 127
// truncated (three, or with the descriptor's 0x2000 clear four; zeroes without geometry flag 0x10). The batch
// block then gets the start / end target and the target count (+0x24 / +0x28 / +0x2C), and with two targets or
// more the end target's positions (+0x18C..) and packed normals (+0x1A4.., descriptor +0x78) are written too.
// Then texture coordinates (0x180, with geometry flags 0x84: one set, or two with the second from +0x38 when
// 0x80) and prelight colours (0x40, assembled from bytes with geometry flag 8, else opaque black).
// 0xB0-byte frame: the interpolator +0, the stream flags +4 / +8 / +0xC, the target's vertices +0x10, fp +0x20,
// s7..s0 +0x30..+0xA0 (16 bytes each).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_00260f58 {
PS2X_DECOMP(0x260F58, InstanceMorphStripVertices, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inst = reg(ctx, 4); // s1
    Frame f(ctx, 0xB0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint32_t atomic = g.ld32(inst + 8u);
    const uint32_t G = g.ld32(atomic + 0x18u); // t9
    g.st32(sp, atomic + 0x4Cu);
    const uint32_t B = g.ld32(g.ld32(inst + 0x30u)) + 0x18u; // t6
    const uint32_t vertices = g.ld32(B + 0xCu); // fp
    const auto targets = [&]() { return static_cast<int32_t>(g.ld32(G + 0x18u)); };
    const auto interp = [&]() { return g.ld32(sp); };
    // the strip pattern
    const uint32_t T = 0x6AB820u;
    uint32_t next, advance, shiftA, shiftB, base0; // s0, s6, s4, s3, s7
    if (g.ld32(g.ld32(inst + 0xCu)) & 2u)
        next = g.ld8(T + 7u), base0 = g.ld8(T + 8u), advance = T + 0xFu, shiftA = T + 9u, shiftB = T + 0xCu;
    else
        next = g.ld8(T + 2u), base0 = g.ld8(T + 3u), advance = T + 6u, shiftA = T + 4u, shiftB = T + 5u;
    const uint32_t flags = g.ld32(g.ld32(inst + 0xCu));
    const uint32_t restart = (flags & 1u) ? 2u : (flags & 8u) ? 1u : 0u; // s5
    uint32_t indices = T; // t8
    if ((g.ld32(g.ld32(inst + 0xCu)) & 0x100u) == 0)
    {
        std::swap(shiftA, shiftB);
        indices = g.ld32(g.ld32(inst + 0x2Cu));
    }
    // which of the start target's streams are written
    const auto used = [&](uint32_t descOff) {
        const uint32_t d = g.ld32(g.ld32(inst + 4u) + descOff);
        return (d & 1u) != 0 && (d & 8u) == 0 ? 1u : 0u;
    };
    const uint32_t streams = g.ld32(inst + 0x34u);
    g.st32(sp + 4u, 0);
    if (streams & 0x10u)
        g.st32(sp + 4u, used(0x20u));
    g.st32(sp + 8u, 0);
    if (streams & 0x10u)
        g.st32(sp + 8u, used(0x28u));
    g.st32(sp + 0xCu, 0);
    if (streams & 0x20u)
        g.st32(sp + 0xCu, used(0x48u));
    const auto morphTarget = [&](uint32_t which) { // +4 start, +6 end
        return g.ld32(G + 0x5Cu) + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(interp() + which))) * 0x1C);
    };
    uint32_t target = morphTarget(4u); // s2
    // one stream: the strip state (t5, t2) restarting with each stream
    uint32_t state = 0, stripBase = 0;
    const auto vertexIndex = [&](bool mask) {
        const uint32_t step = state;
        const uint32_t a = g.ld16(indices + ((stripBase << (g.ld8(shiftA + step) & 31u)) << 1));
        uint32_t index = a + (stripBase << (g.ld8(shiftB + step) & 31u));
        if (mask)
            index &= 0xFFFFu;
        state = (next >> ((step << 1) & 31u)) & 3u;
        stripBase += g.ld8(advance + step);
        return index;
    };
    const auto sh16 = [&](uint32_t at) { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(at)))) << 4; };
    // a stream at X: with one target its first qword +X, count X-8 and stride X+8, with more +X+4, X-4, X+0xA;
    // the last batch's offset X+0xC
    const auto run = [&](uint32_t base, const auto &count, const auto &stride, uint32_t last, const auto &batch) {
        state = 0;
        stripBase = base0;
        uint32_t block = g.ld32(B + 8u) + (g.ld32(B + base) << 4), left = vertices, out = block;
        while (static_cast<int32_t>(left) > 0)
        {
            uint32_t n;
            if (static_cast<int32_t>(g.ld32(B + 0x18u)) < static_cast<int32_t>(left))
            {
                n = count();
                left -= n - restart;
            }
            else // the last batch
            {
                n = left;
                left = 0;
                block -= sh16(B + last);
                out = block;
            }
            batch(out, n);
            stripBase -= restart;
            block += stride();
            out = block;
        }
    };
    const auto stream = [&](uint32_t X, const auto &batch) {
        const uint32_t base = targets() < 2 ? X : X + 4u;
        run(base, [&] { return g.ld32(B + (targets() < 2 ? X - 8u : X - 4u)); },
            [&] { return sh16(B + (targets() < 2 ? X + 8u : X + 0xAu)); }, X + 0xCu, batch);
    };
    const auto copyFloat = [&](uint32_t &out, uint32_t from) {
        ctx->f[0] = g.ldf(from);
        g.stf(out, ctx->f[0]);
        out += 4u;
    };
    const auto positions = [&](bool w) {
        return [&, w](uint32_t &out, uint32_t n) {
            for (; n != 0; --n)
            {
                const uint32_t v = g.ld32(sp + 0x10u) + vertexIndex(true) * 0xCu;
                for (uint32_t k = 0; k < 3; ++k)
                    copyFloat(out, v + k * 4u);
                if (w)
                {
                    g.st32(out, 0);
                    out += 4u;
                }
            }
        };
    };
    const auto normals = [&](uint32_t src, uint32_t descOff) { // packed to bytes, n * 127 truncated
        return [&, src, descOff](uint32_t &out, uint32_t n) {
            const bool three = (g.ld32(g.ld32(inst + 4u) + descOff) & 0x2000u) != 0;
            if (g.ld32(G + 8u) & 0x10u)
            {
                ctx->f[1] = 127.0f;
                for (; n != 0; --n)
                {
                    const uint32_t v = src + vertexIndex(false) * 0xCu;
                    for (uint32_t k = 0; k < 3; ++k)
                    {
                        ctx->f[0] = mul_s(g.ldf(v + k * 4u), ctx->f[1]);
                        const int32_t b = cvtws(ctx->f[0]);
                        std::memcpy(&ctx->f[2], &b, 4);
                        g.st8(out, static_cast<uint8_t>(b));
                        out += 1u;
                    }
                    if (!three)
                    {
                        g.st8(out, 0);
                        out += 1u;
                    }
                }
            }
            else
                for (; n != 0; --n)
                    for (uint32_t k = 0; k < (three ? 3u : 4u); ++k)
                    {
                        g.st8(out, 0);
                        out += 1u;
                    }
        };
    };
    // the start target
    if (g.ld32(sp + 4u))
    {
        g.st32(sp + 0x10u, g.ld32(target + 0x14u));
        stream(0x98u, positions(false));
    }
    if (g.ld32(sp + 8u))
    {
        g.st32(sp + 0x10u, g.ld32(target + 0x14u));
        stream(0xB0u, positions(true));
    }
    if (g.ld32(sp + 0xCu))
    {
        target = g.ld32(target + 0x18u);
        stream(0x110u, normals(target, 0x48u));
    }
    g.st32(B + 0x24u, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(interp() + 4u)))));
    g.st32(B + 0x28u, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(interp() + 6u)))));
    g.st32(B + 0x2Cu, g.ld32(G + 0x18u));
    // the end target (its own fields: count X-8, stride X+6, last X+8)
    if (targets() >= 2)
    {
        target = morphTarget(6u);
        if (g.ld32(sp + 4u))
        {
            g.st32(sp + 0x10u, g.ld32(target + 0x14u));
            run(0x18Cu, [&] { return g.ld32(B + 0x184u); }, [&] { return sh16(B + 0x192u); }, 0x194u, positions(false));
        }
        if (g.ld32(sp + 0xCu))
        {
            target = g.ld32(target + 0x18u);
            run(0x1A4u, [&] { return g.ld32(B + 0x19Cu); }, [&] { return sh16(B + 0x1AAu); }, 0x1ACu, normals(target, 0x78u));
        }
    }
    // texture coordinates
    if (g.ld32(inst + 0x34u) & 0x180u)
    {
        if (used(0x30u) && (g.ld32(G + 8u) & 0x84u))
        {
            const uint32_t src = g.ld32(G + 0x34u);
            stream(0xC8u, [&](uint32_t &out, uint32_t n) {
                for (; n != 0; --n)
                {
                    const uint32_t v = src + (vertexIndex(true) << 3);
                    copyFloat(out, v);
                    copyFloat(out, v + 4u);
                }
            });
        }
        if (g.ld32(inst + 0x34u) & 0x180u && used(0x38u) && (g.ld32(G + 8u) & 0x84u)) // both sets
        {
            const uint32_t first = g.ld32(G + 0x34u);
            const uint32_t other = (g.ld32(G + 8u) & 0x80u) ? g.ld32(G + 0x38u) : first;
            stream(0xE0u, [&](uint32_t &out, uint32_t n) {
                for (; n != 0; --n)
                {
                    const uint32_t off = vertexIndex(true) << 3;
                    copyFloat(out, first + off);
                    copyFloat(out, first + off + 4u);
                    copyFloat(out, other + off);
                    copyFloat(out, other + off + 4u);
                }
            });
        }
    }
    // prelight colours
    if (g.ld32(inst + 0x34u) & 0x40u && used(0x40u))
    {
        const uint32_t src = g.ld32(G + 0x30u);
        stream(0xF8u, [&](uint32_t &out, uint32_t n) {
            if (g.ld32(G + 8u) & 8u)
                for (; n != 0; --n)
                {
                    const uint32_t c = src + (vertexIndex(true) << 2);
                    g.st32(out, g.ld8(c) | g.ld8(c + 1u) << 8 | g.ld8(c + 2u) << 16 | static_cast<uint32_t>(g.ld8(c + 3u)) << 24);
                    out += 4u;
                }
            else
                for (; n != 0; --n)
                {
                    g.st32(out, 0xFF000000u); // opaque black
                    out += 4u;
                }
        });
    }
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 2, 1);
    retVoid(ctx);
}
} // namespace fn_00260f58

// ===== 0x261F38 PushLightConstants (was 00261f38_PushLightConstants.cpp) =====
// 0x261F38 PushLightConstants(light, matrix, f12, f13): appends a light to the constant buffer whose write cursor
// is the word at 0x6B41BC and quadword count the word at 0x6B41C0 (only while the count is under 0x7C). An empty
// buffer first gets a 4x4 header at the gp-relative cursor (gp-0x6EB4): the matrix's rows with f12 as their w
// (f13 for the last) or, with no matrix, the identity with those w's; the count goes up 4. Then the light: its
// colour (+0x18, three floats) and kind (byte +1) as a quadword, and by kind: 1 (directional) the frame's at
// vector (0x226528(frame +4)+0x20) and 0 (count +2); 2 (ambient) nothing (count +1 into gp-0x6EB0); 0x80 (point)
// the frame's position (+0x30) and the radius (+0x14) (count +2); 0x81 / 0x82 (spot) the position and radius, the
// at vector and the cone (+0x28) (count +3); kind 0 and others stop after the colour. The quadwords after the
// colour are written from the gp-relative cursor for kinds 0x80+. Each word written moves the cursor at 0x6B41BC
// as the original does, and the registers it works in are left as it leaves them.
// 0x50-byte frame: ra +0, s3..s0 +0x10..+0x40.
#include "ps2x_decomp.h"
namespace fn_00261f38 {
PS2X_DECOMP(0x261F38, PushLightConstants, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t light = reg(ctx, 4);
    const uint64_t matrix64 = reg64(ctx, 5);
    const uint32_t matrix = static_cast<uint32_t>(matrix64);
    Frame f(ctx, 0x50);
    uint64_t s[8]; // s0-s3
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 4; ++i)
    {
        g.st64(f.at(0x40u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x48u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    const uint32_t cursorAt = 0x6B41BCu, countAt = 0x6B41C0u;
    const uint32_t gp = reg(ctx, 28);
    const auto setCursor = [&](uint32_t v) {
        setReg(ctx, 1, 0x6B0000u);
        g.st32(cursorAt, v);
    };
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        retVoid(ctx);
    };
    const float w = ctx->f[12], wLast = ctx->f[13];
    const uint32_t count = g.ld32(countAt);
    setReg(ctx, 3, count);
    setReg64(ctx, 24, matrix64);
    const uint32_t kind = g.ld8(light + 1u);
    const uint32_t frame = g.ld32(light + 4u);
    setReg(ctx, 25, frame);
    setReg(ctx, 2, count < 0x7Cu ? 1u : 0u);
    if (count >= 0x7Cu)
        return finish();
    if (count == 0)
    {
        // the header
        const uint32_t base = g.ld32(gp - 0x6EB4u);
        const uint32_t v0 = base + 4u;
        if (matrix != 0)
        {
            const auto row = [&](uint32_t k, uint32_t to) { ctx->f[0] = g.ldf(matrix + k); g.stf(to, ctx->f[0]); };
            row(0, base);
            setCursor(v0);
            row(4, v0);
            setCursor(v0 + 4u);
            row(8, v0 + 4u);
            setCursor(v0 + 8u);
            g.stf(v0 + 8u, w);
            setCursor(v0 + 0xCu);
            for (uint32_t r = 1; r < 4; ++r) // rows 1-3 from +0x10 / +0x20 / +0x30
            {
                const uint32_t to = v0 + 0xCu + (r - 1u) * 0x10u;
                row(r * 0x10u, to);
                setCursor(to + 4u);
                row(r * 0x10u + 4u, to + 4u);
                setCursor(to + 8u);
                row(r * 0x10u + 8u, to + 8u);
                setCursor(to + 0xCu);
                g.stf(to + 0xCu, r < 3 ? w : wLast);
                if (r < 3)
                    setCursor(to + 0x10u);
            }
            g.st32(gp - 0x6EB4u, v0 + 0x3Cu);
            setReg(ctx, 2, v0);
            setReg(ctx, 3, v0 + 0x24u);
            setReg(ctx, 4, v0 + 8u);
            setReg(ctx, 5, v0 + 0xCu);
            setReg(ctx, 6, v0 + 0x10u);
            setReg(ctx, 7, v0 + 0x14u);
            for (int r = 8; r <= 15; ++r) // t0-t7: v0+0x18 .. (t3 onwards skip 0x24)
                setReg(ctx, r, v0 + (r <= 10 ? 0x18u + (r - 8) * 4u : 0x28u + (r - 11) * 4u));
            setReg(ctx, 16, v0 + 0x3Cu);
        }
        else
        {
            // the identity, with the w's
            const float one = std::bit_cast<float>(0x3F800000u);
            setReg(ctx, 1, 0x3F800000u);
            ctx->f[0] = one;
            g.stf(base, one);
            for (uint32_t k = 0; k < 15; ++k)
            {
                setCursor(v0 + k * 4u);
                const uint32_t i = k + 1u; // the element index
                if (i == 15)
                    g.stf(v0 + k * 4u, wLast);
                else if (i % 4u == 3u)
                    g.stf(v0 + k * 4u, w);
                else if (i % 5u == 0u)
                    g.stf(v0 + k * 4u, one);
                else
                    g.st32(v0 + k * 4u, 0);
            }
            setCursor(v0 + 0x3Cu);
            setReg(ctx, 2, v0);
            setReg(ctx, 3, v0 + 0x28u);
            setReg(ctx, 4, v0 + 0x38u);
            setReg(ctx, 5, v0 + 0x20u);
            setReg(ctx, 6, v0 + 0x30u);
            setReg(ctx, 7, v0 + 0x1Cu);
            setReg(ctx, 8, v0 + 0x24u);
            setReg(ctx, 9, v0 + 0x2Cu);
            setReg(ctx, 10, v0 + 0x34u);
            setReg(ctx, 11, v0 + 0x3Cu);
        }
        const uint32_t c = g.ld32(countAt) + 4u;
        setReg(ctx, 2, c);
        setReg(ctx, 1, 0x6B0000u);
        g.st32(countAt, c);
    }
    // the frame's at vector (+0x20) and position (+0x30)
    uint32_t pos = 0, at = 0; // t3, t4
    setReg(ctx, 11, 0);
    if (frame != 0)
    {
        setReg(ctx, 4, frame);
        call(rdram, ctx, runtime, 0x226528u);
        pos = reg(ctx, 2) + 0x30u;
        at = reg(ctx, 2) + 0x20u;
        setReg(ctx, 11, pos);
        setReg(ctx, 12, at);
    }
    else
        setReg(ctx, 12, 0);
    // the colour and kind
    const uint32_t colour = light + 0x18u;
    setReg(ctx, 3, g.ld32(cursorAt));
    setReg(ctx, 4, 2);
    ctx->f[0] = g.ldf(colour);
    g.stf(g.ld32(cursorAt), ctx->f[0]);
    ctx->f[0] = g.ldf(colour + 4u);
    g.stf(g.ld32(cursorAt) + 4u, ctx->f[0]);
    ctx->f[1] = g.ldf(colour + 8u);
    g.stf(g.ld32(cursorAt) + 8u, ctx->f[1]);
    setReg(ctx, 2, g.ld32(cursorAt));
    setReg(ctx, 3, g.ld32(cursorAt));
    g.st32(g.ld32(cursorAt) + 0xCu, kind);
    // the vector quadwords: {v.x, v.y, v.z, last} from 'to'
    const auto quad = [&](uint32_t to, uint32_t v, bool lastIsWord, uint32_t last, uint32_t step) {
        ctx->f[0] = g.ldf(v);
        g.stf(to, ctx->f[0]);
        setCursor(to + 4u);
        ctx->f[0] = g.ldf(v + 4u);
        g.stf(to + 4u, ctx->f[0]);
        setCursor(to + 8u);
        ctx->f[0] = g.ldf(v + 8u);
        g.stf(to + 8u, ctx->f[0]);
        setCursor(to + 0xCu);
        if (lastIsWord)
            g.st32(to + 0xCu, last);
        else
        {
            ctx->f[0] = g.ldf(last);
            g.stf(to + 0xCu, ctx->f[0]);
        }
        setCursor(to + step);
    };
    if (kind == 2)
    {
        // ambient
        const uint32_t cur = g.ld32(cursorAt) + 0x10u, c = g.ld32(countAt) + 1u;
        setReg(ctx, 2, cur);
        setReg(ctx, 3, c);
        setCursor(cur);
        g.st32(gp - 0x6EB0u, c);
        return finish();
    }
    if (kind < 3)
    {
        setReg(ctx, 2, 1);
        if (kind != 1)
            return finish();
        // directional: the at vector
        const uint32_t v0 = g.ld32(cursorAt);
        setReg(ctx, 2, v0);
        setCursor(v0 + 0x10u);
        quad(v0 + 0x10u, at, true, 0, 0x10u);
        setReg(ctx, 3, v0 + 0x1Cu);
        setReg(ctx, 4, v0 + 0x14u);
        setReg(ctx, 5, v0 + 0x18u);
        setReg(ctx, 6, v0 + 0x20u);
        const uint32_t c = g.ld32(countAt) + 2u;
        setReg(ctx, 2, c);
        setReg(ctx, 1, 0x6B0000u);
        g.st32(countAt, c);
        return finish();
    }
    setReg(ctx, 2, 0x80);
    const uint32_t v0 = g.ld32(gp - 0x6EB4u);
    if (kind != 0x80)
    {
        setReg(ctx, 2, kind < 0x80u ? 1u : 0u);
        if (kind < 0x80u)
            return finish();
        setReg(ctx, 2, kind < 0x83u ? 1u : 0u);
        setReg(ctx, 2, v0);
        if (kind >= 0x83u)
            return finish();
    }
    setReg(ctx, 2, v0);
    setCursor(v0 + 0x10u);
    // point: the position and radius; spot: then the at vector and the cone
    quad(v0 + 0x10u, pos, false, light + 0x14u, 0x10u);
    setReg(ctx, 3, v0 + 0x1Cu);
    setReg(ctx, 4, v0 + 0x14u);
    setReg(ctx, 5, v0 + 0x18u);
    setReg(ctx, 6, v0 + 0x20u);
    uint32_t add = 2;
    if (kind != 0x80)
    {
        quad(v0 + 0x20u, at, false, light + 0x28u, 0x10u);
        setReg(ctx, 7, v0 + 0x24u);
        setReg(ctx, 8, v0 + 0x28u);
        setReg(ctx, 9, v0 + 0x2Cu);
        setReg(ctx, 10, v0 + 0x30u);
        add = 3;
    }
    const uint32_t c = g.ld32(countAt) + add;
    setReg(ctx, 2, c);
    setReg(ctx, 1, 0x6B0000u);
    g.st32(countAt, c);
    finish();
}
} // namespace fn_00261f38

// ===== 0x262460 ResetScaleIfFlag2 (was 00262460_ResetScaleIfFlag2.cpp) =====
// 0x262460 ResetScaleIfFlag2(obj): when bit 2 of the byte at +2 is set, 0x261F38(obj, NULL) with f12 = f13 = 1.0;
// returns obj.
#include "ps2x_decomp.h"
namespace fn_00262460 {
PS2X_DECOMP(0x262460, ResetScaleIfFlag2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flag = g.ld8(obj + 2u) & 2u;
    setReg(ctx, 2, flag);
    setReg(ctx, 5, 0);
    if (flag != 0)
    {
        setReg(ctx, 1, 0x3F800000u);
        ctx->f[12] = 1.0f;
        ctx->f[13] = 1.0f;
        call(rdram, ctx, runtime, 0x261F38u);
    }
    return ret(ctx, obj);
}
} // namespace fn_00262460

// ===== 0x2624A8 LookupEntryForObject (was 002624a8_LookupEntryForObject.cpp) =====
// 0x2624A8 LookupEntryForObject(object, out): copies object+0x78 (a record whose key is the halfword at +4) to
// out+0xC, then finds the entry for that key in the object's table (at object + the offset in 0x6B41B4): the
// table's first word is a cached entry pointer, used when its first word equals the key; otherwise the entry
// comes from 0x264E90(table, key). Stores the entry's first word in out+0x10 and returns it.
#include "ps2x_decomp.h"
namespace fn_002624a8 {
PS2X_DECOMP(0x2624A8, LookupEntryForObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kTableOffset = 0x6B41B4u;
    const uint64_t object = reg64(ctx, 4);
    const uint32_t out = arg(ctx, 1);
    setReg64(ctx, 6, object);
    const uint32_t record = g.ld32(static_cast<uint32_t>(object) + 0x78u);
    g.st32(out + 0xCu, record);
    const uint32_t table = static_cast<uint32_t>(object) + g.ld32(kTableOffset);
    const uint32_t cached = g.ld32(table);
    uint32_t entry;
    if (cached != 0 && g.ld32(cached) == g.ld16(record + 4u))
    {
        entry = table;
    }
    else
    {
        const uint32_t key = g.ld16(g.ld32(out + 0xCu) + 4u);
        call(rdram, ctx, runtime, 0x264E90u, {static_cast<uint32_t>(object) + g.ld32(kTableOffset), key});
        entry = reg(ctx, 2);
    }
    const uint32_t value = g.ld32(entry);
    g.st32(out + 0x10u, value);
    return ret(ctx, value);
}
} // namespace fn_002624a8

// ===== 0x262528 DoNothing_262528 (was 00262528_DoNothing_262528.cpp) =====
// 0x262528 DoNothing_262528(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00262528 {
PS2X_DECOMP(0x262528, DoNothing_262528, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00262528

// ===== 0x262530 UpdateMaterialState (was 00262530_UpdateMaterialState.cpp) =====
// 0x262530 UpdateMaterialState(obj): unless the current camera (0x730FCC) has flag 0x1000000 (+8), clears bit 0 of
// obj +0x14 and stores the state word (the camera's flag byte & 0x9D) << 16 | halfword +6 of obj +0xC at obj +0x18.
// Compares it with +0x28 of the object at (obj +0x10) -> +4: equal leaves things; same upper byte sets bit 2 of
// +0x14, else bit 3. v0 is left as the game leaves it.
#include "ps2x_decomp.h"
namespace fn_00262530 {
PS2X_DECOMP(0x262530, UpdateMaterialState, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t camera = g.ld32(0x730FCCu);
    const uint32_t big = g.ld32(camera + 8) & 0x1000000u;
    if (big != 0)
        return ret(ctx, big);
    const uint32_t mode = g.ld8(camera + 8) & 0x9D;
    const uint32_t flags = g.ld32(obj + 0x14) & 0xFFFFFFFEu;
    const uint32_t state = g.ld16(g.ld32(obj + 0xC) + 6) | (mode << 16);
    g.st32(obj + 0x14, flags);
    g.st32(obj + 0x18, state);
    const uint32_t other = g.ld32(g.ld32(obj + 0x10) + 4);
    if (other == 0)
        return ret(ctx, 0);
    const uint32_t old = g.ld32(other + 0x28);
    if (state == old)
        return ret(ctx, old >> 16);
    const uint32_t result = (state >> 16) == ((old >> 16) & 0xFF) ? (flags | 4) : (flags | 8);
    g.st32(obj + 0x14, result);
    ret(ctx, result);
}
} // namespace fn_00262530

// ===== 0x2625C8 GetSlot730FC8Plus20 (was 002625c8_GetSlot730FC8Plus20.cpp) =====
// 0x2625C8 GetSlot730FC8Plus20(obj): *out = the word at 0x730FC8, plus 0x20; returns it.
#include "ps2x_decomp.h"
namespace fn_002625c8 {
PS2X_DECOMP(0x2625C8, GetSlot730FC8Plus20, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(0x730FC8u) + 0x20;
    g.st32(obj, t1);
    ret(ctx, t1);
}
} // namespace fn_002625c8

// ===== 0x2625E0 BoxOutsidePlanes (was 002625e0_BoxOutsidePlanes.cpp) =====
// 0x2625E0 BoxOutsidePlanes(box, result): *result = 2, then for each of the 6 planes (20 bytes each: normal, d,
// three selector bytes at +0x10..0x12) from (*0x730FC8 + *0x6B4170 + 0x60): picks per axis the max or min corner of
// the box (corners at box+0x60 and box+0x6C, 12 bytes apart: selector 0 picks +0x6C) and stops with *result = 1 at
// the first plane where normal . corner - d > 0. f0 = the last plane value.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002625e0 {
PS2X_DECOMP(0x2625E0, BoxOutsidePlanes, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0), result = arg(ctx, 1);
    g.st32(result, 2);
    uint32_t plane = g.ld32(0x730FC8u) + g.ld32(0x6B4170u) + 0x60;
    float d = 0.0f;
    for (int i = 0; i < 6; ++i, plane += 0x14)
    {
        const float x = g.ldf(box + (1 - g.ld8(plane + 0x10)) * 12 + 0x60);
        const float y = g.ldf(box + (1 - g.ld8(plane + 0x11)) * 12 + 0x64);
        const float z = g.ldf(box + (1 - g.ld8(plane + 0x12)) * 12 + 0x68);
        d = sub_s(add_s(add_s(mul_s(x, g.ldf(plane)), mul_s(y, g.ldf(plane + 4))), mul_s(z, g.ldf(plane + 8))),
                g.ldf(plane + 0xC));
        if (lt_s(0.0f, d))
        {
            g.st32(result, 1);
            break;
        }
    }
    ctx->f[0] = d;
    retVoid(ctx);
}
} // namespace fn_002625e0

// ===== 0x2626B8 CopyFlagBit6From730FCC (was 002626b8_CopyFlagBit6From730FCC.cpp) =====
// 0x2626B8 CopyFlagBit6From730FCC(obj): p+0x2A (byte) = bit 6 of word +8 of what 0x730FCC points to (v0 keeps the
// upper half of the address).
#include "ps2x_decomp.h"
namespace fn_002626b8 {
PS2X_DECOMP(0x2626B8, CopyFlagBit6From730FCC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(0x730FCCu);
    const uint32_t t2 = (g.ld32(t1 + 8) >> 6) & 1;
    g.st8(obj + 0x2A, static_cast<uint8_t>(t2));
    ret(ctx, 0x730000u);
}
} // namespace fn_002626b8

// ===== 0x2626D8 ResetScalesIfFlag20 (was 002626d8_ResetScalesIfFlag20.cpp) =====
// 0x2626D8 ResetScalesIfFlag20(obj): when flag 0x20 is set at +8 of the current object (0x730FCC), runs 0x262460
// ResetScaleIfFlag2 over 0x25C0F0 (with 0) and returns 0x25C170(obj's +8, 0x262460, 0); else returns 0.
#include "ps2x_decomp.h"
namespace fn_002626d8 {
PS2X_DECOMP(0x2626D8, ResetScalesIfFlag20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t current = g.ld32(0x730FCCu);
    const uint32_t flag = g.ld32(current + 8u) & 0x20u;
    const uint32_t list = g.ld32(arg(ctx, 0) + 8u);
    setReg(ctx, 5, 0x730000u);
    setReg(ctx, 3, current);
    if (flag == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x25C0F0u, {0x262460u, 0});
    call(rdram, ctx, runtime, 0x25C170u, {list, 0x262460u, 0});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002626d8

// ===== 0x262748 SetupDrawFlags262748 (was 00262748_SetupDrawFlags262748.cpp) =====
// 0x262748 SetupDrawFlags262748(object, arg): with part = object +8 it runs 0x2624A8(part, object), 0x262528(part),
// 0x262530(object), 0x2625C8(arg) and 0x2625E0(part, &word), then sets the bytes +0x29 (a mode) and +0x28 (the byte
// at 0x6B3550 plus bits) from the flags word at *(object +0xC):
//   bit 0 set: 4, nothing added; low byte 0 or bit 1 set: 3, bit 2; bit 4: 4, nothing; bit 3: 2, bit 4; otherwise
//   6 (bit 5 set) or 1, bits 2 and 4.
// Unless the word 0x2625E0 left is 2, +0x28 also gets bit 1. Then 0x2626B8(object, word) and 0x2626D8(object).
// Returns 1. 0x50-byte frame: the word +0, ra +0x10, s2..s0 +0x20..+0x40. Reached only through a pointer; its funcs2
// entry 0x262740 starts with two dead instructions of the function before.
#include "ps2x_decomp.h"
namespace fn_00262748 {
PS2X_DECOMP(0x262748, SetupDrawFlags262748, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4), arg = reg64(ctx, 5);
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    uint64_t saved[6]; // s0-s2
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x30u, saved[2]);
    g.st64(sp + 0x38u, saved[3]);
    g.st64(sp + 0x20u, saved[4]);
    g.st64(sp + 0x28u, saved[5]);
    g.st64(sp + 0x10u, reg64(ctx, 31));
    g.st64(sp + 0x40u, saved[0]);
    g.st64(sp + 0x48u, saved[1]);
    const uint32_t o = static_cast<uint32_t>(object);
    const uint32_t part = g.ld32(o + 8u);
    setReg64(ctx, 17, arg);
    setReg64(ctx, 18, object);
    setReg(ctx, 16, part);
    setReg(ctx, 4, part);
    setReg64(ctx, 5, object);
    call(rdram, ctx, runtime, 0x2624A8u);
    setReg(ctx, 4, part);
    call(rdram, ctx, runtime, 0x262528u);
    setReg64(ctx, 4, object);
    call(rdram, ctx, runtime, 0x262530u);
    setReg64(ctx, 4, arg);
    call(rdram, ctx, runtime, 0x2625C8u);
    setReg(ctx, 4, part);
    setReg(ctx, 5, sp);
    call(rdram, ctx, runtime, 0x2625E0u);
    const uint32_t flags = g.ld32(g.ld32(o + 0xCu));
    const uint32_t word = g.ld32(sp);
    const uint32_t base = g.ld8(0x6B3550u);
    uint32_t mode, bits;
    if ((flags & 1u) != 0)
        mode = 4, bits = base;
    else if ((flags & 0xFFu) == 0 || (flags & 2u) != 0)
        mode = 3, bits = base | 4u;
    else if ((flags & 0x10u) != 0)
        mode = 4, bits = base;
    else if ((flags & 8u) != 0)
        mode = 2, bits = base | 0x10u;
    else
        mode = (flags & 0x20u) != 0 ? 6u : 1u, bits = base | 0x14u;
    g.st8(o + 0x29u, mode);
    g.st8(o + 0x28u, bits);
    if (word != 2u)
        g.st8(o + 0x28u, g.ld8(o + 0x28u) | 2u);
    setReg64(ctx, 4, object);
    setReg(ctx, 5, word);
    call(rdram, ctx, runtime, 0x2626B8u);
    setReg64(ctx, 4, object);
    call(rdram, ctx, runtime, 0x2626D8u);
    saved[0] = g.ld64(sp + 0x40u);
    saved[1] = g.ld64(sp + 0x48u);
    saved[2] = g.ld64(sp + 0x30u);
    saved[3] = g.ld64(sp + 0x38u);
    saved[4] = g.ld64(sp + 0x20u);
    saved[5] = g.ld64(sp + 0x28u);
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp + 0x10u));
    ret(ctx, 1);
}
} // namespace fn_00262748

// ===== 0x262880 InstanceStripVertices (was 00262880_InstanceStripVertices.cpp) =====
// 0x262880 InstanceStripVertices(instance): writes an instance's vertex data into its DMA batches (a leaf; returns
// 1). The vertices are walked in strip order: a pattern from the tables at 0x6AB838 (the tristrip set when bit 2
// of the flags *(+0xC) is set) gives, per step, two shifts and an advance for the running base, and each vertex's
// index is the index list's halfword (*(+0x2C), or the table itself with flags bit 0x100) at base << shift plus
// base << the other shift. Each batch block B (**(+0x30) + 0x18) has per stream its first qword (+X), the vertex
// count per batch (+X-8), the stride between batches (+X+8) and the last batch's (+X+0xC); a batch overlaps the
// last by the strip's restart count (2 for flags bit 1, 1 for bit 8). Streams (each when the pipeline's
// instance flags +0x34 have the bit and the geometry stream's descriptor (+4)+0x20.. is used, bit 0, and not
// bit 8): positions (0x10, 12 bytes from geometry+8), the same as 16-byte normals with w = 0, texture coordinates
// (0x180, with the engine's (0x730FCC) flags 0x84: one set from +0x10, or two, the second +0x14 with 0x80),
// prelight colours (0x40, words from +0x30, or opaque black without engine flag 8) and packed normals (0x20,
// bytes from +0xC, three or with the descriptor's 0x2000 clear four, zeroes without engine flag 0x10).
// 0xA0-byte frame: the engine block +0, fp +0x10, s7..s0 +0x20..+0x90.
#include "ps2x_decomp.h"
namespace fn_00262880 {
PS2X_DECOMP(0x262880, InstanceStripVertices, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inst = reg(ctx, 4); // s0
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const uint32_t sp = reg(ctx, 29) - 0xA0u;
    const int slotOf[9] = {0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20, 0x10}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st32(sp, g.ld32(0x730FCCu));
    const auto engineFlags = [&]() { return g.ld32(g.ld32(sp) + 8u); };
    const uint32_t geo = g.ld32(inst + 8u); // s7
    const uint32_t B = g.ld32(g.ld32(inst + 0x30u)) + 0x18u; // t7
    const uint32_t vertices = g.ld32(B + 0xCu); // fp
    // the strip pattern
    const uint32_t T = 0x6AB838u;
    uint32_t next, advance, shiftA, shiftB, base0; // t9, s5, s3, s2, s6
    if (g.ld32(g.ld32(inst + 0xCu)) & 2u)
    {
        next = g.ld8(T + 7u), base0 = g.ld8(T + 8u), advance = T + 0xFu, shiftA = T + 9u, shiftB = T + 0xCu;
    }
    else
    {
        next = g.ld8(T + 2u), base0 = g.ld8(T + 3u), advance = T + 6u, shiftA = T + 4u, shiftB = T + 5u;
    }
    const uint32_t flags = g.ld32(g.ld32(inst + 0xCu));
    const uint32_t restart = (flags & 1u) ? 2u : (flags & 8u) ? 1u : 0u; // s4
    uint32_t indices = T; // t8
    if ((g.ld32(g.ld32(inst + 0xCu)) & 0x100u) == 0)
    {
        std::swap(shiftA, shiftB);
        indices = g.ld32(g.ld32(inst + 0x2Cu));
    }
    // one stream: the batches, the strip state (t5, t2) restarting with each stream
    uint32_t state = 0, stripBase = 0;
    const auto vertexIndex = [&](bool mask) {
        const uint32_t step = state;
        const uint32_t a = g.ld16(indices + ((stripBase << (g.ld8(shiftA + step) & 31u)) << 1));
        uint32_t index = a + (stripBase << (g.ld8(shiftB + step) & 31u));
        if (mask)
            index &= 0xFFFFu;
        state = (next >> ((step << 1) & 31u)) & 3u;
        stripBase += g.ld8(advance + step);
        return index;
    };
    const auto stream = [&](uint32_t X, const auto &batch) { // batch(out, count) writes count vertices
        state = 0;
        stripBase = base0;
        uint32_t block = g.ld32(B + 8u) + (g.ld32(B + X) << 4), left = vertices, out = block;
        while (static_cast<int32_t>(left) > 0)
        {
            uint32_t count;
            if (static_cast<int32_t>(g.ld32(B + 0x18u)) < static_cast<int32_t>(left))
            {
                count = g.ld32(B + X - 8u);
                left -= count - restart;
            }
            else // the last batch
            {
                count = left;
                left = 0;
                block -= static_cast<uint32_t>(static_cast<int16_t>(g.ld16(B + X + 0xCu))) << 4;
                out = block;
            }
            batch(out, count);
            stripBase -= restart;
            block += static_cast<uint32_t>(static_cast<int16_t>(g.ld16(B + X + 8u))) << 4;
            out = block;
        }
    };
    const auto used = [&](uint32_t descOff) {
        const uint32_t d = g.ld32(g.ld32(inst + 4u) + descOff);
        return (d & 1u) != 0 && (d & 8u) == 0;
    };
    const auto copyFloat = [&](uint32_t &out, uint32_t from) {
        ctx->f[0] = g.ldf(from);
        g.stf(out, ctx->f[0]);
        out += 4u;
    };
    if (g.ld32(inst + 0x34u) & 0x10u)
    {
        if (used(0x20u)) // positions
            stream(0x98u, [&](uint32_t &out, uint32_t count) {
                const uint32_t src = g.ld32(geo + 8u);
                for (; count != 0; --count)
                {
                    const uint32_t v = src + vertexIndex(true) * 0xCu;
                    for (uint32_t k = 0; k < 3; ++k)
                        copyFloat(out, v + k * 4u);
                }
            });
        if (g.ld32(inst + 0x34u) & 0x10u && used(0x28u)) // the same, 16 bytes with w = 0
            stream(0xB0u, [&](uint32_t &out, uint32_t count) {
                const uint32_t src = g.ld32(geo + 8u);
                for (; count != 0; --count)
                {
                    const uint32_t v = src + vertexIndex(true) * 0xCu;
                    for (uint32_t k = 0; k < 3; ++k)
                        copyFloat(out, v + k * 4u);
                    g.st32(out, 0);
                    out += 4u;
                }
            });
    }
    if (g.ld32(inst + 0x34u) & 0x180u)
    {
        if (used(0x30u) && (engineFlags() & 0x84u)) // texture coordinates
            stream(0xC8u, [&](uint32_t &out, uint32_t count) {
                const uint32_t src = g.ld32(geo + 0x10u);
                for (; count != 0; --count)
                {
                    const uint32_t v = src + (vertexIndex(true) << 3);
                    copyFloat(out, v);
                    copyFloat(out, v + 4u);
                }
            });
        if (g.ld32(inst + 0x34u) & 0x180u && used(0x38u) && (engineFlags() & 0x84u)) // both sets
        {
            const bool second = (engineFlags() & 0x80u) != 0;
            const uint32_t first = g.ld32(geo + 0x10u), other = second ? g.ld32(geo + 0x14u) : first;
            stream(0xE0u, [&](uint32_t &out, uint32_t count) {
                for (; count != 0; --count)
                {
                    const uint32_t off = vertexIndex(true) << 3;
                    copyFloat(out, first + off);
                    copyFloat(out, first + off + 4u);
                    copyFloat(out, other + off);
                    copyFloat(out, other + off + 4u);
                }
            });
        }
    }
    if (g.ld32(inst + 0x34u) & 0x40u && used(0x40u)) // prelight colours
        stream(0xF8u, [&](uint32_t &out, uint32_t count) {
            const uint32_t src = g.ld32(geo + 0x30u);
            if (engineFlags() & 8u)
                for (; count != 0; --count)
                {
                    g.st32(out, g.ld32(src + (vertexIndex(true) << 2)));
                    out += 4u;
                }
            else
                for (; count != 0; --count)
                {
                    g.st32(out, 0xFF000000u); // opaque black
                    out += 4u;
                }
        });
    if (g.ld32(inst + 0x34u) & 0x20u && used(0x48u)) // packed normals
        stream(0x110u, [&](uint32_t &out, uint32_t count) {
            const uint32_t src = g.ld32(geo + 0xCu);
            const bool indexed = (engineFlags() & 0x10u) != 0;
            const bool three = (g.ld32(g.ld32(inst + 4u) + 0x48u) & 0x2000u) != 0;
            for (; count != 0; --count)
            {
                const uint32_t v = indexed ? src + (vertexIndex(false) << 2) : 0;
                for (uint32_t k = 0; k < (three ? 3u : 4u); ++k)
                {
                    g.st8(out, indexed && k < 3 ? g.ld8(v + k) : 0);
                    out += 1u;
                }
            }
        });
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 2, 1);
    retVoid(ctx);
}
} // namespace fn_00262880

// ===== 0x263260 ClearWordAt_263260 (was 00263260_ClearWordAt_263260.cpp) =====
// 0x263260 ClearWordAt_263260(base, off): the word at base + off = 0; returns base.
#include "ps2x_decomp.h"
namespace fn_00263260 {
PS2X_DECOMP(0x263260, ClearWordAt_263260, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t p = arg(ctx, 0) + arg(ctx, 1);
    setReg(ctx, 5, p);
    g.st32(p, 0u);
    retVoid(ctx);
}
} // namespace fn_00263260

// ===== 0x263270 DestroyPluginResources (was 00263270_DestroyPluginResources.cpp) =====
// 0x263270 DestroyPluginResources(object, offset, size): a plugin destructor: when the word at object + offset is
// set, DestroyResourceArray 0x264DD8(that word, object + offset; the rest as they are). Returns object (all of a0).
// 0x20-byte frame: ra +0, s0 +0x10. Reached only through a pointer.
#include "ps2x_decomp.h"
namespace fn_00263270 {
PS2X_DECOMP(0x263270, DestroyPluginResources, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x10u, s0[0]);
    g.st64(sp + 0x18u, s0[1]);
    g.st64(sp, reg64(ctx, 31));
    const uint32_t slot = static_cast<uint32_t>(object) + reg(ctx, 5);
    setReg(ctx, 5, slot);
    setReg(ctx, 4, g.ld32(slot));
    if (g.ld32(slot) != 0)
    {
        setReg64(ctx, 16, object);
        call(rdram, ctx, runtime, 0x264DD8u);
    }
    setReg64(ctx, 2, object);
    setReg64(ctx, 31, g.ld64(sp));
    s0[0] = g.ld64(sp + 0x10u);
    s0[1] = g.ld64(sp + 0x18u);
    std::memcpy(&ctx->r[16], s0, sizeof s0);
    retVoid(ctx);
}
} // namespace fn_00263270

// ===== 0x2632B0 EnsureArrayFor54 (was 002632b0_EnsureArrayFor54.cpp) =====
// 0x2632B0 EnsureArrayFor54(obj): makes sure the word array in obj's plugin data (obj plus the offset at gp-0x6EC0)
// holds as many entries as the halfword +4 of the object at obj +0x54. With no object at +0x54 it just clears the
// array pointer. Otherwise it (re)allocates with 0x264E90 ResizeWordArray when the array is missing or its count
// differs. Returns obj, or NULL when the array pointer is then NULL.
#include "ps2x_decomp.h"
namespace fn_002632b0 {
PS2X_DECOMP(0x2632B0, EnsureArrayFor54, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    const uint32_t source = g.ld32(o + 0x54);
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x6EC0u);
    const uint32_t holder = o + offset;
    if (source == 0)
    {
        g.st32(holder, 0);
        setReg64(ctx, 2, obj);
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t array = g.ld32(holder);
    bool resize = array == 0;
    if (!resize)
    {
        const uint32_t wanted = g.ld16(source + 4);
        setReg(ctx, 3, wanted);
        resize = g.ld32(array) != wanted;
    }
    uint32_t result = holder;
    if (resize)
    {
        setReg(ctx, 5, offset);
        result = call(rdram, ctx, runtime, 0x264E90u, {holder, g.ld16(g.ld32(o + 0x54) + 4)});
    }
    if (g.ld32(result) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002632b0

// ===== 0x263338 EnsureArrayForSkin (was 00263338_EnsureArrayForSkin.cpp) =====
// 0x263338 EnsureArrayForSkin(obj): like 0x2632B0, for the object at obj +0x18: when that object's +0x54 object
// is set and its count +0x18 is at least 2, makes sure the word array in obj's plugin data (offset at gp-0x6EB8)
// has as many entries as halfword +4 of the +0x54 object (0x264E90 ResizeWordArray when missing or different) and
// returns obj, or NULL when the array pointer is then NULL. Otherwise clears the array pointer and returns obj.
#include "ps2x_decomp.h"
namespace fn_00263338 {
PS2X_DECOMP(0x263338, EnsureArrayForSkin, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    const uint32_t inner = g.ld32(o + 0x18);
    const uint32_t source = g.ld32(inner + 0x54);
    setReg(ctx, 4, inner);
    if (source == 0 || static_cast<int32_t>(g.ld32(inner + 0x18)) < 2)
    {
        g.st32(o + g.ld32(reg(ctx, 28) - 0x6EB8u), 0);
        setReg(ctx, 3, source);
        setReg64(ctx, 2, obj);
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x6EB8u);
    const uint32_t holder = o + offset;
    setReg(ctx, 5, holder);
    const uint32_t array = g.ld32(holder);
    bool resize = array == 0;
    if (!resize)
    {
        const uint32_t wanted = g.ld16(source + 4);
        setReg(ctx, 3, wanted);
        resize = g.ld32(array) != wanted;
    }
    uint32_t result = holder;
    if (resize)
    {
        setReg(ctx, 6, offset);
        result = call(rdram, ctx, runtime, 0x264E90u, {holder, g.ld16(g.ld32(inner + 0x54) + 4)});
    }
    if (g.ld32(result) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00263338

// ===== 0x2633D0 EnsureArrayFor78 (was 002633d0_EnsureArrayFor78.cpp) =====
// 0x2633D0 EnsureArrayFor78(obj): makes sure the word array in obj's plugin data (obj plus the offset at gp-0x6EBC)
// holds as many entries as the halfword +4 of the object at obj +0x78. With no object at +0x78 it just clears the
// array pointer. Otherwise it (re)allocates with 0x264E90 ResizeWordArray when the array is missing or its count
// differs. Returns obj, or NULL when the array pointer is then NULL.
#include "ps2x_decomp.h"
namespace fn_002633d0 {
PS2X_DECOMP(0x2633D0, EnsureArrayFor78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    const uint32_t source = g.ld32(o + 0x78);
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x6EBCu);
    const uint32_t holder = o + offset;
    if (source == 0)
    {
        g.st32(holder, 0);
        setReg64(ctx, 2, obj);
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t array = g.ld32(holder);
    bool resize = array == 0;
    if (!resize)
    {
        const uint32_t wanted = g.ld16(source + 4);
        setReg(ctx, 3, wanted);
        resize = g.ld32(array) != wanted;
    }
    uint32_t result = holder;
    if (resize)
    {
        setReg(ctx, 5, offset);
        result = call(rdram, ctx, runtime, 0x264E90u, {holder, g.ld16(g.ld32(o + 0x78) + 4)});
    }
    if (g.ld32(result) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002633d0

// ===== 0x263458 EnsureMatchingInstance263458 (was 00263458_EnsureMatchingInstance263458.cpp) =====
// 0x263458 EnsureMatchingInstance(atomic): geometry = atomic+0x18, wanted = geometry's +0x54 (NULL -> return 1).
// The instance slot is in the geometry (plugin offset *0x6B41B0) when geometry+0x18 == 1, else in the atomic
// (plugin offset at gp-0x6EB8). When the slot holds an instance whose first word equals wanted's +4 halfword it
// returns 1; otherwise it builds one (0x264E90(slot, that halfword, wanted, ...)) and returns 1 when the result's
// first word is set, else 0.
#include "ps2x_decomp.h"
namespace fn_00263458 {
PS2X_DECOMP(0x263458, EnsureMatchingInstance263458, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t atomic = arg(ctx, 0);
    const uint32_t geometry = g.ld32(atomic + 0x18u);
    const uint32_t wanted = g.ld32(geometry + 0x54u);
    if (wanted == 0)
        return ret(ctx, 1);
    uint32_t built;
    if (g.ld32(geometry + 0x18u) == 1) {
        const uint32_t offset = g.ld32(0x6B41B0u);
        const uint32_t slot = geometry + offset;
        const uint32_t instance = g.ld32(slot);
        if (instance != 0 && g.ld32(instance) == g.ld16(wanted + 4u))
            return ret(ctx, 1);
        const uint32_t again = g.ld32(geometry + 0x54u);
        built = call(rdram, ctx, runtime, 0x264E90u, {slot, g.ld16(again + 4u), wanted, offset});
    } else {
        const uint32_t offset = g.ld32(reg(ctx, 28) - 0x6EB8u);
        const uint32_t slot = atomic + offset;
        const uint32_t instance = g.ld32(slot);
        if (instance != 0 && g.ld32(instance) == g.ld16(wanted + 4u))
            return ret(ctx, 1);
        const uint32_t again = g.ld32(geometry + 0x54u);
        built = call(rdram, ctx, runtime, 0x264E90u, {slot, g.ld16(again + 4u), wanted, slot, offset});
    }
    return ret(ctx, g.ld32(built) != 0 ? 1 : 0);
}
} // namespace fn_00263458

// ===== 0x263528 PipelineCacheValid (was 00263528_PipelineCacheValid.cpp) =====
// 0x263528 PipelineCacheValid(obj): 1 when obj has no pipeline (+0x78), or its cached entry (the word at obj + the
// offset at gp - 0x6EBC) is set and has the pipeline's id (short at +4); else looks it up with 0x264E90(the cache
// word's address, id) and returns 1 when the result's first word is set, else 0.
#include "ps2x_decomp.h"
namespace fn_00263528 {
PS2X_DECOMP(0x263528, PipelineCacheValid, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t pipeline = g.ld32(obj + 0x78u);
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x6EBCu);
    setReg(ctx, 3, pipeline);
    setReg(ctx, 2, offset);
    if (pipeline == 0)
        return ret(ctx, 1);
    const uint32_t slot = obj + offset;
    const uint32_t cached = g.ld32(slot);
    setReg(ctx, 6, offset);
    setReg(ctx, 5, slot);
    if (cached != 0)
    {
        const uint32_t id = g.ld16(pipeline + 4u);
        const uint32_t cachedId = g.ld32(cached);
        setReg(ctx, 3, id);
        if (cachedId == id)
        {
            setReg(ctx, 3, cached); // the original re-reads the cache word (non-zero here)
            return ret(ctx, 1);
        }
    }
    const uint32_t pipeline2 = g.ld32(obj + 0x78u);
    setReg(ctx, 2, pipeline2);
    call(rdram, ctx, runtime, 0x264E90u, {slot, g.ld16(pipeline2 + 4u)});
    const uint32_t first = g.ld32(reg(ctx, 2));
    setReg(ctx, 3, first);
    return ret(ctx, first != 0 ? 1u : 0u);
}
} // namespace fn_00263528

// ===== 0x263590 SkinGeometryPluginAttach263590 (was 00263590_SkinGeometryPluginAttach263590.cpp) =====
// 0x263590 SkinGeometryPluginAttach(): registers plugin 0x50F (4 bytes, constructor 0x263260, destructor
// 0x263270) with three object types: 0x256C90 (copy 0x2632B0; offset to gp-0x6EC0), 0x255E78 (copy 0x263338;
// gp-0x6EB8) and 0x25B7A8 (copy 0x2633D0; gp-0x6EBC), then the stream callbacks 0x255F40(0x50F, 0x263458) and
// 0x25B828(0x50F, 0x263528). Returns 1 when none of the offsets at 0x6B41B0/B4/B8 or the two results is negative.
#include "ps2x_decomp.h"
namespace fn_00263590 {
PS2X_DECOMP(0x263590, SkinGeometryPluginAttach263590, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t gp = reg(ctx, 28);
    const uint32_t ctor = 0x263260u, dtor = 0x263270u;
    g.st32(gp - 0x6EC0u, call(rdram, ctx, runtime, 0x256C90u, {4, 0x50F, ctor, dtor, 0x2632B0u}));
    g.st32(gp - 0x6EB8u, call(rdram, ctx, runtime, 0x255E78u, {4, 0x50F, ctor, dtor, 0x263338u}));
    g.st32(gp - 0x6EBCu, call(rdram, ctx, runtime, 0x25B7A8u, {4, 0x50F, ctor, dtor, 0x2633D0u}));
    call(rdram, ctx, runtime, 0x255F40u, {0x50F, 0x263458u});
    const int64_t first = static_cast<int64_t>(reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x25B828u, {0x50F, 0x263528u});
    const int64_t all = first | static_cast<int64_t>(reg64(ctx, 2)) |
                        static_cast<int32_t>(g.ld32(0x6B41B0u)) | static_cast<int32_t>(g.ld32(0x6B41B8u)) |
                        static_cast<int32_t>(g.ld32(0x6B41B4u));
    return ret(ctx, all < 0 ? 0 : 1);
}
} // namespace fn_00263590

// ===== 0x263678 ClearSlotField44 (was 00263678_ClearSlotField44.cpp) =====
// 0x263678 ClearSlotField44(): 0x25EE88 SetSlotField44(0) (a1.. passed through).
#include "ps2x_decomp.h"
namespace fn_00263678 {
PS2X_DECOMP(0x263678, ClearSlotField44, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x25EE88u, {0});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_00263678

// ===== 0x263698 SetupPipeline1001 (was 00263698_SetupPipeline1001.cpp) =====
// 0x263698 SetupPipeline1001() (RenderWare, part of a pipeline module's start-up): gets pipeline 0x1001 from 0x265168
// and keeps it in the module (RwEngineInstance + the offset in 0x6B4190, slot +0x5C). If there is one, finishes with
// 0x25EE88; if not, runs 0x263678 and reports error 0x80000006 (0x24A120 with 0x6AB850, then 0x24A068 RwError on an
// error record {2, code} on the stack). Returns 1 either way.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00263698 {
PS2X_DECOMP(0x263698, SetupPipeline1001, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kModuleOffset = 0x6B4190u;
    call(rdram, ctx, runtime, 0x265168u, {0x1001u});
    const uint64_t pipeline = reg64(ctx, 2);
    setReg64(ctx, 4, pipeline);
    setReg(ctx, 2, rw_engine::kGlobals);
    const uint32_t module = g.ld32(kModuleOffset) + rw_engine::kGlobals;
    setReg(ctx, 3, module);
    g.st32(module + 0x5Cu, static_cast<uint32_t>(pipeline));
    if (pipeline != 0)
    {
        call(rdram, ctx, runtime, 0x25EE88u);
        return ret(ctx, 1);
    }
    call(rdram, ctx, runtime, 0x263678u);
    const uint32_t errorRecord = stackFrame.at(0);
    g.st32(errorRecord, 2);
    call(rdram, ctx, runtime, 0x24A120u, {0x80000006u, 0x6AB850u});
    g.st32(errorRecord + 4u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24A068u, {errorRecord});
    return ret(ctx, 1);
}
} // namespace fn_00263698

// ===== 0x263720 ClearSlotField40 (was 00263720_ClearSlotField40.cpp) =====
// 0x263720 ClearSlotField40(): 0x25EE28 SetSlotField40(0) (a1.. passed through).
#include "ps2x_decomp.h"
namespace fn_00263720 {
PS2X_DECOMP(0x263720, ClearSlotField40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x25EE28u, {0});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_00263720

// ===== 0x263740 SetupPipeline1003 (was 00263740_SetupPipeline1003.cpp) =====
// 0x263740 SetupPipeline1003() (RenderWare, part of a pipeline module's start-up): gets pipeline 0x1003 from 0x265168
// and keeps it in the module (RwEngineInstance + the offset in 0x6B4190, slot +0x58). If there is one, finishes with
// 0x25EE28; if not, runs 0x263720 and reports error 0x80000006 (0x24A120 with 0x6AB868, then 0x24A068 RwError on an
// error record {2, code} on the stack). Returns 1 either way.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00263740 {
PS2X_DECOMP(0x263740, SetupPipeline1003, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kModuleOffset = 0x6B4190u;
    call(rdram, ctx, runtime, 0x265168u, {0x1003u});
    const uint64_t pipeline = reg64(ctx, 2);
    setReg64(ctx, 4, pipeline);
    setReg(ctx, 2, rw_engine::kGlobals);
    const uint32_t module = g.ld32(kModuleOffset) + rw_engine::kGlobals;
    setReg(ctx, 3, module);
    g.st32(module + 0x58u, static_cast<uint32_t>(pipeline));
    if (pipeline != 0)
    {
        call(rdram, ctx, runtime, 0x25EE28u);
        return ret(ctx, 1);
    }
    call(rdram, ctx, runtime, 0x263720u);
    const uint32_t errorRecord = stackFrame.at(0);
    g.st32(errorRecord, 2);
    call(rdram, ctx, runtime, 0x24A120u, {0x80000006u, 0x6AB868u});
    g.st32(errorRecord + 4u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24A068u, {errorRecord});
    return ret(ctx, 1);
}
} // namespace fn_00263740

// ===== 0x2637C8 ClearSlotField3C (was 002637c8_ClearSlotField3C.cpp) =====
// 0x2637C8 ClearSlotField3C(): 0x25EE58 SetSlotField3C(0) (a1.. passed through).
#include "ps2x_decomp.h"
namespace fn_002637c8 {
PS2X_DECOMP(0x2637C8, ClearSlotField3C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x25EE58u, {0});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_002637c8

// ===== 0x2637E8 OpenEngineModule2637E8 (was 002637e8_OpenEngineModule2637E8.cpp) =====
// 0x2637E8 OpenEngineModule2637E8(): object = 0x265168(0x1002), stored at +0x54 of the engine-globals block at the
// offset in 0x6B4190. If it was created, calls 0x25EE58(object). If not, calls 0x2637C8() and reports error
// {2, 0x24A120(0x80000006, 0x6AB880)} with 0x24A068. Returns 1 either way.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002637e8 {
PS2X_DECOMP(0x2637E8, OpenEngineModule2637E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint32_t object = call(rdram, ctx, runtime, 0x265168u, {0x1002});
    const uint64_t made = reg64(ctx, 2);
    const uint32_t block = g.ld32(0x6B4190u) + rw_engine::kGlobals;
    setReg64(ctx, 4, made);
    setReg(ctx, 3, block);
    g.st32(block + 0x54, object);
    if (made != 0)
    {
        setReg(ctx, 2, rw_engine::kGlobals);
        call(rdram, ctx, runtime, 0x25EE58u);
        return ret(ctx, 1);
    }
    setReg(ctx, 2, rw_engine::kGlobals);
    call(rdram, ctx, runtime, 0x2637C8u);
    const uint32_t error = stackFrame.at(0);
    g.st32(error, 2);
    setReg(ctx, 2, 2);
    g.st32(error + 4, call(rdram, ctx, runtime, 0x24A120u, {0x80000006u, 0x6AB880u}));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    ret(ctx, 1);
}
} // namespace fn_002637e8

// ===== 0x263888 RunTwiceIfSet18 (was 00263888_RunTwiceIfSet18.cpp) =====
// 0x263888 RunTwiceIfSet18(obj, ...): if the word at obj+0x18 is 0, returns it (0); otherwise calls 0x22E120 twice
// (the second call gets the registers the first left) and returns what the second returns.
#include "ps2x_decomp.h"
namespace fn_00263888 {
PS2X_DECOMP(0x263888, RunTwiceIfSet18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t value = g.ld32(arg(ctx, 0) + 0x18u);
    if (value == 0)
        return ret(ctx, 0);
    setReg(ctx, 2, value);
    call(rdram, ctx, runtime, 0x22E120u);
    call(rdram, ctx, runtime, 0x22E120u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00263888

// ===== 0x2638B8 SetupPacketLayout2638B8 (was 002638b8_SetupPacketLayout2638B8.cpp) =====
// 0x2638B8 SetupPacketLayout2638B8(object) (the PS2 pipeline's per-object packet layout): from the 12 attribute
// descriptors at +0x20 (8 bytes each, flags at +0; bit 0 = present, 0x2000 = in the batch, 0x10 = kept without data)
// works out two layout blocks, +0x1F0 and +0xB8. First the vertex sizes: +0x1F0 = 12 / 4, +0xB8 = 4, +0xB9 = 2 / 1 /
// 0 by +0xB0's flags, +0x1F1 = 0; descriptors 10 and 11 are set to 0x68002001 / 0x6E002001. The descriptors with
// bit 0 or 0x10 among the first 10 must number +0xB6 (else 0); +0xB4 = 1 when every present one has 0x2000.
// For each block (+0 stride, +1 skip, +4 budget): with +0xB4 set, batch = budget / count / stride * stride (at least
// the stride, else 0) and a second batch from budget / (count + 2), and +0xC / +0x14 = 0xFFFF / their sizes in
// quadwords; without it, batch = (budget / count - skip) / stride * stride + skip (at least stride + skip, else 0),
// the second likewise from count + 2, and +0xC = +0x14 = 1. Then +8 / +0x10 are the batches, and for the first 10
// (and then all 12) descriptors each present attribute's entry (+0x18 + 0x18 i) gets its number (+0x2E), batch
// (+0x18 / +0x1C), quadword offset (+0x20 / +0x24) and the running size of the packet header (+0x28 / +0x2A), the
// sizes coming from each attribute's packing (12 / 8 / 6 / 4 / 2 / 1.5 bytes per vertex by its slot; slots 6-9 of the
// second pass take one quadword). The divisions copy the game's own breaks (break 7 when count is 0 or a size is 0).
// PS2RECOMP-QUIRK: a division by 0 gives lo = -1 (or 1 for a negative dividend) as PS2Recomp does and goes on after
// handleBreak; on the PS2 the break 7 traps (only where the game checks), the other divisions by 0 are undefined.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002638b8 {
PS2X_DECOMP(0x2638B8, SetupPacketLayout2638B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    std::memcpy(&rdram[frame.at(0x00)], &ctx->r[17], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[16], 16);
    auto finish = [&](uint32_t v)
    {
        std::memcpy(&ctx->r[16], &rdram[frame.at(0x10)], 16);
        std::memcpy(&ctx->r[17], &rdram[frame.at(0x00)], 16);
        ret(ctx, v);
    };
    // the EE's divu / div as PS2Recomp gives them (lo only; hi is not used)
    auto divu = [](uint32_t a, uint32_t b) { return b != 0 ? a / b : 0xFFFFFFFFu; };
    auto divs = [](int32_t a, int32_t b) -> int32_t
    {
        if (b == 0)
            return a < 0 ? 1 : -1;
        if (b == -1 && a == INT32_MIN)
            return INT32_MIN;
        return a / b;
    };
    auto brk = [&]() { runtime->handleBreak(rdram, ctx); }; // break 0, 7
    auto mul = [](uint32_t a, uint32_t b) { return static_cast<uint32_t>(static_cast<int32_t>(a) * static_cast<int64_t>(static_cast<int32_t>(b))); };
    auto sra = [](uint32_t v, int n) { return static_cast<uint32_t>(static_cast<int32_t>(v) >> n); };
    // bytes per vertex by slot, in quadword units the game's way
    auto twelve = [&](uint32_t n) { return sra(n * 3u + 3u, 2); };    // 3 words
    auto two = [&](uint32_t n) { return sra(n * 2u + 3u, 2); };       // 2 words
    auto quarter = [&](uint32_t n) { return sra(n + 3u, 2); };        // 1 word
    auto sixteenth = [&](uint32_t n) { return sra(n * 3u + 15u, 4); }; // 3 halfwords

    const uint32_t o = reg(ctx, 4);
    const uint32_t flags = g.ld32(o + 0xB0u);
    if ((flags & 1u) != 0 || (flags & 0xFFu) == 0)
    {
        g.st8(o + 0x1F0u, 0xC);
        g.st8(o + 0xB8u, 4);
        g.st8(o + 0xB9u, 2);
        g.st8(o + 0x1F1u, 0);
    }
    else if ((flags & 0xCu) != 0)
    {
        g.st8(o + 0xB9u, 1);
        g.st8(o + 0xB8u, 4);
        g.st8(o + 0x1F0u, 4);
        g.st8(o + 0x1F1u, 0);
    }
    else
    {
        g.st8(o + 0x1F1u, 0);
        g.st8(o + 0xB8u, 4);
        g.st8(o + 0x1F0u, 4);
        g.st8(o + 0xB9u, 0);
    }
    const uint32_t desc = o + 0x20u;
    g.st32(o + 0x70u, 0x68002001u);
    g.st32(o + 0x78u, 0x6E002001u);
    uint32_t allBatched = 1, count = 0;
    for (uint32_t i = 0; i < 10; ++i)
    {
        const uint32_t f = g.ld32(desc + 8u * i);
        if (f & 1u)
        {
            if ((f & 0x2000u) == 0)
                allBatched = 0;
            count = (count + 1u) & 0xFFu;
        }
        else if (f & 0x10u)
            count = (count + 1u) & 0xFFu;
    }
    g.st8(o + 0xB4u, static_cast<uint8_t>(allBatched));
    if (count != g.ld8(o + 0xB6u))
        return finish(0);

    for (uint32_t pass = 1, blk = o + 0x1F0u; pass < 3; ++pass, blk = o + 0xB8u)
    {
        if (allBatched)
        {
            const uint32_t budget = g.ld32(blk + 4u);
            if (count == 0)
                brk();
            const uint32_t stride = g.ld8(blk);
            const uint32_t batch = mul(stride, divu(divu(budget, count), stride));
            g.st32(blk + 8u, batch);
            if (static_cast<int32_t>(batch) < static_cast<int32_t>(stride))
                return finish(0);
            const uint32_t q = divu(budget, count + 2u);
            const uint32_t size = sra(batch << 2, 1) + 5u + sra(batch + 3u, 2) + sra(batch * 3u + 15u, 4);
            if (size == 0)
                brk();
            const uint32_t stride2 = g.ld8(blk);
            g.st32(blk + 0xCu, static_cast<uint32_t>(divs(0xFFFF, static_cast<int32_t>(size))));
            const uint32_t batch2 = mul(stride2, divu(q, stride2));
            // port 5506: slot 11's 3 halfwords per vertex count too (sixteenth twice: slots 5 and 11). Without it the
            // checker found +0x14 = 0xFFFF / 148 = 0x1BA where the game has 0xFFFF / 157 = 0x1A1 (batch 44)
            const uint32_t size2 = sra(batch2 << 2, 1) + 7u + sra(batch2 + 3u, 2) + sra(batch2 * 3u + 15u, 4) +
                                   sra(batch2 * 3u + 3u, 2) + sra(batch2 * 3u + 15u, 4);
            g.st32(blk + 0x10u, batch2);
            g.st32(blk + 0x14u, static_cast<uint32_t>(divs(0xFFFF, static_cast<int32_t>(size2))));
        }
        else
        {
            const uint32_t budget = g.ld32(blk + 4u);
            if (count == 0)
                brk();
            const uint32_t skip = g.ld8(blk + 1u), stride = g.ld8(blk);
            const uint32_t rest = divu(budget, count) - skip;
            const int32_t r = divs(static_cast<int32_t>(rest), static_cast<int32_t>(stride));
            g.st32(blk + 8u, rest);
            const uint32_t batch = skip + mul(stride, static_cast<uint32_t>(r));
            g.st32(blk + 8u, batch);
            if (static_cast<int32_t>(batch) < static_cast<int32_t>(stride + skip))
                return finish(0);
            const uint32_t q = divu(budget, count + 2u);
            g.st32(blk + 0xCu, 1);
            if (count + 2u == 0)
                brk();
            const uint32_t skip2 = g.ld8(blk + 1u), stride2 = g.ld8(blk);
            const uint32_t rest2 = q - skip2;
            const int32_t r2 = divs(static_cast<int32_t>(rest2), static_cast<int32_t>(stride2));
            g.st32(blk + 0x10u, rest2);
            g.st32(blk + 0x14u, 1);
            g.st32(blk + 0x10u, skip2 + mul(stride2, static_cast<uint32_t>(r2)));
        }

        // the header size, then the entries, for the first 10 descriptors (batch +8) and then all 12 (batch +0x10)
        const uint32_t headerStart = allBatched ? 1u : 2u;
        for (int round = 0; round < 2; ++round)
        {
            const uint32_t n = round == 0 ? 10u : 12u;
            const uint32_t batchAt = round == 0 ? 8u : 0x10u;
            const uint32_t sizeAt = round == 0 ? 0x18u : 0x1Cu, offsetAt = round == 0 ? 0x20u : 0x24u;
            const uint32_t headerAt = round == 0 ? 0x28u : 0x2Au;
            const uint32_t extra = g.ld8(o + 0xB5u);
            uint32_t header = headerStart;
            for (uint32_t i = 0; i < n; ++i)
            {
                const uint32_t f = g.ld32(desc + 8u * i);
                if ((f & 1u) == 0)
                    continue;
                if ((f & 0x2000u) == 0)
                {
                    header += 2u;
                    continue;
                }
                const uint32_t v = g.ld32(blk + batchAt);
                uint32_t add;
                switch (i)
                {
                case 0: add = twelve(v); break;
                case 1: add = v; break;
                case 2: add = two(v); break;
                case 3: add = v; break;
                case 4: add = quarter(v); break;
                case 5: add = sixteenth(v); break;
                case 10: add = twelve(v); break;
                case 11: add = sixteenth(v); break;
                default: add = 0; break; // slots 6-9: only the one quadword
                }
                header += add + 1u;
            }
            uint32_t last = 0, offset = extra * 2u + 1u, number = 0;
            for (uint32_t i = 0; i < n; ++i)
            {
                const uint32_t f = g.ld32(desc + 8u * i);
                const uint32_t e = blk + 0x18u * i;
                if ((f & 1u) == 0)
                {
                    if (f & 0x10u)
                    {
                        g.st8(e + 0x2Eu, static_cast<uint8_t>(number));
                        g.st32(e + sizeAt, 0);
                        g.st32(e + offsetAt, 0);
                        number = (number + 1u) & 0xFFu;
                        g.st16(e + 0x2Cu, 0);
                        g.st16(e + headerAt, 0);
                    }
                    continue;
                }
                g.st8(e + 0x2Eu, static_cast<uint8_t>(number));
                if ((g.ld32(desc + 8u * i) & 0x2000u) == 0)
                {
                    g.st32(e + sizeAt, 0);
                    g.st32(e + offsetAt, 0);
                    number = (number + 1u) & 0xFFu;
                    g.st16(e + 0x2Cu, 0);
                    g.st16(e + headerAt, 0);
                    continue;
                }
                const uint32_t v = g.ld32(blk + batchAt);
                offset = offset + 1u + last;
                g.st32(e + sizeAt, v);
                g.st32(e + offsetAt, offset);
                number = (number + 1u) & 0xFFu;
                g.st16(e + 0x2Cu, 0);
                g.st16(e + headerAt, static_cast<uint16_t>(header));
                switch (i)
                {
                case 0: last = twelve(v); break;
                case 1: last = v; break;
                case 2: last = two(v); break;
                case 3: last = v; break;
                case 4: last = quarter(v); break;
                case 5: last = sixteenth(v); break;
                case 10: last = twelve(v); break;
                case 11: last = sixteenth(v); break;
                default: break; // slots 6-9 keep the last size (the first pass has no case for them either)
                }
            }
        }
    }
    finish(1);
}
} // namespace fn_002638b8

// ===== 0x263FC0 PacketSize263FC0 (was 00263fc0_PacketSize263FC0.cpp) =====
// 0x263FC0 PacketSize263FC0(instance, vertices, entries, *batch, *perChain, *batches) (the PS2 pipeline's per-mesh
// packet size): with the object's layout block (instance +4; block +0xB8 when instance +0xC's first word has bit 0 or 3,
// else +0x1F0; its second batch size +0x10 / +0x14 when instance +0x24 is set, else +8 / +0xC) the vertices are split
// into batches of the block's batch size overlapping by its skip (batches = (vertices - skip - 1 + batch - skip) /
// (batch - skip), with the game's break 7 for a 0 divisor), the block's (instance +0x24 + 10) attribute entries are
// copied to entries (0x18 bytes each), and the packet's quadword count is added up. With the object's +0xB4 (all
// attributes batched): each attribute slot with a header (entries +0x10 / +0x28 / +0x40 / +0x58 / +0x70 / +0x88)
// adds its data (12 / 8 / 6 / 4 / 2 / 1.5 bytes per vertex) and the running header sizes go to +0x14 ... +0x8C (and
// +0x104 / +0x11C for the second set), plus 9 quadwords per chain of perChain batches. Without it: unbatched
// attributes add vertices * their size (descriptor +4) in words and get their data address in entry +8 (or +0xC), the
// batched ones their header offsets. Writes batch, perChain and batches; returns quadwords * 16 + 0x22F.
// PS2RECOMP-QUIRK: a division by 0 gives lo = 0xFFFFFFFF as PS2Recomp's divu does and goes on after handleBreak; on
// the PS2 the break 7 traps.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00263fc0 {
PS2X_DECOMP(0x263FC0, PacketSize263FC0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    static const uint32_t kAt[6] = {0x50, 0x40, 0x30, 0x20, 0x10, 0x00}; // s0-s5
    for (int i = 0; i < 6; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    auto divu = [](uint32_t a, uint32_t b) { return b != 0 ? a / b : 0xFFFFFFFFu; };
    auto brk = [&]() { runtime->handleBreak(rdram, ctx); }; // break 0, 7
    auto mul = [](uint32_t a, uint32_t b) { return static_cast<uint32_t>(static_cast<int32_t>(a) * static_cast<int64_t>(static_cast<int32_t>(b))); };
    auto sra = [](uint32_t v, int n) { return static_cast<uint32_t>(static_cast<int32_t>(v) >> n); };
    auto hword = [&](uint32_t a) { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(a)))); };

    const uint32_t inst = reg(ctx, 4), vertices = reg(ctx, 5), out = reg(ctx, 6);
    const uint32_t batchOut = reg(ctx, 7), perChainOut = reg(ctx, 8), batchesOut = reg(ctx, 9);
    const uint32_t o = g.ld32(inst + 4u);
    const uint32_t blk = (g.ld32(g.ld32(inst + 0xCu)) & 9u) != 0 ? o + 0xB8u : o + 0x1F0u;
    const bool second = g.ld32(inst + 0x24u) != 0;
    const uint32_t batch = g.ld32(blk + (second ? 0x10u : 8u));
    const uint32_t perChain = g.ld32(blk + (second ? 0x14u : 0xCu));
    const uint32_t skip = g.ld8(blk + 1u);
    const uint32_t step = batch - skip;
    if (step == 0)
        brk();
    const uint32_t batches = divu(vertices - skip - 1u + step, step);
    const uint32_t t7 = batches - 1u;
    const uint32_t total = mul(skip, t7) + vertices; // vertices with the overlaps
    if (g.ld32(inst + 0x24u) + 10u != 0)
        for (uint32_t k = 0; k < g.ld32(inst + 0x24u) + 10u; ++k) // the attribute entries
        {
            uint8_t e[0x18];
            for (uint32_t b = 0; b < 0x18; ++b)
                e[b] = g.ld8(blk + 0x18u + 0x18u * k + b);
            for (uint32_t b = 0; b < 0x18; ++b)
                g.st8(out + 0x18u * k + b, e[b]);
        }

    uint32_t qw = 0;
    const uint32_t lastBatch = total - mul(batch, t7); // vertices in the last batch
    if (g.ld8(o + 0xB4u) != 0)
    {
        const uint32_t spare = mul(batch, batches) - total;
        uint32_t headers = 1, size = 0;
        const uint32_t h10 = hword(out + 0x10u);
        if (h10 != 0)
        {
            headers = 2;
            qw = (total * 3u + 3u) >> 2;
        }
        g.st16(out + 0x14u, 0);
        if (h10 != 0)
            size = sra(spare * 3u, 2);
        const uint32_t h28 = hword(out + 0x28u);
        g.st16(out + 0x2Cu, static_cast<uint16_t>(size));
        if (h28 != 0)
        {
            ++headers;
            qw += total;
        }
        const uint32_t h40 = hword(out + 0x40u);
        if (h28 != 0)
            size += spare;
        if (h40 != 0)
        {
            ++headers;
            qw += (total * 2u + 3u) >> 2;
        }
        g.st16(out + 0x44u, static_cast<uint16_t>(size));
        if (h40 != 0)
            size += sra(spare, 1);
        const uint32_t h58 = hword(out + 0x58u);
        g.st16(out + 0x5Cu, static_cast<uint16_t>(size));
        if (h58 != 0)
        {
            ++headers;
            qw += total;
        }
        const uint32_t h70 = hword(out + 0x70u);
        if (h58 != 0)
            size += spare;
        if (h70 != 0)
        {
            ++headers;
            qw += (total + 3u) >> 2;
        }
        g.st16(out + 0x74u, static_cast<uint16_t>(size));
        if (h70 != 0)
            size += sra(spare, 2);
        const uint32_t h88 = hword(out + 0x88u);
        if (h88 != 0)
        {
            ++headers;
            qw += mul((batch * 3u + 15u) >> 4, t7) + ((lastBatch * 3u + 15u) >> 4);
        }
        g.st16(out + 0x8Cu, static_cast<uint16_t>(size));
        if (g.ld32(inst + 0x24u) != 0) // the second set: positions again and one more 1.5-byte attribute
        {
            if (h88 != 0)
                size += ((batch * 3u + 15u) >> 4) - ((lastBatch * 3u + 15u) >> 4);
            g.st16(out + 0x104u, static_cast<uint16_t>(size));
            size += sra(spare * 3u, 2);
            qw += (total * 3u + 3u) >> 2;
            g.st16(out + 0x11Cu, static_cast<uint16_t>(size));
            qw += mul((batch * 3u + 15u) >> 4, t7) + ((lastBatch * 3u + 15u) >> 4);
            headers += 2u; // the two second-set headers
        }
        if (perChain == 0)
            brk();
        const uint32_t chains = divu(batches + perChain - 1u, perChain);
        qw += mul(headers, batches) + chains * 9u;
    }
    else
    {
        const uint32_t desc = o + 0x20u;
        uint32_t data = mul(g.ld8(o + 0xB5u) + 1u, batches * 2u);
        uint32_t size = 0;
        for (uint32_t i = 0; i < 10; ++i)
        {
            const uint32_t f = g.ld32(desc + 8u * i);
            if ((f & 1u) == 0)
                continue;
            const uint32_t e = out + 0x18u * i;
            if ((f & 0x2000u) == 0) // not batched: all its data in one block
            {
                const uint32_t words = (vertices * g.ld32(o + 0x24u + 8u * i) + 3u) >> 2;
                g.st16(e + 0x14u, 0);
                g.st32(e + 0u, vertices);
                g.st32(e + 4u, vertices);
                qw += words;
                continue;
            }
            if (i >= 6)
                continue;
            // a batched attribute: its data address from its header (the second set's when instance +0x24 is set)
            const bool two = g.ld32(inst + 0x24u) != 0;
            static const uint32_t kHeader[6] = {0x10, 0x28, 0x40, 0x58, 0x70, 0x88};
            static const uint32_t kBase[6] = {0x08, 0x20, 0x38, 0x50, 0x68, 0x80};
            const uint32_t h = hword(out + kHeader[i] + (two ? 2u : 0u));
            const uint32_t base = g.ld32(out + kBase[i] + (two ? 4u : 0u));
            uint32_t full, last;
            switch (i)
            {
            case 0: full = (batch * 3u + 3u) >> 2; last = sra(lastBatch * 3u + 3u, 2); break;
            case 2: full = (batch + 1u) >> 1; last = sra(lastBatch + 1u, 1); break;
            case 4: full = (batch + 3u) >> 2; last = sra(lastBatch + 3u, 2); break;
            case 5: full = (batch * 3u + 15u) >> 4; last = sra(lastBatch * 3u + 15u, 4); break;
            default: full = batch; last = lastBatch; break; // 1, 3: a quadword per vertex
            }
            g.st16(e + 0x14u, static_cast<uint16_t>(size));
            data = mul(h, t7) + base + full + 1u;
            size += full - last;
        }
        if (g.ld32(inst + 0x24u) != 0)
        {
            const uint32_t pos = (batch * 3u + 3u) >> 2;
            g.st16(out + 0x104u, static_cast<uint16_t>(size));
            size += pos - sra(lastBatch * 3u + 3u, 2);
            const uint32_t extra = (batch * 3u + 15u) >> 4;
            g.st16(out + 0x11Cu, static_cast<uint16_t>(size));
            data = g.ld32(out + 0x114u) + mul(hword(out + 0x11Au), t7) + extra + 1u;
            size += extra - sra(lastBatch * 3u + 15u, 4);
        }
        data -= size;
        qw += data;
        uint32_t n24 = g.ld32(inst + 0x24u);
        for (uint32_t j = 0; j < n24 + 10u; ++j) // the unbatched attributes' data addresses, one after another
        {
            const uint32_t f = g.ld32(desc + 8u * j);
            if ((f & 1u) == 0 || (f & 0x2000u) != 0)
                continue;
            g.st32(out + 0x18u * j + (n24 == 0 ? 8u : 0xCu), data);
            const uint32_t sz = g.ld32(o + 0x24u + 8u * j);
            n24 = g.ld32(inst + 0x24u);
            data += (vertices * sz + 3u) >> 2;
        }
    }
    g.st32(batchOut, batch);
    g.st32(perChainOut, perChain);
    g.st32(batchesOut, batches);
    for (int i = 0; i < 6; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
    ret(ctx, (qw << 4) + 0x22Fu);
}
} // namespace fn_00263fc0

// ===== 0x264600 BuildInstanceDmaPacket (was 00264600_BuildInstanceDmaPacket.cpp) =====
// 0x264600 BuildInstanceDmaPacket(instance): writes an instance's DMA chain (a leaf; returns 1). The instance has
// its pipeline description D (+4; entries of 8 bytes at D+0x20, flags bit 0 = used, 0x2000 = sent by value, the top
// byte the VIF unpack command), a flags word (*(+0xC), bits 9 = per-vertex batch sizes from D+0xB9), the entry
// count beyond 10 (+0x24, nonzero picks the second address table) and the batch block B (**(+0x30) + 0x18: the
// packet +8, the vertex total +0xC, vertices per batch +0x18, the batch count +0x1C, batches per chain +0x20, the
// per-entry address tables +0x98 / +0x9C and unpack addresses +0xA6, 0x18 apart). For each batch (its vertex count
// t3, the last one gets the rest): every "per chain" batches a CNT tag (the first or with D+0xB4 clear also a VIF
// flush qword); each referenced entry a REF tag + unpack, each by-value entry (jump table 0x6AB960 by index:
// 0..5, 10, 11) an inline unpack header followed by its space and a zero qword; then the batch's MSCAL / MSCNT
// (0x15 / 0x17 << 24) word. Last the chain's closing tag and RET.
// 0xC0-byte frame: D +0, per chain +4, vertex total +8, its batch size +0xC, the unpack word +0x10, the next batch
// +0x18, the address table +0x20, fp +0x30, s7 +0x40, s6..s0 +0x50..+0xB0.
#include "ps2x_decomp.h"
namespace fn_00264600 {
PS2X_DECOMP(0x264600, BuildInstanceDmaPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint64_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(v)))); };
    const auto mult = [&](uint64_t a, uint64_t b) { // mult: lo / hi = the 64-bit product, returns lo
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sx(static_cast<uint64_t>(p));
        ctx->hi = sx(static_cast<uint64_t>(p) >> 32);
        return ctx->lo;
    };
    const auto sq = [&](uint32_t addr, uint64_t lo, uint64_t hi) {
        g.st64(addr, lo);
        g.st64(addr + 8u, hi);
    };
    const uint32_t inst = reg(ctx, 4); // s6
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const uint32_t sp = reg(ctx, 29) - 0xC0u;
    const int slotOf[9] = {0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const auto hiHalf = [&](int r) { uint64_t w[2]; std::memcpy(w, &ctx->r[r], 16); return w[1]; };
    // registers that survive to the return
    uint64_t a1 = reg64(ctx, 5), a1hi = hiHalf(5), a2 = reg64(ctx, 6), t0 = reg64(ctx, 8),
             t2 = reg64(ctx, 10), t3 = reg64(ctx, 11), t4 = reg64(ctx, 12), t5 = reg64(ctx, 13), t8 = reg64(ctx, 24),
             t9 = reg64(ctx, 25);
    const uint64_t closeTag = ((0x8800ull << 32) | 0x8800u) << 13;

    const uint32_t D = g.ld32(inst + 4u);
    g.st32(sp, D);
    const uint32_t unpackMode = g.ld8(D + 0xB6u); // s3
    const uint32_t B = g.ld32(g.ld32(inst + 0x30u)) + 0x18u; // t6
    const uint32_t vertexTotal = g.ld32(B + 0xCu);
    const uint32_t perChain = g.ld32(B + 0x20u);
    a1 = sx(perChain);
    g.st32(sp + 4u, perChain);
    uint32_t t1 = g.ld32(B + 8u); // the write position
    if (g.ld32(g.ld32(inst + 0xCu)) & 9u)
    {
        const uint32_t extra = g.ld8(D + 0xB9u), batches = g.ld32(B + 0x1Cu);
        // mtlo / madd: the accumulator keeps hi
        const uint64_t acc = (static_cast<uint64_t>(static_cast<uint32_t>(ctx->hi)) << 32) | vertexTotal;
        const int64_t r = static_cast<int64_t>(acc + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(extra)) * static_cast<int32_t>(batches - 1u)));
        ctx->lo = sx(static_cast<uint64_t>(r));
        ctx->hi = sx(static_cast<uint64_t>(r) >> 32);
        g.st32(sp + 0xCu, extra);
        g.st32(sp + 8u, static_cast<uint32_t>(ctx->lo));
    }
    else
    {
        a1 = g.ld8(D + 0x1F1u);
        g.st32(sp + 8u, vertexTotal);
        g.st32(sp + 0xCu, static_cast<uint32_t>(a1));
    }
    uint32_t tag = t1; // s4: where the current tag goes
    bool tagHalfWritten = false; // s1: the tag's low half written, the next by-value header reads it back
    uint32_t batch = 0; // s5
    const auto entryCount = [&]() { return static_cast<int32_t>(g.ld32(inst + 0x24u) + 0xAu); };
    if (static_cast<int32_t>(g.ld32(B + 0x1Cu)) > 0)
    {
        do
        {
            // this batch's vertices: the last batch gets the rest
            if (static_cast<int32_t>(batch) < static_cast<int32_t>(g.ld32(B + 0x1Cu) - 1u))
                t3 = sx(g.ld32(B + 0x18u));
            else
                t3 = sx(g.ld32(sp + 8u) - static_cast<uint32_t>(mult(g.ld32(B + 0x1Cu) - 1u, g.ld32(B + 0x18u))));
            const uint32_t per = g.ld32(sp + 4u);
            ctx->lo = sx(batch / per);
            ctx->hi = sx(batch % per);
            if (batch % per == 0) // a new chain: its CNT tag (and the flush before the first)
            {
                const uint64_t cnt = sx(sx(static_cast<uint64_t>(static_cast<int32_t>(t1 - tag) >> 4)) - 1u) | 0x10000000u;
                const uint64_t flush = batch != 0 ? 0 : closeTag;
                a1 = cnt;
                a1hi = flush;
                if (g.ld8(D + 0xB4u) == 0 || batch == 0)
                {
                    sq(tag, cnt, flush);
                    tag = t1;
                    t1 = tag + 0x10u;
                }
                else
                {
                    g.st64(tag, cnt);
                    tagHalfWritten = true;
                    tag = t1;
                }
            }
            g.st32(sp + 0x18u, batch + 1u);
            t5 = 0;
            // the referenced entries: a REF tag to their data, then a CNT tag
            if (entryCount() > 0)
            {
                const uint64_t unpackWord = unpackMode | 0x01000100u;
                g.st64(sp + 0x10u, unpackWord);
                g.st32(sp + 0x20u, B + 0x98u);
                t8 = t9 = sx(D + 0x20u);
                for (; static_cast<int32_t>(t5) < entryCount(); ++t5, t8 = sx(t8 + 8u), t9 = sx(t9 + 8u))
                {
                    const uint32_t e = static_cast<uint32_t>(t5), word = g.ld32(static_cast<uint32_t>(t8));
                    if ((word & 1u) == 0 || (word & 0x2000u) != 0)
                        continue;
                    switch (word >> 24) // components of the unpack
                    {
                    case 0x60: case 0x65: case 0x6E: t2 = 1; break;
                    case 0x64: case 0x6D: t2 = 2; break;
                    case 0x68: t2 = 3; break;
                    default: t2 = 4; break;
                    }
                    const uint32_t table = g.ld32(sp + 0x20u) + (g.ld32(inst + 0x24u) != 0 ? 4u : 0u);
                    t4 = sx(g.ld32(table + e * 0x18u));
                    const uint64_t words = mult(t3, t2); // a2
                    const uint32_t step = g.ld32(B + 0x18u) - g.ld32(sp + 0xCu); // a1
                    t0 = g.ld8(B + e * 0x18u + 0xA6u);
                    const uint64_t rowBytes = mult(batch, sx(static_cast<uint32_t>(t2) << 2)); // v0
                    const uint64_t rounded = sx(words + 3u); // a3
                    uint64_t pad = sx(sx((rounded & sx(0xFFFFFFFCu)) - words) - 1u); // v1
                    uint64_t qwc = sx(static_cast<uint64_t>(static_cast<int32_t>(rounded) >> 2));
                    const uint64_t offset = mult(rowBytes, sx(step)); // v0
                    pad = sx(pad + t2);
                    const int32_t padQ = static_cast<int32_t>(pad) / static_cast<int32_t>(t2);
                    ctx->lo = sx(static_cast<uint32_t>(padQ));
                    ctx->hi = sx(static_cast<uint32_t>(static_cast<int32_t>(pad) % static_cast<int32_t>(t2)));
                    const uint64_t vif = (((sx(g.ld32(static_cast<uint32_t>(t9))) & 0xFFFFFFFFFF004000ull) | 0x8000u) & 0xFFFFFFFFu) | t0;
                    a2 = sx(g.ld32(B + 8u) + (static_cast<uint32_t>(t4) << 4));
                    const uint64_t address = ((offset & 0xFFFFFFFFu) + a2) << 32;
                    qwc = (qwc | 0x30000000u) | address;
                    const uint64_t num = sx(sx(t3 + static_cast<uint64_t>(padQ)) << 16);
                    const uint64_t hi = ((num | vif) << 32) | g.ld64(sp + 0x10u);
                    sq(tag, qwc, hi);
                    a1 = 0x10000000u;
                    a1hi = 0;
                    sq(t1, 0x10000000u, 0);
                    tag = t1 + 0x10u;
                    t1 = tag + 0x10u;
                }
            }
            // the by-value entries: an unpack header in the tag's upper half, their space, a zero qword
            const int32_t count = entryCount();
            t5 = 0;
            for (; count > 0 && static_cast<int32_t>(t5) < entryCount(); ++t5)
            {
                const uint32_t e = static_cast<uint32_t>(t5), word = g.ld32(g.ld32(sp) + e * 8u + 0x20u);
                if ((word & 1u) == 0 || (word & 0x2000u) == 0 || e >= 0xCu)
                    continue;
                static const int kCase[12] = {0, 1, 2, 1, 4, 5, -1, -1, -1, -1, 10, 11}; // 0x6AB960 (1 and 3 alike)
                if (kCase[e] < 0)
                    continue;
                uint64_t lo;
                if (tagHalfWritten)
                {
                    lo = g.ld64(t1);
                    tagHalfWritten = false;
                }
                else
                    lo = 0xA000ull << 43;
                const uint32_t n = static_cast<uint32_t>(t3);
                const uint64_t mode = unpackMode | 0x01000100u;
                const auto header = [&](uint32_t cmd) {
                    a2 = sx(static_cast<uint32_t>(mult(t5, 0x18)) + B);
                    return (static_cast<uint64_t>((n << 16) | cmd | g.ld8(static_cast<uint32_t>(a2) + 0xA6u)) << 32) | mode;
                };
                uint32_t size;
                uint64_t hi;
                switch (kCase[e])
                {
                case 0: hi = header(0x68008000u); size = static_cast<uint32_t>((static_cast<int32_t>(n * 3u + 3u) >> 2) << 4); break;
                case 1:
                    a2 = sx(n << 4);
                    hi = (static_cast<uint64_t>((n << 16) | 0x6C008000u | g.ld8(static_cast<uint32_t>(mult(t5, 0x18)) + B + 0xA6u)) << 32) | mode;
                    size = n << 4;
                    break;
                case 2: hi = header(0x64008000u); size = static_cast<uint32_t>((static_cast<int32_t>(n * 2u + 3u) >> 2) << 4); break;
                case 4: hi = header(0x6E00C000u); size = static_cast<uint32_t>((static_cast<int32_t>(n + 3u) >> 2) << 4); break;
                case 5: hi = header(0x6A008000u); size = static_cast<uint32_t>((static_cast<int32_t>(n * 3u + 0xFu) >> 4) << 4); break;
                case 10:
                    hi = (static_cast<uint64_t>(static_cast<uint32_t>(mult(t3, unpackMode)) | (n << 16) | 0x68008000u) << 32) | 0x01000404u;
                    size = static_cast<uint32_t>((static_cast<int32_t>(n * 3u + 3u) >> 2) << 4);
                    break;
                default: // 11
                    hi = (static_cast<uint64_t>((static_cast<uint32_t>(mult(unpackMode, t3)) + n) | (n << 16) | 0x6A008000u) << 32) | 0x01000404u;
                    size = static_cast<uint32_t>((static_cast<int32_t>(n * 3u + 0xFu) >> 4) << 4);
                    break;
                }
                a1 = lo;
                a1hi = hi;
                sq(t1, lo, hi);
                t1 += size;
                sq(t1, 0, 0);
                t1 += 0x10u;
            }
            // the batch's microprogram call: MSCAL for the first, MSCNT after
            const uint64_t mscal = (batch == 0 ? 0xA800ull : 0xB800ull) << 45;
            const uint64_t end = (t3 | 0x04000000u) | mscal;
            a1 = end;
            a1hi = 0;
            sq(t1, end, 0);
            t1 += 0x10u;
            batch = g.ld32(sp + 0x18u);
        } while (static_cast<int32_t>(batch) < static_cast<int32_t>(g.ld32(B + 0x1Cu)));
    }
    // the chain's last tag (RET) and the closing words
    const uint64_t qwc = sx(sx(static_cast<uint64_t>(static_cast<int32_t>(t1 - tag) >> 4)) - 1u);
    g.st64(t1 - 8u, closeTag);
    const uint64_t ret = qwc | 0x60000000u;
    g.st64(tag, ret);
    if (g.ld8(g.ld32(sp) + 0xB4u) == 0)
        g.st64(tag + 8u, 0);
    // the registers as the game leaves them
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 2, 1);
    setReg64(ctx, 3, sx(g.ld32(sp)));
    setReg64(ctx, 4, closeTag);
    const uint64_t a1Full[2] = {a1, a1hi}, zero[2] = {0, 0};
    std::memcpy(&ctx->r[5], a1Full, 16);
    setReg64(ctx, 6, a2);
    setReg64(ctx, 7, ret);
    setReg64(ctx, 8, t0);
    setReg64(ctx, 9, sx(t1));
    setReg64(ctx, 10, t2);
    setReg64(ctx, 11, t3);
    setReg64(ctx, 12, t4);
    setReg64(ctx, 13, t5);
    setReg64(ctx, 14, sx(B));
    std::memcpy(&ctx->r[15], zero, 16); // t7 = pcpyld of zeroes
    setReg64(ctx, 24, t8);
    setReg64(ctx, 25, t9);
    retVoid(ctx);
}
} // namespace fn_00264600

// ===== 0x264DD8 DestroyResourceArray (was 00264dd8_DestroyResourceArray.cpp) =====
// 0x264DD8 DestroyResourceArray(array): the array is {count +0, entries from +4}. From the last entry to the first,
// each non-NULL entry that is idle (+0 and +4 both 0) is finished with 0x263888 and freed with 0x24CD58
// ResourceEntryFree; a busy one only has +0x10 cleared. Then the array is freed (memoryFuncs rwfree); returns what
// that returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00264dd8 {
PS2X_DECOMP(0x264DD8, DestroyResourceArray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t array = reg64(ctx, 4);
    const uint32_t a = static_cast<uint32_t>(array);
    const uint32_t count = g.ld32(a);
    setReg(ctx, 2, count);
    for (uint32_t i = count; i != 0; --i)
    {
        setReg(ctx, 2, i - 1u);
        const uint32_t entry = g.ld32(a + 4u * i);
        if (entry == 0)
            continue;
        if (g.ld32(entry) != 0 || g.ld32(entry + 4u) != 0)
        {
            g.st32(entry + 0x10u, 0);
            setReg(ctx, 2, i - 1u);
            continue;
        }
        call(rdram, ctx, runtime, 0x263888u, {entry});
        call(rdram, ctx, runtime, 0x24CD58u, {entry});
        setReg(ctx, 2, i - 1u);
    }
    setReg(ctx, 2, rw_engine::kGlobals);
    setReg64(ctx, 4, array);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00264dd8

// ===== 0x264E90 NewPointerArray (was 00264e90_NewPointerArray.cpp) =====
// 0x264E90 NewPointerArray(holder, n): replaces the array at *holder: an old one is destroyed (0x264DD8(old)) and
// *holder cleared; a new one {n, n zeroed words} comes from the engine's malloc (0x730FC8+0x108)(n*4+4, 0x3050D) and is
// stored at *holder (0 when that fails). Returns holder. 0x30-byte frame: ra at +0, s1 at +0x10, s0 at +0x20.
#include "ps2x_decomp.h"
namespace fn_00264e90 {
PS2X_DECOMP(0x264E90, NewPointerArray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t holder64 = reg64(ctx, 4), n64 = reg64(ctx, 5);
    const uint32_t holder = static_cast<uint32_t>(holder64), n = static_cast<uint32_t>(n64);
    Frame f(ctx, 0x30);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], sizeof s);
    g.st64(f.at(0x20), s[0]);
    g.st64(f.at(0x28), s[1]);
    g.st64(f.at(0x10), s[2]);
    g.st64(f.at(0x18), s[3]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    setReg64(ctx, 16, holder64);
    setReg64(ctx, 17, n64);
    const uint32_t old = g.ld32(holder);
    setReg(ctx, 4, old);
    if (old != 0)
        call(rdram, ctx, runtime, 0x264DD8u);
    g.st32(holder, 0);
    const uint32_t alloc = g.ld32(0x7310D0u);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, alloc);
    call(rdram, ctx, runtime, alloc, {(n << 2) + 4u, 0x3050Du});
    const uint32_t array = reg(ctx, 2);
    g.st32(holder, array);
    if (array != 0)
    {
        g.st32(array, n);
        call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(holder) + 4u, 0u, n << 2});
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, ra);
    setReg64(ctx, 2, holder64);
    retVoid(ctx);
}
} // namespace fn_00264e90

// ===== 0x264F10 AddPipelineRef (was 00264f10_AddPipelineRef.cpp) =====
// 0x264F10 AddPipelineRef(x): the first user (count at 0x5C1420 = 0x5C1418 + 8 still 0) sets up the entry array at
// 0x5C1424 (0x267990); then counts it up; returns x.
#include "ps2x_decomp.h"
namespace fn_00264f10 {
PS2X_DECOMP(0x264F10, AddPipelineRef, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kBase = 0x5C1418u;
    const uint32_t x = arg(ctx, 0);
    const uint32_t before = g.ld32(kBase + 8u);
    setReg(ctx, 3, 0x5C0000u);
    setReg(ctx, 2, before);
    if (before == 0)
        call(rdram, ctx, runtime, 0x267990u, {kBase + 0xCu});
    const uint32_t count = g.ld32(kBase + 8u) + 1u;
    setReg(ctx, 3, count);
    g.st32(kBase + 8u, count);
    return ret(ctx, x);
}
} // namespace fn_00264f10

// ===== 0x264F60 ReleasePipelineRefs (was 00264f60_ReleasePipelineRefs.cpp) =====
// 0x264F60 ReleasePipelineRefs(x): counts down the user count at 0x5C1420 (0x5C1418 + 8); at 0 frees the entry array
// at 0x5C1424 (0x2677B0); returns x.
#include "ps2x_decomp.h"
namespace fn_00264f60 {
PS2X_DECOMP(0x264F60, ReleasePipelineRefs, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kBase = 0x5C1418u;
    const uint32_t x = arg(ctx, 0);
    const uint32_t count = g.ld32(kBase + 8u) - 1u;
    g.st32(kBase + 8u, count);
    setReg(ctx, 3, kBase);
    setReg(ctx, 2, count);
    if (count == 0)
        call(rdram, ctx, runtime, 0x2677B0u, {kBase + 0xCu});
    return ret(ctx, x);
}
} // namespace fn_00264f60

// ===== 0x264FA8 SetPipelineFromId08 (was 00264fa8_SetPipelineFromId08.cpp) =====
// 0x264FA8 SetPipelineFromId08(object, offset, size, id) (RenderWare plugin constructor): stores the pipeline for id
// (0x265168) at object+0x8 and returns 1.
#include "ps2x_decomp.h"
namespace fn_00264fa8 {
PS2X_DECOMP(0x264FA8, SetPipelineFromId08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    setReg64(ctx, 4, reg64(ctx, 7));
    call(rdram, ctx, runtime, 0x265168u);
    g.st32(object + 0x8u, reg(ctx, 2));
    return ret(ctx, 1);
}
} // namespace fn_00264fa8

// ===== 0x264FD8 SetPipelineFromId6C (was 00264fd8_SetPipelineFromId6C.cpp) =====
// 0x264FD8 SetPipelineFromId6C(object, offset, size, id) (RenderWare plugin constructor): stores the pipeline for id
// (0x265168) at object+0x6C and returns 1.
#include "ps2x_decomp.h"
namespace fn_00264fd8 {
PS2X_DECOMP(0x264FD8, SetPipelineFromId6C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    setReg64(ctx, 4, reg64(ctx, 7));
    call(rdram, ctx, runtime, 0x265168u);
    g.st32(object + 0x6Cu, reg(ctx, 2));
    return ret(ctx, 1);
}
} // namespace fn_00264fd8

// ===== 0x265008 SetPipelineFromId7C (was 00265008_SetPipelineFromId7C.cpp) =====
// 0x265008 SetPipelineFromId7C(object, offset, size, id) (RenderWare plugin constructor): stores the pipeline for id
// (0x265168) at object+0x7C and returns 1.
#include "ps2x_decomp.h"
namespace fn_00265008 {
PS2X_DECOMP(0x265008, SetPipelineFromId7C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    setReg64(ctx, 4, reg64(ctx, 7));
    call(rdram, ctx, runtime, 0x265168u);
    g.st32(object + 0x7Cu, reg(ctx, 2));
    return ret(ctx, 1);
}
} // namespace fn_00265008

// ===== 0x265038 SkinPluginAttach265038 (was 00265038_SkinPluginAttach265038.cpp) =====
// 0x265038 SkinPluginAttach(x): 0x267748(0x5C1424, x), keeps x at 0x5C1434, then registers plugin 0x131 with
// the engine (0x225798(0, 0x131, 0x264F10, 0x264F60) -> offset at 0x5C1418) and with three object types
// (0x257E00, 0x255E78, 0x25B7A8, each (0, 0x131, 0, 0, 0)) plus their stream callbacks 0x257E88(0x131, 0x264FA8),
// 0x255F68(0x131, 0x264FD8) and 0x25B850(0x131, 0x265008). Returns 1.
#include "ps2x_decomp.h"
namespace fn_00265038 {
PS2X_DECOMP(0x265038, SkinPluginAttach265038, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x267748u, {0x5C1424u, x});
    g.st32(0x5C1434u, x);
    g.st32(0x5C1418u, call(rdram, ctx, runtime, 0x225798u, {0, 0x131, 0x264F10u, 0x264F60u}));
    call(rdram, ctx, runtime, 0x257E00u, {0, 0x131, 0, 0, 0});
    call(rdram, ctx, runtime, 0x255E78u, {0, 0x131, 0, 0, 0});
    call(rdram, ctx, runtime, 0x25B7A8u, {0, 0x131, 0, 0, 0});
    call(rdram, ctx, runtime, 0x257E88u, {0x131, 0x264FA8u});
    call(rdram, ctx, runtime, 0x255F68u, {0x131, 0x264FD8u});
    call(rdram, ctx, runtime, 0x25B850u, {0x131, 0x265008u});
    return ret(ctx, 1);
}
} // namespace fn_00265038

// ===== 0x265118 AddToGlobalList5C1424 (was 00265118_AddToGlobalList5C1424.cpp) =====
// 0x265118 AddToGlobalList5C1424(obj): the list at 0x5C1424 is set up on first use (0x267748(list, its word at
// +0x10) when its first word is 0, using what that returns as the list), then 0x267848(list, obj). Returns obj.
#include "ps2x_decomp.h"
namespace fn_00265118 {
PS2X_DECOMP(0x265118, AddToGlobalList5C1424, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t globalList = 0x5C1424u;
    uint64_t list = globalList;
    if (g.ld32(globalList) == 0)
    {
        call(rdram, ctx, runtime, 0x267748u, {globalList, g.ld32(globalList + 0x10u)});
        list = reg64(ctx, 2);
    }
    setReg64(ctx, 4, list);
    setReg64(ctx, 5, obj);
    call(rdram, ctx, runtime, 0x267848u);
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00265118

// ===== 0x265168 Find5C1424Field10 (was 00265168_Find5C1424Field10.cpp) =====
// 0x265168 Find5C1424Field10(key): the +0x10 word of 0x267A30 FindEntry14ByKey8(0x5C1424, key), or 0 when not found.
#include "ps2x_decomp.h"
namespace fn_00265168 {
PS2X_DECOMP(0x265168, Find5C1424Field10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t e = call(rdram, ctx, runtime, 0x267A30u, {0x5C1424u, arg(ctx, 0)});
    ret(ctx, e != 0 ? g.ld32(e + 0x10) : 0);
}
} // namespace fn_00265168
