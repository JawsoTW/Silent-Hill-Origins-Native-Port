// Hand-written game functions 0x2260F0 to 0x2295B0 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x2260F0 Call225EF0WithParent
//   0x226140 GetLow2BitsOfA0Byte3
//   0x226150 FrameInit226150
//   0x226248 NewImageObject
//   0x2262B0 FrameDeInitKeepChildren
//   0x226348 RwFrameDestroy
//   0x226398 FrameDeInit
//   0x2263F0 FrameDestroyOne
//   0x226438 FrameDestroyRecurse
//   0x226498 RwFrameDestroyHierarchy
//   0x2264B8 LinkIntoList731084
//   0x226528 RwFrameGetLTM
//   0x226568 GetFieldA0_226568
//   0x226570 RwFrameAddChild
//   0x2265D0 RwFrameAddChild
//   0x226668 FrameRemoveChild226668
//   0x2266F0 RwFrameForAllChildren
//   0x226760 Destroy24BCD0And2264B8
//   0x2267A0 RwFrameTransform
//   0x2267D8 RwFrameRotate
//   0x226810 RwFrameSetIdentity
//   0x226890 RwFrameRegisterPlugin
//   0x2268D8 GetModuleEntry2268D8
//   0x226910 ImageModuleOpen226910
//   0x226AE0 ImageModuleClose226AE0
//   0x226C40 ReserveScratchBuffer226C40
//   0x226D30 RemapPixels
//   0x226DB0 RwImageCreate
//   0x226E58 RwImageDestroy
//   0x226EC8 ImageAllocatePixels226EC8
//   0x226FD8 FreeBuffer14
//   0x227030 ImageMakeMask227030
//   0x227140 ImageSetAlphaFrom227140
//   0x2273A0 StoreModuleString2273A0
//   0x227490 GetSlotField4At6B3E90
//   0x2274B0 ForEachSearchPath2274B0
//   0x227668 CreateWithCallback
//   0x2276C0 FindImageFormatForPath2276C0
//   0x2277E8 FindNamedEntry2277E8
//   0x2278C8 FindFirstObjectOfType14
//   0x2278F8 RegisterNamedEntry2278F8
//   0x227AA0 RwImageReadMaskedImage
//   0x227B58 ImageCopy227B58
//   0x227C30 ConvertImagePixels227C30
//   0x227DF8 CopyImageKeepFlag
//   0x227E98 ImageGammaCorrect227E98
//   0x227FD8 ImageGammaTables227FD8
//   0x228130 RwImageSetFromRaster
//   0x228198 RwRasterSetFromImage
//   0x228200 GetVideoModeInfo
//   0x2282C0 RwRasterUnlock
//   0x228300 RwRasterRenderFast
//   0x228340 RwRasterUnlockPalette
//   0x228388 RwRasterDestroy
//   0x228400 RwRasterPushContext
//   0x228478 RwRasterRegisterPlugin
//   0x2284C0 RwRasterLockPalette
//   0x2284F8 RwRasterPopContext
//   0x228568 RwRasterGetNumLevels
//   0x2285B8 RwRasterShowRaster
//   0x228620 RwRasterSubRaster
//   0x2286C0 RasterCreate2286C0
//   0x2287C8 QueryDeviceWord
//   0x228808 ReleaseEngineSlot228808
//   0x228888 OpenRasterPlugin228888
//   0x228978 AverageRampColor
//   0x228CD0 AverageRampArea228CD0
//   0x228F60 ResampleImage228F60
//   0x229160 ImageCreateResample229160
//   0x229278 FrameUpdateTree229278
//   0x229340 FrameSyncObjectsHierarchy
//   0x2293C8 FrameSyncDirty2293C8
//   0x2294C0 RwFrameSyncDirty
//   0x229528 FrameSyncHierarchyLTM
//   0x2295B0 SyncFrameIfDirty

// ===== 0x2260F0 Call225EF0WithParent (was 002260f0_Call225EF0WithParent.cpp) =====
// 0x2260F0 Call225EF0WithParent(obj): 0x225EF0(obj, the +0xA0 of obj's parent (+4)), or 0x225EF0(obj, obj) when it
// has no parent; returns obj.
#include "ps2x_decomp.h"
namespace fn_002260f0 {
PS2X_DECOMP(0x2260F0, Call225EF0WithParent, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t parent = g.ld32(obj + 4u);
    setReg(ctx, 2, parent);
    call(rdram, ctx, runtime, 0x225EF0u, {obj, parent != 0 ? g.ld32(parent + 0xA0u) : obj});
    return ret(ctx, obj);
}
} // namespace fn_002260f0

// ===== 0x226140 GetLow2BitsOfA0Byte3 (was 00226140_GetLow2BitsOfA0Byte3.cpp) =====
// 0x226140 GetLow2BitsOfA0Byte3(obj): the low 2 bits of byte +3 of what obj+0xA0 points to.
#include "ps2x_decomp.h"
namespace fn_00226140 {
PS2X_DECOMP(0x226140, GetLow2BitsOfA0Byte3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld8(g.ld32(obj + 0xA0) + 3) & 3);
}
} // namespace fn_00226140

// ===== 0x226150 FrameInit226150 (was 00226150_FrameInit226150.cpp) =====
// 0x226150 FrameInit(frame): clears the object header, makes the child list (+0x90) empty, sets the modelling
// (+0x10) and LTM (+0x50) matrices to identity (flags 3 | 0x20003), clears +0x98/+0x9C, points +0xA0 at the
// frame itself and announces it (0x24E560(0x5C0400, frame)). Returns what that returned.
#include "ps2x_decomp.h"
namespace fn_00226150 {
PS2X_DECOMP(0x226150, FrameInit226150, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t frame = arg(ctx, 0);
    g.st8(frame, 0);
    g.st8(frame + 1u, 0);
    g.st8(frame + 2u, 0);
    g.st8(frame + 3u, 0);
    g.st32(frame + 4u, 0);
    g.st32(frame + 0x94u, frame + 0x90u);
    g.st32(frame + 0x90u, frame + 0x90u);
    ctx->f[0] = 0.0f;
    ctx->f[1] = 1.0f;
    for (const uint32_t m : {0x10u, 0x50u}) {
        const uint32_t base = frame + m;
        g.st32(base + 0xCu, 3);
        g.stf(base + 0x28u, 1.0f);
        g.stf(base + 0x14u, 1.0f);
        g.stf(base, 1.0f);
        for (const uint32_t zero : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x34u, 0x38u, 0x30u})
            g.stf(base + zero, 0.0f);
        g.st32(base + 0xCu, g.ld32(base + 0xCu) | 0x20003u);
    }
    g.st32(frame + 0x98u, 0);
    g.st32(frame + 0x9Cu, 0);
    g.st32(frame + 0xA0u, frame);
    call(rdram, ctx, runtime, 0x24E560u, {0x5C0400u, frame});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00226150

// ===== 0x226248 NewImageObject (was 00226248_NewImageObject.cpp) =====
// 0x226248 NewImageObject(): allocates from the free list at the engine-globals offset in 0x6B3E88 (the RwFreeList
// alloc hook at 0x7310E0, hint 0x3000E) and initialises the new object with 0x226150. Returns it, or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00226248 {
PS2X_DECOMP(0x226248, NewImageObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint32_t list = g.ld32(g.ld32(0x6B3E88u) + rw_engine::kGlobals);
    setReg(ctx, 3, g.ld32(0x6B3E88u) + rw_engine::kGlobals);
    const uint32_t obj = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {list, 0x3000E});
    const uint64_t objv = reg64(ctx, 2);
    if (objv == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x226150u, {obj});
    setReg64(ctx, 2, objv);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00226248

// ===== 0x2262B0 FrameDeInitKeepChildren (was 002262b0_FrameDeInitKeepChildren.cpp) =====
// 0x2262B0 FrameDeInitKeepChildren(frame) (RenderWare, the part of frame destruction before the memory goes):
// tears down the frame's plugin data (0x24E5F8 RwPluginRegistryDeInitObject on the frame registry 0x5C0400),
// takes it off its parent (0x226668 RwFrameRemoveChild) if it has one (+4), takes it off the dirty-frame list if
// it is on it (flags +3 & 3; link next +8, prev +0xC), and orphans each child (+0x98, siblings +0x9C: parent = NULL).
// v0 is left as the game leaves it (0 if it was not dirty, else the dirty link's prev word).
#include "ps2x_decomp.h"
namespace fn_002262b0 {
PS2X_DECOMP(0x2262B0, FrameDeInitKeepChildren, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kFrameRegistry = 0x5C0400u;
    const uint64_t frame = reg64(ctx, 4);
    const uint32_t f = static_cast<uint32_t>(frame);
    setReg64(ctx, 5, frame);
    call(rdram, ctx, runtime, 0x24E5F8u, {kFrameRegistry});
    if (g.ld32(f + 4u) != 0)
    {
        setReg64(ctx, 4, frame);
        call(rdram, ctx, runtime, 0x226668u);
    }
    setReg(ctx, 2, g.ld8(f + 3u) & 3u);
    if (reg64(ctx, 2) != 0)
    {
        g.st32(g.ld32(f + 0xCu), g.ld32(f + 8u));
        setReg(ctx, 2, g.ld32(f + 0xCu));
        g.st32(g.ld32(f + 8u) + 4u, g.ld32(f + 0xCu));
    }
    for (uint32_t child = g.ld32(f + 0x98u); child != 0; child = g.ld32(child + 0x9Cu))
        g.st32(child + 4u, 0);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002262b0

// ===== 0x226348 RwFrameDestroy (was 00226348_RwFrameDestroy.cpp) =====
// 0x226348 RwFrameDestroy(frame) (RenderWare): takes the frame out of everything (0x2262B0), then gives it back to
// the frame free list (RwEngineInstance + the offset at 0x6B3E88: the frame module's globals, its free list first)
// with memoryFuncs' free-list free (freeList, frame). Returns TRUE (1).
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00226348 {
PS2X_DECOMP(0x226348, RwFrameDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t frame = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x2262B0u);
    const uint32_t moduleGlobals = g.ld32(0x6B3E88u) + rw_engine::kGlobals;
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg64(ctx, 5, frame);
    setReg(ctx, 6, moduleGlobals);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 4, g.ld32(moduleGlobals));
    setReg(ctx, 2, freeListFree);
    call(rdram, ctx, runtime, freeListFree);
    ret(ctx, 1);
}
} // namespace fn_00226348

// ===== 0x226398 FrameDeInit (was 00226398_FrameDeInit.cpp) =====
// 0x226398 FrameDeInit(frame) (RenderWare): runs the frame plugins' destructors (0x24E5F8 with the frame plugin
// registry 0x5C0400), then, if the frame is on the dirty list (privateFlags +3, bits 0-1), takes it off (links at +8
// next / +0xC prev). v0 is the next link in that case, else what the callee returned.
#include "ps2x_decomp.h"
namespace fn_00226398 {
PS2X_DECOMP(0x226398, FrameDeInit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t frame = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x24E5F8u, {0x5C0400u, frame});
    const uint32_t dirty = g.ld8(frame + 3u) & 3u;
    setReg(ctx, 3, dirty);
    if (dirty == 0)
        return retVoid(ctx);
    const uint32_t next = g.ld32(frame + 8u), prev = g.ld32(frame + 0xCu);
    g.st32(prev, next); // prev->next = next
    // next->prev = prev, both links read again after that store, as the game does
    const uint32_t prevAgain = g.ld32(frame + 0xCu), nextAgain = g.ld32(frame + 8u);
    g.st32(nextAgain + 4u, prevAgain);
    setReg(ctx, 3, prev);
    ret(ctx, nextAgain);
}
} // namespace fn_00226398

// ===== 0x2263F0 FrameDestroyOne (was 002263f0_FrameDestroyOne.cpp) =====
// 0x2263F0 FrameDestroyOne(frame) (RenderWare frame module, static): one frame of RwFrameDestroyHierarchy: 0x226398
// (plugin data and dirty-list link go), then back to the frame free list as in 0x226348 RwFrameDestroy. Returns what
// the free-list free returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002263f0 {
PS2X_DECOMP(0x2263F0, FrameDestroyOne, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t frame = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x226398u);
    const uint32_t moduleGlobals = g.ld32(0x6B3E88u) + rw_engine::kGlobals;
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg64(ctx, 5, frame);
    setReg(ctx, 6, moduleGlobals);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 4, g.ld32(moduleGlobals));
    setReg(ctx, 2, freeListFree);
    call(rdram, ctx, runtime, freeListFree);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002263f0

// ===== 0x226438 FrameDestroyRecurse (was 00226438_FrameDestroyRecurse.cpp) =====
// 0x226438 FrameDestroyRecurse(frame) (RenderWare, under RwFrameDestroyHierarchy): if frame is set, destroys all its
// children's hierarchies first (child +0x98, next sibling +0x9C, read before each child goes), then the frame itself
// (0x2263F0). The game calls itself for each child; so does this, each level with its own stack frame.
#include "ps2x_decomp.h"
namespace fn_00226438 {
namespace
{
void destroyRecurse(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t frame)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    if (frame == 0)
        return;
    uint32_t child = g.ld32(frame + 0x98u);
    while (child != 0)
    {
        const uint32_t next = g.ld32(child + 0x9Cu);
        setReg(ctx, 4, child);
        destroyRecurse(rdram, ctx, runtime, child);
        child = next;
    }
    call(rdram, ctx, runtime, 0x2263F0u, {frame});
}
}

PS2X_DECOMP(0x226438, FrameDestroyRecurse, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    destroyRecurse(rdram, ctx, runtime, arg(ctx, 0));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00226438

// ===== 0x226498 RwFrameDestroyHierarchy (was 00226498_RwFrameDestroyHierarchy.cpp) =====
// 0x226498 RwFrameDestroyHierarchy(frame) (RenderWare): 0x226438 destroys the frame and all frames below it
// (children first). Returns TRUE (1).
#include "ps2x_decomp.h"
namespace fn_00226498 {
PS2X_DECOMP(0x226498, RwFrameDestroyHierarchy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x226438u);
    ret(ctx, 1);
}
} // namespace fn_00226498

// ===== 0x2264B8 LinkIntoList731084 (was 002264b8_LinkIntoList731084.cpp) =====
// 0x2264B8 LinkIntoList731084(obj): obj's node (the pointer at +0xA0) goes at the front of the list whose head is
// at 0x731084, unless its byte 3 already has bits 0-1 set; then bits 0-1 of the node's byte 3 and bits 2-3 of obj's
// byte 3 are set. Links are { next, prev } at node + 8; prev of the first is the head's address. Returns obj.
// (Name is a guess. As in the game, an empty list writes the new link to address 4.)
#include "ps2x_decomp.h"
namespace fn_002264b8 {
PS2X_DECOMP(0x2264B8, LinkIntoList731084, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t head = 0x731084u;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t node = g.ld32(obj + 0xA0);
    const uint8_t nodeFlags = g.ld8(node + 3);
    if ((nodeFlags & 3u) == 0)
    {
        // (0306: obj->+0xA0 is read again before each use, as the original does: a link may overlap it)
        const uint32_t first = g.ld32(head);
        g.st32(node + 8, first);                         // link.next
        g.st32(g.ld32(obj + 0xA0) + 0xC, head);          // link.prev
        const uint32_t link = g.ld32(obj + 0xA0) + 8;
        g.st32(g.ld32(head) + 4, link);                  // first's prev
        g.st32(head, g.ld32(obj + 0xA0) + 8);
    }
    g.st8(g.ld32(obj + 0xA0) + 3, static_cast<uint8_t>(nodeFlags | 3u));
    g.st8(obj + 3, static_cast<uint8_t>(g.ld8(obj + 3) | 0xCu));
    ret(ctx, obj);
}
} // namespace fn_002264b8

