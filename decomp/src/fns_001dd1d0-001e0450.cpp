// Hand-written game functions 0x1DD1D0 to 0x1E0450 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1DD1D0 BeginDraw33E664Blend2
//   0x1DD268 BeginDraw33E664State2
//   0x1DD328 BeginDraw33E664State20
//   0x1DD3D0 BeginDraw33E664Alpha
//   0x1DD4A8 FreeNodeTree_1DD4A8
//   0x1DD530 InitSlot33E664
//   0x1DD5D8 Call1DB240OnSlot14
//   0x1DD620 ReadSlot33E664Counts
//   0x1DD708 ReadSlot33E664Pair
//   0x1DD788 Return8_1DD788
//   0x1DD7A0 RegisterPluginA0D
//   0x1DD808 SetSlot33E680Clamped
//   0x1DD888 SetSlotWord33E680FF
//   0x1DD8A8 ReturnSelf_1DD8A8
//   0x1DD8B0 CopySlotWord33E680
//   0x1DD8D0 Call1DC9E8WithWordAt
//   0x1DD908 IncWord4ReturnA0
//   0x1DD920 ReleaseRef4Free
//   0x1DD988 GetWord0_1DD988
//   0x1DD990 Call276310OfC_Plus10
//   0x1DD9B0 ReadMaterialRef1C00
//   0x1DDA70 WriteChunkA05
//   0x1DDB00 RegisterPluginA04
//   0x1DDB60 GetSlotAt33E688
//   0x1DDB80 GetItemFieldC_730FC8
//   0x1DDBE8 GetItemFieldC_List4
//   0x1DDC30 InitBufferPlugin_1DDC30
//   0x1DDCA0 Call2EE858With33E690
//   0x1DDCD8 GrowAtomicBounds_1DDCD8
//   0x1DE278 InitAllModules
//   0x1DE2F8 Attach24A160Twice
//   0x1DE368 Attach24A160With1DE650
//   0x1DE3E0 ForEachSetTime_1DE3E0
//   0x1DE450 ForEach_1DE450
//   0x1DE4D8 GrowBoundsIfNotBase_1DE4D8
//   0x1DE530 Call255168With1DE4D8
//   0x1DE578 Call255168_1DE700
//   0x1DE5A0 Call255168With1DE6E0
//   0x1DE5C8 AddToArrayOnce_1DE5C8
//   0x1DE650 Call256598With1DE5C8
//   0x1DE690 Call255168With1DE650
//   0x1DE6E0 ClearFlag4_1DE6E0
//   0x1DE700 SetFlag4Byte2
//   0x1DE720 UpdateBillboardFrame_1DE720
//   0x1DEDE0 AimFrame_1DEDE0
//   0x1DF690 RegisterPluginA0B
//   0x1DF728 QuerySlot33E6C8
//   0x1DF778 InitPluginData_1DF778
//   0x1DF7D8 ReturnSelf_1DF7D8
//   0x1DF7E0 CopySlot33E6C8
//   0x1DF838 ReadSlot33E6C8
//   0x1DF8F8 ReadSlot33E6C8Quad
//   0x1DF9A8 Return10_1DF9A8
//   0x1DF9B0 MarkSlot33E6C8Tree
//   0x1DFA18 GetAtBase33E6D0
//   0x1DFA30 Call256620Then256670
//   0x1DFA78 RegisterPluginA03
//   0x1DFB10 ClearSlotWord33E6D0
//   0x1DFB30 ReturnSelf_1DFB30
//   0x1DFB38 CopySlotWord33E6D0
//   0x1DFB58 ReadWordToSlot33E6D0
//   0x1DFBB8 WriteSlot33E6D0Flag
//   0x1DFC80 Return4_1DFC80
//   0x1DFC88 ReadNodeList_1DFC88
//   0x1DFDF0 WriteNodeList_1DFDF0
//   0x1DFF58 Count4Times24
//   0x1DFF68 RegisterPluginA02Desc
//   0x1E0000 ColorFloatsToRGBA
//   0x1E0090 LerpKeysAt
//   0x1E0178 LerpColor
//   0x1E0208 AddVec4At8
//   0x1E0250 DivVec4At8
//   0x1E02A8 GetMatrices_1E02A8
//   0x1E0438 GetAtBase33E6D4
//   0x1E0450 GetAtBase33E6D4Plus4

// ===== 0x1DD1D0 BeginDraw33E664Blend2 (was 001dd1d0_BeginDraw33E664Blend2.cpp) =====
// 0x1DD1D0 BeginDraw33E664Blend2(obj): sets render states (10, 5) and (11, 2) through the function in the word at
// 0x730FE8 (RwEngineInstance); then if obj is set, calls the hook in the word at 0x33E670 with obj and sets the word at
// +0x1C of its slot (obj + word at 0x33E664) to 1, returning 1.
#include "ps2x_decomp.h"
namespace fn_001dd1d0 {
PS2X_DECOMP(0x1DD1D0, BeginDraw33E664Blend2, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    uint32_t fn = g.ld32(0x730FE8u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0xAu, 5u});
    fn = g.ld32(0x730FE8u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0xBu, 2u});
    if (obj64 == 0)
    {
        setReg(ctx, 2, 0x340000u);
        retVoid(ctx);
        return;
    }
    const uint32_t slot = obj + g.ld32(0x33E664u);
    setReg(ctx, 2, g.ld32(slot + 0x18u));
    setReg(ctx, 3, 0x340000u);
    const uint32_t hook = g.ld32(0x33E670u);
    setReg(ctx, 2, hook);
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, hook);
    g.st32(slot + 0x1Cu, 1);
    ret(ctx, 1);
}
} // namespace fn_001dd1d0

// ===== 0x1DD268 BeginDraw33E664State2 (was 001dd268_BeginDraw33E664State2.cpp) =====
// 0x1DD268 BeginDraw33E664State2(obj): sets render states (10, 5) and (11, 2) through the function in the word at
// 0x730FE8 (RwEngineInstance); saves setting 2 (0x2314C0(2, &old), old on the stack: 0x40-byte frame, return address
// at +0x10, s1 at +0x20, s0 at +0x30) and sets it to the word at 0x33E678 (0x2312A8); if obj is set, calls the hook in
// the word at 0x33E670 with obj and sets the word at +0x1C of its slot (obj + word at 0x33E664) to 1; then puts
// setting 2 back (0x2312A8(2, old)).
#include "ps2x_decomp.h"
namespace fn_001dd268 {
PS2X_DECOMP(0x1DD268, BeginDraw33E664State2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x40);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    uint32_t fn = g.ld32(0x730FE8u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0xAu, 5u});
    fn = g.ld32(0x730FE8u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0xBu, 2u});
    call(rdram, ctx, runtime, 0x2314C0u, {2u, f.at(0)});
    setReg(ctx, 3, 0x340000u);
    call(rdram, ctx, runtime, 0x2312A8u, {2u, g.ld32(0x33E678u)});
    setReg(ctx, 2, 0x340000u);
    if (obj64 != 0)
    {
        const uint32_t slot = obj + g.ld32(0x33E664u);
        setReg(ctx, 3, 0x340000u);
        const uint32_t hook = g.ld32(0x33E670u);
        setReg(ctx, 2, hook);
        setReg64(ctx, 4, obj64);
        call(rdram, ctx, runtime, hook);
        g.st32(slot + 0x1Cu, 1);
        setReg(ctx, 2, 1);
    }
    call(rdram, ctx, runtime, 0x2312A8u, {2u, g.ld32(f.at(0))});
    retVoid(ctx);
}
} // namespace fn_001dd268

// ===== 0x1DD328 BeginDraw33E664State20 (was 001dd328_BeginDraw33E664State20.cpp) =====
// 0x1DD328 BeginDraw33E664State20(obj): sets render states (20, word at 0x33E640), (10, 2) and (11, 1) through the
// function in the word at 0x730FE8 (RwEngineInstance); then if obj is set, calls the hook in the word at 0x33E670
// with obj and sets the word at +0x1C of its slot (obj + word at 0x33E664) to 1, returning 1.
#include "ps2x_decomp.h"
namespace fn_001dd328 {
PS2X_DECOMP(0x1DD328, BeginDraw33E664State20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    const uint32_t states[3][2] = {{0x14u, g.ld32(0x33E640u)}, {0xAu, 2u}, {0xBu, 1u}};
    for (const auto &s : states)
    {
        const uint32_t fn = g.ld32(0x730FE8u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {s[0], s[1]});
    }
    if (obj64 == 0)
    {
        setReg(ctx, 2, 0x340000u);
        retVoid(ctx);
        return;
    }
    const uint32_t slot = obj + g.ld32(0x33E664u);
    setReg(ctx, 3, 0x340000u);
    const uint32_t hook = g.ld32(0x33E670u);
    setReg(ctx, 2, hook);
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, hook);
    g.st32(slot + 0x1Cu, 1);
    ret(ctx, 1);
}
} // namespace fn_001dd328

// ===== 0x1DD3D0 BeginDraw33E664Alpha (was 001dd3d0_BeginDraw33E664Alpha.cpp) =====
// 0x1DD3D0 BeginDraw33E664Alpha(obj): saves settings 2 and 3 (0x2314C0(n, &old), both on the stack: 0x50-byte frame,
// return address at +0x10, s2..s0 at +0x20..+0x40), sets 2 to (obj's slot word << 23 & 0xFF000000) | 0x68 and 3 to
// 0x80B (0x2312A8); when obj is set calls the hook in the word at 0x33E670 with obj and sets +0x1C of its slot (obj +
// word at 0x33E664) to 1; then puts both settings back.
#include "ps2x_decomp.h"
namespace fn_001dd3d0 {
PS2X_DECOMP(0x1DD3D0, BeginDraw33E664Alpha, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x50);
    uint64_t s[6];
    std::memcpy(s, &ctx->r[16], 48);
    g.st64(f.at(0x40), s[0]);
    g.st64(f.at(0x48), s[1]);
    g.st64(f.at(0x30), s[2]);
    g.st64(f.at(0x38), s[3]);
    g.st64(f.at(0x20), s[4]);
    g.st64(f.at(0x28), s[5]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg(ctx, 18, 0x340000u);
    setReg64(ctx, 17, obj64);
    const uint32_t alpha = (g.ld32(obj + g.ld32(0x33E664u)) << 23 & 0xFF000000u) | 0x68u;
    setReg(ctx, 16, alpha);
    setReg(ctx, 3, 0xFF000000u);
    call(rdram, ctx, runtime, 0x2314C0u, {2u, f.at(0)});
    call(rdram, ctx, runtime, 0x2314C0u, {3u, f.at(4)});
    call(rdram, ctx, runtime, 0x2312A8u, {2u, alpha});
    call(rdram, ctx, runtime, 0x2312A8u, {3u, 0x80Bu});
    setReg(ctx, 2, g.ld32(0x33E664u));
    if (obj64 != 0)
    {
        const uint32_t slot = obj + g.ld32(0x33E664u);
        setReg(ctx, 16, slot);
        setReg(ctx, 3, 0x340000u);
        const uint32_t hook = g.ld32(0x33E670u);
        setReg(ctx, 2, hook);
        setReg64(ctx, 4, obj64);
        call(rdram, ctx, runtime, hook);
        g.st32(slot + 0x1Cu, 1);
        setReg(ctx, 2, 1);
    }
    call(rdram, ctx, runtime, 0x2312A8u, {2u, g.ld32(f.at(0))});
    call(rdram, ctx, runtime, 0x2312A8u, {3u, g.ld32(f.at(4))});
    std::memcpy(&ctx->r[16], s, 48);
    retVoid(ctx);
}
} // namespace fn_001dd3d0

// ===== 0x1DD4A8 FreeNodeTree_1DD4A8 (was 001dd4a8_FreeNodeTree_1DD4A8.cpp) =====
// 0x1DD4A8 FreeNodeTree(node): puts a node, its siblings and (recursively) their children back on the free list.
// The links sit at node + [0x33E664] (+0x20 first child, +0x24 next sibling); each freed node's +0x20 link takes the
// old free head [0x33E668] and becomes the head. Children are freed before their parent. Returns [0x33E664] (the
// delay slot's load), or leaves v0 as it was for no node.
#include "ps2x_decomp.h"
namespace fn_001dd4a8 {
PS2X_DECOMP(0x1DD4A8, FreeNodeTree, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t node = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const int saves[5][2] = {{16, 0x40}, {17, 0x30}, {18, 0x20}, {19, 0x10}, {31, 0x0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto restore = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    };
    constexpr uint32_t kLinkOffset = 0x33E664u, kFreeHead = 0x33E668u;
    if (node == 0)
    {
        restore();
        return retVoid(ctx);
    }
    do
    {
        const uint32_t links = node + g.ld32(kLinkOffset);
        const uint32_t child = g.ld32(links + 0x20u), next = g.ld32(links + 0x24u);
        if (child != 0)
        {
            setReg(ctx, 4, child);
            call(rdram, ctx, runtime, 0x1DD4A8u, {}); // FreeNodeTree
        }
        g.st32(node + g.ld32(kLinkOffset) + 0x20u, g.ld32(kFreeHead));
        g.st32(kFreeHead, node);
        node = next;
    } while (node != 0);
    restore();
    return ret(ctx, g.ld32(kLinkOffset));
}
} // namespace fn_001dd4a8

// ===== 0x1DD530 InitSlot33E664 (was 001dd530_InitSlot33E664.cpp) =====
// 0x1DD530 InitSlot33E664(obj): the plugin constructor: if the offset at 0x33E664 is above 0, the slot at obj + it
// (offset read again for each store) gets +0 = 0xFF and +4, +8, +0xC, +0x10, +0x14, +0x1C, +0x2C, +0x18, +0x20 = 0.
// If the hook at 0x33E670 is not set yet it becomes obj+0x48's word. Returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001dd530 {
PS2X_DECOMP(0x1DD530, InitSlot33E664, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    if (static_cast<int32_t>(g.ld32(0x33E664u)) > 0)
    {
        g.st32(obj + g.ld32(0x33E664u), 0xFFu);
        for (const uint32_t off : {0x4u, 0x8u, 0xCu, 0x10u, 0x14u, 0x1Cu, 0x2Cu, 0x18u, 0x20u})
            g.st32(obj + g.ld32(0x33E664u) + off, 0);
    }
    if (g.ld32(0x33E670u) == 0)
        g.st32(0x33E670u, g.ld32(obj + 0x48u));
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
} // namespace fn_001dd530

// ===== 0x1DD5D8 Call1DB240OnSlot14 (was 001dd5d8_Call1DB240OnSlot14.cpp) =====
// 0x1DD5D8 Call1DB240OnSlot14(obj): if the word at obj + (offset at 0x33E664) + 0x14 is set, 0x1DB240(it). Returns
// obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001dd5d8 {
PS2X_DECOMP(0x1DD5D8, Call1DB240OnSlot14, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t item = g.ld32(static_cast<uint32_t>(obj) + g.ld32(0x33E664u) + 0x14u);
    setReg(ctx, 4, item);
    if (item != 0)
    {
        setReg64(ctx, 2, obj);
        call(rdram, ctx, runtime, 0x1DB240u);
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001dd5d8

// ===== 0x1DD620 ReadSlot33E664Counts (was 001dd620_ReadSlot33E664Counts.cpp) =====
// 0x1DD620 ReadSlot33E664Counts(stream, unused, obj): reads the two counts of obj's slot (obj + word at 0x33E664: +0xC
// and +0x10, 4 bytes each with 0x249EF8) and returns 0 if either read fails. Otherwise picks obj's draw function
// (+0x48) as 0x1DC028 does (no +0x10 count: 0x1DC350 when +0xC > 0 else 0x1DC240; +0x10 count > 0: 0x1DC470 when it is
// 0x10000 or more else 0x1DCC80; a negative one changes nothing) and returns stream. 0x40-byte frame: return address
// at +0, s2..s0 at +0x10..+0x30.
#include "ps2x_decomp.h"
namespace fn_001dd620 {
PS2X_DECOMP(0x1DD620, ReadSlot33E664Counts, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), obj64 = reg64(ctx, 6);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x40);
    uint64_t s[6];
    std::memcpy(s, &ctx->r[16], 48);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), s[4]);
    g.st64(f.at(0x18), s[5]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg(ctx, 17, 0x340000u);
    setReg64(ctx, 16, obj64);
    setReg64(ctx, 18, stream);
    bool ok = true;
    for (const uint32_t field : {0xCu, 0x10u})
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, obj + g.ld32(0x33E664u) + field);
        setReg(ctx, 6, 4);
        call(rdram, ctx, runtime, 0x249EF8u);
        if (reg64(ctx, 2) == 0)
        {
            ok = false;
            break;
        }
    }
    if (!ok)
    {
        setReg(ctx, 5, g.ld32(0x33E664u));
        std::memcpy(&ctx->r[16], s, 48);
        setReg(ctx, 2, 0);
        return retVoid(ctx);
    }
    const uint32_t slot = obj + g.ld32(0x33E664u);
    const int32_t second = static_cast<int32_t>(g.ld32(slot + 0x10u));
    setReg(ctx, 3, static_cast<uint32_t>(second));
    if (second == 0 || second > 0)
    {
        uint32_t fn;
        if (second == 0)
            fn = static_cast<int32_t>(g.ld32(slot + 0xCu)) <= 0 ? 0x1DC240u : 0x1DC350u;
        else
            fn = (static_cast<uint32_t>(second) & 0xFFFF0000u) != 0 ? 0x1DC470u : 0x1DCC80u;
        g.st32(obj + 0x48u, fn);
    }
    std::memcpy(&ctx->r[16], s, 48);
    setReg64(ctx, 2, stream);
    retVoid(ctx);
}
} // namespace fn_001dd620

