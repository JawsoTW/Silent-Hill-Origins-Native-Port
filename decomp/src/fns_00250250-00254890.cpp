// Hand-written game functions 0x250250 to 0x254890 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x250250 CreateEntryTable250250
//   0x2503D0 HAnimHierarchyDestroy
//   0x250480 CreateSubTable250480
//   0x250638 RpHAnimHierarchyAttach
//   0x250668 ClearEntriesC
//   0x2506A0 GetField8_2506A0
//   0x2506B0 GetAtBase6B41A0Plus4
//   0x2506C8 GetAtBase6B41A0
//   0x2506E0 FindIndex16
//   0x250738 UpdateHierarchyMatrices
//   0x250BC8 UpdateHierarchyMatricesEx
//   0x251120 MatrixFromQuatPos
//   0x251230 InterpolateKeyFrame
//   0x251868 SlerpKeyframe
//   0x251E88 ReadNamedEntries251E88
//   0x251F68 WriteNamedEntries
//   0x252028 CountTimes24_252028
//   0x252038 RelativeKeyframe
//   0x2521A8 CombineKeyframes
//   0x252300 RunSectorHook
//   0x252418 SplitBBox252418
//   0x252530 SegmentLength
//   0x252580 BuildLeafBounds
//   0x2526B0 SetupSectorBounds
//   0x252918 UpdateWorldSector735618
//   0x252998 ReleasePluginList561C
//   0x252A28 PickContainingBox
//   0x252B00 MeasureObject252B00
//   0x252B70 TestPluginBit
//   0x252BD0 OpenWorldSectorModule
//   0x252C48 Close252D90And252998
//   0x252C80 InitPluginData735620
//   0x252CB8 ResetPluginData5620
//   0x252D20 EnableHandlerOnce
//   0x252D90 ReleasePlugin561C
//   0x252DF8 LookupEntry735620
//   0x252E28 ReadPluginWords735620
//   0x252EA8 ReadPluginBlock735620
//   0x252F40 PluginFlag561C
//   0x252F60 WritePluginWords561C
//   0x252FC0 ReadWorldSectorHeader
//   0x253048 WorldSectorPluginAttach
//   0x253150 FreeChain58
//   0x2531B0 FreeLinkedList
//   0x253210 CountCallback
//   0x253270 CountWith253210
//   0x2532D0 ReadGlobals6B3F98
//   0x253348 WriteBounds253348
//   0x2533B0 HasData6C
//   0x2533D8 ReadGlobals6B3FA0
//   0x253450 WriteBounds253450
//   0x2534B8 HasData7C
//   0x2534F0 AddToField0
//   0x253500 StreamReadSector
//   0x253A30 StreamReadSplitNode
//   0x253DD8 StreamReadWorld
//   0x2542C0 DecrementCount6B3F94
//   0x2542E0 IncCount3F94
//   0x254300 Call2557E0
//   0x254320 Call2554D0
//   0x254340 ReadGlobals6B3FB0
//   0x2543B8 WriteBounds2543B8
//   0x254420 HasData6CB
//   0x254448 IncWordReturnA0
//   0x254470 MarkFrameDirty
//   0x2544B8 DestroyWithOwner249038
//   0x254520 AddWorldChild254520
//   0x2545C0 DestroyArrayItems
//   0x254650 StreamReadObjectList
//   0x254800 ClearPlugin7A48
//   0x254820 ReturnA0_254820
//   0x254828 ClearPlugin7A44
//   0x254848 ReturnA0_254848
//   0x254850 DestroyPluginAndObject254850
//   0x254890 DestroyPluginAndObject254890

// ===== 0x250250 CreateEntryTable250250 (was 00250250_CreateEntryTable250250.cpp) =====
// 0x250250 CreateEntryTable250250(count, values, keys, flags, extra): takes a header off the free list at 0x6B41A4
// (hint 0x3011E) and fills it: +0 flags, +4 count, +0x14 0, +0x18 itself, +0x20 0x276380(count, extra). Unless
// flags bit 1 is set it also allocates count * 64 + 15 bytes (+0xC the block, +8 it rounded up to 16). +0x10 gets
// count 16-byte entries: +0 keys[i] (when keys is given), +4 i, +8 values[i] (when values is given), +0xC 0.
// The header is not checked for NULL, as in the game.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00250250 {
PS2X_DECOMP(0x250250, CreateEntryTable250250, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int32_t count = static_cast<int32_t>(arg(ctx, 0));
    const uint32_t values = arg(ctx, 1), keys = arg(ctx, 2), flags = arg(ctx, 3), extra = arg(ctx, 4);
    const uint32_t hint = 0x3011Eu;
    const uint32_t table =
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(0x6B41A4u), hint});
    g.st32(table + 0x20u, call(rdram, ctx, runtime, 0x276380u, {static_cast<uint32_t>(count), extra}));
    g.st32(table + 0x00u, flags);
    g.st32(table + 0x04u, static_cast<uint32_t>(count));
    g.st32(table + 0x14u, 0);
    if ((flags & 2u) == 0)
    {
        const uint32_t block =
            call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {(static_cast<uint32_t>(count) << 6) | 0xFu, hint});
        g.st32(table + 0x0Cu, block);
        g.st32(table + 0x08u, (block + 0xFu) & 0xFFFFFFF0u);
    }
    else
    {
        g.st32(table + 0x08u, 0);
        g.st32(table + 0x0Cu, 0);
    }
    g.st32(table + 0x10u,
           call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {static_cast<uint32_t>(count) << 4, hint}));
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t at = 16u * static_cast<uint32_t>(i);
        g.st32(g.ld32(table + 0x10u) + at + 0xCu, 0);
        if (keys != 0)
            g.st32(g.ld32(table + 0x10u) + at, g.ld32(keys + 4u * i));
        g.st32(g.ld32(table + 0x10u) + at + 4u, static_cast<uint32_t>(i));
        if (values != 0)
            g.st32(g.ld32(table + 0x10u) + at + 8u, g.ld32(values + 4u * i));
    }
    g.st32(table + 0x18u, table);
    return ret(ctx, table);
}
} // namespace fn_00250250

// ===== 0x2503D0 HAnimHierarchyDestroy (was 002503d0_HAnimHierarchyDestroy.cpp) =====
// 0x2503D0 HAnimHierarchyDestroy(hierarchy) (RenderWare RpHAnim): frees what the hierarchy owns, unless flags (+0)
// bit 1 says it shares it all: the matrix array (+0xC, unless flags bit 2) and the node info (+0x10), clearing
// both and +8; destroys its animation (+0x20, 0x276428); gives it back to its free list (word at 0x6B41A4) through
// memoryFuncs freeListFree; and clears the back pointer in its frame (+0x14, at the hierarchy plugin offset in
// gp-0x6ED0, +4) if it has one. Returns NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002503d0 {
PS2X_DECOMP(0x2503D0, HAnimHierarchyDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t hierarchy = reg64(ctx, 4);
    const uint32_t h = static_cast<uint32_t>(hierarchy);
    const uint32_t flags = g.ld32(h);
    const uint32_t frame = g.ld32(h + 0x14u);
    if ((flags & 1u) == 0)
    {
        if ((flags & 2u) == 0)
            call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {g.ld32(h + 0xCu)});
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {g.ld32(h + 0x10u)});
    }
    const uint32_t animation = g.ld32(h + 0x20u);
    g.st32(h + 0xCu, 0);
    g.st32(h + 8u, 0);
    g.st32(h + 0x10u, 0);
    call(rdram, ctx, runtime, 0x276428u, {animation});
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg64(ctx, 5, hierarchy);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {g.ld32(0x6B41A4u)});
    const uint32_t pluginOffset = g.ld32(reg(ctx, 28) - 0x6ED0u);
    setReg(ctx, 2, pluginOffset);
    if (frame != 0)
        g.st32(frame + pluginOffset + 4u, 0);
    return ret(ctx, 0);
}
} // namespace fn_002503d0

// ===== 0x250480 CreateSubTable250480 (was 00250480_CreateSubTable250480.cpp) =====
// 0x250480 CreateSubTable250480(table, index, flags, extra): makes a view of one entry of an entry table (see
// 0x250250): a header off the free list at 0x6B41A4 (hint 0x3011E) with +0 flags | 1, +4 the number of entries
// the entry spans (entry bit 1 opens a nested group, bit 0 closes one), +0x20 0x276590(table+0x20, index, span,
// extra), +0x1C the index of the entry's parent (worked out with a stack of open groups on the game's own frame;
// -1 for none), +0x14 the entry's +0xC, +0xC 0, +8 table+8's block + index * 64, +0x10 the entry, +0x18 the table.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_00250480 {
PS2X_DECOMP(0x250480, CreateSubTable250480, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), index = arg(ctx, 1), flags = arg(ctx, 2), extra = arg(ctx, 3);
    Frame frame(ctx, 0x110);
    const int saved[] = {17, 18, 19, 21, 16, 20, 22, 23};
    const uint32_t at[] = {0xF0, 0xE0, 0xD0, 0xB0, 0x100, 0xC0, 0xA0, 0x90};
    for (int i = 0; i < 8; ++i)
        std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
    st<uint64_t>(rdram, frame.at(0x80), reg64(ctx, 31));
    const uint32_t offset = index << 4;
    uint32_t entry = g.ld32(table + 0x10u) + offset;
    uint32_t open = (g.ld32(entry + 8u) & 1u) == 0 ? 1u : 0u, span = 1;
    entry += 0x10u;
    while (open != 0)
    {
        const uint32_t bits = g.ld32(entry + 8u);
        ++span;
        if (bits & 2u)
            ++open;
        open -= bits & 1u;
        entry += 0x10u;
    }
    setReg(ctx, 7, 0); // a3: the group counter, back at 0
    const uint32_t view = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(0x6B41A4u), 0x3011Eu});
    g.st32(view, flags | 1u);
    g.st32(view + 4u, span);
    g.st32(view + 0x20u, call(rdram, ctx, runtime, 0x276590u, {g.ld32(table + 0x20u), index, span, extra}));
    if (index == 0)
        g.st32(view + 0x1Cu, 0xFFFFFFFFu);
    else
    {
        uint32_t top = frame.at(0), parent = 0xFFFFFFFFu;
        for (int32_t j = 0; j < static_cast<int32_t>(index); ++j)
        {
            if (g.ld32(g.ld32(table + 0x10u) + 16u * j + 8u) & 2u)
            {
                g.st32(top, parent);
                top += 4u;
            }
            parent = static_cast<uint32_t>(j);
            if (g.ld32(g.ld32(table + 0x10u) + 16u * j + 8u) & 1u)
            {
                top -= 4u;
                parent = g.ld32(top);
            }
        }
        g.st32(view + 0x1Cu, parent);
    }
    g.st32(view + 0x14u, g.ld32(offset + g.ld32(table + 0x10u) + 0xCu));
    g.st32(view + 0xCu, 0);
    g.st32(view + 8u, g.ld32(table + 8u) + (index << 6));
    g.st32(view + 0x18u, table);
    g.st32(view + 0x10u, g.ld32(table + 0x10u) + offset);
    return ret(ctx, view);
}
} // namespace fn_00250480

// ===== 0x250638 RpHAnimHierarchyAttach (was 00250638_RpHAnimHierarchyAttach.cpp) =====
// 0x250638 RpHAnimHierarchyAttach(hierarchy) (RenderWare HAnim): finds the frame of every node under the
// hierarchy's parent frame (+0x14): 0x24FA40(parentFrame, hierarchy). Returns hierarchy.
#include "ps2x_decomp.h"
namespace fn_00250638 {
PS2X_DECOMP(0x250638, RpHAnimHierarchyAttach, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const uint64_t hierarchy = reg64(ctx, 4);
    setReg64(ctx, 5, hierarchy);
    setReg(ctx, 4, g.ld32(static_cast<uint32_t>(hierarchy) + 0x14));
    call(rdram, ctx, runtime, 0x24FA40u);
    setReg64(ctx, 2, hierarchy);
    retVoid(ctx);
}
} // namespace fn_00250638

// ===== 0x250668 ClearEntriesC (was 00250668_ClearEntriesC.cpp) =====
// 0x250668 ClearEntriesC(obj): +0xC of each of the obj+4 16-byte entries at obj+0x10 = 0; returns obj.
#include "ps2x_decomp.h"
namespace fn_00250668 {
PS2X_DECOMP(0x250668, ClearEntriesC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 4)); ++i)
        g.st32(g.ld32(obj + 0x10) + (static_cast<uint32_t>(i) << 4) + 0xC, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00250668

// ===== 0x2506A0 GetField8_2506A0 (was 002506a0_GetField8_2506A0.cpp) =====
// 0x2506A0 GetField8_2506A0(obj): returns obj's word at +8.
#include "ps2x_decomp.h"
namespace fn_002506a0 {
PS2X_DECOMP(0x2506A0, GetField8_2506A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 8u));
}
} // namespace fn_002506a0

// ===== 0x2506B0 GetAtBase6B41A0Plus4 (was 002506b0_GetAtBase6B41A0Plus4.cpp) =====
// 0x2506B0 GetAtBase6B41A0Plus4(value): the word at off + 4 + the base held at 0x6B41A0.
#include "ps2x_decomp.h"
namespace fn_002506b0 {
PS2X_DECOMP(0x2506B0, GetAtBase6B41A0Plus4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, g.ld32(value + g.ld32(0x6B41A0u) + 4));
}
} // namespace fn_002506b0

// ===== 0x2506C8 GetAtBase6B41A0 (was 002506c8_GetAtBase6B41A0.cpp) =====
// 0x2506C8 GetAtBase6B41A0(value): the word at off + the base held at 0x6B41A0.
#include "ps2x_decomp.h"
namespace fn_002506c8 {
PS2X_DECOMP(0x2506C8, GetAtBase6B41A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, g.ld32(value + g.ld32(0x6B41A0u)));
}
} // namespace fn_002506c8

// ===== 0x2506E0 FindIndex16 (was 002506e0_FindIndex16.cpp) =====
// 0x2506E0 FindIndex16(table, key): the index of the first 16-byte entry (array at table->+0x10, count at +4) whose
// +0 word is key, or -1.
#include "ps2x_decomp.h"
namespace fn_002506e0 {
PS2X_DECOMP(0x2506E0, FindIndex16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), key = arg(ctx, 1);
    const uint32_t entries = g.ld32(table + 0x10);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(table + 4)); ++i)
        if (g.ld32(entries + static_cast<uint32_t>(i) * 16) == key)
            return ret(ctx, static_cast<uint32_t>(i));
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_002506e0