// ===== 0x226528 RwFrameGetLTM (was 00226528_RwFrameGetLTM.cpp) =====
// 0x226528 RwFrameGetLTM(frame) (RenderWare): if the root of the frame's hierarchy (frame->root, +0xA0) has its
// "LTM out of date" private flag (bit 0 of the byte at +3), brings the hierarchy up to date first (0x2295B0
// _rwFrameSyncHierarchyLTM(root)). Returns &frame->ltm (+0x50).
#include "ps2x_decomp.h"
namespace fn_00226528 {
PS2X_DECOMP(0x226528, RwFrameGetLTM, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const uint32_t frame = arg(ctx, 0);
    const uint32_t root = g.ld32(frame + 0xA0);
    if (g.ld8(root + 3) & 1)
        call(rdram, ctx, runtime, 0x2295B0u, {root});
    ret(ctx, frame + 0x50);
}
} // namespace fn_00226528

// ===== 0x226568 GetFieldA0_226568 (was 00226568_GetFieldA0_226568.cpp) =====
// 0x226568 GetFieldA0_226568(obj): the word at +0xA0 of the object.
#include "ps2x_decomp.h"
namespace fn_00226568 {
PS2X_DECOMP(0x226568, GetFieldA0_226568, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0xA0));
}
} // namespace fn_00226568

// ===== 0x226570 RwFrameAddChild (was 00226570_RwFrameAddChild.cpp) =====
// 0x226570 RwFrameAddChild(parent, child) (RenderWare): takes child off its old parent first (0x226668
// RwFrameRemoveChild, when child->parent (+4) is set), puts it at the front of parent's children (child->next +0x9C =
// parent->child +0x98; parent->child = child), child->parent = parent, and gives child's tree parent's root
// (0x225EF0 _rwSetHierarchyRoot(child, parent->root +0xA0)). Returns parent (whole register).
#include "ps2x_decomp.h"
namespace fn_00226570 {
PS2X_DECOMP(0x226570, RwFrameAddChild, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const uint64_t parent64 = reg64(ctx, 4);
    const uint32_t parent = static_cast<uint32_t>(parent64), child = arg(ctx, 1);
    if (g.ld32(child + 4) != 0)
        call(rdram, ctx, runtime, 0x226668u, {child});
    g.st32(child + 0x9C, g.ld32(parent + 0x98));
    g.st32(parent + 0x98, child);
    g.st32(child + 4, parent);
    call(rdram, ctx, runtime, 0x225EF0u, {child, g.ld32(parent + 0xA0)});
    setReg64(ctx, 2, parent64);
    retVoid(ctx);
}
} // namespace fn_00226570