// ===== 0x1DD708 ReadSlot33E664Pair (was 001dd708_ReadSlot33E664Pair.cpp) =====
// 0x1DD708 ReadSlot33E664Pair(stream, unused, obj): 0x1DC028(obj); then reads two 4-byte values with 0x249E08(stream,
// dst, 4) into obj + (word at 0x33E664) + 0xC and + 0x10 (the second only if the first worked). Returns stream (whole
// register) if both worked, else 0.
#include "ps2x_decomp.h"
namespace fn_001dd708 {
PS2X_DECOMP(0x1DD708, ReadSlot33E664Pair, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), obj64 = reg64(ctx, 6);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, 0x1DC028u);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, obj + g.ld32(0x33E664u) + 0xCu);
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249E08u);
    setReg(ctx, 5, g.ld32(0x33E664u));
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, obj + g.ld32(0x33E664u) + 0x10u);
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249E08u);
    if (reg64(ctx, 2) != 0)
        setReg64(ctx, 2, stream);
    else
        setReg(ctx, 2, 0);
    retVoid(ctx);
}
} // namespace fn_001dd708

// ===== 0x1DD788 Return8_1DD788 (was 001dd788_Return8_1DD788.cpp) =====
// 0x1DD788 Return8_1DD788(): returns 8 (a vtable stub).
#include "ps2x_decomp.h"
namespace fn_001dd788 {
PS2X_DECOMP(0x1DD788, Return8_1DD788, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, 0x8u);
}
} // namespace fn_001dd788

// ===== 0x1DD7A0 RegisterPluginA0D (was 001dd7a0_RegisterPluginA0D.cpp) =====
// 0x1DD7A0 RegisterPluginA0D(): id = 0x255F90(0xA0D) (looks the plugin up), stored at 0x33E680; if it is < 0,
// id = 0x255EC0(4, 0xA0D, 0x1DD888, 0x1DD8A8, 0x1DD8B0) (registers it with its constructor, destructor and copy
// functions), stored too, and returns id >= 0; else returns 1.
#include "ps2x_decomp.h"
namespace fn_001dd7a0 {
PS2X_DECOMP(0x1DD7A0, RegisterPluginA0D, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t id = call(rdram, ctx, runtime, 0x255F90u, {0xA0Du});
    g.st32(0x33E680u, id);
    if (static_cast<int32_t>(id) >= 0)
    {
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x255EC0u, {4u, 0xA0Du, 0x1DD888u, 0x1DD8A8u, 0x1DD8B0u});
    const int64_t r = static_cast<int64_t>(reg64(ctx, 2));
    const uint32_t neg = r < 0 ? 1u : 0u;
    setReg(ctx, 3, neg);
    g.st32(0x33E680u, static_cast<uint32_t>(r));
    ret(ctx, neg ^ 1u);
}
} // namespace fn_001dd7a0

// ===== 0x1DD808 SetSlot33E680Clamped (was 001dd808_SetSlot33E680Clamped.cpp) =====
// 0x1DD808 SetSlot33E680Clamped(obj, value): if obj is set and the word at obj + (word at 0x33E680) is not value
// (whole register compare): 0x255168(obj, 0x1DD8D0 (a callback), &value) with value on the stack (0x40-byte frame:
// return address at +0x10, s1 at +0x20, s0 at +0x30); the callback may change it; then that word = value clamped to
// 0..255.
#include "ps2x_decomp.h"
namespace fn_001dd808 {
PS2X_DECOMP(0x1DD808, SetSlot33E680Clamped, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), value = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x40);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.st32(f.at(0), static_cast<uint32_t>(value));
    if (obj64 == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t cur = obj + g.ld32(0x33E680u);
    setReg(ctx, 2, cur);
    setReg(ctx, 5, 0x1E0000u);
    if (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(cur)))) == value)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 5, 0x1DD8D0u);
    setReg(ctx, 6, f.at(0));
    call(rdram, ctx, runtime, 0x255168u);
    const int32_t v = static_cast<int32_t>(g.ld32(f.at(0)));
    int32_t clamped = v < 0x100 ? v : 0xFF;
    if (clamped < 0)
        clamped = 0;
    g.st32(obj + g.ld32(0x33E680u), static_cast<uint32_t>(clamped));
    ret(ctx, v < 0x100 ? 1u : 0u);
}
} // namespace fn_001dd808

// ===== 0x1DD888 SetSlotWord33E680FF (was 001dd888_SetSlotWord33E680FF.cpp) =====
// 0x1DD888 SetSlotWord33E680FF(obj): if the offset at 0x33E680 is > 0, the word at obj + offset = 0xFF. Returns obj
// (whole register).
#include "ps2x_decomp.h"
namespace fn_001dd888 {
PS2X_DECOMP(0x1DD888, SetSlotWord33E680FF, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int32_t offset = static_cast<int32_t>(g.ld32(0x33E680u));
    if (offset > 0)
        g.st32(obj + static_cast<uint32_t>(offset), 0xFFu);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_001dd888

// ===== 0x1DD8A8 ReturnSelf_1DD8A8 (was 001dd8a8_ReturnSelf_1DD8A8.cpp) =====
// 0x1DD8A8 ReturnSelf_1DD8A8(obj): returns obj (a vtable stub).
#include "ps2x_decomp.h"
namespace fn_001dd8a8 {
PS2X_DECOMP(0x1DD8A8, ReturnSelf_1DD8A8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, arg(ctx, 0));
}
} // namespace fn_001dd8a8

// ===== 0x1DD8B0 CopySlotWord33E680 (was 001dd8b0_CopySlotWord33E680.cpp) =====
// 0x1DD8B0 CopySlotWord33E680(dst, src): with offset = the word at 0x33E680, the word at dst + offset = the word at
// src + offset. Returns dst (whole register).
#include "ps2x_decomp.h"
namespace fn_001dd8b0 {
PS2X_DECOMP(0x1DD8B0, CopySlotWord33E680, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(0x33E680u);
    g.st32(arg(ctx, 0) + offset, g.ld32(arg(ctx, 1) + offset));
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_001dd8b0

// ===== 0x1DD8D0 Call1DC9E8WithWordAt (was 001dd8d0_Call1DC9E8WithWordAt.cpp) =====
// 0x1DD8D0 Call1DC9E8WithWordAt(obj, pv): when pv is non-null (whole register), 0x1DC9E8(obj, word at pv). Returns
// obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001dd8d0 {
PS2X_DECOMP(0x1DD8D0, Call1DC9E8WithWordAt, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), pv = reg64(ctx, 5);
    if (pv != 0)
    {
        setReg(ctx, 5, g.ld32(static_cast<uint32_t>(pv)));
        call(rdram, ctx, runtime, 0x1DC9E8u);
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001dd8d0

// ===== 0x1DD908 IncWord4ReturnA0 (was 001dd908_IncWord4ReturnA0.cpp) =====
// 0x1DD908 IncWord4ReturnA0(obj): obj+4 += 1; returns obj.
#include "ps2x_decomp.h"
namespace fn_001dd908 {
PS2X_DECOMP(0x1DD908, IncWord4ReturnA0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld32(obj + 4u) + 1u;
    setReg(ctx, 3, n);
    setReg64(ctx, 2, reg64(ctx, 4));
    g.st32(obj + 4u, n);
    retVoid(ctx);
}
} // namespace fn_001dd908

// ===== 0x1DD920 ReleaseRef4Free (was 001dd920_ReleaseRef4Free.cpp) =====
// 0x1DD920 ReleaseRef4Free(obj): if the count at obj+4 is >= 2 it is decremented; else 0x276200(word at obj+0xC) if
// that is set, then obj is freed through the function at 0x7310D4. Returns 1.
#include "ps2x_decomp.h"
namespace fn_001dd920 {
PS2X_DECOMP(0x1DD920, ReleaseRef4Free, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    const int32_t count = static_cast<int32_t>(g.ld32(o + 4u));
    if (count >= 2)
    {
        g.st32(o + 4u, static_cast<uint32_t>(count - 1));
        ret(ctx, 1);
        return;
    }
    const uint32_t data = g.ld32(o + 0xCu);
    setReg(ctx, 4, data);
    setReg(ctx, 3, 0x730000u);
    if (data != 0)
        call(rdram, ctx, runtime, 0x276200u);
    const uint32_t fn = g.ld32(0x7310D4u);
    setReg(ctx, 3, 0x730000u);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, fn);
    ret(ctx, 1);
}
} // namespace fn_001dd920

// ===== 0x1DD988 GetWord0_1DD988 (was 001dd988_GetWord0_1DD988.cpp) =====
// 0x1DD988 GetWord0_1DD988(obj): returns obj's first word.
#include "ps2x_decomp.h"
namespace fn_001dd988 {
PS2X_DECOMP(0x1DD988, GetWord0_1DD988, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0)));
}
} // namespace fn_001dd988

// ===== 0x1DD990 Call276310OfC_Plus10 (was 001dd990_Call276310OfC_Plus10.cpp) =====
// 0x1DD990 Call276310OfC_Plus10(obj): 0x276310(word at obj+0xC) + 0x10.
#include "ps2x_decomp.h"
namespace fn_001dd990 {
PS2X_DECOMP(0x1DD990, Call276310OfC_Plus10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = call(rdram, ctx, runtime, 0x276310u, {g.ld32(arg(ctx, 0) + 0xCu)});
    ret(ctx, r + 0x10u);
}
} // namespace fn_001dd990

// ===== 0x1DD9B0 ReadMaterialRef1C00 (was 001dd9b0_ReadMaterialRef1C00.cpp) =====
// 0x1DD9B0 ReadMaterialRef1C00(stream): m = 16 bytes from the RwEngineInstance allocator (function in the word at
// 0x7310D0, alloc(0x10, 0)); 0 if that fails. m = {0x6A1C00 (its table), 1, value, 0}: the value read with
// 0x249EF8(stream, m+8, 4); if the chunk 0x1B is found (0x249C28(stream, 0x1B, 0, 0)), m+0xC = 0x2751E0(stream).
// Returns m when m+0xC ends up set; otherwise m is freed (function in the word at 0x7310D4) and 0 returned.
#include "ps2x_decomp.h"
namespace fn_001dd9b0 {
PS2X_DECOMP(0x1DD9B0, ReadMaterialRef1C00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t alloc = g.ld32(0x7310D0u);
    setReg(ctx, 2, alloc);
    call(rdram, ctx, runtime, alloc, {0x10u, 0u});
    const uint64_t m64 = reg64(ctx, 2);
    const uint32_t m = static_cast<uint32_t>(m64);
    if (m64 == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(m + 0xCu, 0);
    g.st32(m, 0x6A1C00u);
    g.st32(m + 4u, 1);
    setReg(ctx, 2, 0x6A1C00u);
    setReg(ctx, 3, 1);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, m + 8u);
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249EF8u);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, 0x1Bu);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0);
    call(rdram, ctx, runtime, 0x249C28u);
    if (reg64(ctx, 2) != 0)
    {
        setReg64(ctx, 4, stream);
        call(rdram, ctx, runtime, 0x2751E0u);
        g.st32(m + 0xCu, reg(ctx, 2));
    }
    if (g.ld32(m + 0xCu) != 0)
    {
        setReg64(ctx, 2, m64);
        retVoid(ctx);
        return;
    }
    const uint32_t release = g.ld32(0x7310D4u);
    setReg(ctx, 2, release);
    setReg64(ctx, 4, m64);
    call(rdram, ctx, runtime, release);
    ret(ctx, 0);
}
} // namespace fn_001dd9b0

// ===== 0x1DDA70 WriteChunkA05 (was 001dda70_WriteChunkA05.cpp) =====
// 0x1DDA70 WriteChunkA05(obj, stream): writes obj as chunk 0xA05: header 0x249BD0(stream, 0xA05, 0x276310(obj+0xC
// word) + 0x10, 0x37002 (version), 0x65), then the word at obj+8 (0x249E08(stream, &word, 4), the word on the stack:
// 0x40-byte frame, return address at +0x10, s1 at +0x20, s0 at +0x30), then 0x276238(obj+0xC word, stream). Returns
// obj (whole register) if all worked, else 0.
#include "ps2x_decomp.h"
namespace fn_001dda70 {
PS2X_DECOMP(0x1DDA70, WriteChunkA05, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), stream = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x40);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x276310u, {g.ld32(obj + 0xCu)});
    const uint32_t size = reg(ctx, 2) + 0x10u;
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, 0xA05u);
    setReg(ctx, 6, size);
    setReg(ctx, 7, 0x37002u);
    setReg(ctx, 8, 0x65u);
    call(rdram, ctx, runtime, 0x249BD0u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t word = g.ld32(obj + 8u);
    g.st32(f.at(0), word);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, f.at(0));
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249E08u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 4, g.ld32(obj + 0xCu));
    setReg64(ctx, 5, stream);
    call(rdram, ctx, runtime, 0x276238u);
    if (reg64(ctx, 2) != 0)
        setReg64(ctx, 2, obj64);
    else
        setReg(ctx, 2, 0);
    retVoid(ctx);
}
} // namespace fn_001dda70