// ===== 0x250738 UpdateHierarchyMatrices (was 00250738_UpdateHierarchyMatrices.cpp) =====
// 0x250738 UpdateHierarchyMatrices(hierarchy): rebuilds the frame matrices of an animated hierarchy {flags +0,
// node count +4, nodes +0x10 (0x10 each: flags +8, frame +0xC), the root frame +0x14, the interpolator +0x20}.
// The parent matrix (sp+0x800) is the root frame's parent's world matrix: 0x226528(parent) when 0x226140(parent)
// says it is clean, else its local matrix times each ancestor's (0x24B670), or the identity without a parent. Each
// node's keyframe (from interpolator+0x4C, stride interpolator+0x24) becomes a local matrix at sp+0x840: inline
// for the standard quaternion keyframe (interpolator+0x3C == 0x251120), else through that function; then
// world = local * parent (sp+0x880). The node's frame gets the local matrix (flags 0x1000; 0x2264B8(frame) unless
// flags 0x2000) and, with flags 0x2000, the world matrix too (+0x50, frame byte 3: clear 4, set 8; the root frame
// linked once into the dirty list at 0x731084). Node flags +8 & 3 drive the matrix stack at sp+0x40: 1 pops into
// the parent, 2 pushes the parent then makes the world matrix the parent, 0 makes it the parent, 3 keeps it.
// Returns 1. Registers (128-bit moves included) are left as the original leaves them.
// 0x9B0-byte frame: the matrix stack +0x40, parent +0x800, local +0x840, world +0x880, temporaries +0x8C0..+0x8E8,
// stride +0x8F0, ra +0x900, fp +0x910, s7..s0 +0x920..+0x990, f20 +0x9A0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_00250738 {
PS2X_DECOMP(0x250738, UpdateHierarchyMatrices, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    // 128-bit lq / sq on the GPRs
    const auto lq = [&](int r, uint32_t a) {
        a &= ~0xFu;
        const uint64_t w[2] = {g.ld64(a), g.ld64(a + 8u)};
        std::memcpy(&ctx->r[r], w, 16);
    };
    const auto sq = [&](int r, uint32_t a) {
        a &= ~0xFu;
        uint64_t w[2];
        std::memcpy(w, &ctx->r[r], 16);
        g.st64(a, w[0]);
        g.st64(a + 8u, w[1]);
    };
    const uint64_t hier64 = reg64(ctx, 4);
    const uint32_t hier = static_cast<uint32_t>(hier64);
    Frame f(ctx, 0x9B0);
    const uint32_t sp = f.at(0);
    uint64_t s[16], fpSave[2]; // s0-s7, fp
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x990u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x998u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x910u), fpSave[0]);
    g.st64(f.at(0x918u), fpSave[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x900u), ra);
    const float f20 = ctx->f[20];
    g.stf(sp + 0x9A0u, f20);
    const uint32_t parentM = sp + 0x800u, localM = sp + 0x840u, worldM = sp + 0x880u;
    const uint32_t flags = g.ld32(hier);
    setReg64(ctx, 30, sx(flags));
    setReg64(ctx, 20, hier64);
    const uint32_t rootRec = g.ld32(hier + 0x14u);
    setReg(ctx, 2, rootRec);
    uint32_t anc = g.ld32(rootRec + 4u); // the root frame's parent
    const uint32_t keepWorld = flags & 0x2000u;
    if (anc == 0)
    {
        // no parent: the identity
        const uint32_t m = g.ld32(parentM + 0xCu) | 0x20003u;
        setReg(ctx, 3, m);
        setReg(ctx, 2, 0x20003u);
        setReg(ctx, 1, 0x3F800000u);
        ctx->f[0] = 0.0f;
        ctx->f[1] = 1.0f;
        g.stf(parentM + 0x30u, 0.0f);
        g.stf(parentM, 1.0f);
        g.st32(parentM + 0xCu, m);
        g.stf(parentM + 0x28u, 1.0f);
        g.stf(parentM + 0x14u, 1.0f);
        for (const uint32_t o : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
            g.stf(parentM + o, 0.0f);
    }
    else
    {
        setReg(ctx, 4, anc);
        call(rdram, ctx, runtime, 0x226140u);
        if (reg64(ctx, 2) == 0)
        {
            // clean: its world matrix
            setReg(ctx, 4, anc);
            call(rdram, ctx, runtime, 0x226528u);
            const uint32_t w = reg(ctx, 2);
            lq(3, w);
            sq(3, parentM);
            lq(4, w + 0x10u);
            sq(4, parentM + 0x10u);
            lq(3, w + 0x20u);
            sq(3, parentM + 0x20u);
            lq(4, w + 0x30u);
            sq(4, parentM + 0x30u);
        }
        else
        {
            // its local matrix times each ancestor's
            lq(3, anc + 0x10u);
            sq(3, parentM);
            lq(2, anc + 0x20u);
            sq(2, parentM + 0x10u);
            lq(3, anc + 0x30u);
            sq(3, parentM + 0x20u);
            lq(2, anc + 0x40u);
            sq(2, parentM + 0x30u);
            for (anc = g.ld32(anc + 4u); anc != 0;)
            {
                lq(8, parentM);
                setReg(ctx, 6, anc + 0x10u);
                lq(7, parentM + 0x10u);
                setReg(ctx, 4, parentM);
                lq(3, parentM + 0x20u);
                setReg(ctx, 5, localM);
                lq(2, parentM + 0x30u);
                sq(8, localM);
                sq(7, localM + 0x10u);
                sq(3, localM + 0x20u);
                sq(2, localM + 0x30u);
                call(rdram, ctx, runtime, 0x24B670u);
                anc = g.ld32(anc + 4u);
                lq(8, parentM);
            }
        }
    }
    // the root frame goes on the dirty list once (world matrices kept)
    if (keepWorld != 0)
    {
        setReg(ctx, 3, g.ld32(hier + 0x14u));
        const uint32_t frame = g.ld32(g.ld32(hier + 0x14u) + 0xA0u);
        setReg(ctx, 4, frame);
        setReg(ctx, 2, g.ld8(frame + 3u) & 3u);
        if ((g.ld8(frame + 3u) & 3u) == 0)
        {
            const uint32_t head = 0x731084u;
            setReg(ctx, 5, 0x730000u);
            const uint32_t old = g.ld32(head);
            g.st32(frame + 8u, old);
            g.st32(g.ld32(g.ld32(hier + 0x14u) + 0xA0u) + 0xCu, head);
            setReg(ctx, 6, g.ld32(head));
            g.st32(g.ld32(head) + 4u, g.ld32(g.ld32(hier + 0x14u) + 0xA0u) + 8u);
            g.st32(head, g.ld32(g.ld32(hier + 0x14u) + 0xA0u) + 8u);
            setReg(ctx, 3, g.ld32(hier + 0x14u));
            const uint32_t fr = g.ld32(g.ld32(hier + 0x14u) + 0xA0u);
            setReg(ctx, 4, fr);
            const uint32_t b = g.ld8(fr + 3u) | 2u;
            setReg(ctx, 2, b);
            g.st8(fr + 3u, static_cast<uint8_t>(b));
        }
    }
    const uint32_t interp = g.ld32(hier + 0x20u);
    uint32_t stack = sp + 0x40u; // s2
    const int32_t count = static_cast<int32_t>(g.ld32(hier + 4u));
    setReg64(ctx, 3, sx(static_cast<uint32_t>(count)));
    const uint32_t make = g.ld32(interp + 0x3Cu);
    uint32_t key = interp + 0x4Cu;
    g.st32(sp + 0x8F0u, g.ld32(interp + 0x24u));
    setReg(ctx, 2, g.ld32(interp + 0x24u));
    uint32_t node = g.ld32(hier + 0x10u);
    if (count > 0)
    {
        setReg(ctx, 1, 0x3F800000u);
        const float one = fbits(0x3F800000u);
        ctx->f[20] = one;
        int32_t k = 0;
        do
        {
            setReg(ctx, 2, 0x251120u);
            setReg(ctx, 5, key);
            if (make != 0x251120u)
            {
                setReg(ctx, 4, localM);
                call(rdram, ctx, runtime, make);
            }
            else
            {
                // the quaternion {x +8, y +0xC, z +0x10, w +0x14} and the translation +0x18..
                const float y = g.ldf(key + 0xCu), x = g.ldf(key + 8u), z = g.ldf(key + 0x10u), w = g.ldf(key + 0x14u);
                setReg(ctx, 2, 3);
                const float yy = mul_s(y, y), xx = mul_s(x, x), zz = mul_s(z, z);
                g.st32(localM + 0xCu, 3);
                const float wz = mul_s(w, z), yz = mul_s(y, z), wx = mul_s(w, x), zx = mul_s(z, x), wy = mul_s(w, y);
                g.stf(sp + 0x8C4u, yy);
                g.stf(sp + 0x8C0u, xx);
                g.stf(sp + 0x8C8u, zz);
                g.stf(sp + 0x8E8u, wz);
                g.stf(sp + 0x8D0u, yz);
                const float xxyy = add_s(xx, yy);
                g.st32(localM + 0x30u, 0);
                const float xy = mul_s(x, y);
                g.stf(sp + 0x8D4u, zx);
                const float xxzz = add_s(xx, zz);
                g.stf(sp + 0x8E0u, wx);
                const float yyzz = add_s(yy, zz);
                g.stf(sp + 0x8E4u, wy);
                const float zxwy = add_s(zx, wy);
                g.stf(sp + 0x8D8u, xy);
                const float xywz = sub_s(xy, wz);
                g.st32(localM + 0x34u, 0);
                const float yzwx = sub_s(yz, wx);
                g.st32(localM + 0x38u, 0);
                const float a00 = sub_s(one, add_s(yyzz, yyzz)), a11 = sub_s(one, add_s(xxzz, xxzz));
                const float a22 = sub_s(one, add_s(xxyy, xxyy));
                const float a01 = add_s(xy, wz), a02 = sub_s(zx, wy), a12 = add_s(yz, wx);
                g.stf(localM, a00);
                g.stf(localM + 4u, add_s(a01, a01));
                g.stf(localM + 8u, add_s(a02, a02));
                g.stf(localM + 0x10u, add_s(xywz, xywz));
                g.stf(localM + 0x14u, a11);
                g.stf(localM + 0x18u, add_s(a12, a12));
                g.stf(localM + 0x20u, add_s(zxwy, zxwy));
                g.stf(localM + 0x24u, add_s(yzwx, yzwx));
                g.stf(localM + 0x28u, a22);
                ctx->f[0] = g.ldf(key + 0x18u);
                g.stf(localM + 0x30u, ctx->f[0]);
                ctx->f[1] = g.ldf(key + 0x1Cu);
                g.stf(localM + 0x34u, ctx->f[1]);
                ctx->f[0] = g.ldf(key + 0x20u);
                g.stf(localM + 0x38u, ctx->f[0]);
            }
            // world = local * parent
            setReg(ctx, 5, localM);
            setReg(ctx, 4, worldM);
            setReg(ctx, 6, parentM);
            call(rdram, ctx, runtime, 0x24B670u);
            // the node's frame: the local matrix, and the world matrix when kept
            const uint32_t frame = g.ld32(node + 0xCu);
            setReg(ctx, 2, flags & 0x1000u);
            if (frame != 0)
            {
                lq(2, localM);
                if (flags & 0x1000u)
                {
                    sq(2, frame + 0x10u);
                    lq(3, localM + 0x10u);
                    sq(3, frame + 0x20u);
                    lq(2, localM + 0x20u);
                    sq(2, frame + 0x30u);
                    lq(3, localM + 0x30u);
                    sq(3, frame + 0x40u);
                    if (keepWorld == 0)
                    {
                        setReg(ctx, 4, frame);
                        call(rdram, ctx, runtime, 0x2264B8u);
                    }
                }
                if (keepWorld != 0)
                {
                    lq(2, worldM);
                    uint32_t b = g.ld8(frame + 3u);
                    sq(2, frame + 0x50u);
                    b &= 0xFBu;
                    lq(3, worldM + 0x10u);
                    b |= 8u;
                    setReg(ctx, 4, b);
                    sq(3, frame + 0x60u);
                    lq(2, worldM + 0x20u);
                    sq(2, frame + 0x70u);
                    lq(3, worldM + 0x30u);
                    g.st8(frame + 3u, static_cast<uint8_t>(b));
                    sq(3, frame + 0x80u);
                }
            }
            // the matrix stack
            const uint32_t op = g.ld32(node + 8u) & 3u;
            setReg(ctx, 2, g.ld32(node + 8u));
            setReg(ctx, 3, 1);
            setReg(ctx, 4, op);
            bool newParent = false;
            if (op == 1)
            {
                // pop
                stack -= 0x40u;
                lq(2, stack);
                sq(2, parentM);
                lq(3, stack + 0x10u);
                sq(3, parentM + 0x10u);
                lq(2, stack + 0x20u);
                sq(2, parentM + 0x20u);
                lq(3, stack + 0x30u);
                sq(3, parentM + 0x30u);
            }
            else if (op >= 2)
            {
                lq(2, parentM);
                if (op == 2)
                {
                    // push
                    sq(2, stack);
                    lq(3, parentM + 0x10u);
                    sq(3, stack + 0x10u);
                    lq(2, parentM + 0x20u);
                    sq(2, stack + 0x20u);
                    lq(3, parentM + 0x30u);
                    sq(3, stack + 0x30u);
                    stack += 0x40u;
                    newParent = true;
                }
            }
            else
                newParent = true;
            if (newParent)
            {
                lq(2, worldM);
                lq(3, worldM + 0x10u);
                lq(4, worldM + 0x20u);
                lq(5, worldM + 0x30u);
                sq(2, parentM);
                sq(3, parentM + 0x10u);
                sq(4, parentM + 0x20u);
                sq(5, parentM + 0x30u);
            }
            ++k;
            setReg(ctx, 3, g.ld32(sp + 0x8F0u));
            node += 0x10u;
            key += g.ld32(sp + 0x8F0u);
            setReg(ctx, 2, k < static_cast<int32_t>(g.ld32(hier + 4u)) ? 1u : 0u);
        } while (k < static_cast<int32_t>(g.ld32(hier + 4u)));
    }
    setReg(ctx, 2, 1);
    std::memcpy(&ctx->r[16], s, sizeof s);
    std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
    ctx->f[20] = g.ldf(sp + 0x9A0u);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_00250738

// ===== 0x250BC8 UpdateHierarchyMatricesEx (was 00250bc8_UpdateHierarchyMatricesEx.cpp) =====
// 0x250BC8 UpdateHierarchyMatricesEx(hierarchy): the general form of 0x250738 (which it hands flag 2 to, returning
// its result). The hierarchy {flags +0, node count +4, output matrices +8 (0x40 each), nodes +0x10, the root
// frame +0x14, a matrix array +0x18 with an index +0x1C (flag 1), the interpolator +0x20}. The parent of the first
// node is: with flag 1 and an index, the array's matrix (+8 + index*0x40; with flags 0x6000 both set the base below
// is also built, from the array's frame +0x14); else with 0x4000 the identity at sp+0x40 (the base built only with
// 0x2000); else the base at sp+0 from the root frame. The base is the root frame's parent's world matrix
// (0x226528 when 0x226140 says it is clean, else its local matrix times each ancestor's, or the identity). Each
// node: its keyframe to a local matrix at sp+0x100 (inline for 0x251120, else the interpolator's function), output
// = local * parent (0x24B670); the frame gets the local matrix with flags 0x1000 (0x2264B8 unless 0x2000) and with
// 0x2000 its world matrix (+0x50: output * base with 0x4000, else the output; byte 3: clear 4, set 8; the root
// frame linked into the dirty list at 0x731084 once). The node's flags +8 & 3: 1 pops the parent pointer from the
// stack at sp+0x84, 2 pushes it and makes this output the parent, 0 makes this output the parent, 3 keeps it.
// Returns 1. Registers (128-bit moves included) are left as the original leaves them.
// 0x230-byte frame: base +0, identity +0x40, the parent stack +0x84, local +0x100, temporaries +0x140..+0x168,
// stride / maker / node index +0x170 / +0x174 / +0x178, ra +0x180, fp +0x190, s7..s0 +0x1A0..+0x210, f20 +0x220.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_00250bc8 {
PS2X_DECOMP(0x250BC8, UpdateHierarchyMatricesEx, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const auto lq = [&](int r, uint32_t a) {
        a &= ~0xFu;
        const uint64_t w[2] = {g.ld64(a), g.ld64(a + 8u)};
        std::memcpy(&ctx->r[r], w, 16);
    };
    const auto sq = [&](int r, uint32_t a) {
        a &= ~0xFu;
        uint64_t w[2];
        std::memcpy(w, &ctx->r[r], 16);
        g.st64(a, w[0]);
        g.st64(a + 8u, w[1]);
    };
    const uint64_t hier64 = reg64(ctx, 4);
    const uint32_t hier = static_cast<uint32_t>(hier64);
    Frame f(ctx, 0x230);
    const uint32_t sp = f.at(0);
    uint64_t s[16], fpSave[2]; // s0-s7, fp
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x210u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x218u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x190u), fpSave[0]);
    g.st64(f.at(0x198u), fpSave[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x180u), ra);
    g.stf(sp + 0x220u, ctx->f[20]);
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], s, sizeof s);
        std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
        ctx->f[20] = g.ldf(sp + 0x220u);
        setReg64(ctx, 31, ra);
        retVoid(ctx);
    };
    setReg(ctx, 8, 0);
    const uint32_t flags = g.ld32(hier);
    setReg(ctx, 6, 0);
    if (flags & 2u)
    {
        call(rdram, ctx, runtime, 0x250738u); // returns its result
        return finish();
    }
    const auto identity = [&](uint32_t m) { // flags +0xC |= 0x20003 (v1 holds the old word)
        const uint32_t w = static_cast<uint32_t>(reg64(ctx, 3)) | 0x20003u;
        setReg(ctx, 2, 0x20003u);
        setReg(ctx, 1, 0x3F800000u);
        ctx->f[0] = 0.0f;
        ctx->f[1] = 1.0f;
        setReg(ctx, 3, w);
        g.stf(m + 0x30u, 0.0f);
        g.stf(m, 1.0f);
        g.st32(m + 0xCu, w);
        g.stf(m + 0x28u, 1.0f);
        g.stf(m + 0x14u, 1.0f);
        for (const uint32_t o : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
            g.stf(m + o, 0.0f);
    };
    const uint32_t keepWorld = flags & 0x2000u; // fp
    uint32_t parent = 0;                        // s6
    bool buildBase = false;                     // t0
    uint32_t root = 0;                          // a2
    bool parentDone = false;
    if (flags & 1u)
    {
        const uint32_t index = g.ld32(hier + 0x1Cu);
        setReg(ctx, 2, 0xFFFFFFFFu);
        setReg(ctx, 4, index << 6);
        if (index != 0xFFFFFFFFu)
        {
            const uint32_t array = g.ld32(hier + 0x18u);
            setReg(ctx, 7, array);
            setReg(ctx, 5, flags & 0x6000u);
            setReg(ctx, 3, 0x6000);
            setReg(ctx, 2, g.ld32(array + 8u));
            parent = g.ld32(array + 8u) + (index << 6);
            if ((flags & 0x6000u) == 0x6000u)
            {
                root = g.ld32(array + 0x14u);
                setReg(ctx, 6, root);
                buildBase = true;
                setReg(ctx, 8, 1);
            }
            parentDone = true;
        }
    }
    else
        setReg(ctx, 2, 0xFFFFFFFFu);
    if (!parentDone)
    {
        setReg(ctx, 2, flags & 0x4000u);
        setReg(ctx, 3, g.ld32(sp + 0x4Cu));
        if (flags & 0x4000u)
        {
            identity(sp + 0x40u);
            parent = sp + 0x40u;
            if (keepWorld)
            {
                buildBase = true;
                setReg(ctx, 8, 1);
                root = g.ld32(hier + 0x14u);
                setReg(ctx, 6, root);
            }
        }
        else
        {
            root = g.ld32(hier + 0x14u);
            setReg(ctx, 6, root);
            buildBase = true;
            setReg(ctx, 8, 1);
            parent = sp;
        }
    }
    // the base: the root frame's parent's world matrix
    if (buildBase)
    {
        setReg(ctx, 3, g.ld32(sp + 0xCu));
        uint32_t anc = root != 0 ? g.ld32(root + 4u) : 0u;
        if (root != 0)
        {
            setReg(ctx, 4, anc);
            setReg(ctx, 2, 0x20000u);
        }
        if (anc == 0)
        {
            setReg(ctx, 2, 0x20000u);
            identity(sp);
        }
        else
        {
            call(rdram, ctx, runtime, 0x226140u);
            if (reg64(ctx, 2) == 0)
            {
                setReg(ctx, 4, anc);
                call(rdram, ctx, runtime, 0x226528u);
                const uint32_t w = reg(ctx, 2);
                lq(3, w);
                sq(3, sp);
                lq(4, w + 0x10u);
                sq(4, sp + 0x10u);
                lq(3, w + 0x20u);
                sq(3, sp + 0x20u);
                lq(4, w + 0x30u);
                sq(4, sp + 0x30u);
            }
            else
            {
                lq(3, anc + 0x10u);
                sq(3, sp);
                lq(2, anc + 0x20u);
                sq(2, sp + 0x10u);
                lq(3, anc + 0x30u);
                sq(3, sp + 0x20u);
                lq(2, anc + 0x40u);
                sq(2, sp + 0x30u);
                for (anc = g.ld32(anc + 4u); anc != 0;)
                {
                    lq(8, sp);
                    setReg(ctx, 6, anc + 0x10u);
                    lq(7, sp + 0x10u);
                    setReg(ctx, 4, sp);
                    lq(3, sp + 0x20u);
                    setReg(ctx, 5, sp + 0x100u);
                    lq(2, sp + 0x30u);
                    sq(8, sp + 0x100u);
                    sq(7, sp + 0x110u);
                    sq(3, sp + 0x120u);
                    sq(2, sp + 0x130u);
                    call(rdram, ctx, runtime, 0x24B670u);
                    anc = g.ld32(anc + 4u);
                    lq(8, sp);
                }
            }
        }
    }
    // the root frame goes on the dirty list once (world matrices kept)
    if (keepWorld != 0)
    {
        setReg(ctx, 3, g.ld32(hier + 0x14u));
        const uint32_t frame = g.ld32(g.ld32(hier + 0x14u) + 0xA0u);
        setReg(ctx, 4, frame);
        setReg(ctx, 2, g.ld8(frame + 3u) & 3u);
        if ((g.ld8(frame + 3u) & 3u) == 0)
        {
            const uint32_t head = 0x731084u;
            setReg(ctx, 5, 0x730000u);
            g.st32(frame + 8u, g.ld32(head));
            g.st32(g.ld32(g.ld32(hier + 0x14u) + 0xA0u) + 0xCu, head);
            setReg(ctx, 6, g.ld32(head));
            g.st32(g.ld32(head) + 4u, g.ld32(g.ld32(hier + 0x14u) + 0xA0u) + 8u);
            g.st32(head, g.ld32(g.ld32(hier + 0x14u) + 0xA0u) + 8u);
            setReg(ctx, 3, g.ld32(hier + 0x14u));
            const uint32_t fr = g.ld32(g.ld32(hier + 0x14u) + 0xA0u);
            setReg(ctx, 4, fr);
            const uint32_t b = g.ld8(fr + 3u) | 2u;
            setReg(ctx, 2, b);
            g.st8(fr + 3u, static_cast<uint8_t>(b));
        }
    }
    const uint32_t interp = g.ld32(hier + 0x20u);
    uint32_t stack = sp + 0x84u; // s3
    const int32_t count = static_cast<int32_t>(g.ld32(hier + 4u));
    setReg64(ctx, 3, sx(static_cast<uint32_t>(count)));
    g.st32(sp + 0x178u, 0);
    uint32_t key = interp + 0x4Cu;
    setReg(ctx, 4, g.ld32(interp + 0x3Cu));
    g.st32(sp + 0x174u, g.ld32(interp + 0x3Cu));
    setReg(ctx, 2, g.ld32(interp + 0x24u));
    g.st32(sp + 0x170u, g.ld32(interp + 0x24u));
    uint32_t node = g.ld32(hier + 0x10u);
    uint32_t out = g.ld32(hier + 8u); // s2
    const uint32_t localM = sp + 0x100u;
    if (count > 0)
    {
        setReg(ctx, 1, 0x3F800000u);
        const float one = fbits(0x3F800000u);
        ctx->f[20] = one;
        do
        {
            const uint32_t make = g.ld32(sp + 0x174u);
            setReg(ctx, 3, 0x251120u);
            setReg(ctx, 2, make);
            setReg(ctx, 5, key);
            if (make != 0x251120u)
            {
                setReg(ctx, 4, localM);
                call(rdram, ctx, runtime, make);
            }
            else
            {
                const float y = g.ldf(key + 0xCu), x = g.ldf(key + 8u), z = g.ldf(key + 0x10u), w = g.ldf(key + 0x14u);
                setReg(ctx, 2, 3);
                const float yy = mul_s(y, y), xx = mul_s(x, x), zz = mul_s(z, z);
                g.st32(localM + 0xCu, 3);
                const float wz = mul_s(w, z), yz = mul_s(y, z), wx = mul_s(w, x), zx = mul_s(z, x), wy = mul_s(w, y);
                g.stf(sp + 0x144u, yy);
                g.stf(sp + 0x140u, xx);
                g.stf(sp + 0x148u, zz);
                g.stf(sp + 0x168u, wz);
                g.stf(sp + 0x150u, yz);
                const float xxyy = add_s(xx, yy);
                g.st32(localM + 0x30u, 0);
                const float xy = mul_s(x, y);
                g.stf(sp + 0x154u, zx);
                const float xxzz = add_s(xx, zz);
                g.stf(sp + 0x160u, wx);
                const float yyzz = add_s(yy, zz);
                g.stf(sp + 0x164u, wy);
                const float zxwy = add_s(zx, wy);
                g.stf(sp + 0x158u, xy);
                const float xywz = sub_s(xy, wz);
                g.st32(localM + 0x34u, 0);
                const float yzwx = sub_s(yz, wx);
                g.st32(localM + 0x38u, 0);
                const float a00 = sub_s(one, add_s(yyzz, yyzz)), a11 = sub_s(one, add_s(xxzz, xxzz));
                const float a22 = sub_s(one, add_s(xxyy, xxyy));
                const float a01 = add_s(xy, wz), a02 = sub_s(zx, wy), a12 = add_s(yz, wx);
                g.stf(localM, a00);
                g.stf(localM + 4u, add_s(a01, a01));
                g.stf(localM + 8u, add_s(a02, a02));
                g.stf(localM + 0x10u, add_s(xywz, xywz));
                g.stf(localM + 0x14u, a11);
                g.stf(localM + 0x18u, add_s(a12, a12));
                g.stf(localM + 0x20u, add_s(zxwy, zxwy));
                g.stf(localM + 0x24u, add_s(yzwx, yzwx));
                g.stf(localM + 0x28u, a22);
                ctx->f[0] = g.ldf(key + 0x18u);
                g.stf(localM + 0x30u, ctx->f[0]);
                ctx->f[1] = g.ldf(key + 0x1Cu);
                g.stf(localM + 0x34u, ctx->f[1]);
                ctx->f[0] = g.ldf(key + 0x20u);
                g.stf(localM + 0x38u, ctx->f[0]);
            }
            // output = local * parent
            setReg(ctx, 5, localM);
            setReg(ctx, 4, out);
            setReg(ctx, 6, parent);
            call(rdram, ctx, runtime, 0x24B670u);
            const uint32_t frame = g.ld32(node + 0xCu);
            setReg(ctx, 2, flags & 0x1000u);
            if (frame != 0)
            {
                lq(2, localM);
                if (flags & 0x1000u)
                {
                    sq(2, frame + 0x10u);
                    lq(3, localM + 0x10u);
                    sq(3, frame + 0x20u);
                    lq(2, localM + 0x20u);
                    sq(2, frame + 0x30u);
                    lq(3, localM + 0x30u);
                    sq(3, frame + 0x40u);
                    if (keepWorld == 0)
                    {
                        setReg(ctx, 4, frame);
                        call(rdram, ctx, runtime, 0x2264B8u);
                    }
                }
                if (keepWorld != 0)
                {
                    setReg(ctx, 2, flags & 0x4000u);
                    setReg(ctx, 4, frame + 0x50u);
                    if (flags & 0x4000u)
                    {
                        setReg(ctx, 5, out);
                        setReg(ctx, 6, sp);
                        call(rdram, ctx, runtime, 0x24B670u);
                    }
                    else
                    {
                        lq(2, out);
                        sq(2, frame + 0x50u);
                        lq(3, out + 0x10u);
                        sq(3, frame + 0x60u);
                        lq(2, out + 0x20u);
                        sq(2, frame + 0x70u);
                        lq(3, out + 0x30u);
                        sq(3, frame + 0x80u);
                    }
                    const uint32_t b = (g.ld8(frame + 3u) & 0xFBu) | 8u;
                    setReg(ctx, 2, b);
                    g.st8(frame + 3u, static_cast<uint8_t>(b));
                }
            }
            // the parent stack
            const uint32_t op = g.ld32(node + 8u) & 3u;
            setReg(ctx, 3, 1);
            setReg(ctx, 4, op);
            if (op == 1)
            {
                setReg(ctx, 2, 1);
                stack -= 4u;
                parent = g.ld32(stack);
            }
            else if (op == 0)
            {
                setReg(ctx, 2, 1);
                parent = out;
            }
            else
            {
                setReg(ctx, 2, 2);
                if (op == 2)
                {
                    g.st32(stack, parent);
                    stack += 4u;
                    parent = out;
                }
            }
            out += 0x40u;
            const uint32_t k = g.ld32(sp + 0x178u) + 1u;
            node += 0x10u;
            setReg(ctx, 4, g.ld32(sp + 0x170u));
            setReg(ctx, 3, k);
            g.st32(sp + 0x178u, k);
            key += g.ld32(sp + 0x170u);
            setReg(ctx, 2, static_cast<int32_t>(k) < static_cast<int32_t>(g.ld32(hier + 4u)) ? 1u : 0u);
        } while (static_cast<int32_t>(g.ld32(sp + 0x178u)) < static_cast<int32_t>(g.ld32(hier + 4u)));
    }
    setReg(ctx, 2, 1);
    finish();
}
} // namespace fn_00250bc8