// ===== 0x2265D0 RwFrameAddChild (was 002265d0_RwFrameAddChild.cpp) =====
// 0x2265D0 RwFrameAddChild(parent, child) (RenderWare): takes the child off its old parent first (0x226668
// RwFrameRemoveChild) if it has one (+4), puts it at the front of the parent's children (+0x98, siblings +0x9C),
// sets its parent, gives its subtree the parent's root (0x225EF0 with the parent's root +0xA0); if the child was
// on the dirty-frame list (flags +3 & 3; link next +8, prev +0xC) takes it off and clears those flags; then marks
// it for update (0x2264B8 RwFrameUpdateObjects). Returns parent.
#include "ps2x_decomp.h"
namespace fn_002265d0 {
PS2X_DECOMP(0x2265D0, RwFrameAddChild, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t parent = reg64(ctx, 4), child = reg64(ctx, 5);
    const uint32_t p = static_cast<uint32_t>(parent), c = static_cast<uint32_t>(child);
    if (g.ld32(c + 4u) != 0)
    {
        setReg64(ctx, 4, child);
        call(rdram, ctx, runtime, 0x226668u);
    }
    g.st32(c + 0x9Cu, g.ld32(p + 0x98u));
    g.st32(p + 0x98u, c);
    g.st32(c + 4u, p);
    setReg64(ctx, 4, child);
    call(rdram, ctx, runtime, 0x225EF0u, {c, g.ld32(p + 0xA0u)});
    if (g.ld8(c + 3u) & 3u)
    {
        g.st32(g.ld32(c + 0xCu), g.ld32(c + 8u));
        g.st32(g.ld32(c + 8u) + 4u, g.ld32(c + 0xCu));
        g.st8(c + 3u, g.ld8(c + 3u) & 0xFCu);
    }
    setReg64(ctx, 4, child);
    call(rdram, ctx, runtime, 0x2264B8u);
    setReg64(ctx, 2, parent);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002265d0

// ===== 0x226668 FrameRemoveChild226668 (was 00226668_FrameRemoveChild226668.cpp) =====
// 0x226668 FrameRemoveChild226668(frame) (RenderWare RwFrameRemoveChild): unlinks frame from its parent's (+4) child
// list (first child +0x98, next sibling +0x9C), clears its parent and next links, makes it the root of its own
// hierarchy (0x225EF0(frame, frame)) and marks it dirty (0x2264B8). Returns frame.
#include "ps2x_decomp.h"
namespace fn_00226668 {
PS2X_DECOMP(0x226668, FrameRemoveChild226668, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t frame64 = reg64(ctx, 4);
    const uint32_t frame = static_cast<uint32_t>(frame64);
    const uint32_t parent = g.ld32(frame + 4u);
    const uint32_t first = g.ld32(parent + 0x98u);
    if (first == frame)
        g.st32(parent + 0x98u, g.ld32(frame + 0x9Cu));
    else
    {
        uint32_t prev = first;
        while (g.ld32(prev + 0x9Cu) != frame)
            prev = g.ld32(prev + 0x9Cu);
        g.st32(prev + 0x9Cu, g.ld32(frame + 0x9Cu));
    }
    g.st32(frame + 4u, 0);
    g.st32(frame + 0x9Cu, 0);
    call(rdram, ctx, runtime, 0x225EF0u, {frame, frame});
    call(rdram, ctx, runtime, 0x2264B8u, {frame});
    setReg64(ctx, 2, frame64);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00226668

// ===== 0x2266F0 RwFrameForAllChildren (was 002266f0_RwFrameForAllChildren.cpp) =====
// 0x2266F0 RwFrameForAllChildren(frame, callBack, data) (RenderWare): calls callBack(child, data) for each child of
// frame (child +0x98, next sibling +0x9C, read before each call), stopping when it returns NULL. Returns frame.
#include "ps2x_decomp.h"
namespace fn_002266f0 {
PS2X_DECOMP(0x2266F0, RwFrameForAllChildren, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t frame = reg64(ctx, 4), callBack = reg64(ctx, 5), data = reg64(ctx, 6);
    uint32_t child = g.ld32(static_cast<uint32_t>(frame) + 0x98u);
    setReg(ctx, 2, child);
    while (child != 0)
    {
        const uint32_t next = g.ld32(child + 0x9Cu);
        setReg(ctx, 4, child);
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
        if (reg64(ctx, 2) == 0)
            break;
        child = next;
        setReg(ctx, 2, next);
    }
    setReg64(ctx, 2, frame);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002266f0

// ===== 0x226760 Destroy24BCD0And2264B8 (was 00226760_Destroy24BCD0And2264B8.cpp) =====
// 0x226760 Destroy24BCD0And2264B8(obj): 0x24BCD0(obj + 0x10), then 0x2264B8(obj); returns obj.
#include "ps2x_decomp.h"
namespace fn_00226760 {
PS2X_DECOMP(0x226760, Destroy24BCD0And2264B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x24BCD0u, {obj + 0x10u});
    call(rdram, ctx, runtime, 0x2264B8u, {obj});
    return ret(ctx, obj);
}
} // namespace fn_00226760

// ===== 0x2267A0 RwFrameTransform (was 002267a0_RwFrameTransform.cpp) =====
// 0x2267A0 RwFrameTransform(frame, matrix, combine) (RenderWare): 0x24BE90 RwMatrixTransform(&frame->modelling,
// matrix, combine), then 0x2264B8 RwFrameUpdateObjects(frame). Returns frame (whole register).
#include "ps2x_decomp.h"
namespace fn_002267a0 {
PS2X_DECOMP(0x2267A0, RwFrameTransform, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const uint64_t frame = reg64(ctx, 4);
    Frame stackFrame(ctx, 0x20); // the game's frame: the matrix code copies a stack temporary whole, unset words too
    call(rdram, ctx, runtime, 0x24BE90u, {static_cast<uint32_t>(frame) + 0x10}); // matrix, combine passed through
    setReg64(ctx, 4, frame);
    call(rdram, ctx, runtime, 0x2264B8u);
    setReg64(ctx, 2, frame);
    retVoid(ctx);
}
} // namespace fn_002267a0

// ===== 0x2267D8 RwFrameRotate (was 002267d8_RwFrameRotate.cpp) =====
// 0x2267D8 RwFrameRotate(frame, axis, angle in f12, combine) (RenderWare): 0x24B8C8 RwMatrixRotate(
// &frame->modelling, axis, angle, combine), then 0x2264B8 RwFrameUpdateObjects(frame). Returns frame.
#include "ps2x_decomp.h"
namespace fn_002267d8 {
PS2X_DECOMP(0x2267D8, RwFrameRotate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const uint64_t frame = reg64(ctx, 4);
    Frame stackFrame(ctx, 0x20); // the game's frame: the matrix code copies a stack temporary whole, unset words too
    call(rdram, ctx, runtime, 0x24B8C8u, {static_cast<uint32_t>(frame) + 0x10}); // axis, f12, combine passed through
    setReg64(ctx, 4, frame);
    call(rdram, ctx, runtime, 0x2264B8u);
    setReg64(ctx, 2, frame);
    retVoid(ctx);
}
} // namespace fn_002267d8

// ===== 0x226810 RwFrameSetIdentity (was 00226810_RwFrameSetIdentity.cpp) =====
// 0x226810 RwFrameSetIdentity(frame) (RenderWare): the frame's modelling matrix (frame+0x10) becomes the identity,
// stored in the game's order, and its flags get rwMATRIXTYPEORTHONORMAL (3) and rwMATRIXINTERNALIDENTITY (0x20000);
// then 0x2264B8 RwFrameUpdateObjects(frame). Returns frame. f0 / f1 are left 0.0 / 1.0 as the game leaves them.
#include "ps2x_decomp.h"
namespace fn_00226810 {
namespace
{
    // RwMatrix: right +0, flags +0xC, up +0x10, at +0x20, pos +0x30
    enum : uint32_t
    {
        kRight = 0x0, kFlags = 0xC, kUp = 0x10, kAt = 0x20, kPos = 0x30
    };
}

PS2X_DECOMP(0x226810, RwFrameSetIdentity, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t frame = arg(ctx, 0);
    const uint32_t m = frame + 0x10; // frame->modelling
    g.stf(m + kAt + 8, 1.0f);
    g.stf(m + kUp + 4, 1.0f);
    g.stf(m + kRight + 0, 1.0f);
    g.stf(m + kUp + 0, 0.0f);
    g.stf(m + kRight + 8, 0.0f);
    g.stf(m + kRight + 4, 0.0f);
    g.stf(m + kAt + 4, 0.0f);
    g.stf(m + kAt + 0, 0.0f);
    g.stf(m + kUp + 8, 0.0f);
    g.stf(m + kPos + 4, 0.0f);
    g.stf(m + kPos + 8, 0.0f);
    g.stf(m + kPos + 0, 0.0f);
    g.st32(m + kFlags, g.ld32(m + kFlags) | 0x20003u);
    ctx->f[0] = 0.0f;
    ctx->f[1] = 1.0f;
    call(rdram, ctx, runtime, 0x2264B8u, {frame});
    ret(ctx, frame);
}
} // namespace fn_00226810

// ===== 0x226890 RwFrameRegisterPlugin (was 00226890_RwFrameRegisterPlugin.cpp) =====
// 0x226890 RwFrameRegisterPlugin(size, pluginID, constructCB, destructCB, copyCB) (RenderWare): adds a plugin to the
// frame plugin registry (0x5C0400) with 0x24E278 _rwPluginRegistryAddPlugin(registry, size, pluginID,
// constructCB, destructCB, copyCB). Returns the plugin's offset in the frame (or -1).
#include "ps2x_decomp.h"
namespace fn_00226890 {
PS2X_DECOMP(0x226890, RwFrameRegisterPlugin, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    // the five arguments move up one register to make room for the registry
    const uint64_t size = reg64(ctx, 4), pluginId = reg64(ctx, 5), construct = reg64(ctx, 6), destruct = reg64(ctx, 7),
                   copy = reg64(ctx, 8);
    setReg64(ctx, 4, 0x5C0400u);
    setReg64(ctx, 5, size);
    setReg64(ctx, 6, pluginId);
    setReg64(ctx, 7, construct);
    setReg64(ctx, 8, destruct);
    setReg64(ctx, 9, copy);
    call(rdram, ctx, runtime, 0x24E278u);
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_00226890

// ===== 0x2268D8 GetModuleEntry2268D8 (was 002268d8_GetModuleEntry2268D8.cpp) =====
// 0x2268D8 GetModuleEntry2268D8(id) (looks up id in the table at 0x5C0400: 0x24E248(0x5C0400, id), the id passed
// on as all 64 bits). Returns what that returns. The two sw words after its jr (0x226900 / 0x226908) are never run.
#include "ps2x_decomp.h"
namespace fn_002268d8 {
PS2X_DECOMP(0x2268D8, GetModuleEntry2268D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    setReg64(ctx, 5, reg64(ctx, 4));
    setReg(ctx, 4, 0x5C0400u);
    call(rdram, ctx, runtime, 0x24E248u);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002268d8

// ===== 0x226910 ImageModuleOpen226910 (was 00226910_ImageModuleOpen226910.cpp) =====
// 0x226910 ImageModuleOpen226910(instance, offset) (RenderWare's image module open: the module's globals are at
// 0x730FC8 + offset, the offset kept at 0x6B3E90). Creates two free lists, 0x24C338: entries of *(0x5C0418) bytes
// (block gp - 0x7C48 / gp - 0x7C44, align 4, list 0x702DA8, hint 0x40018) into +0, and 0x34-byte ones (gp - 0x7C40,
// list 0x702DD0, hint 0x40406) into +0x218. Then a 0x100-byte scratch buffer (RwEngine's malloc at 0x730FC8 + 0x108,
// hint 0x1040406) into +4 with its size 0x100 at +8; its first byte is cleared, the open count *(0x6B3E94) goes up
// and the gamma tables are built for gamma 1.0 (0x227FD8). Last a second 0x100-byte buffer (hint 0x1040018) into
// +0x210, size 0x100 at +0x214, +0x21C cleared. Returns instance; when anything fails, what was made so far is freed
// (the free lists through 0x24C418, the first buffer through the free at +0x10C) and it returns 0. A failed scratch
// buffer leaves the open count raised.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00226910 {
PS2X_DECOMP(0x226910, ImageModuleOpen226910, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    g.st32(0x6B3E90u, reg(ctx, 5));
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[18], 16);
    std::memcpy(&rdram[frame.at(0x30)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint64_t v0)
    {
        std::memcpy(&ctx->r[16], &rdram[frame.at(0x30)], 16);
        std::memcpy(&ctx->r[17], &rdram[frame.at(0x20)], 16);
        std::memcpy(&ctx->r[18], &rdram[frame.at(0x10)], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t engine = 0x730FC8u;
    const uint32_t gp = reg(ctx, 28);
    auto module = [&]() { return g.ld32(0x6B3E90u) + engine; };
    const uint64_t instance = reg64(ctx, 4);
    setReg64(ctx, 18, instance);

    setReg(ctx, 8, 0x702DA8u);
    setReg(ctx, 9, 0x40018u);
    call(rdram, ctx, runtime, 0x24C338u, {g.ld32(0x5C0418u), g.ld32(gp - 0x7C48u), 4, g.ld32(gp - 0x7C44u)});
    setReg64(ctx, 16, sext(engine));
    const uint32_t entries = reg(ctx, 2);
    g.st32(module(), entries);
    if (entries == 0)
        return finish(0);

    setReg(ctx, 8, 0x702DD0u);
    setReg(ctx, 9, 0x40406u);
    call(rdram, ctx, runtime, 0x24C338u, {0x34, g.ld32(gp - 0x7C48u), 4, g.ld32(gp - 0x7C40u)});
    const uint32_t lists = reg(ctx, 2);
    g.st32(module() + 0x218u, lists);
    auto freeEntries = [&]() // the first free list goes; +0 cleared
    {
        call(rdram, ctx, runtime, 0x24C418u, {g.ld32(module())});
        g.st32(module(), 0);
        return finish(0);
    };
    if (lists == 0)
        return freeEntries();
    auto freeLists = [&]()
    {
        call(rdram, ctx, runtime, 0x24C418u, {g.ld32(module() + 0x218u)});
        g.st32(module() + 0x218u, 0);
        return freeEntries();
    };

    setReg64(ctx, 17, 0x100);
    g.st32(module() + 8u, 0x100u);
    call(rdram, ctx, runtime, g.ld32(engine + 0x108u), {0x100, 0x1040406u});
    const uint32_t scratch = reg(ctx, 2);
    g.st32(module() + 4u, scratch);
    if (scratch == 0)
        return freeLists();
    g.st8(scratch, 0);
    g.st32(0x6B3E94u, g.ld32(0x6B3E94u) + 1u);
    ctx->f[12] = 1.0f;
    call(rdram, ctx, runtime, 0x227FD8u);

    g.st32(module() + 0x214u, 0x100u);
    g.st32(module() + 0x21Cu, 0);
    call(rdram, ctx, runtime, g.ld32(engine + 0x108u), {0x100, 0x1040018u});
    const uint32_t second = reg(ctx, 2);
    g.st32(module() + 0x210u, second);
    if (second != 0)
        return finish(instance);
    call(rdram, ctx, runtime, g.ld32(engine + 0x10Cu), {g.ld32(module() + 4u)});
    g.st32(module() + 4u, 0);
    g.st32(module() + 8u, 0);
    freeLists();
}
} // namespace fn_00226910

// ===== 0x226AE0 ImageModuleClose226AE0 (was 00226ae0_ImageModuleClose226AE0.cpp) =====
// 0x226AE0 ImageModuleClose226AE0(instance) (RenderWare's image module close, the inverse of 0x226910; globals at
// 0x730FC8 + *(0x6B3E90)). Frees the second buffer (+0x210, with the free at 0x730FC8 + 0x10C) and clears it and
// its size; frees the scratch buffer (+4) and clears +8 / +4. Every image still on the chain at +0x21C (linked by
// +0x30) goes back to the free list +0x218 (0x730FC8 + 0x11C). Then the two free lists (+0x218, +0) are destroyed
// (0x24C418) and cleared, and the open count *(0x6B3E94) goes down. Returns instance.
// Some steps take the offset from gp - 0x71E0 instead of 0x6B3E90 (the same word in the game): after a missing
// scratch buffer, and for the free list steps when a list is already gone.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00226ae0 {
PS2X_DECOMP(0x226AE0, ImageModuleClose226AE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    std::memcpy(&rdram[frame.at(0x30)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[17], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t engine = 0x730FC8u;
    const uint32_t gp = reg(ctx, 28);
    auto module = [&]() { return g.ld32(0x6B3E90u) + engine; };
    auto moduleGp = [&]() { return g.ld32(gp - 0x71E0u) + engine; };
    const uint64_t instance = reg64(ctx, 4);
    setReg64(ctx, 16, sext(engine));
    setReg64(ctx, 17, instance);
    setReg64(ctx, 18, sext(0x730000u));

    if (const uint32_t second = g.ld32(module() + 0x210u); second != 0)
    {
        call(rdram, ctx, runtime, g.ld32(engine + 0x10Cu), {second});
        g.st32(module() + 0x214u, 0);
        g.st32(module() + 0x210u, 0);
    }
    uint32_t m;
    if (const uint32_t scratch = g.ld32(module() + 4u); scratch != 0)
    {
        call(rdram, ctx, runtime, g.ld32(engine + 0x10Cu), {scratch});
        g.st32(module() + 8u, 0);
        g.st32(module() + 4u, 0);
        m = module();
    }
    else
        m = moduleGp();
    while (const uint32_t image = g.ld32(m + 0x21Cu))
    {
        g.st32(m + 0x21Cu, g.ld32(image + 0x30u));
        setReg(ctx, 5, image);
        call(rdram, ctx, runtime, g.ld32(engine + 0x11Cu), {g.ld32(m + 0x218u)});
        m = module();
    }

    if (const uint32_t lists = g.ld32(module() + 0x218u); lists != 0)
    {
        call(rdram, ctx, runtime, 0x24C418u, {lists});
        g.st32(module() + 0x218u, 0);
        m = module();
    }
    else
        m = moduleGp();
    if (const uint32_t entries = g.ld32(m); entries != 0)
    {
        call(rdram, ctx, runtime, 0x24C418u, {entries});
        g.st32(module(), 0);
    }
    g.st32(0x6B3E94u, g.ld32(0x6B3E94u) - 1u);
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x30)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[18], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, instance);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00226ae0

// ===== 0x226C40 ReserveScratchBuffer226C40 (was 00226c40_ReserveScratchBuffer226C40.cpp) =====
// 0x226C40 ReserveScratchBuffer226C40(size): makes the module's shared buffer (module offset at 0x6B3E90 into the
// engine globals; pointer +0x210, capacity +0x214) at least size bytes, growing it with the engine's realloc (or
// malloc for the first one, hint 0x1040018), and gives the buffer. Out of memory reports error 0x80000013 with the
// size and gives NULL; the old buffer stays.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_00226c40 {
PS2X_DECOMP(0x226C40, ReserveScratchBuffer226C40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    // the game's own frame holds what its prologue saved (the error report gets a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t gl = rw_engine::kGlobals, gp = reg(ctx, 28);
    const int32_t size = static_cast<int32_t>(arg(ctx, 0));
    const uint32_t module = gl + g.ld32(0x6B3E90u);
    if (static_cast<int32_t>(g.ld32(module + 0x214u)) < size)
    {
        const uint32_t old = g.ld32(module + 0x210u);
        const uint32_t grown =
            old != 0 ? call(rdram, ctx, runtime, g.ld32(gl + 0x110u), {old, static_cast<uint32_t>(size), 0x1040018u})
                     : call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {static_cast<uint32_t>(size), 0x1040018u, 0x1040000u});
        if (grown == 0)
        {
            const uint32_t error = frame.at(0);
            g.st32(error, 1);
            setReg(ctx, 2, 1);
            g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, static_cast<uint32_t>(size)}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
        const uint32_t now = gl + g.ld32(gp - 0x71E0u);
        g.st32(now + 0x214u, static_cast<uint32_t>(size));
        g.st32(now + 0x210u, grown);
        return ret(ctx, g.ld32(gl + g.ld32(0x6B3E90u) + 0x210u));
    }
    return ret(ctx, g.ld32(gl + g.ld32(gp - 0x71E0u) + 0x210u));
}
} // namespace fn_00226c40

// ===== 0x226D30 RemapPixels (was 00226d30_RemapPixels.cpp) =====
// 0x226D30 RemapPixels(dst, src, count): copies count 4-byte pixels from src to dst, passing the first three bytes
// of each through the 256-byte table at engine globals + 0xC (plus the offset at 0x6B3E90) and copying the fourth
// (alpha) as is. A count whose low 32 bits are 0 but is not 0 runs 2^32 times, as the game's loop does.
#include "ps2x_decomp.h"
namespace fn_00226d30 {
PS2X_DECOMP(0x226D30, RemapPixels, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t tableBase = g.ld32(0x6B3E90u);
    const uint32_t table = tableBase + 0x730FD4u;
    if (reg64(ctx, 6) == 0)
        return ret(ctx, tableBase);
    uint32_t left = arg(ctx, 2);
    uint32_t alpha;
    do
    {
        g.st8(dst + 0, g.ld8(table + g.ld8(src + 0)));
        g.st8(dst + 1, g.ld8(table + g.ld8(src + 1)));
        g.st8(dst + 2, g.ld8(table + g.ld8(src + 2)));
        alpha = g.ld8(src + 3);
        g.st8(dst + 3, static_cast<uint8_t>(alpha));
        src += 4;
        dst += 4;
    } while (--left != 0);
    ret(ctx, alpha);
}
} // namespace fn_00226d30

// ===== 0x226DB0 RwImageCreate (was 00226db0_RwImageCreate.cpp) =====
// 0x226DB0 RwImageCreate(width, height, depth) (RenderWare): takes an image from the image module's free list
// (RwEngineInstance + the offset in 0x6B3E90, free list at +0; memoryFuncs freeListAlloc with hint 0x30018), sets
// width (+4), height (+8), depth (+0xC), no palette (+0x14) or pixels (+0x18) and flags (+0) 0, and sets up its
// plugin data (0x24E560 RwPluginRegistryInitObject on the image registry 0x5C0418). Returns it, or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00226db0 {
PS2X_DECOMP(0x226DB0, RwImageCreate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kModuleOffset = 0x6B3E90u, kImageRegistry = 0x5C0418u;
    const uint32_t width = arg(ctx, 0), height = arg(ctx, 1), depth = arg(ctx, 2);
    const uint32_t module = g.ld32(kModuleOffset) + rw_engine::kGlobals;
    setReg(ctx, 3, module);
    setReg(ctx, 7, rw_engine::kGlobals);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(module), 0x30018u});
    const uint64_t image = reg64(ctx, 2);
    if (image == 0)
        return ret(ctx, 0);
    const uint32_t i = static_cast<uint32_t>(image);
    g.st32(i + 4u, width);
    g.st32(i + 8u, height);
    g.st32(i + 0xCu, depth);
    g.st32(i + 0x14u, 0);
    g.st32(i + 0x18u, 0);
    g.st32(i + 0u, 0);
    setReg64(ctx, 5, image);
    call(rdram, ctx, runtime, 0x24E560u, {kImageRegistry});
    setReg64(ctx, 2, image);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00226db0

// ===== 0x226E58 RwImageDestroy (was 00226e58_RwImageDestroy.cpp) =====
// 0x226E58 RwImageDestroy(image) (RenderWare): frees the pixels first when the image owns them (flags bit 0,
// 0x226FD8 RwImageFreePixels), runs the image plugins' destructors (0x24E5F8 with the image plugin registry
// 0x5C0418) and gives the image back to the image free list (module globals at offset 0x6B3E90) with
// RwFreeListFree. Returns 1 (TRUE).
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00226e58 {
PS2X_DECOMP(0x226E58, RwImageDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t image = arg(ctx, 0);
    const uint32_t owned = g.ld32(image) & 1u;
    setReg(ctx, 2, owned);
    if (owned != 0)
        call(rdram, ctx, runtime, 0x226FD8u);
    call(rdram, ctx, runtime, 0x24E5F8u, {0x5C0418u, image});
    const uint32_t moduleGlobals = g.ld32(0x6B3E90u) + rw_engine::kGlobals;
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 2, freeListFree);
    call(rdram, ctx, runtime, freeListFree, {g.ld32(moduleGlobals), image, moduleGlobals});
    ret(ctx, 1);
}
} // namespace fn_00226e58

// ===== 0x226EC8 ImageAllocatePixels226EC8 (was 00226ec8_ImageAllocatePixels226EC8.cpp) =====
// 0x226EC8 ImageAllocatePixels226EC8(image) (RwImageAllocatePixels): works out the stride (bytes per pixel row from
// the depth +0xC and width +4, rounded up to 4) into +0x10, mallocs stride * height (+8) bytes plus a palette for
// 4- and 8-bit images (4 << depth bytes) with hint 0x30018, and points +0x14 at the pixels and +0x18 at the palette
// after them (NULL without one). Sets flag bit 0 (owns its pixels) and gives the image. Out of memory reports error
// 0x80000013 with the byte count and gives NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_00226ec8 {
namespace
{
int32_t multLo(R5900Context* ctx, int32_t a, int32_t b) // mult: rd, lo and hi
{
    const int64_t product = static_cast<int64_t>(a) * b;
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    return static_cast<int32_t>(product);
}
} // namespace

PS2X_DECOMP(0x226EC8, ImageAllocatePixels226EC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (the error report gets a pointer into it)
    for (int i = 0; i < 4; ++i) // s3 at +0x20 up to s0 at +0x50, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x20u + 0x10u * i)), &ctx->r[19 - i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t image = arg(ctx, 0);
    const uint32_t depth = g.ld32(image + 0xCu);
    const bool paletted = depth == 4 || depth == 8;
    const uint32_t paletteBytes = paletted ? static_cast<uint32_t>(4ull << (depth & 63u)) : 0u;
    const int32_t rowBytes = multLo(ctx, static_cast<int32_t>(g.ld32(image + 0xCu) + 7u) >> 3, static_cast<int32_t>(g.ld32(image + 4u)));
    const uint32_t stride = static_cast<uint32_t>(rowBytes + 3) & ~3u;
    const uint32_t pixelBytes = static_cast<uint32_t>(multLo(ctx, static_cast<int32_t>(stride), static_cast<int32_t>(g.ld32(image + 8u))));
    g.st32(image + 0x10u, stride);
    const uint32_t bytes = pixelBytes + paletteBytes;
    const uint32_t pixels = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {bytes, 0x30018u, 0xFFFFFFFCu, 0x730000u});
    g.st32(image + 0x14u, pixels);
    if (pixels == 0)
    {
        const uint32_t error = frame.at(0);
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, bytes}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    g.st32(image + 0x18u, paletted ? pixels + pixelBytes : 0u);
    g.st32(image, g.ld32(image) | 1u);
    return ret(ctx, image);
}
} // namespace fn_00226ec8

// ===== 0x226FD8 FreeBuffer14 (was 00226fd8_FreeBuffer14.cpp) =====
// 0x226FD8 FreeBuffer14(obj): frees the buffer at +0x14 (memoryFuncs rwfree), clears +0x14 / +0x18 and flag bit 0 of
// +0; returns obj.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00226fd8 {
PS2X_DECOMP(0x226FD8, FreeBuffer14, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t fn = g.ld32(rw_engine::kFree);
    setReg(ctx, 2, 0x730000u);
    setReg(ctx, 5, fn);
    setReg(ctx, 4, g.ld32(obj + 0x14u));
    call(rdram, ctx, runtime, fn);
    const uint32_t flags = g.ld32(obj) & ~1u;
    g.st32(obj + 0x14u, 0);
    g.st32(obj + 0x18u, 0);
    g.st32(obj, flags);
    setReg(ctx, 4, 0xFFFFFFFEu);
    setReg(ctx, 3, flags);
    return ret(ctx, obj);
}
} // namespace fn_00226fd8

// ===== 0x227030 ImageMakeMask227030 (was 00227030_ImageMakeMask227030.cpp) =====
// 0x227030 ImageMakeMask(image) (RenderWare RwImageMakeMask): sets each colour's alpha to its brightest channel
// (max of R, G, B): for 4- and 8-bit images over the 1 << depth palette entries (+0x18), for 32-bit images over
// every pixel (+0x14, rows of stride +0x10). Other depths are left alone. Returns image.
#include "ps2x_decomp.h"
namespace fn_00227030 {
PS2X_DECOMP(0x227030, ImageMakeMask227030, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t image = arg(ctx, 0);
    const auto mask = [&](uint32_t c) {
        uint32_t m = g.ld8(c);
        m = m < g.ld8(c + 1u) ? g.ld8(c + 1u) : m;
        m = m < g.ld8(c + 2u) ? g.ld8(c + 2u) : m;
        g.st8(c + 3u, static_cast<uint8_t>(m));
    };
    const uint32_t depth = g.ld32(image + 0xCu);
    if (depth == 8 || depth == 4) {
        const int32_t entries = static_cast<int32_t>(1u << (depth & 31u));
        uint32_t c = g.ld32(image + 0x18u);
        for (int32_t n = entries; n > 0; --n, c += 4u)
            mask(c);
        return ret(ctx, image);
    }
    if (depth == 0x20) {
        uint32_t row = g.ld32(image + 0x14u);
        for (int32_t y = 0; y < static_cast<int32_t>(g.ld32(image + 8u)); ++y) {
            uint32_t c = row;
            for (int32_t x = 0; x < static_cast<int32_t>(g.ld32(image + 4u)); ++x, c += 4u)
                mask(c);
            row += g.ld32(image + 0x10u);
        }
    }
    return ret(ctx, image);
}
} // namespace fn_00227030

// ===== 0x227140 ImageSetAlphaFrom227140 (was 00227140_ImageSetAlphaFrom227140.cpp) =====
// 0x227140 ImageSetAlphaFrom227140(image, mask): image and mask must be the same size (else error 0x8000000A). A 4-
// or 8-bit image is first made 32-bit: a temporary copy (0x226DB0 / 0x226EC8 / 0x227DF8), the image's own pixels
// freed when it owns them (flag bit 0, 0x226FD8), depth +0xC = 32, new pixels (0x226EC8) and the copy converted
// back in (0x227DF8), the temporary freed (0x226FD8 / 0x226E58). Then every pixel's alpha byte is taken from the
// mask: a 4- or 8-bit mask through its palette (+0x18), a 32-bit one directly; rows of other depths are skipped.
// Returns the image, or 0 (error 0x80000009 for an image depth other than 4, 8 or 32, or a failed allocation).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00227140 {
PS2X_DECOMP(0x227140, ImageSetAlphaFrom227140, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t image = arg(ctx, 0), mask = arg(ctx, 1);

    auto fail = [&](uint32_t code)
    {
        const uint32_t error = frame.at(0);
        g.st32(error, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {code}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    };
    if (g.ld32(image + 4u) != g.ld32(mask + 4u) || g.ld32(image + 8u) != g.ld32(mask + 8u))
        return fail(0x8000000Au);

    const int32_t depth = static_cast<int32_t>(g.ld32(image + 0xCu));
    if (depth == 8 || depth == 4)
    {
        const uint32_t copy = call(rdram, ctx, runtime, 0x226DB0u, {g.ld32(image + 4u), g.ld32(image + 8u), g.ld32(image + 0xCu)});
        if (copy == 0)
            return ret(ctx, 0);
        if (call(rdram, ctx, runtime, 0x226EC8u, {copy}) == 0)
        {
            call(rdram, ctx, runtime, 0x226E58u, {copy});
            return ret(ctx, 0);
        }
        call(rdram, ctx, runtime, 0x227DF8u, {copy, image});
        if (g.ld32(image) & 1u)
            call(rdram, ctx, runtime, 0x226FD8u, {image});
        g.st32(image + 0xCu, 0x20u);
        call(rdram, ctx, runtime, 0x226EC8u, {image});
        call(rdram, ctx, runtime, 0x227DF8u, {image, copy});
        call(rdram, ctx, runtime, 0x226FD8u, {copy});
        call(rdram, ctx, runtime, 0x226E58u, {copy});
    }
    else if (depth != 0x20)
        return fail(0x80000009u);

    uint32_t from = g.ld32(mask + 0x14u);
    const uint32_t palette = g.ld32(mask + 0x18u);
    uint32_t to = g.ld32(image + 0x14u);
    for (int32_t row = 0; row < static_cast<int32_t>(g.ld32(image + 8u)); ++row)
    {
        const int32_t maskDepth = static_cast<int32_t>(g.ld32(mask + 0xCu));
        uint32_t out = to;
        if (maskDepth == 8 || maskDepth == 4)
        {
            uint32_t in = from;
            for (int32_t x = 0; x < static_cast<int32_t>(g.ld32(image + 4u)); ++x, ++in, out += 4u)
                g.st8(out + 3u, g.ld8(palette + 4u * g.ld8(in) + 3u));
        }
        else if (maskDepth == 0x20)
        {
            uint32_t in = from;
            for (int32_t x = 0; x < static_cast<int32_t>(g.ld32(image + 4u)); ++x, in += 4u, out += 4u)
                g.st8(out + 3u, g.ld8(in + 3u));
        }
        to += g.ld32(image + 0x10u);
        from += g.ld32(mask + 0x10u);
    }
    return ret(ctx, image);
}
} // namespace fn_00227140

// ===== 0x2273A0 StoreModuleString2273A0 (was 002273a0_StoreModuleString2273A0.cpp) =====
// 0x2273A0 StoreModuleString2273A0(text): copies text with its terminator into the module's string buffer
// (module offset at 0x6B3E90; pointer +4, capacity +8), growing it with the engine's realloc (hint 0x1040406) when it
// is too small, and gives text back. Out of memory reports error 0x80000013 with the needed size and gives NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_002273a0 {
PS2X_DECOMP(0x2273A0, StoreModuleString2273A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    for (int i = 0; i < 4; ++i) // s3 at +0x20 up to s0 at +0x50, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x20u + 0x10u * i)), &ctx->r[19 - i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t gl = rw_engine::kGlobals, gp = reg(ctx, 28);
    const uint32_t text = arg(ctx, 0);
    const uint32_t needed = call(rdram, ctx, runtime, g.ld32(rw_engine::kStrlen), {text}) + 1u;
    const uint32_t module = gl + g.ld32(0x6B3E90u);
    if (static_cast<int32_t>(g.ld32(module + 8u)) < static_cast<int32_t>(needed))
    {
        const uint32_t grown = call(rdram, ctx, runtime, g.ld32(gl + 0x110u), {g.ld32(module + 4u), needed, 0x1040406u});
        if (grown == 0)
        {
            const uint32_t error = frame.at(0);
            g.st32(error, 1);
            setReg(ctx, 2, 1);
            g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, needed}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
        const uint32_t now = gl + g.ld32(gp - 0x71E0u);
        g.st32(now + 4u, grown);
        g.st32(now + 8u, needed);
    }
    call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(gl + g.ld32(0x6B3E90u) + 4u), text, needed});
    return ret(ctx, text);
}
} // namespace fn_002273a0

// ===== 0x227490 GetSlotField4At6B3E90 (was 00227490_GetSlotField4At6B3E90.cpp) =====
// 0x227490 GetSlotField4At6B3E90(): the word +4 of the slot (block 0x730FC8) at the offset held at 0x6B3E90.
#include "ps2x_decomp.h"
namespace fn_00227490 {
PS2X_DECOMP(0x227490, GetSlotField4At6B3E90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x730FCCu + g.ld32(0x6B3E90u)));
}
} // namespace fn_00227490