// ===== 0x1DDB00 RegisterPluginA04 (was 001ddb00_RegisterPluginA04.cpp) =====
// 0x1DDB00 RegisterPluginA04(): id = 0x2257D8(0xA04) (looks the plugin up), stored at 0x33E688; if it is < 0,
// id = 0x225798(4, 0xA04, 0x1DDC30, 0x1DDCA0) (registers it with its constructor and destructor), stored too, and
// returns id >= 0; else returns 1.
#include "ps2x_decomp.h"
namespace fn_001ddb00 {
PS2X_DECOMP(0x1DDB00, RegisterPluginA04, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t id = call(rdram, ctx, runtime, 0x2257D8u, {0xA04u});
    g.st32(0x33E688u, id);
    if (static_cast<int32_t>(id) >= 0)
    {
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x225798u, {4u, 0xA04u, 0x1DDC30u, 0x1DDCA0u});
    const int64_t r = static_cast<int64_t>(reg64(ctx, 2));
    const uint32_t neg = r < 0 ? 1u : 0u;
    setReg(ctx, 3, neg);
    g.st32(0x33E688u, static_cast<uint32_t>(r));
    ret(ctx, neg ^ 1u);
}
} // namespace fn_001ddb00

// ===== 0x1DDB60 GetSlotAt33E688 (was 001ddb60_GetSlotAt33E688.cpp) =====
// 0x1DDB60 GetSlotAt33E688(): the word of the slot block at 0x730FC8 at the offset held at 0x33E688.
#include "ps2x_decomp.h"
namespace fn_001ddb60 {
PS2X_DECOMP(0x1DDB60, GetSlotAt33E688, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x730FC8u + g.ld32(0x33E688u)));
}
} // namespace fn_001ddb60

// ===== 0x1DDB80 GetItemFieldC_730FC8 (was 001ddb80_GetItemFieldC_730FC8.cpp) =====
// 0x1DDB80 GetItemFieldC_730FC8(i): o = word at 0x730FC8 + (word at 0x33E688); t = word at o+0x14; returns 0 if t
// is 0, i < 0 or i >= the count at (word at t+4)+4 (signed, i as the whole register); else word +0xC of item i of
// the array at (word at t+4)+0.
#include "ps2x_decomp.h"
namespace fn_001ddb80 {
PS2X_DECOMP(0x1DDB80, GetItemFieldC_730FC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int64_t i = static_cast<int64_t>(reg64(ctx, 4));
    const uint32_t o = g.ld32(g.ld32(0x33E688u) + 0x730FC8u);
    const uint32_t t = g.ld32(o + 0x14u);
    if (t == 0 || i < 0)
        return ret(ctx, 0);
    const uint32_t arr = g.ld32(t + 4u);
    if (!(i < static_cast<int64_t>(sext(g.ld32(arr + 4u)))))
        return ret(ctx, 0);
    const uint32_t item = g.ld32((static_cast<uint32_t>(i) << 2) + g.ld32(arr));
    ret(ctx, g.ld32(item + 0xCu));
}
} // namespace fn_001ddb80

// ===== 0x1DDBE8 GetItemFieldC_List4 (was 001ddbe8_GetItemFieldC_List4.cpp) =====
// 0x1DDBE8 GetItemFieldC_List4(obj, i): list = word at obj+4 ({+0 items, +4 count}); returns the word at +0xC of
// item i, or 0 when obj is 0 (whole register), i < 0 or i >= count.
// PS2RECOMP-QUIRK: i < 0 is tested on the low 32 bits of i, as PS2Recomp's bltz does; the real EE tests the whole
// 64-bit register (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
namespace fn_001ddbe8 {
PS2X_DECOMP(0x1DDBE8, GetItemFieldC_List4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int64_t i = static_cast<int64_t>(reg64(ctx, 5));
    if (reg64(ctx, 4) == 0 || static_cast<int32_t>(i) < 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t list = g.ld32(arg(ctx, 0) + 4u);
    const int32_t count = static_cast<int32_t>(g.ld32(list + 4u));
    if (!(i < static_cast<int64_t>(count)))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t item = g.ld32(g.ld32(list) + (static_cast<uint32_t>(i) << 2));
    ret(ctx, g.ld32(item + 0xCu));
}
} // namespace fn_001ddbe8

// ===== 0x1DDC30 InitBufferPlugin_1DDC30 (was 001ddc30_InitBufferPlugin_1DDC30.cpp) =====
// 0x1DDC30 InitBufferPlugin_1DDC30(obj): takes a buffer from the pool at 0x33E690 (AllocBuffer10), stores it in the
// slot at 0x730FC8 + [0x33E688], makes room for 100 entries in the pool's array (ArrayAddSpace24A378(pool+0x10,
// 100, pool+4, slot)) and clears word +4 of that array. Returns obj.
// (Its funcs2 start 0x1DDC28 is the previous function's last stack fixup.)
#include "ps2x_decomp.h"
namespace fn_001ddc30 {
PS2X_DECOMP(0x1DDC30, InitBufferPlugin_1DDC30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x0u)), &ctx->r[31], 8);
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t pool = 0x33E690u;
    setReg(ctx, 16, pool);
    setReg64(ctx, 17, obj);
    setReg(ctx, 4, pool);
    call(rdram, ctx, runtime, 0x2EE808u, {}); // AllocBuffer10(pool)
    const uint32_t buffer = static_cast<uint32_t>(reg64(ctx, 2));
    const uint32_t slot = g.ld32(0x33E688u) + 0x730FC8u;
    setReg(ctx, 7, slot);
    setReg(ctx, 3, 0x730FC8u);
    setReg(ctx, 4, g.ld32(pool + 0x10u));
    setReg(ctx, 5, 100u);
    setReg(ctx, 6, g.ld32(pool + 4u));
    g.st32(slot, buffer);
    call(rdram, ctx, runtime, 0x24A378u, {}); // ArrayAddSpace24A378(array, 100, count, slot)
    const uint32_t array = g.ld32(pool + 0x10u);
    setReg(ctx, 3, array);
    setReg64(ctx, 2, obj);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x0u)), 8);
    g.st32(array + 4u, 0u);
    retVoid(ctx);
}
} // namespace fn_001ddc30

// ===== 0x1DDCA0 Call2EE858With33E690 (was 001ddca0_Call2EE858With33E690.cpp) =====
// 0x1DDCA0 Call2EE858With33E690(obj): 0x2EE858(0x33E690); returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001ddca0 {
PS2X_DECOMP(0x1DDCA0, Call2EE858With33E690, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x2EE858u, {0x33E690u});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001ddca0

// ===== 0x1DDCD8 GrowAtomicBounds_1DDCD8 (was 001ddcd8_GrowAtomicBounds_1DDCD8.cpp) =====
// 0x1DDCD8 GrowAtomicBounds(atomic, box): grows a box {first, min *, max *} by an atomic's bounding spheres. Nothing
// without the atomic, its geometry (+0x18), its frame (+4) or the geometry's plug-in data (GetPluginCounter 0x21B3A8).
// With a skin (GetPluginSlot67E6E8 0x282E70) every bone sphere (count +0x2C, entries {bone, radius} at +0x30) is moved
// by the bone's matrix (GetField0C_282F10, 64 bytes a bone, position +0x30) and the frame's LTM (RwFrameGetLTM
// 0x226528, ModuleHook8 0x24EBA8); without, the one sphere (+0x1C centre, +0x28 radius). The sphere's corners
// (centre -/+ radius) set min and max when the box is still empty (first, which is then cleared), else widen them.
// Returns the atomic (0 without one).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001ddcd8 {
PS2X_DECOMP(0x1DDCD8, GrowAtomicBounds, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t atomic = arg(ctx, 0), box = arg(ctx, 1);
    const Frame frame(ctx, 0xD0);
    const uint32_t sp = frame.at(0);
    const int saves[7][2] = {{16, 0xB0}, {20, 0x70}, {17, 0xA0}, {18, 0x90}, {19, 0x80}, {21, 0x60}, {31, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0xC0u), ctx->f[20]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(frame.at(0xC0u));
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto args = [&](std::initializer_list<uint32_t> v) { // a0.. as the game sets them; the rest stay as they are
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        for (uint32_t k = 0; k < 12u; k += 4u)
            g.st32(to + k, g.ld32(from + k));
    };
    // the corner at c: sets min and max of an empty box, else widens them (f0 the last compared max / min value)
    const auto add = [&](uint32_t c) {
        if (g.ld32(box) != 0)
        {
            copy12(g.ld32(box + 4u), c);
            copy12(g.ld32(box + 8u), c);
            g.st32(box, 0u);
            return;
        }
        for (uint32_t k = 0; k < 12u; k += 4u)
        {
            const float v = g.ldf(c + k), m = g.ldf(g.ld32(box + 4u) + k);
            ctx->f[0] = m;
            if (lt_s(v, m))
                g.stf(g.ld32(box + 4u) + k, v);
        }
        for (uint32_t k = 0; k < 12u; k += 4u)
        {
            const float v = g.ldf(c + k), m = g.ldf(g.ld32(box + 8u) + k);
            ctx->f[0] = m;
            if (lt_s(m, v))
                g.stf(g.ld32(box + 8u) + k, v);
        }
    };
    // the sphere at centre (moved into sp+0x20) with radius r: lower corner sp+0x20, upper at up
    // PS2RECOMP-QUIRK: add.s / sub.s / c.lt.s with host float rules
    const auto sphere = [&](uint32_t up, float r, bool reloadRadius, uint32_t radiusAt) {
        copy12(up, sp + 0x20u);
        const auto rad = [&]() { return reloadRadius ? g.ldf(radiusAt) : r; };
        g.stf(sp + 0x20u, sub_s(g.ldf(sp + 0x20u), rad()));
        g.stf(sp + 0x24u, sub_s(g.ldf(sp + 0x24u), rad()));
        g.stf(sp + 0x28u, sub_s(g.ldf(sp + 0x28u), rad()));
        g.stf(up, add_s(g.ldf(up), rad()));
        g.stf(up + 4u, add_s(g.ldf(up + 4u), rad()));
        const float z = add_s(g.ldf(up + 8u), rad());
        g.stf(up + 8u, z);
        ctx->f[0] = reloadRadius ? rad() : z; // the last value loaded into f0
        add(sp + 0x20u);
        add(up);
    };

    if (atomic == 0)
        return finish(0u);
    const uint32_t geometry = g.ld32(atomic + 0x18u), node = g.ld32(atomic + 4u);
    args({geometry});
    const uint32_t data = callAt(0x21B3A8u); // GetPluginCounter
    if (geometry == 0 || node == 0 || data == 0)
        return finish(atomic);
    args({geometry});
    const uint32_t skin = callAt(0x282E70u); // GetPluginSlot67E6E8
    if (skin != 0)
    {
        args({skin});
        const uint32_t bones = callAt(0x282F10u); // GetField0C_282F10
        args({node});
        const uint32_t ltm = callAt(0x226528u); // RwFrameGetLTM
        for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(data + 0x2Cu)); ++i)
        {
            const uint32_t e = g.ld32(data + 0x30u) + i * 8u;
            const float r = g.ldf(e + 4u);
            args({sp + 0x20u, bones + (g.ld32(e) << 6) + 0x30u, ltm});
            callAt(0x24EBA8u); // ModuleHook8
            sphere(sp + 0x30u, r, false, 0u);
        }
        return finish(atomic);
    }
    args({node});
    const uint32_t ltm = callAt(0x226528u);
    args({sp + 0x20u, data + 0x1Cu, ltm});
    callAt(0x24EBA8u);
    sphere(sp + 0x40u, 0.0f, true, data + 0x28u);
    return finish(atomic);
}
} // namespace fn_001ddcd8

// ===== 0x1DE278 InitAllModules (was 001de278_InitAllModules.cpp) =====
// 0x1DE278 InitAllModules(): calls 0x1DFF68, 0x1DDB00, 0x1E0498, 0x1DFA78, 0x1DCFE0, 0x1DF690 and 0x1DD7A0 in order,
// stopping at the first one that returns 0; returns 1 if all of them worked, else 0.
#include "ps2x_decomp.h"
namespace fn_001de278 {
PS2X_DECOMP(0x1DE278, InitAllModules, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    static const uint32_t steps[7] = {0x1DFF68u, 0x1DDB00u, 0x1E0498u, 0x1DFA78u, 0x1DCFE0u, 0x1DF690u, 0x1DD7A0u};
    for (const uint32_t step : steps)
    {
        call(rdram, ctx, runtime, step);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    ret(ctx, 1);
}
} // namespace fn_001de278

// ===== 0x1DE2F8 Attach24A160Twice (was 001de2f8_Attach24A160Twice.cpp) =====
// 0x1DE2F8 Attach24A160Twice(obj): for a non-null obj (whole register): x = 0x24A160(4, 0); if set,
// 0x25CB40(obj, 0x1DE5C8, x) and 0x25CAB8(obj, 0x1DE690, x) (callbacks). Returns x (0 for a null obj).
#include "ps2x_decomp.h"
namespace fn_001de2f8 {
PS2X_DECOMP(0x1DE2F8, Attach24A160Twice, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    if (obj == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x24A160u, {4u, 0u});
    const uint64_t x = reg64(ctx, 2);
    setReg(ctx, 5, 0x1E0000u);
    if (x != 0)
    {
        setReg64(ctx, 4, obj);
        setReg(ctx, 5, 0x1DE5C8u);
        setReg64(ctx, 6, x);
        call(rdram, ctx, runtime, 0x25CB40u);
        setReg64(ctx, 4, obj);
        setReg(ctx, 5, 0x1DE690u);
        setReg64(ctx, 6, x);
        call(rdram, ctx, runtime, 0x25CAB8u);
    }
    setReg64(ctx, 2, x);
    retVoid(ctx);
}
} // namespace fn_001de2f8

// ===== 0x1DE368 Attach24A160With1DE650 (was 001de368_Attach24A160With1DE650.cpp) =====
// 0x1DE368 Attach24A160With1DE650(obj): for a non-null obj (whole register): x = 0x24A160(4, 0); if x is set,
// 0x255168(obj, 0x1DE650 (a callback), x). Returns x (0 for a null obj).
#include "ps2x_decomp.h"
namespace fn_001de368 {
PS2X_DECOMP(0x1DE368, Attach24A160With1DE650, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    if (obj == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x24A160u, {4u, 0u});
    const uint64_t x = reg64(ctx, 2);
    setReg(ctx, 5, 0x1E0000u);
    if (x != 0)
    {
        setReg64(ctx, 4, obj);
        setReg(ctx, 5, 0x1DE650u);
        setReg64(ctx, 6, x);
        call(rdram, ctx, runtime, 0x255168u);
    }
    setReg64(ctx, 2, x);
    retVoid(ctx);
}
} // namespace fn_001de368

// ===== 0x1DE3E0 ForEachSetTime_1DE3E0 (was 001de3e0_ForEachSetTime_1DE3E0.cpp) =====
// 0x1DE3E0 ForEachSetTime_1DE3E0(list, t f12): 0x2EF720(item, t) for each item from 0x24A5D0(list) (begin) to
// 0x24A5D8(list) (end, asked again each time).
#include "ps2x_decomp.h"
namespace fn_001de3e0 {
PS2X_DECOMP(0x1DE3E0, ForEachSetTime_1DE3E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const float t = ctx->f[12];
    if (reg64(ctx, 4) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x24A5D0u, {list});
    uint64_t it = reg64(ctx, 2);
    for (;;)
    {
        call(rdram, ctx, runtime, 0x24A5D8u, {list});
        if (it == reg64(ctx, 2))
            break;
        ctx->f[12] = t;
        call(rdram, ctx, runtime, 0x2EF720u, {g.ld32(static_cast<uint32_t>(it))});
        it = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(it) + 4u)));
    }
    retVoid(ctx);
}
} // namespace fn_001de3e0