// ===== 0x251120 MatrixFromQuatPos (was 00251120_MatrixFromQuatPos.cpp) =====
// 0x251120 MatrixFromQuatPos(matrix, key): the 3x4 matrix of a keyframe: the rotation of the quaternion (x, y, z, w)
// at key+8..+0x14 (rows: 1 - 2(yy + zz), 2(xy + wz), 2(zx - wy); 2(xy - wz), 1 - 2(xx + zz), 2(yz + wx); 2(zx + wy),
// 2(yz - wx), 1 - 2(xx + yy)), flags +0xC = 3 (also returned) and the position key+0x18..+0x20 at +0x30. The products are kept on the
// frame as the game does; f0 is the position's z.
// 0x30-byte frame (no calls, no ra). Reached only through a pointer.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_00251120 {
PS2X_DECOMP(0x251120, MatrixFromQuatPos, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = reg(ctx, 4), key = reg(ctx, 5);
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    const float x = g.ldf(key + 8u), y = g.ldf(key + 0xCu), z = g.ldf(key + 0x10u), w = g.ldf(key + 0x14u);
    const float xx = mul_s(x, x), yy = mul_s(y, y), zz = mul_s(z, z);
    const float wz = mul_s(w, z), yz = mul_s(y, z), wx = mul_s(w, x), zx = mul_s(z, x), wy = mul_s(w, y), xy = mul_s(x, y);
    g.st32(m + 0xCu, 3);
    g.st32(m + 0x30u, 0);
    g.st32(m + 0x34u, 0);
    g.st32(m + 0x38u, 0);
    g.stf(sp + 4u, yy);
    g.stf(sp, xx);
    g.stf(sp + 8u, zz);
    g.stf(sp + 0x10u, yz);
    g.stf(sp + 0x14u, zx);
    g.stf(sp + 0x20u, wx);
    g.stf(sp + 0x18u, xy);
    g.stf(sp + 0x24u, wy);
    g.stf(sp + 0x28u, wz);
    const auto twice = [](float v) { return add_s(v, v); };
    g.stf(m + 0x28u, sub_s(1.0f, twice(add_s(xx, yy))));
    g.stf(m, sub_s(1.0f, twice(add_s(yy, zz))));
    g.stf(m + 4u, twice(add_s(xy, wz)));
    g.stf(m + 8u, twice(sub_s(zx, wy)));
    g.stf(m + 0x10u, twice(sub_s(xy, wz)));
    g.stf(m + 0x14u, sub_s(1.0f, twice(add_s(xx, zz))));
    g.stf(m + 0x18u, twice(add_s(yz, wx)));
    g.stf(m + 0x20u, twice(add_s(zx, wy)));
    g.stf(m + 0x24u, twice(sub_s(yz, wx)));
    for (uint32_t c = 0; c < 3; ++c)
        g.st32(m + 0x30u + c * 4u, g.ld32(key + 0x18u + c * 4u));
    ctx->f[0] = g.ldf(m + 0x38u);
    ret(ctx, 3); // v0 still holds the flags word
}
} // namespace fn_00251120

// ===== 0x251230 InterpolateKeyFrame (was 00251230_InterpolateKeyFrame.cpp) =====
// 0x251230 InterpolateKeyFrame(out, a, b, time): blends two animation key frames {time +4, rotation quaternion
// +8..+0x14, translation +0x18..+0x20} at `time` (f12): t = (time - a.time) / (b.time - a.time). The translation is
// lerped. When the quaternions' dot product is negative, b's quaternion is negated in place (and the dot). At a dot
// of 0.999 or more the rotation is lerped too (weights 1 - t and t); else it is slerped: theta = acos(dot) (the
// single-precision fdlibm acos inlined, as in 0x257188), the weights sin((1 - t) theta) / sin(theta) and
// sin(t theta) / sin(theta) from an inline sine polynomial. A leaf; v0 is left as the original leaves it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_00251230 {
PS2X_DECOMP(0x251230, InterpolateKeyFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint32_t out = reg(ctx, 4), a = reg(ctx, 5), b = reg(ctx, 6);
    const float one = fbits(0x3F800000u), half = fbits(0x3F000000u);
    // the blend factor and the quaternions' dot product
    const float aTime = g.ldf(a + 4u);
    float t = div_s(sub_s(ctx->f[12], aTime), sub_s(g.ldf(b + 4u), aTime));
    float dot = add_s(add_s(add_s(mul_s(g.ldf(a + 8u), g.ldf(b + 8u)), mul_s(g.ldf(a + 0xCu), g.ldf(b + 0xCu))),
                            mul_s(g.ldf(a + 0x10u), g.ldf(b + 0x10u))),
                      mul_s(g.ldf(a + 0x14u), g.ldf(b + 0x14u)));
    for (uint32_t k = 0x18u; k <= 0x20u; k += 4u) // the translation
    {
        const float from = g.ldf(a + k);
        g.stf(out + k, add_s(from, mul_s(t, sub_s(g.ldf(b + k), from))));
    }
    if (lt_s(dot, 0.0f)) // the shorter way round: flip b
    {
        dot = neg_s(dot);
        for (uint32_t k = 8u; k <= 0x14u; k += 4u)
            g.stf(b + k, neg_s(g.ldf(b + k)));
    }
    uint64_t v0 = 1;
    float wa = sub_s(one, t), wb = t; // f14, f12
    if (!le_s(fbits(0x3F7FBE77u), dot))
    {
        // theta = acos(dot)
        const float pS0 = fbits(0x3E2AAAABu), pS1 = fbits(0xBEA6B090u), pS2 = fbits(0x3E4E0AA8u),
                    pS3 = fbits(0xBD241146u), pS4 = fbits(0x3A4F7F04u), pS5 = fbits(0x3811EF08u),
                    qS1 = fbits(0xC019D139u), qS2 = fbits(0x4001572Du), qS3 = fbits(0xBF303361u),
                    qS4 = fbits(0x3D9DC62Eu), pio2_lo = fbits(0x33A22168u), pio2_hi = fbits(0x3FC90FDAu);
        const auto rational = [&](float z) { // p(z) / q(z)
            float p = mul_s(z, pS5), q = mul_s(z, qS4);
            p = mul_s(z, add_s(p, pS4));
            q = mul_s(z, add_s(q, qS3));
            p = mul_s(z, add_s(p, pS3));
            q = mul_s(z, add_s(q, qS2));
            p = mul_s(z, add_s(p, pS2));
            q = mul_s(z, add_s(q, qS1));
            p = mul_s(z, add_s(p, pS1));
            q = add_s(q, one);
            p = mul_s(z, add_s(p, pS0));
            return div_s(p, q);
        };
        const float x = dot;
        const uint64_t hx = sx(std::bit_cast<uint32_t>(x)), ix = hx & 0x7FFFFFFFu; // a3, v1
        setReg64(ctx, 7, hx);
        setReg64(ctx, 3, ix);
        float theta; // f10
        if (static_cast<int64_t>(ix) > 0x3F7FFFFF) // |x| >= 1
        {
            v0 = 1;
            theta = static_cast<int64_t>(hx) > 0 ? 0.0f : fbits(0x40490FDBu);
        }
        else if (static_cast<int64_t>(ix) <= 0x3EFFFFFF) // |x| < 0.5
        {
            if (static_cast<int64_t>(ix) > 0x23000000)
            {
                v0 = 1;
                theta = sub_s(pio2_hi, sub_s(x, sub_s(pio2_lo, mul_s(x, rational(mul_s(x, x))))));
            }
            else
            {
                v0 = 0;
                theta = fbits(0x3FC90FDBu);
            }
        }
        else if (static_cast<int64_t>(hx) < 0) // x <= -0.5
        {
            v0 = 0x23000000u;
            const float z = mul_s(add_s(x, one), half);
            const float r = rational(z), s = sqrt_s(z);
            theta = sub_s(fbits(0x40490FDAu), add_s(add_s(s, sub_s(mul_s(r, s), pio2_lo)), add_s(s, sub_s(mul_s(r, s), pio2_lo))));
        }
        else // x >= 0.5
        {
            const float z = mul_s(sub_s(one, x), half);
            const float s = sqrt_s(z);
            const uint64_t dbits = sx(std::bit_cast<uint32_t>(s)) & 0xFFFFFFFFFFFFF000ull;
            v0 = 0xFFFFFFFFFFFFF000ull;
            setReg64(ctx, 3, dbits);
            const float df = fbits(static_cast<uint32_t>(dbits));
            const float c = div_s(sub_s(z, mul_s(df, df)), add_s(s, df));
            const float w = add_s(df, add_s(mul_s(rational(z), s), c));
            theta = add_s(w, w);
        }
        // the sine polynomial
        const float S1 = fbits(0xBE2AAAABu), S2 = fbits(0x3C088889u), S3 = fbits(0xB9500D01u), S4 = fbits(0x3638EF1Bu),
                    S5 = fbits(0xB2D72F34u), S6 = fbits(0x2F2EC9D3u);
        const auto sine = [&](float y) {
            const float y2 = mul_s(y, y);
            float p = mul_s(y2, S6);
            p = mul_s(y2, add_s(p, S5));
            p = mul_s(y2, add_s(p, S4));
            p = mul_s(y2, add_s(p, S3));
            p = add_s(mul_s(y2, add_s(p, S2)), S1);
            return add_s(y, mul_s(mul_s(y2, y), p));
        };
        const float inv = div_s(one, sine(theta));
        wa = mul_s(sine(mul_s(wa, theta)), inv);
        wb = mul_s(sine(mul_s(wb, theta)), inv);
    }
    // the rotation
    for (uint32_t k = 8u; k <= 0x14u; k += 4u)
    {
        const float fromB = mul_s(wb, g.ldf(b + k));
        g.stf(out + k, add_s(mul_s(wa, g.ldf(a + k)), fromB));
        ctx->f[0] = fromB;
    }
    setReg(ctx, 1, 0x3F800000u);
    setReg64(ctx, 2, v0);
    retVoid(ctx);
}
} // namespace fn_00251230

// ===== 0x251868 SlerpKeyframe (was 00251868_SlerpKeyframe.cpp) =====
// 0x251868 SlerpKeyframe(out, a, b, t in f12): blends two keyframes (rotation quaternion +8..+0x14, position
// +0x18..+0x20). The position is a + (b - a) * t. The quaternions: dot = a . b; when it is below 0 it is
// negated and so is b's quaternion (b is changed in place). From dot >= 0.99999 (0x3F7FBE77) on the blend is
// linear (1 - t, t); otherwise angle = acos(dot) and the weights are sin((1 - t) * angle) / sin(angle) and
// sin(t * angle) / sin(angle). acos and sin are the game's inlined float versions (newlib's acosf with its
// three ranges, |x| > 1 giving 0 or pi, and a sin polynomial with no range reduction), copied here op by op.
// Leaf.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_00251868 {
namespace
{
using namespace ps2x_decomp_fpu;

// acosf's rational approximation: p = z * (pS0 + z * (pS1 + ... + z * pS5)), q = 1 + z * (qS1 + ... + z * qS4).
float acosP(float z)
{
    float p = mul_s(z, fbits(0x3811EF08u));
    p = mul_s(z, add_s(p, fbits(0x3A4F7F04u)));
    p = mul_s(z, add_s(p, fbits(0xBD241146u)));
    p = mul_s(z, add_s(p, fbits(0x3E4E0AA8u)));
    p = mul_s(z, add_s(p, fbits(0xBEA6B090u)));
    return mul_s(z, add_s(p, fbits(0x3E2AAAABu)));
}
float acosQ(float z)
{
    float q = mul_s(z, fbits(0x3D9DC62Eu));
    q = mul_s(z, add_s(q, fbits(0xBF303361u)));
    q = mul_s(z, add_s(q, fbits(0x4001572Du)));
    q = mul_s(z, add_s(q, fbits(0xC019D139u)));
    return add_s(q, 1.0f);
}

// v0 gets what the inlined code leaves there: 1 (|x| > 1 or the polynomial for |x| < 0.5), 0 (tiny x),
// 0x23000000 (x <= -0.5) or the mask 0xFFFFF000 sign-extended (x >= 0.5).
float gameAcos(float x, uint64_t &v0)
{
    const uint32_t bits = std::bit_cast<uint32_t>(x);
    const uint32_t ix = bits & 0x7FFFFFFFu;
    v0 = 1;
    if (ix > 0x3F7FFFFFu)
        return static_cast<int32_t>(bits) > 0 ? 0.0f : fbits(0x40490FDBu);
    if (ix <= 0x3EFFFFFFu)
    {
        // |x| < 0.5
        if (ix <= 0x23000000u)
        {
            v0 = 0;
            return fbits(0x3FC90FDBu);
        }
        const float z = mul_s(x, x);
        const float r = div_s(acosP(z), acosQ(z));
        return sub_s(fbits(0x3FC90FDAu), sub_s(x, sub_s(fbits(0x33A22168u), mul_s(x, r))));
    }
    if (static_cast<int32_t>(bits) < 0)
    {
        // x <= -0.5
        v0 = 0x23000000u;
        const float z = mul_s(add_s(x, 1.0f), 0.5f);
        const float p = acosP(z);
        const float q = acosQ(z);
        const float s = sqrt_s(z);
        const float r = div_s(p, q);
        const float w = add_s(s, sub_s(mul_s(r, s), fbits(0x33A22168u)));
        return sub_s(fbits(0x40490FDAu), add_s(w, w));
    }
    // x >= 0.5
    v0 = 0xFFFFFFFFFFFFF000ull;
    const float z = mul_s(sub_s(1.0f, x), 0.5f);
    const float s = sqrt_s(z);
    const float df = fbits(std::bit_cast<uint32_t>(s) & 0xFFFFF000u);
    const float c = div_s(sub_s(z, mul_s(df, df)), add_s(s, df));
    const float r = div_s(acosP(z), acosQ(z));
    const float w = add_s(df, add_s(mul_s(r, s), c));
    return add_s(w, w);
}

// The inlined sin: x + z * x * (S1 + z * (S2 + ... + z * S6)), z = x * x.
float gameSin(float x)
{
    const float z = mul_s(x, x);
    const float v = mul_s(z, x);
    float r = mul_s(z, fbits(0x2F2EC9D3u));
    r = mul_s(z, add_s(r, fbits(0xB2D72F34u)));
    r = mul_s(z, add_s(r, fbits(0x3638EF1Bu)));
    r = mul_s(z, add_s(r, fbits(0xB9500D01u)));
    r = mul_s(z, add_s(r, fbits(0x3C088889u)));
    return add_s(x, mul_s(v, add_s(r, fbits(0xBE2AAAABu))));
}
}

PS2X_DECOMP(0x251868, SlerpKeyframe, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = reg(ctx, 4), a = reg(ctx, 5), b = reg(ctx, 6);
    const float t = ctx->f[12];

    float dot = add_s(add_s(add_s(mul_s(g.ldf(a + 8u), g.ldf(b + 8u)), mul_s(g.ldf(a + 0xCu), g.ldf(b + 0xCu))),
                            mul_s(g.ldf(a + 0x10u), g.ldf(b + 0x10u))),
                      mul_s(g.ldf(a + 0x14u), g.ldf(b + 0x14u)));
    for (uint32_t k = 0x18u; k <= 0x20u; k += 4u)
    {
        const float to = g.ldf(b + k), from = g.ldf(a + k);
        g.stf(out + k, add_s(from, mul_s(t, sub_s(to, from))));
    }
    if (lt_s(dot, 0.0f))
    {
        dot = neg_s(dot);
        const float x = neg_s(g.ldf(b + 8u)), y = neg_s(g.ldf(b + 0xCu)), z = neg_s(g.ldf(b + 0x10u));
        g.stf(b + 8u, x);
        g.stf(b + 0xCu, y);
        g.stf(b + 0x10u, z);
        g.stf(b + 0x14u, neg_s(g.ldf(b + 0x14u)));
    }
    float wa = sub_s(1.0f, t), wb = t;
    uint64_t v0 = 1;
    if (!le_s(fbits(0x3F7FBE77u), dot))
    {
        const float angle = gameAcos(dot, v0);
        const float inv = div_s(1.0f, gameSin(angle));
        wa = mul_s(gameSin(mul_s(wa, angle)), inv);
        wb = mul_s(gameSin(mul_s(wb, angle)), inv);
    }
    float last = 0.0f;
    for (uint32_t k = 8u; k <= 0x14u; k += 4u)
    {
        const float pa = mul_s(wa, g.ldf(a + k));
        last = mul_s(wb, g.ldf(b + k));
        g.stf(out + k, add_s(pa, last));
    }
    ctx->f[0] = last;
    setReg64(ctx, 2, v0);
    retVoid(ctx);
}
} // namespace fn_00251868