// ===== 0x2274B0 ForEachSearchPath2274B0 (was 002274b0_ForEachSearchPath2274B0.cpp) =====
// 0x2274B0 ForEachSearchPath2274B0(name, extra, callback, data): when name is absolute (0x24F758), or the engine's
// search path ([[0x6B3E90] + 0x730FC8 + 4]) is NULL or empty, copies name into a new block of strlen(name) + extra
// bytes (0x226C40) and runs callback(block, data). Else, for each ';'-separated part of the search path, it makes
// part + name in a new block and runs callback(block, data) until the callback returns 0 or the parts run out
// (the game looks for each ';' twice and never frees the blocks). Returns name, or 0 when an allocation fails.
// String helpers are the engine's (0x730FC8 + 0xCC strcpy, +0xE0 strchr, +0xF4 strlen).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002274b0 {
PS2X_DECOMP(0x2274B0, ForEachSearchPath2274B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xB0);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[30], 16);
    const uint32_t name = arg(ctx, 0), extra = arg(ctx, 1), data = arg(ctx, 3);
    g.st32(frame.at(0), arg(ctx, 2));
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[22], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[19], 16);

    const uint32_t engine = 0x730FC8u;
    auto strcpy = [&](uint32_t d, uint32_t s) { call(rdram, ctx, runtime, g.ld32(engine + 0xCCu), {d, s}); };
    auto strchr = [&](uint32_t s, uint32_t c) { return call(rdram, ctx, runtime, g.ld32(engine + 0xE0u), {s, c}); };
    auto strlen = [&](uint32_t s) { return call(rdram, ctx, runtime, g.ld32(engine + 0xF4u), {s}); };
    auto callback = [&](uint32_t block)
    {
        const uint32_t fn = g.ld32(frame.at(0));
        setReg(ctx, 3, fn);
        return call(rdram, ctx, runtime, fn, {block, data});
    };

    uint32_t part = g.ld32(g.ld32(0x6B3E90u) + engine + 4u);
    const bool absolute = call(rdram, ctx, runtime, 0x24F758u) != 0;
    if (absolute || part == 0 || static_cast<int8_t>(g.ld8(part)) == 0)
    {
        const uint32_t block = call(rdram, ctx, runtime, 0x226C40u, {strlen(name) + extra});
        if (block == 0)
            return ret(ctx, 0);
        strcpy(block, name);
        callback(block);
        return ret(ctx, name);
    }
    for (;;)
    {
        strchr(part, ';');
        uint32_t next = strchr(part, ';');
        uint32_t length = next - part;
        if (next != 0)
            ++next;
        else
            length = strlen(part);
        const uint32_t block = call(rdram, ctx, runtime, 0x226C40u, {length + strlen(name) + extra});
        if (block == 0)
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x1D7F70u, {block, part, length});
        strcpy(block + length, name);
        if (callback(block) == 0 || next == 0)
            return ret(ctx, name);
        part = next;
        if (static_cast<int8_t>(g.ld8(part)) == 0)
            return ret(ctx, name);
    }
}
} // namespace fn_002274b0

// ===== 0x227668 CreateWithCallback (was 00227668_CreateWithCallback.cpp) =====
// 0x227668 CreateWithCallback(obj, info {fn, result}): returns obj when 0x273488(obj, info) gives 0; else
// info->result = info->fn(obj) and returns obj when that is non-zero, else NULL.
#include "ps2x_decomp.h"
namespace fn_00227668 {
PS2X_DECOMP(0x227668, CreateWithCallback, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0), info = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x273488u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, obj);
    const uint32_t fn = g.ld32(info);
    setReg(ctx, 2, fn);
    setReg(ctx, 4, obj);
    call(rdram, ctx, runtime, fn);
    const uint64_t got = reg64(ctx, 2);
    setReg64(ctx, 3, got);
    g.st32(info + 4u, static_cast<uint32_t>(got));
    return ret(ctx, got != 0 ? obj : 0u);
}
} // namespace fn_00227668

// ===== 0x2276C0 FindImageFormatForPath2276C0 (was 002276c0_FindImageFormatForPath2276C0.cpp) =====
// 0x2276C0 FindImageFormatForPath2276C0(path): takes the extension of path (the last '.' after the last ':', '/'
// and '\\', found with the engine's strrchr at 0x730FC8+0xDC; the '\\' result is only used for the '.' search)
// and looks it up in the image format list ([[gp-0x71E0] + 0x730FC8 + 0x21C], next at +0x30), comparing it with
// the names at +0 and +0x14 (the engine's compare at +0xE8). For a match with a reader (+0x28),
// 0x2274B0(path, 5, 0x227668, {reader, 0}) runs and the second word of that pair is returned; else 0.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002276c0 {
PS2X_DECOMP(0x2276C0, FindImageFormatForPath2276C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t engine = 0x730FC8u;
    const uint32_t path = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);

    auto strrchr = [&](uint32_t s, uint32_t c) { return call(rdram, ctx, runtime, g.ld32(engine + 0xDCu), {s, c}); };
    uint32_t name = path;
    if (uint32_t p = strrchr(name, ':'))
        name = p;
    if (uint32_t p = strrchr(name, '/'))
        name = p;
    uint32_t last = name;
    if (uint32_t p = strrchr(name, '\\'))
        last = p;
    const uint32_t ext = strrchr(last, '.');
    if (ext == 0)
        return ret(ctx, 0);

    auto compare = [&](uint32_t a, uint32_t b) { return call(rdram, ctx, runtime, g.ld32(engine + 0xE8u), {a, b}); };
    for (uint32_t format = g.ld32(g.ld32(gp - 0x71E0u) + engine + 0x21Cu); format != 0; format = g.ld32(format + 0x30u))
    {
        if (compare(format, ext) != 0 && compare(format + 0x14u, ext) != 0)
            continue;
        const uint32_t reader = g.ld32(format + 0x28u);
        if (reader == 0)
            return ret(ctx, 0);
        const uint32_t pair = frame.at(0);
        g.st32(pair, reader);
        g.st32(pair + 4u, 0);
        call(rdram, ctx, runtime, 0x2274B0u, {path, 5u, 0x227668u, pair});
        return ret(ctx, g.ld32(pair + 4u));
    }
    return ret(ctx, 0);
}
} // namespace fn_002276c0

// ===== 0x2277E8 FindNamedEntry2277E8 (was 002277e8_FindNamedEntry2277E8.cpp) =====
// 0x2277E8 FindNamedEntry(path, out): appends each candidate name to the end of path (RW stdFunc +0xCC on
// path + strlen(path)) and tests the result with 0x273488(path). Candidates come from the list at the engine
// globals offset *0x6B3E90 (+0x21C, linked by +0x30): first the entry itself, then its +0x14 name. The first hit
// goes to *out and returns NULL; when nothing matches it returns path.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002277e8 {
PS2X_DECOMP(0x2277E8, FindNamedEntry2277E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: callees see the same stack addresses
    const uint32_t path = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t end = path + call(rdram, ctx, runtime, g.ld32(rw_engine::kStrlen));
    for (uint32_t entry = g.ld32(g.ld32(0x6B3E90u) + rw_engine::kGlobals + 0x21Cu); entry != 0;
         entry = g.ld32(entry + 0x30u)) {
        call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0xCCu), {end, entry});
        if (call(rdram, ctx, runtime, 0x273488u, {path}) != 0) {
            g.st32(out, entry);
            return ret(ctx, 0);
        }
        const uint32_t name = entry + 0x14u;
        call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0xCCu), {end, name});
        if (call(rdram, ctx, runtime, 0x273488u, {path}) != 0) {
            g.st32(out, name);
            return ret(ctx, 0);
        }
    }
    return ret(ctx, path);
}
} // namespace fn_002277e8

// ===== 0x2278C8 FindFirstObjectOfType14 (was 002278c8_FindFirstObjectOfType14.cpp) =====
// 0x2278C8 FindFirstObjectOfType14(owner): result = NULL; 0x2274B0(owner, 0x14, 0x2277E8, &result), the callback at
// 0x2277E8 storing what it finds in result (a stack word). Returns result.
#include "ps2x_decomp.h"
namespace fn_002278c8 {
PS2X_DECOMP(0x2278C8, FindFirstObjectOfType14, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t result = stackFrame.at(0);
    g.st32(result, 0);
    setReg(ctx, 5, 0x14);
    setReg(ctx, 6, 0x2277E8u);
    setReg(ctx, 7, result);
    call(rdram, ctx, runtime, 0x2274B0u);
    ret(ctx, g.ld32(result));
}
} // namespace fn_002278c8