// ===== 0x1DE450 ForEach_1DE450 (was 001de450_ForEach_1DE450.cpp) =====
// 0x1DE450 ForEach_1DE450(list): 0x2EF0C8 runs on each word from 0x24A5D0(list) up to 0x24A5D8(list) (asked again
// after each one).
#include "ps2x_decomp.h"
namespace fn_001de450 {
PS2X_DECOMP(0x1DE450, ForEach_1DE450, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    if (list == 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t at = call(rdram, ctx, runtime, 0x24A5D0u, {list});
    while (at != call(rdram, ctx, runtime, 0x24A5D8u, {list}))
    {
        call(rdram, ctx, runtime, 0x2EF0C8u, {g.ld32(at)});
        at += 4u;
    }
    retVoid(ctx);
}
} // namespace fn_001de450

// ===== 0x1DE4D8 GrowBoundsIfNotBase_1DE4D8 (was 001de4d8_GrowBoundsIfNotBase_1DE4D8.cpp) =====
// 0x1DE4D8 GrowBoundsIfNotBase_1DE4D8(atomic, bounds): when atomic is set and GetAtBase33E7BC(atomic, bounds)
// answers below 0, grows the bounds (GrowAtomicBounds_1DDCD8(atomic, bounds), only when bounds is set). Returns
// atomic.
// (Its funcs2 start 0x1DE4A8 is the previous functions' last stack fixups.)
#include "ps2x_decomp.h"
namespace fn_001de4d8 {
PS2X_DECOMP(0x1DE4D8, GrowBoundsIfNotBase_1DE4D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x0u)), &ctx->r[31], 8);
    const uint64_t atomic = reg64(ctx, 4), bounds = reg64(ctx, 5);
    setReg64(ctx, 16, atomic);
    setReg64(ctx, 17, bounds);
    if (atomic != 0)
    {
        call(rdram, ctx, runtime, 0x1ED330u, {}); // GetAtBase33E7BC(atomic, bounds)
        // PS2RECOMP-QUIRK: bgez tests only the low 32 bits of v0 in PS2Recomp; the EE tests all 64.
        const bool atBase = static_cast<int32_t>(reg64(ctx, 2)) >= 0;
        if (!atBase)
        {
            setReg64(ctx, 5, bounds);
            if (bounds != 0)
            {
                setReg64(ctx, 4, atomic);
                call(rdram, ctx, runtime, 0x1DDCD8u, {}); // GrowAtomicBounds_1DDCD8(atomic, bounds)
            }
        }
    }
    setReg64(ctx, 2, atomic);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001de4d8

// ===== 0x1DE530 Call255168With1DE4D8 (was 001de530_Call255168With1DE4D8.cpp) =====
// 0x1DE530 Call255168With1DE4D8(obj, a, b): 0x255168(obj, 0x1DE4D8 (a callback), &{1, a, b}) with the record on the
// stack (0x30-byte frame: return address at +0x10, s0 at +0x20); returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001de530 {
PS2X_DECOMP(0x1DE530, Call255168With1DE4D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    Frame f(ctx, 0x30);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x20), s0[0]);
    g.st64(f.at(0x28), s0[1]);
    g.st32(f.at(4), arg(ctx, 1));
    g.st32(f.at(8), arg(ctx, 2));
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.st32(f.at(0), 1);
    setReg(ctx, 2, 1);
    setReg(ctx, 3, 0x1E0000u);
    setReg(ctx, 5, 0x1DE4D8u);
    setReg(ctx, 6, f.at(0));
    call(rdram, ctx, runtime, 0x255168u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001de530

// ===== 0x1DE578 Call255168_1DE700 (was 001de578_Call255168_1DE700.cpp) =====
// 0x1DE578 Call255168_1DE700(p): 0x255168(p, 0x1DE700, 0) when p is not 0.
#include "ps2x_decomp.h"
namespace fn_001de578 {
PS2X_DECOMP(0x1DE578, Call255168_1DE700, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) != 0)
        call(rdram, ctx, runtime, 0x255168u, {arg(ctx, 0), 0x1DE700u, 0u});
    retVoid(ctx);
}
} // namespace fn_001de578

// ===== 0x1DE5A0 Call255168With1DE6E0 (was 001de5a0_Call255168With1DE6E0.cpp) =====
// 0x1DE5A0 Call255168With1DE6E0(obj): for a non-null obj (whole register), 0x255168(obj, 0x1DE6E0 (a callback), 0);
// else returns at once (v0 untouched).
#include "ps2x_decomp.h"
namespace fn_001de5a0 {
PS2X_DECOMP(0x1DE5A0, Call255168With1DE6E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) != 0)
    {
        setReg(ctx, 5, 0x1DE6E0u);
        setReg(ctx, 6, 0);
        call(rdram, ctx, runtime, 0x255168u);
    }
    retVoid(ctx);
}
} // namespace fn_001de5a0

// ===== 0x1DE5C8 AddToArrayOnce_1DE5C8 (was 001de5c8_AddToArrayOnce_1DE5C8.cpp) =====
// 0x1DE5C8 AddToArrayOnce_1DE5C8(item, array): when array is set and IsSlotInUse(item, array) answers non-zero,
// looks for item among the array's words (from GetField0_24A5D0(array) up to ArrayElementAddr(array), asked again
// each step) and, when it is not there, appends it (*GrowArrayAppend24A270(array, 0) = item). Returns item.
#include "ps2x_decomp.h"
namespace fn_001de5c8 {
PS2X_DECOMP(0x1DE5C8, AddToArrayOnce_1DE5C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x0u)), &ctx->r[31], 8);
    const uint64_t item = reg64(ctx, 4), array = reg64(ctx, 5);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    setReg64(ctx, 17, item);
    setReg64(ctx, 18, array);
    const auto body = [&]() {
        if (array == 0)
            return;
        callAt(0x2EF800u); // IsSlotInUse(item, array)
        if (reg64(ctx, 2) == 0)
            return;
        setReg64(ctx, 4, array);
        callAt(0x24A5D0u); // GetField0_24A5D0(array): the first word
        uint64_t at = reg64(ctx, 2);
        setReg64(ctx, 16, at);
        for (;;)
        {
            setReg64(ctx, 4, array);
            callAt(0x24A5D8u); // ArrayElementAddr(array): the end
            if (at == reg64(ctx, 2))
                break;
            const uint32_t word = g.ld32(static_cast<uint32_t>(at));
            setReg(ctx, 2, word);
            at = sext(static_cast<uint32_t>(at) + 4u);
            setReg64(ctx, 16, at);
            if (item == sext(word))
                return;
        }
        setReg64(ctx, 4, array);
        setReg(ctx, 5, 0u);
        const uint32_t slot = callAt(0x24A270u); // GrowArrayAppend24A270(array, 0)
        g.st32(slot, static_cast<uint32_t>(item));
    };
    body();
    setReg64(ctx, 2, item);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x30u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001de5c8