// ===== 0x251E88 ReadNamedEntries251E88 (was 00251e88_ReadNamedEntries251E88.cpp) =====
// 0x251E88 ReadNamedEntries(stream, table): table = {?, count (+4), ..., entries (+0x10)}, entries of 0x24 bytes
// {link, name[0x20]}. For each entry reads the 32-byte name (0x249EA8(stream, name, 0x20)) and a word
// (0x249EF8(stream, &word, 4)) and sets link = entries + (word / 0x24) * 0x24. Returns table, or NULL when a read
// fails.
#include "ps2x_decomp.h"
namespace fn_00251e88 {
PS2X_DECOMP(0x251E88, ReadNamedEntries251E88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), table = arg(ctx, 1);
    const uint32_t entries = g.ld32(table + 0x10u);
    const uint32_t word = stackFrame.at(0);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(table + 4u)); ++i) {
        const uint32_t entry = entries + static_cast<uint32_t>(i) * 0x24u;
        if (call(rdram, ctx, runtime, 0x249EA8u, {stream, entry + 4u, 0x20}) == 0)
            return ret(ctx, 0);
        if (call(rdram, ctx, runtime, 0x249EF8u, {stream, word, 4}) == 0)
            return ret(ctx, 0);
        const uint32_t index = g.ld32(word) / 0x24u; // divu, then mult (lo/hi end as the mult left them)
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(index)) * 0x24;
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
        g.st32(entry, static_cast<uint32_t>(product) + entries);
    }
    return ret(ctx, table);
}
} // namespace fn_00251e88

// ===== 0x251F68 WriteNamedEntries (was 00251f68_WriteNamedEntries.cpp) =====
// 0x251F68 WriteNamedEntries(table, stream): table = {.., count +4, .., entries +0x10 (0x24 bytes each: a pointer,
// then a 32-byte name)}. For each entry writes the name (0x249D70(stream, name, 0x20)) and then the entry's pointer
// as an offset from the first entry (0x249E08(stream, &word, 4), a stack word). Returns 1, or 0 when a write fails.
#include "ps2x_decomp.h"
namespace fn_00251f68 {
PS2X_DECOMP(0x251F68, WriteNamedEntries, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x80);
    const uint32_t table = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t base = g.ld32(table + 0x10);
    if (static_cast<int32_t>(g.ld32(table + 4)) <= 0)
        return ret(ctx, 1);
    const uint32_t word = stackFrame.at(0);
    int32_t i = 0;
    uint32_t entry = base;
    do
    {
        call(rdram, ctx, runtime, 0x249D70u, {stream, entry + 4, 0x20});
        if (reg64(ctx, 2) == 0)
            return ret(ctx, 0);
        const uint32_t offset = g.ld32(entry) - base;
        g.st32(word, offset);
        setReg(ctx, 2, offset);
        call(rdram, ctx, runtime, 0x249E08u, {stream, word, 4});
        if (reg64(ctx, 2) == 0)
            return ret(ctx, 0);
        ++i;
        entry += 0x24;
    } while (i < static_cast<int32_t>(g.ld32(table + 4)));
    ret(ctx, 1);
}
} // namespace fn_00251f68

// ===== 0x252028 CountTimes24_252028 (was 00252028_CountTimes24_252028.cpp) =====
// 0x252028 CountTimes24_252028(obj): returns obj+4 (a count) * 0x24 (R5900 three-operand mult: lo/hi set too).
#include "ps2x_decomp.h"
namespace fn_00252028 {
PS2X_DECOMP(0x252028, CountTimes24_252028, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = g.ld32(arg(ctx, 0) + 4u);
    setReg(ctx, 3, n);
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(n)) * 0x24;
    ctx->lo = sext(static_cast<uint32_t>(product));
    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
    setReg64(ctx, 2, ctx->lo);
    retVoid(ctx);
}
} // namespace fn_00252028

// ===== 0x252038 RelativeKeyframe (was 00252038_RelativeKeyframe.cpp) =====
// 0x252038 RelativeKeyframe(key, base): turns key (quaternion +8..+0x14 as x, y, z, w, position +0x18..+0x20) into
// key relative to base: the quaternion becomes inverse(base) * key, with inverse(q) = (-x, -y, -z, w) / |q|^2 when
// |q|^2 is above 0 (otherwise the frame words are used as they are), and the position has base's taken off.
// Leaf; 0x20-byte frame: the inverse +0..+0xC, key's quaternion +0x10..+0x1C. f0 is base's position z.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_00252038 {
PS2X_DECOMP(0x252038, RelativeKeyframe, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = reg(ctx, 4), base = reg(ctx, 5);
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    const float bw = g.ldf(base + 0x14u), bx = g.ldf(base + 8u), by = g.ldf(base + 0xCu), bz = g.ldf(base + 0x10u);
    const float n = add_s(mul_s(bw, bw), add_s(add_s(mul_s(bx, bx), mul_s(by, by)), mul_s(bz, bz)));
    if (lt_s(0.0f, n))
    {
        const float r = div_s(1.0f, n), m = neg_s(r);
        g.stf(sp + 0xCu, mul_s(bw, r));
        g.stf(sp, mul_s(bx, m));
        g.stf(sp + 8u, mul_s(bz, m));
        g.stf(sp + 4u, mul_s(by, m));
    }
    for (uint32_t i = 0; i < 16u; ++i)
        g.st8(sp + 0x10u + i, g.ld8(key + 8u + i));
    const float iw = g.ldf(sp + 0xCu), ix = g.ldf(sp), iy = g.ldf(sp + 4u), iz = g.ldf(sp + 8u);
    const float kx = g.ldf(sp + 0x10u), ky = g.ldf(sp + 0x14u), kz = g.ldf(sp + 0x18u), kw = g.ldf(sp + 0x1Cu);
    g.stf(key + 0x14u, sub_s(mul_s(iw, kw), add_s(add_s(mul_s(ix, kx), mul_s(iy, ky)), mul_s(iz, kz))));
    const float x = add_s(add_s(sub_s(mul_s(iy, kz), mul_s(iz, ky)), mul_s(kx, iw)), mul_s(ix, kw));
    const float z = add_s(add_s(sub_s(mul_s(ix, ky), mul_s(iy, kx)), mul_s(kz, iw)), mul_s(iz, kw));
    const float y = add_s(add_s(sub_s(mul_s(iz, kx), mul_s(ix, kz)), mul_s(ky, iw)), mul_s(iy, kw));
    g.stf(key + 8u, x);
    g.stf(key + 0x10u, z);
    g.stf(key + 0xCu, y);
    const float px = g.ldf(key + 0x18u), bpx = g.ldf(base + 0x18u), py = g.ldf(key + 0x1Cu), pz = g.ldf(key + 0x20u);
    g.stf(key + 0x18u, sub_s(px, bpx));
    g.stf(key + 0x1Cu, sub_s(py, g.ldf(base + 0x1Cu)));
    const float bpz = g.ldf(base + 0x20u);
    g.stf(key + 0x20u, sub_s(pz, bpz));
    ctx->f[0] = bpz;
    retVoid(ctx);
}
} // namespace fn_00252038

// ===== 0x2521A8 CombineKeyframes (was 002521a8_CombineKeyframes.cpp) =====
// 0x2521A8 CombineKeyframes(out, a, b): out's quaternion (+8..+0x14 as x, y, z, w) = a * b and out's position
// (+0x18..+0x20) = a's + b's. out may be a or b: every value is read from memory just when the game reads it, and the
// parts are stored as they are made (w; the cross product x, y, z; plus b * a.w; plus a * b.w).
// Leaf, no frame. f0 is the position's z.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002521a8 {
PS2X_DECOMP(0x2521A8, CombineKeyframes, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = reg(ctx, 4), a = reg(ctx, 5), b = reg(ctx, 6);
    const auto X = [&](uint32_t p) { return g.ldf(p + 8u); };
    const auto Y = [&](uint32_t p) { return g.ldf(p + 0xCu); };
    const auto Z = [&](uint32_t p) { return g.ldf(p + 0x10u); };
    const auto W = [&](uint32_t p) { return g.ldf(p + 0x14u); };
    {
        const float aw = W(a), bx = X(b), by = Y(b), ax = X(a), ay = Y(a), az = Z(a), bz = Z(b), bw = W(b);
        g.stf(out + 0x14u, sub_s(mul_s(aw, bw), add_s(add_s(mul_s(ax, bx), mul_s(ay, by)), mul_s(az, bz))));
    }
    float x, y, z;
    {
        const float ay = Y(a), bz = Z(b), by = Y(b), az = Z(a);
        x = sub_s(mul_s(ay, bz), mul_s(az, by));
        g.stf(out + 8u, x);
    }
    {
        const float bx = X(b), bz = Z(b), az = Z(a), ax = X(a);
        y = sub_s(mul_s(az, bx), mul_s(ax, bz));
        g.stf(out + 0xCu, y);
    }
    {
        const float ax = X(a), by = Y(b), ay = Y(a), bx = X(b);
        z = sub_s(mul_s(ax, by), mul_s(ay, bx));
        g.stf(out + 0x10u, z);
    }
    {
        const float bx = X(b);
        x = add_s(x, mul_s(bx, W(a)));
        g.stf(out + 8u, x);
        const float aw = W(a);
        y = add_s(y, mul_s(Y(b), aw));
        g.stf(out + 0xCu, y);
        const float bz = Z(b);
        z = add_s(z, mul_s(bz, W(a)));
        g.stf(out + 0x10u, z);
    }
    {
        const float ax = X(a);
        x = add_s(x, mul_s(ax, W(b)));
        g.stf(out + 8u, x);
        const float bw = W(b);
        y = add_s(y, mul_s(Y(a), bw));
        g.stf(out + 0xCu, y);
        const float az = Z(a);
        z = add_s(z, mul_s(az, W(b)));
        g.stf(out + 0x10u, z);
    }
    {
        const float ap = g.ldf(a + 0x18u);
        g.stf(out + 0x18u, add_s(ap, g.ldf(b + 0x18u)));
        const float bp = g.ldf(b + 0x1Cu);
        g.stf(out + 0x1Cu, add_s(g.ldf(a + 0x1Cu), bp));
        const float az = g.ldf(a + 0x20u);
        const float pz = add_s(az, g.ldf(b + 0x20u));
        g.stf(out + 0x20u, pz);
        ctx->f[0] = pz;
    }
    retVoid(ctx);
}
} // namespace fn_002521a8

// ===== 0x252300 RunSectorHook (was 00252300_RunSectorHook.cpp) =====
// 0x252300 RunSectorHook(object): calls the hook +0x28 of the world-sector block (the base word at 0x735618 + the
// offset at 0x73561C) with object and returns what it returns. When the block's counting flag (+0x14) is set, the
// call happens only when TestPluginBit 0x252B70(object) is set, and object's halfword +0x84 is added to the block's
// +0xC (and, after a call, to +0x10 too, read again for each); without the call 0 is returned.
// 0x40-byte frame: ra +0, s2..s0 +0x10..+0x30. Reached only through a pointer; its funcs2 entry 0x2522F8 starts with
// two dead instructions of the function before.
#include "ps2x_decomp.h"
namespace fn_00252300 {
PS2X_DECOMP(0x252300, RunSectorHook, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(object);
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    uint64_t saved[6]; // s0-s2
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const int slotOf[3] = {0x30, 0x20, 0x10};
    for (int i = 0; i < 3; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 18, object);
    setReg64(ctx, 17, object);
    const uint32_t base = g.ld32(0x735618u);
    setReg(ctx, 5, base);
    const uint32_t block = base + g.ld32(0x73561Cu);
    setReg(ctx, 16, block);
    const auto hook = [&]() {
        setReg64(ctx, 4, object);
        call(rdram, ctx, runtime, g.ld32(block + 0x28u));
        return reg64(ctx, 2);
    };
    uint64_t result;
    if (g.ld32(block + 0x14u) == 0)
        result = hook();
    else
    {
        setReg64(ctx, 4, object);
        call(rdram, ctx, runtime, 0x252B70u);
        if (reg(ctx, 2) == 0)
        {
            result = 0;
            g.st32(block + 0xCu, g.ld32(block + 0xCu) + g.ld16(o + 0x84u));
        }
        else
        {
            result = hook();
            g.st32(block + 0xCu, g.ld32(block + 0xCu) + g.ld16(o + 0x84u));
            g.st32(block + 0x10u, g.ld32(block + 0x10u) + g.ld16(o + 0x84u));
        }
    }
    setReg64(ctx, 2, result);
    for (int i = 0; i < 3; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_00252300

// ===== 0x252418 SplitBBox252418 (was 00252418_SplitBBox252418.cpp) =====
// 0x252418 SplitBBox252418(box, low, high, axisOffset, value) (RenderWare BSP build): box = {sup xyz, inf xyz}.
// Copies box to low and to high, then for axisOffset 0 / 4 / 8 (x / y / z) clamps value to [inf, sup] on that axis
// and makes it low's sup and high's inf there. Any other offset only copies (v0 then 8; 4 for y; x leaves it).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00252418 {
PS2X_DECOMP(0x252418, SplitBBox252418, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0), low = arg(ctx, 1), high = arg(ctx, 2), axis = arg(ctx, 3);
    for (const uint32_t off : {0xCu, 0x10u, 0x14u, 0x0u, 0x4u, 0x8u}) // the game's copy order
        g.stf(low + off, g.ldf(box + off));
    for (uint32_t off = 0; off < 0x18u; off += 4u)
        g.stf(high + off, g.ldf(box + off));
    ctx->f[1] = g.ldf(box + 0x10u);
    ctx->f[0] = g.ldf(box + 0x14u);
    if (axis != 0)
    {
        setReg(ctx, 2, axis == 4 ? 4 : 8);
        if (axis != 4 && axis != 8)
            return retVoid(ctx);
    }
    float value = ctx->f[12];
    ctx->f[0] = g.ldf(box + axis);
    if (lt_s(ctx->f[0], value))
        value = ctx->f[0];
    ctx->f[0] = g.ldf(box + axis + 0xCu);
    if (lt_s(value, ctx->f[0]))
        value = ctx->f[0];
    ctx->f[12] = value;
    g.stf(low + axis, value);
    g.stf(high + axis + 0xCu, value);
    retVoid(ctx);
}
} // namespace fn_00252418

// ===== 0x252530 SegmentLength (was 00252530_SegmentLength.cpp) =====
// 0x252530 SegmentLength(seg): the distance between the two points of seg (+0 and +0xC): 0x24EAA0 Vec3Length of their
// difference, made on the stack as the original does; v0 = seg, f0 = the length.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_00252530 {
PS2X_DECOMP(0x252530, SegmentLength, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t seg = arg(ctx, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // v0 = seg (the callee leaves it)
    const float z1 = g.ldf(seg + 0x14), x0 = g.ldf(seg), x1 = g.ldf(seg + 0xC), y0 = g.ldf(seg + 4),
                y1 = g.ldf(seg + 0x10), z0 = g.ldf(seg + 8);
    const Frame f(ctx, 0x20);
    g.stf(f.at(0), sub_s(x0, x1));
    g.stf(f.at(4), sub_s(y0, y1));
    g.stf(f.at(8), sub_s(z0, z1));
    call(rdram, ctx, runtime, 0x24EAA0u, {f.at(0)});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00252530

// ===== 0x252580 BuildLeafBounds (was 00252580_BuildLeafBounds.cpp) =====
// 0x252580 BuildLeafBounds(node, box): walks a split tree. An inner node (+0 >= 0) splits box at the plane value +4
// (0x252418(box, left, right) with f12 = the value, into two 0x18-byte boxes in the frame) and recurses into the
// children +8 (left) and +0xC (right). A leaf (+0 < 0) gets its data block at node + the word at 0x735620: the box
// corners at +0x1C / +0x28 (each axis put in order, the larger first, as c.lt.s picks), the leaf's extent from
// node+0x48 (+0x54.. to +0x40, +0x48.. to +0x34) and +0x4C = 0x252530(block+0x1C). Returns node.
// 0x70-byte frame: left box +0, right box +0x20, ra +0x40, s1 +0x50, s0 +0x60.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_00252580 {
static void buildLeafBounds(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t node64 = reg64(ctx, 4);
    const uint32_t node = static_cast<uint32_t>(node64);
    const uint32_t box = reg(ctx, 5);
    Frame f(ctx, 0x70);
    const uint32_t sp = f.at(0);
    uint64_t s0[2], s1[2];
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    std::memcpy(s1, &ctx->r[17], sizeof s1);
    g.st64(f.at(0x50u), s1[0]);
    g.st64(f.at(0x58u), s1[1]);
    g.st64(f.at(0x60u), s0[0]);
    g.st64(f.at(0x68u), s0[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x40u), ra);
    setReg64(ctx, 17, node64);
    const uint32_t type = g.ld32(node);
    setReg(ctx, 7, type);
    setReg64(ctx, 4, reg64(ctx, 5));
    if (static_cast<int32_t>(type) < 0)
    {
        // a leaf: its block, the box corners in order, the extent, and the value from 0x252530
        setReg(ctx, 3, 0x730000u);
        const uint32_t offset = g.ld32(0x735620u);
        setReg(ctx, 2, offset);
        const uint32_t blk = node + offset;
        const float hiX = g.ldf(box + 0xCu);
        g.stf(blk + 0x28u, hiX);
        g.stf(blk + 0x2Cu, g.ldf(box + 0x10u));
        g.stf(blk + 0x30u, g.ldf(box + 0x14u));
        const float loX = g.ldf(box);
        g.stf(blk + 0x1Cu, loX);
        const bool swapX = lt_s(loX, hiX);
        ctx->f[0] = g.ldf(box + 4u);
        g.stf(blk + 0x20u, ctx->f[0]);
        ctx->f[1] = g.ldf(box + 8u);
        g.stf(blk + 0x24u, ctx->f[1]);
        ctx->f[2] = loX;
        ctx->f[3] = hiX;
        if (swapX)
        {
            g.stf(blk + 0x1Cu, hiX);
            g.stf(blk + 0x28u, loX);
        }
        for (uint32_t axis = 4; axis <= 8; axis += 4) // y, then z
        {
            const float lo = g.ldf(blk + 0x1Cu + axis), hi = g.ldf(blk + 0x28u + axis);
            ctx->f[1] = lo;
            ctx->f[0] = hi;
            if (lt_s(lo, hi))
            {
                g.stf(blk + 0x1Cu + axis, hi);
                g.stf(blk + 0x28u + axis, lo);
            }
        }
        const uint32_t ext = node + 0x48u;
        setReg(ctx, 2, ext);
        g.stf(blk + 0x40u, g.ldf(ext + 0xCu));
        g.stf(blk + 0x44u, g.ldf(ext + 0x10u));
        ctx->f[0] = g.ldf(ext + 0x14u);
        g.stf(blk + 0x48u, ctx->f[0]);
        g.stf(blk + 0x34u, g.ldf(node + 0x48u));
        ctx->f[0] = g.ldf(ext + 4u);
        g.stf(blk + 0x38u, ctx->f[0]);
        ctx->f[1] = g.ldf(ext + 8u);
        g.stf(blk + 0x3Cu, ctx->f[1]);
        setReg(ctx, 16, blk);
        setReg(ctx, 4, blk + 0x1Cu);
        call(rdram, ctx, runtime, 0x252530u);
        g.stf(blk + 0x4Cu, ctx->f[0]);
    }
    else
    {
        // an inner node: split the box, then each side
        setReg(ctx, 16, sp + 0x20u);
        ctx->f[12] = g.ldf(node + 4u);
        setReg(ctx, 5, sp);
        setReg(ctx, 6, sp + 0x20u);
        call(rdram, ctx, runtime, 0x252418u);
        setReg(ctx, 4, g.ld32(node + 8u));
        setReg(ctx, 5, sp);
        setReg(ctx, 31, 0x25268Cu);
        buildLeafBounds(rdram, ctx, runtime);
        setReg(ctx, 4, g.ld32(node + 0xCu));
        setReg(ctx, 5, sp + 0x20u);
        setReg(ctx, 31, 0x252698u);
        buildLeafBounds(rdram, ctx, runtime);
    }
    setReg64(ctx, 2, node64);
    std::memcpy(&ctx->r[16], s0, sizeof s0);
    std::memcpy(&ctx->r[17], s1, sizeof s1);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}

PS2X_DECOMP(0x252580, BuildLeafBounds, ps2x_decomp::Calls)
{
    buildLeafBounds(rdram, ctx, runtime);
}
} // namespace fn_00252580

// ===== 0x2526B0 SetupSectorBounds (was 002526b0_SetupSectorBounds.cpp) =====
// 0x2526B0 SetupSectorBounds(sector): with the plugin data at sector + (word 0x735620), whose box is the max at +0x1C
// and the min at +0x28: the centre ((max + min) * 0.5) goes to +0x50..+0x58, and for each axis of the size (max - min,
// divided by the largest of the three; x and y compared first, then z) that is not 0 the shift -(int)(log(1 / size) /
// log(2.0)) goes to +0x5C / +0x60 / +0x64 (1F8150 the log, 26C708 to double, 1F7970 the divide, 1F7E60 back to float,
// cvt.w.s truncating). The box is copied to the frame first and the sizes kept there, as the game does.
// Returns sector. 0x90-byte frame: the sizes +0 / +0x10, the box +0x20, ra +0x40, s2..s0 +0x50..+0x70, f20 +0x80.
// Reached only through a pointer.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002526b0 {
PS2X_DECOMP(0x2526B0, SetupSectorBounds, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t sector = reg64(ctx, 4);
    Frame f(ctx, 0x90);
    const uint32_t sp = f.at(0);
    uint64_t saved[6]; // s0-s2
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[3] = {0x70u, 0x60u, 0x50u};
    for (int i = 0; i < 3; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x40u, reg64(ctx, 31));
    g.stf(sp + 0x80u, ctx->f[20]);
    const uint32_t d = static_cast<uint32_t>(sector) + g.ld32(0x735620u);
    setReg64(ctx, 18, sector);
    setReg(ctx, 17, d);
    uint8_t box[24];
    for (uint32_t i = 0; i < 24u; ++i)
        box[i] = g.ld8(d + 0x1Cu + i);
    for (uint32_t i = 0; i < 24u; ++i)
        g.st8(sp + 0x20u + i, box[i]);
    uint64_t a0;
    std::memcpy(&a0, box + 16, 8);
    setReg64(ctx, 4, a0); // a0 keeps the last doubleword of the copy
    const float maxX = g.ldf(sp + 0x20u), minX = g.ldf(sp + 0x2Cu), maxY = g.ldf(sp + 0x24u), minY = g.ldf(sp + 0x30u);
    const float maxZ = g.ldf(sp + 0x28u), minZ = g.ldf(sp + 0x34u);
    g.stf(d + 0x50u, mul_s(add_s(maxX, minX), 0.5f));
    g.stf(d + 0x54u, mul_s(add_s(maxY, minY), 0.5f));
    g.stf(d + 0x58u, mul_s(add_s(maxZ, minZ), 0.5f));
    const float sx = sub_s(maxX, minX), sy = sub_s(maxY, minY), sz = sub_s(maxZ, minZ);
    for (uint32_t base : {0u, 0x10u})
    {
        g.stf(sp + base, sx);
        g.stf(sp + base + 4u, sy);
        g.stf(sp + base + 8u, sz);
    }
    const float xy = lt_s(sy, sx) ? sx : sy;
    const float largest = lt_s(xy, sz) ? sz : xy;
    ctx->f[20] = 0.0f;
    g.stf(sp + 0x10u, div_s(sx, largest));
    g.stf(sp + 0x18u, div_s(sz, largest));
    g.stf(sp + 0x14u, div_s(sy, largest));
    for (uint32_t k = 0; k < 3u; ++k)
    {
        const float v = g.ldf(sp + 0x10u + k * 4u);
        if (eq_s(v, 0.0f))
        {
            ctx->f[0] = v;
            continue;
        }
        ctx->f[12] = div_s(1.0f, v);
        call(rdram, ctx, runtime, 0x1F8150u);
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x26C708u);
        const uint64_t logV = reg64(ctx, 2);
        setReg64(ctx, 16, logV);
        setReg64(ctx, 4, 0x4000000000000000ull); // 2.0
        call(rdram, ctx, runtime, 0x26C708u);
        setReg64(ctx, 4, logV);
        setReg64(ctx, 5, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x1F7970u);
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x1F7E60u);
        g.st32(d + 0x5Cu + k * 4u, 0u - static_cast<uint32_t>(cvtws(ctx->f[0])));
    }
    setReg64(ctx, 2, sector);
    for (int i = 0; i < 3; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp + 0x40u));
    ctx->f[20] = g.ldf(sp + 0x80u);
    retVoid(ctx);
}
} // namespace fn_002526b0