// ===== 0x2278F8 RegisterNamedEntry2278F8 (was 002278f8_RegisterNamedEntry2278F8.cpp) =====
// 0x2278F8 RegisterNamedEntry2278F8(name, first, second): makes the key "." + name (at most 18 characters, passed
// through the engine's +0xFC string function) and looks it up in the module's list (module +0x21C, linked by +0x30)
// with the engine's +0xE8 compare. A new entry (0x34 bytes, from the module's free list at +0x218, hint 0x30406)
// gets the key, a second copy at +0x14 passed through the engine's +0xF8 function, +0x28 / +0x2C 0, and goes to
// the head of the list. A non-zero first / second is then stored at +0x28 / +0x2C. Returns 1, or 0 when no entry
// can be had. (The module offset is read at 0x6B3E90, and once through [gp-0x71E0], as the game does.)
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_002278f8 {
PS2X_DECOMP(0x2278F8, RegisterNamedEntry2278F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), first = arg(ctx, 1), second = arg(ctx, 2);
    const uint32_t engine = rw_engine::kGlobals, gp = reg(ctx, 28);
    Frame frame(ctx, 0xA0);
    const int saved[] = {16, 17, 18, 19, 20, 21, 22};
    const uint32_t at[] = {0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30};
    for (int i = 0; i < 7; ++i)
        std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t key = frame.at(0);
    g.st8(key, '.');
    call(rdram, ctx, runtime, g.ld32(engine + 0xD0u), {key + 1u, name, 0x12u});
    g.st8(key + 0x13u, 0);
    call(rdram, ctx, runtime, g.ld32(engine + 0xFCu), {key});
    uint32_t entry = 0;
    for (uint32_t at = g.ld32(engine + g.ld32(0x6B3E90u) + 0x21Cu); at != 0; at = g.ld32(at + 0x30u))
        if (call(rdram, ctx, runtime, g.ld32(engine + 0xE8u), {at, key}) == 0)
        {
            entry = at;
            break;
        }
    if (entry == 0)
    {
        const uint32_t module = g.ld32(gp - 0x71E0u) + engine;
        entry = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(module + 0x218u), 0x30406u});
        if (entry == 0)
            return ret(ctx, 0);
        const uint64_t lo = g.ldu64(key), hi = g.ldu64(key + 8u);
        const uint32_t tail = g.ld32(key + 0x10u);
        g.stu64(entry, lo);
        g.stu64(entry + 8u, hi);
        g.st32(entry + 0x10u, tail);
        g.st8(entry + 0x14u, '.');
        setReg64(ctx, 3, lo); // what the copy leaves in v1 / a0 for the next calls
        call(rdram, ctx, runtime, g.ld32(engine + 0xD0u), {entry + 0x15u, name, 0x12u});
        g.st8(entry + 0x27u, 0);
        call(rdram, ctx, runtime, g.ld32(engine + 0xF8u), {entry + 0x14u});
        g.st32(entry + 0x28u, 0);
        g.st32(entry + 0x2Cu, 0);
        g.st32(entry + 0x30u, g.ld32(engine + g.ld32(0x6B3E90u) + 0x21Cu));
        g.st32(engine + g.ld32(0x6B3E90u) + 0x21Cu, entry);
    }
    if (first != 0)
        g.st32(entry + 0x28u, first);
    if (second != 0)
        g.st32(entry + 0x2Cu, second);
    return ret(ctx, 1);
}
} // namespace fn_002278f8

// ===== 0x227AA0 RwImageReadMaskedImage (was 00227aa0_RwImageReadMaskedImage.cpp) =====
// 0x227AA0 RwImageReadMaskedImage(name, maskName) (RenderWare): reads the image (0x2276C0); NULL fails. With a
// non-empty mask name it also reads the mask, checks it (0x227030) and applies it to the image (0x227140(image,
// mask)), then destroys the mask (0x226E58 RwImageDestroy). If any of that fails, destroys what it read and returns
// NULL. Returns the image.
#include "ps2x_decomp.h"
namespace fn_00227aa0 {
PS2X_DECOMP(0x227AA0, RwImageReadMaskedImage, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t maskName = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x2276C0u);
    const uint64_t image = reg64(ctx, 2);
    if (image == 0)
        return ret(ctx, 0);
    if (maskName == 0 || g.ld8(static_cast<uint32_t>(maskName)) == 0)
    {
        setReg64(ctx, 2, image);
        ctx->pc = reg(ctx, 31);
        return;
    }
    setReg64(ctx, 4, maskName);
    call(rdram, ctx, runtime, 0x2276C0u);
    const uint64_t mask = reg64(ctx, 2);
    if (mask == 0)
    {
        setReg64(ctx, 4, image);
        call(rdram, ctx, runtime, 0x226E58u);
        return ret(ctx, 0);
    }
    setReg64(ctx, 4, mask);
    call(rdram, ctx, runtime, 0x227030u);
    bool ok = reg64(ctx, 2) != 0;
    if (ok)
    {
        setReg64(ctx, 4, image);
        setReg64(ctx, 5, mask);
        call(rdram, ctx, runtime, 0x227140u);
        ok = reg64(ctx, 2) != 0;
    }
    if (!ok)
    {
        setReg64(ctx, 4, image);
        call(rdram, ctx, runtime, 0x226E58u);
        setReg64(ctx, 4, mask);
        call(rdram, ctx, runtime, 0x226E58u);
        return ret(ctx, 0);
    }
    setReg64(ctx, 4, mask);
    call(rdram, ctx, runtime, 0x226E58u);
    setReg64(ctx, 2, image);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00227aa0

// ===== 0x227B58 ImageCopy227B58 (was 00227b58_ImageCopy227B58.cpp) =====
// 0x227B58 ImageCopy227B58(dst, src) (RenderWare RwImageCopy): when both images have a palette (+0x18) and src's
// depth (+0xC) is at most 8, copies the 4 << depth byte palette (0x1D7F70 memcpy). Then copies dst->height (+8)
// rows of ((dst depth + 7) / 8) * dst width (+4) bytes from src's pixels (+0x14) to dst's, each side stepping by its
// own stride (+0x10). Returns 1.
#include "ps2x_decomp.h"
namespace fn_00227b58 {
PS2X_DECOMP(0x227B58, ImageCopy227B58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: callees see the same stack addresses
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    if (g.ld32(dst + 0x18u) != 0 && g.ld32(src + 0x18u) != 0)
    {
        const int32_t depth = static_cast<int32_t>(g.ld32(src + 0xCu));
        if (depth < 9)
        {
            setReg(ctx, 3, static_cast<uint32_t>(depth));
            setReg(ctx, 2, 1);
            call(rdram, ctx, runtime, 0x1D7F70u,
                 {g.ld32(dst + 0x18u), g.ld32(src + 0x18u), 4u << (static_cast<uint32_t>(depth) & 31u)});
        }
    }
    const int32_t bytesPerPixel = (static_cast<int32_t>(g.ld32(dst + 0xCu)) + 7) >> 3;
    const int64_t product = static_cast<int64_t>(bytesPerPixel) * static_cast<int32_t>(g.ld32(dst + 4u));
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    const uint32_t rowBytes = static_cast<uint32_t>(product);
    uint32_t to = g.ld32(dst + 0x14u), from = g.ld32(src + 0x14u);
    for (int32_t row = 0; row < static_cast<int32_t>(g.ld32(dst + 8u)); ++row)
    {
        call(rdram, ctx, runtime, 0x1D7F70u, {to, from, rowBytes});
        to += g.ld32(dst + 0x10u);
        from += g.ld32(src + 0x10u);
    }
    return ret(ctx, 1);
}
} // namespace fn_00227b58

// ===== 0x227C30 ConvertImagePixels227C30 (was 00227c30_ConvertImagePixels227C30.cpp) =====
// 0x227C30 ConvertImagePixels227C30(dst, src): copies src's pixels into dst by the pair of depths
// (src depth << 8 | dst depth, depths at +0xC): 8->8, 4->4 and 32->32 do nothing; 4->8 copies each row
// (width = dst+4 bytes, 0x1D7F70) for the dst height (+8) rows; 8->32 and 4->32 look each source byte up in src's
// palette (+0x18) and write the 32-bit colour (byte by byte, any alignment). Rows advance by the strides at +0x10.
// Returns 1; any other pair (also 4->32 written as 0x2004, 8->32 as 0x2008) reports error 0x80000009
// (0x24A120 / 0x24A068) and returns 0.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00227c30 {
PS2X_DECOMP(0x227C30, ConvertImagePixels227C30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x80);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[20], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t depths = (g.ld32(src + 0xCu) << 8) | g.ld32(dst + 0xCu);
    const uint32_t palette = g.ld32(src + 0x18u);
    const int32_t width = static_cast<int32_t>(g.ld32(dst + 4u));
    const int32_t height = static_cast<int32_t>(g.ld32(dst + 8u));
    uint32_t from = g.ld32(src + 0x14u);
    uint32_t to = g.ld32(dst + 0x14u);
    setReg(ctx, 7, static_cast<uint32_t>(height));
    setReg(ctx, 8, palette);

    uint32_t result = 1;
    switch (depths)
    {
    case 0x808:
    case 0x404:
    case 0x2020:
        break;
    case 0x408:
        for (int32_t row = height; row > 0; --row)
        {
            call(rdram, ctx, runtime, 0x1D7F70u, {to, from, static_cast<uint32_t>(width)});
            from += g.ld32(src + 0x10u);
            to += g.ld32(dst + 0x10u);
        }
        break;
    case 0x820:
    case 0x420:
        for (int32_t row = 0; row < height; ++row)
        {
            for (int32_t x = 0; x < width; ++x)
                g.stu32(to + 4u * static_cast<uint32_t>(x), g.ldu32(palette + 4u * g.ld8(from + static_cast<uint32_t>(x))));
            from += g.ld32(src + 0x10u);
            to += g.ld32(dst + 0x10u);
        }
        break;
    default:
    {
        const uint32_t error = frame.at(0);
        g.st32(error, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000009u}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        result = 0;
        break;
    }
    }
    return ret(ctx, result);
}
} // namespace fn_00227c30

// ===== 0x227DF8 CopyImageKeepFlag (was 00227df8_CopyImageKeepFlag.cpp) =====
// 0x227DF8 CopyImageKeepFlag(dst, src): copies src into dst with 0x227B58 when their formats (+0xC) match, else
// converts with 0x227C30. If that failed dst becomes NULL. Then sets bit 1 of dst's flags (+0) to src's bit 1 (quirk
// of the original: on failure this reads and writes address 0). Returns dst.
#include "ps2x_decomp.h"
namespace fn_00227df8 {
PS2X_DECOMP(0x227DF8, CopyImageKeepFlag, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    uint32_t dst = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    uint64_t ok;
    if (g.ld32(dst + 0xC) == g.ld32(src + 0xC))
    {
        call(rdram, ctx, runtime, 0x227B58u);
        ok = reg64(ctx, 2);
    }
    else
    {
        call(rdram, ctx, runtime, 0x227C30u, {dst, src});
        ok = reg64(ctx, 2);
    }
    if (ok == 0)
        dst = 0;
    const uint32_t flags = g.ld32(dst) & ~2u;
    g.st32(dst, flags);
    g.st32(dst, flags | (g.ld32(src) & 2u));
    ret(ctx, dst);
}
} // namespace fn_00227df8

// ===== 0x227E98 ImageGammaCorrect227E98 (was 00227e98_ImageGammaCorrect227E98.cpp) =====
// 0x227E98 ImageGammaCorrect227E98(image) (RwImageGammaCorrect): runs the gamma table over the image's colours
// (0x226D30(dst, src, count)): the palette (1 << depth entries) of a 4- or 8-bit image, each row (width pixels,
// +0x10 stride) of a 32-bit one, and sets flag 2 (gamma corrected). No palette / pixels reports error 0x80000016,
// another depth 0x80000008; both give NULL.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00227e98 {
PS2X_DECOMP(0x227E98, ImageGammaCorrect227E98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (the error report gets a pointer into it)
    for (int i = 0; i < 4; ++i) // s3 at +0x20 up to s0 at +0x50, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x20u + 0x10u * i)), &ctx->r[19 - i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t image = arg(ctx, 0), depth = g.ld32(image + 0xCu);
    auto fail = [&](uint32_t code, uint32_t v0)
    {
        const uint32_t error = frame.at(0);
        g.st32(error, 1);
        setReg(ctx, 2, v0);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {code}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    };
    if (depth == 4 || depth == 8)
    {
        const uint32_t palette = g.ld32(image + 0x18u), count = 1u << (g.ld32(image + 0xCu) & 31u);
        if (palette == 0)
        {
            setReg(ctx, 6, count);
            return fail(0x80000016u, g.ld32(image + 0xCu));
        }
        call(rdram, ctx, runtime, 0x226D30u, {palette, palette, count});
    }
    else if (depth == 32)
    {
        uint32_t row = g.ld32(image + 0x14u);
        const uint32_t width = g.ld32(image + 4u);
        const int32_t height = static_cast<int32_t>(g.ld32(image + 8u));
        if (row == 0)
            return fail(0x80000016u, 1);
        for (int32_t y = height; y > 0; --y)
        {
            call(rdram, ctx, runtime, 0x226D30u, {row, row, width});
            row += g.ld32(image + 0x10u);
        }
    }
    else
        return fail(0x80000008u, 1);
    g.st32(image, g.ld32(image) | 2u);
    return ret(ctx, image);
}
} // namespace fn_00227e98

// ===== 0x227FD8 ImageGammaTables227FD8 (was 00227fd8_ImageGammaTables227FD8.cpp) =====
// 0x227FD8 ImageGammaTables227FD8(gamma in f12) (RenderWare _rwImageSetGamma's table build): in the image module (offset
// at 0x6B3E90 in the engine globals 0x730FC8) the gamma goes to +0x20C and two 256-byte tables are made, entry 0 = 0:
// +0x0C..: (int)(pow(i / 255, 1 / gamma) * 255 + 0.5), +0x10C..: (int)(pow(i / 255, gamma) * 255 + 0.5), for i = 1..255.
// pow is the C library's double one (0x26C850), with 0x1F8150 / 0x1F7E60 for float <-> double. The module offset is
// read again for every entry. Returns 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include "rw_engine.h"
namespace fn_00227fd8 {
PS2X_DECOMP(0x227FD8, ImageGammaTables227FD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    g.stf(frame.at(0x48), ctx->f[21]);
    g.stf(frame.at(0x60), ctx->f[24]);
    const float gamma = ctx->f[12];
    const float inverse = div_s(1.0f, gamma);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[17], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[18], 16);
    g.stf(frame.at(0x58), ctx->f[23]);
    g.stf(frame.at(0x50), ctx->f[22]);
    std::memcpy(&rdram[frame.at(0x30)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    g.stf(frame.at(0x40), ctx->f[20]);

    const uint32_t module = g.ld32(0x6B3E90u) + rw_engine::kGlobals;
    g.st8(module + 0x10Cu, 0);
    g.stf(module + 0x20Cu, gamma);
    g.st8(module + 0x0Cu, 0);
    const float k255 = fbits(0x437F0000u), kHalf = 0.5f;
    setReg(ctx, 18, rw_engine::kGlobals);
    // one table entry: (int)((float)pow((double)x, (double)power) * 255 + 0.5)
    auto entry = [&](float x, float power) -> int32_t
    {
        ctx->f[12] = x;
        call(rdram, ctx, runtime, 0x1F8150u, {});
        const uint64_t xd = reg64(ctx, 2);
        setReg64(ctx, 16, xd);
        ctx->f[12] = power;
        call(rdram, ctx, runtime, 0x1F8150u, {});
        setReg64(ctx, 4, xd);
        setReg64(ctx, 5, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x26C850u, {});
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x1F7E60u, {});
        ctx->f[0] = add_s(mul_s(ctx->f[0], k255), kHalf);
        const int32_t v = cvtws(ctx->f[0]);
        std::memcpy(&ctx->f[1], &v, 4);
        setReg(ctx, 4, static_cast<uint32_t>(v));
        return v;
    };
    for (int32_t i = 1; i < 0x100; ++i)
    {
        setReg(ctx, 17, static_cast<uint32_t>(i));
        const float x = div_s(cvtsw(i), k255);
        ctx->f[20] = x;
        const int32_t a = entry(x, inverse);
        setReg(ctx, 2, g.ld32(0x6B3E90u) + rw_engine::kGlobals + static_cast<uint32_t>(i));
        g.st8(reg(ctx, 2) + 0x0Cu, static_cast<uint8_t>(a));
        const int32_t b = entry(x, gamma);
        const uint32_t at = g.ld32(0x6B3E90u) + rw_engine::kGlobals + static_cast<uint32_t>(i);
        setReg(ctx, 2, at);
        setReg(ctx, 3, i + 1 < 0x100 ? 1u : 0u);
        g.st8(at + 0x10Cu, static_cast<uint8_t>(b));
    }
    setReg(ctx, 17, 0x100u);
    ctx->f[12] = gamma;
    ctx->f[20] = g.ldf(frame.at(0x40));
    ctx->f[21] = g.ldf(frame.at(0x48));
    ctx->f[22] = g.ldf(frame.at(0x50));
    ctx->f[23] = g.ldf(frame.at(0x58));
    ctx->f[24] = g.ldf(frame.at(0x60));
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x30)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[18], &rdram[frame.at(0x10)], 16);
    setReg(ctx, 2, 1);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00227fd8