// ===== 0x1DE650 Call256598With1DE5C8 (was 001de650_Call256598With1DE5C8.cpp) =====
// 0x1DE650 Call256598With1DE5C8(obj, x): if the word at obj+0x18 is set, 0x256598(it, 0x1DE5C8 (a callback), x).
// Returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001de650 {
PS2X_DECOMP(0x1DE650, Call256598With1DE5C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t list = g.ld32(static_cast<uint32_t>(obj) + 0x18u);
    setReg(ctx, 4, list);
    setReg64(ctx, 6, reg64(ctx, 5));
    if (list != 0)
    {
        setReg(ctx, 5, 0x1DE5C8u);
        call(rdram, ctx, runtime, 0x256598u);
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001de650

// ===== 0x1DE690 Call255168With1DE650 (was 001de690_Call255168With1DE650.cpp) =====
// 0x1DE690 Call255168With1DE650(obj, x): 0x255168(obj, 0x1DE650 (a callback), x); returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001de690 {
PS2X_DECOMP(0x1DE690, Call255168With1DE650, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 6, reg64(ctx, 5));
    setReg(ctx, 5, 0x1DE650u);
    call(rdram, ctx, runtime, 0x255168u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001de690

// ===== 0x1DE6E0 ClearFlag4_1DE6E0 (was 001de6e0_ClearFlag4_1DE6E0.cpp) =====
// 0x1DE6E0 ClearFlag4_1DE6E0(p): clears bit 2 (0x04) of the byte at p+2 when p is set, and returns p.
// (Its funcs2 start 0x1DE6C8 is the previous functions' last stack fixups.)
#include "ps2x_decomp.h"
namespace fn_001de6e0 {
PS2X_DECOMP(0x1DE6E0, ClearFlag4_1DE6E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    if (p != 0)
        g.st8(p + 2u, static_cast<uint8_t>(g.ld8(p + 2u) & 0xFBu));
    setReg64(ctx, 2, reg64(ctx, 4)); // the whole register
    retVoid(ctx);
}
} // namespace fn_001de6e0

// ===== 0x1DE700 SetFlag4Byte2 (was 001de700_SetFlag4Byte2.cpp) =====
// 0x1DE700 SetFlag4Byte2(obj): for a non-null obj (whole register), byte obj+2 |= 4. Returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001de700 {
PS2X_DECOMP(0x1DE700, SetFlag4Byte2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    if (obj != 0)
    {
        const uint32_t p = static_cast<uint32_t>(obj) + 2u;
        g.st8(p, static_cast<uint8_t>(g.ld8(p) | 4u));
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001de700

// ===== 0x1DE720 UpdateBillboardFrame_1DE720 (was 001de720_UpdateBillboardFrame_1DE720.cpp) =====
// 0x1DE720 UpdateBillboardFrame_1DE720(frame, camera): RwFrameForAllChildren callback that turns a frame with the
// billboard plugin (data at frame + [0x33E6C8]: +0 mode, +4 offset, +0x10 scale) toward the camera (camera+0x40
// eye, +0x10 up, +0x30 where the billboard's offset lands, worked out by ModuleHook8 from the parent's LTM).
// - mode 0: LTM = modelling matrix * parent LTM (MatrixMultiply24B670), nothing else.
// - mode 1: faces the eye fully: at = normalize(eye - pos), right = up x at, up = at x right (both normalized).
// - mode 2: turns about the y axis only: at = normalize(eye - pos with y 0), up the constant (0x6A1C80),
//   right = up x at.
// - mode 3: the camera's own matrix (camera+0x00..0x3F) is used as it is.
// For modes 1 and 2 the matrix is scaled (MatrixScale24BA90 by the plugin's scale), and for 1-3 it goes into both
// the modelling matrix (frame+0x10) and the LTM, each then optimized (MatrixOptimize24B528). Any other mode leaves
// the frame alone. Then the frame's children get the same (RwFrameForAllChildren(frame, this, camera)). Returns
// the frame; a null frame or one with no parent (+4) returns at once.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001de720 {
PS2X_DECOMP(0x1DE720, UpdateBillboardFrame_1DE720, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t frameReg = reg64(ctx, 4), cameraReg = reg64(ctx, 5);
    const uint32_t frameAt = arg(ctx, 0), camera = arg(ctx, 1);
    const Frame frame(ctx, 0x100);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0xE0}, {18, 0xD0}, {19, 0xC0}, {16, 0xF0}, {20, 0xB0}, {21, 0xA0}, {22, 0x90}, {23, 0x80}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x70u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    constexpr uint32_t kPluginOffset = 0x33E6C8u;

    setReg(ctx, 2, 0x6A0000u);
    setReg(ctx, 3, 0x6A0000u);
    setReg64(ctx, 17, cameraReg);
    setReg64(ctx, 19, frameReg);
    // two 12-byte constants kept on the stack (not used further)
    setReg(ctx, 8, 0x6A1C30u);
    setReg64(ctx, 5, g.ldu64(0x6A1C30u));
    setReg(ctx, 6, g.ld32(0x6A1C38u));
    g.stu64(sp, reg64(ctx, 5));
    g.st32(sp + 8u, g.ld32(0x6A1C38u));
    setReg(ctx, 6, 0x6A1C40u);
    setReg64(ctx, 2, g.ldu64(0x6A1C40u));
    setReg(ctx, 4, g.ld32(0x6A1C48u));
    g.stu64(sp + 0x10u, reg64(ctx, 2));
    g.st32(sp + 0x18u, g.ld32(0x6A1C48u));
    setReg(ctx, 18, camera + 0x40u);

    const auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x70u)), 8);
        retVoid(ctx);
    };
    if (frameAt == 0)
        return finish(frameReg);
    const uint32_t parent = g.ld32(frameAt + 4u);
    setReg(ctx, 4, parent);
    if (parent == 0)
        return finish(frameReg);

    setReg(ctx, 21, 0x340000u);
    const uint64_t parentLtm = callAt(0x226528u); // RwFrameGetLTM(parent)
    setReg64(ctx, 16, parentLtm);
    setReg64(ctx, 4, frameReg);
    const uint64_t ltmReg = callAt(0x226528u); // RwFrameGetLTM(frame)
    const uint32_t ltm = static_cast<uint32_t>(ltmReg);
    setReg(ctx, 23, 0x340000u);
    setReg64(ctx, 20, ltmReg);
    const uint32_t plugin = frameAt + g.ld32(kPluginOffset);
    setReg(ctx, 2, g.ld32(kPluginOffset));
    setReg(ctx, 3, 1u);
    setReg(ctx, 5, plugin);
    const uint32_t mode = g.ld32(plugin);
    setReg(ctx, 4, mode);
    const uint32_t modelling = frameAt + 0x10u;
    setReg(ctx, 22, modelling);

    // copies 32 bytes through four registers (all loads, then all stores), as the game does
    const auto copy32 = [&](uint32_t dst, uint32_t src, const int (&regs)[4]) {
        uint64_t w[4];
        for (int i = 0; i < 4; ++i)
            setReg64(ctx, regs[i], w[i] = g.ldu64(src + 8u * i));
        for (int i = 0; i < 4; ++i)
            g.stu64(dst + 8u * i, w[i]);
    };
    // the camera point for the billboard (ModuleHook8(camera+0x30, plugin+4, parent LTM))
    const auto place = [&]() {
        setReg(ctx, 5, plugin + 4u);
        setReg64(ctx, 6, parentLtm);
        setReg(ctx, 4, camera + 0x30u);
        callAt(0x24EBA8u);
    };
    const auto normalize = [&](uint32_t v) {
        setReg(ctx, 4, v);
        setReg(ctx, 5, v);
        callAt(0x24EA20u); // Vec3Normalize(v, v)
    };
    const auto scale = [&]() {
        setReg(ctx, 4, sp + 0x20u);
        setReg(ctx, 5, sp + 0x60u);
        setReg(ctx, 6, 1u);
        setReg(ctx, 2, frameAt + g.ld32(kPluginOffset));
        ctx->f[0] = g.ldf(frameAt + g.ld32(kPluginOffset) + 0x10u);
        g.stf(sp + 0x60u, ctx->f[0]);
        g.stf(sp + 0x68u, ctx->f[0]);
        g.stf(sp + 0x64u, ctx->f[0]);
        callAt(0x24BA90u); // MatrixScale24BA90(matrix, {s, s, s}, 1)
    };
    const auto optimize = [&]() {
        setReg(ctx, 4, modelling);
        setReg(ctx, 5, 0u);
        callAt(0x24B528u); // MatrixOptimize24B528(modelling, 0)
        setReg64(ctx, 4, ltmReg);
        setReg(ctx, 5, 0u);
        callAt(0x24B528u); // MatrixOptimize24B528(ltm, 0)
    };
    const auto children = [&]() {
        setReg64(ctx, 6, cameraReg);
        setReg(ctx, 5, 0x1DE720u);
        setReg64(ctx, 4, frameReg);
        callAt(0x2266F0u); // RwFrameForAllChildren(frame, UpdateBillboardFrame_1DE720, camera)
        finish(frameReg);
    };

    if (mode == 1u)
    {
        place();
        // pos (sp+0x50) and up (sp+0x30) from the camera
        setReg64(ctx, 7, g.ldu64(camera + 0x30u));
        setReg(ctx, 8, g.ld32(camera + 0x38u));
        g.stu64(sp + 0x50u, reg64(ctx, 7));
        g.st32(sp + 0x58u, g.ld32(camera + 0x38u));
        setReg64(ctx, 4, g.ldu64(camera + 0x10u));
        setReg(ctx, 5, g.ld32(camera + 0x18u));
        g.stu64(sp + 0x30u, reg64(ctx, 4));
        g.st32(sp + 0x38u, g.ld32(camera + 0x18u));
        g.stf(sp + 0x40u, sub_s(g.ldf(camera + 0x40u), g.ldf(camera + 0x30u)));
        g.stf(sp + 0x44u, sub_s(g.ldf(camera + 0x44u), g.ldf(camera + 0x34u)));
        g.stf(sp + 0x48u, sub_s(g.ldf(camera + 0x48u), g.ldf(camera + 0x38u)));
        normalize(sp + 0x40u);
        {
            const float ux = g.ldf(sp + 0x30u), uy = g.ldf(sp + 0x34u), uz = g.ldf(sp + 0x38u);
            const float ax = g.ldf(sp + 0x40u), ay = g.ldf(sp + 0x44u), az = g.ldf(sp + 0x48u);
            const float rx = sub_s(mul_s(uy, az), mul_s(uz, ay));
            const float rz = sub_s(mul_s(ux, ay), mul_s(uy, ax));
            const float ry = sub_s(mul_s(uz, ax), mul_s(ux, az));
            g.stf(sp + 0x20u, rx);
            g.stf(sp + 0x28u, rz);
            g.stf(sp + 0x24u, ry);
            g.stf(sp + 0x38u, sub_s(mul_s(ax, ry), mul_s(ay, rx)));
            g.stf(sp + 0x34u, sub_s(mul_s(az, rx), mul_s(ax, rz)));
            g.stf(sp + 0x30u, sub_s(mul_s(ay, rz), mul_s(az, ry)));
        }
        setReg(ctx, 16, sp + 0x20u);
        normalize(sp + 0x20u);
        normalize(sp + 0x30u);
        scale();
        copy32(frameAt + 0x10u, sp + 0x20u, {8, 2, 3, 4});
        copy32(frameAt + 0x30u, sp + 0x40u, {8, 2, 3, 4});
        setReg(ctx, 5, 0u);
        copy32(ltm, sp + 0x20u, {6, 7, 8, 2});
        copy32(ltm + 0x20u, sp + 0x40u, {6, 7, 8, 2});
        optimize();
        return children();
    }
    if (static_cast<int32_t>(mode) < 2)
    {
        setReg(ctx, 2, 1u);
        setReg(ctx, 5, 0x1E0000u);
        if (mode == 0)
        {
            setReg64(ctx, 4, ltmReg);
            setReg(ctx, 5, modelling);
            setReg64(ctx, 6, parentLtm);
            callAt(0x24B670u); // MatrixMultiply24B670(ltm, modelling, parent LTM)
        }
        return children();
    }
    setReg(ctx, 2, 2u);
    if (mode == 2u)
    {
        setReg(ctx, 2, 3u);
        place();
        setReg64(ctx, 4, g.ldu64(camera + 0x30u));
        setReg(ctx, 5, g.ld32(camera + 0x38u));
        g.stu64(sp + 0x50u, reg64(ctx, 4));
        g.st32(sp + 0x58u, g.ld32(camera + 0x38u));
        setReg(ctx, 3, 0x6A0000u);
        setReg(ctx, 5, 0x6A1C80u);
        setReg64(ctx, 8, g.ldu64(0x6A1C80u));
        setReg(ctx, 2, g.ld32(0x6A1C88u));
        g.stu64(sp + 0x30u, reg64(ctx, 8));
        g.st32(sp + 0x38u, g.ld32(0x6A1C88u));
        g.stf(sp + 0x40u, sub_s(g.ldf(camera + 0x40u), g.ldf(camera + 0x30u)));
        g.stf(sp + 0x48u, sub_s(g.ldf(camera + 0x48u), g.ldf(camera + 0x38u)));
        g.st32(sp + 0x44u, 0u);
        normalize(sp + 0x40u);
        {
            const float ux = g.ldf(sp + 0x30u), uy = g.ldf(sp + 0x34u), uz = g.ldf(sp + 0x38u);
            const float ax = g.ldf(sp + 0x40u), ay = g.ldf(sp + 0x44u), az = g.ldf(sp + 0x48u);
            g.stf(sp + 0x20u, sub_s(mul_s(uy, az), mul_s(uz, ay)));
            g.stf(sp + 0x28u, sub_s(mul_s(ux, ay), mul_s(uy, ax)));
            g.stf(sp + 0x24u, sub_s(mul_s(uz, ax), mul_s(ux, az)));
        }
        scale();
        copy32(frameAt + 0x10u, sp + 0x20u, {6, 7, 8, 2});
        copy32(frameAt + 0x30u, sp + 0x40u, {6, 7, 8, 2});
        setReg(ctx, 5, 0u);
        copy32(ltm, sp + 0x20u, {3, 6, 7, 8});
        copy32(ltm + 0x20u, sp + 0x40u, {3, 6, 7, 8});
        optimize();
        return children();
    }
    setReg(ctx, 2, 3u);
    setReg64(ctx, 6, parentLtm);
    if (mode == 3u)
    {
        place();
        copy32(frameAt + 0x10u, camera, {2, 3, 4, 5});
        copy32(frameAt + 0x30u, camera + 0x20u, {2, 3, 4, 5});
        copy32(ltm, camera, {6, 7, 8, 2});
        copy32(ltm + 0x20u, camera + 0x20u, {6, 7, 8, 2});
        optimize();
        return children();
    }
    setReg(ctx, 5, 0x1E0000u);
    children();
}
} // namespace fn_001de720

// ===== 0x1DEDE0 AimFrame_1DEDE0 (was 001dede0_AimFrame_1DEDE0.cpp) =====
// 0x1DEDE0 AimFrame(frame, target): sets a frame's matrix from a target frame, then updates its children. When
// [0x33E6CC] is set it first resets the matrix 0x6F8CC0 to the four rows 0x6A1C70 / 80 / 90 / A0 and clears the flag.
// Nothing without frame or target (v0 is 0x6F8CC0 when the reset ran, else 0). The target's LTM (RwFrameGetLTM
// 0x226528), its position replaced by 0x6A1C50, is multiplied by 0x6F8CC0 into a stack matrix (MatrixMultiply24B670)
// and scaled by the frame's mode block's scale (block at frame + [0x33E6C8]: +0 mode, +4 position, +0x10 scale;
// MatrixScale24BA90). By mode: 0 copies the frame's own matrix (+0x10) to its LTM; 1 looks from the block's position
// at the target's, the up vector from the stack matrix (two crosses, Vec3Normalize 0x24EA20); 2 does the same level
// (no height) with the up vector 0x6A1C80 and one cross; 3 takes the stack matrix with the block's position. Modes
// 1-3 store the result in the frame's matrix and LTM (MatrixOptimize24B528 on both). Then the children are updated
// (RwFrameForAllChildren 0x2266F0 with 0x1DE720 and the stack matrix); other modes only do that.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001dede0 {
PS2X_DECOMP(0x1DEDE0, AimFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t frameObj = arg(ctx, 0), target = arg(ctx, 1);
    const Frame frame(ctx, 0x180);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{16, 0x170}, {19, 0x140}, {17, 0x160}, {18, 0x150}, {20, 0x130},
                              {21, 0x120}, {22, 0x110}, {23, 0x100}, {30, 0xF0},  {31, 0xE0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, static_cast<uint32_t>(reg64(ctx, 2)));
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto args = [&](std::initializer_list<uint32_t> v) { // a0.. as the game sets them; the rest stay as they are
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    enum { V0 = 2, V1 = 3, A0 = 4, A1 = 5, A2 = 6, A3 = 7, T0 = 8, T1 = 9, T2 = 10 };
    // a 12-byte vector copy through two registers (ldl / ldr, lw), as the game does it
    const auto mv12 = [&](uint32_t to, uint32_t from, int rq, int rw) {
        const uint64_t q = g.ldu64(from);
        const uint32_t w = g.ld32(from + 8u);
        setReg64(ctx, rq, q);
        setReg(ctx, rw, w);
        g.stu64(to, q);
        g.st32(to + 8u, w);
    };
    // a 64-byte matrix copy through four registers, two rounds of four doublewords
    const auto mv64 = [&](uint32_t to, uint32_t from, const int (&r)[4]) {
        for (uint32_t half = 0; half < 0x40u; half += 0x20u)
        {
            uint64_t q[4];
            for (uint32_t k = 0; k < 4u; ++k)
                q[k] = g.ldu64(from + half + 8u * k);
            for (uint32_t k = 0; k < 4u; ++k)
            {
                setReg64(ctx, r[k], q[k]);
                g.stu64(to + half + 8u * k, q[k]);
            }
        }
    };
    // the scale of the mode block into sp+0xD0 (x, z, y as the game stores them)
    const auto scaleVec = [&]() {
        const float s = g.ldf(frameObj + g.ld32(0x33E6C8u) + 0x10u);
        ctx->f[0] = s;
        g.stf(sp + 0xD0u, s);
        g.stf(sp + 0xD8u, s);
        g.stf(sp + 0xD4u, s);
    };
    // PS2RECOMP-QUIRK: sub.s / mul.s with host float rules
    // the direction from the block's position (sp+0x70 / sp+0xB0) to the target's (sp+0xC0) into sp+0x60
    const auto direction = [&]() {
        for (uint32_t k = 0; k < 12u; k += 4u)
        {
            ctx->f[0] = sub_s(g.ldf(sp + 0xC0u + k), g.ldf(sp + 0xB0u + k));
            g.stf(sp + 0x60u + k, ctx->f[0]);
        }
    };
    // r = u x d (x: uy dz - uz dy, y: uz dx - ux dz, z: ux dy - uy dx)
    const auto cross = [&](uint32_t to, uint32_t u, uint32_t d) {
        const float ux = g.ldf(u), uy = g.ldf(u + 4u), uz = g.ldf(u + 8u);
        const float dx = g.ldf(d), dy = g.ldf(d + 4u), dz = g.ldf(d + 8u);
        const float x = sub_s(mul_s(uy, dz), mul_s(uz, dy));
        const float z = sub_s(mul_s(ux, dy), mul_s(uy, dx));
        const float y = sub_s(mul_s(uz, dx), mul_s(ux, dz));
        g.stf(to, x);
        g.stf(to + 8u, z);
        g.stf(to + 4u, y);
    };

    if (g.ld32(0x33E6CCu) != 0)
    {
        mv12(0x6F8CC0u, 0x6A1C70u, A2, T0);
        mv12(0x6F8CD0u, 0x6A1C80u, V1, A0);
        mv12(0x6F8CE0u, 0x6A1C90u, T2, A0);
        g.st32(0x33E6CCu, 0u);
        mv12(0x6F8CF0u, 0x6A1CA0u, T1, T2);
        setReg(ctx, V0, 0x6F8CC0u);
        setReg(ctx, V1, 0x6A0000u);
        setReg(ctx, A1, 0x6A1CA0u);
        setReg(ctx, A2, 0x6A0000u);
        setReg(ctx, T0, 0x6A1C90u);
    }
    else
        setReg(ctx, V0, 0u);
    setReg(ctx, A3, 0x340000u);
    if (frameObj == 0 || target == 0)
        return finish();
    args({frameObj});
    const uint32_t ltm = callAt(0x226528u); // RwFrameGetLTM
    args({target});
    const uint32_t targetLtm = callAt(0x226528u);
    const uint32_t m = sp + 0x80u;
    mv12(sp + 0x30u, 0x6A1C50u, A2, A3);
    setReg(ctx, T1, 0x6A1C50u);
    mv12(sp + 0x20u, targetLtm + 0x20u, T2, V0);
    mv12(sp + 0x00u, targetLtm, A1, A3);
    mv12(sp + 0x10u, targetLtm + 0x10u, T2, V0);
    args({m, sp, 0x6F8CC0u});
    callAt(0x24B670u); // MatrixMultiply24B670
    mv12(sp + 0xC0u, targetLtm + 0x30u, T0, T1);
    scaleVec();
    args({m, sp + 0xD0u, 1u});
    callAt(0x24BA90u); // MatrixScale24BA90
    const uint32_t block = frameObj + g.ld32(0x33E6C8u);
    const int32_t mode = static_cast<int32_t>(g.ld32(block));
    if (mode == 0)
        mv64(ltm, frameObj + 0x10u, {A0, A1, A2, A3});
    else if (mode == 1)
    {
        mv12(sp + 0xB0u, block + 4u, T0, T1);
        mv12(sp + 0x70u, sp + 0xB0u, V1, A0);
        mv12(sp + 0x50u, sp + 0x90u, A3, T0);
        direction();
        args({sp + 0x60u, sp + 0x60u});
        callAt(0x24EA20u); // Vec3Normalize
        cross(sp + 0x40u, sp + 0x50u, sp + 0x60u);
        const float rx = g.ldf(sp + 0x40u), ry = g.ldf(sp + 0x44u), rz = g.ldf(sp + 0x48u);
        const float dx = g.ldf(sp + 0x60u), dy = g.ldf(sp + 0x64u), dz = g.ldf(sp + 0x68u);
        const float ux = sub_s(mul_s(dy, rz), mul_s(dz, ry));
        const float uy = sub_s(mul_s(dz, rx), mul_s(dx, rz));
        const float uz = sub_s(mul_s(dx, ry), mul_s(dy, rx));
        g.stf(sp + 0x58u, uz);
        g.stf(sp + 0x54u, uy);
        g.stf(sp + 0x50u, ux);
        args({sp + 0x40u, sp + 0x40u});
        callAt(0x24EA20u);
        args({sp + 0x50u, sp + 0x50u});
        callAt(0x24EA20u);
        scaleVec();
        args({sp + 0x40u, sp + 0xD0u, 1u});
        callAt(0x24BA90u);
        mv64(frameObj + 0x10u, sp + 0x40u, {A0, A1, A2, A3});
        mv64(ltm, sp + 0x40u, {T0, T1, T2, V0});
    }
    else if (mode == 2)
    {
        mv12(sp + 0xB0u, block + 4u, V1, A1);
        mv12(sp + 0x70u, sp + 0xB0u, T0, T1);
        mv12(sp + 0x50u, 0x6A1C80u, A0, A1);
        setReg(ctx, A3, 0x6A1C80u);
        direction();
        g.st32(sp + 0x64u, 0u);
        args({sp + 0x60u, sp + 0x60u});
        callAt(0x24EA20u); // Vec3Normalize
        cross(sp + 0x40u, sp + 0x50u, sp + 0x60u);
        scaleVec();
        args({sp + 0x40u, sp + 0xD0u, 1u});
        callAt(0x24BA90u);
        mv64(frameObj + 0x10u, sp + 0x40u, {T0, T1, T2, V0});
        mv64(ltm, sp + 0x40u, {V1, A2, A3, T0});
    }
    else if (mode == 3)
    {
        mv12(sp + 0xB0u, block + 4u, T1, T2);
        mv64(frameObj + 0x10u, m, {A1, A2, A3, T0});
        mv64(ltm, m, {T1, T2, V0, V1});
    }
    if (mode >= 1 && mode <= 3)
    {
        args({frameObj + 0x10u, 0u});
        callAt(0x24B528u); // MatrixOptimize24B528
        args({ltm, 0u});
        callAt(0x24B528u);
    }
    args({frameObj, 0x1DE720u, m});
    callAt(0x2266F0u); // RwFrameForAllChildren
    return finish();
}
} // namespace fn_001dede0