// ===== 0x252918 UpdateWorldSector735618 (was 00252918_UpdateWorldSector735618.cpp) =====
// 0x252918 UpdateWorldSector735618(): for the object at 0x735618 (its plugin offset at 0x73561C): stores
// 0x253270(obj) at plugin data +8, the float 0x252530(obj + 0x50) at 0x735630, calls 0x252580(obj +0x1C, obj +
// 0x50) and finally 0x25CBC8(obj, 0x2526B0 callback, 0), whose result it returns.
#include "ps2x_decomp.h"
namespace fn_00252918 {
PS2X_DECOMP(0x252918, UpdateWorldSector735618, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t obj = g.ld32(0x735618u);
    const uint32_t data = obj + g.ld32(0x73561Cu);
    const uint32_t value = call(rdram, ctx, runtime, 0x253270u, {obj});
    g.st32(data + 8, value);
    call(rdram, ctx, runtime, 0x252530u, {g.ld32(0x735618u) + 0x50});
    g.stf(0x735630u, ctx->f[0]);
    const uint32_t o2 = g.ld32(0x735618u);
    call(rdram, ctx, runtime, 0x252580u, {g.ld32(o2 + 0x1C), o2 + 0x50});
    call(rdram, ctx, runtime, 0x25CBC8u, {g.ld32(0x735618u), 0x2526B0u, 0});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00252918

// ===== 0x252998 ReleasePluginList561C (was 00252998_ReleasePluginList561C.cpp) =====
// 0x252998 ReleasePluginList561C(obj): when obj's plugin data (obj + the offset at 0x73561C) is active (+4), runs
// 0x2531B0(entry + 0xC) over its list at +0x24 (next at +0x58), then 0x253150(the list head) and clears +4.
#include "ps2x_decomp.h"
namespace fn_00252998 {
PS2X_DECOMP(0x252998, ReleasePluginList561C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t offset = g.ld32(0x73561Cu);
    const uint32_t data = arg(ctx, 0) + offset;
    const uint32_t active = g.ld32(data + 4u);
    setReg(ctx, 3, offset);
    setReg(ctx, 2, active);
    if (active == 0)
    {
        ctx->pc = reg(ctx, 31);
        return;
    }
    for (uint32_t entry = g.ld32(data + 0x24u); entry != 0; entry = g.ld32(entry + 0x58u))
        call(rdram, ctx, runtime, 0x2531B0u, {entry + 0xCu});
    call(rdram, ctx, runtime, 0x253150u, {data + 0x24u});
    g.st32(data + 4u, 0);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00252998

// ===== 0x252A28 PickContainingBox (was 00252a28_PickContainingBox.cpp) =====
// 0x252A28 PickContainingBox(object, counter): a for-each callback over world sectors: when none is picked yet (the
// state 0x735618: current +0x20 = -1) or the point at +0x24..+0x2C lies inside object's box (the block object + the
// offset at 0x735620: max +0x1C..+0x24, min +0x28..+0x30; per axis p <= max, then min <= p), the block goes into +0x30 and
// *counter into +0x20. The block's +0x10 is cleared and *counter grows. Returns object (all of a0); f0 is left as
// the tests leave it.
// Reached only through a pointer; its funcs2 entry 0x252A10 starts with six dead instructions of the functions before.
#include "ps2x_decomp.h"
namespace fn_00252a28 {
PS2X_DECOMP(0x252A28, PickContainingBox, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(object), counter = reg(ctx, 5);
    constexpr uint32_t kState = 0x735618u;
    const uint32_t block = o + g.ld32(kState + 8u);
    bool pick = true;
    if (g.ld32(kState + 0x20u) != 0xFFFFFFFFu)
        for (uint32_t c = 0; c < 3 && pick; ++c)
        {
            const float p = g.ldf(kState + 0x24u + c * 4u);
            const float hi = g.ldf(block + 0x1Cu + c * 4u);
            ctx->f[0] = hi;
            pick = p <= hi;
            if (pick)
            {
                const float lo = g.ldf(block + 0x28u + c * 4u);
                ctx->f[0] = lo;
                pick = lo <= p;
            }
        }
    if (pick)
    {
        g.st32(kState + 0x30u, block);
        g.st32(kState + 0x20u, g.ld32(counter));
    }
    g.st32(o + g.ld32(kState + 8u) + 0x10u, 0);
    g.st32(counter, g.ld32(counter) + 1u);
    setReg64(ctx, 2, object);
    retVoid(ctx);
}
} // namespace fn_00252a28

// ===== 0x252B00 MeasureObject252B00 (was 00252b00_MeasureObject252B00.cpp) =====
// 0x252B00 MeasureObject252B00(object, box): fills the query block at 0x735618 = {object, .., +0x20 = -1, +0x24 =
// box's first 12 bytes (copied unaligned, as the game does with ldl/ldr), +0x30 = 0}, then 0x25CBC8(object,
// 0x252A28, &stackWord) with that stack word cleared. Returns block+0x30 minus block+8.
#include "ps2x_decomp.h"
namespace fn_00252b00 {
PS2X_DECOMP(0x252B00, MeasureObject252B00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t block = 0x735618u, box = arg(ctx, 1);
    g.st32(block, arg(ctx, 0));
    uint64_t first8 = 0;
    for (uint32_t i = 0; i < 8; ++i)
        first8 |= static_cast<uint64_t>(g.ld8(box + i)) << (8 * i);
    const uint32_t third = g.ld32(box + 8u);
    for (uint32_t i = 0; i < 8; ++i)
        g.st8(block + 0x24u + i, static_cast<uint8_t>(first8 >> (8 * i)));
    g.st32(block + 0x2Cu, third);
    g.st32(block + 0x20u, 0xFFFFFFFFu);
    g.st32(block + 0x30u, 0);
    g.st32(stackFrame.at(0), 0);
    setReg(ctx, 2, -1);
    setReg(ctx, 3, 0x250000);
    setReg(ctx, 7, third);
    call(rdram, ctx, runtime, 0x25CBC8u, {arg(ctx, 0), 0x252A28u, stackFrame.at(0)});
    setReg(ctx, 3, g.ld32(block + 8u));
    return ret(ctx, g.ld32(block + 0x30u) - g.ld32(block + 8u));
}
} // namespace fn_00252b00

// ===== 0x252B70 TestPluginBit (was 00252b70_TestPluginBit.cpp) =====
// 0x252B70 TestPluginBit(obj): the bit numbered by obj's plugin word (at obj + the offset in 0x735620) in the bit
// array (+0xC) of the table at 0x735648; 1 or 0.
#include "ps2x_decomp.h"
namespace fn_00252b70 {
PS2X_DECOMP(0x252B70, TestPluginBit, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kBase = 0x735618u;
    const uint32_t table = g.ld32(kBase + 0x30u);
    const uint32_t at = arg(ctx, 0) + g.ld32(kBase + 8u);
    const int32_t bit = static_cast<int32_t>(g.ld32(at));
    const uint32_t byteAt = g.ld32(table + 0xCu) + static_cast<uint32_t>(bit >> 3);
    const uint32_t shift = static_cast<uint32_t>(bit) & 7u;
    setReg(ctx, 6, table);
    setReg(ctx, 4, at);
    setReg(ctx, 3, byteAt);
    setReg(ctx, 5, shift);
    return ret(ctx, (g.ld8(byteAt) >> shift) & 1u);
}
} // namespace fn_00252b70

// ===== 0x252BD0 OpenWorldSectorModule (was 00252bd0_OpenWorldSectorModule.cpp) =====
// 0x252BD0 OpenWorldSectorModule(instance): a module open callback: the state at 0x735618 gets instance (+0),
// current -1 (+0x20) and the flags +0xC / +0x10 = 1; the instance's block (instance + the offset at 0x73561C) has
// its ten words +0..+0x28 cleared. Then UpdateWorldSector735618 0x252918(1, 0x730000, -1; the rest as they are).
// Returns instance (all of a0). 0x20-byte frame: ra +0, s0 +0x10. Reached only through a pointer; its funcs2 entry
// 0x252BA8 starts with ten dead instructions of the functions before.
#include "ps2x_decomp.h"
namespace fn_00252bd0 {
PS2X_DECOMP(0x252BD0, OpenWorldSectorModule, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t instance = reg64(ctx, 4);
    const uint32_t state = 0x735618u;
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x10u, s0[0]);
    g.st64(sp + 0x18u, s0[1]);
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 16, instance);
    const uint32_t block = static_cast<uint32_t>(instance) + g.ld32(state + 4u);
    for (uint32_t at : {0x28u, 0x14u, 0x18u, 0x20u, 0xCu, 0x10u, 0x4u, 0x0u, 0x1Cu, 0x24u})
        g.st32(block + at, 0);
    g.st32(state + 0x20u, 0xFFFFFFFFu);
    g.st32(state, static_cast<uint32_t>(instance));
    g.st32(state + 0x10u, 1);
    g.st32(state + 0xCu, 1);
    setReg(ctx, 4, 1);
    setReg(ctx, 5, 0x730000u);
    setReg(ctx, 6, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x252918u);
    setReg64(ctx, 2, instance);
    setReg64(ctx, 31, g.ld64(sp));
    s0[0] = g.ld64(sp + 0x10u);
    s0[1] = g.ld64(sp + 0x18u);
    std::memcpy(&ctx->r[16], s0, sizeof s0);
    retVoid(ctx);
}
} // namespace fn_00252bd0

// ===== 0x252C48 Close252D90And252998 (was 00252c48_Close252D90And252998.cpp) =====
// 0x252C48 Close252D90And252998(obj): 0x252D90(obj), 0x252998(obj), then clears the word at 0x735618; returns obj.
#include "ps2x_decomp.h"
namespace fn_00252c48 {
PS2X_DECOMP(0x252C48, Close252D90And252998, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x252D90u);
    call(rdram, ctx, runtime, 0x252998u, {obj});
    setReg(ctx, 3, 0x730000u);
    g.st32(0x735618u, 0);
    return ret(ctx, obj);
}
} // namespace fn_00252c48

// ===== 0x252C80 InitPluginData735620 (was 00252c80_InitPluginData735620.cpp) =====
// 0x252C80 InitPluginData735620(obj): sets up obj's plugin data (at obj + the offset in 0x735620): +0 = -1,
// +0x14 = 3, the rest (+4 .. +0x18) 0; returns obj.
#include "ps2x_decomp.h"
namespace fn_00252c80 {
PS2X_DECOMP(0x252C80, InitPluginData735620, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t offset = g.ld32(0x735620u);
    const uint32_t data = obj + offset;
    g.st32(data, 0xFFFFFFFFu);
    g.st32(data + 0x14u, 3);
    g.st32(data + 0x18u, 0);
    g.st32(data + 0x10u, 0);
    g.st32(data + 0x8u, 0);
    g.st32(data + 0xCu, 0);
    g.st32(data + 0x4u, 0);
    setReg(ctx, 5, 0xFFFFFFFFu);
    setReg(ctx, 3, offset);
    setReg(ctx, 6, 3);
    setReg(ctx, 4, data);
    return ret(ctx, obj);
}
} // namespace fn_00252c80

// ===== 0x252CB8 ResetPluginData5620 (was 00252cb8_ResetPluginData5620.cpp) =====
// 0x252CB8 ResetPluginData5620(obj): obj's plugin data (obj + the offset at 0x735620): +0 = -1, +8 = 0, and the block
// at +0xC is freed (memoryFuncs rwfree) and cleared when there is one; returns obj.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00252cb8 {
PS2X_DECOMP(0x252CB8, ResetPluginData5620, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t offset = g.ld32(0x735620u);
    const uint32_t data = obj + offset;
    g.st32(data, 0xFFFFFFFFu);
    const uint32_t block = g.ld32(data + 0xCu);
    g.st32(data + 8u, 0);
    setReg(ctx, 3, offset);
    setReg(ctx, 4, 0xFFFFFFFFu);
    setReg(ctx, 2, block);
    if (block != 0)
    {
        const uint32_t fn = g.ld32(rw_engine::kFree);
        setReg(ctx, 3, 0x730000u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {block});
        g.st32(data + 0xCu, 0);
    }
    return ret(ctx, obj);
}
} // namespace fn_00252cb8

// ===== 0x252D20 EnableHandlerOnce (was 00252d20_EnableHandlerOnce.cpp) =====
// 0x252D20 EnableHandlerOnce(obj): s = obj + the offset at 0x73561C; if s->+0 is set and s->+0x14 is 0: s->+0x14 = 1,
// s->+0x28 = 0x25C800(obj) (obj->+0x68), then 0x25C7E0 SetHandler68(obj, 0x252300). Returns obj.
#include "ps2x_decomp.h"
namespace fn_00252d20 {
PS2X_DECOMP(0x252D20, EnableHandlerOnce, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), s = obj + g.ld32(0x73561Cu);
    if (g.ld32(s) != 0 && g.ld32(s + 0x14) == 0)
    {
        g.st32(s + 0x14, 1);
        g.st32(s + 0x28, call(rdram, ctx, runtime, 0x25C800u, {obj}));
        call(rdram, ctx, runtime, 0x25C7E0u, {obj, 0x252300u});
    }
    ret(ctx, obj);
}
} // namespace fn_00252d20

// ===== 0x252D90 ReleasePlugin561C (was 00252d90_ReleasePlugin561C.cpp) =====
// 0x252D90 ReleasePlugin561C(obj): when obj's plugin data (obj + the offset at 0x73561C) has +0x14 set, clears it,
// 0x25C7E0(obj, the data's +0x28) and clears +0x28; returns obj.
#include "ps2x_decomp.h"
namespace fn_00252d90 {
PS2X_DECOMP(0x252D90, ReleasePlugin561C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t offset = g.ld32(0x73561Cu);
    const uint32_t data = obj + offset;
    setReg(ctx, 3, offset);
    setReg(ctx, 2, obj);
    if (g.ld32(data + 0x14u) != 0)
    {
        g.st32(data + 0x14u, 0);
        setReg(ctx, 5, g.ld32(data + 0x28u));
        call(rdram, ctx, runtime, 0x25C7E0u);
        g.st32(data + 0x28u, 0);
    }
    return ret(ctx, obj);
}
} // namespace fn_00252d90

// ===== 0x252DF8 LookupEntry735620 (was 00252df8_LookupEntry735620.cpp) =====
// 0x252DF8 LookupEntry735620(offset): the entry at offset into the table the word 0x735620 points at; 0 when its
// first word is -1, otherwise its second word + 0xC.
// Reached only through a pointer; its funcs2 entry 0x252DE8 starts with four dead instructions of the functions before.
#include "ps2x_decomp.h"
namespace fn_00252df8 {
PS2X_DECOMP(0x252DF8, LookupEntry735620, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t entry = reg(ctx, 4) + g.ld32(0x735620u);
    setReg(ctx, 2, g.ld32(entry) == 0xFFFFFFFFu ? 0u : g.ld32(entry + 4u) + 0xCu);
    retVoid(ctx);
}
} // namespace fn_00252df8

// ===== 0x252E28 ReadPluginWords735620 (was 00252e28_ReadPluginWords735620.cpp) =====
// 0x252E28 ReadPluginWords735620(stream, length, object): reads three words from the stream (0x249E08 read(stream,
// buffer, 4)) into the object's plugin data (object plus the offset at 0x735620) +0, +4 and +8; when +4 is then
// non-zero, calls 0x24D6A8(stream, data +0xC, data +4). Returns stream.
#include "ps2x_decomp.h"
namespace fn_00252e28 {
PS2X_DECOMP(0x252E28, ReadPluginWords735620, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(stream);
    const uint32_t data = arg(ctx, 2) + g.ld32(0x735620u);
    call(rdram, ctx, runtime, 0x249E08u, {s, data, 4});
    call(rdram, ctx, runtime, 0x249E08u, {s, data + 4, 4});
    call(rdram, ctx, runtime, 0x249E08u, {s, data + 8, 4});
    const uint32_t count = g.ld32(data + 4);
    if (count != 0)
        call(rdram, ctx, runtime, 0x24D6A8u, {s, g.ld32(data + 0xC), count});
    setReg64(ctx, 2, stream);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00252e28

// ===== 0x252EA8 ReadPluginBlock735620 (was 00252ea8_ReadPluginBlock735620.cpp) =====
// 0x252EA8 ReadPluginBlock735620(stream, length, object): reads three words from the stream (0x249EF8 read(stream,
// buffer, 4)) into the object's plugin data (offset at 0x735620) +0, +4 and +8. When +4 (a size) is set,
// allocates that many bytes into +0xC (engine malloc hook 0x7310D0, hint 0x3012A) and, if the size is still set,
// fills them with 0x24D518(stream, block, size). Returns stream.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00252ea8 {
PS2X_DECOMP(0x252EA8, ReadPluginBlock735620, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(stream);
    const uint32_t data = arg(ctx, 2) + g.ld32(0x735620u);
    call(rdram, ctx, runtime, 0x249EF8u, {s, data, 4});
    call(rdram, ctx, runtime, 0x249EF8u, {s, data + 4, 4});
    call(rdram, ctx, runtime, 0x249EF8u, {s, data + 8, 4});
    const uint32_t size = g.ld32(data + 4);
    setReg(ctx, 3, 0x730000);
    if (size != 0)
    {
        const uint32_t block = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {size, 0x3012A});
        const uint32_t size2 = g.ld32(data + 4);
        g.st32(data + 0xC, block);
        setReg(ctx, 6, size2);
        if (size2 != 0)
            call(rdram, ctx, runtime, 0x24D518u, {s, block, size2});
    }
    setReg64(ctx, 2, stream);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00252ea8

// ===== 0x252F40 PluginFlag561C (was 00252f40_PluginFlag561C.cpp) =====
// 0x252F40 PluginFlag561C(obj): 8 when the word at obj + 0x73561C's offset is set, else 0.
#include "ps2x_decomp.h"
namespace fn_00252f40 {
PS2X_DECOMP(0x252F40, PluginFlag561C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t off = g.ld32(0x73561Cu);
    setReg(ctx, 3, off);
    const uint32_t p = arg(ctx, 0) + off;
    setReg(ctx, 4, p);
    const uint32_t v = g.ld32(p);
    setReg(ctx, 5, v);
    ret(ctx, v != 0 ? 8u : 0u);
}
} // namespace fn_00252f40

// ===== 0x252F60 WritePluginWords561C (was 00252f60_WritePluginWords561C.cpp) =====
// 0x252F60 WritePluginWords561C(stream, unused, obj): remembers obj at 0x735618 and writes two 4-byte words of obj's
// plugin data (obj + the offset at 0x73561C: +0 and +0x14) with 0x249E08(stream, word, 4); returns stream.
#include "ps2x_decomp.h"
namespace fn_00252f60 {
PS2X_DECOMP(0x252F60, WritePluginWords561C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), obj = arg(ctx, 2);
    const uint32_t offset = g.ld32(0x73561Cu);
    g.st32(0x735618u, obj);
    const uint32_t data = obj + offset;
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, 0x735618u);
    call(rdram, ctx, runtime, 0x249E08u, {stream, data, 4});
    call(rdram, ctx, runtime, 0x249E08u, {stream, data + 0x14u, 4});
    return ret(ctx, stream);
}
} // namespace fn_00252f60

