// Hand-written game functions 0x25CAB8 to 0x25EE58 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x25CAB8 ForAllOnList2C
//   0x25CB40 ForAllInPointerArray10
//   0x25CBC8 RpWorldForAllWorldSectors
//   0x25CC68 RegisterPlugin5C1298
//   0x25CCB0 PrintTo5C1298
//   0x25CCF0 RegisterWorldPlugins
//   0x25CE50 OpenFreeListModule25CE50
//   0x25CF48 CloseFreeListModule25CF48
//   0x25CFF0 FreeOwnedBuffer
//   0x25D038 GrowWordArray25D038
//   0x25D100 CallSavedRenderCallback
//   0x25D148 ClearCurrentWorldAndCallHook
//   0x25D178 SyncAndNotify25D178
//   0x25D200 HookRenderCallbacks
//   0x25D260 CopyPlugin7A08
//   0x25D2B0 RestorePlugin7A08
//   0x25D308 EntryUnlinkAndFree
//   0x25D378 UnlinkAndFreeTie
//   0x25D400 DestroyAllInList64
//   0x25D458 AddAtomicToSectors
//   0x25D668 SectorRenderHook
//   0x25D6D0 HookSectorRender
//   0x25D708 ReturnA0_25D708
//   0x25D710 UnhookSectorRender
//   0x25D750 InitTieListSlot
//   0x25D780 CallPlugin7A00With25E578
//   0x25D7C0 ReturnA0_25D7C0
//   0x25D7C8 ForAllInList2C25D308
//   0x25D820 AddAtomicToSectors
//   0x25DA98 HookRenderCallback
//   0x25DAC0 CallPlugin79FCWith25E7F8
//   0x25DB00 PassTo25D7C8
//   0x25DB28 CollectVisibleSectors
//   0x25DD90 CallSwapped25E4B0
//   0x25DDC0 CallIfPlugin7A04Is
//   0x25DE08 CallSwapped25E7F8
//   0x25DE38 CallIfPlugin79FCIs
//   0x25DE80 CallSwapped25E440
//   0x25DEB0 CallIfPlugin7A08CIs
//   0x25DEF8 ForwardTo258CA8
//   0x25DF28 Set54From258E30
//   0x25DF70 Call259018On54
//   0x25DF90 Call25F3A8WithA2
//   0x25DFB0 CheckedCall25F538
//   0x25DFE0 Call25F7A8
//   0x25E000 Call25F820WithA2
//   0x25E020 CheckedCall25F9B0
//   0x25E050 Call25FC28
//   0x25E070 ForwardSectorTo258CA8
//   0x25E0B8 Set78From258E30
//   0x25E110 ReleaseSectorDataFor
//   0x25E140 RegisterWorldPlugins
//   0x25E440 AttachToCAtGp7A08
//   0x25E488 TakeFlagC
//   0x25E4B0 AttachTo0AtGp7A04
//   0x25E4F8 DestroyOwnerLists
//   0x25E558 GetPluginWord25E558
//   0x25E578 WorldAddClump25E578
//   0x25E668 WorldRemoveClump25E668
//   0x25E758 ForAllInPluginArray
//   0x25E7D8 GetPluginWord25E7D8
//   0x25E7F8 AddChild
//   0x25E898 UnlinkOwner34
//   0x25E8F8 GetAtGpOffset
//   0x25E908 CollectVisibleObjects25E908
//   0x25EA08 UpdateWorldIfFlag8
//   0x25EA78 WorldForAllWithStats25EA78
//   0x25EBA0 CollectFacingPlanes
//   0x25EC60 SetHighByte62
//   0x25EC78 SetLowByte62_25EC78
//   0x25EC98 GetByte62_25EC98
//   0x25ECA0 ForEachInClassMask25ECA0
//   0x25EDD0 ExecuteObjectPipeline
//   0x25EE28 SetSlotField40
//   0x25EE58 SetSlotField3C