// ===== 0x228130 RwImageSetFromRaster (was 00228130_RwImageSetFromRaster.cpp) =====
// 0x228130 RwImageSetFromRaster(image, raster) (RenderWare): the device's image-from-raster (stdFunc
// rwSTANDARDIMAGEGETRASTER)(image, raster, 0); if that failed returns NULL. Otherwise a gamma-corrected raster
// (privateFlags +0x22 bit 0) marks the image gamma-corrected too (image->flags |= 2). Returns image.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00228130 {
PS2X_DECOMP(0x228130, RwImageSetFromRaster, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t image = reg64(ctx, 4);
    const uint32_t raster = arg(ctx, 1);
    const uint32_t getRaster = g.ld32(rw_engine::stdFunc(rw_engine::kImageGetRaster));
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, getRaster);
    setReg64(ctx, 6, 0);
    call(rdram, ctx, runtime, getRaster);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    if ((g.ld8(raster + 0x22u) & 1u) != 0)
    {
        const uint32_t img = static_cast<uint32_t>(image);
        g.st32(img, g.ld32(img) | 2u);
    }
    setReg64(ctx, 2, image);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00228130

// ===== 0x228198 RwRasterSetFromImage (was 00228198_RwRasterSetFromImage.cpp) =====
// 0x228198 RwRasterSetFromImage(raster, image) (RenderWare): the device's raster-from-image (stdFunc
// rwSTANDARDRASTERSETIMAGE)(raster, image, 0); if that failed returns NULL. Otherwise a gamma-corrected image
// (flags bit 1) marks the raster gamma-corrected too (privateFlags +0x22 |= 1). Returns raster.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00228198 {
PS2X_DECOMP(0x228198, RwRasterSetFromImage, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t raster = reg64(ctx, 4);
    const uint32_t image = arg(ctx, 1);
    const uint32_t setImage = g.ld32(rw_engine::stdFunc(rw_engine::kRasterSetImage));
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, setImage);
    setReg64(ctx, 6, 0);
    call(rdram, ctx, runtime, setImage);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    if ((g.ld32(image) & 2u) != 0)
    {
        const uint32_t r = static_cast<uint32_t>(raster);
        g.st8(r + 0x22u, g.ld8(r + 0x22u) | 1u);
    }
    setReg64(ctx, 2, raster);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00228198

// ===== 0x228200 GetVideoModeInfo (was 00228200_GetVideoModeInfo.cpp) =====
// 0x228200 GetVideoModeInfo(mode, width, height, depth, flags, bytes): fills a 0x40-byte stack block with the
// device's standard function 9 (0x731034) as fn(&block, mode, width). If that worked, stores block +0xC / +0x10 /
// +0x14 at *width / *height / *depth and the halfword built from bytes +0x23 (high) and +0x20 (low) at *bytes (the
// sixth argument, t1); returns mode. Else 0. (The fifth argument, t0, is where +0x14 goes; see the code.)
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00228200 {
PS2X_DECOMP(0x228200, GetVideoModeInfo, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0);
    const uint64_t mode = reg64(ctx, 4);
    const uint32_t width = arg(ctx, 1), height = arg(ctx, 2), depth = arg(ctx, 3);
    const uint32_t out4 = arg(ctx, 4), out5 = arg(ctx, 5);
    const uint32_t block = stackFrame.at(0);
    call(rdram, ctx, runtime, g.ld32(rw_engine::stdFunc(9)), {block, static_cast<uint32_t>(mode), width});
    const uint64_t ok = reg64(ctx, 2);
    const uint32_t hi = g.ld8(block + 0x23);
    setReg(ctx, 3, hi);
    if (ok == 0)
        return ret(ctx, 0);
    const uint32_t a = g.ld32(block + 0xC), b = g.ld32(block + 0x10);
    g.st32(out5, (hi << 8) | g.ld8(block + 0x20));
    g.st32(height, a);
    const uint32_t c = g.ld32(block + 0x14);
    g.st32(depth, b);
    g.st32(out4, c);
    setReg(ctx, 3, c);
    setReg(ctx, 4, g.ld8(block + 0x20));
    setReg(ctx, 5, a);
    setReg(ctx, 6, b);
    setReg64(ctx, 2, mode);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00228200

// ===== 0x2282C0 RwRasterUnlock (was 002282c0_RwRasterUnlock.cpp) =====
// 0x2282C0 RwRasterUnlock(raster) (RenderWare): the device's raster unlock (stdFunc rwSTANDARDRASTERUNLOCK)(NULL,
// raster, 0). Returns raster (whole register).
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002282c0 {
PS2X_DECOMP(0x2282C0, RwRasterUnlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t raster = reg64(ctx, 4);
    const uint32_t unlock = g.ld32(rw_engine::stdFunc(rw_engine::kRasterUnlock));
    setReg64(ctx, 6, 0);
    setReg64(ctx, 5, raster);
    setReg64(ctx, 4, 0);
    setReg(ctx, 2, unlock);
    call(rdram, ctx, runtime, unlock);
    setReg64(ctx, 2, raster);
    retVoid(ctx);
}
} // namespace fn_002282c0

// ===== 0x228300 RwRasterRenderFast (was 00228300_RwRasterRenderFast.cpp) =====
// 0x228300 RwRasterRenderFast(raster, x, y) (RenderWare): the device's fast raster render (stdFunc
// rwSTANDARDRASTERRENDERFAST)(raster, &pos, 0) with pos = {x, y} on the stack (0x30-byte frame). Returns raster.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00228300 {
PS2X_DECOMP(0x228300, RwRasterRenderFast, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t raster = reg64(ctx, 4);
    const uint32_t pos = stackFrame.at(0);
    g.st32(pos + 0, arg(ctx, 1));
    g.st32(pos + 4, arg(ctx, 2));
    const uint32_t render = g.ld32(rw_engine::stdFunc(rw_engine::kRasterRenderFast));
    setReg(ctx, 5, pos);
    setReg64(ctx, 6, 0);
    setReg(ctx, 2, render);
    call(rdram, ctx, runtime, render);
    setReg64(ctx, 2, raster);
    retVoid(ctx);
}
} // namespace fn_00228300

// ===== 0x228340 RwRasterUnlockPalette (was 00228340_RwRasterUnlockPalette.cpp) =====
// 0x228340 RwRasterUnlockPalette(raster) (RenderWare): the device's palette unlock (stdFunc
// rwSTANDARDRASTERUNLOCKPALETTE)(NULL, raster, 0), then clears the raster's palette-lock bits (0x18 of the private
// flags byte at +0x22). Returns raster (whole register).
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00228340 {
PS2X_DECOMP(0x228340, RwRasterUnlockPalette, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t raster = reg64(ctx, 4);
    const uint32_t unlock = g.ld32(rw_engine::stdFunc(rw_engine::kRasterUnlockPalette));
    setReg64(ctx, 6, 0);
    setReg64(ctx, 5, raster);
    setReg64(ctx, 4, 0);
    setReg(ctx, 2, unlock);
    call(rdram, ctx, runtime, unlock);
    const uint32_t privateFlags = static_cast<uint32_t>(raster) + 0x22;
    g.st8(privateFlags, static_cast<uint8_t>(g.ld8(privateFlags) & 0xE7));
    setReg64(ctx, 2, raster);
    retVoid(ctx);
}
} // namespace fn_00228340

// ===== 0x228388 RwRasterDestroy (was 00228388_RwRasterDestroy.cpp) =====
// 0x228388 RwRasterDestroy(raster) (RenderWare): runs the raster plugins' destructors (0x24E5F8 with the raster
// plugin registry 0x5C0430), lets the device free it (stdFunc rwSTANDARDRASTERDESTROY(NULL, raster, 0)) and gives it
// back to the raster free list (raster module globals at offset 0x6B3E98, list at +0x60) with RwFreeListFree.
// Returns 1 (TRUE).
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00228388 {
PS2X_DECOMP(0x228388, RwRasterDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t raster = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x24E5F8u, {0x5C0430u, raster});
    const uint32_t destroy = g.ld32(rw_engine::stdFunc(rw_engine::kRasterDestroy));
    setReg(ctx, 2, destroy);
    call(rdram, ctx, runtime, destroy, {0, raster, 0});
    const uint32_t module = g.ld32(0x6B3E98u) + rw_engine::kGlobals;
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 3, module);
    setReg(ctx, 2, freeListFree);
    call(rdram, ctx, runtime, freeListFree, {g.ld32(module + 0x60u), raster});
    ret(ctx, 1);
}
} // namespace fn_00228388

// ===== 0x228400 RwRasterPushContext (was 00228400_RwRasterPushContext.cpp) =====
// 0x228400 RwRasterPushContext(raster) (RenderWare): makes raster the device's raster context (stdFunc
// rwSTANDARDSETRASTERCONTEXT(NULL, raster, 0)); if that failed returns NULL. Otherwise pushes it on the raster
// module's context stack (module offset at gp-0x71D8; depth +0x28 goes up by one, entry depth at +4*depth) and
// returns raster (the whole register).
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00228400 {
PS2X_DECOMP(0x228400, RwRasterPushContext, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t raster = reg64(ctx, 4);
    const uint32_t setContext = g.ld32(rw_engine::stdFunc(rw_engine::kSetRasterContext));
    setReg(ctx, 2, setContext);
    setReg64(ctx, 5, raster);
    setReg64(ctx, 6, 0);
    call(rdram, ctx, runtime, setContext, {0});
    const bool ok = reg64(ctx, 2) != 0;
    const uint32_t moduleOffset = g.ld32(reg(ctx, 28) - 0x71D8u);
    setReg(ctx, 3, moduleOffset);
    if (!ok)
        return ret(ctx, 0);
    const uint32_t module = moduleOffset + rw_engine::kGlobals;
    const uint32_t depth = g.ld32(module + 0x28u) + 1u;
    g.st32(module + 0x28u, depth);
    g.st32(module + depth * 4u, static_cast<uint32_t>(raster));
    setReg64(ctx, 2, raster);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00228400

// ===== 0x228478 RwRasterRegisterPlugin (was 00228478_RwRasterRegisterPlugin.cpp) =====
// 0x228478 RwRasterRegisterPlugin(size, pluginID, constructCB, destructCB, copyCB) (RenderWare): adds a plugin to the
// raster plugin registry (0x5C0430) with 0x24E278 _rwPluginRegistryAddPlugin(registry, size, pluginID,
// constructCB, destructCB, copyCB). Returns the plugin's offset in the raster (or -1).
#include "ps2x_decomp.h"
namespace fn_00228478 {
PS2X_DECOMP(0x228478, RwRasterRegisterPlugin, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    // the five arguments move up one register to make room for the registry
    const uint64_t size = reg64(ctx, 4), pluginId = reg64(ctx, 5), construct = reg64(ctx, 6), destruct = reg64(ctx, 7),
                   copy = reg64(ctx, 8);
    setReg64(ctx, 4, 0x5C0430u);
    setReg64(ctx, 5, size);
    setReg64(ctx, 6, pluginId);
    setReg64(ctx, 7, construct);
    setReg64(ctx, 8, destruct);
    setReg64(ctx, 9, copy);
    call(rdram, ctx, runtime, 0x24E278u);
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_00228478

// ===== 0x2284C0 RwRasterLockPalette (was 002284c0_RwRasterLockPalette.cpp) =====
// 0x2284C0 RwRasterLockPalette(raster, lockMode) (RenderWare): the device's palette lock (stdFunc
// rwSTANDARDRASTERLOCKPALETTE)(&palette, raster, lockMode), palette a stack word (0x20-byte frame, not set first).
// Returns palette when that worked, else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002284c0 {
PS2X_DECOMP(0x2284C0, RwRasterLockPalette, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint32_t palette = stackFrame.at(0);
    const uint64_t raster = reg64(ctx, 4), lockMode = reg64(ctx, 5);
    const uint32_t lock = g.ld32(rw_engine::stdFunc(rw_engine::kRasterLockPalette));
    setReg64(ctx, 6, lockMode);
    setReg64(ctx, 5, raster);
    setReg(ctx, 4, palette);
    setReg(ctx, 2, lock);
    call(rdram, ctx, runtime, lock);
    ret(ctx, reg64(ctx, 2) != 0 ? g.ld32(palette) : 0);
}
} // namespace fn_002284c0

// ===== 0x2284F8 RwRasterPopContext (was 002284f8_RwRasterPopContext.cpp) =====
// 0x2284F8 RwRasterPopContext() (RenderWare): the raster module (globals at offset 0x6B3E98) keeps a stack of
// context rasters (depth at +0x28, entry i at +4*i). Pops one: depth -= 1, sets the device's raster context back
// to the entry below (stdFunc rwSTANDARDSETRASTERCONTEXT(NULL, that raster, 0)), and returns the popped raster when
// that worked, else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002284f8 {
PS2X_DECOMP(0x2284F8, RwRasterPopContext, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t module = g.ld32(0x6B3E98u) + rw_engine::kGlobals;
    const uint32_t depth = g.ld32(module + 0x28u);
    g.st32(module + 0x28u, depth - 1u);
    const uint32_t below = module + (depth - 1u) * 4u, top = module + depth * 4u;
    const uint32_t setContext = g.ld32(rw_engine::stdFunc(rw_engine::kSetRasterContext));
    const uint32_t popped = g.ld32(top);
    setReg(ctx, 8, rw_engine::kGlobals);
    setReg(ctx, 3, top);
    setReg(ctx, 2, setContext);
    call(rdram, ctx, runtime, setContext, {0, g.ld32(below), 0, below});
    ret(ctx, reg64(ctx, 2) != 0 ? popped : 0);
}
} // namespace fn_002284f8

// ===== 0x228568 RwRasterGetNumLevels (was 00228568_RwRasterGetNumLevels.cpp) =====
// 0x228568 RwRasterGetNumLevels(raster) (RenderWare): a raster without mipmaps (format flag 0x8000, the byte at
// +0x23 being the top of the format) has 1 level; otherwise asks the device (stdFunc
// rwSTANDARDRASTERGETMIPLEVELS)(&numLevels, raster, 0) and returns numLevels, or -1 if that failed.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00228568 {
PS2X_DECOMP(0x228568, RwRasterGetNumLevels, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t raster = arg(ctx, 0);
    const uint32_t numLevels = stackFrame.at(0);
    setReg(ctx, 3, 0x730000u);
    if (((g.ld8(raster + 0x23u) << 8) & 0x8000u) == 0)
        return ret(ctx, 1);
    const uint32_t getMipLevels = g.ld32(rw_engine::stdFunc(rw_engine::kRasterGetMipLevels));
    setReg(ctx, 2, getMipLevels);
    call(rdram, ctx, runtime, getMipLevels, {numLevels, raster, 0});
    const bool ok = reg64(ctx, 2) != 0;
    ret(ctx, ok ? g.ld32(numLevels) : 0xFFFFFFFFu);
}
} // namespace fn_00228568

// ===== 0x2285B8 RwRasterShowRaster (was 002285b8_RwRasterShowRaster.cpp) =====
// 0x2285B8 RwRasterShowRaster(raster, device, flags) (RenderWare): 0x24CE00(raster, device, flags) first, then the
// device's show-raster (stdFunc rwSTANDARDRASTERSHOWRASTER, read before that call)(raster, device, flags). Returns
// raster when that worked, else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002285b8 {
PS2X_DECOMP(0x2285B8, RwRasterShowRaster, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t raster = reg64(ctx, 4), device = reg64(ctx, 5), flags = reg64(ctx, 6);
    const uint32_t showRaster = g.ld32(rw_engine::stdFunc(rw_engine::kRasterShowRaster));
    setReg(ctx, 2, 0x730000u);
    call(rdram, ctx, runtime, 0x24CE00u);
    setReg64(ctx, 4, raster);
    setReg64(ctx, 5, device);
    setReg64(ctx, 6, flags);
    call(rdram, ctx, runtime, showRaster);
    setReg64(ctx, 2, reg64(ctx, 2) == 0 ? 0 : raster);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002285b8

// ===== 0x228620 RwRasterSubRaster (was 00228620_RwRasterSubRaster.cpp) =====
// 0x228620 RwRasterSubRaster(subRaster, raster, rect) (RenderWare): only for a raster made without its own pixels
// (privateFlags +0x21 bit 0x80), else returns NULL. Sets the sub raster's width/height (+0xC/+0x10) from the rect
// (w +8, h +0xC) and its offsets (+0x1C/+0x1E) to the raster's plus the rect's x/y (+0/+4), then asks the device
// (stdFunc rwSTANDARDRASTERSUBRASTER at 0x731040) with (subRaster, raster, 0). On success the sub raster's parent
// (+0) becomes the raster's parent and subRaster is returned; otherwise NULL.
#include "ps2x_decomp.h"
namespace fn_00228620 {
PS2X_DECOMP(0x228620, RwRasterSubRaster, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kSubRasterFunc = 0x731040u;
    const uint64_t subRaster = reg64(ctx, 4), raster = reg64(ctx, 5);
    const uint32_t sub = static_cast<uint32_t>(subRaster), r = static_cast<uint32_t>(raster), rect = arg(ctx, 2);
    setReg64(ctx, 8, reg64(ctx, 6));
    if ((g.ld8(sub + 0x21u) & 0x80u) == 0)
        return ret(ctx, 0);
    g.st32(sub + 0xCu, g.ld32(rect + 8u));
    g.st32(sub + 0x10u, g.ld32(rect + 0xCu));
    g.st16(sub + 0x1Cu, static_cast<uint16_t>(g.ld16(r + 0x1Cu) + g.ld16(rect)));
    g.st16(sub + 0x1Eu, static_cast<uint16_t>(g.ld16(r + 0x1Eu) + g.ld16(rect + 4u)));
    setReg64(ctx, 4, subRaster);
    setReg64(ctx, 5, raster);
    setReg64(ctx, 6, 0);
    setReg(ctx, 7, 0x730000u);
    call(rdram, ctx, runtime, g.ld32(kSubRasterFunc));
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    g.st32(sub, g.ld32(r));
    setReg64(ctx, 2, subRaster);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00228620

// ===== 0x2286C0 RasterCreate2286C0 (was 002286c0_RasterCreate2286C0.cpp) =====
// 0x2286C0 RasterCreate(width, height, depth, flags) (RenderWare RwRasterCreate): takes a raster from the free list
// at the engine globals offset *0x6B3E98 (+0x60; RwFreeListAlloc, hint 0x30407), fills width/height/depth
// (+0xC/+0x10/+0x14), clears the rest, makes it its own parent, and asks the device (engine +0x58)(0, raster,
// flags) to create it; on failure gives it back (RwFreeListFree) and returns NULL. Announces it
// (0x24E560(0x5C0430, raster)) and returns it.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002286c0 {
PS2X_DECOMP(0x2286C0, RasterCreate2286C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: callees see the same stack addresses
    const uint32_t width = arg(ctx, 0), height = arg(ctx, 1), depth = arg(ctx, 2), flags = arg(ctx, 3);
    const uint32_t freeList = g.ld32(g.ld32(0x6B3E98u) + rw_engine::kGlobals + 0x60u);
    const uint32_t raster = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc),
                                 {freeList, 0x30407u});
    if (raster == 0)
        return ret(ctx, 0);
    g.st32(raster + 0xCu, width);
    g.st32(raster + 0x10u, height);
    g.st32(raster + 0x14u, depth);
    g.st8(raster + 0x22u, 0);
    g.st8(raster + 0x21u, 0);
    g.st16(raster + 0x1Cu, 0);
    g.st16(raster + 0x1Eu, 0);
    g.st32(raster, raster);
    g.st32(raster + 4u, 0);
    g.st32(raster + 8u, 0);
    if (call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0x58u), {0, raster, flags}) == 0) {
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree),
             {g.ld32(g.ld32(0x6B3E98u) + rw_engine::kGlobals + 0x60u), raster});
        return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x24E560u, {0x5C0430u, raster});
    return ret(ctx, raster);
}
} // namespace fn_002286c0