// ===== 0x252FC0 ReadWorldSectorHeader (was 00252fc0_ReadWorldSectorHeader.cpp) =====
// 0x252FC0 ReadWorldSectorHeader(stream, length, object): reads two words from the stream (0x249EF8 read(stream,
// buffer, 4)) into the object's plugin data (offset at 0x73561C) +0 and +0x14, then clears +0x14, makes the object
// current (0x735618, with the flag at 0x735628 = 1) and calls 0x252918 UpdateWorldSector735618. Returns stream.
#include "ps2x_decomp.h"
namespace fn_00252fc0 {
PS2X_DECOMP(0x252FC0, ReadWorldSectorHeader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60);
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(stream), object = arg(ctx, 2);
    const uint32_t data = object + g.ld32(0x73561Cu);
    call(rdram, ctx, runtime, 0x249EF8u, {s, data, 4});
    call(rdram, ctx, runtime, 0x249EF8u, {s, data + 0x14, 4});
    g.st32(data + 0x14, 0);
    g.st32(0x735618u, object);
    g.st32(0x735628u, 1);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x252918u);
    setReg64(ctx, 2, stream);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00252fc0

// ===== 0x253048 WorldSectorPluginAttach (was 00253048_WorldSectorPluginAttach.cpp) =====
// 0x253048 WorldSectorPluginAttach(): clears 0x735618, then registers plugin 0x12A twice: 0x25CC68(0x2C, 0x12A,
// 0x252BD0, 0x252C48, 0) -> offset at 0x73561C plus its stream callbacks 0x25CCB0(0x12A, 0x252FC0, 0x252F60,
// 0x252F40), and 0x25B7A8(0x68, 0x12A, 0x252C80, 0x252CB8, 0) -> offset at 0x735620 plus 0x25B7F0(0x12A, 0x252EA8,
// 0x252E28, 0x252DF8). Stops at the first negative result. Returns 1 when all worked, else 0.
#include "ps2x_decomp.h"
namespace fn_00253048 {
PS2X_DECOMP(0x253048, WorldSectorPluginAttach, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const auto failed = [&] { return static_cast<int64_t>(reg64(ctx, 2)) < 0; };
    g.st32(0x735618u, 0);
    call(rdram, ctx, runtime, 0x25CC68u, {0x2C, 0x12A, 0x252BD0u, 0x252C48u, 0});
    g.st32(0x73561Cu, reg(ctx, 2));
    if (failed())
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x25CCB0u, {0x12A, 0x252FC0u, 0x252F60u, 0x252F40u});
    if (failed())
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x25B7A8u, {0x68, 0x12A, 0x252C80u, 0x252CB8u, 0});
    g.st32(0x735620u, reg(ctx, 2));
    if (failed())
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x25B7F0u, {0x12A, 0x252EA8u, 0x252E28u, 0x252DF8u});
    return ret(ctx, failed() ? 0 : 1);
}
} // namespace fn_00253048

// ===== 0x253150 FreeChain58 (was 00253150_FreeChain58.cpp) =====
// 0x253150 FreeChain58(head): frees every block on the chain starting at *head (next link at +0x58) with RwFree,
// taking each off the front first, until *head is NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00253150 {
PS2X_DECOMP(0x253150, FreeChain58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t head = arg(ctx, 0);
    setReg(ctx, 2, 0x730000u);
    while (g.ld32(head) != 0)
    {
        const uint32_t block = g.ld32(head);
        g.st32(head, g.ld32(block + 0x58u));
        const uint32_t rwFree = g.ld32(rw_engine::kFree);
        setReg(ctx, 2, rwFree);
        call(rdram, ctx, runtime, rwFree, {block});
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00253150

// ===== 0x2531B0 FreeLinkedList (was 002531b0_FreeLinkedList.cpp) =====
// 0x2531B0 FreeLinkedList(head): pops every node off the list at *head (next pointer at +0xC) and frees it with the
// engine's free hook (0x7310D4). v0 is left as the last free's result, or 0x730000 when the list was empty.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002531b0 {
PS2X_DECOMP(0x2531B0, FreeLinkedList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint32_t head = arg(ctx, 0);
    if (g.ld32(head) == 0)
        return ret(ctx, 0x730000);
    while (g.ld32(head) != 0)
    {
        const uint32_t node = g.ld32(head);
        const uint32_t next = g.ld32(node + 0xC);
        g.st32(head, next);
        setReg(ctx, 3, next);
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {node});
    }
    setReg(ctx, 3, 0);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002531b0

// ===== 0x253210 CountCallback (was 00253210_CountCallback.cpp) =====
// 0x253210 CountCallback(obj, counter): an iteration callback: counts *counter up and returns obj; with a NULL obj
// or counter it reports error 0x12A (code 0x80000016 via 0x24A120, the error block on the stack to 0x24A068) and
// returns NULL.
#include "ps2x_decomp.h"
namespace fn_00253210 {
PS2X_DECOMP(0x253210, CountCallback, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0), counter = arg(ctx, 1);
    if (reg64(ctx, 4) != 0 && reg64(ctx, 5) != 0)
    {
        const uint32_t count = g.ld32(counter) + 1u;
        setReg(ctx, 3, count);
        g.st32(counter, count);
        return ret(ctx, obj);
    }
    const uint32_t error = stackFrame.at(0);
    g.st32(error, 0x12Au);
    setReg(ctx, 2, 0x12Au);
    call(rdram, ctx, runtime, 0x24A120u, {0x80000016u});
    g.st32(error + 4u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    return ret(ctx, 0);
}
} // namespace fn_00253210

// ===== 0x253270 CountWith253210 (was 00253270_CountWith253210.cpp) =====
// 0x253270 CountWith253210(obj): counts the items 0x25CBC8(obj, 0x253210 CountCallback, &count) walks; with a NULL
// obj reports error 0x12A (code 0x80000016 via 0x24A120 / 0x24A068) and returns -1.
#include "ps2x_decomp.h"
namespace fn_00253270 {
PS2X_DECOMP(0x253270, CountWith253210, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    if (reg64(ctx, 4) == 0)
    {
        const uint32_t error = stackFrame.at(0);
        g.st32(error, 0x12Au);
        setReg(ctx, 2, 0x12Au);
        call(rdram, ctx, runtime, 0x24A120u, {0x80000016u});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0xFFFFFFFFu);
    }
    const uint32_t count = stackFrame.at(0x10);
    g.st32(count, 0);
    setReg(ctx, 5, 0x253210u);
    setReg(ctx, 6, count);
    call(rdram, ctx, runtime, 0x25CBC8u);
    return ret(ctx, g.ld32(count));
}
} // namespace fn_00253270

// ===== 0x2532D0 ReadGlobals6B3F98 (was 002532d0_ReadGlobals6B3F98.cpp) =====
// 0x2532D0 ReadGlobals6B3F98(stream, size): reads one word from the stream into 0x6B3F98 (0x249EF8 read(stream, buffer, 4)); when size
// is 8, also reads a second word into 0x6B3F9C. Returns stream, or NULL if a read failed.
#include "ps2x_decomp.h"
namespace fn_002532d0 {
PS2X_DECOMP(0x2532D0, ReadGlobals6B3F98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x30);
    const uint64_t stream = reg64(ctx, 4), size = reg64(ctx, 5);
    if (call(rdram, ctx, runtime, 0x249EF8u, {static_cast<uint32_t>(stream), 0x6B3F98u, 4}) == 0)
        return ret(ctx, 0);
    if (size != 8)
    {
        setReg64(ctx, 2, stream);
        ctx->pc = reg(ctx, 31);
        return;
    }
    if (call(rdram, ctx, runtime, 0x249EF8u, {static_cast<uint32_t>(stream), 0x6B3F9Cu, 4}) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 2, stream);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002532d0

// ===== 0x253348 WriteBounds253348 (was 00253348_WriteBounds253348.cpp) =====
// 0x253348 WriteBounds253348(stream, unused, obj): writes the two 4-byte words at +0x2C and +0x30 of the object at obj+0x6C
// with 0x249E08(stream, word, 4); returns stream when both worked, else NULL.
#include "ps2x_decomp.h"
namespace fn_00253348 {
PS2X_DECOMP(0x253348, WriteBounds253348, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), obj = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x249E08u, {stream, g.ld32(obj + 0x6Cu) + 0x2Cu, 4});
    const bool first = reg64(ctx, 2) != 0;
    setReg(ctx, 4, stream);
    if (!first)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x249E08u, {stream, g.ld32(obj + 0x6Cu) + 0x30u, 4});
    return ret(ctx, reg64(ctx, 2) != 0 ? stream : 0u);
}
} // namespace fn_00253348

// ===== 0x2533B0 HasData6C (was 002533b0_HasData6C.cpp) =====
// 0x2533B0 HasData6C(obj): 8 when obj+0x6C is set and its +0x2C is not 0, else 0.
#include "ps2x_decomp.h"
namespace fn_002533b0 {
PS2X_DECOMP(0x2533B0, HasData6C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0x6Cu);
    setReg(ctx, 2, p);
    if (p == 0)
        return ret(ctx, 0);
    const uint32_t v = g.ld32(p + 0x2Cu);
    setReg(ctx, 3, v);
    ret(ctx, v != 0 ? 8u : 0u);
}
} // namespace fn_002533b0

// ===== 0x2533D8 ReadGlobals6B3FA0 (was 002533d8_ReadGlobals6B3FA0.cpp) =====
// 0x2533D8 ReadGlobals6B3FA0(stream, size): reads one word from the stream into 0x6B3FA0 (0x249EF8 read(stream, buffer, 4)); when size
// is 8, also reads a second word into 0x6B3FA4. Returns stream, or NULL if a read failed.
#include "ps2x_decomp.h"
namespace fn_002533d8 {
PS2X_DECOMP(0x2533D8, ReadGlobals6B3FA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x30);
    const uint64_t stream = reg64(ctx, 4), size = reg64(ctx, 5);
    if (call(rdram, ctx, runtime, 0x249EF8u, {static_cast<uint32_t>(stream), 0x6B3FA0u, 4}) == 0)
        return ret(ctx, 0);
    if (size != 8)
    {
        setReg64(ctx, 2, stream);
        ctx->pc = reg(ctx, 31);
        return;
    }
    if (call(rdram, ctx, runtime, 0x249EF8u, {static_cast<uint32_t>(stream), 0x6B3FA4u, 4}) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 2, stream);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002533d8

// ===== 0x253450 WriteBounds253450 (was 00253450_WriteBounds253450.cpp) =====
// 0x253450 WriteBounds253450(stream, unused, obj): writes the two 4-byte words at +0x2C and +0x30 of the object at obj+0x7C
// with 0x249E08(stream, word, 4); returns stream when both worked, else NULL.
#include "ps2x_decomp.h"
namespace fn_00253450 {
PS2X_DECOMP(0x253450, WriteBounds253450, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), obj = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x249E08u, {stream, g.ld32(obj + 0x7Cu) + 0x2Cu, 4});
    const bool first = reg64(ctx, 2) != 0;
    setReg(ctx, 4, stream);
    if (!first)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x249E08u, {stream, g.ld32(obj + 0x7Cu) + 0x30u, 4});
    return ret(ctx, reg64(ctx, 2) != 0 ? stream : 0u);
}
} // namespace fn_00253450

// ===== 0x2534B8 HasData7C (was 002534b8_HasData7C.cpp) =====
// 0x2534B8 HasData7C(obj): 8 when obj+0x7C is set and its +0x2C is not 0, else 0.
#include "ps2x_decomp.h"
namespace fn_002534b8 {
PS2X_DECOMP(0x2534B8, HasData7C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0x7Cu);
    setReg(ctx, 2, p);
    if (p == 0)
        return ret(ctx, 0);
    const uint32_t v = g.ld32(p + 0x2Cu);
    setReg(ctx, 3, v);
    ret(ctx, v != 0 ? 8u : 0u);
}
} // namespace fn_002534b8

// ===== 0x2534F0 AddToField0 (was 002534f0_AddToField0.cpp) =====
// 0x2534F0 AddToField0(p, n): *p += n; returns the old value.
#include "ps2x_decomp.h"
namespace fn_002534f0 {
PS2X_DECOMP(0x2534F0, AddToField0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0), old = g.ld32(p);
    g.st32(p, old + arg(ctx, 1));
    ret(ctx, old);
}
} // namespace fn_002534f0

// ===== 0x253500 StreamReadSector (was 00253500_StreamReadSector.cpp) =====
// 0x253500 StreamReadSector(stream, heap, ctxRec, flags): reads a world sector (chunk 1, version 0x35000..0x37002,
// then a 0x2C-byte header {material base u16 +0, triangles +4, vertices +8, bounding box +0xC/+0x18 (12 bytes
// each)}) into a block of the size at 0x5C1280 from 0x2534F0(heap, size): kind -1, the boxes at +0x6C / +0x60,
// the counts as halfwords +0x80 / +0x84 / +0x82, the 0x20 bytes at +0x10 cleared (texture coordinate set
// pointers), two empty lists at +0x38 / +0x40. Unless the world (ctxRec+8) has 0x1000000 (native data): the
// vertices (12 bytes each, +8, 0x249EA8), the normals (flags 0x10, 4 bytes each, +0xC) and the prelit colours
// (flags 8, 4 bytes each, +0x30) via 0x24D518, one texture coordinate set per ctxRec+0x20 (8 bytes a vertex),
// the triangles (8 bytes each, +4, 0x249E58; before version 0x36002 each one's halfwords are rotated left). Then
// the plugins (0x24E560 / 0x24DC20 on 0x5C1280; the words at 0x6B3FA0 / 0x6B3FA4 cleared between) and, when the
// word at gp-0x70D0 is set, 0x24DDB0(0x5C1280, it, sector, the word at gp-0x70CC). Returns the sector, or 0: a
// failed allocation reports 0x80000013, a bad version 0x80000004; after the block exists it is destroyed with
// 0x25BC40 (bit 0 of ctxRec+3) or 0x25BD50.
// 0x110-byte frame: header +0, error records +0x30 / +0x40, a triangle +0x50, version +0x60, ra +0x70,
// fp +0x80, s7..s0 +0x90..+0x100.
#include "ps2x_decomp.h"
#include <tuple>
namespace fn_00253500 {
PS2X_DECOMP(0x253500, StreamReadSector, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint64_t stream = reg64(ctx, 4), heap = reg64(ctx, 5), rec64 = reg64(ctx, 6), flags = reg64(ctx, 7);
    const uint32_t rec = static_cast<uint32_t>(rec64);
    Frame f(ctx, 0x110);
    const uint32_t sp = f.at(0);
    uint64_t s[16], fpSave[2]; // s0-s7, fp
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x100u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x108u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x80u), fpSave[0]);
    g.st64(f.at(0x88u), fpSave[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x70u), ra);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto report = [&](uint32_t record, uint32_t code) {
        g.st32(record, 2);
        setReg(ctx, 4, code);
        fn(0x24A120u);
        g.st32(record + 4u, reg(ctx, 2));
        setReg(ctx, 4, record);
        fn(0x24A068u);
    };
    const auto alloc = [&](uint32_t size) {
        setReg64(ctx, 4, heap);
        setReg(ctx, 5, size);
        return fn(0x2534F0u);
    };
    const auto noMemory = [&](uint32_t record, uint32_t size) { // 0x80000013 with the size still in a1
        setReg(ctx, 5, size);
        report(record, 0x80000013u);
    };
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, 1);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, sp + 0x60u);
    if (fn(0x249C28u) == 0)
    {
        setReg(ctx, 3, g.ld32(sp + 0x60u));
        return finish(0);
    }
    if (g.ld32(sp + 0x60u) - 0x35000u >= 0x2003u)
    {
        report(sp + 0x30u, 0x80000004u);
        return finish(0);
    }
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, sp);
    setReg(ctx, 6, 0x2C);
    if (fn(0x24D518u) != 0x2C)
    {
        setReg(ctx, 3, 0x2C);
        return finish(0);
    }
    const uint64_t sec64 = alloc(g.ld32(0x5C1280u));
    const uint32_t sec = static_cast<uint32_t>(sec64);
    if (sec64 == 0)
    {
        noMemory(sp + 0x30u, g.ld32(0x5C1280u));
        return finish(0);
    }
    // the header
    g.st32(sec, 0xFFFFFFFFu);
    for (uint32_t b = 0; b < 8; ++b)
        g.st8(sec + 0x6Cu + b, g.ld8(sp + 0xCu + b));
    g.st32(sec + 0x74u, g.ld32(sp + 0x14u));
    for (uint32_t b = 0; b < 8; ++b)
        g.st8(sec + 0x60u + b, g.ld8(sp + 0x18u + b));
    g.st32(sec + 0x68u, g.ld32(sp + 0x20u));
    g.st16(sec + 0x80u, g.ld16(sp));
    g.st16(sec + 0x84u, g.ld16(sp + 4u));
    g.st32(sec + 4u, 0);
    g.st32(sec + 8u, 0);
    g.st32(sec + 0x30u, 0);
    g.st32(sec + 0xCu, 0);
    g.st16(sec + 0x82u, g.ld16(sp + 8u));
    setReg(ctx, 4, sec + 0x10u);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x20);
    fn(0x3124F4u); // memset(+0x10, 0, 0x20)
    g.st32(sec + 0x3Cu, sec + 0x38u);
    g.st32(sec + 0x44u, sec + 0x40u);
    g.st32(sec + 0x7Cu, 0);
    g.st32(sec + 0x34u, 0);
    g.st32(sec + 0x78u, 0);
    g.st32(sec + 0x38u, sec + 0x38u);
    g.st32(sec + 0x40u, sec + 0x40u);
    bool ok = true; // s4
    // the delay-slot values the failure path still holds
    const auto destroy = [&]() {
        const uint32_t keep = g.ld8(rec + 3u) & 1u;
        setReg(ctx, 2, keep);
        setReg64(ctx, 4, sec64);
        fn(keep ? 0x25BC40u : 0x25BD50u);
        finish(0);
    };
    if ((g.ld32(rec + 8u) & 0x1000000u) == 0)
    {
        const uint32_t vertices = g.ld32(sp + 8u);
        if (vertices != 0)
        {
            // the vertices
            const int64_t bytes = static_cast<int64_t>(static_cast<int32_t>(vertices)) * 0xC;
            const uint32_t size = static_cast<uint32_t>(bytes);
            ctx->lo = sx(size);
            ctx->hi = sx(static_cast<uint32_t>(static_cast<uint64_t>(bytes) >> 32));
            const uint32_t v = static_cast<uint32_t>(alloc(size));
            g.st32(sec + 8u, v);
            if (v == 0)
            {
                noMemory(sp + 0x30u, size);
                ok = false;
            }
            setReg(ctx, 6, size);
            if (!ok)
                return destroy();
            setReg64(ctx, 4, stream);
            setReg(ctx, 5, g.ld32(sec + 8u));
            if (fn(0x249EA8u) == 0)
                return destroy();
            // the normals, then the prelit colours (4 bytes a vertex, read whole)
            for (const auto [bit, field, whole] : {std::tuple{0x10u, 0xCu, true}, std::tuple{8u, 0x30u, false}})
            {
                setReg(ctx, 2, g.ld32(sp + 8u));
                if ((flags & bit) == 0)
                    continue;
                const uint32_t n = g.ld32(sp + 8u) << 2;
                const uint32_t p = static_cast<uint32_t>(alloc(n));
                g.st32(sec + field, p);
                if (p == 0)
                {
                    noMemory(sp + 0x40u, n);
                    ok = false;
                }
                if (!ok)
                {
                    if (!whole)
                        setReg(ctx, 6, n);
                    else
                        setReg64(ctx, 4, stream);
                    return destroy();
                }
                setReg64(ctx, 4, stream);
                setReg(ctx, 5, g.ld32(sec + field));
                setReg(ctx, 6, n);
                const uint64_t got = fn(0x24D518u);
                if (whole ? got != sx(n) : got == 0)
                    return destroy();
            }
            // the texture coordinate sets
            const int32_t sets = static_cast<int32_t>(g.ld32(rec + 0x20u));
            if (sets > 0)
            {
                const uint32_t n = static_cast<uint32_t>(g.ld16(sec + 0x82u)) << 3;
                uint32_t slot = sec + 0x10u;
                int32_t k = 0;
                do
                {
                    const uint64_t p = alloc(n);
                    g.st32(slot, static_cast<uint32_t>(p));
                    if (p == 0)
                    {
                        g.st32(sp + 0x40u, 2);
                        setReg(ctx, 5, n);
                        setReg(ctx, 4, 0x80000013u);
                        fn(0x24A120u);
                        g.st32(sp + 0x44u, reg(ctx, 2));
                        setReg(ctx, 4, sp + 0x40u);
                        fn(0x24A068u);
                        ok = false;
                        break;
                    }
                    setReg64(ctx, 4, stream);
                    setReg64(ctx, 5, p);
                    setReg(ctx, 6, n);
                    if (fn(0x249EA8u) == 0)
                    {
                        ok = false;
                        break;
                    }
                    ++k;
                    slot += 4u;
                } while (k < static_cast<int32_t>(g.ld32(rec + 0x20u)));
            }
        }
        else
            setReg(ctx, 2, 0xC);
        // the triangles
        const uint32_t tris = g.ld32(sp + 4u);
        setReg(ctx, 5, tris);
        if (!ok)
            return destroy();
        if (tris != 0)
        {
            const uint32_t size = tris << 3;
            const uint32_t t = static_cast<uint32_t>(alloc(size));
            g.st32(sec + 4u, t);
            if (t == 0)
            {
                noMemory(sp + 0x30u, size);
                setReg(ctx, 6, size);
                return destroy();
            }
            setReg64(ctx, 4, stream);
            setReg(ctx, 5, g.ld32(sec + 4u));
            setReg(ctx, 6, size);
            if (fn(0x249E58u) == 0)
            {
                setReg(ctx, 3, g.ld32(sp + 0x60u));
                return destroy();
            }
            // older streams: each triangle's halfwords rotated left by one
            if (g.ld32(sp + 0x60u) <= 0x36001u && static_cast<int32_t>(g.ld32(sp + 4u)) > 0)
            {
                int32_t k = 0;
                do
                {
                    const uint32_t off = static_cast<uint32_t>(k) << 3;
                    ++k;
                    const uint32_t tri = g.ld32(sec + 4u) + off;
                    for (uint32_t b = 0; b < 8; ++b)
                        g.st8(sp + 0x50u + b, g.ld8(tri + b));
                    setReg64(ctx, 7, g.ld64(sp + 0x50u));
                    g.st16(g.ld32(sec + 4u) + off, g.ld16(sp + 0x52u));
                    g.st16(g.ld32(sec + 4u) + off + 2u, g.ld16(sp + 0x54u));
                    g.st16(g.ld32(sec + 4u) + off + 4u, g.ld16(sp + 0x56u));
                    g.st16(g.ld32(sec + 4u) + off + 6u, g.ld16(sp + 0x50u));
                    setReg(ctx, 5, g.ld32(sec + 4u) + off);
                    setReg(ctx, 4, g.ld32(sec + 4u));
                    setReg(ctx, 3, g.ld16(sp + 0x50u));
                } while (k < static_cast<int32_t>(g.ld32(sp + 4u)));
            }
        }
    }
    // the plugins
    setReg(ctx, 7, 0x5C0000u);
    setReg(ctx, 4, 0x5C1280u);
    setReg64(ctx, 5, sec64);
    fn(0x24E560u);
    g.st32(0x6B3FA0u, 0);
    g.st32(0x6B3FA4u, 0);
    setReg(ctx, 1, 0x6B0000u);
    setReg(ctx, 4, 0x5C1280u);
    setReg64(ctx, 5, stream);
    setReg64(ctx, 6, sec64);
    const uint64_t pluginsOk = fn(0x24DC20u);
    const uint32_t gp = reg(ctx, 28);
    const uint32_t hook = g.ld32(gp - 0x70D0u);
    setReg(ctx, 5, hook);
    if (pluginsOk == 0)
        return destroy();
    setReg(ctx, 7, g.ld32(gp - 0x70CCu));
    if (hook == 0)
        return finish(sec64);
    setReg(ctx, 4, 0x5C1280u);
    setReg64(ctx, 6, sec64);
    fn(0x24DDB0u);
    finish(sec64);
}
} // namespace fn_00253500