// ===== 0x1DF690 RegisterPluginA0B (was 001df690_RegisterPluginA0B.cpp) =====
// 0x1DF690 RegisterPluginA0B(): the RenderWare plugin 0xA0B: if 0x2268D8(0xA0B) already gives its offset (kept at
// 0x33E6C8), returns 1. Else registers it: offset = 0x226890(0x14 bytes, 0xA0B, constructor 0x1DF778, destructor
// 0x1DF7D8, copy 0x1DF7E0) (kept at 0x33E6C8); returns 0 if that fails, else whether the stream registration
// 0x222E58(0xA0B, read 0x1DF838, write 0x1DF8F8, size 0x1DF9A8) gave the same offset.
#include "ps2x_decomp.h"
namespace fn_001df690 {
PS2X_DECOMP(0x1DF690, RegisterPluginA0B, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x2268D8u, {0xA0Bu});
    g.st32(0x33E6C8u, reg(ctx, 2));
    if (static_cast<int32_t>(reg(ctx, 2)) >= 0)
    {
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x226890u, {0x14u, 0xA0Bu, 0x1DF778u, 0x1DF7D8u, 0x1DF7E0u});
    g.st32(0x33E6C8u, reg(ctx, 2));
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x222E58u, {0xA0Bu, 0x1DF838u, 0x1DF8F8u, 0x1DF9A8u});
    const uint64_t offset = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(0x33E6C8u))));
    setReg(ctx, 3, static_cast<uint32_t>(offset));
    ret(ctx, reg64(ctx, 2) == offset ? 1u : 0u);
}
} // namespace fn_001df690

// ===== 0x1DF728 QuerySlot33E6C8 (was 001df728_QuerySlot33E6C8.cpp) =====
// 0x1DF728 QuerySlot33E6C8(obj): 0 for a null obj (whole register); 1 if the word at obj + (offset at 0x33E6C8) is
// > 0; else r = 0, 0x2266F0(obj, 0x1DF9B0 (a callback), &r) and returns r (r on the stack: 0x20-byte frame, return
// address at +0x10).
#include "ps2x_decomp.h"
namespace fn_001df728 {
PS2X_DECOMP(0x1DF728, QuerySlot33E6C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.st32(f.at(0), 0);
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, g.ld32(f.at(0)));
        return;
    }
    const uint32_t obj = arg(ctx, 0);
    const uint32_t offset = g.ld32(0x33E6C8u);
    setReg(ctx, 3, obj + offset);
    if (static_cast<int32_t>(g.ld32(obj + offset)) > 0)
    {
        ret(ctx, 1);
        return;
    }
    setReg(ctx, 2, 1);
    setReg(ctx, 6, f.at(0));
    setReg(ctx, 5, 0x1DF9B0u);
    call(rdram, ctx, runtime, 0x2266F0u);
    ret(ctx, g.ld32(f.at(0)));
}
} // namespace fn_001df728

// ===== 0x1DF778 InitPluginData_1DF778 (was 001df778_InitPluginData_1DF778.cpp) =====
// 0x1DF778 InitPluginData_1DF778(obj): sets up the plugin data at obj + [0x33E6C8] (when that offset is above 0):
// word +0 = 0, the 12 bytes at +4 copied from 0x6A1C60 and float +0x10 = 1. Returns obj. The offset is read again
// before each part, as the game does.
// (Its funcs2 start 0x1DF770 is the previous function's last stack fixup.)
#include "ps2x_decomp.h"
namespace fn_001df778 {
PS2X_DECOMP(0x1DF778, InitPluginData_1DF778, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t base = static_cast<uint32_t>(obj);
    setReg(ctx, 3, 0x340000u);
    const uint32_t offset = g.ld32(0x33E6C8u);
    setReg64(ctx, 5, obj);
    if (static_cast<int32_t>(offset) > 0)
    {
        g.st32(base + offset, 0u);
        setReg(ctx, 4, 0x6A0000u);
        setReg(ctx, 1, 0x3F800000u);
        ctx->f[0] = 1.0f;
        const uint32_t data = base + g.ld32(0x33E6C8u);
        setReg(ctx, 9, 0x6A1C60u);
        const uint64_t first = g.ldu64(0x6A1C60u);
        const uint32_t last = g.ld32(0x6A1C68u);
        setReg64(ctx, 6, first);
        setReg(ctx, 7, last);
        g.stu64(data + 4u, first);
        g.st32(data + 0xCu, last);
        const uint32_t at = base + g.ld32(0x33E6C8u);
        setReg(ctx, 3, at);
        g.stf(at + 0x10u, 1.0f);
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001df778

// ===== 0x1DF7D8 ReturnSelf_1DF7D8 (was 001df7d8_ReturnSelf_1DF7D8.cpp) =====
// 0x1DF7D8 ReturnSelf_1DF7D8(obj): returns obj (a vtable stub).
#include "ps2x_decomp.h"
namespace fn_001df7d8 {
PS2X_DECOMP(0x1DF7D8, ReturnSelf_1DF7D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, arg(ctx, 0));
}
} // namespace fn_001df7d8

// ===== 0x1DF7E0 CopySlot33E6C8 (was 001df7e0_CopySlot33E6C8.cpp) =====
// 0x1DF7E0 CopySlot33E6C8(dst, src): copies the 0x14-byte slot at offset (word at 0x33E6C8, read again before each
// part) from src to dst: the word at +0, the 8 bytes at +4 (any alignment), the word at +0xC, the float at +0x10
// (f0 = it). Returns dst (whole register).
#include "ps2x_decomp.h"
namespace fn_001df7e0 {
PS2X_DECOMP(0x1DF7E0, CopySlot33E6C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    uint32_t offset = g.ld32(0x33E6C8u);
    g.st32(dst + offset, g.ld32(src + offset));
    offset = g.ld32(0x33E6C8u);
    const uint64_t mid = g.ldu64(src + offset + 4u);
    const uint32_t word = g.ld32(src + offset + 0xCu);
    g.stu64(dst + offset + 4u, mid);
    g.st32(dst + offset + 0xCu, word);
    offset = g.ld32(0x33E6C8u);
    const uint32_t fbits = g.ld32(src + offset + 0x10u);
    g.st32(dst + offset + 0x10u, fbits);
    ctx->f[0] = asFloat(fbits);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_001df7e0

// ===== 0x1DF838 ReadSlot33E6C8 (was 001df838_ReadSlot33E6C8.cpp) =====
// 0x1DF838 ReadSlot33E6C8(stream, unused, obj): reads four 4-byte values into a record on the stack (0x50-byte frame:
// return address at +0x20, s1 at +0x30, s0 at +0x40): the first with 0x249EF8(stream, dst, 4), the others with
// 0x249EA8 (each only if the one before worked; 0 is returned when one fails). Into the slot at obj + (word at
// 0x33E6C8): +0 = the first value when it is below 4, +4..+0xF = the other three. Returns stream (whole register).
#include "ps2x_decomp.h"
namespace fn_001df838 {
PS2X_DECOMP(0x1DF838, ReadSlot33E6C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t obj = arg(ctx, 2);
    Frame f(ctx, 0x50);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x40), s[0]);
    g.st64(f.at(0x48), s[1]);
    g.st64(f.at(0x30), s[2]);
    g.st64(f.at(0x38), s[3]);
    g.st64(f.at(0x20), reg64(ctx, 31));
    for (uint32_t i = 0; i < 4; ++i)
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, f.at(0) | (i * 4u));
        setReg(ctx, 6, 4);
        call(rdram, ctx, runtime, i == 0 ? 0x249EF8u : 0x249EA8u);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    const uint32_t kind = g.ld32(f.at(0));
    if (kind < 4u)
        g.st32(obj + g.ld32(0x33E6C8u), kind);
    const uint32_t slot = obj + g.ld32(0x33E6C8u);
    const uint64_t mid = g.ldu64(f.at(4));
    const uint32_t last = g.ld32(f.at(0xC));
    g.stu64(slot + 4u, mid);
    g.st32(slot + 0xCu, last);
    setReg64(ctx, 2, stream);
    retVoid(ctx);
}
} // namespace fn_001df838

// ===== 0x1DF8F8 ReadSlot33E6C8Quad (was 001df8f8_ReadSlot33E6C8Quad.cpp) =====
// 0x1DF8F8 ReadSlot33E6C8Quad(stream, unused, obj): copies the 16 bytes at obj + (word at 0x33E6C8) to a record on the
// stack (0x50-byte frame: return address at +0x20, s1 at +0x30, s0 at +0x40), then reads four 4-byte values over that
// copy: the first with 0x249E08(stream, dst, 4), the others with 0x249D70 (each only if the one before worked; the
// object itself is not changed). Returns stream (whole register) if all four worked, else 0.
#include "ps2x_decomp.h"
namespace fn_001df8f8 {
PS2X_DECOMP(0x1DF8F8, ReadSlot33E6C8Quad, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    Frame f(ctx, 0x50);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x40), s[0]);
    g.st64(f.at(0x48), s[1]);
    g.st64(f.at(0x30), s[2]);
    g.st64(f.at(0x38), s[3]);
    g.st64(f.at(0x20), reg64(ctx, 31));
    const uint32_t src = arg(ctx, 2) + g.ld32(0x33E6C8u);
    setReg(ctx, 3, src);
    g.st32(f.at(0), g.ld32(src));
    const uint64_t mid = g.ldu64(src + 4u);
    const uint32_t last = g.ld32(src + 0xCu);
    g.stu64(f.at(4), mid);
    g.st32(f.at(0xC), last);
    setReg64(ctx, 2, mid);
    setReg(ctx, 7, last);
    for (uint32_t i = 0; i < 4; ++i)
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, i == 1 ? f.at(4) : (f.at(0) | (i * 4u)));
        setReg(ctx, 6, 4);
        call(rdram, ctx, runtime, i == 0 ? 0x249E08u : 0x249D70u);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    setReg64(ctx, 2, stream);
    retVoid(ctx);
}
} // namespace fn_001df8f8

// ===== 0x1DF9A8 Return10_1DF9A8 (was 001df9a8_Return10_1DF9A8.cpp) =====
// 0x1DF9A8 Return10_1DF9A8(): returns 0x10 (a vtable stub).
#include "ps2x_decomp.h"
namespace fn_001df9a8 {
PS2X_DECOMP(0x1DF9A8, Return10_1DF9A8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, 0x10u);
}
} // namespace fn_001df9a8

// ===== 0x1DF9B0 MarkSlot33E6C8Tree (was 001df9b0_MarkSlot33E6C8Tree.cpp) =====
// 0x1DF9B0 MarkSlot33E6C8Tree(obj, out): the callback 0x1DF728 walks with: for a non-null obj (whole register), if
// the word at obj + (offset at 0x33E6C8) is > 0 then *out = 1; then 0x2266F0(obj, 0x1DF9B0 (itself), out) (its
// children). Returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001df9b0 {
PS2X_DECOMP(0x1DF9B0, MarkSlot33E6C8Tree, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), out = reg64(ctx, 5);
    setReg64(ctx, 6, out);
    if (obj64 == 0)
    {
        setReg64(ctx, 2, obj64);
        retVoid(ctx);
        return;
    }
    const uint32_t obj = static_cast<uint32_t>(obj64);
    const uint32_t offset = g.ld32(0x33E6C8u);
    setReg(ctx, 3, obj + offset);
    if (static_cast<int32_t>(g.ld32(obj + offset)) > 0)
        g.st32(static_cast<uint32_t>(out), 1);
    setReg(ctx, 2, 1);
    setReg(ctx, 5, 0x1DF9B0u);
    call(rdram, ctx, runtime, 0x2266F0u);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
} // namespace fn_001df9b0

// ===== 0x1DFA18 GetAtBase33E6D0 (was 001dfa18_GetAtBase33E6D0.cpp) =====
// 0x1DFA18 GetAtBase33E6D0(value): the word at off + the base held at 0x33E6D0.
#include "ps2x_decomp.h"
namespace fn_001dfa18 {
PS2X_DECOMP(0x1DFA18, GetAtBase33E6D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, g.ld32(value + g.ld32(0x33E6D0u)));
}
} // namespace fn_001dfa18