// ===== 0x2287C8 QueryDeviceWord (was 002287c8_QueryDeviceWord.cpp) =====
// 0x2287C8 QueryDeviceWord(in, index, base): calls the device's standard function 15 (the word at 0x73104C) with
// (&out, in, base + (index & 0xFF) * 256) on a stack word, and returns out if the call succeeded, else 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002287c8 {
PS2X_DECOMP(0x2287C8, QueryDeviceWord, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint32_t shifted = (arg(ctx, 1) & 0xFF) << 8;
    setReg(ctx, 3, shifted);
    const uint32_t out = stackFrame.at(0);
    call(rdram, ctx, runtime, g.ld32(rw_engine::stdFunc(15)), {out, arg(ctx, 0), arg(ctx, 2) + shifted});
    const uint64_t ok = reg64(ctx, 2);
    ret(ctx, ok != 0 ? g.ld32(out) : 0);
}
} // namespace fn_002287c8

// ===== 0x228808 ReleaseEngineSlot228808 (was 00228808_ReleaseEngineSlot228808.cpp) =====
// 0x228808 ReleaseEngineSlot228808(x): unlinks the entry at +0x60 of the engine block 0x730FC8 + (the offset at 0x6B3E98) when
// there is one (0x24C418) and clears it; then counts down 0x6B3E9C; returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00228808 {
PS2X_DECOMP(0x228808, ReleaseEngineSlot228808, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    const uint32_t slot = g.ld32(0x6B3E98u) + rw_engine::kGlobals + 0x60u;
    const uint32_t entry = g.ld32(slot);
    setReg(ctx, 3, slot - 0x60u);
    setReg(ctx, 2, 0x730000u);
    if (entry != 0)
    {
        call(rdram, ctx, runtime, 0x24C418u, {entry});
        const uint32_t slot2 = g.ld32(0x6B3E98u) + rw_engine::kGlobals;
        g.st32(slot2 + 0x60u, 0);
    }
    const uint32_t count = g.ld32(0x6B3E9Cu) - 1u;
    g.st32(0x6B3E9Cu, count);
    setReg(ctx, 3, count);
    setReg(ctx, 1, 0x6B0000u);
    return ret(ctx, x);
}
} // namespace fn_00228808

// ===== 0x228888 OpenRasterPlugin228888 (was 00228888_OpenRasterPlugin228888.cpp) =====
// 0x228888 OpenRasterPlugin228888(instance, offset): an engine plugin's open callback. Keeps its offset at
// 0x6B3E98 and sets up its 0x64-byte block in the engine instance (0x730FC8 + offset): the 0x34 bytes from +0x2C
// cleared (0x3124F4 memset), +0 pointing at them, +0x28 / +0x30-+0x40 and byte +0x4C 0, byte +0x4D 0x80, and at
// +0x60 its free list (0x24C338 RwFreeListCreateAndPreallocateSpace: entries of the size at 0x5C0430, the count per
// block at gp - 0x7C3C, alignment 4, gp - 0x7C38 blocks preallocated in the space at 0x702DF8, flags 0x40407).
// With a list it counts the open (0x6B3E9C) and returns instance; else 0.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00228888 {
PS2X_DECOMP(0x228888, OpenRasterPlugin228888, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    static const uint32_t kSave[3] = {0x30, 0x20, 0x10}; // s0-s2
    for (int i = 0; i < 3; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    const uint32_t kInstance = 0x730FC8u, kCleared = kInstance + 0x2Cu;
    const uint64_t instance = reg64(ctx, 4);
    const uint32_t offset = reg(ctx, 5);
    g.st32(0x6B3E98u, offset);
    setReg64(ctx, 16, kCleared); // s0-s2 as the game keeps them (callees save them)
    setReg64(ctx, 17, kInstance);
    setReg64(ctx, 18, instance);
    call(rdram, ctx, runtime, 0x3124F4u, {offset + kCleared, 0u, 0x34u}); // memset
    const uint32_t at = g.ld32(0x6B3E98u);
    const uint32_t block = at + kInstance;
    setReg64(ctx, 16, sext(at + kCleared));
    g.st8(block + 0x4Du, 0x80);
    g.st32(block, at + kCleared);
    g.st32(block + 0x38u, 0);
    g.st32(block + 0x3Cu, 0);
    g.st32(block + 0x40u, 0);
    g.st32(block + 0x30u, 0);
    g.st32(block + 0x34u, 0);
    g.st8(block + 0x4Cu, 0);
    g.st32(block + 0x28u, 0);
    const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                               {g.ld32(0x5C0430u), g.ld32(gp - 0x7C3Cu), 4u, g.ld32(gp - 0x7C38u), 0x702DF8u, 0x40407u});
    g.st32(g.ld32(0x6B3E98u) + kInstance + 0x60u, list);
    uint64_t result = 0;
    if (list != 0)
    {
        g.st32(0x6B3E9Cu, g.ld32(0x6B3E9Cu) + 1u);
        result = instance;
    }
    for (int i = 0; i < 3; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00228888

// ===== 0x228978 AverageRampColor (was 00228978_AverageRampColor.cpp) =====
// 0x228978 AverageRampColor(ramp, from, to, row, out): the average RGBA colour (0..1 floats) of texels from..to
// (16.16 fixed point) of row (16.16, whole part used) of the ramp image {row stride +0x10, pixels +0x14, 4 bytes
// each}: the first and last texels weighted by how much of them is covered, the ones between by 1, the sum divided
// by the width (to - from). Same order of stores to out as the original. f0 = the average red.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_00228978 {
PS2X_DECOMP(0x228978, AverageRampColor, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ramp = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), out = arg(ctx, 4);
    const float k = fbits(0x3B808081u), fix = fbits(0x37800000u); // 1/255, 1/65536
    const int32_t first = static_cast<int32_t>(from) >> 16, last = static_cast<int32_t>(to) >> 16;
    const uint32_t rowOff = static_cast<uint32_t>(static_cast<int32_t>(arg(ctx, 3)) >> 16) * g.ld32(ramp + 0x10);
    uint32_t p = g.ld32(ramp + 0x14) + rowOff + (static_cast<uint32_t>(first) << 2);
    const float width = mul_s(cvtsw(static_cast<int32_t>(to - from)), fix);
    auto texel = [&](uint32_t at, float c[4])
    {
        for (uint32_t i = 0; i < 4; ++i)
            c[i] = mul_s(cvtsw(g.ld8(at + i)), k);
    };
    auto storeWeighted = [&](const float c[4], float w) // c * w; stores in the original's order (0, 3, 1, 2)
    {
        g.stf(out, mul_s(c[0], w));
        g.stf(out + 0xC, mul_s(c[3], w));
        g.stf(out + 4, mul_s(c[1], w));
        g.stf(out + 8, mul_s(c[2], w));
    };
    auto addTo = [&](const float c[4])
    {
        const float s0 = add_s(g.ldf(out), c[0]), s1 = add_s(g.ldf(out + 4), c[1]), s2 = add_s(g.ldf(out + 8), c[2]),
                    s3 = add_s(g.ldf(out + 0xC), c[3]);
        g.stf(out, s0);
        g.stf(out + 4, s1);
        g.stf(out + 8, s2);
        g.stf(out + 0xC, s3);
    };
    float c[4];
    uint32_t v0;
    for (uint32_t i = 0; i < 3; ++i) // the first texel: each byte read after the last store
    {
        c[i] = mul_s(cvtsw(g.ld8(p + i)), k);
        g.stf(out + i * 4, c[i]);
    }
    c[3] = mul_s(cvtsw(g.ld8(p + 3)), k);
    if (first == last)
    {
        v0 = g.ld8(p + 3);
        storeWeighted(c, width);
    }
    else
    {
        uint32_t pos = static_cast<uint32_t>(first + 1) << 16;
        storeWeighted(c, mul_s(cvtsw(static_cast<int32_t>(pos - from)), fix));
        p += 4;
        for (; (static_cast<int32_t>(pos) >> 16) != last; pos += 0x10000, p += 4)
        {
            texel(p, c);
            addTo(c);
        }
        texel(p, c);
        v0 = to - pos;
        const float w = mul_s(cvtsw(static_cast<int32_t>(v0)), fix);
        for (float &x : c)
            x = mul_s(x, w);
        addTo(c);
    }
    const float inv = div_s(1.0f, width);
    const float r = mul_s(g.ldf(out), inv), gg = mul_s(g.ldf(out + 4), inv), b = mul_s(g.ldf(out + 8), inv),
                a = mul_s(g.ldf(out + 0xC), inv);
    g.stf(out, r);
    g.stf(out + 4, gg);
    g.stf(out + 8, b);
    g.stf(out + 0xC, a);
    ctx->f[0] = r;
    setReg64(ctx, 2, sext(v0));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00228978

// ===== 0x228CD0 AverageRampArea228CD0 (was 00228cd0_AverageRampArea228CD0.cpp) =====
// 0x228CD0 AverageRampArea228CD0(ramp, from, to, rowFrom, rowTo, out): the average RGBA colour of the ramp image's
// texels from..to (16.16) over the rows rowFrom..rowTo (16.16). Each row's average comes from 0x228978; the first and
// last rows are weighted by how much of them is covered, the ones between by 1, and the sum is divided by the height
// (rowTo - rowFrom). When both ends are in the same row, that row's average is scaled by the height and then divided
// by it again, as in the game. f0 = the average red.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include <cstring>
namespace fn_00228cd0 {
PS2X_DECOMP(0x228CD0, AverageRampArea228CD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xB0);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[22], 16);
    g.stf(frame.at(0xA0), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[23], 16);
    g.stf(frame.at(0xA8), ctx->f[21]);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    const uint32_t ramp = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2);
    const uint32_t rowFrom = arg(ctx, 3), rowTo = arg(ctx, 4), out = arg(ctx, 5);
    const uint32_t temp = frame.at(0);
    const float fix = fbits(0x37800000u); // 1/65536
    const float height = mul_s(cvtsw(static_cast<int32_t>(rowTo - rowFrom)), fix);
    const int32_t lastRow = static_cast<int32_t>(rowTo) >> 16;

    auto scale = [&](uint32_t at, float w) // at[i] *= w
    {
        const float c0 = mul_s(g.ldf(at), w), c1 = mul_s(g.ldf(at + 4u), w);
        const float c2 = mul_s(g.ldf(at + 8u), w), c3 = mul_s(g.ldf(at + 0xCu), w);
        g.stf(at, c0);
        g.stf(at + 4u, c1);
        g.stf(at + 8u, c2);
        g.stf(at + 0xCu, c3);
    };
    auto addTemp = [&](bool tempFirst) // out[i] += temp[i]
    {
        for (uint32_t i = 0; i < 0x10u; i += 4u)
        {
            const float a = g.ldf(temp + i), b = g.ldf(out + i);
            g.stf(out + i, tempFirst ? add_s(a, b) : add_s(b, a));
        }
    };

    if ((static_cast<int32_t>(rowFrom) >> 16) == lastRow)
    {
        call(rdram, ctx, runtime, 0x228978u, {ramp, from, to, rowFrom, out});
        scale(out, height);
    }
    else
    {
        uint32_t row = static_cast<uint32_t>((static_cast<int32_t>(rowFrom) >> 16) + 1) << 16;
        call(rdram, ctx, runtime, 0x228978u, {ramp, from, to, rowFrom, out});
        scale(out, mul_s(cvtsw(static_cast<int32_t>(row - rowFrom)), fix));
        while ((static_cast<int32_t>(row) >> 16) != lastRow)
        {
            call(rdram, ctx, runtime, 0x228978u, {ramp, from, to, row, temp});
            addTemp(true);
            row += 0x10000u;
        }
        call(rdram, ctx, runtime, 0x228978u, {ramp, from, to, row, temp});
        scale(temp, mul_s(cvtsw(static_cast<int32_t>(rowTo - row)), fix));
        addTemp(false);
        setReg64(ctx, 2, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(rowTo - row))));
    }
    scale(out, div_s(fbits(0x3F800000u), height));
    ctx->f[0] = g.ldf(out);
    retVoid(ctx); // v0: 0x228978's when both ends are in one row, else rowTo minus the last row
}
} // namespace fn_00228cd0