// ===== 0x253A30 StreamReadSplitNode (was 00253a30_StreamReadSplitNode.cpp) =====
// 0x253A30 StreamReadSplitNode(stream, heap, ctxRec, flags): reads a world split node (chunk 1, version 0x35000..
// 0x37002, then 0x18 bytes) into a new 0x18-byte block from 0x2534F0(heap, 0x18): +0 = the first word, +4 = the
// plane value, +0x10 / +0x14 = the two values at +0x10 / +0x14 when flags has 0x40000000, else the plane value
// twice. Then each child (left +8, right +0xC): a leaf (its word in the read data nonzero: chunk 9, 0x253500) or
// another split (chunk 0xA, this function). A bad version reports error 0x80000004 (0x24A120, 0x24A068 with the
// {2, code} record at sp+0x20); a failed allocation reports 0x80000013. If a child fails, the left child is destroyed
// (0x25BC40 when bit 0 of ctxRec+3 is set, else 0x25BD50) and 0 is returned; else the node.
// 0xC0-byte frame: the read data +0, the error record +0x20, size +0x30, version +0x34, ra +0x40, s6..s0 +0x50..+0xB0.
#include "ps2x_decomp.h"
namespace fn_00253a30 {
static void streamReadSplitNode(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint64_t stream = reg64(ctx, 4), heap = reg64(ctx, 5), rec = reg64(ctx, 6), flags = reg64(ctx, 7);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    uint64_t s[14]; // s0-s6
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 7; ++i)
    {
        g.st64(f.at(0xB0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xB8u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x40u), ra);
    const uint64_t version = sp + 0x34u;
    setReg64(ctx, 18, stream);
    setReg64(ctx, 19, heap);
    setReg64(ctx, 21, rec);
    setReg64(ctx, 20, flags);
    setReg(ctx, 22, static_cast<uint32_t>(version));
    bool ok = true; // s0
    setReg(ctx, 16, 1);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    // the error report: {2, code} at sp+0x20
    const auto report = [&](uint32_t code) {
        g.st32(sp + 0x20u, 2);
        setReg(ctx, 4, code);
        call(rdram, ctx, runtime, 0x24A120u);
        g.st32(sp + 0x24u, reg(ctx, 2));
        setReg(ctx, 4, sp + 0x20u);
        call(rdram, ctx, runtime, 0x24A068u);
    };
    const auto versionOk = [&]() {
        const bool good = g.ld32(sp + 0x34u) - 0x35000u < 0x2003u;
        setReg(ctx, 3, good ? 1u : 0u);
        setReg(ctx, 2, 2);
        return good;
    };
    setReg(ctx, 5, 1);
    setReg(ctx, 6, sp + 0x30u);
    setReg(ctx, 7, static_cast<uint32_t>(version));
    call(rdram, ctx, runtime, 0x249C28u);
    if (reg64(ctx, 2) == 0)
        return finish(0);
    setReg(ctx, 4, sp);
    if (!versionOk())
    {
        report(0x80000004u);
        return finish(0);
    }
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x18);
    call(rdram, ctx, runtime, 0x3124F4u); // memset(sp, 0, 0x18)
    setReg(ctx, 6, g.ld32(sp + 0x30u));
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, sp);
    call(rdram, ctx, runtime, 0x24D518u);
    const uint64_t size = sx(g.ld32(sp + 0x30u));
    setReg64(ctx, 3, size);
    if (reg64(ctx, 2) != size)
        return finish(0);
    setReg64(ctx, 4, heap);
    setReg(ctx, 5, 0x18);
    call(rdram, ctx, runtime, 0x2534F0u);
    const uint64_t node64 = reg64(ctx, 2);
    const uint32_t node = static_cast<uint32_t>(node64);
    setReg64(ctx, 17, node64);
    setReg(ctx, 3, g.ld32(sp));
    if (node64 == 0)
    {
        setReg(ctx, 2, 2);
        setReg(ctx, 5, 0x18);
        report(0x80000013u);
        return finish(0);
    }
    setReg64(ctx, 2, flags & 0x40000000u);
    g.st32(node, g.ld32(sp));
    ctx->f[0] = g.ldf(sp + 4u);
    g.stf(node + 4u, ctx->f[0]);
    if (flags & 0x40000000u)
    {
        ctx->f[0] = g.ldf(sp + 0x10u);
        g.stf(node + 0x10u, ctx->f[0]);
        ctx->f[1] = g.ldf(sp + 0x14u);
    }
    else
    {
        ctx->f[0] = g.ldf(sp + 4u);
        g.stf(node + 0x10u, ctx->f[0]);
        ctx->f[1] = g.ldf(sp + 4u);
    }
    g.stf(node + 0x14u, ctx->f[1]);
    // a child: a leaf (chunk 9) or a split (chunk 0xA); the version is checked again
    const auto child = [&](uint32_t field, bool leaf, uint32_t retAddr) {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, leaf ? 9u : 0xAu);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, static_cast<uint32_t>(version));
        call(rdram, ctx, runtime, 0x249C28u);
        if (reg64(ctx, 2) == 0)
        {
            ok = false;
            setReg(ctx, 3, g.ld32(sp + 0x34u));
            return;
        }
        if (!versionOk())
        {
            report(0x80000004u);
            ok = false;
            setReg64(ctx, 4, stream);
            return;
        }
        setReg64(ctx, 4, stream);
        setReg64(ctx, 5, heap);
        setReg64(ctx, 6, rec);
        setReg64(ctx, 7, flags);
        if (leaf)
            call(rdram, ctx, runtime, 0x253500u);
        else
        {
            setReg(ctx, 31, retAddr);
            streamReadSplitNode(rdram, ctx, runtime);
        }
        const uint64_t got = reg64(ctx, 2);
        g.st32(node + field, static_cast<uint32_t>(got));
        if (got == 0)
            ok = false;
    };
    setReg64(ctx, 2, sx(g.ld32(sp + 8u)));
    setReg64(ctx, 4, stream);
    child(8u, g.ld32(sp + 8u) != 0, 0x253C50u);
    if (ok)
    {
        setReg64(ctx, 2, sx(g.ld32(sp + 0xCu)));
        setReg(ctx, 7, static_cast<uint32_t>(version));
        child(0xCu, g.ld32(sp + 0xCu) != 0, 0x253D50u);
    }
    if (ok)
        return finish(node64);
    // a child failed: destroy the left one
    const uint32_t left = g.ld32(node + 8u);
    setReg(ctx, 4, left);
    if (left != 0)
    {
        const uint32_t keep = g.ld8(static_cast<uint32_t>(rec) + 3u) & 1u;
        setReg(ctx, 2, keep);
        call(rdram, ctx, runtime, keep ? 0x25BC40u : 0x25BD50u);
        g.st32(node + 8u, 0);
    }
    finish(0);
}

PS2X_DECOMP(0x253A30, StreamReadSplitNode, ps2x_decomp::Calls)
{
    streamReadSplitNode(rdram, ctx, runtime);
}
} // namespace fn_00253a30

// ===== 0x253DD8 StreamReadWorld (was 00253dd8_StreamReadWorld.cpp) =====
// 0x253DD8 StreamReadWorld(stream): reads a world. Its struct chunk (1, version 0x35000..0x37002) is the 0x40-byte
// header {root is a sector +0, inverse origin +4..+0xC, triangles +0x10, vertices +0x14, plane sectors +0x18,
// world sectors +0x1C, collision size +0x20 (must be 0), format +0x24, bounding box +0x28 (0x18 bytes)}. The block
// is sized from it: the world struct (0x5C1298) + 0x18 per plane sector + the sector size (0x5C1280) per world
// sector, and unless the format has 0x1000000 (native data) 0xC per vertex (+4 with normals 0x10, +4 with prelight
// 8, +8 per texture coordinate set) and 8 per triangle; the sets are format bits 16..23, else 2 (0x80) or bit 2.
// It comes from the engine's allocator (0x7310D0, flags 0x3000B), is cleared, and set up as object type 7 with
// flags 1, format +8, 2 +0xC, the origin negated +0x44, the set count +0x20, three empty lists +0x2C / +0x34 /
// +0x3C (the first also +0x28) and the box +0x50. Then the materials (chunk 8, 0x2583C0 into +0x10), the root
// (chunk 9 a sector 0x253500, or chunk 0xA a split 0x253A30, from the cursor after the world struct, into +0x1C),
// 0x25C1F8, 0x25C7E0(world, 0), 0x257DA8 for each material with a texture, the plugins (0x24E560 / 0x24DC20 on
// 0x5C1298; the words at 0x6B3F98 / 0x6B3F9C cleared between) and, when the word at gp-0x70D8 is set,
// 0x24DDB0(0x5C1298, it, world, the word at gp-0x70D4); last 0x25C540. Returns the world, or 0: a bad version
// reports 0x80000004, a failed allocation 0x80000013, as does a collision size; once the block exists failures
// destroy it with 0x25C730.
// 0x100-byte frame: header +0, error records +0x40 / +0x50, struct size +0x60, version +0x64 / +0x68, the cursor
// +0x6C, ra +0x70, s7..s0 +0x80..+0xF0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00253dd8 {
PS2X_DECOMP(0x253DD8, StreamReadWorld, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    Frame f(ctx, 0x100);
    const uint32_t sp = f.at(0);
    uint64_t s[16]; // s0-s7
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xF0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xF8u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x70u), ra);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto report = [&](uint32_t record, uint32_t code) {
        g.st32(record, 2);
        setReg(ctx, 4, code);
        fn(0x24A120u);
        g.st32(record + 4u, reg(ctx, 2));
        setReg(ctx, 4, record);
        fn(0x24A068u);
    };
    const auto findChunk = [&](uint32_t type, uint32_t sizeOut, uint32_t versionOut) {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, type);
        setReg(ctx, 6, sizeOut);
        setReg(ctx, 7, versionOut);
        return fn(0x249C28u);
    };
    const auto versionOk = [](uint32_t v) { return v - 0x35000u < 0x2003u; };
    // the struct
    if (findChunk(1, sp + 0x60u, sp + 0x64u) == 0)
    {
        setReg(ctx, 3, g.ld32(sp + 0x64u));
        return finish(0);
    }
    if (!versionOk(g.ld32(sp + 0x64u)))
    {
        report(sp + 0x40u, 0x80000004u);
        return finish(0);
    }
    setReg(ctx, 4, sp);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x40);
    fn(0x3124F4u); // memset
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, sp);
    setReg(ctx, 6, g.ld32(sp + 0x60u));
    if (fn(0x24D518u) != static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(sp + 0x60u)))))
        return finish(0);
    if (static_cast<int32_t>(g.ld32(sp + 0x20u)) > 0) // a collision size: not supported
    {
        report(sp + 0x40u, 0x80000004u);
        return finish(0);
    }
    // the block's size
    const uint32_t format = g.ld32(sp + 0x24u); // s3
    uint32_t size = g.ld32(0x5C1298u) + g.ld32(sp + 0x18u) * 0x18u + g.ld32(sp + 0x1Cu) * g.ld32(0x5C1280u); // s1
    uint32_t sets; // s2
    if (format & 0xFF0000u)
        sets = static_cast<uint32_t>(static_cast<int32_t>(format & 0xFF0000u) >> 16);
    else if (format & 0x80u)
        sets = 2;
    else
        sets = static_cast<uint32_t>(static_cast<int32_t>(format) >> 2) & 1u;
    if ((format & 0x1000000u) == 0)
    {
        const uint32_t vertices = g.ld32(sp + 0x14u);
        size += vertices * 0xCu;
        if (format & 0x10u)
            size += vertices << 2;
        if (format & 8u)
            size += vertices << 2;
        if (sets != 0)
            size += sets * vertices << 3;
        size += g.ld32(sp + 0x10u) << 3;
    }
    // lo / hi keep the last product, a2 / a3 the plane sectors' bytes and the sector size
    const int64_t product = (format & 0x1000000u) ? static_cast<int64_t>(static_cast<int32_t>(g.ld32(sp + 0x1Cu))) * static_cast<int32_t>(g.ld32(0x5C1280u))
                                                  : static_cast<int64_t>(static_cast<int32_t>(sets)) * static_cast<int32_t>(g.ld32(sp + 0x14u));
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(product))));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32))));
    setReg(ctx, 6, g.ld32(sp + 0x18u) * 0x18u);
    setReg(ctx, 7, g.ld32(0x5C1280u));
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 4, size);
    setReg(ctx, 5, 0x3000Bu);
    const uint64_t world64 = fn(g.ld32(0x7310D0u));
    const uint32_t world = static_cast<uint32_t>(world64); // s0
    if (world64 == 0)
    {
        setReg(ctx, 5, size);
        report(sp + 0x40u, 0x80000013u);
        return finish(0);
    }
    setReg64(ctx, 4, world64);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, size);
    fn(0x3124F4u);
    g.st32(sp + 0x6Cu, world + g.ld32(0x5C1298u)); // the cursor past the world struct
    g.st8(world, 7);
    g.st8(world + 1u, 0);
    g.st8(world + 2u, 0);
    g.st32(world + 4u, 0);
    g.st8(world + 3u, 1);
    setReg64(ctx, 4, world64);
    setReg(ctx, 5, size);
    fn(0x25C348u);
    g.st32(world + 8u, format);
    g.st32(world + 0xCu, 2);
    for (uint32_t k = 0; k < 3; ++k)
        g.stf(world + 0x44u + k * 4u, neg_s(g.ldf(sp + 4u + k * 4u)));
    g.st32(world + 0x20u, sets);
    const uint32_t list0 = world + 0x2Cu, list1 = world + 0x34u, list2 = world + 0x3Cu; // s6, t0, v1
    g.st32(world + 0x1Cu, 0);
    g.st32(world + 0x6Cu, 0);
    g.st32(list0, list0);
    g.st32(list0 + 4u, list0);
    g.st32(list1 + 4u, list1);
    g.st32(list2 + 4u, list2);
    g.st32(list1, list1);
    g.st32(list2, list2);
    setReg(ctx, 8, list1);
    const uint32_t version = sp + 0x68u; // s2
    const auto destroy = [&]() {
        setReg64(ctx, 4, world64);
        fn(0x25C730u);
        finish(0);
    };
    // the materials
    if (findChunk(8, 0, version) == 0)
        return destroy();
    if (!versionOk(g.ld32(version)))
    {
        report(sp + 0x40u, 0x80000004u);
        return destroy();
    }
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, world + 0x10u);
    if (fn(0x2583C0u) == 0)
        return destroy();
    // the root: a sector or a split
    const bool rootIsSector = g.ld32(sp) != 0;
    if (findChunk(rootIsSector ? 9u : 0xAu, 0, version) == 0)
        return destroy();
    if (!versionOk(g.ld32(version)))
    {
        setReg(ctx, 7, format);
        report(sp + 0x50u, 0x80000004u);
        return destroy();
    }
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, sp + 0x6Cu);
    setReg64(ctx, 6, world64);
    setReg(ctx, 7, format);
    const uint32_t root = static_cast<uint32_t>(fn(rootIsSector ? 0x253500u : 0x253A30u));
    g.st32(world + 0x1Cu, root);
    if (reg64(ctx, 2) == 0)
        return destroy();
    g.st32(world + 0x28u, list0);
    g.st32(world + 0x24u, 0);
    const uint64_t box0 = g.ld64(sp + 0x28u), box1 = g.ld64(sp + 0x30u), box2 = g.ld64(sp + 0x38u);
    g.st64(world + 0x50u, box0);
    g.st64(world + 0x58u, box1);
    g.st64(world + 0x60u, box2);
    setReg64(ctx, 6, box0);
    setReg64(ctx, 4, world64);
    fn(0x25C1F8u);
    setReg64(ctx, 4, world64);
    setReg(ctx, 5, 0);
    fn(0x25C7E0u);
    // the materials' textures
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(world + 0x14u)); ++i)
    {
        const uint32_t material = g.ld32(g.ld32(world + 0x10u) + static_cast<uint32_t>(i) * 4u);
        const uint32_t texture = g.ld32(material);
        if (texture == 0)
            continue;
        setReg(ctx, 4, material);
        setReg(ctx, 5, texture);
        fn(0x257DA8u);
    }
    // the plugins
    setReg(ctx, 4, 0x5C1298u);
    setReg64(ctx, 5, world64);
    fn(0x24E560u);
    setReg(ctx, 1, 0x6B0000u);
    g.st32(0x6B3F98u, 0);
    g.st32(0x6B3F9Cu, 0);
    setReg(ctx, 4, 0x5C1298u);
    setReg64(ctx, 5, stream);
    setReg64(ctx, 6, world64);
    if (fn(0x24DC20u) == 0)
    {
        setReg(ctx, 5, g.ld32(reg(ctx, 28) - 0x70D8u));
        return destroy();
    }
    const uint32_t hook = g.ld32(reg(ctx, 28) - 0x70D8u);
    setReg(ctx, 5, hook);
    setReg(ctx, 7, g.ld32(reg(ctx, 28) - 0x70D4u));
    if (hook != 0)
    {
        setReg(ctx, 4, 0x5C1298u);
        setReg64(ctx, 6, world64);
        fn(0x24DDB0u);
    }
    setReg64(ctx, 4, world64);
    if (fn(0x25C540u) == 0)
        return destroy();
    finish(world64);
}
} // namespace fn_00253dd8