// ===== 0x25CAB8 ForAllOnList2C (was 0025cab8_ForAllOnList2C.cpp) =====
// 0x25CAB8 ForAllOnList2C(object, callBack, data): calls callBack(entry, data) for each entry on the object's
// circular list (head object+0x2C, an entry's link at entry+0x20, next read before each call), stopping when it
// returns NULL. Returns object.
#include "ps2x_decomp.h"
namespace fn_0025cab8 {
PS2X_DECOMP(0x25CAB8, ForAllOnList2C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint64_t object = reg64(ctx, 4), callBack = reg64(ctx, 5), data = reg64(ctx, 6);
    const uint32_t head = static_cast<uint32_t>(object) + 0x2Cu;
    uint32_t link = g.ld32(head);
    while (link != head)
    {
        const uint32_t next = g.ld32(link);
        setReg(ctx, 4, link - 0x20u);
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
        if (reg64(ctx, 2) == 0)
            break;
        link = next;
    }
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025cab8

// ===== 0x25CB40 ForAllInPointerArray10 (was 0025cb40_ForAllInPointerArray10.cpp) =====
// 0x25CB40 ForAllInPointerArray10(object, callBack, data): calls callBack(entry, data) for each entry of the
// object's pointer array (array +0x10, count +0x14) in order, stopping when it returns NULL (the count is read
// once, the array pointer again for each entry). Returns object.
#include "ps2x_decomp.h"
namespace fn_0025cb40 {
PS2X_DECOMP(0x25CB40, ForAllInPointerArray10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint64_t object = reg64(ctx, 4), callBack = reg64(ctx, 5), data = reg64(ctx, 6);
    const uint32_t entries = static_cast<uint32_t>(object) + 0x10u;
    const int32_t count = static_cast<int32_t>(g.ld32(static_cast<uint32_t>(object) + 0x14u));
    for (int32_t i = 0; i < count; ++i)
    {
        setReg(ctx, 4, g.ld32(g.ld32(entries) + 4u * static_cast<uint32_t>(i)));
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
        if (reg64(ctx, 2) == 0)
            break;
    }
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025cb40

// ===== 0x25CBC8 RpWorldForAllWorldSectors (was 0025cbc8_RpWorldForAllWorldSectors.cpp) =====
// 0x25CBC8 RpWorldForAllWorldSectors(world, callBack, data) (RenderWare): walks the world's BSP tree from its root
// (+0x1C) depth first, left child (+8) before right (+0xC), keeping the right children still to visit on a small
// stack of words in its own stack frame (the game does not check its 0x100 bytes). A node whose type (+0) is
// negative is a sector: callBack(sector, data) is called for it, and NULL ends the walk. Returns world.
#include "ps2x_decomp.h"
namespace fn_0025cbc8 {
PS2X_DECOMP(0x25CBC8, RpWorldForAllWorldSectors, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x160); // the game's stack frame: callees see the same stack addresses
    const uint64_t world = reg64(ctx, 4), callBack = reg64(ctx, 5), data = reg64(ctx, 6);
    uint32_t top = stackFrame.at(0); // the last pushed right child; the stack starts one word above
    int32_t pending = 0;
    uint32_t node = g.ld32(static_cast<uint32_t>(world) + 0x1Cu);
    do
    {
        if (static_cast<int32_t>(g.ld32(node)) < 0)
        {
            setReg(ctx, 4, node);
            setReg64(ctx, 5, data);
            call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
            --pending;
            if (reg64(ctx, 2) == 0)
                break;
            node = g.ld32(top);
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
} // namespace fn_0025cbc8

// ===== 0x25CC68 RegisterPlugin5C1298 (was 0025cc68_RegisterPlugin5C1298.cpp) =====
// 0x25CC68 RegisterPlugin5C1298(size, pluginID, constructCB, destructCB, copyCB) (RenderWare): adds a plugin to the
// plugin registry at 0x5C1298 with 0x24E278 _rwPluginRegistryAddPlugin(registry, size, pluginID, constructCB,
// destructCB, copyCB). Returns the plugin's offset (or -1).
#include "ps2x_decomp.h"
namespace fn_0025cc68 {
PS2X_DECOMP(0x25CC68, RegisterPlugin5C1298, ps2x_decomp::Calls)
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
    setReg64(ctx, 4, 0x5C1298u);
    setReg64(ctx, 5, size);
    setReg64(ctx, 6, pluginId);
    setReg64(ctx, 7, construct);
    setReg64(ctx, 8, destruct);
    setReg64(ctx, 9, copy);
    call(rdram, ctx, runtime, 0x24E278u);
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_0025cc68

// ===== 0x25CCB0 PrintTo5C1298 (was 0025ccb0_PrintTo5C1298.cpp) =====
// 0x25CCB0 PrintTo5C1298(a, b, c, d): 0x24DB70(0x5C1298, a, b, c) (a / b / c moved up one register; d stays in t0).
#include "ps2x_decomp.h"
namespace fn_0025ccb0 {
PS2X_DECOMP(0x25CCB0, PrintTo5C1298, ps2x_decomp::Calls)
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
    setReg(ctx, 4, 0x5C1298u);
    call(rdram, ctx, runtime, 0x24DB70u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025ccb0

// ===== 0x25CCF0 RegisterWorldPlugins (was 0025ccf0_RegisterWorldPlugins.cpp) =====
// 0x25CCF0 RegisterWorldPlugins(): registers eight plugins with 0x225798(size, id, constructor, destructor):
// 0x501 (4 bytes), 0x502 (0x50), 0x503 (4), 0x504 (8), 0x505 (4), 0x50A (0), 0x507 (0xC) and 0x50B (0). When none
// of the results is negative (their or), 0x25E140, 0x255028 and 0x263590 run in turn while each returns non-zero.
// Returns 1 when all three did, otherwise 0. 0x20-byte frame: ra +0, s0 +0x10. Reached only through a pointer; its
// funcs2 entry 0x25CCE8 starts with two dead instructions of the function before.
#include "ps2x_decomp.h"
namespace fn_0025ccf0 {
PS2X_DECOMP(0x25CCF0, RegisterWorldPlugins, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x10u, s0[0]);
    g.st64(sp + 0x18u, s0[1]);
    g.st64(sp, reg64(ctx, 31));
    struct Plugin
    {
        uint32_t size, id, constructor, destructor;
    };
    static const Plugin plugins[8] = {
        {4u, 0x501u, 0x257B58u, 0x257BE8u},   {0x50u, 0x502u, 0x258758u, 0x258710u},
        {4u, 0x503u, 0x256090u, 0x2560B8u},   {8u, 0x504u, 0x254F40u, 0x254E60u},
        {4u, 0x505u, 0x2579B0u, 0x257918u},   {0u, 0x50Au, 0x25B738u, 0x25B758u},
        {0xCu, 0x507u, 0x25BFD8u, 0x25BF58u}, {0u, 0x50Bu, 0x2542E0u, 0x2542C0u},
    };
    uint64_t results = 0;
    for (const Plugin &p : plugins)
    {
        setReg(ctx, 4, p.size);
        setReg(ctx, 5, p.id);
        setReg(ctx, 6, p.constructor);
        setReg(ctx, 7, p.destructor);
        call(rdram, ctx, runtime, 0x225798u);
        results = &p == plugins ? reg64(ctx, 2) : results | reg64(ctx, 2);
        setReg64(ctx, 16, results);
    }
    uint64_t result = 0;
    if (static_cast<int64_t>(results) >= 0)
    {
        call(rdram, ctx, runtime, 0x25E140u);
        if (reg64(ctx, 2) != 0)
        {
            call(rdram, ctx, runtime, 0x255028u);
            if (reg64(ctx, 2) != 0)
            {
                call(rdram, ctx, runtime, 0x263590u);
                result = reg64(ctx, 2) != 0;
            }
        }
    }
    setReg64(ctx, 2, result);
    s0[0] = g.ld64(sp + 0x10u);
    s0[1] = g.ld64(sp + 0x18u);
    std::memcpy(&ctx->r[16], s0, sizeof s0);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_0025ccf0

// ===== 0x25CE50 OpenFreeListModule25CE50 (was 0025ce50_OpenFreeListModule25CE50.cpp) =====
// 0x25CE50 OpenFreeListModule25CE50(instance, offset): a module open callback: keeps offset at 0x6B3FE8 and makes
// the module's two free lists of 0x18-byte entries (RwFreeListCreateAndPreallocateSpace 0x24C338(0x18, the words at
// gp-0x79F8, 4, gp-0x79F4, 0x704360, 0x40507), then (0x18, gp-0x79F0, 4, gp-0x79EC, 0x704388, 0x40507)) into the
// module's words +0 / +4 at 0x730FC8 + offset. Without the first it returns 0; without the second the first is
// destroyed again (0x24C418) and cleared and it returns 0; with both the halfword at 0x730FD0 = 1, the module's +8 =
// 0, the open count at 0x6B3FEC grows and instance (all of a0) is returned.
// 0x30-byte frame: ra +0, s1 +0x10, s0 +0x20. Reached only through a pointer; its funcs2 entry 0x25CE40 starts with
// four dead instructions of the functions before.
#include "ps2x_decomp.h"
namespace fn_0025ce50 {
PS2X_DECOMP(0x25CE50, OpenFreeListModule25CE50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t instance = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    constexpr uint32_t kModules = 0x730FC8u;
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    g.st32(0x6B3FE8u, reg(ctx, 5));
    uint64_t saved[4]; // s0, s1
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x10u, saved[2]);
    g.st64(sp + 0x18u, saved[3]);
    g.st64(sp + 0x20u, saved[0]);
    g.st64(sp + 0x28u, saved[1]);
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 17, instance);
    const auto create = [&](uint32_t words, uint32_t name) {
        setReg(ctx, 4, 0x18u);
        setReg(ctx, 5, g.ld32(gp - words));
        setReg(ctx, 6, 4);
        setReg(ctx, 7, g.ld32(gp - words + 4u));
        setReg(ctx, 8, name);
        setReg(ctx, 9, 0x40507u);
        call(rdram, ctx, runtime, 0x24C338u);
        return reg(ctx, 2);
    };
    uint64_t result = 0;
    const uint32_t first = create(0x79F8u, 0x704360u);
    setReg(ctx, 16, kModules);
    g.st32(g.ld32(0x6B3FE8u) + kModules, first);
    if (first != 0)
    {
        const uint32_t second = create(0x79F0u, 0x704388u);
        const uint32_t module = g.ld32(0x6B3FE8u) + kModules;
        g.st32(module + 4u, second);
        if (second != 0)
        {
            const uint32_t opened = g.ld32(0x6B3FECu);
            g.st16(kModules + 8u, 1);
            g.st32(module + 8u, 0);
            g.st32(0x6B3FECu, opened + 1u);
            result = instance;
        }
        else
        {
            setReg(ctx, 4, g.ld32(module));
            call(rdram, ctx, runtime, 0x24C418u);
            g.st32(g.ld32(0x6B3FE8u) + kModules, 0);
        }
    }
    setReg64(ctx, 2, result);
    saved[0] = g.ld64(sp + 0x20u);
    saved[1] = g.ld64(sp + 0x28u);
    saved[2] = g.ld64(sp + 0x10u);
    saved[3] = g.ld64(sp + 0x18u);
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_0025ce50

// ===== 0x25CF48 CloseFreeListModule25CF48 (was 0025cf48_CloseFreeListModule25CF48.cpp) =====
// 0x25CF48 CloseFreeListModule25CF48(instance): a module close callback: the module's two free lists (the words +4
// then +0 at 0x730FC8 + the offset at 0x6B3FE8, read through gp-0x7088 for +0 when +4 was not set) are each destroyed (0x24C418) and cleared when set, and the open
// count at 0x6B3FEC drops by one. Returns instance (all of a0).
// 0x30-byte frame: ra +0, s1 +0x10, s0 +0x20. Reached only through a pointer.
#include "ps2x_decomp.h"
namespace fn_0025cf48 {
PS2X_DECOMP(0x25CF48, CloseFreeListModule25CF48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t instance = reg64(ctx, 4);
    constexpr uint32_t kModules = 0x730FC8u;
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    uint64_t saved[4]; // s0, s1
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x20u, saved[0]);
    g.st64(sp + 0x28u, saved[1]);
    g.st64(sp + 0x10u, saved[2]);
    g.st64(sp + 0x18u, saved[3]);
    g.st64(sp, reg64(ctx, 31));
    setReg(ctx, 16, kModules);
    setReg64(ctx, 17, instance);
    const uint32_t gp = reg(ctx, 28);
    const uint32_t second = g.ld32(g.ld32(0x6B3FE8u) + kModules + 4u);
    uint32_t offset = g.ld32(gp - 0x7088u); // (the same word in the game, gp-relative: used when there is no call)
    if (second != 0)
    {
        setReg(ctx, 4, second);
        call(rdram, ctx, runtime, 0x24C418u);
        g.st32(g.ld32(0x6B3FE8u) + kModules + 4u, 0);
        offset = g.ld32(0x6B3FE8u);
    }
    const uint32_t first = g.ld32(offset + kModules);
    if (first != 0)
    {
        setReg(ctx, 4, first);
        call(rdram, ctx, runtime, 0x24C418u);
        g.st32(g.ld32(0x6B3FE8u) + kModules, 0);
    }
    g.st32(0x6B3FECu, g.ld32(0x6B3FECu) - 1u);
    setReg64(ctx, 2, instance);
    saved[0] = g.ld64(sp + 0x20u);
    saved[1] = g.ld64(sp + 0x28u);
    saved[2] = g.ld64(sp + 0x10u);
    saved[3] = g.ld64(sp + 0x18u);
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_0025cf48

// ===== 0x25CFF0 FreeOwnedBuffer (was 0025cff0_FreeOwnedBuffer.cpp) =====
// 0x25CFF0 FreeOwnedBuffer(buf): if buf->data (+0) is set, frees it with RwFree; then clears data, +4 and +8.
// Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025cff0 {
PS2X_DECOMP(0x25CFF0, FreeOwnedBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t buf = arg(ctx, 0);
    const uint32_t data = g.ld32(buf);
    setReg(ctx, 4, data);
    setReg(ctx, 3, 0x730000u);
    if (data != 0)
    {
        const uint32_t rwFree = g.ld32(rw_engine::kFree);
        setReg(ctx, 2, rwFree);
        call(rdram, ctx, runtime, rwFree);
    }
    g.st32(buf + 8u, 0);
    g.st32(buf, 0);
    g.st32(buf + 4u, 0);
    ret(ctx, 1);
}
} // namespace fn_0025cff0

// ===== 0x25D038 GrowWordArray25D038 (was 0025d038_GrowWordArray25D038.cpp) =====
// 0x25D038 GrowWordArray(array, extra): array = {words (+0), count (+4)}. Resizes the word buffer to
// (count + extra)*4 bytes (RwRealloc when there is one, else RwMalloc; hint 0x1030507) and adds extra to count.
// Returns 1, or on out of memory reports error {2, 0x24A120(0x80000013, bytes)} via 0x24A068 and returns 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025d038 {
PS2X_DECOMP(0x25D038, GrowWordArray25D038, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t array = arg(ctx, 0);
    const uint32_t extra = reg(ctx, 5);
    const uint32_t bytes = (g.ld32(array + 4u) + extra) << 2;
    const uint32_t words = g.ld32(array);
    uint32_t grown;
    if (words != 0)
        grown = call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0x110u), {words, bytes, 0x1030507u}); // RwRealloc
    else
        grown = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {bytes, 0x1030507u});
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
    g.st32(array + 4u, g.ld32(array + 4u) + extra);
    return ret(ctx, 1);
}
} // namespace fn_0025d038

// ===== 0x25D100 CallSavedRenderCallback (was 0025d100_CallSavedRenderCallback.cpp) =====
// 0x25D100 CallSavedRenderCallback(obj): counts up the short at 0x730FD0, puts the word at +0xC of obj's plugin data
// (obj + the offset at gp - 0x7A08) at 0x730FCC, and returns the data's saved callback (+0x10)(obj, data, that word).
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025d100 {
PS2X_DECOMP(0x25D100, CallSavedRenderCallback, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t data = obj + g.ld32(reg(ctx, 28) - 0x7A08u);
    const uint32_t globals = rw_engine::kGlobals;
    const uint32_t count = g.ld16(globals + 8u) + 1u;
    const uint32_t word = g.ld32(data + 0xCu);
    g.st16(globals + 8u, static_cast<uint16_t>(count));
    g.st32(globals + 4u, word);
    const uint32_t fn = g.ld32(data + 0x10u);
    setReg(ctx, 3, globals);
    setReg(ctx, 5, data);
    setReg(ctx, 6, word);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025d100

// ===== 0x25D148 ClearCurrentWorldAndCallHook (was 0025d148_ClearCurrentWorldAndCallHook.cpp) =====
// 0x25D148 ClearCurrentWorldAndCallHook(object): clears the current world (0x730FCC), then calls the hook at +0x14
// of the object's plugin data (at the offset in gp-0x7A08) with the same arguments, returning what it returns.
#include "ps2x_decomp.h"
namespace fn_0025d148 {
PS2X_DECOMP(0x25D148, ClearCurrentWorldAndCallHook, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t data = arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x7A08u);
    g.st32(0x730FCCu, 0);
    setReg(ctx, 3, data);
    call(rdram, ctx, runtime, g.ld32(data + 0x14u));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025d148

// ===== 0x25D178 SyncAndNotify25D178 (was 0025d178_SyncAndNotify25D178.cpp) =====
// 0x25D178 SyncAndNotify25D178(obj): calls the function at +0x18 of obj's plugin data (offset at gp-0x7A08). If
// that returns 0, returns 0. Otherwise, when the plugin's +0xC object is set, calls 0x25DB28(that, obj) and then the
// device's standard function 22 (0x731068, read before the first call) with (0, 0, that +0xC == 1). Returns obj.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025d178 {
PS2X_DECOMP(0x25D178, SyncAndNotify25D178, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t data = static_cast<uint32_t>(obj) + g.ld32(reg(ctx, 28) - 0x7A08u);
    const uint32_t fn = g.ld32(data + 0x18);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    const uint32_t other = g.ld32(data + 0xC);
    setReg(ctx, 2, 0x730000);
    if (other != 0)
    {
        const uint32_t notify = g.ld32(rw_engine::stdFunc(22));
        call(rdram, ctx, runtime, 0x25DB28u, {other, static_cast<uint32_t>(obj)});
        call(rdram, ctx, runtime, notify, {0, 0, g.ld32(other + 0xC) == 1 ? 1u : 0u});
    }
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025d178

// ===== 0x25D200 HookRenderCallbacks (was 0025d200_HookRenderCallbacks.cpp) =====
// 0x25D200 HookRenderCallbacks(obj): saves obj's callbacks +0x18 / +0x1C / +0x10 in its plugin data (obj + the offset
// at gp - 0x7A08; at +0x10 / +0x14 / +0x18, the rest cleared) and puts 0x25D178 / 0x25D100 / 0x25D148 in at +0x10 /
// +0x18 / +0x1C; returns obj.
#include "ps2x_decomp.h"
namespace fn_0025d200 {
PS2X_DECOMP(0x25D200, HookRenderCallbacks, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t data = obj + g.ld32(reg(ctx, 28) - 0x7A08u);
    g.st32(data, 0);
    g.st32(data + 4u, 0);
    g.st32(data + 8u, 0);
    g.st32(data + 0x10u, g.ld32(obj + 0x18u));
    const uint32_t w1c = g.ld32(obj + 0x1Cu);
    g.st32(data + 0x14u, w1c);
    const uint32_t w10 = g.ld32(obj + 0x10u);
    g.st32(data + 0x18u, w10);
    g.st32(obj + 0x10u, 0x25D178u);
    g.st32(obj + 0x18u, 0x25D100u);
    g.st32(obj + 0x1Cu, 0x25D148u);
    g.st32(data + 0xCu, 0);
    setReg(ctx, 6, data);
    setReg(ctx, 8, 0x25D178u);
    setReg(ctx, 9, 0x25D100u);
    setReg(ctx, 7, 0x25D148u);
    setReg(ctx, 3, w10);
    setReg(ctx, 5, w1c);
    return ret(ctx, obj);
}
} // namespace fn_0025d200

// ===== 0x25D260 CopyPlugin7A08 (was 0025d260_CopyPlugin7A08.cpp) =====
// 0x25D260 CopyPlugin7A08(obj, src): clears the first three words of obj's plugin data (obj + the offset at
// gp - 0x7A08); when src's plugin data has a word at +0xC, 0x25E440(it, obj); returns obj.
#include "ps2x_decomp.h"
namespace fn_0025d260 {
PS2X_DECOMP(0x25D260, CopyPlugin7A08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x7A08u);
    const uint32_t data = obj + offset, srcData = arg(ctx, 1) + offset;
    g.st32(data + 8u, 0);
    g.st32(data, 0);
    g.st32(data + 4u, 0);
    const uint32_t word = g.ld32(srcData + 0xCu);
    setReg(ctx, 3, data);
    setReg(ctx, 5, srcData);
    setReg(ctx, 4, word);
    setReg(ctx, 2, obj);
    if (word != 0)
        call(rdram, ctx, runtime, 0x25E440u, {word, obj});
    return ret(ctx, obj);
}
} // namespace fn_0025d260

// ===== 0x25D2B0 RestorePlugin7A08 (was 0025d2b0_RestorePlugin7A08.cpp) =====
// 0x25D2B0 RestorePlugin7A08(obj): 0x25CFF0(obj's plugin data (obj + the offset at gp - 0x7A08)), then copies the
// data's +0x10 / +0x14 / +0x18 back to obj's +0x18 / +0x1C / +0x10; returns obj.
#include "ps2x_decomp.h"
namespace fn_0025d2b0 {
PS2X_DECOMP(0x25D2B0, RestorePlugin7A08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t data = obj + g.ld32(reg(ctx, 28) - 0x7A08u);
    call(rdram, ctx, runtime, 0x25CFF0u, {data});
    g.st32(obj + 0x18u, g.ld32(data + 0x10u));
    const uint32_t w14 = g.ld32(data + 0x14u);
    g.st32(obj + 0x1Cu, w14);
    const uint32_t w18 = g.ld32(data + 0x18u);
    g.st32(obj + 0x10u, w18);
    setReg(ctx, 3, w14);
    setReg(ctx, 4, w18);
    return ret(ctx, obj);
}
} // namespace fn_0025d2b0

// ===== 0x25D308 EntryUnlinkAndFree (was 0025d308_EntryUnlinkAndFree.cpp) =====
// 0x25D308 EntryUnlinkAndFree(entry): takes entry off its two lists (links at +0xC next / +0x10 prev and +0 next /
// +4 prev), then gives it back to the free list in the module's globals (offset at 0x6B3FE8, the list at +4) with
// RwFreeListFree. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025d308 {
PS2X_DECOMP(0x25D308, EntryUnlinkAndFree, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t entry = arg(ctx, 0);
    // each link read again just before its use, as the game does (a store can change them)
    g.st32(g.ld32(entry + 0x10u), g.ld32(entry + 0xCu));      // prev->next = next   (list at +0xC)
    g.st32(g.ld32(entry + 0xCu) + 4u, g.ld32(entry + 0x10u)); // next->prev = prev
    const uint32_t prev = g.ld32(entry + 4u);
    g.st32(prev, g.ld32(entry));                              // prev->next = next   (list at +0)
    const uint32_t next = g.ld32(entry);
    g.st32(next + 4u, g.ld32(entry + 4u));                    // next->prev = prev
    const uint32_t moduleGlobals = g.ld32(0x6B3FE8u) + rw_engine::kGlobals;
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 8, rw_engine::kGlobals);
    setReg(ctx, 7, next);
    setReg(ctx, 6, prev);
    setReg(ctx, 3, moduleGlobals);
    setReg(ctx, 2, freeListFree);
    call(rdram, ctx, runtime, freeListFree, {g.ld32(moduleGlobals + 4u), entry});
    ret(ctx, 1);
}
} // namespace fn_0025d308

// ===== 0x25D378 UnlinkAndFreeTie (was 0025d378_UnlinkAndFreeTie.cpp) =====
// 0x25D378 UnlinkAndFreeTie(tie): an entry that sits on two lists at once (link A at +0: next +0, prev +4; link B
// at +0xC: next +0xC, prev +0x10; owners at +8 and +0x14). If both owners are set, takes it off both lists and gives
// it back to its free list (the one at RwEngineInstance + the offset in 0x6B3FE8) through memoryFuncs freeListFree.
// Always returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025d378 {
PS2X_DECOMP(0x25D378, UnlinkAndFreeTie, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kFreeListOffset = 0x6B3FE8u;
    const uint64_t tie = reg64(ctx, 4);
    const uint32_t t = static_cast<uint32_t>(tie);
    setReg64(ctx, 8, tie);
    if (g.ld32(t + 8u) != 0)
    {
        if (g.ld32(t + 0x14u) != 0)
        {
            g.st32(g.ld32(t + 0x10u), g.ld32(t + 0xCu));
            g.st32(g.ld32(t + 0xCu) + 4u, g.ld32(t + 0x10u));
            g.st32(g.ld32(t + 4u), g.ld32(t));
            g.st32(g.ld32(t) + 4u, g.ld32(t + 4u));
            const uint32_t freeList = g.ld32(rw_engine::kGlobals + g.ld32(kFreeListOffset));
            call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree),
                 {freeList, static_cast<uint32_t>(tie), g.ld32(t), rw_engine::kGlobals});
        }
        else
            setReg(ctx, 7, 0x730000u);
    }
    return ret(ctx, 1);
}
} // namespace fn_0025d378

// ===== 0x25D400 DestroyAllInList64 (was 0025d400_DestroyAllInList64.cpp) =====
// 0x25D400 DestroyAllInList64(owner): walks the circular list whose head is at owner+0x64 and destroys each entry
// (0x25D378 on the entry, whose link is at +0xC), reading the next link before each call.
#include "ps2x_decomp.h"
namespace fn_0025d400 {
PS2X_DECOMP(0x25D400, DestroyAllInList64, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t head = arg(ctx, 0) + 0x64u;
    uint32_t link = g.ld32(head);
    while (link != head)
    {
        const uint32_t next = g.ld32(link);
        call(rdram, ctx, runtime, 0x25D378u, {link - 0xCu});
        link = next;
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025d400

// ===== 0x25D458 AddAtomicToSectors (was 0025d458_AddAtomicToSectors.cpp) =====
// 0x25D458 AddAtomicToSectors(world, atomic): ties an atomic into every world sector its bounding sphere touches.
// The sphere (0x254CF0(atomic): centre +0, radius +0xC) gives a box min = centre - r (sp+0x100), max = centre + r
// (sp+0x110). The world's BSP (root world+0x1C; plane node: axis byte offset +0 (>= 0), left +8, right +0xC, left
// value +0x10, right value +0x14; sector: +0 < 0) is walked with a stack at sp: left when min[axis] < left value,
// right when right value < max[axis] (both: right pushed). Each sector reached gets a tie from the free list chosen
// by the word 0x6B3FE8 in the engine (0x730FC8, alloc +0x118, tag 0x30507): {sector list links +0 / +4 (sector+0x38),
// atomic +8, atomic list links +0xC / +0x10 (atomic+0x64), sector +0x14}, pushed on both lists.
// 0x1B0-byte frame: the node stack at +0, the box at +0x100 / +0x110, ra at +0x120, s7..s0 at +0x130..+0x1A0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_0025d458 {
PS2X_DECOMP(0x25D458, AddAtomicToSectors, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t world = arg(ctx, 0);
    const uint64_t atomic64 = reg64(ctx, 5);
    const uint32_t atomic = static_cast<uint32_t>(atomic64);
    Frame f(ctx, 0x1B0);
    const uint32_t sp = f.at(0);
    uint64_t s[16];
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x1A0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x1A8u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x120u), ra);
    setReg64(ctx, 18, atomic64);
    setReg(ctx, 19, 0);
    setReg(ctx, 23, atomic + 0x64u);
    setReg64(ctx, 4, atomic64);
    call(rdram, ctx, runtime, 0x254CF0u);
    const uint32_t sphere = reg(ctx, 2);
    const uint32_t boxMin = sp + 0x100u, boxMax = sp + 0x110u;
    // the centre, copied twice with unaligned loads (bytes)
    uint64_t xy = 0;
    for (uint32_t b = 0; b < 8; ++b)
        xy |= static_cast<uint64_t>(g.ld8(sphere + b)) << (8u * b);
    const uint32_t z = g.ld32(sphere + 8u);
    g.st64(boxMin, xy);
    g.st32(boxMin + 8u, z);
    g.st64(boxMax, xy);
    g.st32(boxMax + 8u, z);
    setReg64(ctx, 7, xy);
    setReg(ctx, 4, z);
    float fr[6];
    for (int k = 0; k < 3; ++k)
    {
        fr[k] = sub_s(g.ldf(boxMin + 4u * k), g.ldf(sphere + 0xCu));
        fr[3 + k] = add_s(g.ldf(boxMax + 4u * k), g.ldf(sphere + 0xCu));
    }
    // (the original stores each one as it goes; the radius is re-read every time)
    for (int k = 0; k < 3; ++k)
    {
        g.stf(boxMin + 4u * k, fr[k]);
        g.stf(boxMax + 4u * k, fr[3 + k]);
    }
    ctx->f[0] = g.ldf(sphere + 0xCu);
    for (int k = 1; k < 6; ++k)
        ctx->f[k] = fr[k];
    ctx->f[0] = g.ldf(sphere + 0xCu);
    setReg(ctx, 3, kEngine);
    setReg(ctx, 21, kEngine);
    setReg(ctx, 20, boxMax);
    setReg(ctx, 22, boxMin);
    uint32_t node = g.ld32(world + 0x1Cu);
    uint32_t top = sp;   // s1: the stack pointer (the slot last pushed)
    int32_t depth = 0;   // s3: entries on it, -1 when done
    do
    {
        const int32_t axis = static_cast<int32_t>(g.ld32(node));
        setReg(ctx, 5, 0x30507u);
        setReg(ctx, 4, node);
        setReg(ctx, 3, boxMin + static_cast<uint32_t>(axis));
        setReg(ctx, 2, static_cast<uint32_t>(axis));
        if (axis < 0)
        {
            // a sector: tie it
            --depth;
            const uint32_t freeList = g.ld32(g.ld32(0x6B3FE8u) + kEngine);
            setReg(ctx, 3, g.ld32(0x6B3FE8u) + kEngine);
            call(rdram, ctx, runtime, g.ld32(kEngine + 0x118u), {freeList, 0x30507u});
            const uint32_t tie = reg(ctx, 2);
            g.st32(tie + 0x14u, node);
            g.st32(tie + 8u, atomic);
            const uint32_t sectorHead = g.ld32(node + 0x38u);
            g.st32(tie + 4u, node + 0x38u);
            g.st32(tie, sectorHead);
            g.st32(g.ld32(node + 0x38u) + 4u, tie);
            g.st32(node + 0x38u, tie);
            const uint32_t atomicHead = g.ld32(atomic + 0x64u);
            g.st32(tie + 0x10u, atomic + 0x64u);
            g.st32(tie + 0xCu, atomicHead);
            const uint32_t head2 = g.ld32(atomic + 0x64u);
            g.st32(head2 + 4u, tie + 0xCu);
            g.st32(atomic + 0x64u, tie + 0xCu);
            setReg(ctx, 2, head2);
            setReg(ctx, 3, atomicHead);
            setReg(ctx, 4, sectorHead);
            setReg(ctx, 5, tie + 0xCu);
            node = g.ld32(top);
        }
        else
        {
            const float lo = g.ldf(boxMin + static_cast<uint32_t>(axis));
            const float leftValue = g.ldf(node + 0x10u);
            ctx->f[1] = lo;
            ctx->f[0] = leftValue;
            setReg(ctx, 2, boxMax + static_cast<uint32_t>(axis));
            if (lt_s(lo, leftValue))
            {
                const float rightValue = g.ldf(node + 0x14u);
                const float hi = g.ldf(boxMax + g.ld32(node));
                ctx->f[1] = rightValue;
                ctx->f[0] = hi;
                setReg(ctx, 2, boxMax + g.ld32(node));
                const uint32_t right = g.ld32(node + 0xCu);
                const uint32_t left = g.ld32(node + 8u);
                if (lt_s(rightValue, hi))
                {
                    setReg(ctx, 2, right);
                    top += 4u;
                    ++depth;
                    g.st32(top, right);
                    node = left;
                    setReg(ctx, 17, top);
                    setReg(ctx, 19, static_cast<uint32_t>(depth));
                    setReg(ctx, 16, node);
                    continue; // (the depth test below still runs: depth >= 0 here)
                }
                node = left;
            }
            else
            {
                const float hi = g.ldf(boxMax + static_cast<uint32_t>(axis));
                const float rightValue = g.ldf(node + 0x14u);
                ctx->f[1] = hi;
                ctx->f[0] = rightValue;
                if (lt_s(rightValue, hi))
                    node = g.ld32(node + 0xCu);
                else
                {
                    node = g.ld32(top);
                    --depth;
                    top -= 4u;
                }
            }
            setReg(ctx, 17, top);
            setReg(ctx, 19, static_cast<uint32_t>(depth));
            setReg(ctx, 16, node);
            continue;
        }
        top -= 4u;
        setReg(ctx, 17, top);
        setReg(ctx, 19, static_cast<uint32_t>(depth));
        setReg(ctx, 16, node);
    } while (depth >= 0);
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_0025d458

// ===== 0x25D668 SectorRenderHook (was 0025d668_SectorRenderHook.cpp) =====
// 0x25D668 SectorRenderHook(obj): the render hook 0x25D6D0 puts in: calls the saved callback (+4 of obj's plugin data,
// obj + the offset at gp - 0x7A04) with the arguments as given; NULL when that gives 0; else, when the data's first
// word is set, 0x25D400(obj) and 0x25D458(that word, obj); returns obj.
#include "ps2x_decomp.h"
namespace fn_0025d668 {
PS2X_DECOMP(0x25D668, SectorRenderHook, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t data = obj + g.ld32(reg(ctx, 28) - 0x7A04u);
    const uint32_t fn = g.ld32(data + 4u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    const uint32_t word = g.ld32(data);
    if (word == 0)
        return ret(ctx, obj);
    call(rdram, ctx, runtime, 0x25D400u, {obj});
    call(rdram, ctx, runtime, 0x25D458u, {word, obj});
    return ret(ctx, obj);
}
} // namespace fn_0025d668

// ===== 0x25D6D0 HookSectorRender (was 0025d6d0_HookSectorRender.cpp) =====
// 0x25D6D0 HookSectorRender(obj): clears obj's plugin word (at obj + the offset at gp - 0x7A04), saves the callback
// at +0x10 there (+4) and puts 0x25D668 in its place; +0x60 = the short at 0x730FD0 - 1; returns obj.
#include "ps2x_decomp.h"
namespace fn_0025d6d0 {
PS2X_DECOMP(0x25D6D0, HookSectorRender, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t data = obj + g.ld32(reg(ctx, 28) - 0x7A04u);
    g.st32(data, 0);
    const uint32_t count = (g.ld16(0x730FD0u) - 1u);
    const uint32_t callback = g.ld32(obj + 0x10u);
    g.st16(obj + 0x60u, static_cast<uint16_t>(count));
    g.st32(data + 4u, callback);
    g.st32(obj + 0x10u, 0x25D668u);
    setReg(ctx, 5, data);
    setReg(ctx, 8, 0x730000u);
    setReg(ctx, 6, 0x25D668u);
    setReg(ctx, 3, count);
    setReg(ctx, 7, callback);
    return ret(ctx, obj);
}
} // namespace fn_0025d6d0

// ===== 0x25D708 ReturnA0_25D708 (was 0025d708_ReturnA0_25D708.cpp) =====
// 0x25D708 ReturnA0_25D708(a0): returns a0 (the whole register). The instructions before it are dead.
#include "ps2x_decomp.h"
namespace fn_0025d708 {
PS2X_DECOMP(0x25D708, ReturnA0_25D708, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_0025d708

// ===== 0x25D710 UnhookSectorRender (was 0025d710_UnhookSectorRender.cpp) =====
// 0x25D710 UnhookSectorRender(obj): 0x25D400(obj), then puts back the callback that 0x25D6D0 saved in obj's plugin
// data (+4 of obj + the offset at gp - 0x7A04) at +0x10; returns obj.
#include "ps2x_decomp.h"
namespace fn_0025d710 {
PS2X_DECOMP(0x25D710, UnhookSectorRender, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t data = obj + g.ld32(reg(ctx, 28) - 0x7A04u);
    call(rdram, ctx, runtime, 0x25D400u);
    const uint32_t callback = g.ld32(data + 4u);
    g.st32(obj + 0x10u, callback);
    setReg(ctx, 3, callback);
    return ret(ctx, obj);
}
} // namespace fn_0025d710

// ===== 0x25D750 InitTieListSlot (was 0025d750_InitTieListSlot.cpp) =====
// 0x25D750 InitTieListSlot(object): in the object's plugin data (at the offset in gp-0x7A00) clears +0 and sets +4
// to the word at +8 of the tie module (RwEngineInstance + the offset in 0x6B3FE8). Returns object.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025d750 {
PS2X_DECOMP(0x25D750, InitTieListSlot, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    const uint32_t data = static_cast<uint32_t>(object) + g.ld32(reg(ctx, 28) - 0x7A00u);
    g.st32(data, 0);
    const uint32_t module = g.ld32(0x6B3FE8u) + rw_engine::kGlobals;
    const uint32_t value = g.ld32(module + 8u);
    g.st32(data + 4u, value);
    setReg(ctx, 4, data);
    setReg(ctx, 6, rw_engine::kGlobals);
    setReg(ctx, 3, module);
    setReg(ctx, 5, value);
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025d750

// ===== 0x25D780 CallPlugin7A00With25E578 (was 0025d780_CallPlugin7A00With25E578.cpp) =====
// 0x25D780 CallPlugin7A00With25E578(obj, base): 0x25E578(the word at base + the offset at gp - 0x7A00, obj) when that word is set; returns obj.
#include "ps2x_decomp.h"
namespace fn_0025d780 {
PS2X_DECOMP(0x25D780, CallPlugin7A00With25E578, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t at = arg(ctx, 1) + g.ld32(reg(ctx, 28) - 0x7A00u);
    const uint32_t value = g.ld32(at);
    setReg(ctx, 5, at);
    setReg(ctx, 4, value);
    setReg(ctx, 2, obj);
    if (value != 0)
        call(rdram, ctx, runtime, 0x25E578u, {value, obj});
    return ret(ctx, obj);
}
} // namespace fn_0025d780

// ===== 0x25D7C0 ReturnA0_25D7C0 (was 0025d7c0_ReturnA0_25D7C0.cpp) =====
// 0x25D7C0 ReturnA0_25D7C0(a0): returns a0 (the whole register). The instructions before it are dead.
#include "ps2x_decomp.h"
namespace fn_0025d7c0 {
PS2X_DECOMP(0x25D7C0, ReturnA0_25D7C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_0025d7c0

// ===== 0x25D7C8 ForAllInList2C25D308 (was 0025d7c8_ForAllInList2C25D308.cpp) =====
// 0x25D7C8 ForAllInList2C25D308(obj): 0x25D308(entry) for each entry of the list at obj+0x2C (links at entry + 0xC;
// the next link is read before the call). v0 is whatever the last call left.
#include "ps2x_decomp.h"
namespace fn_0025d7c8 {
PS2X_DECOMP(0x25D7C8, ForAllInList2C25D308, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t head = arg(ctx, 0) + 0x2Cu;
    uint32_t link = g.ld32(head);
    if (link == head)
    {
        ctx->pc = reg(ctx, 31);
        return;
    }
    do
    {
        const uint32_t entry = link - 0xCu;
        link = g.ld32(link);
        call(rdram, ctx, runtime, 0x25D308u, {entry});
    } while (link != head);
    setReg(ctx, 4, link - 0xCu);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025d7c8

// ===== 0x25D820 AddAtomicToSectors (was 0025d820_AddAtomicToSectors.cpp) =====
// 0x25D820 AddAtomicToSectors(atomic): links atomic into every world sector its bounding cube touches. With the
// plugin data at atomic + (word gp-0x79FC): its +4 callback runs first (the arguments as they came); 0 from it reports
// error 0x80000016 (0x24A120, then 0x24A068 with {2, that} on the frame). Nothing more is done when byte atomic +1 is
// below 0x80, without a world (data +0) or without a frame (atomic +4).
// Otherwise 0x25D7C8(atomic), the frame's matrix (0x226528) gives the position, and with r = atomic +0x14 the cube
// pos - r (frame +0x100) .. pos + r (+0x110) walks the world's tree from its root (world +0x1C) with a node stack on
// the frame: a plane node (type >= 0, the axis offset) at +0x10 / +0x14 goes left (+8) when the cube's min is below
// +0x10 and right (+0xC) when +0x14 is below its max (both: right pushed); neither pops. A sector (type < 0) gets a
// link from the free list at (word 0x6B3FE8) + 0x730FC8 +4 (the allocator at 0x7310E0, hint 0x30507): {+0 / +4 into
// the sector's list at +0x40, +8 atomic, +0xC / +0x10 into atomic's list at +0x2C, +0x14 the sector}, then the stack is
// popped. The walk ends when the stack runs out.
// Returns atomic. 0x1D0-byte frame: the stack +0, the cube +0x100 / +0x110, ra +0x120, fp +0x130, s7..s0
// +0x140..+0x1B0, f20 +0x1C0. Reached only through a pointer.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_0025d820 {
PS2X_DECOMP(0x25D820, AddAtomicToSectors, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t atomicReg = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x1D0);
    const uint32_t sp = f.at(0);
    uint64_t saved[16]; // s0-s7
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    uint64_t fp[2];
    std::memcpy(fp, &ctx->r[30], sizeof fp);
    const uint32_t slotOf[8] = {0x1B0u, 0x1A0u, 0x190u, 0x180u, 0x170u, 0x160u, 0x150u, 0x140u}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x130u, fp[0]);
    g.st64(sp + 0x138u, fp[1]);
    g.st64(sp + 0x120u, reg64(ctx, 31));
    g.stf(sp + 0x1C0u, ctx->f[20]);
    const uint32_t atomic = static_cast<uint32_t>(atomicReg);
    const uint32_t data = atomic + g.ld32(gp - 0x79FCu);
    const auto finish = [&]() {
        setReg64(ctx, 2, atomicReg);
        for (int i = 0; i < 8; ++i)
        {
            saved[2 * i] = g.ld64(sp + slotOf[i]);
            saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
        }
        std::memcpy(&ctx->r[16], saved, sizeof saved);
        fp[0] = g.ld64(sp + 0x130u);
        fp[1] = g.ld64(sp + 0x138u);
        std::memcpy(&ctx->r[30], fp, sizeof fp);
        setReg64(ctx, 31, g.ld64(sp + 0x120u));
        ctx->f[20] = g.ldf(sp + 0x1C0u);
        retVoid(ctx);
    };
    call(rdram, ctx, runtime, g.ld32(data + 4u));
    if (reg64(ctx, 2) == 0)
    {
        setReg(ctx, 4, 0x80000016u);
        g.st32(sp, 2);
        call(rdram, ctx, runtime, 0x24A120u);
        g.st32(sp + 4u, reg(ctx, 2));
        setReg64(ctx, 4, reg64(ctx, 29));
        call(rdram, ctx, runtime, 0x24A068u);
        return finish();
    }
    if (g.ld8(atomic + 1u) < 0x80u)
        return finish();
    const uint32_t world = g.ld32(data);
    if (world == 0)
        return finish();
    const uint32_t frame = g.ld32(atomic + 4u);
    if (frame == 0)
        return finish();
    const float r = g.ldf(atomic + 0x14u);
    ctx->f[20] = r;
    setReg64(ctx, 4, atomicReg);
    call(rdram, ctx, runtime, 0x25D7C8u);
    setReg(ctx, 4, frame);
    call(rdram, ctx, runtime, 0x226528u);
    const uint32_t matrix = reg(ctx, 2);
    const uint32_t lo = sp + 0x100u, hi = sp + 0x110u;
    uint8_t pos[12];
    for (uint32_t i = 0; i < 12u; ++i)
        pos[i] = g.ld8(matrix + 0x30u + i);
    for (uint32_t i = 0; i < 12u; ++i)
        g.st8(lo + i, pos[i]);
    for (uint32_t i = 0; i < 12u; ++i)
        pos[i] = g.ld8(lo + i);
    for (uint32_t i = 0; i < 12u; ++i)
        g.st8(hi + i, pos[i]);
    {
        const float hx = add_s(g.ldf(hi), r), hy = add_s(g.ldf(hi + 4u), r), hz = add_s(g.ldf(hi + 8u), r);
        const float lx = sub_s(g.ldf(lo), r), ly = sub_s(g.ldf(lo + 4u), r), lz = sub_s(g.ldf(lo + 8u), r);
        g.stf(hi, hx);
        g.stf(hi + 4u, hy);
        g.stf(hi + 8u, hz);
        g.stf(lo, lx);
        g.stf(lo + 4u, ly);
        g.stf(lo + 8u, lz);
        ctx->f[0] = lz;
    }
    const uint32_t links = 0x730FC8u;
    uint32_t node = g.ld32(world + 0x1Cu), top = sp;
    int32_t depth = 0;
    uint32_t type = g.ld32(node);
    for (;;)
    {
        if (static_cast<int32_t>(type) >= 0)
        {
            const float plane = g.ldf(node + 0x10u), low = g.ldf(lo + type);
            ctx->f[0] = low;
            if (lt_s(low, plane))
            {
                const uint32_t axis = g.ld32(node);
                const float plane2 = g.ldf(node + 0x14u), high = g.ldf(hi + axis);
                ctx->f[0] = high;
                const uint32_t left = g.ld32(node + 8u);
                if (lt_s(plane2, high))
                {
                    const uint32_t right = g.ld32(node + 0xCu);
                    top += 4u;
                    ++depth;
                    g.st32(top, right);
                }
                node = left;
            }
            else
            {
                const float plane2 = g.ldf(node + 0x14u), high = g.ldf(hi + type);
                ctx->f[0] = high;
                if (lt_s(plane2, high))
                    node = g.ld32(node + 0xCu);
                else
                {
                    node = g.ld32(top);
                    --depth;
                    top -= 4u;
                }
            }
        }
        else
        {
            --depth;
            const uint32_t list = g.ld32(0x6B3FE8u) + links;
            setReg(ctx, 4, g.ld32(list + 4u));
            setReg(ctx, 5, 0x30507u);
            call(rdram, ctx, runtime, g.ld32(links + 0x118u));
            const uint32_t link = reg(ctx, 2);
            g.st32(link + 0x14u, node);
            g.st32(link + 8u, atomic);
            const uint32_t head = g.ld32(node + 0x40u);
            g.st32(link + 4u, node + 0x40u);
            g.st32(link, head);
            g.st32(g.ld32(node + 0x40u) + 4u, link);
            g.st32(node + 0x40u, link);
            const uint32_t mine = g.ld32(atomic + 0x2Cu);
            g.st32(link + 0x10u, atomic + 0x2Cu);
            g.st32(link + 0xCu, mine);
            g.st32(g.ld32(atomic + 0x2Cu) + 4u, link + 0xCu);
            g.st32(atomic + 0x2Cu, link + 0xCu);
            node = g.ld32(top);
            top -= 4u;
        }
        if (depth < 0)
            break;
        type = g.ld32(node);
    }
    finish();
}
} // namespace fn_0025d820

// ===== 0x25DA98 HookRenderCallback (was 0025da98_HookRenderCallback.cpp) =====
// 0x25DA98 HookRenderCallback(object): in the object's plugin data (at the offset in gp-0x79FC) clears +0 and saves
// the object's callback (+0x10) at +4, then puts 0x25D820 in its place. Returns object.
#include "ps2x_decomp.h"
namespace fn_0025da98 {
PS2X_DECOMP(0x25DA98, HookRenderCallback, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(object);
    const uint32_t data = o + g.ld32(reg(ctx, 28) - 0x79FCu);
    g.st32(data, 0);
    const uint32_t saved = g.ld32(o + 0x10u);
    g.st32(data + 4u, saved);
    g.st32(o + 0x10u, 0x25D820u);
    setReg(ctx, 3, saved);
    setReg(ctx, 5, data);
    setReg(ctx, 6, 0x25D820u);
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025da98

// ===== 0x25DAC0 CallPlugin79FCWith25E7F8 (was 0025dac0_CallPlugin79FCWith25E7F8.cpp) =====
// 0x25DAC0 CallPlugin79FCWith25E7F8(obj, base): 0x25E7F8(the word at base + the offset at gp - 0x79FC, obj) when that word is set; returns obj.
#include "ps2x_decomp.h"
namespace fn_0025dac0 {
PS2X_DECOMP(0x25DAC0, CallPlugin79FCWith25E7F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t at = arg(ctx, 1) + g.ld32(reg(ctx, 28) - 0x79FCu);
    const uint32_t value = g.ld32(at);
    setReg(ctx, 5, at);
    setReg(ctx, 4, value);
    setReg(ctx, 2, obj);
    if (value != 0)
        call(rdram, ctx, runtime, 0x25E7F8u, {value, obj});
    return ret(ctx, obj);
}
} // namespace fn_0025dac0

// ===== 0x25DB00 PassTo25D7C8 (was 0025db00_PassTo25D7C8.cpp) =====
// 0x25DB00 PassTo25D7C8(x): calls 0x25D7C8 with the same arguments. Returns x.
#include "ps2x_decomp.h"
namespace fn_0025db00 {
PS2X_DECOMP(0x25DB00, PassTo25D7C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x25D7C8u);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025db00

// ===== 0x25DB28 CollectVisibleSectors (was 0025db28_CollectVisibleSectors.cpp) =====
// 0x25DB28 CollectVisibleSectors(world, camera): walks the world's sector tree (from the root at +0x1C of the world
// in the camera's plugin block, camera + the word at gp-0x7A08) and lists every sector inside the camera's six
// frustum planes (camera+0x94, 0x14 each: normal, distance, and the indices of the box corner to test) in the
// block {list +0, capacity +4, count +8}, growing it by 0x32 with 0x25D038 when full (returning early when that
// fails). A split node (+0 = its axis offset) is skipped on a side the camera's box (max +0x118, min +0x10C)
// misses; with both sides in, the far side waits on a stack and the near one (the camera position's side of the
// plane value +4; the other order when the world's +0xC is 2) is walked first. Returns the world. The registers
// the original works in are left as it leaves them.
// 0x1D0-byte frame: the node stack +0, the camera position +0x100, box max +0x110 / min +0x120, the tested corner
// +0x130, ra +0x140, s7..s0 +0x150..+0x1C0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_0025db28 {
PS2X_DECOMP(0x25DB28, CollectVisibleSectors, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint64_t world64 = reg64(ctx, 4);
    const uint32_t world = static_cast<uint32_t>(world64);
    const uint32_t camera = reg(ctx, 5);
    Frame f(ctx, 0x1D0);
    const uint32_t sp = f.at(0);
    uint64_t s[16]; // s0-s7
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x1C0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x1C8u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x140u), ra);
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, world64);
        retVoid(ctx);
    };
    const uint32_t block = camera + g.ld32(reg(ctx, 28) - 0x7A08u);
    const uint32_t planes = camera + 0x94u;
    setReg(ctx, 4, g.ld32(camera + 4u));
    call(rdram, ctx, runtime, 0x226528u);
    const uint32_t m = reg(ctx, 2);
    const auto copy12 = [&](uint32_t to, uint32_t from, int r8, int r4) {
        const uint64_t lo = g.ld64(from);
        const uint32_t hi = g.ld32(from + 8u);
        g.st64(to, lo);
        g.st32(to + 8u, hi);
        setReg64(ctx, r8, lo);
        setReg(ctx, r4, hi);
    };
    copy12(sp + 0x100u, m + 0x30u, 3, 4);      // the camera position
    copy12(sp + 0x110u, camera + 0x118u, 7, 8); // the box max
    copy12(sp + 0x120u, camera + 0x10Cu, 4, 5); // the box min
    setReg(ctx, 3, g.ld32(block + 0xCu));
    const bool reversed = g.ld32(world + 0xCu) == 2u; // s6
    setReg(ctx, 2, g.ld32(world + 0xCu) ^ 2u);
    uint32_t node = g.ld32(g.ld32(block + 0xCu) + 0x1Cu);
    uint32_t stack = sp; // s1
    int32_t depth = 0;   // s3
    int32_t count = 0;   // s4
    do
    {
        const int32_t kind = static_cast<int32_t>(g.ld32(node));
        setReg(ctx, 4, static_cast<uint32_t>(kind));
        setReg(ctx, 3, sp + static_cast<uint32_t>(kind));
        if (kind < 0)
        {
            // a sector: inside every plane?
            const uint32_t box = node + 0x48u;
            setReg(ctx, 9, box);
            setReg(ctx, 7, planes + 0x78u);
            setReg(ctx, 6, 0xC);
            bool outside = false;
            uint32_t p = planes;
            do
            {
                setReg(ctx, 5, p);
                const uint32_t ix = g.ld8(p + 0x10u) * 0xCu, iy = g.ld8(p + 0x11u) * 0xCu, iz = g.ld8(p + 0x12u) * 0xCu;
                ctx->lo = sx(iz);
                ctx->hi = 0;
                setReg(ctx, 2, box + ix);
                setReg(ctx, 3, box + iy);
                setReg(ctx, 8, iz);
                setReg(ctx, 4, box + iz);
                const float x = g.ldf(box + ix), y = g.ldf(box + iy + 4u), z = g.ldf(box + iz + 8u);
                g.stf(sp + 0x130u, x);
                g.stf(sp + 0x134u, y);
                g.stf(sp + 0x138u, z);
                ctx->f[4] = g.ldf(p + 4u);
                ctx->f[5] = g.ldf(p + 0xCu);
                ctx->f[0] = mul_s(y, ctx->f[4]);
                ctx->f[2] = z;
                ctx->f[3] = mul_s(z, g.ldf(p + 8u));
                ctx->f[1] = sub_s(add_s(add_s(mul_s(x, g.ldf(p)), ctx->f[0]), ctx->f[3]), ctx->f[5]);
                const uint32_t d = std::bit_cast<uint32_t>(ctx->f[1]);
                setReg(ctx, 3, d);
                if (static_cast<int32_t>(d) > 0)
                {
                    outside = true;
                    break;
                }
                p += 0x14u;
                setReg(ctx, 5, p);
                setReg(ctx, 2, p < planes + 0x78u ? 1u : 0u);
            } while (p < planes + 0x78u);
            if (!outside)
            {
                setReg(ctx, 2, count < static_cast<int32_t>(g.ld32(block + 4u)) ? 1u : 0u);
                if (count >= static_cast<int32_t>(g.ld32(block + 4u)))
                {
                    setReg(ctx, 4, block);
                    setReg(ctx, 5, 0x32);
                    call(rdram, ctx, runtime, 0x25D038u);
                    if (reg64(ctx, 2) == 0)
                    {
                        g.st32(block + 8u, static_cast<uint32_t>(count));
                        return finish();
                    }
                }
                const uint32_t list = g.ld32(block);
                setReg(ctx, 3, list);
                setReg(ctx, 2, list + (static_cast<uint32_t>(count) << 2));
                g.st32(list + (static_cast<uint32_t>(count) << 2), node);
                ++count;
            }
            // the next node waiting
            node = g.ld32(stack);
            --depth;
            stack -= 4u;
        }
        else
        {
            // a split: which sides does the camera's box reach?
            const uint32_t at = sp + static_cast<uint32_t>(kind);
            setReg(ctx, 2, at);
            setReg(ctx, 5, node);
            const float hiSide = sub_s(g.ldf(at + 0x110u), g.ldf(node + 0x10u));
            const float loSide = sub_s(g.ldf(node + 0x14u), g.ldf(at + 0x120u));
            ctx->f[3] = g.ldf(node + 0x10u);
            ctx->f[2] = g.ldf(at + 0x120u);
            ctx->f[1] = hiSide;
            ctx->f[0] = loSide;
            setReg(ctx, 3, std::bit_cast<uint32_t>(hiSide));
            setReg(ctx, 2, std::bit_cast<uint32_t>(loSide));
            if (static_cast<int32_t>(std::bit_cast<uint32_t>(hiSide)) >= 0)
                node = g.ld32(node + 0xCu); // only the right side
            else if (static_cast<int32_t>(std::bit_cast<uint32_t>(loSide)) >= 0)
                node = g.ld32(node + 8u); // only the left side
            else
            {
                // both: the camera's side first
                ctx->f[1] = g.ldf(node + 4u);
                ctx->f[0] = g.ldf(at + 0x100u);
                const bool below = lt_s(ctx->f[1], ctx->f[0]);
                const bool leftFirst = reversed ? below : !below;
                stack += 4u;
                ++depth;
                if (leftFirst)
                {
                    const uint32_t right = g.ld32(node + 0xCu);
                    setReg(ctx, 2, right);
                    node = g.ld32(node + 8u);
                    g.st32(stack, right);
                }
                else
                {
                    const uint32_t left = g.ld32(node + 8u);
                    setReg(ctx, 2, left);
                    node = g.ld32(node + 0xCu);
                    g.st32(stack, left);
                }
            }
        }
    } while (depth >= 0);
    g.st32(block + 8u, static_cast<uint32_t>(count));
    finish();
}
} // namespace fn_0025db28

// ===== 0x25DD90 CallSwapped25E4B0 (was 0025dd90_CallSwapped25E4B0.cpp) =====
// 0x25DD90 CallSwapped25E4B0(a, b): a callback adaptor: calls 0x25E4B0(b, a) and returns a.
#include "ps2x_decomp.h"
namespace fn_0025dd90 {
PS2X_DECOMP(0x25DD90, CallSwapped25E4B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5);
    setReg64(ctx, 4, b);
    setReg64(ctx, 5, a);
    call(rdram, ctx, runtime, 0x25E4B0u);
    setReg64(ctx, 2, a);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025dd90

// ===== 0x25DDC0 CallIfPlugin7A04Is (was 0025ddc0_CallIfPlugin7A04Is.cpp) =====
// 0x25DDC0 CallIfPlugin7A04Is(obj, x): 0x25E4F8(x, obj) when the word at +0x0 of obj's plugin data (obj + the offset at gp - 0x7A04) is x;
// returns obj.
#include "ps2x_decomp.h"
namespace fn_0025ddc0 {
PS2X_DECOMP(0x25DDC0, CallIfPlugin7A04Is, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t data = obj + g.ld32(reg(ctx, 28) - 0x7A04u);
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg(ctx, 2, data);
    if (data != 0)
    {
        const uint32_t word = g.ld32(data + 0x0u);
        setReg(ctx, 2, word);
        if (reg64(ctx, 4) == static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(word))))
        {
            setReg(ctx, 5, obj);
            call(rdram, ctx, runtime, 0x25E4F8u);
        }
    }
    return ret(ctx, obj);
}
} // namespace fn_0025ddc0

// ===== 0x25DE08 CallSwapped25E7F8 (was 0025de08_CallSwapped25E7F8.cpp) =====
// 0x25DE08 CallSwapped25E7F8(a, b): a callback adaptor: calls 0x25E7F8(b, a) and returns a.
#include "ps2x_decomp.h"
namespace fn_0025de08 {
PS2X_DECOMP(0x25DE08, CallSwapped25E7F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5);
    setReg64(ctx, 4, b);
    setReg64(ctx, 5, a);
    call(rdram, ctx, runtime, 0x25E7F8u);
    setReg64(ctx, 2, a);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025de08

// ===== 0x25DE38 CallIfPlugin79FCIs (was 0025de38_CallIfPlugin79FCIs.cpp) =====
// 0x25DE38 CallIfPlugin79FCIs(obj, x): 0x25E898(x, obj) when the word at +0x0 of obj's plugin data (obj + the offset at gp - 0x79FC) is x;
// returns obj.
#include "ps2x_decomp.h"
namespace fn_0025de38 {
PS2X_DECOMP(0x25DE38, CallIfPlugin79FCIs, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t data = obj + g.ld32(reg(ctx, 28) - 0x79FCu);
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg(ctx, 2, data);
    if (data != 0)
    {
        const uint32_t word = g.ld32(data + 0x0u);
        setReg(ctx, 2, word);
        if (reg64(ctx, 4) == static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(word))))
        {
            setReg(ctx, 5, obj);
            call(rdram, ctx, runtime, 0x25E898u);
        }
    }
    return ret(ctx, obj);
}
} // namespace fn_0025de38

// ===== 0x25DE80 CallSwapped25E440 (was 0025de80_CallSwapped25E440.cpp) =====
// 0x25DE80 CallSwapped25E440(a, b): a callback adaptor: calls 0x25E440(b, a) and returns a.
#include "ps2x_decomp.h"
namespace fn_0025de80 {
PS2X_DECOMP(0x25DE80, CallSwapped25E440, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5);
    setReg64(ctx, 4, b);
    setReg64(ctx, 5, a);
    call(rdram, ctx, runtime, 0x25E440u);
    setReg64(ctx, 2, a);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025de80

// ===== 0x25DEB0 CallIfPlugin7A08CIs (was 0025deb0_CallIfPlugin7A08CIs.cpp) =====
// 0x25DEB0 CallIfPlugin7A08CIs(obj, x): 0x25E488(x, obj) when the word at +0xC of obj's plugin data (obj + the offset at gp - 0x7A08) is x;
// returns obj.
#include "ps2x_decomp.h"
namespace fn_0025deb0 {
PS2X_DECOMP(0x25DEB0, CallIfPlugin7A08CIs, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t data = obj + g.ld32(reg(ctx, 28) - 0x7A08u);
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg(ctx, 2, data);
    if (data != 0)
    {
        const uint32_t word = g.ld32(data + 0xCu);
        setReg(ctx, 2, word);
        if (reg64(ctx, 4) == static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(word))))
        {
            setReg(ctx, 5, obj);
            call(rdram, ctx, runtime, 0x25E488u);
        }
    }
    return ret(ctx, obj);
}
} // namespace fn_0025deb0

// ===== 0x25DEF8 ForwardTo258CA8 (was 0025def8_ForwardTo258CA8.cpp) =====
// 0x25DEF8 ForwardTo258CA8(a, b, object): a callback adaptor; returns 0x258CA8(object+0x54's word, object, a,
// object + 0x20).
#include "ps2x_decomp.h"
namespace fn_0025def8 {
PS2X_DECOMP(0x25DEF8, ForwardTo258CA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t a = reg64(ctx, 4), object = reg64(ctx, 6);
    setReg64(ctx, 2, a);
    setReg64(ctx, 5, object);
    setReg(ctx, 7, static_cast<uint32_t>(object) + 0x20u);
    setReg(ctx, 4, g.ld32(static_cast<uint32_t>(object) + 0x54u));
    setReg64(ctx, 6, a);
    call(rdram, ctx, runtime, 0x258CA8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025def8

// ===== 0x25DF28 Set54From258E30 (was 0025df28_Set54From258E30.cpp) =====
// 0x25DF28 Set54From258E30(obj, unused, sector): sector+0x54 = 0x258E30(obj, sector, sector + 0x20); returns obj
// when that is non-zero, else NULL.
#include "ps2x_decomp.h"
namespace fn_0025df28 {
PS2X_DECOMP(0x25DF28, Set54From258E30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0), sector = arg(ctx, 2);
    setReg(ctx, 5, sector);
    setReg(ctx, 6, sector + 0x20u);
    call(rdram, ctx, runtime, 0x258E30u);
    const uint64_t got = reg64(ctx, 2);
    setReg64(ctx, 3, got);
    g.st32(sector + 0x54u, static_cast<uint32_t>(got));
    return ret(ctx, got != 0 ? obj : 0u);
}
} // namespace fn_0025df28

// ===== 0x25DF70 Call259018On54 (was 0025df70_Call259018On54.cpp) =====
// 0x25DF70 Call259018On54(obj): 0x259018(obj+0x54 word, obj) and returns what it returns. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"
namespace fn_0025df70 {
PS2X_DECOMP(0x25DF70, Call259018On54, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 5, reg64(ctx, 4));
    setReg(ctx, 4, g.ld32(reg(ctx, 5) + 0x54u));
    call(rdram, ctx, runtime, 0x259018u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_0025df70

// ===== 0x25DF90 Call25F3A8WithA2 (was 0025df90_Call25F3A8WithA2.cpp) =====
// 0x25DF90 Call25F3A8WithA2(a0, a1, a2): 0x25F3A8(a0, a2) (a1 = a2, the rest as they are); returns what it returns. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"
namespace fn_0025df90 {
PS2X_DECOMP(0x25DF90, Call25F3A8WithA2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 5, reg64(ctx, 6));
    call(rdram, ctx, runtime, 0x25F3A8u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_0025df90

// ===== 0x25DFB0 CheckedCall25F538 (was 0025dfb0_CheckedCall25F538.cpp) =====
// 0x25DFB0 CheckedCall25F538(a, b, c): a callback adaptor: returns a if 0x25F538(a, c) succeeds (non-NULL), else NULL.
#include "ps2x_decomp.h"
namespace fn_0025dfb0 {
PS2X_DECOMP(0x25DFB0, CheckedCall25F538, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t a = reg64(ctx, 4);
    setReg64(ctx, 5, reg64(ctx, 6));
    call(rdram, ctx, runtime, 0x25F538u);
    setReg64(ctx, 2, reg64(ctx, 2) == 0 ? 0 : a);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025dfb0

// ===== 0x25DFE0 Call25F7A8 (was 0025dfe0_Call25F7A8.cpp) =====
// 0x25DFE0 Call25F7A8(...): calls 0x25F7A8 with the arguments as they are and returns what it returns. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"
namespace fn_0025dfe0 {
PS2X_DECOMP(0x25DFE0, Call25F7A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x25F7A8u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_0025dfe0

// ===== 0x25E000 Call25F820WithA2 (was 0025e000_Call25F820WithA2.cpp) =====
// 0x25E000 Call25F820WithA2(a0, a1, a2): 0x25F820(a0, a2) (a1 = a2, the rest as they are); returns what it returns. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"
namespace fn_0025e000 {
PS2X_DECOMP(0x25E000, Call25F820WithA2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 5, reg64(ctx, 6));
    call(rdram, ctx, runtime, 0x25F820u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_0025e000

// ===== 0x25E020 CheckedCall25F9B0 (was 0025e020_CheckedCall25F9B0.cpp) =====
// 0x25E020 CheckedCall25F9B0(a, b, c): a callback adaptor: returns a if 0x25F9B0(a, c) succeeds (non-NULL), else NULL.
#include "ps2x_decomp.h"
namespace fn_0025e020 {
PS2X_DECOMP(0x25E020, CheckedCall25F9B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t a = reg64(ctx, 4);
    setReg64(ctx, 5, reg64(ctx, 6));
    call(rdram, ctx, runtime, 0x25F9B0u);
    setReg64(ctx, 2, reg64(ctx, 2) == 0 ? 0 : a);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025e020

// ===== 0x25E050 Call25FC28 (was 0025e050_Call25FC28.cpp) =====
// 0x25E050 Call25FC28(...): calls 0x25FC28 with the arguments as they are and returns what it returns. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"
namespace fn_0025e050 {
PS2X_DECOMP(0x25E050, Call25FC28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x25FC28u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_0025e050

// ===== 0x25E070 ForwardSectorTo258CA8 (was 0025e070_ForwardSectorTo258CA8.cpp) =====
// 0x25E070 ForwardSectorTo258CA8(obj, unused, sector): d = 0x25C620(sector); returns 0x258CA8(sector's +0x78, d, obj,
// d + 0x10).
#include "ps2x_decomp.h"
namespace fn_0025e070 {
PS2X_DECOMP(0x25E070, ForwardSectorTo258CA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t sector = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x25C620u, {sector});
    const uint64_t d = reg64(ctx, 2);
    setReg(ctx, 4, g.ld32(sector + 0x78u));
    setReg64(ctx, 5, d);
    setReg64(ctx, 6, obj);
    setReg(ctx, 7, static_cast<uint32_t>(d) + 0x10u);
    call(rdram, ctx, runtime, 0x258CA8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025e070

// ===== 0x25E0B8 Set78From258E30 (was 0025e0b8_Set78From258E30.cpp) =====
// 0x25E0B8 Set78From258E30(obj, unused, sector): sector+0x78 = 0x258E30(obj, d, d + 0x10) with d = 0x25C620(sector);
// returns obj when that is non-zero, else NULL.
#include "ps2x_decomp.h"
namespace fn_0025e0b8 {
PS2X_DECOMP(0x25E0B8, Set78From258E30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0), sector = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x25C620u, {sector});
    const uint64_t d = reg64(ctx, 2);
    setReg64(ctx, 5, d);
    setReg(ctx, 4, obj);
    setReg(ctx, 6, static_cast<uint32_t>(d) + 0x10u);
    call(rdram, ctx, runtime, 0x258E30u);
    const uint64_t got = reg64(ctx, 2);
    setReg64(ctx, 3, got);
    g.st32(sector + 0x78u, static_cast<uint32_t>(got));
    return ret(ctx, got != 0 ? obj : 0u);
}
} // namespace fn_0025e0b8

// ===== 0x25E110 ReleaseSectorDataFor (was 0025e110_ReleaseSectorDataFor.cpp) =====
// 0x25E110 ReleaseSectorDataFor(sector) (RenderWare): returns 0x259018(the sector's data at +0x78, 0x25C620(sector)).
#include "ps2x_decomp.h"
namespace fn_0025e110 {
PS2X_DECOMP(0x25E110, ReleaseSectorDataFor, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t sector = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x25C620u);
    setReg64(ctx, 5, reg64(ctx, 2));
    setReg(ctx, 4, g.ld32(sector + 0x78u));
    call(rdram, ctx, runtime, 0x259018u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025e110

// ===== 0x25E140 RegisterWorldPlugins (was 0025e140_RegisterWorldPlugins.cpp) =====
// 0x25E140 RegisterWorldPlugins(): registers the world / sector / geometry plugins and their stream handlers, one
// call each (the table below, in the original's order). The results are or-ed together; four of them (the plugin
// offsets) are also kept at gp-0x7A08 / -0x7A04 / -0x7A00 / -0x79FC. Any failure (a negative or-ed result): 0;
// else 0x25EF88() != 0.
// 0x20-byte frame: ra at +0, s0 at +0x10.
#include "ps2x_decomp.h"
namespace fn_0025e140 {
namespace
{
struct Registration
{
    uint32_t fn, a0, a1, a2, a3, t0;
    bool setsT0;     // the original leaves t0 alone for the 4-argument ones
    int32_t gpSlot;  // where the result is kept (gp-relative), or 0
};

constexpr Registration kRegistrations[] = {
    {0x225798u, 0xCu, 0x509u, 0x25CE50u, 0x25CF48u, 0u, false, 0},
    {0x2251C0u, 0x1Cu, 0x509u, 0x25D200u, 0x25D2B0u, 0x25D260u, true, -0x7A08},
    {0x255E78u, 0x8u, 0x509u, 0x25D6D0u, 0x25D710u, 0x25D708u, true, -0x7A04},
    {0x255EC0u, 0x8u, 0x509u, 0x25D750u, 0x25D7C0u, 0x25D780u, true, -0x7A00},
    {0x2575C8u, 0x8u, 0x509u, 0x25DA98u, 0x25DB00u, 0x25DAC0u, true, -0x79FC},
    {0x256C90u, 0u, 0x50Eu, 0u, 0u, 0u, true, 0},
    {0x25B7A8u, 0u, 0x50Eu, 0u, 0u, 0u, true, 0},
    {0x256CD8u, 0x50Eu, 0x25DF28u, 0x25DEF8u, 0x25DF70u, 0u, false, 0},
    {0x25B7F0u, 0x50Eu, 0x25E0B8u, 0x25E070u, 0x25E110u, 0u, false, 0},
    {0x256C90u, 0u, 0x510u, 0u, 0u, 0u, true, 0},
    {0x25B7A8u, 0u, 0x510u, 0u, 0u, 0u, true, 0},
    {0x256CD8u, 0x510u, 0x25DFB0u, 0x25DF90u, 0x25DFE0u, 0u, false, 0},
    {0x25B7F0u, 0x510u, 0x25E020u, 0x25E000u, 0x25E050u, 0u, false, 0},
    {0x255E78u, 0u, 0x1Fu, 0u, 0u, 0u, true, 0},
    {0x255F08u, 0x1Fu, 0x254340u, 0x2543B8u, 0x254420u, 0u, false, 0},
    {0x25CC68u, 0u, 0x1Fu, 0u, 0u, 0u, true, 0},
    {0x25CCB0u, 0x1Fu, 0x2532D0u, 0x253348u, 0x2533B0u, 0u, false, 0},
    {0x25B7A8u, 0u, 0x1Fu, 0u, 0u, 0u, true, 0},
    {0x25B7F0u, 0x1Fu, 0x2533D8u, 0x253450u, 0x2534B8u, 0u, false, 0},
    {0x257E00u, 0u, 0x1Fu, 0u, 0u, 0u, true, 0},
    {0x257E48u, 0x1Fu, 0x257A40u, 0x257AB8u, 0x257B20u, 0u, false, 0},
};
}

PS2X_DECOMP(0x25E140, RegisterWorldPlugins, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x10), s0[0]);
    g.st64(f.at(0x18), s0[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    uint64_t all = 0;
    for (const Registration &r : kRegistrations)
    {
        if (r.setsT0)
            setReg(ctx, 8, r.t0);
        call(rdram, ctx, runtime, r.fn, {r.a0, r.a1, r.a2, r.a3});
        const uint64_t v0 = reg64(ctx, 2);
        all |= v0;
        setReg64(ctx, 16, all);
        if (r.gpSlot != 0)
            g.st32(reg(ctx, 28) + static_cast<uint32_t>(r.gpSlot), static_cast<uint32_t>(v0));
    }
    uint64_t result = 0;
    if (static_cast<int64_t>(all) >= 0)
    {
        call(rdram, ctx, runtime, 0x25EF88u);
        result = reg64(ctx, 2) != 0 ? 1u : 0u;
    }
    std::memcpy(&ctx->r[16], s0, 16);
    setReg64(ctx, 31, ra);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_0025e140

// ===== 0x25E440 AttachToCAtGp7A08 (was 0025e440_AttachToCAtGp7A08.cpp) =====
// 0x25E440 AttachToCAtGp7A08(value, obj): if the camera has a frame (+4), 0x2264B8 RwFrameUpdateObjects(frame); then
// the word at obj + (the offset at gp-0x7A08) + 0xC = value. Returns value.
#include "ps2x_decomp.h"
namespace fn_0025e440 {
PS2X_DECOMP(0x25E440, AttachToCAtGp7A08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), obj = arg(ctx, 1);
    const uint32_t slot = obj + g.ld32(reg(ctx, 28) - 0x7A08u);
    if (const uint32_t owner = g.ld32(obj + 4); owner != 0)
        call(rdram, ctx, runtime, 0x2264B8u, {owner});
    g.st32(slot + 0xC, value);
    ret(ctx, value);
}
} // namespace fn_0025e440

// ===== 0x25E488 TakeFlagC (was 0025e488_TakeFlagC.cpp) =====
// 0x25E488 TakeFlagC(r, off): the entry at off + the base held at gp-0x7A08: when its +0xC is set, clears +8 and +0xC
// and returns r; else 0.
#include "ps2x_decomp.h"
namespace fn_0025e488 {
PS2X_DECOMP(0x25E488, TakeFlagC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t e = arg(ctx, 1) + g.ld32(reg(ctx, 28) - 0x7A08u);
    if (g.ld32(e + 0xC) == 0)
        return ret(ctx, 0);
    g.st32(e + 8, 0);
    g.st32(e + 0xC, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // v0 = r
    retVoid(ctx);
}
} // namespace fn_0025e488

// ===== 0x25E4B0 AttachTo0AtGp7A04 (was 0025e4b0_AttachTo0AtGp7A04.cpp) =====
// 0x25E4B0 AttachTo0AtGp7A04(value, obj): if the camera has a frame (+4), 0x2264B8 RwFrameUpdateObjects(frame); then
// the word at obj + (the offset at gp-0x7A04) + 0x0 = value. Returns value.
#include "ps2x_decomp.h"
namespace fn_0025e4b0 {
PS2X_DECOMP(0x25E4B0, AttachTo0AtGp7A04, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), obj = arg(ctx, 1);
    const uint32_t slot = obj + g.ld32(reg(ctx, 28) - 0x7A04u);
    if (const uint32_t owner = g.ld32(obj + 4); owner != 0)
        call(rdram, ctx, runtime, 0x2264B8u, {owner});
    g.st32(slot + 0x0, value);
    ret(ctx, value);
}
} // namespace fn_0025e4b0

// ===== 0x25E4F8 DestroyOwnerLists (was 0025e4f8_DestroyOwnerLists.cpp) =====
// 0x25E4F8 DestroyOwnerLists(result, owner): if owner->word_14 is set, 0x24CD58(it); destroys owner's list entries
// (0x25D400 DestroyAllInList64(owner)) and clears owner's plugin word (offset at gp-0x7A04). Returns result (the
// whole register).
#include "ps2x_decomp.h"
namespace fn_0025e4f8 {
PS2X_DECOMP(0x25E4F8, DestroyOwnerLists, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t result = reg64(ctx, 4);
    const uint32_t owner = arg(ctx, 1);
    const uint32_t pluginWord = owner + g.ld32(reg(ctx, 28) - 0x7A04u);
    const uint32_t word14 = g.ld32(owner + 0x14u);
    setReg(ctx, 3, word14);
    if (word14 != 0)
        call(rdram, ctx, runtime, 0x24CD58u, {word14});
    call(rdram, ctx, runtime, 0x25D400u, {owner});
    g.st32(pluginWord, 0);
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025e4f8

// ===== 0x25E558 GetPluginWord25E558 (was 0025e558_GetPluginWord25E558.cpp) =====
// 0x25E558 GetPluginWord25E558(obj): the word at obj + the plugin offset kept at gp-0x7A04.
#include "ps2x_decomp.h"
namespace fn_0025e558 {
PS2X_DECOMP(0x25E558, GetPluginWord25E558, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x7A04u)));
}
} // namespace fn_0025e558

// ===== 0x25E578 WorldAddClump25E578 (was 0025e578_WorldAddClump25E578.cpp) =====
// 0x25E578 WorldAddClump(world, clump) (RenderWare RpWorldAddClump): links clump (link at +0x20) at the front of
// world's clump list (+0x2C), counts it (+0x24) and records world in clump's world extension (plugin offset at
// gp-0x7A00). Adds its atomics, lights and cameras (0x255168 / 0x255260 / 0x2551E0 with callbacks 0x25DD90,
// 0x25DE08, 0x25DE80), updates the clump's frame (+4: 0x24B528(frame+0x10, 0), 0x2264B8(frame)) and copies the
// current sector-slot word into the extension's +4. Returns world.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025e578 {
PS2X_DECOMP(0x25E578, WorldAddClump25E578, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t world = arg(ctx, 0), clump = arg(ctx, 1);
    const uint32_t ext = clump + g.ld32(reg(ctx, 28) - 0x7A00u);
    const uint32_t list = world + 0x2Cu, link = clump + 0x20u;
    const uint32_t first = g.ld32(list);
    g.st32(clump + 0x24u, list);
    g.st32(clump + 0x20u, first);
    const uint32_t frame = g.ld32(clump + 4u);
    g.st32(g.ld32(list) + 4u, link);
    g.st32(list, link);
    g.st32(world + 0x24u, g.ld32(world + 0x24u) + 1u);
    g.st32(ext, world);
    call(rdram, ctx, runtime, 0x255168u, {clump, 0x25DD90u, world, link});
    call(rdram, ctx, runtime, 0x255260u, {clump, 0x25DE08u, world});
    call(rdram, ctx, runtime, 0x2551E0u, {clump, 0x25DE80u, world});
    if (frame != 0) {
        call(rdram, ctx, runtime, 0x24B528u, {frame + 0x10u, 0});
        call(rdram, ctx, runtime, 0x2264B8u, {frame});
    }
    g.st32(ext + 4u, g.ld32(g.ld32(0x6B3FE8u) + rw_engine::kGlobals + 8u));
    return ret(ctx, world);
}
} // namespace fn_0025e578

// ===== 0x25E668 WorldRemoveClump25E668 (was 0025e668_WorldRemoveClump25E668.cpp) =====
// 0x25E668 WorldRemoveClump(world, clump) (RenderWare RpWorldRemoveClump): a clump with no world in its extension
// (plugin offset at gp-0x7A00) reports error {2, 0x24A120(4)} and returns NULL. Otherwise uncounts it from its
// world (+0x24), moves the world's iterator (+0x28) on if it pointed at the clump, unlinks the clump (link at
// +0x20), removes its atomics, lights and cameras (0x255168 / 0x255260 / 0x2551E0 with callbacks 0x25DDC0,
// 0x25DE38, 0x25DEB0) and clears the extension's world. Returns world.
#include "ps2x_decomp.h"
namespace fn_0025e668 {
PS2X_DECOMP(0x25E668, WorldRemoveClump25E668, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t world = arg(ctx, 0), clump = arg(ctx, 1);
    const uint32_t ext = clump + g.ld32(reg(ctx, 28) - 0x7A00u);
    const uint32_t owner = g.ld32(ext);
    if (owner == 0) {
        const uint32_t error = stackFrame.at(0);
        g.st32(error, 2);
        setReg(ctx, 2, 2);
        call(rdram, ctx, runtime, 0x24A120u, {4});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    g.st32(owner + 0x24u, g.ld32(owner + 0x24u) - 1u);
    const uint32_t current = g.ld32(ext);
    if (g.ld32(current + 0x28u) == clump + 0x20u)
        g.st32(current + 0x28u, g.ld32(clump + 0x20u));
    const uint32_t prev = g.ld32(clump + 0x24u);
    g.st32(prev, g.ld32(clump + 0x20u));
    g.st32(g.ld32(clump + 0x20u) + 4u, g.ld32(clump + 0x24u));
    call(rdram, ctx, runtime, 0x255168u, {clump, 0x25DDC0u, world, prev});
    call(rdram, ctx, runtime, 0x255260u, {clump, 0x25DE38u, world});
    call(rdram, ctx, runtime, 0x2551E0u, {clump, 0x25DEB0u, world});
    g.st32(ext, 0);
    return ret(ctx, world);
}
} // namespace fn_0025e668

// ===== 0x25E758 ForAllInPluginArray (was 0025e758_ForAllInPluginArray.cpp) =====
// 0x25E758 ForAllInPluginArray(obj, callBack, data): obj's plugin data (offset at gp-0x7A08) holds an array of
// pointers (+0) and its count (+8); calls callBack(entry, data) for each, stopping when it returns NULL. Returns
// obj (the whole register).
#include "ps2x_decomp.h"
namespace fn_0025e758 {
PS2X_DECOMP(0x25E758, ForAllInPluginArray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4), callBack = reg64(ctx, 5), data = reg64(ctx, 6);
    const uint32_t plugin = static_cast<uint32_t>(obj) + g.ld32(reg(ctx, 28) - 0x7A08u);
    uint32_t count = g.ld32(plugin + 8u);
    uint32_t entry = g.ld32(plugin);
    while (count != 0)
    {
        setReg(ctx, 4, g.ld32(entry));
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
        --count;
        if (reg64(ctx, 2) == 0)
            break;
        entry += 4;
    }
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025e758

// ===== 0x25E7D8 GetPluginWord25E7D8 (was 0025e7d8_GetPluginWord25E7D8.cpp) =====
// 0x25E7D8 GetPluginWord25E7D8(obj): the word at obj + the plugin offset kept at gp-0x7A00.
#include "ps2x_decomp.h"
namespace fn_0025e7d8 {
PS2X_DECOMP(0x25E7D8, GetPluginWord25E7D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x7A00u)));
}
} // namespace fn_0025e7d8

// ===== 0x25E7F8 AddChild (was 0025e7f8_AddChild.cpp) =====
// 0x25E7F8 AddChild(owner, obj): obj + (the offset at gp-0x79FC) = owner; then obj (links at +0x34 next / +0x38 back)
// goes at the front of the owner list at +0x3C when the byte at obj+1 is not negative, else (after 0x2264B8
// RwFrameUpdateObjects(frame) when that is set) at the front of the one at +0x34. Returns owner.
#include "ps2x_decomp.h"
namespace fn_0025e7f8 {
PS2X_DECOMP(0x25E7F8, AddChild, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), obj = arg(ctx, 1);
    g.st32(obj + g.ld32(reg(ctx, 28) - 0x79FCu), owner);
    uint32_t list = owner + 0x3C;
    if (static_cast<int8_t>(g.ld8(obj + 1)) < 0)
    {
        if (const uint32_t o = g.ld32(obj + 4); o != 0)
            call(rdram, ctx, runtime, 0x2264B8u, {o});
        list = owner + 0x34;
    }
    const uint32_t head = g.ld32(list);
    g.st32(obj + 0x38, list);
    g.st32(obj + 0x34, head);
    g.st32(g.ld32(list) + 4, obj + 0x34);
    g.st32(list, obj + 0x34);
    ret(ctx, owner);
}
} // namespace fn_0025e7f8

// ===== 0x25E898 UnlinkOwner34 (was 0025e898_UnlinkOwner34.cpp) =====
// 0x25E898 UnlinkOwner34(result, owner): clears owner's plugin word (offset at gp-0x79FC), 0x25D7C8(owner), then
// takes owner off its list (links at +0x34 next / +0x38 prev). Returns result (the whole register).
#include "ps2x_decomp.h"
namespace fn_0025e898 {
PS2X_DECOMP(0x25E898, UnlinkOwner34, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t result = reg64(ctx, 4);
    const uint32_t owner = arg(ctx, 1);
    g.st32(owner + g.ld32(reg(ctx, 28) - 0x79FCu), 0);
    call(rdram, ctx, runtime, 0x25D7C8u, {owner});
    g.st32(g.ld32(owner + 0x38u), g.ld32(owner + 0x34u)); // prev->next = next
    const uint32_t prev = g.ld32(owner + 0x38u), next = g.ld32(owner + 0x34u); // read again, as the game does
    g.st32(next + 4u, prev);                                                    // next->prev = prev
    setReg(ctx, 3, next);
    setReg(ctx, 4, prev);
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025e898

// ===== 0x25E8F8 GetAtGpOffset (was 0025e8f8_GetAtGpOffset.cpp) =====
// 0x25E8F8 GetAtGpOffset(off): the word at off + the base held at gp-0x79FC.
#include "ps2x_decomp.h"
namespace fn_0025e8f8 {
PS2X_DECOMP(0x25E8F8, GetAtGpOffset, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t base = g.ld32(reg(ctx, 28) - 0x79FCu);
    ret(ctx, g.ld32(arg(ctx, 0) + base));
}
} // namespace fn_0025e8f8

// ===== 0x25E908 CollectVisibleObjects25E908 (was 0025e908_CollectVisibleObjects25E908.cpp) =====
// 0x25E908 CollectVisibleObjects25E908(sector): for each object in the sector's ring (+0x38; entry +8) that is
// flagged 4 (+2) and not yet looked at this frame (+0x60 against the engine's frame counter, +8 in the globals):
// when its bounds (0x254CF0) pass the current camera's test (0x224F70), it goes on the front of each class list
// its mask names (+0x62 >> 8, list heads at 0x7043B0) in an 8-byte node (+0 next, +4 object) taken from the bump
// pointer at gp-0x79BC. It is then stamped with the frame counter either way.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025e908 {
PS2X_DECOMP(0x25E908, CollectVisibleObjects25E908, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    const uint32_t gp = reg(ctx, 28), engine = rw_engine::kGlobals, ring = arg(ctx, 0) + 0x38u;
    uint32_t v0 = 0x730000u; // the game's v0 as it goes, which is what it hands back
    for (uint32_t entry = g.ld32(ring); entry != ring; entry = g.ld32(entry))
    {
        const uint32_t object = g.ld32(entry + 8u);
        v0 = g.ld8(object + 2u) & 4u;
        if (v0 == 0)
            continue;
        v0 = g.ld16(engine + 8u);
        if (g.ld16(object + 0x60u) == v0)
            continue;
        const uint32_t bounds = call(rdram, ctx, runtime, 0x254CF0u, {object});
        if (call(rdram, ctx, runtime, 0x224F70u, {g.ld32(engine), bounds}) != 0)
        {
            // a1 (the mask) and a2 (the list pointer) stay as the walk leaves them, and the next callee sees them
            uint32_t mask = g.ld16(object + 0x62u) >> 8;
            setReg(ctx, 5, mask);
            uint32_t list = 0x7043B0u;
            if (mask != 0)
                setReg(ctx, 6, list);
            for (; mask != 0; mask >>= 1, list += 4u, setReg(ctx, 5, mask), setReg(ctx, 6, list))
            {
                if ((mask & 1u) == 0)
                    continue;
                g.st32(g.ld32(gp - 0x79BCu) + 4u, object);
                const uint32_t head = g.ld32(list);
                g.st32(g.ld32(gp - 0x79BCu), head);
                const uint32_t node = g.ld32(gp - 0x79BCu);
                g.st32(list, node);
                g.st32(gp - 0x79BCu, node + 8u);
            }
        }
        v0 = g.ld16(engine + 8u);
        g.st16(object + 0x60u, static_cast<uint16_t>(v0));
    }
    return ret(ctx, v0);
}
} // namespace fn_0025e908

// ===== 0x25EA08 UpdateWorldIfFlag8 (was 0025ea08_UpdateWorldIfFlag8.cpp) =====
// 0x25EA08 UpdateWorldIfFlag8(obj): unless flag 0x10 of the world flags at gp - 0x79E8 is set, first needs
// 0x25B778(obj) to give non-zero; then, with flag 8 set, 0x25E908(obj); returns obj.
#include "ps2x_decomp.h"
namespace fn_0025ea08 {
PS2X_DECOMP(0x25EA08, UpdateWorldIfFlag8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    uint32_t flags = g.ld32(reg(ctx, 28) - 0x79E8u);
    setReg(ctx, 3, flags);
    if ((flags & 0x10u) == 0)
    {
        call(rdram, ctx, runtime, 0x25B778u);
        const bool ok = reg64(ctx, 2) != 0;
        flags = g.ld32(reg(ctx, 28) - 0x79E8u);
        setReg(ctx, 2, flags);
        if (!ok)
            return ret(ctx, obj);
    }
    if (flags & 8u)
        call(rdram, ctx, runtime, 0x25E908u, {obj});
    return ret(ctx, obj);
}
} // namespace fn_0025ea08

// ===== 0x25EA78 WorldForAllWithStats25EA78 (was 0025ea78_WorldForAllWithStats25EA78.cpp) =====
// 0x25EA78 WorldForAllWithStats25EA78(data, flags): flags | 0x40000000 go to gp-0x79E8 for the walk. Flag 8 resets a
// cursor (gp-0x79BC = 0x7043D0) and clears the 8 words at 0x7043B0; flag 0x20 clears the counters at gp-0x79E4,
// -0x79DC, -0x79C0, -0x79CC (and -0x79D4 with flag 0x40). Then 0x25E758(the object at 0x730FC8, 0x25EA08, data).
// Afterwards flag 0x20 keeps the maxima (gp-0x79E0 = max(itself, -0x79E4), gp-0x79D8 = max(itself, -0x79DC),
// unsigned) and clears -0x79C8 / -0x79C4 / -0x79C0; flag 8 keeps the most cursor steps (8 bytes each) in gp-0x79D0
// and clears the cursor. Clears gp-0x79E8. Returns data.
#include "ps2x_decomp.h"
namespace fn_0025ea78 {
PS2X_DECOMP(0x25EA78, WorldForAllWithStats25EA78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame
    const uint32_t gp = reg(ctx, 28);
    const uint64_t data = reg64(ctx, 4);
    const uint32_t flags = arg(ctx, 1) | 0x40000000u;
    g.st32(gp - 0x79E8u, flags);
    if (flags & 8u)
    {
        g.st32(gp - 0x79BCu, 0x7043D0u);
        for (uint32_t at = 0x7043CCu; at >= 0x7043B0u; at -= 4u)
            g.st32(at, 0);
    }
    uint32_t now = g.ld32(gp - 0x79E8u);
    if (now & 0x20u)
    {
        g.st32(gp - 0x79E4u, 0);
        g.st32(gp - 0x79DCu, 0);
        g.st32(gp - 0x79C0u, 0);
        g.st32(gp - 0x79CCu, 0);
        if (now & 0x40u)
            g.st32(gp - 0x79D4u, 0);
    }
    call(rdram, ctx, runtime, 0x25E758u, {g.ld32(0x730FC8u), 0x25EA08u, static_cast<uint32_t>(data)});
    now = g.ld32(gp - 0x79E8u);
    if (now & 0x20u)
    {
        if (g.ld32(gp - 0x79E0u) < g.ld32(gp - 0x79E4u))
            g.st32(gp - 0x79E0u, g.ld32(gp - 0x79E4u));
        if (g.ld32(gp - 0x79D8u) < g.ld32(gp - 0x79DCu))
            g.st32(gp - 0x79D8u, g.ld32(gp - 0x79DCu));
        g.st32(gp - 0x79C8u, 0);
        g.st32(gp - 0x79C4u, 0);
        g.st32(gp - 0x79C0u, 0);
    }
    if (g.ld32(gp - 0x79E8u) & 8u)
    {
        const uint32_t steps = (g.ld32(gp - 0x79BCu) - 0x7043D0u) >> 3;
        const bool more = g.ld32(gp - 0x79D0u) < steps;
        g.st32(gp - 0x79BCu, 0);
        if (more)
            g.st32(gp - 0x79D0u, steps);
    }
    g.st32(gp - 0x79E8u, 0);
    setReg64(ctx, 2, data);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025ea78

// ===== 0x25EBA0 CollectFacingPlanes (was 0025eba0_CollectFacingPlanes.cpp) =====
// 0x25EBA0 CollectFacingPlanes(camera, dir): calls 0x224C48(camera, dir), then copies the camera's six 20-byte
// frustum planes (from +0x94) whose normal faces against dir (dot < 0; all six when dir is NULL) into a stack
// buffer that is thrown away. v0 is left pointing just past the last plane copied, as in the game.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0025eba0 {
PS2X_DECOMP(0x25EBA0, CollectFacingPlanes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0);
    const uint32_t camera = arg(ctx, 0), dir = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x224C48u);
    ctx->f[5] = 0.0f;
    uint32_t plane = camera + 0x94, to = stackFrame.at(0);
    for (int32_t left = 5; left >= 0; --left, plane += 0x14)
    {
        if (dir != 0)
        {
            const float nx = g.ldf(dir), ny = g.ldf(dir + 4), nz = g.ldf(dir + 8);
            const float px = mul_s(g.ldf(plane), nx);
            const float py = mul_s(g.ldf(plane + 4), ny);
            const float pz = mul_s(g.ldf(plane + 8), nz);
            const float dot = add_s(add_s(px, py), pz);
            ctx->f[0] = nz;
            ctx->f[1] = dot;
            ctx->f[2] = pz;
            ctx->f[3] = py;
            ctx->f[4] = ny;
            if (!lt_s(dot, 0.0f))
                continue;
        }
        uint64_t a = 0, b = 0;
        for (uint32_t i = 0; i < 8; ++i)
        {
            a |= static_cast<uint64_t>(g.ld8(plane + i)) << (i * 8);
            b |= static_cast<uint64_t>(g.ld8(plane + 8 + i)) << (i * 8);
        }
        const uint32_t c = g.ld32(plane + 0x10);
        for (uint32_t i = 0; i < 8; ++i)
        {
            g.st8(to + i, static_cast<uint8_t>(a >> (i * 8)));
            g.st8(to + 8 + i, static_cast<uint8_t>(b >> (i * 8)));
        }
        g.st32(to + 0x10, c);
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        setReg(ctx, 6, c);
        to += 0x14;
    }
    setReg(ctx, 3, 0xFFFFFFFFu);
    ret(ctx, to);
}
} // namespace fn_0025eba0

// ===== 0x25EC60 SetHighByte62 (was 0025ec60_SetHighByte62.cpp) =====
// 0x25EC60 SetHighByte62(obj, b): the 16-bit value at +0x62 gets b as its high byte (low byte kept); returns it.
#include "ps2x_decomp.h"
namespace fn_0025ec60 {
PS2X_DECOMP(0x25EC60, SetHighByte62, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t v = g.ld8(obj + 0x62) | ((arg(ctx, 1) & 0xFFu) << 8);
    g.st16(obj + 0x62, static_cast<uint16_t>(v));
    ret(ctx, v);
}
} // namespace fn_0025ec60

// ===== 0x25EC78 SetLowByte62_25EC78 (was 0025ec78_SetLowByte62_25EC78.cpp) =====
// 0x25EC78 SetLowByte62_25EC78(obj, value): the halfword at obj+0x62 keeps its high byte and takes value's low
// byte as its low byte. Returns the new halfword.
#include "ps2x_decomp.h"
namespace fn_0025ec78 {
PS2X_DECOMP(0x25EC78, SetLowByte62_25EC78, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    const uint32_t h = (g.ld16(o + 0x62u) & 0xFF00u) | (reg(ctx, 5) & 0xFFu);
    g.st16(o + 0x62u, static_cast<uint16_t>(h));
    return ret(ctx, h);
}
} // namespace fn_0025ec78

// ===== 0x25EC98 GetByte62_25EC98 (was 0025ec98_GetByte62_25EC98.cpp) =====
// 0x25EC98 GetByte62_25EC98(obj): the byte at +0x62 of the object.
#include "ps2x_decomp.h"
namespace fn_0025ec98 {
PS2X_DECOMP(0x25EC98, GetByte62_25EC98, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld8(obj + 0x62));
}
} // namespace fn_0025ec98

// ===== 0x25ECA0 ForEachInClassMask25ECA0 (was 0025eca0_ForEachInClassMask25ECA0.cpp) =====
// 0x25ECA0 ForEachInClassMask25ECA0(mask, flags, filter): with flags | 0x40000000 in gp-0x79E8 for the duration,
// walks the object lists of every class whose bit is set in mask (list heads at 0x7043B0, next +0, object +4).
// Without a filter every object's update (+0x48) runs; with one, the filter's answer per object picks: 1 runs the
// update, 2 hands the object to 0x2544B8, anything else skips it. gp-0x79E8 goes back to 0.
#include "ps2x_decomp.h"
namespace fn_0025eca0 {
PS2X_DECOMP(0x25ECA0, ForEachInClassMask25ECA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x80);
    const uint32_t gp = reg(ctx, 28);
    uint32_t mask = arg(ctx, 0);
    const uint32_t filter = arg(ctx, 2);
    uint32_t v0 = 0x40000000u; // the game's v0 as it goes, which is what it hands back
    g.st32(gp - 0x79E8u, arg(ctx, 1) | 0x40000000u);
    setReg64(ctx, 5, reg64(ctx, 5) | 0x40000000u); // the game ORs it into a1 itself, which the callees see
    for (uint32_t index = 0; mask != 0; mask >>= 1, ++index)
    {
        v0 = mask & 1u;
        if (v0 == 0)
            continue;
        v0 = 0x7043B0u + 4u * index;
        for (uint32_t node = g.ld32(v0); node != 0; node = g.ld32(node))
        {
            const uint32_t object = g.ld32(node + 4u);
            if (filter == 0)
            {
                v0 = call(rdram, ctx, runtime, g.ld32(object + 0x48u), {object});
                continue;
            }
            v0 = call(rdram, ctx, runtime, filter, {object});
            if (v0 == 1)
            {
                const uint32_t target = g.ld32(node + 4u);
                v0 = call(rdram, ctx, runtime, g.ld32(target + 0x48u), {target});
            }
            else if (v0 == 2)
                v0 = call(rdram, ctx, runtime, 0x2544B8u, {g.ld32(node + 4u)});
        }
    }
    g.st32(gp - 0x79E8u, 0);
    return ret(ctx, v0);
}
} // namespace fn_0025eca0

// ===== 0x25EDD0 ExecuteObjectPipeline (was 0025edd0_ExecuteObjectPipeline.cpp) =====
// 0x25EDD0 ExecuteObjectPipeline(obj, flags) (RenderWare): with the render flags at gp-0x79E8 set to
// flags | 0x40000000, runs obj's pipeline (+0x6C), or the module's default one (word 0x3C of the module globals at
// offset 0x6B4190) when obj has none, with 0x249038 RxPipelineExecute(pipeline, obj, 1). Clears the flags again
// and returns what that returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0025edd0 {
PS2X_DECOMP(0x25EDD0, ExecuteObjectPipeline, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint64_t flags = reg64(ctx, 5) | 0x40000000u;
    const uint32_t gp = reg(ctx, 28);
    g.st32(gp - 0x79E8u, static_cast<uint32_t>(flags));
    uint32_t pipeline = g.ld32(static_cast<uint32_t>(obj) + 0x6Cu);
    setReg(ctx, 2, 0x40000000u);
    if (pipeline == 0)
    {
        const uint32_t moduleGlobals = g.ld32(0x6B4190u) + rw_engine::kGlobals;
        pipeline = g.ld32(moduleGlobals + 0x3Cu);
        setReg(ctx, 3, moduleGlobals);
        setReg(ctx, 2, rw_engine::kGlobals);
    }
    setReg(ctx, 4, pipeline);
    setReg64(ctx, 5, obj);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x249038u);
    g.st32(gp - 0x79E8u, 0);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0025edd0

// ===== 0x25EE28 SetSlotField40 (was 0025ee28_SetSlotField40.cpp) =====
// 0x25EE28 SetSlotField40(value): +0x40 of the slot (block 0x730FC8) at the offset held at 0x6B4190 = value, or that
// slot's +0x58 when value is 0; returns it.
#include "ps2x_decomp.h"
namespace fn_0025ee28 {
PS2X_DECOMP(0x25EE28, SetSlotField40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t off = g.ld32(0x6B4190u);
    uint64_t value = reg64(ctx, 4);
    if (value == 0)
        value = sext(g.ld32(0x730FC8u + off + 0x58));
    g.st32(0x730FC8u + off + 0x40, static_cast<uint32_t>(value));
    setReg64(ctx, 2, value);
    retVoid(ctx);
}
} // namespace fn_0025ee28

// ===== 0x25EE58 SetSlotField3C (was 0025ee58_SetSlotField3C.cpp) =====
// 0x25EE58 SetSlotField3C(value): +0x3C of the slot (block 0x730FC8) at the offset held at 0x6B4190 = value, or that
// slot's +0x54 when value is 0; returns it.
#include "ps2x_decomp.h"
namespace fn_0025ee58 {
PS2X_DECOMP(0x25EE58, SetSlotField3C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t off = g.ld32(0x6B4190u);
    uint64_t value = reg64(ctx, 4);
    if (value == 0)
        value = sext(g.ld32(0x730FC8u + off + 0x54));
    g.st32(0x730FC8u + off + 0x3C, static_cast<uint32_t>(value));
    setReg64(ctx, 2, value);
    retVoid(ctx);
}
} // namespace fn_0025ee58