// ===== 0x1DFA30 Call256620Then256670 (was 001dfa30_Call256620Then256670.cpp) =====
// 0x1DFA30 Call256620Then256670(obj, ...): if the word at obj + (offset at 0x33E6D0) is set: 0x256620(obj, 8),
// then 0x256670(obj). Else returns 0.
#include "ps2x_decomp.h"
namespace fn_001dfa30 {
PS2X_DECOMP(0x1DFA30, Call256620Then256670, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t offset = g.ld32(0x33E6D0u);
    setReg(ctx, 3, static_cast<uint32_t>(obj) + offset);
    const uint32_t v = g.ld32(static_cast<uint32_t>(obj) + offset);
    setReg(ctx, 2, v);
    if (v == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 5, 8);
    call(rdram, ctx, runtime, 0x256620u);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x256670u);
    retVoid(ctx);
}
} // namespace fn_001dfa30

// ===== 0x1DFA78 RegisterPluginA03 (was 001dfa78_RegisterPluginA03.cpp) =====
// 0x1DFA78 RegisterPluginA03(): the RenderWare plugin 0xA03: if 0x256D10(0xA03) already gives its offset (kept at
// 0x33E6D0), returns 1. Else registers it: offset = 0x256C90(0x4 bytes, 0xA03, constructor 0x1DFB10, destructor
// 0x1DFB30, copy 0x1DFB38) (kept at 0x33E6D0); returns 0 if that fails, else whether the stream registration
// 0x256CD8(0xA03, read 0x1DFB58, write 0x1DFBB8, size 0x1DFC80) gave the same offset.
#include "ps2x_decomp.h"
namespace fn_001dfa78 {
PS2X_DECOMP(0x1DFA78, RegisterPluginA03, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x256D10u, {0xA03u});
    g.st32(0x33E6D0u, reg(ctx, 2));
    if (static_cast<int32_t>(reg(ctx, 2)) >= 0)
    {
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x256C90u, {0x4u, 0xA03u, 0x1DFB10u, 0x1DFB30u, 0x1DFB38u});
    g.st32(0x33E6D0u, reg(ctx, 2));
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x256CD8u, {0xA03u, 0x1DFB58u, 0x1DFBB8u, 0x1DFC80u});
    const uint64_t offset = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(0x33E6D0u))));
    setReg(ctx, 3, static_cast<uint32_t>(offset));
    ret(ctx, reg64(ctx, 2) == offset ? 1u : 0u);
}
} // namespace fn_001dfa78

// ===== 0x1DFB10 ClearSlotWord33E6D0 (was 001dfb10_ClearSlotWord33E6D0.cpp) =====
// 0x1DFB10 ClearSlotWord33E6D0(obj): if the offset at 0x33E6D0 is > 0, the word at obj + offset = 0. Returns obj
// (whole register).
#include "ps2x_decomp.h"
namespace fn_001dfb10 {
PS2X_DECOMP(0x1DFB10, ClearSlotWord33E6D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int32_t offset = static_cast<int32_t>(g.ld32(0x33E6D0u));
    if (offset > 0)
        g.st32(obj + static_cast<uint32_t>(offset), 0);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_001dfb10

// ===== 0x1DFB30 ReturnSelf_1DFB30 (was 001dfb30_ReturnSelf_1DFB30.cpp) =====
// 0x1DFB30 ReturnSelf_1DFB30(obj): returns obj (a vtable stub).
#include "ps2x_decomp.h"
namespace fn_001dfb30 {
PS2X_DECOMP(0x1DFB30, ReturnSelf_1DFB30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, arg(ctx, 0));
}
} // namespace fn_001dfb30

// ===== 0x1DFB38 CopySlotWord33E6D0 (was 001dfb38_CopySlotWord33E6D0.cpp) =====
// 0x1DFB38 CopySlotWord33E6D0(dst, src): with offset = the word at 0x33E6D0, the word at dst + offset = the word at
// src + offset. Returns dst (whole register).
#include "ps2x_decomp.h"
namespace fn_001dfb38 {
PS2X_DECOMP(0x1DFB38, CopySlotWord33E6D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(0x33E6D0u);
    g.st32(arg(ctx, 0) + offset, g.ld32(arg(ctx, 1) + offset));
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_001dfb38

// ===== 0x1DFB58 ReadWordToSlot33E6D0 (was 001dfb58_ReadWordToSlot33E6D0.cpp) =====
// 0x1DFB58 ReadWordToSlot33E6D0(stream, ?, obj): reads 4 bytes with 0x249EF8(stream, &w, 4) (w on the stack: 0x40-byte
// frame, return address at +0x10, s1 at +0x20, s0 at +0x30); if that returned 0 returns 0, else the word at obj +
// (offset at 0x33E6D0) = w and returns stream (whole register).
#include "ps2x_decomp.h"
namespace fn_001dfb58 {
PS2X_DECOMP(0x1DFB58, ReadWordToSlot33E6D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t obj = arg(ctx, 2);
    Frame f(ctx, 0x40);
    uint64_t s[4];
    std::memcpy(&s[0], &ctx->r[16], 16);
    std::memcpy(&s[2], &ctx->r[17], 16);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg(ctx, 5, f.at(0));
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249EF8u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t w = g.ld32(f.at(0));
    g.st32(obj + g.ld32(0x33E6D0u), w);
    setReg64(ctx, 2, stream);
    retVoid(ctx);
}
} // namespace fn_001dfb58

// ===== 0x1DFBB8 WriteSlot33E6D0Flag (was 001dfbb8_WriteSlot33E6D0Flag.cpp) =====
// 0x1DFBB8 WriteSlot33E6D0Flag(stream, unused, obj): obj's slot word (obj + word at 0x33E6D0) = 0; when obj+0x30 is set
// it goes through obj's list (+0x20 items, +0x24 count) calling 0x1E0468(item) until one gives a result >= 0, and if
// one did, sets the slot word to 1. Then writes the slot word (4 bytes, copied to the stack: 0x70-byte frame, return
// address at +0x10, s4..s0 at +0x20..+0x60) with 0x249E08(stream, &word, 4). Returns stream, or 0 when that failed.
#include "ps2x_decomp.h"
namespace fn_001dfbb8 {
PS2X_DECOMP(0x1DFBB8, WriteSlot33E6D0Flag, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), obj64 = reg64(ctx, 6);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x70);
    uint64_t s[10];
    std::memcpy(s, &ctx->r[16], 80);
    g.st64(f.at(0x60), s[0]);
    g.st64(f.at(0x68), s[1]);
    g.st64(f.at(0x50), s[2]);
    g.st64(f.at(0x58), s[3]);
    g.st64(f.at(0x40), s[4]);
    g.st64(f.at(0x48), s[5]);
    g.st64(f.at(0x30), s[6]);
    g.st64(f.at(0x38), s[7]);
    g.st64(f.at(0x20), s[8]);
    g.st64(f.at(0x28), s[9]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg64(ctx, 17, obj64);
    setReg64(ctx, 19, stream);
    setReg(ctx, 20, 0x340000u);
    g.st32(obj + g.ld32(0x33E6D0u), 0);
    if (g.ld32(obj + 0x30u) != 0)
    {
        const int32_t count = static_cast<int32_t>(g.ld32(obj + 0x24u));
        setReg(ctx, 18, static_cast<uint32_t>(count));
        int32_t i = 0;
        for (;;)
        {
            setReg(ctx, 16, static_cast<uint32_t>(i));
            if (i >= count)
                break;
            const uint32_t items = g.ld32(obj + 0x20u);
            setReg(ctx, 3, items);
            setReg(ctx, 2, static_cast<uint32_t>(i) * 4u + items);
            call(rdram, ctx, runtime, 0x1E0468u, {g.ld32(items + static_cast<uint32_t>(i) * 4u)});
            if (static_cast<int32_t>(reg(ctx, 2)) >= 0)
                break;
            ++i;
        }
        if (i != count)
        {
            g.st32(obj + g.ld32(0x33E6D0u), 1);
            setReg(ctx, 3, 1);
        }
    }
    const uint32_t slot = obj + g.ld32(0x33E6D0u);
    setReg(ctx, 3, slot);
    g.st32(f.at(0), g.ld32(slot));
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, f.at(0));
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249E08u);
    const uint64_t result = reg64(ctx, 2) == 0 ? 0 : stream;
    std::memcpy(&ctx->r[16], s, 80);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_001dfbb8

// ===== 0x1DFC80 Return4_1DFC80 (was 001dfc80_Return4_1DFC80.cpp) =====
// 0x1DFC80 Return4_1DFC80(): returns 4 (a vtable stub).
#include "ps2x_decomp.h"
namespace fn_001dfc80 {
PS2X_DECOMP(0x1DFC80, Return4_1DFC80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, 0x4u);
}
} // namespace fn_001dfc80

// ===== 0x1DFC88 ReadNodeList_1DFC88 (was 001dfc88_ReadNodeList_1DFC88.cpp) =====
// 0x1DFC88 ReadNodeList_1DFC88(stream, list): reads list's nodes (count +4, array +0x10, 0x18 bytes each) from a
// stream. For each node: its parent index (RwStreamReadInt32) and five reals, read into a stack record in the order
// +4, +0x14, +8, +0xC, +0x10. The node gets the parent's address (array + 0x18 * index, or 0 for index -1), the
// real +4 and the 16 bytes at +8. Stops at the first failed read and returns 0; otherwise returns list.
#include "ps2x_decomp.h"
namespace fn_001dfc88 {
PS2X_DECOMP(0x1DFC88, ReadNodeList_1DFC88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0xA0}, {18, 0x90}, {21, 0x60}, {22, 0x50}, {16, 0xB0}, {19, 0x80}, {23, 0x40}, {30, 0x30}, {20, 0x70}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const uint64_t stream = reg64(ctx, 4), list = reg64(ctx, 5);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    setReg64(ctx, 17, stream);
    setReg(ctx, 18, 0u);
    setReg64(ctx, 21, list);
    setReg(ctx, 22, 1u);
    const uint32_t count = g.ld32(static_cast<uint32_t>(list) + 4u);
    const uint32_t nodes = g.ld32(static_cast<uint32_t>(list) + 0x10u);
    setReg(ctx, 20, count);
    setReg(ctx, 19, nodes);
    bool ok = true;
    if (static_cast<int32_t>(count) > 0)
    {
        setReg(ctx, 30, 0x18u);
        setReg(ctx, 23, 0xFFFFFFFFu);
        uint32_t node = nodes;
        setReg(ctx, 16, node);
        for (uint32_t i = 0;;)
        {
            // the parent index, then five reals
            static const struct { uint32_t fn, at; } reads[] = {{0x249EF8u, 0x0u}, {0x249EA8u, 0x4u}, {0x249EA8u, 0x14u}, {0x249EA8u, 0x8u}, {0x249EA8u, 0xCu}, {0x249EA8u, 0x10u}};
            for (const auto &r : reads)
            {
                setReg64(ctx, 4, stream);
                setReg(ctx, 5, sp + r.at);
                setReg(ctx, 6, 4u);
                if (callAt(r.fn) == 0) // RwStreamReadInt32 / RwStreamReadReal(stream, sp + at, 4)
                {
                    if (r.at == 0x10u)
                        setReg(ctx, 2, g.ld32(sp)); // (the last test's delay slot; a0 stays as the callee left it)
                    else
                        setReg64(ctx, 4, stream);
                    ok = false;
                    break;
                }
            }
            if (!ok)
                break;
            const uint32_t parent = g.ld32(sp);
            setReg(ctx, 2, parent);
            const int64_t product = static_cast<int64_t>(static_cast<int32_t>(parent)) * 0x18;
            ctx->lo = sext(static_cast<uint32_t>(product));
            ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
            setReg(ctx, 3, static_cast<uint32_t>(product));
            if (parent == 0xFFFFFFFFu)
                g.st32(node, 0u);
            else
            {
                setReg(ctx, 2, static_cast<uint32_t>(product) + nodes);
                g.st32(node, static_cast<uint32_t>(product) + nodes);
            }
            ctx->f[0] = g.ldf(sp + 4u);
            ++i;
            setReg(ctx, 18, i);
            setReg(ctx, 2, static_cast<int32_t>(i) < static_cast<int32_t>(count) ? 1u : 0u);
            g.stf(node + 4u, ctx->f[0]);
            const uint64_t first = g.ldu64(sp + 8u), second = g.ldu64(sp + 0x10u);
            setReg64(ctx, 4, first);
            setReg64(ctx, 5, second);
            g.stu64(node + 8u, first);
            g.stu64(node + 0x10u, second);
            node += 0x18u;
            setReg(ctx, 16, node);
            if (static_cast<int32_t>(i) >= static_cast<int32_t>(count))
                break;
        }
    }
    setReg64(ctx, 2, ok ? list : 0u);
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x20u)), 8);
    retVoid(ctx);
}
} // namespace fn_001dfc88

// ===== 0x1DFDF0 WriteNodeList_1DFDF0 (was 001dfdf0_WriteNodeList_1DFDF0.cpp) =====
// 0x1DFDF0 WriteNodeList_1DFDF0(list, stream): writes list's nodes (count +4, array +0x10, 0x18 bytes each) to a
// stream, the reverse of ReadNodeList_1DFC88: each node's parent becomes an index ((parent - array) / 0x18 through
// the multiply by 0xAAAAAAAB and a shift by 3, or -1 for none), copied with the node's real +4 and its 16 bytes at
// +8 to a stack record, then written as RwStreamWriteInt32(index) and five reals (StreamWriteViaBuffer) in the order
// +4, +0x14, +8, +0xC, +0x10. Stops at the first failed write and returns 0; otherwise returns 1.
#include "ps2x_decomp.h"
namespace fn_001dfdf0 {
PS2X_DECOMP(0x1DFDF0, WriteNodeList_1DFDF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0xB0}, {19, 0x80}, {23, 0x40}, {17, 0xA0}, {18, 0x90}, {20, 0x70}, {22, 0x50}, {30, 0x30}, {21, 0x60}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const uint32_t list = arg(ctx, 0);
    const uint64_t stream = reg64(ctx, 5);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    setReg64(ctx, 16, stream);
    setReg(ctx, 19, 0u);
    setReg(ctx, 23, 1u);
    const uint32_t count = g.ld32(list + 4u);
    const uint32_t nodes = g.ld32(list + 0x10u);
    setReg(ctx, 21, count);
    setReg(ctx, 22, nodes);
    uint32_t result = 1;
    if (static_cast<int32_t>(count) > 0)
    {
        setReg(ctx, 20, 0xAAAAAAABu);
        setReg(ctx, 30, 0xFFFFFFFFu);
        uint32_t node = nodes;
        setReg(ctx, 17, node);
        for (uint32_t i = 0;;)
        {
            const uint32_t parent = g.ld32(node);
            const uint32_t delta = parent - nodes;
            setReg(ctx, 2, delta);
            if (parent == 0)
                g.st32(sp, 0xFFFFFFFFu);
            else
            {
                const int64_t product = static_cast<int64_t>(static_cast<int32_t>(delta)) * static_cast<int32_t>(0xAAAAAAABu);
                ctx->lo = sext(static_cast<uint32_t>(product));
                ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
                const uint32_t index = static_cast<uint32_t>(static_cast<int32_t>(static_cast<uint32_t>(product)) >> 3);
                setReg(ctx, 2, index);
                g.st32(sp, index);
            }
            ctx->f[0] = g.ldf(node + 4u);
            setReg(ctx, 18, sp + 8u);
            g.stf(sp + 4u, ctx->f[0]);
            const uint64_t first = g.ldu64(node + 8u), second = g.ldu64(node + 0x10u);
            setReg64(ctx, 2, first);
            setReg64(ctx, 3, second);
            g.stu64(sp + 8u, first);
            g.stu64(sp + 0x10u, second);
            static const struct { uint32_t fn, at; } writes[] = {{0x249E08u, 0x0u}, {0x249D70u, 0x4u}, {0x249D70u, 0x14u}, {0x249D70u, 0x8u}, {0x249D70u, 0xCu}, {0x249D70u, 0x10u}};
            bool ok = true;
            for (const auto &w : writes)
            {
                setReg64(ctx, 4, stream);
                setReg(ctx, 5, sp + w.at);
                setReg(ctx, 6, 4u);
                if (callAt(w.fn) == 0) // RwStreamWriteInt32 / StreamWriteViaBuffer(stream, sp + at, 4)
                {
                    if (w.at == 0x14u)
                        setReg(ctx, 5, sp + 8u);
                    else if (w.at == 0x10u)
                        ++i, setReg(ctx, 19, i);
                    else
                        setReg64(ctx, 4, stream);
                    ok = false;
                    break;
                }
            }
            if (!ok)
            {
                result = 0;
                break;
            }
            ++i;
            setReg(ctx, 19, i);
            setReg(ctx, 2, static_cast<int32_t>(i) < static_cast<int32_t>(count) ? 1u : 0u);
            node += 0x18u;
            setReg(ctx, 17, node);
            if (static_cast<int32_t>(i) >= static_cast<int32_t>(count))
                break;
        }
    }
    setReg(ctx, 2, result);
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x20u)), 8);
    retVoid(ctx);
}
} // namespace fn_001dfdf0