// ===== 0x2542C0 DecrementCount6B3F94 (was 002542c0_DecrementCount6B3F94.cpp) =====
// 0x2542C0 DecrementCount6B3F94(object): a for-each callback that takes one off the count at 0x6B3F94 and returns
// object (all of a0) to go on.
// Reached only through a pointer; its funcs2 entry 0x2542B0 starts with four dead instructions of the functions before.
#include "ps2x_decomp.h"
namespace fn_002542c0 {
PS2X_DECOMP(0x2542C0, DecrementCount6B3F94, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x6B3F94u, g.ld32(0x6B3F94u) - 1u);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_002542c0

// ===== 0x2542E0 IncCount3F94 (was 002542e0_IncCount3F94.cpp) =====
// 0x2542E0 IncCount3F94(a0): 0x6B3F94 += 1; returns a0.
#include "ps2x_decomp.h"
namespace fn_002542e0 {
PS2X_DECOMP(0x2542E0, IncCount3F94, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = g.ld32(0x6B3F94u) + 1u;
    setReg(ctx, 3, n);
    g.st32(0x6B3F94u, n);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns a0 (the whole register)
    retVoid(ctx);
}
} // namespace fn_002542e0

// ===== 0x254300 Call2557E0 (was 00254300_Call2557E0.cpp) =====
// 0x254300 Call2557E0(...): calls 0x2557E0 with the arguments as they are and returns what it returns. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"
namespace fn_00254300 {
PS2X_DECOMP(0x254300, Call2557E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x2557E0u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_00254300

// ===== 0x254320 Call2554D0 (was 00254320_Call2554D0.cpp) =====
// 0x254320 Call2554D0(...): calls 0x2554D0 with the arguments as they are and returns what it returns. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"
namespace fn_00254320 {
PS2X_DECOMP(0x254320, Call2554D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x2554D0u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_00254320

// ===== 0x254340 ReadGlobals6B3FB0 (was 00254340_ReadGlobals6B3FB0.cpp) =====
// 0x254340 ReadGlobals6B3FB0(stream, size): reads one word from the stream into 0x6B3FB0 (0x249EF8 read(stream, buffer, 4)); when size
// is 8, also reads a second word into 0x6B3FB4. Returns stream, or NULL if a read failed.
#include "ps2x_decomp.h"
namespace fn_00254340 {
PS2X_DECOMP(0x254340, ReadGlobals6B3FB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x30);
    const uint64_t stream = reg64(ctx, 4), size = reg64(ctx, 5);
    if (call(rdram, ctx, runtime, 0x249EF8u, {static_cast<uint32_t>(stream), 0x6B3FB0u, 4}) == 0)
        return ret(ctx, 0);
    if (size != 8)
    {
        setReg64(ctx, 2, stream);
        ctx->pc = reg(ctx, 31);
        return;
    }
    if (call(rdram, ctx, runtime, 0x249EF8u, {static_cast<uint32_t>(stream), 0x6B3FB4u, 4}) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 2, stream);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00254340

// ===== 0x2543B8 WriteBounds2543B8 (was 002543b8_WriteBounds2543B8.cpp) =====
// 0x2543B8 WriteBounds2543B8(stream, unused, obj): writes the two 4-byte words at +0x2C and +0x30 of the object at obj+0x6C
// with 0x249E08(stream, word, 4); returns stream when both worked, else NULL.
#include "ps2x_decomp.h"
namespace fn_002543b8 {
PS2X_DECOMP(0x2543B8, WriteBounds2543B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), obj = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x249E08u, {stream, g.ld32(obj + 0x6Cu) + 0x2Cu, 4});
    const bool first = reg64(ctx, 2) != 0;
    setReg(ctx, 4, stream);
    if (!first)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x249E08u, {stream, g.ld32(obj + 0x6Cu) + 0x30u, 4});
    return ret(ctx, reg64(ctx, 2) != 0 ? stream : 0u);
}
} // namespace fn_002543b8

// ===== 0x254420 HasData6CB (was 00254420_HasData6CB.cpp) =====
// 0x254420 HasData6CB(obj): 8 when obj+0x6C is set and its +0x2C is not 0, else 0.
#include "ps2x_decomp.h"
namespace fn_00254420 {
PS2X_DECOMP(0x254420, HasData6CB, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0x6Cu);
    setReg(ctx, 2, p);
    if (p == 0)
        return ret(ctx, 0);
    const uint32_t v = g.ld32(p + 0x2Cu);
    setReg(ctx, 3, v);
    ret(ctx, v != 0 ? 8u : 0u);
}
} // namespace fn_00254420

// ===== 0x254448 IncWordReturnA0 (was 00254448_IncWordReturnA0.cpp) =====
// 0x254448 IncWordReturnA0(a0, p): *p += 1; returns a0.
#include "ps2x_decomp.h"
namespace fn_00254448 {
PS2X_DECOMP(0x254448, IncWordReturnA0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 1);
    const uint32_t n = g.ld32(p) + 1u;
    setReg(ctx, 3, n);
    setReg64(ctx, 2, reg64(ctx, 4));
    g.st32(p, n);
    retVoid(ctx);
}
} // namespace fn_00254448

// ===== 0x254470 MarkFrameDirty (was 00254470_MarkFrameDirty.cpp) =====
// 0x254470 MarkFrameDirty(object): when object's flags +0x4C have bit 1, UpdateKeyframe254B80 0x254B80(object; the
// rest as they are) first; then bit 0 of the byte +3 is set. Returns object (all of a0).
// 0x20-byte frame: ra +0, s0 +0x10. Reached only through a pointer; its funcs2 entry 0x254460 starts with four dead
// instructions of the functions before.
#include "ps2x_decomp.h"
namespace fn_00254470 {
PS2X_DECOMP(0x254470, MarkFrameDirty, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(object);
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x10u, s0[0]);
    g.st64(sp + 0x18u, s0[1]);
    g.st64(sp, reg64(ctx, 31));
    if ((g.ld32(o + 0x4Cu) & 2u) != 0)
    {
        setReg64(ctx, 16, object);
        call(rdram, ctx, runtime, 0x254B80u);
    }
    const uint32_t bits = g.ld8(o + 3u) | 1u;
    setReg(ctx, 3, bits);
    g.st8(o + 3u, static_cast<uint8_t>(bits));
    setReg64(ctx, 2, object);
    setReg64(ctx, 31, g.ld64(sp));
    s0[0] = g.ld64(sp + 0x10u);
    s0[1] = g.ld64(sp + 0x18u);
    std::memcpy(&ctx->r[16], s0, sizeof s0);
    retVoid(ctx);
}
} // namespace fn_00254470

// ===== 0x2544B8 DestroyWithOwner249038 (was 002544b8_DestroyWithOwner249038.cpp) =====
// 0x2544B8 DestroyWithOwner249038(obj): with obj at gp - 0x7A40 for the call, 0x249038(obj's +0x6C, or when that is
// NULL the default at +0x3C of the engine block 0x730FC8 + (the offset at 0x6B4190), obj, 1); clears gp - 0x7A40 and
// returns obj when that worked, else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002544b8 {
PS2X_DECOMP(0x2544B8, DestroyWithOwner249038, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    uint32_t owner = g.ld32(obj + 0x6Cu);
    if (owner == 0)
    {
        const uint32_t block = g.ld32(0x6B4190u) + rw_engine::kGlobals;
        owner = g.ld32(block + 0x3Cu);
        setReg(ctx, 3, block);
        setReg(ctx, 2, rw_engine::kGlobals);
    }
    g.st32(reg(ctx, 28) - 0x7A40u, obj);
    call(rdram, ctx, runtime, 0x249038u, {owner, obj, 1});
    g.st32(reg(ctx, 28) - 0x7A40u, 0);
    return ret(ctx, reg64(ctx, 2) != 0 ? obj : 0u);
}
} // namespace fn_002544b8

// ===== 0x254520 AddWorldChild254520 (was 00254520_AddWorldChild254520.cpp) =====
// 0x254520 AddWorldChild254520(parent, info): child = 0x255558(parent, info). With no child: clears info +8 and
// returns 0. If the parent has nothing at +4: destroys the child (0x2554D0), reports error {2, 0x24A120(5)} with
// 0x24A068 and returns 0. Otherwise calls 0x255FC0(child) and 0x255888(info +4, child) and returns parent.
#include "ps2x_decomp.h"
namespace fn_00254520 {
PS2X_DECOMP(0x254520, AddWorldChild254520, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50);
    const uint64_t parent = reg64(ctx, 4);
    const uint32_t info = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x255558u);
    const uint64_t childv = reg64(ctx, 2);
    const uint32_t child = static_cast<uint32_t>(childv);
    if (childv == 0)
    {
        g.st32(info + 8, 0);
        return ret(ctx, 0);
    }
    const uint32_t world = g.ld32(static_cast<uint32_t>(parent) + 4);
    if (world == 0)
    {
        call(rdram, ctx, runtime, 0x2554D0u, {child});
        const uint32_t error = stackFrame.at(0);
        setReg(ctx, 3, 2);
        g.st32(error, 2);
        g.st32(error + 4, call(rdram, ctx, runtime, 0x24A120u, {5}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x255FC0u, {child, g.ld32(world + 0xA0)});
    call(rdram, ctx, runtime, 0x255888u, {g.ld32(info + 4), child});
    setReg64(ctx, 2, parent);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00254520

// ===== 0x2545C0 DestroyArrayItems (was 002545c0_DestroyArrayItems.cpp) =====
// 0x2545C0 DestroyArrayItems(array): array = {items, count}. Destroys each item with 0x256C20 (count re-read every
// pass), then frees the items block with the engine's free hook (0x7310D4) and clears the pointer. Returns array.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002545c0 {
PS2X_DECOMP(0x2545C0, DestroyArrayItems, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t array = reg64(ctx, 4);
    const uint32_t a = static_cast<uint32_t>(array);
    if (static_cast<int32_t>(g.ld32(a + 4)) > 0)
    {
        int32_t i = 0;
        do
        {
            const uint32_t at = (static_cast<uint32_t>(i) << 2) + g.ld32(a);
            ++i;
            setReg(ctx, 2, at);
            call(rdram, ctx, runtime, 0x256C20u, {g.ld32(at)});
        } while (i < static_cast<int32_t>(g.ld32(a + 4)));
    }
    const uint32_t items = g.ld32(a);
    setReg(ctx, 3, 0x730000);
    if (items != 0)
    {
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {items});
        g.st32(a, 0);
    }
    setReg64(ctx, 2, array);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002545c0

// ===== 0x254650 StreamReadObjectList (was 00254650_StreamReadObjectList.cpp) =====
// 0x254650 StreamReadObjectList(stream, list): reads a list chunk. 0x249C28(stream, 1, &size, &version) finds the
// struct chunk (none: 0); the version must be 0x35000..0x37002 (else error 0x80000004 is reported: 0); the count is
// read with 0x24D518(stream, &count, 4) (not 4 bytes: 0). list = {array +0, used +4 = 0}: the array of count words
// comes from the engine's malloc (0x730FC8+0x108)(count*4, 0x3000F) (fails: error {2, 0x24A120(0x80000013, count*4)}
// reported, 0). Then each of the count objects: its chunk 0x249C28(stream, 0xF, 0, &version) with a good version,
// read by 0x256D38(stream) into the array, used++; any failure destroys the list (0x2545C0(list)): 0. Returns list.
// 0x80-byte frame: the error record at +0, size +0x10, version +0x14, count +0x18, ra +0x20, s4..s0 +0x30..+0x70.
#include "ps2x_decomp.h"
namespace fn_00254650 {
PS2X_DECOMP(0x254650, StreamReadObjectList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint64_t stream64 = reg64(ctx, 4), list64 = reg64(ctx, 5);
    const uint32_t list = static_cast<uint32_t>(list64);
    Frame f(ctx, 0x80);
    const uint32_t sp = f.at(0);
    uint64_t s[10];
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 5; ++i)
    {
        g.st64(f.at(0x70u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x78u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x20u), ra);
    const auto finish = [&](uint64_t v0) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, v0);
        retVoid(ctx);
    };
    const auto goodVersion = [&]() { return g.ld32(sp + 0x14u) - 0x35000u < 0x2003u; };
    setReg64(ctx, 17, list64);
    setReg64(ctx, 19, stream64);
    setReg(ctx, 20, sp + 0x14u);
    setReg64(ctx, 4, stream64);
    setReg(ctx, 5, 1u);
    setReg(ctx, 6, sp + 0x10u);
    setReg(ctx, 7, sp + 0x14u);
    call(rdram, ctx, runtime, 0x249C28u);
    setReg64(ctx, 4, stream64);
    const bool found = reg64(ctx, 2) != 0;
    setReg64(ctx, 3, sx(g.ld32(sp + 0x14u)));
    if (!found)
    {
        finish(0);
        return;
    }
    setReg64(ctx, 4, stream64);
    if (!goodVersion())
    {
        setReg(ctx, 3, 0);
        setReg(ctx, 2, 2);
        g.st32(sp, 2u);
        call(rdram, ctx, runtime, 0x24A120u, {0x80000004u});
        g.st32(sp + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {sp});
        finish(0);
        return;
    }
    setReg64(ctx, 4, stream64);
    setReg(ctx, 5, sp + 0x18u);
    setReg(ctx, 6, 4u);
    call(rdram, ctx, runtime, 0x24D518u);
    const bool readAll = reg64(ctx, 2) == 4u;
    setReg(ctx, 3, 4u);
    if (!readAll)
    {
        finish(0);
        return;
    }
    const int32_t count = static_cast<int32_t>(g.ld32(sp + 0x18u));
    g.st32(list + 4u, 0);
    if (count > 0)
    {
        setReg(ctx, 3, 0x730000u);
        call(rdram, ctx, runtime, g.ld32(0x7310D0u), {static_cast<uint32_t>(count) << 2, 0x3000Fu});
        const uint32_t array = reg(ctx, 2);
        g.st32(list, array);
        if (array == 0)
        {
            setReg(ctx, 2, 2);
            g.st32(sp, 2u);
            call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, g.ld32(sp + 0x18u) << 2});
            g.st32(sp + 4u, reg(ctx, 2));
            call(rdram, ctx, runtime, 0x24A068u, {sp});
            finish(0);
            return;
        }
    }
    else
        g.st32(list, 0);
    setReg(ctx, 16, 0);
    if (static_cast<int32_t>(g.ld32(sp + 0x18u)) > 0)
    {
        setReg(ctx, 18, 0xFFFCB000u);
        uint32_t i = 0;
        do
        {
            setReg(ctx, 16, i);
            setReg64(ctx, 4, stream64);
            setReg(ctx, 5, 0xFu);
            setReg(ctx, 6, 0);
            setReg(ctx, 7, sp + 0x14u);
            call(rdram, ctx, runtime, 0x249C28u);
            bool ok = reg64(ctx, 2) != 0 && goodVersion();
            if (ok)
            {
                setReg64(ctx, 4, stream64);
                call(rdram, ctx, runtime, 0x256D38u);
                const uint32_t object = reg(ctx, 2);
                const uint32_t array = g.ld32(list);
                g.st32(array + (i << 2), object);
                ok = reg64(ctx, 2) != 0;
                if (ok)
                {
                    g.st32(list + 4u, g.ld32(list + 4u) + 1u);
                    setReg(ctx, 3, array);
                    setReg64(ctx, 4, stream64);
                }
            }
            if (!ok)
            {
                setReg64(ctx, 4, list64);
                call(rdram, ctx, runtime, 0x2545C0u);
                finish(0);
                return;
            }
            ++i;
        } while (static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(sp + 0x18u)));
    }
    finish(list64);
}
} // namespace fn_00254650

// ===== 0x254800 ClearPlugin7A48 (was 00254800_ClearPlugin7A48.cpp) =====
// 0x254800 ClearPlugin7A48(obj): the three words at obj + (gp-0x7A48) = 0; returns obj.
#include "ps2x_decomp.h"
namespace fn_00254800 {
PS2X_DECOMP(0x254800, ClearPlugin7A48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t off = g.ld32(reg(ctx, 28) - 0x7A48u);
    setReg(ctx, 3, off);
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t p = arg(ctx, 0) + off;
    setReg(ctx, 4, p);
    g.st32(p, 0);
    g.st32(p + 8u, 0);
    g.st32(p + 4u, 0);
    retVoid(ctx);
}
} // namespace fn_00254800

// ===== 0x254820 ReturnA0_254820 (was 00254820_ReturnA0_254820.cpp) =====
// 0x254820 ReturnA0_254820(a0): returns a0.
#include "ps2x_decomp.h"
namespace fn_00254820 {
PS2X_DECOMP(0x254820, ReturnA0_254820, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_00254820

// ===== 0x254828 ClearPlugin7A44 (was 00254828_ClearPlugin7A44.cpp) =====
// 0x254828 ClearPlugin7A44(obj): the three words at obj + (gp-0x7A44) = 0; returns obj.
#include "ps2x_decomp.h"
namespace fn_00254828 {
PS2X_DECOMP(0x254828, ClearPlugin7A44, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t off = g.ld32(reg(ctx, 28) - 0x7A44u);
    setReg(ctx, 3, off);
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t p = arg(ctx, 0) + off;
    setReg(ctx, 4, p);
    g.st32(p, 0);
    g.st32(p + 8u, 0);
    g.st32(p + 4u, 0);
    retVoid(ctx);
}
} // namespace fn_00254828

// ===== 0x254848 ReturnA0_254848 (was 00254848_ReturnA0_254848.cpp) =====
// 0x254848 ReturnA0_254848(a0): returns a0 (the whole register). The instructions before it are dead.
#include "ps2x_decomp.h"
namespace fn_00254848 {
PS2X_DECOMP(0x254848, ReturnA0_254848, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_00254848

// ===== 0x254850 DestroyPluginAndObject254850 (was 00254850_DestroyPluginAndObject254850.cpp) =====
// 0x254850 DestroyPluginAndObject254850(obj): calls 0x255918(the word in obj's plugin data (obj plus the offset at gp-0x7A44), obj), then
// 0x2577D0(obj). Returns obj.
#include "ps2x_decomp.h"
namespace fn_00254850 {
PS2X_DECOMP(0x254850, DestroyPluginAndObject254850, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x7A44u);
    setReg(ctx, 2, o + offset);
    call(rdram, ctx, runtime, 0x255918u, {g.ld32(o + offset), o});
    call(rdram, ctx, runtime, 0x2577D0u, {o});
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00254850

// ===== 0x254890 DestroyPluginAndObject254890 (was 00254890_DestroyPluginAndObject254890.cpp) =====
// 0x254890 DestroyPluginAndObject254890(obj): calls 0x255988(the word in obj's plugin data (obj plus the offset at gp-0x7A48), obj), then
// 0x225210(obj). Returns obj.
#include "ps2x_decomp.h"
namespace fn_00254890 {
PS2X_DECOMP(0x254890, DestroyPluginAndObject254890, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x7A48u);
    setReg(ctx, 2, o + offset);
    call(rdram, ctx, runtime, 0x255988u, {g.ld32(o + offset), o});
    call(rdram, ctx, runtime, 0x225210u, {o});
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00254890