// ===== 0x228F60 ResampleImage228F60 (was 00228f60_ResampleImage228F60.cpp) =====
// 0x228F60 ResampleImage228F60(dst, src): scales src into dst (32-bit pixels). The steps are src size / dst size in
// 16.16 fixed point (width +4, height +8); dst keeps flag bit 1 of src (+0). For every dst pixel 0x228CD0(src, x0,
// x1, y0, y1, rgba) averages the src box [x0, x1] x [y0, y1] into four floats, which become bytes as
// (int)(c * 255 + 0.5). Rows are at dst+0x14 with stride +0x10. Returns dst.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00228f60 {
PS2X_DECOMP(0x228F60, ResampleImage228F60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x100);
    std::memcpy(mem(rdram, frame.at(0xB0)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0xE0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0xD0)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0xC0)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));
    g.stf(frame.at(0xF8), ctx->f[21]);
    g.stf(frame.at(0xF0), ctx->f[20]);
    const float savedF20 = ctx->f[20], savedF21 = ctx->f[21];

    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const int32_t dstW = static_cast<int32_t>(g.ld32(dst + 4u));
    const int32_t dstH = static_cast<int32_t>(g.ld32(dst + 8u));
    const float fx = div_s(cvtsw(static_cast<int32_t>(g.ld32(src + 4u))), cvtsw(dstW));
    g.st32(dst, g.ld32(dst) | (g.ld32(src) & 2u));
    const float fy = div_s(cvtsw(static_cast<int32_t>(g.ld32(src + 8u))), cvtsw(dstH));
    const float fx16 = mul_s(fx, 65536.0f), fy16 = mul_s(fy, 65536.0f);
    const uint32_t stepX = static_cast<uint32_t>(cvtws(fx16));
    const uint32_t stepY = static_cast<uint32_t>(cvtws(fy16));
    g.st32(frame.at(0x10), stepY);
    ctx->f[0] = fy16;
    ctx->f[1] = std::bit_cast<float>(stepY);
    ctx->f[2] = std::bit_cast<float>(stepX);

    const uint32_t rgba = frame.at(0);
    uint32_t y0 = 0;
    for (int32_t row = 0; row < dstH; ++row)
    {
        const uint32_t y1 = y0 + g.ld32(frame.at(0x10));
        uint32_t out = g.ld32(dst + 0x14u) + g.ld32(dst + 0x10u) * static_cast<uint32_t>(row);
        if (dstW > 0)
        {
            ctx->f[21] = 255.0f;
            ctx->f[20] = 0.5f;
            uint32_t x0 = 0, x1 = stepX - 1u;
            for (int32_t n = dstW; n != 0; --n)
            {
                setReg(ctx, 8, y1 - 1u);
                setReg(ctx, 9, rgba);
                setReg64(ctx, 10, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(y0))));
                setReg64(ctx, 11, static_cast<uint64_t>(static_cast<int64_t>(dstW)));
                setReg64(ctx, 12, static_cast<uint64_t>(static_cast<int64_t>(dstH)));
                call(rdram, ctx, runtime, 0x228CD0u, {src, x0, x1, y0});
                for (uint32_t c = 0; c < 4; ++c)
                {
                    const float v = add_s(mul_s(g.ldf(rgba + 4u * c), 255.0f), 0.5f);
                    const int32_t b = cvtws(v);
                    g.st8(out + c, static_cast<uint8_t>(b));
                    ctx->f[0] = v;
                    ctx->f[1] = std::bit_cast<float>(b);
                }
                x1 += stepX;
                x0 += stepX;
                out += 4u;
            }
        }
        y0 = y1;
    }
    ctx->f[20] = savedF20;
    ctx->f[21] = savedF21;
    return ret(ctx, dst);
}
} // namespace fn_00228f60

// ===== 0x229160 ImageCreateResample229160 (was 00229160_ImageCreateResample229160.cpp) =====
// 0x229160 ImageCreateResample229160(src, width, height) (RenderWare RwImageCreateResample): makes a 32-bit image of
// width x height (0x226DB0 RwImageCreate + 0x226EC8 RwImageAllocatePixels) and resamples src into it (0x228F60).
// A src that isn't 32-bit is first converted into a 32-bit copy of its own size (0x227DF8), which is freed after
// (0x226FD8 RwImageFreePixels, 0x226E58 RwImageDestroy). Returns the new image, or NULL (anything made is freed).
#include "ps2x_decomp.h"
namespace fn_00229160 {
PS2X_DECOMP(0x229160, ImageCreateResample229160, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t src = arg(ctx, 0);
    const auto destroy = [&](uint32_t image) {
        call(rdram, ctx, runtime, 0x226FD8u, {image});
        call(rdram, ctx, runtime, 0x226E58u, {image});
    };
    const uint32_t image = call(rdram, ctx, runtime, 0x226DB0u, {arg(ctx, 1), arg(ctx, 2), 32u});
    if (image == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x226EC8u, {image}) == 0)
    {
        call(rdram, ctx, runtime, 0x226E58u, {image});
        return ret(ctx, 0);
    }
    setReg(ctx, 2, 32);
    setReg(ctx, 6, 32);
    if (g.ld32(src + 0xCu) == 32)
    {
        if (call(rdram, ctx, runtime, 0x228F60u, {image, src}) != 0)
            return ret(ctx, image);
        destroy(image);
        return ret(ctx, 0);
    }
    const uint32_t copy = call(rdram, ctx, runtime, 0x226DB0u, {g.ld32(src + 4u), g.ld32(src + 8u), 32u});
    if (copy == 0)
    {
        destroy(image);
        return ret(ctx, 0);
    }
    if (call(rdram, ctx, runtime, 0x226EC8u, {copy}) == 0)
    {
        call(rdram, ctx, runtime, 0x226E58u, {copy, src});
        destroy(image);
        return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x227DF8u, {copy, src});
    const bool ok = call(rdram, ctx, runtime, 0x228F60u, {image, copy}) != 0;
    destroy(copy);
    if (ok)
        return ret(ctx, image);
    destroy(image);
    return ret(ctx, 0);
}
} // namespace fn_00229160

// ===== 0x229278 FrameUpdateTree229278 (was 00229278_FrameUpdateTree229278.cpp) =====
// 0x229278 FrameUpdateTree229278(frame, flags) (RenderWare frame hierarchy update): for the frame and its siblings
// (+0x9C): flags |= the frame's dirty bits (+3); with bit 4 the world matrix (+0x50) is remade from the modelling
// matrix (+0x10) and the parent's world matrix (parent +4, +0x50; 0x24B670); each object on the frame's ring
// (+0x90, links 8 bytes into the object) has its sync callback (object +0x10) run; the dirty bits 0xC are cleared
// and the children (+0x98) are updated the same way with the flags.
#include "ps2x_decomp.h"
namespace fn_00229278 {
PS2X_DECOMP(0x229278, FrameUpdateTree229278, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    const uint32_t flagsIn = arg(ctx, 1);
    for (uint32_t f = arg(ctx, 0); f != 0; f = g.ld32(f + 0x9Cu))
    {
        const uint32_t flags = flagsIn | g.ld8(f + 3u);
        if ((flags & 4u) != 0)
            call(rdram, ctx, runtime, 0x24B670u, {f + 0x50u, f + 0x10u, g.ld32(f + 4u) + 0x50u});
        const uint32_t ring = f + 0x90u;
        for (uint32_t link = g.ld32(ring); link != ring; link = g.ld32(link))
            call(rdram, ctx, runtime, g.ld32(link - 8u + 0x10u), {link - 8u});
        const uint32_t cleared = g.ld8(f + 3u) & 0xF3u;
        g.st8(f + 3u, static_cast<uint8_t>(cleared));
        setReg(ctx, 2, cleared); // a NULL child returns this v0 untouched
        call(rdram, ctx, runtime, 0x229278u, {g.ld32(f + 0x98u), flags});
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00229278

// ===== 0x229340 FrameSyncObjectsHierarchy (was 00229340_FrameSyncObjectsHierarchy.cpp) =====
// 0x229340 FrameSyncObjectsHierarchy(frame) (RenderWare): for the frame and each of its siblings (+0x9C): calls the
// sync callback of every object attached to it (object list head frame+0x90, an object's link at object+8, its
// callback at object+0x10; next read after each call), clears the frame's bit 8 (rwFRAMEPRIVATESUBTREESYNCOBJ) in
// +3, then does the same for its children (+0x98).
#include "ps2x_decomp.h"
namespace fn_00229340 {
PS2X_DECOMP(0x229340, FrameSyncObjectsHierarchy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    for (uint32_t frame = arg(ctx, 0); frame != 0; frame = g.ld32(frame + 0x9Cu))
    {
        const uint32_t head = frame + 0x90u;
        for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link))
        {
            const uint32_t object = link - 8u;
            const uint32_t sync = g.ld32(object + 0x10u);
            setReg(ctx, 4, object);
            call(rdram, ctx, runtime, sync);
        }
        const uint8_t flags = g.ld8(frame + 3u) & 0xF7u;
        setReg(ctx, 2, flags);
        g.st8(frame + 3u, flags);
        call(rdram, ctx, runtime, 0x229340u, {g.ld32(frame + 0x98u)});
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00229340

// ===== 0x2293C8 FrameSyncDirty2293C8 (was 002293c8_FrameSyncDirty2293C8.cpp) =====
// 0x2293C8 FrameSyncDirty(frame): by the dirty flags in byte +3. Bit 0 (hierarchy dirty): when bit 2 is set too,
// first copies the modelling matrix (+0x10..+0x4F) over the LTM (+0x50); then calls every object's sync callback
// on the frame's object list (+0x90; object = link - 8, callback at object+0x10) and updates the children
// (0x229278(child +0x98, bit 2)). Otherwise just runs the callbacks and 0x229340(child +0x98). Keeps only the
// high nibble of the flags; returns it.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002293c8 {
PS2X_DECOMP(0x2293C8, FrameSyncDirty2293C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t frame = arg(ctx, 0);
    const uint32_t flags = g.ld8(frame + 3u);
    const uint32_t keepLtm = flags & 4u;
    const uint32_t head = frame + 0x90u;
    const auto syncObjects = [&] {
        for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link)) {
            const uint32_t object = link - 8u;
            call(rdram, ctx, runtime, g.ld32(object + 0x10u), {object});
        }
    };
    if (flags & 1u) {
        if (keepLtm != 0) {
            for (uint32_t i = 0; i < 0x40u; i += 0x10u)
                WRITE128((frame + 0x50u + i) & ~0xFu, READ128((frame + 0x10u + i) & ~0xFu));
        }
        syncObjects();
        call(rdram, ctx, runtime, 0x229278u, {g.ld32(frame + 0x98u), keepLtm});
    } else {
        syncObjects();
        call(rdram, ctx, runtime, 0x229340u, {g.ld32(frame + 0x98u)});
    }
    g.st8(frame + 3u, static_cast<uint8_t>(flags & 0xF0u));
    return ret(ctx, flags & 0xF0u);
}
} // namespace fn_002293c8

// ===== 0x2294C0 RwFrameSyncDirty (was 002294c0_RwFrameSyncDirty.cpp) =====
// 0x2294C0 _rwFrameSyncDirty() (RenderWare): brings every frame hierarchy on the dirty list (RwEngineInstance's
// dirtyFrameList at 0x731084; each frame's link is at +8) up to date with 0x2293C8, then empties the list. Returns
// TRUE (1).
#include "ps2x_decomp.h"
namespace fn_002294c0 {
PS2X_DECOMP(0x2294C0, RwFrameSyncDirty, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t dirtyList = 0x731084u;
    for (uint32_t link = g.ld32(dirtyList); link != dirtyList; link = g.ld32(link))
        call(rdram, ctx, runtime, 0x2293C8u, {link - 8});
    g.st32(dirtyList, dirtyList); // rwLinkListInitialize
    g.st32(dirtyList + 4, dirtyList);
    ret(ctx, 1);
}
} // namespace fn_002294c0

// ===== 0x229528 FrameSyncHierarchyLTM (was 00229528_FrameSyncHierarchyLTM.cpp) =====
// 0x229528 FrameSyncHierarchyLTM(frame, flags) (RenderWare, _rwFrameSyncHierarchyLTM): for the frame and each of
// its siblings (+0x9C), with flags = the caller's flags | the frame's own dirty flags (+3): if bit 4 (rwFRAMEPRIVATE
// SUBTREESYNCLTM) is set, rebuilds its LTM (+0x50) = modelling matrix (+0x10) times the parent's (+4) LTM through
// 0x24B670 and clears the bit; then does the same for its children (+0x98) with those flags. v0 is left as the
// game leaves it (the last flags byte read, or what the last call returned).
#include "ps2x_decomp.h"
namespace fn_00229528 {
PS2X_DECOMP(0x229528, FrameSyncHierarchyLTM, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t callerFlags = reg64(ctx, 5);
    for (uint32_t frame = arg(ctx, 0); frame != 0; frame = g.ld32(frame + 0x9Cu))
    {
        setReg(ctx, 2, g.ld8(frame + 3u));
        const uint64_t flags = callerFlags | reg64(ctx, 2);
        if (flags & 4u)
        {
            call(rdram, ctx, runtime, 0x24B670u, {frame + 0x50u, frame + 0x10u, g.ld32(frame + 4u) + 0x50u});
            g.st8(frame + 3u, g.ld8(frame + 3u) & 0xFBu);
        }
        setReg64(ctx, 5, flags);
        call(rdram, ctx, runtime, 0x229528u, {g.ld32(frame + 0x98u)});
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00229528

// ===== 0x2295B0 SyncFrameIfDirty (was 002295b0_SyncFrameIfDirty.cpp) =====
// 0x2295B0 SyncFrameIfDirty(frame): when flag 4 of the byte at +3 is set, copies the 64-byte matrix at +0x10 to +0x50
// (four quadwords); then 0x229528(the root at +0x98, the flags) and clears flags 1 and 4.
#include "ps2x_decomp.h"
namespace fn_002295b0 {
PS2X_DECOMP(0x2295B0, SyncFrameIfDirty, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t frame = arg(ctx, 0);
    const uint32_t flags = g.ld8(frame + 3u);
    if (flags & 4u)
    {
        // lq / sq through v0, v1, a0, a1 (the EE ignores the low 4 address bits); the registers keep the quadwords
        static const int kRegs[4] = {2, 3, 4, 5};
        for (int i = 0; i < 4; i++)
        {
            const uint32_t from = (frame + 0x10u + i * 0x10u) & ~0xFu, to = (frame + 0x50u + i * 0x10u) & ~0xFu;
            const uint64_t lo = g.ld64(from), hi = g.ld64(from + 8u);
            std::memcpy(reinterpret_cast<uint8_t *>(&ctx->r[kRegs[i]]), &lo, 8);
            std::memcpy(reinterpret_cast<uint8_t *>(&ctx->r[kRegs[i]]) + 8, &hi, 8);
        }
        for (int i = 0; i < 4; i++)
        {
            const uint32_t to = (frame + 0x50u + i * 0x10u) & ~0xFu;
            uint64_t lo, hi;
            std::memcpy(&lo, reinterpret_cast<uint8_t *>(&ctx->r[kRegs[i]]), 8);
            std::memcpy(&hi, reinterpret_cast<uint8_t *>(&ctx->r[kRegs[i]]) + 8, 8);
            g.st64(to, lo);
            g.st64(to + 8u, hi);
        }
    }
    setReg(ctx, 4, g.ld32(frame + 0x98u));
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x229528u);
    const uint32_t cleared = flags & 0xFAu;
    g.st8(frame + 3u, static_cast<uint8_t>(cleared));
    return ret(ctx, cleared);
}
} // namespace fn_002295b0