// ===== 0x1DFF58 Count4Times24 (was 001dff58_Count4Times24.cpp) =====
// 0x1DFF58 Count4Times24(obj): the word at obj+4 times 0x18 (the byte size of that many 24-byte items).
#include "ps2x_decomp.h"
namespace fn_001dff58 {
PS2X_DECOMP(0x1DFF58, Count4Times24, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 4u) * 0x18u);
}
} // namespace fn_001dff58

// ===== 0x1DFF68 RegisterPluginA02Desc (was 001dff68_RegisterPluginA02Desc.cpp) =====
// 0x1DFF68 RegisterPluginA02Desc(): registers the RenderWare plugin 0xA02 with 0x275CF8(&desc), the descriptor on the
// stack (0x50-byte frame, return address at +0x40): {0xA02, size 0x18, 0x18, 0x1E0000, 0x1E0178, 0x1E0090, 0x1E0208,
// 0x1E0250, 0x1DFC88, 0x1DFDF0, 0x1DFF58, 0, 0} (the callbacks are also left in v1 and a1-t3). Returns what it gives.
#include "ps2x_decomp.h"
namespace fn_001dff68 {
PS2X_DECOMP(0x1DFF68, RegisterPluginA02Desc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x50);
    g.st64(f.at(0x40), reg64(ctx, 31));
    static const uint32_t desc[13] = {0xA02u, 0x18u, 0x18u, 0x1E0000u, 0x1E0178u, 0x1E0090u, 0x1E0208u,
                                      0x1E0250u, 0x1DFC88u, 0x1DFDF0u, 0x1DFF58u, 0u, 0u};
    for (uint32_t i = 0; i < 13; ++i)
        g.st32(f.at(i * 4u), desc[i]);
    setReg(ctx, 2, desc[0]);
    setReg(ctx, 3, desc[3]);
    for (int r = 5; r <= 11; ++r)
        setReg(ctx, r, desc[r - 1]);
    setReg(ctx, 12, desc[1]);
    setReg(ctx, 4, f.at(0));
    call(rdram, ctx, runtime, 0x275CF8u);
    retVoid(ctx);
}
} // namespace fn_001dff68

// ===== 0x1E0000 ColorFloatsToRGBA (was 001e0000_ColorFloatsToRGBA.cpp) =====
// 0x1E0000 ColorFloatsToRGBA(out, color): the four 0..1 floats at color+8..+0x14 become bytes (x * 255 + 0.5, cut to
// a whole number), put together on the stack and stored as the 4 bytes at out+4 (any alignment). Returns the packed
// word; f0 = the last whole number (alpha) as bits.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001e0000 {
PS2X_DECOMP(0x1E0000, ColorFloatsToRGBA, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), color = arg(ctx, 1);
    const float k255 = fbits(0x437F0000u), half = fbits(0x3F000000u);
    Frame f(ctx, 0x10);
    int32_t c[4];
    for (uint32_t i = 0; i < 4; ++i)
    {
        c[i] = cvtws(add_s(mul_s(g.ldf(color + 8u + i * 4u), k255), half));
        g.st8(f.at(i), static_cast<uint8_t>(c[i]));
    }
    const uint32_t packed = g.ld32(f.at(0));
    for (uint32_t i = 0; i < 4; ++i)
        g.st8(out + 4u + i, static_cast<uint8_t>(packed >> (i * 8u)));
    ctx->f[0] = asFloat(static_cast<uint32_t>(c[3]));
    ret(ctx, packed);
}
} // namespace fn_001e0000

// ===== 0x1E0090 LerpKeysAt (was 001e0090_LerpKeysAt.cpp) =====
// 0x1E0090 LerpKeysAt(out, a, b, x in f12): t = (x - a+4) / |b+4 - a+4|, or 0 when that gap is under 0.02; then the
// four floats at +8..+0x14: out = a + (b - a) * t, with the original's order of loads and stores (as LerpColor
// 0x1E0178). f0 = a's last float, f12 = t.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001e0090 {
PS2X_DECOMP(0x1E0090, LerpKeysAt, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const float x = ctx->f[12];
    const float a4 = g.ldf(a + 4u);
    float gap = sub_s(g.ldf(b + 4u), a4);
    if (lt_s(gap, 0.0f))
        gap = neg_s(gap);
    float t = 0.0f;
    if (!lt_s(gap, fbits(0x3CA3D70Au)))
        t = div_s(sub_s(x, a4), gap);
    ctx->f[12] = t;
    float d0 = sub_s(g.ldf(b + 8u), g.ldf(a + 8u));
    g.stf(out + 8u, d0);
    float d1 = sub_s(g.ldf(b + 0xCu), g.ldf(a + 0xCu));
    g.stf(out + 0xCu, d1);
    float d2 = sub_s(g.ldf(b + 0x10u), g.ldf(a + 0x10u));
    g.stf(out + 0x10u, d2);
    float d3 = sub_s(g.ldf(b + 0x14u), g.ldf(a + 0x14u));
    d0 = mul_s(d0, t);
    d3 = mul_s(d3, t);
    g.stf(out + 8u, d0);
    d1 = mul_s(d1, t);
    d2 = mul_s(d2, t);
    g.stf(out + 0x14u, d3);
    g.stf(out + 0xCu, d1);
    g.stf(out + 0x10u, d2);
    g.stf(out + 8u, add_s(d0, g.ldf(a + 8u)));
    g.stf(out + 0xCu, add_s(d1, g.ldf(a + 0xCu)));
    g.stf(out + 0x10u, add_s(d2, g.ldf(a + 0x10u)));
    const float last = g.ldf(a + 0x14u);
    ctx->f[0] = last;
    g.stf(out + 0x14u, add_s(d3, last));
    retVoid(ctx);
}
} // namespace fn_001e0090

// ===== 0x1E0178 LerpColor (was 001e0178_LerpColor.cpp) =====
// 0x1E0178 LerpColor(out, a, b, t in f12): the four floats at +8..+0x14: out = a + (b - a) * t, with the original's
// order of loads and stores (out may be a or b). f0 = a's last float.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001e0178 {
PS2X_DECOMP(0x1E0178, LerpColor, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const float t = ctx->f[12];
    float d0 = sub_s(g.ldf(b + 8u), g.ldf(a + 8u));
    g.stf(out + 8u, d0);
    float d1 = sub_s(g.ldf(b + 0xCu), g.ldf(a + 0xCu));
    g.stf(out + 0xCu, d1);
    float d2 = sub_s(g.ldf(b + 0x10u), g.ldf(a + 0x10u));
    g.stf(out + 0x10u, d2);
    float d3 = sub_s(g.ldf(b + 0x14u), g.ldf(a + 0x14u));
    d0 = mul_s(d0, t);
    d3 = mul_s(d3, t);
    g.stf(out + 8u, d0);
    d1 = mul_s(d1, t);
    d2 = mul_s(d2, t);
    g.stf(out + 0x14u, d3);
    g.stf(out + 0xCu, d1);
    g.stf(out + 0x10u, d2);
    g.stf(out + 8u, add_s(d0, g.ldf(a + 8u)));
    g.stf(out + 0xCu, add_s(d1, g.ldf(a + 0xCu)));
    g.stf(out + 0x10u, add_s(d2, g.ldf(a + 0x10u)));
    const float last = g.ldf(a + 0x14u);
    ctx->f[0] = last;
    g.stf(out + 0x14u, add_s(d3, last));
    retVoid(ctx);
}
} // namespace fn_001e0178

// ===== 0x1E0208 AddVec4At8 (was 001e0208_AddVec4At8.cpp) =====
// 0x1E0208 AddVec4At8(dst, a, b): the 4 floats at +8..+0x14: dst = b + a, one at a time (f0 = a+0x14, f1 = the last
// sum).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001e0208 {
PS2X_DECOMP(0x1E0208, AddVec4At8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    float av = 0.0f, sum = 0.0f;
    for (uint32_t off = 8; off <= 0x14u; off += 4)
    {
        const float bv = g.ldf(b + off);
        av = g.ldf(a + off);
        sum = FPU_ADD_S(bv, av);
        g.stf(dst + off, sum);
    }
    ctx->f[0] = av;
    ctx->f[1] = sum;
    retVoid(ctx);
}
} // namespace fn_001e0208

// ===== 0x1E0250 DivVec4At8 (was 001e0250_DivVec4At8.cpp) =====
// 0x1E0250 DivVec4At8(v, d): the 4 floats at +8..+0x14 of v are divided by those of d (+0x14 first, then +8, +0xC,
// +0x10; v's values are all read first). f0 = d+0x10, f1-f4 = the quotients for +0x14, +8, +0xC, +0x10.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001e0250 {
PS2X_DECOMP(0x1E0250, DivVec4At8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0), d = arg(ctx, 1);
    const float dw = g.ldf(d + 0x14u);
    const float vw = g.ldf(v + 0x14u);
    const float vx = g.ldf(v + 8u);
    const float w = FPU_DIV_S(vw, dw);
    const float vy = g.ldf(v + 0xCu);
    const float vz = g.ldf(v + 0x10u);
    g.stf(v + 0x14u, w);
    const float x = FPU_DIV_S(vx, g.ldf(d + 8u));
    g.stf(v + 8u, x);
    const float y = FPU_DIV_S(vy, g.ldf(d + 0xCu));
    g.stf(v + 0xCu, y);
    const float dz = g.ldf(d + 0x10u);
    const float z = FPU_DIV_S(vz, dz);
    g.stf(v + 0x10u, z);
    ctx->f[0] = dz;
    ctx->f[1] = w;
    ctx->f[2] = x;
    ctx->f[3] = y;
    ctx->f[4] = z;
    retVoid(ctx);
}
} // namespace fn_001e0250

// ===== 0x1E02A8 GetMatrices_1E02A8 (was 001e02a8_GetMatrices_1E02A8.cpp) =====
// 0x1E02A8 GetMatrices_1E02A8(obj): returns the matrix block at obj + *0x33E6D4 + 0x10, making it first for
// objects of kind 5 or 6 (0x280B80(obj)): 0x80 bytes from the allocator *0x7310D0(0x80, 0x40000), two 4x4
// identity matrices with the flags 0x20003 added to their +0xC words, handed to 0x2811C8(obj, block, 0) (kind 5)
// or 0x2811C8(obj, block, block + 0x40) (kind 6). Other kinds, or no memory: 0.
#include "ps2x_decomp.h"
namespace fn_001e02a8 {
PS2X_DECOMP(0x1E02A8, GetMatrices_1E02A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t kOff = 0x33E6D4u;
    const uint32_t have = g.ld32(obj + g.ld32(kOff) + 0x10u);
    if (have != 0)
    {
        setReg(ctx, 3, 0x340000u);
        ret(ctx, have);
        return;
    }
    const uint32_t kind = call(rdram, ctx, runtime, 0x280B80u, {obj, 0});
    const uint32_t mode = kind == 6u ? 2u : kind == 5u ? 1u : 0u;
    if (mode == 0)
    {
        setReg(ctx, 3, 0x730000u);
        ret(ctx, 0);
        return;
    }
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {0x80u, 0x40000u});
    if (block == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(obj + g.ld32(kOff) + 0x10u, block);
    for (uint32_t m = 0; m < 2; ++m)
    {
        const uint32_t mat = block + m * 0x40u;
        const uint32_t flags = g.ld32(mat + 0xCu) | 0x20003u;
        g.stf(mat + 0x28u, 1.0f);
        g.stf(mat + 0x14u, 1.0f);
        if (m == 0)
            g.st32(mat + 0xCu, flags);
        g.stf(mat, 1.0f);
        static const uint8_t kZero[9] = {0x10, 0x08, 0x04, 0x24, 0x20, 0x18, 0x38, 0x34, 0x30};
        for (uint8_t z : kZero)
            g.stf(mat + z, 0.0f);
        if (m == 1)
            g.st32(mat + 0xCu, g.ld32(mat + 0xCu) | 0x20003u);
    }
    ctx->f[0] = 0.0f;
    ctx->f[1] = 1.0f;
    call(rdram, ctx, runtime, 0x2811C8u, {obj, block, mode == 1u ? 0u : block + 0x40u});
    setReg(ctx, 3, obj + g.ld32(kOff));
    ret(ctx, g.ld32(obj + g.ld32(kOff) + 0x10u));
}
} // namespace fn_001e02a8

// ===== 0x1E0438 GetAtBase33E6D4 (was 001e0438_GetAtBase33E6D4.cpp) =====
// 0x1E0438 GetAtBase33E6D4(value): the word at off + the base held at 0x33E6D4.
#include "ps2x_decomp.h"
namespace fn_001e0438 {
PS2X_DECOMP(0x1E0438, GetAtBase33E6D4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, g.ld32(value + g.ld32(0x33E6D4u)));
}
} // namespace fn_001e0438

// ===== 0x1E0450 GetAtBase33E6D4Plus4 (was 001e0450_GetAtBase33E6D4Plus4.cpp) =====
// 0x1E0450 GetAtBase33E6D4Plus4(value): the word at off + 4 + the base held at 0x33E6D4.
#include "ps2x_decomp.h"
namespace fn_001e0450 {
PS2X_DECOMP(0x1E0450, GetAtBase33E6D4Plus4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, g.ld32(value + g.ld32(0x33E6D4u) + 4));
}
} // namespace fn_001e0450
