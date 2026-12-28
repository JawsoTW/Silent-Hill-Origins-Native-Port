// Hand-written game functions 0x1DA108 to 0x1DD138 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1DA108 Call200430
//   0x1DA130 Nop_1DA130
//   0x1DA138 DoNothing_1DA138
//   0x1DA140 CreateHandler6A1A48
//   0x1DA228 Dtor6A1B38FreeBlock
//   0x1DA278 AttachNamed1DA278
//   0x1DA310 CreateKeyObject_1DA310
//   0x1DA448 NewNamedNode6A1B38
//   0x1DA4D8 NewPool1DA4D8
//   0x1DA578 Call1D9F88On
//   0x1DA598 Call1D9F88Off
//   0x1DA5B8 Bilinear64_33A640
//   0x1DA6C0 ReadEvents_1DA6C0
//   0x1DA7C8 Destroy1DA7C8
//   0x1DA868 SetFlag4At2
//   0x1DA8A0 MakeMaterial_1DA8A0
//   0x1DA998 ScaleAspect_225158
//   0x1DAA58 Call226348IfListEmpty90
//   0x1DAA88 CopyBounds226528
//   0x1DAB38 Destroy1DAB38
//   0x1DABC8 DestroyAndClear1DABC8
//   0x1DAC68 ForEachChunk1FC700
//   0x1DAD00 BuildLinkTable_1DAD00
//   0x1DB0B0 CollectDrawn_1DB0B0
//   0x1DB240 FreeLists_1DB240
//   0x1DB3E0 RebindSlot_1DB3E0
//   0x1DB638 ApplyAnimation_1DB638
//   0x1DB878 Call255168With1DBF78
//   0x1DB8F0 ForEachItemAt_1DB8F0
//   0x1DB920 Call255168Float_1DB8F0
//   0x1DB948 ForEachItem276498_34
//   0x1DB9E8 Call1DBA48WithFloatAt
//   0x1DBA18 Call255168Float_1DB9E8
//   0x1DBA48 ForEachItem276498_30
//   0x1DBAE8 Call1DBB50WithFloatAt
//   0x1DBB20 Call255168Float_1DBAE8
//   0x1DBB50 Animate_1DBB50
//   0x1DBC40 Call1DBCE8WithFloatAt
//   0x1DBC78 Call255168WithClampedScale
//   0x1DBCE8 Update_1DBCE8
//   0x1DBDD8 Call255168Float_1DBFB8
//   0x1DBE08 ForEachItem275930_34
//   0x1DBEA8 Call255168Float_1DBFF0
//   0x1DBED8 ForEachItem275930_30
//   0x1DBF78 Call1DB3E0WithVec
//   0x1DBFB8 Call1DBE08WithFloatAt
//   0x1DBFF0 Call1DBED8WithFloatAt
//   0x1DC028 PickDrawFn33E664
//   0x1DC110 CopyPluginData_1DC110
//   0x1DC240 UpdateAnimatedNode_1DC240
//   0x1DC350 UpdateAnimatedNodeB_1DC350
//   0x1DC470 DrawAnimatedNode_1DC470
//   0x1DC588 UpdateByMode_33E664
//   0x1DC6E8 DrawAllEffects_1DC6E8
//   0x1DC868 DrawWithBlend_1DC868
//   0x1DC9E8 SetSlot33E664State
//   0x1DCAB8 SortByDepth_1DCAB8
//   0x1DCC38 GetEntry14
//   0x1DCC58 TakeSlotField1C
//   0x1DCC80 PushFreeSlot33E668
//   0x1DCCA8 SetSlotField14IfEmpty
//   0x1DCCD8 FlagIfAtBase_1DCCD8
//   0x1DCD18 CountSlot1E0450
//   0x1DCD98 ToggleRenderState20
//   0x1DCE30 ReturnSelf_1DCE30
//   0x1DCE38 SetHandler48To1DCC80
//   0x1DCE70 StartSlotMode2
//   0x1DCEC0 StartSlotMode3
//   0x1DCF10 StartSlotMode4
//   0x1DCF60 RunSlotHook33E670
//   0x1DCFD0 ClearGlobal33E668
//   0x1DCFE0 RegisterPluginA06
//   0x1DD078 Call2314C0Kind2
//   0x1DD0A0 BeginDraw33E664
//   0x1DD138 BeginDraw33E664_2

// ===== 0x1DA108 Call200430 (was 001da108_Call200430.cpp) =====
// 0x1DA108 Call200430(...): passes its arguments on to 0x200430.
#include "ps2x_decomp.h"
namespace fn_001da108 {
PS2X_DECOMP(0x1DA108, Call200430, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x200430u);
    retVoid(ctx);
}
} // namespace fn_001da108

// ===== 0x1DA130 Nop_1DA130 (was 001da130_Nop_1DA130.cpp) =====
// 0x1DA130 Nop_1DA130(): does nothing (an empty function; the two instructions before it are dead).
#include "ps2x_decomp.h"
namespace fn_001da130 {
PS2X_DECOMP(0x1DA130, Nop_1DA130, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001da130

// ===== 0x1DA138 DoNothing_1DA138 (was 001da138_DoNothing_1DA138.cpp) =====
// 0x1DA138 DoNothing_1DA138(): an empty function (jr ra; nop) that a vtable points at. Leaves every register as it is.
#include "ps2x_decomp.h"
namespace fn_001da138 {
PS2X_DECOMP(0x1DA138, DoNothing_1DA138, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    retVoid(ctx);
}
} // namespace fn_001da138

// ===== 0x1DA140 CreateHandler6A1A48 (was 001da140_CreateHandler6A1A48.cpp) =====
// 0x1DA140 CreateHandler6A1A48(a0, a1, name, a3, t0, t1, t2): when the engine's name test (the function in the word
// at 0x7310B0, called with (name, 0x6A1A48)) gives non-zero, passes all seven arguments on to 0x200C70 and returns its
// result; otherwise builds a temporary handler on the stack (+0..+0xC = 0, table +0x10 = 0x6A1AF8), returns
// 0x1DA448(&it, t0, t1) and then sets its table to 0x69AC60. 0xA0-byte frame: return address at +0x20, s6..s0 at
// +0x30..+0x90.
#include "ps2x_decomp.h"
namespace fn_001da140 {
PS2X_DECOMP(0x1DA140, CreateHandler6A1A48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint64_t a[7];
    for (int i = 0; i < 7; ++i)
        a[i] = reg64(ctx, 4 + i);
    Frame f(ctx, 0xA0);
    uint64_t s[14];
    std::memcpy(s, &ctx->r[16], 112);
    for (int i = 0; i < 7; ++i)
    {
        g.st64(f.at(0x90u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x98u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x20), reg64(ctx, 31));
    // s0 = name, s1 = a3, s2 = t0, s3 = t2, s4 = t1, s5 = a0, s6 = a1
    setReg64(ctx, 16, a[2]);
    setReg64(ctx, 17, a[3]);
    setReg64(ctx, 18, a[4]);
    setReg64(ctx, 19, a[6]);
    setReg64(ctx, 20, a[5]);
    setReg64(ctx, 21, a[0]);
    setReg64(ctx, 22, a[1]);
    setReg(ctx, 3, 0x730000u);
    const uint32_t test = g.ld32(0x7310B0u);
    setReg(ctx, 2, test);
    setReg64(ctx, 4, a[2]);
    setReg(ctx, 5, 0x6A1A48u);
    call(rdram, ctx, runtime, test);
    if (reg64(ctx, 2) != 0)
    {
        for (int i = 0; i < 7; ++i)
            setReg64(ctx, 4 + i, a[i]);
        call(rdram, ctx, runtime, 0x200C70u);
    }
    else
    {
        setReg64(ctx, 4, a[0]);
        g.st32(f.at(0x10), 0x6A1AF8u);
        for (uint32_t off = 0; off < 0x10u; off += 4)
            g.st32(f.at(off), 0);
        setReg(ctx, 2, 0x6A1AF8u);
        setReg(ctx, 4, f.at(0));
        setReg64(ctx, 5, a[4]);
        setReg64(ctx, 6, a[5]);
        call(rdram, ctx, runtime, 0x1DA448u);
        g.st32(f.at(0x10), 0x69AC60u);
    }
    std::memcpy(&ctx->r[16], s, 112);
    retVoid(ctx);
}
} // namespace fn_001da140

// ===== 0x1DA228 Dtor6A1B38FreeBlock (was 001da228_Dtor6A1B38FreeBlock.cpp) =====
// 0x1DA228 Dtor6A1B38FreeBlock(obj, ...): obj+0x3C = 0x6A1B38 (a table); with size = word obj+0x24: the word at
// (word obj+0x38)+0xC -= size and the total at 0x5C0160 -= size; then 0x201658(obj, ...) (a2 = size, a3 = obj+0x38's
// word, t0 = 0x5C0000, as the game leaves them).
#include "ps2x_decomp.h"
namespace fn_001da228 {
PS2X_DECOMP(0x1DA228, Dtor6A1B38FreeBlock, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x3Cu, 0x6A1B38u);
    const uint32_t owner = g.ld32(obj + 0x38u);
    const uint32_t size = g.ld32(obj + 0x24u);
    const uint32_t used = g.ld32(owner + 0xCu) - size;
    g.st32(owner + 0xCu, used);
    const uint32_t total = g.ld32(0x5C0160u) - size;
    g.st32(0x5C0160u, total);
    setReg(ctx, 2, total);
    setReg(ctx, 3, used);
    setReg(ctx, 6, size);
    setReg(ctx, 7, owner);
    setReg(ctx, 8, 0x5C0000u);
    call(rdram, ctx, runtime, 0x201658u);
    retVoid(ctx);
}
} // namespace fn_001da228

// ===== 0x1DA278 AttachNamed1DA278 (was 001da278_AttachNamed1DA278.cpp) =====
// 0x1DA278 AttachNamed1DA278(obj, name): v = 0x1D9908(obj, name); with the context at obj+0x40 made current
// (0x10ADB8(it)), r = 0x2DC828(0, name, v, 0, 0, 0); 0x10ADB8(0); 0x107A18(0x6A1A70, obj+0x40 word); the function in
// the word at 0x7310D4 (RwEngineInstance) with 0; obj+0x18 = r. Returns r (whole register).
#include "ps2x_decomp.h"
namespace fn_001da278 {
PS2X_DECOMP(0x1DA278, AttachNamed1DA278, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1D9908u);
    const uint64_t v = reg64(ctx, 2);
    call(rdram, ctx, runtime, 0x10ADB8u, {g.ld32(obj + 0x40u)});
    setReg(ctx, 4, 0);
    setReg64(ctx, 5, name);
    setReg64(ctx, 6, v);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0);
    setReg(ctx, 9, 0);
    call(rdram, ctx, runtime, 0x2DC828u);
    const uint64_t r = reg64(ctx, 2);
    call(rdram, ctx, runtime, 0x10ADB8u, {0u});
    call(rdram, ctx, runtime, 0x107A18u, {0x6A1A70u, g.ld32(obj + 0x40u)});
    const uint32_t fn = g.ld32(0x7310D4u);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0u});
    g.st32(obj + 0x18u, static_cast<uint32_t>(r));
    setReg64(ctx, 2, r);
    retVoid(ctx);
}
} // namespace fn_001da278

// ===== 0x1DA310 CreateKeyObject_1DA310 (was 001da310_CreateKeyObject_1DA310.cpp) =====
// 0x1DA310 CreateKeyObject(a0, a1, a2, owner a3): makes a 0x50-byte key object (alloc 0x2023C0 with 2, then
// InitKeyObj_5C0168 0x2015C8) with +0x3C = 0x6A1B88, +0x18 = 0 and +0x40 = a copy of the current name
// (Global5C0294_206020, DuplicateString 0x206D58). With no name, or a name equal to the string at 0x6A1A90 or
// 0x6A1AA0, +0x48 = 0 and it is attached to the owner (AttachNamed1DA278), the answer going into the slots
// (AddToSlots_6F89E0 0x1D94D0). Otherwise +0x48 = the owner's value (GetValueByKind 0x206100 with 2, zero-extended)
// and it joins the pooled list (ListAddPooled6F8CB0 0x1D9948). Returns the object.
#include "ps2x_decomp.h"
namespace fn_001da310 {
PS2X_DECOMP(0x1DA310, CreateKeyObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t owner = reg64(ctx, 7);
    const Frame frame(ctx, 0x40);
    const int saves[4][2] = {{17, 0x20}, {16, 0x30}, {18, 0x10}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    setReg64(ctx, 17, owner);

    const uint64_t name = callAt(0x206020u); // Global5C0294_206020
    setReg64(ctx, 16, name);
    bool named = name == 0;
    if (!named)
    {
        setReg64(ctx, 4, name);
        setReg(ctx, 5, 0x6A1A90u);
        named = callAt(0x31287Cu) == 0; // strcmp
    }
    if (!named)
    {
        setReg64(ctx, 4, name);
        setReg(ctx, 5, 0x6A1AA0u);
        named = callAt(0x31287Cu) == 0; // strcmp
    }
    setReg(ctx, 5, 2u);

    uint32_t object;
    if (named)
    {
        setReg(ctx, 4, 0x50u);
        object = static_cast<uint32_t>(callAt(0x2023C0u)); // alloc(0x50, 2)
        setReg64(ctx, 16, reg64(ctx, 2));
        setReg(ctx, 4, object);
        callAt(0x2015C8u); // InitKeyObj_5C0168
        g.st32(object + 0x18u, 0u);
        g.stu64(object + 0x48u, 0u);
        setReg(ctx, 3, 0x6A1B88u);
        g.st32(object + 0x3Cu, 0x6A1B88u);
        setReg64(ctx, 4, callAt(0x206020u)); // Global5C0294_206020
        setReg(ctx, 5, 0u);
        g.st32(object + 0x40u, static_cast<uint32_t>(callAt(0x206D58u))); // DuplicateString
        setReg64(ctx, 5, owner);
        setReg(ctx, 4, object);
        const uint64_t slot = callAt(0x1DA278u); // AttachNamed1DA278
        if (slot != 0)
        {
            setReg64(ctx, 4, slot);
            callAt(0x1D94D0u); // AddToSlots_6F89E0
        }
    }
    else
    {
        setReg64(ctx, 4, owner);
        const uint64_t value = callAt(0x206100u); // GetValueByKind
        setReg(ctx, 5, 2u);
        setReg(ctx, 4, 0x50u);
        setReg64(ctx, 17, value);
        object = static_cast<uint32_t>(callAt(0x2023C0u)); // alloc(0x50, 2)
        setReg64(ctx, 16, reg64(ctx, 2));
        const uint64_t current = callAt(0x206020u); // Global5C0294_206020
        setReg64(ctx, 18, current);
        const uint64_t value32 = value & 0xFFFFFFFFull;
        setReg64(ctx, 17, value32);
        setReg(ctx, 4, object);
        callAt(0x2015C8u); // InitKeyObj_5C0168
        setReg(ctx, 3, 0x6A1B88u);
        setReg64(ctx, 4, current);
        setReg(ctx, 5, 0u);
        g.st32(object + 0x3Cu, 0x6A1B88u);
        g.stu64(object + 0x48u, value32);
        g.st32(object + 0x18u, 0u);
        g.st32(object + 0x40u, static_cast<uint32_t>(callAt(0x206D58u))); // DuplicateString
        setReg(ctx, 4, object);
        callAt(0x1D9948u); // ListAddPooled6F8CB0
    }
    setReg64(ctx, 2, reg64(ctx, 16));
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    retVoid(ctx);
}
} // namespace fn_001da310

// ===== 0x1DA448 NewNamedNode6A1B38 (was 001da448_NewNamedNode6A1B38.cpp) =====
// 0x1DA448 NewNamedNode6A1B38(unused, name, extra): m = 0x2023C0(0x40, 2) (a new 0x40-byte object), 0x2015C8(m) (its
// constructor), m+0x3C = 0x6A1B38 (its table); r = 0x2DC828(0, name, 0, 0, 0, extra); if r is set, 0x1D94D0(r);
// m+0x18 = r. Returns m (whole register).
#include "ps2x_decomp.h"
namespace fn_001da448 {
PS2X_DECOMP(0x1DA448, NewNamedNode6A1B38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t name = reg64(ctx, 5), extra = reg64(ctx, 6);
    call(rdram, ctx, runtime, 0x2023C0u, {0x40u, 2u});
    const uint64_t m64 = reg64(ctx, 2);
    const uint32_t m = static_cast<uint32_t>(m64);
    setReg64(ctx, 4, m64);
    call(rdram, ctx, runtime, 0x2015C8u);
    setReg(ctx, 3, 0x6A1B38u);
    g.st32(m + 0x3Cu, 0x6A1B38u);
    setReg(ctx, 4, 0);
    setReg64(ctx, 5, name);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0);
    setReg64(ctx, 9, extra);
    call(rdram, ctx, runtime, 0x2DC828u);
    const uint64_t r = reg64(ctx, 2);
    if (r != 0)
    {
        setReg64(ctx, 4, r);
        call(rdram, ctx, runtime, 0x1D94D0u);
    }
    g.st32(m + 0x18u, static_cast<uint32_t>(r));
    setReg64(ctx, 2, m64);
    retVoid(ctx);
}
} // namespace fn_001da448

// ===== 0x1DA4D8 NewPool1DA4D8 (was 001da4d8_NewPool1DA4D8.cpp) =====
// 0x1DA4D8 NewPool1DA4D8(size): mem = 0x1095F0(size, &count) with count = 20 on the stack (0x30-byte frame: return
// address at +0x10, s0 at +0x20); the call gives back how many items it made room for. Unless that is 1, items 1..
// count-1 become a free list (each item's first word points at the next, the last is 0) whose head is kept in the
// table at 0x338290, entry (size + 7) / 8 - 1. Returns mem (item 0, whole register).
#include "ps2x_decomp.h"
namespace fn_001da4d8 {
PS2X_DECOMP(0x1DA4D8, NewPool1DA4D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t size = arg(ctx, 0);
    Frame f(ctx, 0x30);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x20), s0[0]);
    g.st64(f.at(0x28), s0[1]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.st32(f.at(0), 0x14u);
    setReg(ctx, 2, 0x14u);
    setReg(ctx, 5, f.at(0));
    call(rdram, ctx, runtime, 0x1095F0u);
    const uint64_t mem64 = reg64(ctx, 2);
    const uint32_t mem = static_cast<uint32_t>(mem64);
    const uint32_t count = g.ld32(f.at(0));
    if (count != 1u)
    {
        uint32_t item = mem + size;
        g.st32(0x338290u + ((((size + 7u) >> 3) - 1u) << 2), item);
        if (count - 1u != 1u)
        {
            uint32_t i = 1;
            do
            {
                g.st32(item, item + size);
                ++i;
                item += size;
            } while (g.ld32(f.at(0)) - 1u != i);
        }
        g.st32(item, 0);
    }
    setReg64(ctx, 2, mem64);
    retVoid(ctx);
}
} // namespace fn_001da4d8

// ===== 0x1DA578 Call1D9F88On (was 001da578_Call1D9F88On.cpp) =====
// 0x1DA578 Call1D9F88On(): 0x1D9F88(1, 0xFFFF).
#include "ps2x_decomp.h"
namespace fn_001da578 {
PS2X_DECOMP(0x1DA578, Call1D9F88On, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D9F88u, {1u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001da578

// ===== 0x1DA598 Call1D9F88Off (was 001da598_Call1D9F88Off.cpp) =====
// 0x1DA598 Call1D9F88Off(): 0x1D9F88(0, 0xFFFF).
#include "ps2x_decomp.h"
namespace fn_001da598 {
PS2X_DECOMP(0x1DA598, Call1D9F88Off, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D9F88u, {0u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001da598

// ===== 0x1DA5B8 Bilinear64_33A640 (was 001da5b8_Bilinear64_33A640.cpp) =====
// 0x1DA5B8 Bilinear64_33A640(x f12, y f13): bilinear sample of the 64 x 64 float table at 0x33A640 ([x][y], rows of
// 0x100 bytes, wrapping at 64): cells from the truncated x / y, weights x - 0x26C4A8(x) and y - 0x26C4A8(y).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001da5b8 {
PS2X_DECOMP(0x1DA5B8, Bilinear64_33A640, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTable = 0x33A640u;
    const float x = ctx->f[12], y = ctx->f[13];
    const uint32_t y0 = static_cast<uint32_t>(cvtWS(y)) & 0x3Fu, x0 = static_cast<uint32_t>(cvtWS(x)) & 0x3Fu;
    const uint32_t y1 = (y0 + 1u) & 0x3Fu, x1 = (x0 + 1u) & 0x3Fu;
    ctx->f[0] = asFloat(static_cast<uint32_t>(cvtWS(x)));
    call(rdram, ctx, runtime, 0x26C4A8u);
    const float fx = FPU_SUB_S(x, ctx->f[0]);
    ctx->f[12] = y;
    call(rdram, ctx, runtime, 0x26C4A8u);
    const float fy = FPU_SUB_S(y, ctx->f[0]);
    const float t00 = g.ldf(kTable + (x0 << 8) + (y0 << 2)), t01 = g.ldf(kTable + (x0 << 8) + (y1 << 2));
    const float t10 = g.ldf(kTable + (x1 << 8) + (y0 << 2)), t11 = g.ldf(kTable + (x1 << 8) + (y1 << 2));
    const float a = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(t10, t00), fx), t00);
    const float b = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(t11, t01), fx), t01);
    ctx->f[3] = t00;
    ctx->f[2] = t01;
    ctx->f[1] = a;
    ctx->f[0] = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(b, a), fy), a);
    setReg(ctx, 3, kTable + (x1 << 8) + (y1 << 2));
    setReg(ctx, 2, 0x33A640u);
    retVoid(ctx);
}
} // namespace fn_001da5b8

// ===== 0x1DA6C0 ReadEvents_1DA6C0 (was 001da6c0_ReadEvents_1DA6C0.cpp) =====
// 0x1DA6C0 ReadEvents_1DA6C0(obj, src): a reader opened by 0x1FC700(&cursor, src, *0x701A68) walks records {size,
// type, value} until a size of 0, each step by 0x1FC320(&cursor, 1): type 1 passes the record to 0x1FE580(obj+4,
// record) when obj+4 is set; type 4 clears bit 2 of the byte at obj+2 when value is set, otherwise sets it.
#include "ps2x_decomp.h"
namespace fn_001da6c0 {
PS2X_DECOMP(0x1DA6C0, ReadEvents_1DA6C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x60);
    uint64_t q[8];
    std::memcpy(q, &ctx->r[16], 64);
    g.st64(f.at(0x50u), q[0]); // the prologue's saves, which the callees see next to the cursor
    g.st64(f.at(0x58u), q[1]);
    g.st64(f.at(0x40u), q[2]);
    g.st64(f.at(0x48u), q[3]);
    g.st64(f.at(0x30u), q[4]);
    g.st64(f.at(0x38u), q[5]);
    g.st64(f.at(0x20u), q[6]);
    g.st64(f.at(0x28u), q[7]);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    const uint32_t cursor = f.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, arg(ctx, 1), g.ld32(0x701A68u)});
    setReg(ctx, 3, g.ld32(cursor));
    setReg(ctx, 2, g.ld32(g.ld32(cursor)));
    if (g.ld32(g.ld32(cursor)) == 0)
    {
        retVoid(ctx);
        return;
    }
    do
    {
        const uint32_t rec = g.ld32(cursor);
        const uint32_t type = g.ld32(rec + 4u);
        setReg(ctx, 5, rec);
        if (type == 1)
        {
            const uint32_t target = g.ld32(obj + 4u);
            if (target != 0)
                call(rdram, ctx, runtime, 0x1FE580u, {target, rec});
        }
        else if (type == 4)
        {
            const uint8_t bits = g.ld8(obj + 2u);
            setReg(ctx, 2, g.ld32(rec + 8u));
            g.st8(obj + 2u, g.ld32(rec + 8u) != 0 ? static_cast<uint8_t>(bits & ~4u) : static_cast<uint8_t>(bits | 4u));
        }
        const uint32_t at = g.ld32(cursor);
        g.st32(cursor, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        setReg(ctx, 2, g.ld32(cursor));
        setReg(ctx, 3, g.ld32(g.ld32(cursor)));
        setReg(ctx, 5, g.ld32(cursor));
    } while (g.ld32(g.ld32(cursor)) != 0);
    retVoid(ctx);
}
} // namespace fn_001da6c0

// ===== 0x1DA7C8 Destroy1DA7C8 (was 001da7c8_Destroy1DA7C8.cpp) =====
// 0x1DA7C8 Destroy1DA7C8(obj): with p = obj+4: if p is set, 0x2266F0(p, 0x1DAA88 (a callback), 0), 0x226668(p) when
// its word at +4 is set, 0x255FC0(obj, 0) and 0x1DAA58(p). If obj+0x3C is set, 0x2558B8(it, obj). Then if r =
// 0x25E558(obj) is set, 0x25E4F8(r, obj); then 0x2554D0(obj).
#include "ps2x_decomp.h"
namespace fn_001da7c8 {
PS2X_DECOMP(0x1DA7C8, Destroy1DA7C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    const uint32_t p = g.ld32(obj + 4u);
    setReg(ctx, 5, 0x1E0000u);
    if (p != 0)
    {
        call(rdram, ctx, runtime, 0x2266F0u, {p, 0x1DAA88u, 0u});
        const uint32_t w = g.ld32(p + 4u);
        setReg(ctx, 3, w);
        if (w != 0)
            call(rdram, ctx, runtime, 0x226668u, {p});
        setReg64(ctx, 4, obj64);
        setReg(ctx, 5, 0);
        call(rdram, ctx, runtime, 0x255FC0u);
        call(rdram, ctx, runtime, 0x1DAA58u, {p});
    }
    const uint32_t link = g.ld32(obj + 0x3Cu);
    setReg(ctx, 4, link);
    if (link != 0)
    {
        setReg64(ctx, 5, obj64);
        call(rdram, ctx, runtime, 0x2558B8u);
    }
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, 0x25E558u);
    const uint64_t r = reg64(ctx, 2);
    setReg64(ctx, 4, r);
    if (r != 0)
    {
        setReg64(ctx, 5, obj64);
        call(rdram, ctx, runtime, 0x25E4F8u);
    }
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, 0x2554D0u);
    retVoid(ctx);
}
} // namespace fn_001da7c8

// ===== 0x1DA868 SetFlag4At2 (was 001da868_SetFlag4At2.cpp) =====
// 0x1DA868 SetFlag4At2(p, on): sets (on not 0) or clears bit 2 of the byte at p+2. v0 is left as 0xFFFFFFFB (the
// mask) when clearing, as in the game.
#include "ps2x_decomp.h"
namespace fn_001da868 {
PS2X_DECOMP(0x1DA868, SetFlag4At2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    const uint8_t b = g.ld8(p + 2u);
    if (reg64(ctx, 5) != 0)
    {
        g.st8(p + 2u, static_cast<uint8_t>(b | 4u));
        retVoid(ctx);
        return;
    }
    g.st8(p + 2u, static_cast<uint8_t>(b & ~4u));
    ret(ctx, 0xFFFFFFFBu);
}
} // namespace fn_001da868

// ===== 0x1DA8A0 MakeMaterial_1DA8A0 (was 001da8a0_MakeMaterial_1DA8A0.cpp) =====
// 0x1DA8A0 MakeMaterial_1DA8A0(a, b, c): m = 0x225270(); m+0x60 = 0x2286C0(a, b, 0, 2), m+0x64 = 0x2286C0(a, b, c,
// 1); t = 0x226248() goes through 0x226810(t) and 0x22B5A8(m, t); 0x2250D8(m, 1), 0x224EF0(m, 1.0f),
// 0x224F30(m, 5000.0f); with b set, 0x1DA998(0, m, f12 = 0x26C680(0.5236f), f13 = 0). Returns m.
#include "ps2x_decomp.h"
namespace fn_001da8a0 {
PS2X_DECOMP(0x1DA8A0, MakeMaterial_1DA8A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2);
    const uint64_t b64 = reg64(ctx, 5);
    const uint32_t m = call(rdram, ctx, runtime, 0x225270u, {});
    const uint32_t first = call(rdram, ctx, runtime, 0x2286C0u, {a, b, 0, 2});
    setReg(ctx, 4, a);
    setReg(ctx, 5, b);
    setReg(ctx, 6, c);
    setReg(ctx, 7, 1);
    g.st32(m + 0x60u, first);
    const uint32_t second = call(rdram, ctx, runtime, 0x2286C0u, {});
    g.st32(m + 0x64u, second);
    const uint32_t t = call(rdram, ctx, runtime, 0x226248u, {});
    call(rdram, ctx, runtime, 0x226810u, {t});
    call(rdram, ctx, runtime, 0x22B5A8u, {m, t});
    call(rdram, ctx, runtime, 0x2250D8u, {m, 1});
    ctx->f[12] = 1.0f;
    call(rdram, ctx, runtime, 0x224EF0u, {m});
    ctx->f[12] = 5000.0f;
    call(rdram, ctx, runtime, 0x224F30u, {m});
    if (b64 != 0)
    {
        ctx->f[12] = asFloat(0x3F060A92u);
        call(rdram, ctx, runtime, 0x26C680u, {});
        ctx->f[13] = 0.0f;
        ctx->f[12] = ctx->f[0];
        call(rdram, ctx, runtime, 0x1DA998u, {0, m});
    }
    ret(ctx, m);
}
} // namespace fn_001da8a0

// ===== 0x1DA998 ScaleAspect_225158 (was 001da998_ScaleAspect_225158.cpp) =====
// 0x1DA998 ScaleAspect_225158(wide, out, x f12, t f13): w = wide ? x * 1.3333330 : x * ((t + 1) * 0.5 / 3 + 1);
// h = w / (wide ? 1.7777778 : 1.3333334); when both are above 0, 0x225158(out, &{w, h}) with the pair on the stack.
// (0x20-byte frame: {w, h} at +0, return address +0x10.)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001da998 {
PS2X_DECOMP(0x1DA998, ScaleAspect_225158, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    auto bitsf = [](uint32_t b) { float v; std::memcpy(&v, &b, 4); return v; };
    const uint64_t wide = reg64(ctx, 4), out = reg64(ctx, 5);
    const float x = ctx->f[12];
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.stf(f.at(0), x);
    g.st32(f.at(4), 0);
    float w, aspect;
    if (wide != 0)
    {
        aspect = bitsf(0x3FE38E39u);
        w = FPU_MUL_S(x, bitsf(0x3FAAAAA8u));
    }
    else
    {
        const float k = FPU_ADD_S(FPU_MUL_S(FPU_MUL_S(FPU_ADD_S(ctx->f[13], 1.0f), 0.5f), bitsf(0x3EAAAAABu)), 1.0f);
        ctx->f[1] = 0.5f;
        ctx->f[2] = bitsf(0x3EAAAAABu);
        aspect = bitsf(0x3FAAAAABu);
        w = FPU_MUL_S(x, k);
    }
    g.stf(f.at(0), w);
    w = g.ldf(f.at(0));
    const float h = FPU_DIV_S(w, aspect);
    ctx->f[0] = w;
    ctx->f[1] = h;
    ctx->f[2] = 0.0f;
    ctx->f[3] = aspect;
    g.stf(f.at(4), h);
    if (!FPU_C_OLT_S(0.0f, w))
        return retVoid(ctx);
    setReg64(ctx, 4, out);
    if (!FPU_C_OLT_S(0.0f, h))
        return retVoid(ctx);
    setReg(ctx, 5, f.at(0));
    call(rdram, ctx, runtime, 0x225158u);
    retVoid(ctx);
}
} // namespace fn_001da998

// ===== 0x1DAA58 Call226348IfListEmpty90 (was 001daa58_Call226348IfListEmpty90.cpp) =====
// 0x1DAA58 Call226348IfListEmpty90(obj, ...): if the list at obj+0x90 is empty (its head points back at itself):
// 0x226348(obj, ...) and returns 1; else returns 0.
#include "ps2x_decomp.h"
namespace fn_001daa58 {
PS2X_DECOMP(0x1DAA58, Call226348IfListEmpty90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t head = g.ld32(obj + 0x90u);
    setReg(ctx, 3, head);
    setReg(ctx, 2, 0);
    if (head != obj + 0x90u)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x226348u);
    ret(ctx, 1);
}
} // namespace fn_001daa58

// ===== 0x1DAA88 CopyBounds226528 (was 001daa88_CopyBounds226528.cpp) =====
// 0x1DAA88 CopyBounds226528(obj): copies the 0x40 bytes at 0x226528(obj) to obj+0x10 (8 bytes at a time, any
// alignment, in two groups of four loads then four stores), then 0x226668(obj). Returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001daa88 {
PS2X_DECOMP(0x1DAA88, CopyBounds226528, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    call(rdram, ctx, runtime, 0x226528u);
    const uint32_t src = reg(ctx, 2);
    uint64_t part[4] = {};
    for (uint32_t group = 0; group < 2; ++group)
    {
        for (uint32_t i = 0; i < 4; ++i)
            part[i] = g.ldu64(src + group * 0x20u + i * 8u);
        for (uint32_t i = 0; i < 4; ++i)
            g.stu64(obj + 0x10u + group * 0x20u + i * 8u, part[i]);
    }
    setReg64(ctx, 3, part[0]);
    setReg64(ctx, 5, part[1]);
    setReg64(ctx, 6, part[2]);
    setReg64(ctx, 7, part[3]);
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, 0x226668u);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
} // namespace fn_001daa88

// ===== 0x1DAB38 Destroy1DAB38 (was 001dab38_Destroy1DAB38.cpp) =====
// 0x1DAB38 Destroy1DAB38(obj): with p = obj+4: if p is set, 0x2266F0(p, 0x1DAA88 (a callback), 0), 0x226668(p) when
// its word at +4 is set, 0x22B5A8(obj, 0) and 0x1DAA58(p). Then if r = 0x25E8F8(obj) is set, 0x25E898(r, obj); then
// 0x2577D0(obj).
#include "ps2x_decomp.h"
namespace fn_001dab38 {
PS2X_DECOMP(0x1DAB38, Destroy1DAB38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    const uint32_t p = g.ld32(obj + 4u);
    setReg(ctx, 5, 0x1E0000u);
    if (p != 0)
    {
        call(rdram, ctx, runtime, 0x2266F0u, {p, 0x1DAA88u, 0u});
        const uint32_t w = g.ld32(p + 4u);
        setReg(ctx, 3, w);
        if (w != 0)
            call(rdram, ctx, runtime, 0x226668u, {p});
        setReg64(ctx, 4, obj64);
        setReg(ctx, 5, 0);
        call(rdram, ctx, runtime, 0x22B5A8u);
        call(rdram, ctx, runtime, 0x1DAA58u, {p});
    }
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, 0x25E8F8u);
    const uint64_t r = reg64(ctx, 2);
    setReg64(ctx, 4, r);
    if (r != 0)
    {
        setReg64(ctx, 5, obj64);
        call(rdram, ctx, runtime, 0x25E898u);
    }
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, 0x2577D0u);
    retVoid(ctx);
}
} // namespace fn_001dab38

// ===== 0x1DABC8 DestroyAndClear1DABC8 (was 001dabc8_DestroyAndClear1DABC8.cpp) =====
// 0x1DABC8 DestroyAndClear1DABC8(holder): 0x1DAB38's work for obj = *holder, then *holder = 0. With p = obj+4: if p
// is set, 0x2266F0(p, 0x1DAA88 (a callback), 0), 0x226668(p) when its word at +4 is set, 0x22B5A8(obj, 0) and
// 0x1DAA58(p). Then if r = 0x25E8F8(obj) is set, 0x25E898(r, obj); then 0x2577D0(obj).
#include "ps2x_decomp.h"
namespace fn_001dabc8 {
PS2X_DECOMP(0x1DABC8, DestroyAndClear1DABC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t holder = arg(ctx, 0);
    const uint32_t obj = g.ld32(holder);
    const uint64_t obj64 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(obj)));
    const uint32_t p = g.ld32(obj + 4u);
    setReg(ctx, 5, 0x1E0000u);
    if (p != 0)
    {
        call(rdram, ctx, runtime, 0x2266F0u, {p, 0x1DAA88u, 0u});
        const uint32_t w = g.ld32(p + 4u);
        setReg(ctx, 3, w);
        if (w != 0)
            call(rdram, ctx, runtime, 0x226668u, {p});
        setReg64(ctx, 4, obj64);
        setReg(ctx, 5, 0);
        call(rdram, ctx, runtime, 0x22B5A8u);
        call(rdram, ctx, runtime, 0x1DAA58u, {p});
    }
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, 0x25E8F8u);
    const uint64_t r = reg64(ctx, 2);
    setReg64(ctx, 4, r);
    if (r != 0)
    {
        setReg64(ctx, 5, obj64);
        call(rdram, ctx, runtime, 0x25E898u);
    }
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, 0x2577D0u);
    g.st32(holder, 0);
    retVoid(ctx);
}
} // namespace fn_001dabc8

// ===== 0x1DAC68 ForEachChunk1FC700 (was 001dac68_ForEachChunk1FC700.cpp) =====
// 0x1DAC68 ForEachChunk1FC700(obj, list): walks the records of an iterator on the stack (0x40-byte frame: return
// address at +0x10, s1 at +0x20, s0 at +0x30) opened by 0x1FC700(&it, list, word 0x701A68): while the record it
// points at has a non-zero size word, records of kind 1 (word at +4) are passed to 0x1FE580(obj+4 word, record) when
// obj+4 is set; then it moves on by the size and 0x1FC320(&it, 1).
#include "ps2x_decomp.h"
namespace fn_001dac68 {
PS2X_DECOMP(0x1DAC68, ForEachChunk1FC700, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x40);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t it = f.at(0);
    setReg(ctx, 6, g.ld32(0x701A68u));
    setReg(ctx, 4, it);
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(it)) == 0)
    {
        ret(ctx, 0);
        return;
    }
    do
    {
        const uint32_t rec = g.ld32(it);
        setReg(ctx, 5, rec);
        if (g.ld32(rec + 4u) == 1u)
        {
            const uint32_t target = g.ld32(obj + 4u);
            setReg(ctx, 4, target);
            if (target != 0)
                call(rdram, ctx, runtime, 0x1FE580u);
        }
        const uint32_t cur = g.ld32(it);
        g.st32(it, cur + g.ld32(cur));
        call(rdram, ctx, runtime, 0x1FC320u, {it, 1u});
        setReg(ctx, 5, g.ld32(it));
    } while (g.ld32(g.ld32(it)) != 0);
    ret(ctx, g.ld32(it));
}
} // namespace fn_001dac68

// ===== 0x1DAD00 BuildLinkTable_1DAD00 (was 001dad00_BuildLinkTable_1DAD00.cpp) =====
// 0x1DAD00 BuildLinkTable_1DAD00(obj): counts the members of the list at obj +0x18 (array +0x20, count +0x24) that
// pass 0x2EF700(member, 0) (A) and those for which 0x1E0468(member) is not negative (B). With neither it returns 0.
// Otherwise it allocates one block (0x44 header + 16 bytes per A and per B member) through the allocator at
// *0x7310D0, and with A members an extra A * 8-byte block (cleared by 0x3124F4; if that fails the main block is freed
// through *0x7310D4 and it returns 0). The header gets the counts (+0, +4), its arrays carved from the block: three
// A-sized ones (+0x8, +0xC, +0x10), three B-sized ones (+0x14, +0x18, +0x1C), +0x20, the extra block and its second
// half (+0x24, +0x28), +0x2C, with +0x30 .. +0x40 cleared (an empty side has its pointers set to 0), then every
// array entry cleared, the table filled by 0x1DB0B0(obj, table), and returns the table.
// The function list runs this entry on into the next functions; only this first function is written here.
// a2 / a3 / t0 / t1 as the last clearing loop leaves them
#include "ps2x_decomp.h"
namespace fn_001dad00 {
PS2X_DECOMP(0x1DAD00, BuildLinkTable_1DAD00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0xA0);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        const uint32_t slots[8] = {0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x10u), q[16]);
        g.st64(f.at(0x18u), q[17]);
        g.st64(f.at(0x0u), reg64(ctx, 31));
    }
    int32_t countA = 0, countB = 0;
    if (const uint32_t list = g.ld32(obj + 0x18u); list != 0)
    {
        const int32_t n = static_cast<int32_t>(g.ld32(list + 0x24u));
        for (int32_t i = 0; i < n; ++i)
            if (const uint32_t member = g.ld32(g.ld32(list + 0x20u) + i * 4u); member != 0)
                if (call(rdram, ctx, runtime, 0x2EF700u, {member, 0}) != 0)
                    ++countA;
    }
    if (const uint32_t list = g.ld32(obj + 0x18u); list != 0)
    {
        const int32_t n = static_cast<int32_t>(g.ld32(list + 0x24u));
        for (int32_t i = 0; i < n; ++i)
            if (const uint32_t member = g.ld32(g.ld32(list + 0x20u) + i * 4u); member != 0)
                if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x1E0468u, {member})) >= 0)
                    ++countB;
    }
    if (countA == 0 && countB == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t a4 = static_cast<uint32_t>(countA) * 4u, b4 = static_cast<uint32_t>(countB) * 4u;
    const uint32_t size = static_cast<uint32_t>(countA) * 12u + static_cast<uint32_t>(countB) * 12u + 0x44u + a4 + b4;
    const uint32_t table = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {size, 0, a4, b4});
    if (table == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t extra = 0;
    if (countA > 0)
    {
        extra = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {static_cast<uint32_t>(countA) * 8u, 0});
        if (extra != 0)
            call(rdram, ctx, runtime, 0x3124F4u, {extra, 0, static_cast<uint32_t>(countA) * 8u});
    }
    if (extra == 0 && countA != 0)
    {
        setReg(ctx, 6, static_cast<uint32_t>(countA) * 8u); // a2 keeps the extra block's size
        call(rdram, ctx, runtime, g.ld32(0x7310D4u), {table});
        ret(ctx, 0);
        return;
    }
    const uint32_t sidesA = table + 0xCu, sidesB = table + 0x18u;
    g.st32(table + 0x0u, static_cast<uint32_t>(countA));
    g.st32(table + 0x4u, static_cast<uint32_t>(countB));
    for (const uint32_t off : {0x30u, 0x34u, 0x3Cu, 0x40u, 0x38u})
        g.st32(table + off, 0);
    g.st32(table + 0x8u, table + 0x44u);
    uint32_t at = table + 0x44u + a4;
    for (uint32_t k = 0; k < 2; ++k, at += a4)
        g.st32(sidesA + k * 4u, at);
    g.st32(table + 0x14u, at);
    at += b4;
    for (uint32_t k = 0; k < 2; ++k, at += b4)
        g.st32(sidesB + k * 4u, at);
    g.st32(table + 0x2Cu, at + a4);
    g.st32(table + 0x28u, extra + a4);
    g.st32(table + 0x20u, at);
    g.st32(table + 0x24u, extra);
    if (countA == 0)
    {
        g.st32(table + 0x20u, 0);
        g.st32(table + 0x8u, 0);
        g.st32(table + 0x10u, 0);
        g.st32(table + 0xCu, 0);
    }
    if (countB == 0)
    {
        g.st32(table + 0x2Cu, 0);
        g.st32(table + 0x14u, 0);
        g.st32(table + 0x1Cu, 0);
        g.st32(table + 0x18u, 0);
    }
    setReg(ctx, 9, sidesB);
    for (int32_t i = 0; i < countA; ++i)
    {
        g.st32(g.ld32(table + 0x8u) + i * 4u, 0);
        for (uint32_t k = 0; k < 2; ++k)
            g.st32(g.ld32(sidesA + k * 4u) + i * 4u, 0);
        g.st32(g.ld32(table + 0x20u) + i * 4u, 0);
        setReg(ctx, 6, i * 4u);
        setReg(ctx, 7, i + 1u);
        setReg(ctx, 8, sidesA);
    }
    for (int32_t i = 0; i < countB; ++i)
    {
        g.st32(g.ld32(table + 0x14u) + i * 4u, 0);
        for (uint32_t k = 0; k < 2; ++k)
            g.st32(g.ld32(sidesB + k * 4u) + i * 4u, 0);
        g.st32(g.ld32(table + 0x2Cu) + i * 4u, 0);
        setReg(ctx, 6, i * 4u);
        setReg(ctx, 7, i + 1u);
        setReg(ctx, 8, sidesB);
    }
    call(rdram, ctx, runtime, 0x1DB0B0u, {obj, table});
    ret(ctx, table);
}
} // namespace fn_001dad00

// ===== 0x1DB0B0 CollectDrawn_1DB0B0 (was 001db0b0_CollectDrawn_1DB0B0.cpp) =====
// 0x1DB0B0 CollectDrawn_1DB0B0(scene, out): for each object of the scene's list (+0x18: array +0x20, count
// +0x24): those 0x1E0468 accepts (not negative) go to out's array +0x2C while out+4 allows; those with a model
// (0x2EF700(obj, 0)) go to out's array +0x20 while out+0 allows, and by their kind (0x280B80: 5 = one, 6 = two
// matrices, capped by the model's +0x2C) get 0x1E02A8(obj) in +0x24 and its second matrix in +0x28.
#include "ps2x_decomp.h"
namespace fn_001db0b0 {
PS2X_DECOMP(0x1DB0B0, CollectDrawn_1DB0B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t scene = arg(ctx, 0), out = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t list = g.ld32(scene + 0x18u);
    if (list == 0)
    {
        retVoid(ctx);
        return;
    }
    const int32_t n = static_cast<int32_t>(g.ld32(list + 0x24u));
    if (n <= 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t drawn = 0, used = 0;
    for (int32_t i = 0; i < n; ++i)
    {
        const uint32_t obj = g.ld32(g.ld32(list + 0x20u) + static_cast<uint32_t>(i) * 4u);
        if (obj == 0)
            continue;
        if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x1E0468u, {obj})) >= 0 && static_cast<int32_t>(g.ld32(out + 4u)) > 0)
        {
            g.st32(g.ld32(out + 0x2Cu) + drawn * 4u, obj);
            ++drawn;
        }
        const uint32_t model = call(rdram, ctx, runtime, 0x2EF700u, {obj, 0});
        if (model == 0)
            continue;
        if (static_cast<int32_t>(g.ld32(out)) <= 0)
            continue;
        const uint32_t slot = used * 4u;
        g.st32(g.ld32(out + 0x20u) + slot, obj);
        const uint32_t kind = call(rdram, ctx, runtime, 0x280B80u, {obj});
        int32_t mode = kind == 6u ? 2 : kind == 5u ? 1 : 0;
        const int32_t limit = static_cast<int32_t>(g.ld32(model + 0x2Cu));
        if (limit < mode)
            mode = limit;
        setReg(ctx, 5, static_cast<uint32_t>(mode));
        setReg(ctx, 6, 2);
        if (mode == 1 || mode == 2)
        {
            const uint32_t mats = call(rdram, ctx, runtime, 0x1E02A8u, {obj});
            g.st32(g.ld32(out + 0x24u) + slot, mats);
            if (mode == 2)
                g.st32(g.ld32(out + 0x28u) + slot, mats + 0x40u);
        }
        ++used;
    }
    ret(ctx, 0);
}
} // namespace fn_001db0b0

// ===== 0x1DB240 FreeLists_1DB240 (was 001db240_FreeLists_1DB240.cpp) =====
// 0x1DB240 FreeLists_1DB240(lists): frees (0x276428) and clears every entry of the three arrays at +8/+0xC/+0x10
// (count +0) and the three at +0x14/+0x18/+0x1C (count +4), then the block +0x24 (cleared after) and the lists
// themselves with the allocator's free *0x7310D4.
#include "ps2x_decomp.h"
namespace fn_001db240 {
PS2X_DECOMP(0x1DB240, FreeLists_1DB240, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t lists = arg(ctx, 0);
    if (reg64(ctx, 4) == 0)
    {
        retVoid(ctx);
        return;
    }
    const int32_t rows = static_cast<int32_t>(g.ld32(lists)), cols = static_cast<int32_t>(g.ld32(lists + 4u));
    auto freeArrays = [&](uint32_t arrays, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i)
        {
            const uint32_t off = static_cast<uint32_t>(i) * 4u;
            for (uint32_t k = 0; k < 3; ++k)
            {
                const uint32_t p = g.ld32(g.ld32(arrays + k * 4u) + off);
                if (p == 0)
                    continue;
                call(rdram, ctx, runtime, 0x276428u, {p});
                g.st32(g.ld32(arrays + k * 4u) + off, 0);
            }
        }
    };
    freeArrays(lists + 8u, rows);
    freeArrays(lists + 0x14u, cols);
    const uint32_t kFree = 0x7310D4u;
    const uint32_t block = g.ld32(lists + 0x24u);
    if (block != 0)
    {
        call(rdram, ctx, runtime, g.ld32(kFree), {block});
        g.st32(lists + 0x24u, 0);
    }
    call(rdram, ctx, runtime, g.ld32(kFree), {lists});
    retVoid(ctx);
}
} // namespace fn_001db240

// ===== 0x1DB3E0 RebindSlot_1DB3E0 (was 001db3e0_RebindSlot_1DB3E0.cpp) =====
// 0x1DB3E0 RebindSlot_1DB3E0(name, slot, motions, effects): for slot 0 or 1 of the set named name (0x1DCC38, else
// created with 0x1DAD00), releases (0x276428) and clears every bound handle and binds new ones: the +4 motion
// entries (handles +0x18[slot], ids +0x2C) through 0x1E0468(id) and 0x1DDBE8(motions, index), each into a new
// 0x276380(1, 0x18) handle with 0x275570(handle, motion); the +0 effect entries (handles +0xC[slot], names +0x20)
// through 0x2EF700(name, 0) (the found item's *+0 gives +0x14) and 0x2EEB08(effects, that), each into a new
// 0x276380(0x276338(effect), 0x20) handle. A source that is 0 only clears. Ends with 0x1DCCA8(name, set). Returns
// early for no name (v0 as it was), a slot outside 0..1 (1 below 0, 0 above), no motions and no effects (1) or no
// set (0).
#include "ps2x_decomp.h"
namespace fn_001db3e0 {
PS2X_DECOMP(0x1DB3E0, RebindSlot_1DB3E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), motions = arg(ctx, 2), effects = arg(ctx, 3);
    const int32_t slot = static_cast<int32_t>(arg(ctx, 1));
    Frame f(ctx, 0xB0);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        const uint32_t offs[9] = {0xA0u, 0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s7, fp
        for (uint32_t k = 0; k < 9; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
        g.st32(f.at(0), name);
    }
    if (name == 0)
    {
        retVoid(ctx);
        return;
    }
    if (slot < 0 || slot >= 2)
    {
        ret(ctx, slot < 0 ? 1u : 0u);
        return;
    }
    if (motions == 0 && effects == 0)
    {
        ret(ctx, 1);
        return;
    }
    uint32_t set = call(rdram, ctx, runtime, 0x1DCC38u, {name});
    if (set == 0)
    {
        set = call(rdram, ctx, runtime, 0x1DAD00u, {name});
        if (set == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    auto release = [&](uint32_t handles, int32_t i)
    {
        const uint32_t h = g.ld32(handles) + static_cast<uint32_t>(i) * 4u;
        if (g.ld32(h) != 0)
        {
            call(rdram, ctx, runtime, 0x276428u, {g.ld32(h)});
            g.st32(g.ld32(handles) + static_cast<uint32_t>(i) * 4u, 0);
        }
    };
    auto bind = [&](uint32_t handles, int32_t i, uint32_t handle, uint32_t what)
    {
        g.st32(g.ld32(handles) + static_cast<uint32_t>(i) * 4u, handle);
        const uint32_t stored = g.ld32(g.ld32(handles) + static_cast<uint32_t>(i) * 4u);
        if (stored != 0)
            call(rdram, ctx, runtime, 0x275570u, {stored, what});
    };
    const int32_t motionCount = static_cast<int32_t>(g.ld32(set + 4u));
    const uint32_t motionHandles = set + 0x18u + static_cast<uint32_t>(slot) * 4u;
    for (int32_t i = 0; i < motionCount; ++i)
    {
        release(motionHandles, i);
        if (motions == 0)
            continue;
        const int32_t index = static_cast<int32_t>(call(rdram, ctx, runtime, 0x1E0468u, {g.ld32(g.ld32(set + 0x2Cu) + static_cast<uint32_t>(i) * 4u)}));
        if (index < 0)
            continue;
        const uint32_t motion = call(rdram, ctx, runtime, 0x1DDBE8u, {motions, static_cast<uint32_t>(index)});
        if (motion == 0)
            continue;
        bind(motionHandles, i, call(rdram, ctx, runtime, 0x276380u, {1, 0x18u}), motion);
    }
    const int32_t effectCount = static_cast<int32_t>(g.ld32(set));
    const uint32_t effectHandles = set + 0xCu + static_cast<uint32_t>(slot) * 4u;
    for (int32_t i = 0; i < effectCount; ++i)
    {
        release(effectHandles, i);
        if (effects == 0)
            continue;
        const uint32_t found = call(rdram, ctx, runtime, 0x2EF700u, {g.ld32(g.ld32(set + 0x20u) + static_cast<uint32_t>(i) * 4u), 0});
        const uint32_t key = found != 0 ? g.ld32(g.ld32(found) + 0x14u) : 0u;
        const uint32_t effect = call(rdram, ctx, runtime, 0x2EEB08u, {effects, key});
        if (effect == 0)
            continue;
        const uint32_t kind = call(rdram, ctx, runtime, 0x276338u, {effect});
        bind(effectHandles, i, call(rdram, ctx, runtime, 0x276380u, {kind, 0x20u}), effect);
    }
    call(rdram, ctx, runtime, 0x1DCCA8u, {name, set});
    retVoid(ctx);
}
} // namespace fn_001db3e0

// ===== 0x1DB638 ApplyAnimation_1DB638 (was 001db638_ApplyAnimation_1DB638.cpp) =====
// 0x1DB638 ApplyAnimation_1DB638(): for the current animation state 0x1DCC38() (none: returns 0) applies its
// channels through each target's method +0x3C (target, target + 0x4C). First the +4 bone channels (from the list
// *(+0x14) when +0x38 is set, else the list +0x18[+0x34]) onto the poses *(+0x2C)[i], noting whether a pose's +4
// word changed; then the +0 extra channels (list *(+8), else +0xC[+0x30]): kind +0x2C 1 takes its value from
// *(+0x24)[i], kind 2 too and also writes *(+0x28)[i] to the target + *(+0x24) + 0x4C. Returns 1 when a pose changed.
#include "ps2x_decomp.h"
namespace fn_001db638 {
PS2X_DECOMP(0x1DB638, ApplyAnimation_1DB638, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t changed = 0;
    const uint32_t state = call(rdram, ctx, runtime, 0x1DCC38u, {});
    if (state == 0)
    {
        ret(ctx, 0);
        return;
    }
    auto apply = [&](uint32_t to, uint32_t target)
    {
        const uint32_t value = target + 0x4Cu;
        if (value == 0 || to == 0)
            return;
        call(rdram, ctx, runtime, g.ld32(target + 0x3Cu), {to, value});
    };
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(state + 4u)); ++i)
    {
        uint32_t target;
        if (g.ld32(state + 0x38u) != 0)
            target = g.ld32((i << 2) + g.ld32(state + 0x14u));
        else
        {
            const uint32_t list = g.ld32(state + 0x18u + (g.ld32(state + 0x34u) << 2));
            setReg(ctx, 4, (i << 2) + list);
            target = g.ld32((i << 2) + list);
        }
        setReg(ctx, 5, target + 0x4Cu);
        if (target == 0)
            continue;
        const uint32_t pose = g.ld32((i << 2) + g.ld32(state + 0x2Cu));
        if (target + 0x4Cu == 0)
            continue;
        const uint32_t before = g.ld32(pose + 4u);
        call(rdram, ctx, runtime, g.ld32(target + 0x3Cu), {pose, target + 0x4Cu});
        if ((before ^ g.ld32(pose + 4u)) != 0)
            changed = 1;
    }
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(state)); ++i)
    {
        const uint32_t at = i << 2;
        setReg(ctx, 6, at);
        uint32_t target;
        if (g.ld32(state + 0x38u) != 0)
            target = g.ld32(at + g.ld32(state + 8u));
        else
        {
            const uint32_t list = g.ld32(state + 0xCu + (g.ld32(state + 0x30u) << 2));
            setReg(ctx, 4, at + list);
            target = g.ld32(at + list);
        }
        if (target == 0)
            continue;
        const uint32_t kind = g.ld32(target + 0x2Cu);
        if (kind != 1u && kind != 2u)
            continue;
        {
            const uint32_t from = g.ld32(at + g.ld32(state + 0x24u));
            setReg(ctx, 4, from);
            setReg(ctx, 5, target + 0x4Cu);
            apply(from, target);
        }
        if (kind == 2u)
        {
            const uint32_t value = target + (g.ld32(target + 0x24u) + 0x4Cu);
            const uint32_t from = g.ld32(at + g.ld32(state + 0x28u));
            setReg(ctx, 4, from);
            setReg(ctx, 5, value);
            if (value != 0 && from != 0)
                call(rdram, ctx, runtime, g.ld32(target + 0x3Cu), {from, value});
        }
    }
    ret(ctx, changed);
}
} // namespace fn_001db638

// ===== 0x1DB878 Call255168With1DBF78 (was 001db878_Call255168With1DBF78.cpp) =====
// 0x1DB878 Call255168With1DBF78(obj, kind, a, b): for a non-null obj (whole register), kind 0 or 1 and a or b set
// (whole registers): returns 0x255168(obj, 0x1DBF78 (a callback), &{kind, a, b}) with the record on the stack (0x20-byte
// frame, return address at +0x10). Returns 1 when a and b are both 0, 0 for kind >= 2, and kind < 2 (as 64 bits) for a
// negative kind; a null obj returns at once (v0 untouched).
// PS2RECOMP-QUIRK: kind < 0 is tested on the low 32 bits of kind, as PS2Recomp's bltz does; the real EE tests the
// whole 64-bit register (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
namespace fn_001db878 {
PS2X_DECOMP(0x1DB878, Call255168With1DBF78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint64_t kind = reg64(ctx, 5), a = reg64(ctx, 6), b = reg64(ctx, 7);
    setReg64(ctx, 3, kind);
    if (reg64(ctx, 4) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t small = static_cast<int64_t>(kind) < 2 ? 1u : 0u;
    setReg(ctx, 2, small);
    if (static_cast<int32_t>(kind) < 0 || small == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 5, 0x1E0000u);
    if (a == 0 && b == 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(f.at(4), static_cast<uint32_t>(a));
    g.st32(f.at(8), static_cast<uint32_t>(b));
    g.st32(f.at(0), static_cast<uint32_t>(kind));
    setReg(ctx, 5, 0x1DBF78u);
    setReg(ctx, 6, f.at(0));
    call(rdram, ctx, runtime, 0x255168u);
    retVoid(ctx);
}
} // namespace fn_001db878

// ===== 0x1DB8F0 ForEachItemAt_1DB8F0 (was 001db8f0_ForEachItemAt_1DB8F0.cpp) =====
// 0x1DB8F0 ForEachItemAt_1DB8F0(obj, value): when value (a float pointer) is set, runs ForEachItem276498_34(obj,
// value) with f12 = *value; returns obj. The game loads f12 in the branch's delay slot, so it reads *value even
// when value is 0.
// (Its funcs2 start 0x1DB8D0 is the previous functions' last stack fixups.)
#include "ps2x_decomp.h"
namespace fn_001db8f0 {
PS2X_DECOMP(0x1DB8F0, ForEachItemAt_1DB8F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x0u)), &ctx->r[31], 8);
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t value = arg(ctx, 1);
    setReg64(ctx, 16, obj);
    ctx->f[12] = g.ldf(value);
    if (value != 0)
        call(rdram, ctx, runtime, 0x1DB948u, {}); // ForEachItem276498_34(obj, value)
    setReg64(ctx, 2, obj);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x0u)), 8);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    retVoid(ctx);
}
} // namespace fn_001db8f0

// ===== 0x1DB920 Call255168Float_1DB8F0 (was 001db920_Call255168Float_1DB8F0.cpp) =====
// 0x1DB920 Call255168Float_1DB8F0(a, v f12): 0x255168(a, 0x1DB8F0, &v) with v on the stack (0x20-byte frame, return
// address at +0x10).
#include "ps2x_decomp.h"
namespace fn_001db920 {
PS2X_DECOMP(0x1DB920, Call255168Float_1DB8F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.stf(f.at(0), ctx->f[12]);
    setReg(ctx, 5, 0x1DB8F0u);
    setReg(ctx, 6, f.at(0));
    call(rdram, ctx, runtime, 0x255168u);
    retVoid(ctx);
}
} // namespace fn_001db920

// ===== 0x1DB948 ForEachItem276498_34 (was 001db948_ForEachItem276498_34.cpp) =====
// 0x1DB948 ForEachItem276498_34(owner, t in f12): set = 0x1DCC38(owner, ...); if it is set, for each of its count
// (+0x4) slots i, the item at index i of the list chosen by its current index (+0x34) in the table at set+0x18 is
// passed to 0x276498(item, t) when it is set.
#include "ps2x_decomp.h"
namespace fn_001db948 {
PS2X_DECOMP(0x1DB948, ForEachItem276498_34, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float t = ctx->f[12];
    call(rdram, ctx, runtime, 0x1DCC38u);
    const uint64_t set64 = reg64(ctx, 2);
    const uint32_t set = static_cast<uint32_t>(set64);
    if (set64 == 0)
    {
        retVoid(ctx);
        return;
    }
    const int32_t count = static_cast<int32_t>(g.ld32(set + 0x4u));
    if (count <= 0)
    {
        setReg64(ctx, 2, set64);
        retVoid(ctx);
        return;
    }
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t list = g.ld32(set + 0x18u + (g.ld32(set + 0x34u) << 2));
        setReg(ctx, 3, list);
        const uint32_t item = g.ld32(list + (static_cast<uint32_t>(i) << 2));
        setReg(ctx, 4, item);
        if (item == 0)
            continue;
        ctx->f[12] = t;
        call(rdram, ctx, runtime, 0x276498u);
    }
    setReg(ctx, 2, 0);
    retVoid(ctx);
}
} // namespace fn_001db948

// ===== 0x1DB9E8 Call1DBA48WithFloatAt (was 001db9e8_Call1DBA48WithFloatAt.cpp) =====
// 0x1DB9E8 Call1DBA48WithFloatAt(obj, pv): when pv is non-null (whole register), 0x1DBA48(obj, pv) with f12 = the
// float at pv. Returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001db9e8 {
PS2X_DECOMP(0x1DB9E8, Call1DBA48WithFloatAt, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), pv = reg64(ctx, 5);
    if (pv != 0)
    {
        ctx->f[12] = g.ldf(static_cast<uint32_t>(pv));
        call(rdram, ctx, runtime, 0x1DBA48u);
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001db9e8

// ===== 0x1DBA18 Call255168Float_1DB9E8 (was 001dba18_Call255168Float_1DB9E8.cpp) =====
// 0x1DBA18 Call255168Float_1DB9E8(a, v f12): when a is not 0, 0x255168(a, 0x1DB9E8, &v) with v on the stack (as
// 0x1DB920).
#include "ps2x_decomp.h"
namespace fn_001dba18 {
PS2X_DECOMP(0x1DBA18, Call255168Float_1DB9E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.stf(f.at(0), ctx->f[12]);
    if (reg64(ctx, 4) != 0)
    {
        setReg(ctx, 6, f.at(0));
        setReg(ctx, 5, 0x1DB9E8u);
        call(rdram, ctx, runtime, 0x255168u);
    }
    retVoid(ctx);
}
} // namespace fn_001dba18

// ===== 0x1DBA48 ForEachItem276498_30 (was 001dba48_ForEachItem276498_30.cpp) =====
// 0x1DBA48 ForEachItem276498_30(owner, t in f12): set = 0x1DCC38(owner, ...); if it is set, for each of its count
// (+0x0) slots i, the item at index i of the list chosen by its current index (+0x30) in the table at set+0xC is passed
// to 0x276498(item, t) when it is set.
#include "ps2x_decomp.h"
namespace fn_001dba48 {
PS2X_DECOMP(0x1DBA48, ForEachItem276498_30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float t = ctx->f[12];
    call(rdram, ctx, runtime, 0x1DCC38u);
    const uint64_t set64 = reg64(ctx, 2);
    const uint32_t set = static_cast<uint32_t>(set64);
    if (set64 == 0)
    {
        retVoid(ctx);
        return;
    }
    const int32_t count = static_cast<int32_t>(g.ld32(set + 0x0u));
    if (count <= 0)
    {
        setReg64(ctx, 2, set64);
        retVoid(ctx);
        return;
    }
    // the list index and the list can be anything: read as lw does, wrapping at the end of the 32 MB of RAM
    const auto lw = [&](uint32_t a) {
        if (PS2Runtime::isSpecialAddress(a))
            return g.ld32(a);
        uint32_t v = 0;
        for (uint32_t b = 0; b < 4u; ++b)
            v |= static_cast<uint32_t>(g.ld8((ps2xRamOff9711(a)) + b)) << (8u * b);
        return v;
    };
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t list = lw(set + 0xCu + (g.ld32(set + 0x30u) << 2));
        setReg(ctx, 3, list);
        const uint32_t item = lw(list + (static_cast<uint32_t>(i) << 2));
        setReg(ctx, 4, item);
        if (item == 0)
            continue;
        ctx->f[12] = t;
        call(rdram, ctx, runtime, 0x276498u);
    }
    setReg(ctx, 2, 0);
    retVoid(ctx);
}
} // namespace fn_001dba48

// ===== 0x1DBAE8 Call1DBB50WithFloatAt (was 001dbae8_Call1DBB50WithFloatAt.cpp) =====
// 0x1DBAE8 Call1DBB50WithFloatAt(obj, pv): when pv and obj are both non-null (whole registers), 0x1DBB50(obj, pv) with
// f12 = the float at pv. Returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001dbae8 {
PS2X_DECOMP(0x1DBAE8, Call1DBB50WithFloatAt, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), pv = reg64(ctx, 5);
    if (pv != 0 && obj != 0)
    {
        setReg64(ctx, 2, obj);
        ctx->f[12] = g.ldf(static_cast<uint32_t>(pv));
        call(rdram, ctx, runtime, 0x1DBB50u);
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001dbae8

// ===== 0x1DBB20 Call255168Float_1DBAE8 (was 001dbb20_Call255168Float_1DBAE8.cpp) =====
// 0x1DBB20 Call255168Float_1DBAE8(a, v f12): when a is not 0, 0x255168(a, 0x1DBAE8, &v) with v on the stack (as
// 0x1DB920).
#include "ps2x_decomp.h"
namespace fn_001dbb20 {
PS2X_DECOMP(0x1DBB20, Call255168Float_1DBAE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.stf(f.at(0), ctx->f[12]);
    if (reg64(ctx, 4) != 0)
    {
        setReg(ctx, 6, f.at(0));
        setReg(ctx, 5, 0x1DBAE8u);
        call(rdram, ctx, runtime, 0x255168u);
    }
    retVoid(ctx);
}
} // namespace fn_001dbb20

// ===== 0x1DBB50 Animate_1DBB50 (was 001dbb50_Animate_1DBB50.cpp) =====
// 0x1DBB50 Animate_1DBB50(f12 = t): for the current set (0x1DCC38, nothing without one) every entry of the list
// picked by +0x34 among the lists at +0x18 (count +4) and then of the one picked by +0x30 among the lists at +0xC
// (count +0) gets 0x276498(entry) with f12 = t; empty entries are skipped.
#include "ps2x_decomp.h"
namespace fn_001dbb50 {
PS2X_DECOMP(0x1DBB50, Animate_1DBB50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float t = ctx->f[12];
    const uint32_t set = call(rdram, ctx, runtime, 0x1DCC38u, {});
    if (set == 0)
    {
        retVoid(ctx);
        return;
    }
    auto run = [&](uint32_t countAt, uint32_t lists, uint32_t pickAt)
    {
        const int32_t n = static_cast<int32_t>(g.ld32(set + countAt));
        for (int32_t i = 0; i < n; ++i)
        {
            const uint32_t list = g.ld32(set + lists + (g.ld32(set + pickAt) << 2));
            setReg(ctx, 3, list);
            const uint32_t e = g.ld32(list + (static_cast<uint32_t>(i) << 2));
            if (e != 0)
            {
                ctx->f[12] = t;
                call(rdram, ctx, runtime, 0x276498u, {e});
            }
            setReg(ctx, 2, i + 1 < n ? 1u : 0u);
        }
    };
    run(4u, 0x18u, 0x34u);
    run(0u, 0xCu, 0x30u);
    retVoid(ctx);
}
} // namespace fn_001dbb50

// ===== 0x1DBC40 Call1DBCE8WithFloatAt (was 001dbc40_Call1DBCE8WithFloatAt.cpp) =====
// 0x1DBC40 Call1DBCE8WithFloatAt(obj, pv): when pv and obj are both non-null (whole registers), 0x1DBCE8(obj, pv) with
// f12 = the float at pv. Returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001dbc40 {
PS2X_DECOMP(0x1DBC40, Call1DBCE8WithFloatAt, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), pv = reg64(ctx, 5);
    if (pv != 0 && obj != 0)
    {
        setReg64(ctx, 2, obj);
        ctx->f[12] = g.ldf(static_cast<uint32_t>(pv));
        call(rdram, ctx, runtime, 0x1DBCE8u);
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001dbc40

// ===== 0x1DBC78 Call255168WithClampedScale (was 001dbc78_Call255168WithClampedScale.cpp) =====
// 0x1DBC78 Call255168WithClampedScale(obj, x f12): for a non-null obj (whole register): s = x, but 0.02 when x < 0 and
// 2.0 when x > 2; then 0x255168(obj, 0x1DBC40 (a callback), &s) with s on the stack (0x20-byte frame, return address at
// +0x10). A null obj returns at once (v0 untouched).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.lt.s does (NaN never ordered, Inf is Inf); the EE
// FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001dbc78 {
PS2X_DECOMP(0x1DBC78, Call255168WithClampedScale, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const float x = ctx->f[12];
    g.stf(f.at(0), x);
    if (reg64(ctx, 4) == 0)
    {
        retVoid(ctx);
        return;
    }
    const float low = asFloat(0x3CA3D70Au);
    ctx->f[0] = low;
    if (setCC(ctx, FPU_C_LT_S(x, 0.0f)))
        g.stf(f.at(0), low);
    else
    {
        ctx->f[0] = 2.0f;
        if (setCC(ctx, FPU_C_LT_S(2.0f, x)))
            g.stf(f.at(0), 2.0f);
    }
    setReg(ctx, 6, f.at(0));
    setReg(ctx, 5, 0x1DBC40u);
    call(rdram, ctx, runtime, 0x255168u);
    retVoid(ctx);
}
} // namespace fn_001dbc78

// ===== 0x1DBCE8 Update_1DBCE8 (was 001dbce8_Update_1DBCE8.cpp) =====
// 0x1DBCE8 Update_1DBCE8(_, dt f12): s = 0x1DCC38(); the set lists of s (count +4, list +0x18 + 4 * (+0x34); then
// count +0, list +0xC + 4 * (+0x30)) have each set item updated by 0x275930(item, dt).
#include "ps2x_decomp.h"
namespace fn_001dbce8 {
PS2X_DECOMP(0x1DBCE8, Update_1DBCE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float dt = ctx->f[12];
    const uint32_t set = call(rdram, ctx, runtime, 0x1DCC38u, {});
    if (set == 0)
    {
        retVoid(ctx);
        return;
    }
    const struct { uint32_t count, lists, pick; } kSets[2] = {{4u, 0x18u, 0x34u}, {0u, 0xCu, 0x30u}};
    for (const auto &k : kSets)
    {
        const int32_t n = static_cast<int32_t>(g.ld32(set + k.count));
        for (int32_t i = 0; i < n; ++i)
        {
            const uint32_t list = g.ld32(set + k.lists + (g.ld32(set + k.pick) << 2));
            const uint32_t item = g.ld32((static_cast<uint32_t>(i) << 2) + list);
            setReg(ctx, 3, list);
            setReg(ctx, 4, item);
            if (item != 0)
            {
                ctx->f[12] = dt;
                call(rdram, ctx, runtime, 0x275930u, {item});
            }
            setReg(ctx, 2, i + 1 < n ? 1u : 0u);
        }
    }
    retVoid(ctx);
}
} // namespace fn_001dbce8

// ===== 0x1DBDD8 Call255168Float_1DBFB8 (was 001dbdd8_Call255168Float_1DBFB8.cpp) =====
// 0x1DBDD8 Call255168Float_1DBFB8(a, v f12): when a is not 0, 0x255168(a, 0x1DBFB8, &v) with v on the stack.
#include "ps2x_decomp.h"
namespace fn_001dbdd8 {
PS2X_DECOMP(0x1DBDD8, Call255168Float_1DBFB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.stf(f.at(0), ctx->f[12]);
    if (reg64(ctx, 4) != 0)
    {
        setReg(ctx, 6, f.at(0));
        setReg(ctx, 5, 0x1DBFB8u);
        call(rdram, ctx, runtime, 0x255168u);
    }
    retVoid(ctx);
}
} // namespace fn_001dbdd8

// ===== 0x1DBE08 ForEachItem275930_34 (was 001dbe08_ForEachItem275930_34.cpp) =====
// 0x1DBE08 ForEachItem275930_34(owner, t in f12): set = 0x1DCC38(owner, ...); if it is set, for each of its count
// (+0x4) slots i, the item at index i of the list chosen by its current index (+0x34) in the table at set+0x18 is
// passed to 0x275930(item, t) when it is set.
#include "ps2x_decomp.h"
namespace fn_001dbe08 {
PS2X_DECOMP(0x1DBE08, ForEachItem275930_34, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float t = ctx->f[12];
    call(rdram, ctx, runtime, 0x1DCC38u);
    const uint64_t set64 = reg64(ctx, 2);
    const uint32_t set = static_cast<uint32_t>(set64);
    if (set64 == 0)
    {
        retVoid(ctx);
        return;
    }
    const int32_t count = static_cast<int32_t>(g.ld32(set + 0x4u));
    if (count <= 0)
    {
        setReg64(ctx, 2, set64);
        retVoid(ctx);
        return;
    }
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t list = g.ld32(set + 0x18u + (g.ld32(set + 0x34u) << 2));
        setReg(ctx, 3, list);
        const uint32_t item = g.ld32(list + (static_cast<uint32_t>(i) << 2));
        setReg(ctx, 4, item);
        if (item == 0)
            continue;
        ctx->f[12] = t;
        call(rdram, ctx, runtime, 0x275930u);
    }
    setReg(ctx, 2, 0);
    retVoid(ctx);
}
} // namespace fn_001dbe08

// ===== 0x1DBEA8 Call255168Float_1DBFF0 (was 001dbea8_Call255168Float_1DBFF0.cpp) =====
// 0x1DBEA8 Call255168Float_1DBFF0(a, v f12): when a is not 0, 0x255168(a, 0x1DBFF0, &v) with v on the stack.
#include "ps2x_decomp.h"
namespace fn_001dbea8 {
PS2X_DECOMP(0x1DBEA8, Call255168Float_1DBFF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.stf(f.at(0), ctx->f[12]);
    if (reg64(ctx, 4) != 0)
    {
        setReg(ctx, 6, f.at(0));
        setReg(ctx, 5, 0x1DBFF0u);
        call(rdram, ctx, runtime, 0x255168u);
    }
    retVoid(ctx);
}
} // namespace fn_001dbea8

// ===== 0x1DBED8 ForEachItem275930_30 (was 001dbed8_ForEachItem275930_30.cpp) =====
// 0x1DBED8 ForEachItem275930_30(owner, t in f12): set = 0x1DCC38(owner, ...); if it is set, for each of its count
// (+0x0) slots i, the item at index i of the list chosen by its current index (+0x30) in the table at set+0xC is passed
// to 0x275930(item, t) when it is set.
#include "ps2x_decomp.h"
namespace fn_001dbed8 {
PS2X_DECOMP(0x1DBED8, ForEachItem275930_30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float t = ctx->f[12];
    call(rdram, ctx, runtime, 0x1DCC38u);
    const uint64_t set64 = reg64(ctx, 2);
    const uint32_t set = static_cast<uint32_t>(set64);
    if (set64 == 0)
    {
        retVoid(ctx);
        return;
    }
    const int32_t count = static_cast<int32_t>(g.ld32(set + 0x0u));
    if (count <= 0)
    {
        setReg64(ctx, 2, set64);
        retVoid(ctx);
        return;
    }
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t list = g.ld32(set + 0xCu + (g.ld32(set + 0x30u) << 2));
        setReg(ctx, 3, list);
        const uint32_t item = g.ld32(list + (static_cast<uint32_t>(i) << 2));
        setReg(ctx, 4, item);
        if (item == 0)
            continue;
        ctx->f[12] = t;
        call(rdram, ctx, runtime, 0x275930u);
    }
    setReg(ctx, 2, 0);
    retVoid(ctx);
}
} // namespace fn_001dbed8

// ===== 0x1DBF78 Call1DB3E0WithVec (was 001dbf78_Call1DB3E0WithVec.cpp) =====
// 0x1DBF78 Call1DB3E0WithVec(obj, v): when v is non-null (whole register), 0x1DB3E0(obj, v[0], v[1], v[2]) (words).
// Returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001dbf78 {
PS2X_DECOMP(0x1DBF78, Call1DB3E0WithVec, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), v = reg64(ctx, 5);
    if (v != 0)
    {
        const uint32_t p = static_cast<uint32_t>(v);
        setReg(ctx, 7, g.ld32(p + 8u));
        setReg(ctx, 5, g.ld32(p));
        setReg(ctx, 6, g.ld32(p + 4u));
        call(rdram, ctx, runtime, 0x1DB3E0u);
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001dbf78

// ===== 0x1DBFB8 Call1DBE08WithFloatAt (was 001dbfb8_Call1DBE08WithFloatAt.cpp) =====
// 0x1DBFB8 Call1DBE08WithFloatAt(obj, pv): when pv and obj are both non-null (whole registers), 0x1DBE08(obj, pv) with
// f12 = the float at pv. Returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001dbfb8 {
PS2X_DECOMP(0x1DBFB8, Call1DBE08WithFloatAt, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), pv = reg64(ctx, 5);
    if (pv != 0 && obj != 0)
    {
        setReg64(ctx, 2, obj);
        ctx->f[12] = g.ldf(static_cast<uint32_t>(pv));
        call(rdram, ctx, runtime, 0x1DBE08u);
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001dbfb8

// ===== 0x1DBFF0 Call1DBED8WithFloatAt (was 001dbff0_Call1DBED8WithFloatAt.cpp) =====
// 0x1DBFF0 Call1DBED8WithFloatAt(obj, pv): when pv and obj are both non-null (whole registers), 0x1DBED8(obj, pv) with
// f12 = the float at pv. Returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001dbff0 {
PS2X_DECOMP(0x1DBFF0, Call1DBED8WithFloatAt, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), pv = reg64(ctx, 5);
    if (pv != 0 && obj != 0)
    {
        setReg64(ctx, 2, obj);
        ctx->f[12] = g.ldf(static_cast<uint32_t>(pv));
        call(rdram, ctx, runtime, 0x1DBED8u);
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001dbff0

// ===== 0x1DC028 PickDrawFn33E664 (was 001dc028_PickDrawFn33E664.cpp) =====
// 0x1DC028 PickDrawFn33E664(obj): when obj+0x18 (a mesh) is set, counts into obj's slot (obj + word at 0x33E664)
// with 0x256598(mesh, test, &count): +0xC by 0x1DCCD8 and +0x10 by 0x1DCD18. Then picks obj's draw function
// (+0x48): with no +0x10 count, 0x1DC350 when +0xC > 0 else 0x1DC240; with a +0x10 count > 0, 0x1DC470 when it is
// 0x10000 or more else 0x1DCC80; a negative +0x10 count changes nothing. 0x40-byte frame: return address at +0, s2..s0
// at +0x10..+0x30. v0 = the function picked (or the slot address).
#include "ps2x_decomp.h"
namespace fn_001dc028 {
PS2X_DECOMP(0x1DC028, PickDrawFn33E664, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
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
    setReg64(ctx, 16, obj64);
    setReg(ctx, 18, 0x340000u);
    const uint32_t mesh = g.ld32(obj + 0x18u);
    setReg(ctx, 17, mesh);
    if (mesh != 0)
    {
        call(rdram, ctx, runtime, 0x256598u, {mesh, 0x1DCCD8u, obj + g.ld32(0x33E664u) + 0xCu});
        call(rdram, ctx, runtime, 0x256598u, {mesh, 0x1DCD18u, obj + g.ld32(0x33E664u) + 0x10u});
    }
    const uint32_t slot = obj + g.ld32(0x33E664u);
    const int32_t second = static_cast<int32_t>(g.ld32(slot + 0x10u));
    setReg(ctx, 3, static_cast<uint32_t>(second));
    setReg(ctx, 2, slot);
    uint32_t fn;
    if (second == 0)
        fn = static_cast<int32_t>(g.ld32(slot + 0xCu)) <= 0 ? 0x1DC240u : 0x1DC350u;
    else if (second <= 0)
    {
        std::memcpy(&ctx->r[16], s, 48);
        return retVoid(ctx);
    }
    else
        fn = (static_cast<uint32_t>(second) & 0xFFFF0000u) != 0 ? 0x1DC470u : 0x1DCC80u;
    g.st32(obj + 0x48u, fn);
    setReg(ctx, 2, fn);
    std::memcpy(&ctx->r[16], s, 48);
    retVoid(ctx);
}
} // namespace fn_001dc028

// ===== 0x1DC110 CopyPluginData_1DC110 (was 001dc110_CopyPluginData_1DC110.cpp) =====
// 0x1DC110 CopyPluginData_1DC110(dst, src): copies the plugin data at offset [0x33E664] of src to dst (words +0,
// +4, +8, +0xC, +0x10, +0x18, +0x1C, +0x2C; the offset is read again for each), clears +0x20, and picks dst's
// handler +0x48 (on dst itself, not its plugin data) from the copied fields: with no +0x10, 0x1DC350 when +0xC is
// above 0 else 0x1DC240; with +0x10 above 0, 0x1DC470 when it has bits above 0xFFFF else 0x1DCC80; with +0x10 at or
// below 0 the handler is left alone. Returns dst.
// (A handler of 0 would become 0x2544B8; none of the four is 0.)
#include "ps2x_decomp.h"
namespace fn_001dc110 {
PS2X_DECOMP(0x1DC110, CopyPluginData_1DC110, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t dstReg = reg64(ctx, 4);
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    setReg(ctx, 6, 0x340000u);
    setReg64(ctx, 7, dstReg);
    static const uint32_t fields[] = {0x0u, 0x4u, 0x8u, 0xCu, 0x10u, 0x18u, 0x1Cu, 0x2Cu};
    for (const uint32_t at : fields)
    {
        const uint32_t offset = g.ld32(0x33E664u);
        g.st32(dst + offset + at, g.ld32(src + offset + at));
    }
    // the registers of the last copy
    {
        const uint32_t offset = g.ld32(0x33E664u); // (the same read the last copy made)
        setReg(ctx, 5, src + offset);
        setReg(ctx, 3, g.ld32(src + offset + 0x2Cu));
        setReg(ctx, 4, dst + offset);
    }
    g.st32(dst + g.ld32(0x33E664u) + 0x20u, 0u);
    const uint32_t data = dst + g.ld32(0x33E664u);
    const uint32_t kind = g.ld32(data + 0x10u);
    setReg(ctx, 3, kind);
    uint32_t handler;
    if (kind == 0)
    {
        const uint32_t count = g.ld32(data + 0xCu);
        handler = static_cast<int32_t>(count) <= 0 ? 0x1DC240u : 0x1DC350u;
    }
    else if (static_cast<int32_t>(kind) <= 0)
    {
        setReg64(ctx, 2, dstReg);
        retVoid(ctx);
        return;
    }
    else
        handler = (kind & 0xFFFF0000u) != 0 ? 0x1DC470u : 0x1DCC80u;
    g.st32(dst + 0x48u, handler);
    if (handler == 0)
        g.st32(dst + 0x48u, 0x2544B8u);
    setReg64(ctx, 2, dstReg);
    retVoid(ctx);
}
} // namespace fn_001dc110

// ===== 0x1DC240 UpdateAnimatedNode_1DC240 (was 001dc240_UpdateAnimatedNode_1DC240.cpp) =====
// 0x1DC240 UpdateAnimatedNode(node): updates a node with an animation +0x18. When the animation has a base
// (GetAtBase33E6D0 0x1DFA18) and one of its frames (+0x20 table, +0x24 count) has a byte +7 below 0xFF, the node is
// put at the head of the list [0x33E668] (link at node + [0x33E664] + 0x20) and returned. Otherwise the animation
// is applied (ApplyAnimation_1DB638; when it answers non-zero Call256620Then256670 on +0x18), the render state 0x14
// is read into the stack and set to [0x33E640] (the hooks [0x730FEC] / [0x730FE8]), and the slot hook runs
// (RunSlotHook33E670 0x1DCF60), whose answer it returns.
#include "ps2x_decomp.h"
namespace fn_001dc240 {
PS2X_DECOMP(0x1DC240, UpdateAnimatedNode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t sp = frame.at(0);
    const int saves[3][2] = {{17, 0x20}, {16, 0x30}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    // a frame still showing (byte +7 below 0xFF) in an animation with a base
    bool showing = false;
    const uint32_t anim = g.ld32(node + 0x18u);
    setReg(ctx, 4, anim);
    if (anim != 0 && callAt(0x1DFA18u) != 0) // GetAtBase33E6D0
    {
        const uint32_t again = g.ld32(node + 0x18u);
        if (again != 0)
        {
            const int32_t n = static_cast<int32_t>(g.ld32(again + 0x24u));
            uint32_t k = 0;
            setReg(ctx, 6, static_cast<uint32_t>(n));
            if (n > 0)
                for (uint32_t p = g.ld32(again + 0x20u);; p += 4u)
                {
                    const bool below = g.ld8(g.ld32(p) + 7u) < 0xFFu;
                    ++k;
                    if (below)
                    {
                        showing = true;
                        break;
                    }
                    if (static_cast<int32_t>(k) >= n)
                        break;
                }
            setReg(ctx, 5, k);
        }
    }
    if (showing)
    {
        g.st32(node + g.ld32(0x33E664u) + 0x20u, g.ld32(0x33E668u));
        g.st32(0x33E668u, node);
        return finish(node);
    }
    setReg(ctx, 4, node);
    if (callAt(0x1DB638u) != 0) // ApplyAnimation_1DB638
    {
        setReg(ctx, 4, g.ld32(node + 0x18u));
        callAt(0x1DFA30u); // Call256620Then256670
    }
    setReg(ctx, 4, 0x14u);
    setReg(ctx, 5, sp);
    callAt(g.ld32(0x730FECu));
    setReg(ctx, 4, 0x14u);
    setReg(ctx, 5, g.ld32(0x33E640u));
    callAt(g.ld32(0x730FE8u));
    setReg(ctx, 4, node);
    return finish(callAt(0x1DCF60u)); // RunSlotHook33E670
}
} // namespace fn_001dc240

// ===== 0x1DC350 UpdateAnimatedNodeB_1DC350 (was 001dc350_UpdateAnimatedNodeB_1DC350.cpp) =====
// 0x1DC350 UpdateAnimatedNodeB(node): like UpdateAnimatedNode_1DC240. A node whose animation +0x18 has a base
// (GetAtBase33E6D0 0x1DFA18) and a frame with byte +7 below 0xFF is put at the head of the list [0x33E668] (link at
// node + [0x33E664] + 0x20) and returned. Otherwise the animation is applied (ApplyAnimation_1DB638, then
// Call256620Then256670 on +0x18 when it answers non-zero), the render state 0x14 is read into the stack, set to 1
// around the slot hook (RunSlotHook33E670 0x1DCF60) and put back (the hooks [0x730FEC] / [0x730FE8]). Returns the
// slot hook's answer.
#include "ps2x_decomp.h"
namespace fn_001dc350 {
PS2X_DECOMP(0x1DC350, UpdateAnimatedNodeB, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t sp = frame.at(0);
    const int saves[3][2] = {{17, 0x20}, {16, 0x30}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto renderState = [&](uint32_t hook, uint32_t a0, uint32_t a1) {
        setReg(ctx, 4, a0);
        setReg(ctx, 5, a1);
        callAt(g.ld32(hook));
    };

    bool showing = false;
    const uint32_t anim = g.ld32(node + 0x18u);
    setReg(ctx, 4, anim);
    if (anim != 0 && callAt(0x1DFA18u) != 0) // GetAtBase33E6D0
    {
        const uint32_t again = g.ld32(node + 0x18u);
        if (again != 0)
        {
            const int32_t n = static_cast<int32_t>(g.ld32(again + 0x24u));
            uint32_t k = 0;
            setReg(ctx, 6, static_cast<uint32_t>(n));
            if (n > 0)
                for (uint32_t p = g.ld32(again + 0x20u);; p += 4u)
                {
                    const bool below = g.ld8(g.ld32(p) + 7u) < 0xFFu;
                    ++k;
                    if (below)
                    {
                        showing = true;
                        break;
                    }
                    if (static_cast<int32_t>(k) >= n)
                        break;
                }
            setReg(ctx, 5, k);
        }
    }
    if (showing)
    {
        g.st32(node + g.ld32(0x33E664u) + 0x20u, g.ld32(0x33E668u));
        g.st32(0x33E668u, node);
        return finish(node);
    }
    setReg(ctx, 4, node);
    if (callAt(0x1DB638u) != 0) // ApplyAnimation_1DB638
    {
        setReg(ctx, 4, g.ld32(node + 0x18u));
        callAt(0x1DFA30u); // Call256620Then256670
    }
    renderState(0x730FECu, 0x14u, sp);
    renderState(0x730FE8u, 0x14u, 1u);
    setReg(ctx, 4, node);
    const uint32_t result = callAt(0x1DCF60u); // RunSlotHook33E670
    renderState(0x730FE8u, 0x14u, g.ld32(sp));
    return finish(result);
}
} // namespace fn_001dc350

// ===== 0x1DC470 DrawAnimatedNode_1DC470 (was 001dc470_DrawAnimatedNode_1DC470.cpp) =====
// 0x1DC470 DrawAnimatedNode(node): applies a node's animation (ApplyAnimation_1DB638, then Call256620Then256670 on
// +0x18 when it answers non-zero) and draws it. The render state 0x14 is read into the stack and set to 1 when the
// node's slot (node + [0x33E664]) has +0xC, else to [0x33E640]; the slot's kind (+0x10, 0 when 7 or more) picks the
// draw function from the table 0x33E648 (called with node, slot, the table); then state 0x14 is put back and states
// 0xA = 5 and 0xB = 6 set (the hooks [0x730FEC] / [0x730FE8]). Returns node.
#include "ps2x_decomp.h"
namespace fn_001dc470 {
PS2X_DECOMP(0x1DC470, DrawAnimatedNode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t sp = frame.at(0);
    const int saves[5][2] = {{17, 0x40}, {16, 0x50}, {18, 0x30}, {19, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto renderState = [&](uint32_t hook, uint32_t a0, uint32_t a1) {
        setReg(ctx, 4, a0);
        setReg(ctx, 5, a1);
        callAt(g.ld32(hook));
    };

    if (callAt(0x1DB638u) != 0) // ApplyAnimation_1DB638 (node)
    {
        setReg(ctx, 4, g.ld32(node + 0x18u));
        callAt(0x1DFA30u); // Call256620Then256670
    }
    renderState(0x730FECu, 0x14u, sp);
    const bool lit = g.ld32(node + g.ld32(0x33E664u) + 0xCu) != 0;
    renderState(0x730FE8u, 0x14u, lit ? 1u : g.ld32(0x33E640u));
    const uint32_t slot = node + g.ld32(0x33E664u);
    uint32_t kind = g.ld16(slot + 0x10u);
    if (kind >= 7u)
        kind = 0;
    setReg(ctx, 4, node);
    setReg(ctx, 5, slot);
    setReg(ctx, 6, 0x33E648u);
    callAt(g.ld32(0x33E648u + 4u * kind));
    renderState(0x730FE8u, 0x14u, g.ld32(sp));
    renderState(0x730FE8u, 0xAu, 5u);
    renderState(0x730FE8u, 0xBu, 6u);
    return finish(node);
}
} // namespace fn_001dc470

// ===== 0x1DC588 UpdateByMode_33E664 (was 001dc588_UpdateByMode_33E664.cpp) =====
// 0x1DC588 UpdateByMode_33E664(obj): st = obj + (word at 0x33E664); by the mode st+8 (a jump table at 0x6A1BE0):
// 0 -> the hook at 0x730FE8 with (0x14, 1 when st+0xC is set, else the word at 0x33E640); then, when
// 0x1DB638(obj) is not 0, 0x1DFA30(obj+0x18, offset); then the handler for st+0x10 from the 7-entry table at 0x33E648
// (0 when out of range) with (obj, st, table). 1 -> 0x1EE978(obj). 2 -> 0x1EEDF0(st+0x18). 3 -> 0x15C300(st+0x18).
// 4 -> st+0x18's method at +0xC of its class (this-offset the s16 at +8) with (that, word at 0x730FC8, obj, it).
// Other modes return 0x6A0000. (The offset is read again each time, as in the game.)
#include "ps2x_decomp.h"
namespace fn_001dc588 {
PS2X_DECOMP(0x1DC588, UpdateByMode_33E664, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kOffset = 0x33E664u, kModeTable = 0x6A1BE0u, kHandlers = 0x33E648u;
    const uint32_t obj = arg(ctx, 0);
    auto st = [&]() { return obj + g.ld32(kOffset); };
    const uint32_t mode = g.ld32(st() + 8u);
    if (mode >= 5)
    {
        ret(ctx, 0x6A0000u);
        return;
    }
    setReg(ctx, 4, g.ld32(kModeTable + mode * 4u));
    switch (mode)
    {
    case 0:
    {
        const uint32_t hook = g.ld32(0x730FE8u);
        setReg(ctx, 2, hook);
        if (g.ld32(st() + 0xCu) != 0)
            call(rdram, ctx, runtime, hook, {0x14u, 1u});
        else
        {
            setReg(ctx, 6, 0x340000u);
            call(rdram, ctx, runtime, hook, {0x14u, g.ld32(0x33E640u)});
        }
        call(rdram, ctx, runtime, 0x1DB638u, {obj});
        const uint64_t found = reg64(ctx, 2);
        setReg(ctx, 5, g.ld32(kOffset));
        if (found != 0)
            call(rdram, ctx, runtime, 0x1DFA30u, {g.ld32(obj + 0x18u), g.ld32(kOffset)});
        const uint32_t s = st();
        const uint32_t m = g.ld32(s + 0x10u);
        const uint32_t handler = g.ld32(kHandlers + (m < 7 ? m : 0u) * 4u);
        setReg(ctx, 3, handler);
        call(rdram, ctx, runtime, handler, {obj, s, kHandlers});
        break;
    }
    case 1:
        call(rdram, ctx, runtime, 0x1EE978u, {obj});
        break;
    case 2:
    case 3:
    {
        const uint32_t s = st();
        setReg(ctx, 2, s);
        call(rdram, ctx, runtime, mode == 2 ? 0x1EEDF0u : 0x15C300u, {g.ld32(s + 0x18u)});
        break;
    }
    default:
    {
        const uint32_t hookArg = g.ld32(0x730FC8u);
        const uint32_t o = g.ld32(st() + 0x18u);
        const uint32_t cls = g.ld32(o);
        const uint32_t fn = g.ld32(cls + 0xCu);
        setReg(ctx, 2, cls);
        setReg(ctx, 3, fn);
        setReg(ctx, 5, hookArg);
        setReg(ctx, 6, obj);
        setReg(ctx, 7, o);
        setReg(ctx, 4, o + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(cls + 8u)))));
        call(rdram, ctx, runtime, fn);
        break;
    }
    }
    retVoid(ctx);
}
} // namespace fn_001dc588

// ===== 0x1DC6E8 DrawAllEffects_1DC6E8 (was 001dc6e8_DrawAllEffects_1DC6E8.cpp) =====
// 0x1DC6E8 DrawAllEffects_1DC6E8(update): saves render states 8, 0xA, 0xB and 0x14 (renderer 0x730FD8 +0x14: get)
// and turns state 8 off (+0x10: set), runs 0x1DD078(), and 0x1DCAB8() when update and *0x33E644 are set, draws
// every effect of the list *0x33E668 with 0x1DC588(effect) (next at the effect + *0x33E664 + 0x20), then restores
// the states (8 as 0 or 1), sets 0xA = 5 and 0xB = 6 and empties the list. The function list runs this entry on
// into the next functions; only this first function is written here.
// ra comes back from its stack slot, which the state 0x14 read at sp +0xC can reach
#include "ps2x_decomp.h"
namespace fn_001dc6e8 {
PS2X_DECOMP(0x1DC6E8, DrawAllEffects_1DC6E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t update = arg(ctx, 0);
    Frame f(ctx, 0x60);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const uint32_t table = 0x730FD8u;
    auto get = [&](uint32_t state, uint32_t out) { call(rdram, ctx, runtime, g.ld32(table + 0x14u), {state, out}); };
    auto set = [&](uint32_t state, uint32_t value) { call(rdram, ctx, runtime, g.ld32(table + 0x10u), {state, value}); };
    get(8u, f.at(0));
    get(0xAu, f.at(4u));
    get(0xBu, f.at(8u));
    get(0x14u, f.at(0xCu));
    set(8u, 0);
    call(rdram, ctx, runtime, 0x1DD078u, {});
    if (g.ld32(0x33E644u) != 0 && update != 0)
        call(rdram, ctx, runtime, 0x1DCAB8u, {});
    for (uint32_t e = g.ld32(0x33E668u); e != 0; e = g.ld32(e + g.ld32(0x33E664u) + 0x20u))
        call(rdram, ctx, runtime, 0x1DC588u, {e});
    set(8u, g.ld32(f.at(0)) != 0 ? 1u : 0u);
    set(0xAu, g.ld32(f.at(4u)));
    set(0xBu, g.ld32(f.at(8u)));
    set(0x14u, g.ld32(f.at(0xCu)));
    set(0xAu, 5u);
    set(0xBu, 6u);
    g.st32(0x33E668u, 0);
    setReg64(ctx, 31, g.ld64(f.at(0x10u)));
    retVoid(ctx);
}
} // namespace fn_001dc6e8

// ===== 0x1DC868 DrawWithBlend_1DC868 (was 001dc868_DrawWithBlend_1DC868.cpp) =====
// 0x1DC868 DrawWithBlend(object): draws an object with its own blend settings. Render states 2 and 3 are read
// (GetEngineInfo2314C0) and kept; state 2 = 0x7F00006A and the device call at [0x730FE8] gets (8, 1) before the
// object is drawn ([0x33E670](object), its extension at [0x33E664] marked +0x1C = 1) and (8, 0) after. Then state 2
// = the extension's first word's low 9 bits at bit 23 (masked to the top byte) | 0x64, state 3 = 3 when the
// extension's +4 half is 4 (else 0x80B), the object is drawn again the same way, and both states are put back.
#include "ps2x_decomp.h"
namespace fn_001dc868 {
PS2X_DECOMP(0x1DC868, DrawWithBlend, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const int saves[5][2] = {{17, 0x40}, {16, 0x50}, {18, 0x30}, {19, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto renderState = [&](uint32_t state, uint32_t value) {
        setReg(ctx, 4, state);
        setReg(ctx, 5, value);
        callAt(0x2312A8u); // SetRenderState2312A8
    };
    const uint32_t saved = frame.at(0u);
    setReg(ctx, 17, object);
    setReg(ctx, 16, 0x730000u);
    setReg(ctx, 19, 0x730000u);
    setReg(ctx, 4, 2u);
    setReg(ctx, 5, saved);
    callAt(0x2314C0u); // GetEngineInfo2314C0 (2, &saved[0])
    setReg(ctx, 18, 0x340000u);
    setReg(ctx, 4, 3u);
    setReg(ctx, 5, saved | 4u);
    callAt(0x2314C0u); // GetEngineInfo2314C0 (3, &saved[1])
    renderState(2u, 0x7F00006Au);
    const auto device = [&](uint32_t on) {
        setReg(ctx, 3, 0x730FD8u);
        setReg(ctx, 4, 8u);
        setReg(ctx, 5, on);
        callAt(g.ld32(0x730FE8u));
    };
    setReg(ctx, 16, 0x730FD8u);
    device(1u);
    const auto drawObject = [&]() {
        const uint32_t ext = g.ld32(0x33E664u);
        setReg(ctx, 3, ext);
        setReg(ctx, 2, ext);
        if (object == 0)
            return;
        setReg(ctx, 16, object + ext);
        setReg(ctx, 3, 0x340000u);
        setReg(ctx, 4, object);
        callAt(g.ld32(0x33E670u));
        g.st32(object + ext + 0x1Cu, 1u);
        setReg(ctx, 2, 1u);
    };
    drawObject();
    setReg(ctx, 2, g.ld32(0x730FE8u));
    device(0u);
    const uint32_t ext = g.ld32(0x33E664u);
    renderState(2u, ((g.ld32(object + ext) << 23) & 0xFF000000u) | 0x64u);
    const uint32_t ext2 = g.ld32(0x33E664u);
    renderState(3u, g.ld16(object + ext2 + 4u) == 4u ? 3u : 0x80Bu);
    drawObject();
    renderState(2u, g.ld32(saved));
    renderState(3u, g.ld32(saved + 4u));
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    retVoid(ctx);
}
} // namespace fn_001dc868

// ===== 0x1DC9E8 SetSlot33E664State (was 001dc9e8_SetSlot33E664State.cpp) =====
// 0x1DC9E8 SetSlot33E664State(obj, state): stores state in obj's slot (obj + word at 0x33E664, the offset re-read each
// time). Nothing else when obj is 0 or the state is the same. Leaving state 0xFF: slot+0x2C = obj+0x48, obj+0x48 =
// 0x1DCC80, slot+4 = slot+0x10, slot+0x10 = 6. Going into 0xFF: obj+0x48 = slot+0x2C (0x2544B8 when that is 0),
// slot+0x10 = slot+4, slot+4 = 0. v0 is left as the code leaves it.
#include "ps2x_decomp.h"
namespace fn_001dc9e8 {
PS2X_DECOMP(0x1DC9E8, SetSlot33E664State, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), state = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg64(ctx, 6, obj64);
    setReg(ctx, 7, 0x340000u);
    if (obj64 == 0)
        return retVoid(ctx);
    const auto slot = [&] { return obj + g.ld32(0x33E664u); };
    uint32_t p = slot();
    const uint32_t old = g.ld32(p);
    setReg(ctx, 3, old);
    g.st32(p, static_cast<uint32_t>(state));
    setReg(ctx, 2, p);
    if (sext(old) == state)
        return retVoid(ctx);
    if (old == 0xFFu)
    {
        setReg(ctx, 2, g.ld32(0x33E664u));
        if (state == 0xFFu)
            return retVoid(ctx);
        const uint32_t saved = g.ld32(obj + 0x48u);
        setReg(ctx, 4, saved);
        g.st32(slot() + 0x2Cu, saved);
        g.st32(obj + 0x48u, 0x1DCC80u);
        p = slot();
        const uint32_t prev = g.ld32(p + 0x10u);
        setReg(ctx, 4, prev);
        g.st32(p + 4u, prev);
        p = slot();
        setReg(ctx, 5, 6);
        setReg(ctx, 3, 0x1DCC80u);
        g.st32(p + 0x10u, 6);
        setReg(ctx, 2, p);
        return retVoid(ctx);
    }
    setReg(ctx, 2, 0xFFu);
    if (state != 0xFFu)
    {
        setReg(ctx, 2, g.ld32(0x33E664u));
        return retVoid(ctx);
    }
    uint32_t back = g.ld32(slot() + 0x2Cu);
    g.st32(obj + 0x48u, back);
    if (back == 0)
    {
        back = 0x2544B8u;
        g.st32(obj + 0x48u, back);
    }
    p = slot();
    const uint32_t cur = g.ld32(p + 4u);
    setReg(ctx, 4, cur);
    g.st32(p + 0x10u, cur);
    p = slot();
    g.st32(p + 4u, 0);
    setReg(ctx, 2, p);
    retVoid(ctx);
}
} // namespace fn_001dc9e8

// ===== 0x1DCAB8 SortByDepth_1DCAB8 (was 001dcab8_SortByDepth_1DCAB8.cpp) =====
// 0x1DCAB8 SortByDepth_1DCAB8(): takes the pending list *0x33E668 (each node's link block at node + *0x33E664:
// +0x20 next) and sorts it by depth (the node's +0x2C/+0x30/+0x34 dotted with the camera vector +0x30 of
// *(*0x730FC8 + 4), kept at link +0x28) into a tree (+0x20 nearer, +0x24 farther); then rebuilds *0x33E668 from
// the tree, the nearer side of each node through 0x1DD4A8(left), so that the farthest node ends up first.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001dcab8 {
PS2X_DECOMP(0x1DCAB8, SortByDepth_1DCAB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kList = 0x33E668u, kLink = 0x33E664u;
    uint32_t node = g.ld32(kList);
    if (node == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    const uint32_t cam = g.ld32(g.ld32(0x730FC8u) + 4u) + 0x30u;
    uint32_t root = 0;
    do
    {
        const float depth = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(cam), g.ldf(node + 0x2Cu)), FPU_MUL_S(g.ldf(cam + 4u), g.ldf(node + 0x30u))),
                                      FPU_MUL_S(g.ldf(cam + 8u), g.ldf(node + 0x34u)));
        ctx->f[0] = g.ldf(node + 0x34u);
        const uint32_t next = g.ld32(node + g.ld32(kLink) + 0x20u);
        g.stf(node + g.ld32(kLink) + 0x28u, depth);
        g.st32(node + g.ld32(kLink) + 0x20u, 0);
        g.st32(node + g.ld32(kLink) + 0x24u, 0);
        if (root == 0)
        {
            root = node;
        }
        else
        {
            const uint32_t off = g.ld32(kLink);
            setReg(ctx, 6, off);
            uint32_t parent = root;
            bool nearer;
            for (;;)
            {
                ctx->f[0] = g.ldf(parent + off + 0x28u);
                nearer = FPU_C_OLT_S(depth, ctx->f[0]);
                const uint32_t child = g.ld32(parent + off + (nearer ? 0x20u : 0x24u));
                if (child == 0)
                    break;
                parent = child;
            }
            setReg(ctx, 5, parent);
            g.st32(parent + g.ld32(kLink) + (nearer ? 0x20u : 0x24u), node);
        }
        node = next;
    } while (node != 0);
    setReg(ctx, 7, 0x340000u);
    setReg(ctx, 8, cam);
    setReg(ctx, 9, root);
    setReg(ctx, 10, 0);
    setReg(ctx, 11, 0x340000u);
    g.st32(kList, 0);
    uint32_t cur = root;
    do
    {
        const uint32_t nearer = g.ld32(cur + g.ld32(kLink) + 0x20u);
        const uint32_t farther = g.ld32(cur + g.ld32(kLink) + 0x24u);
        if (nearer != 0)
            call(rdram, ctx, runtime, 0x1DD4A8u, {nearer});
        g.st32(cur + g.ld32(kLink) + 0x20u, g.ld32(kList));
        g.st32(kList, cur);
        cur = farther;
    } while (cur != 0);
    ret(ctx, g.ld32(kLink));
}
} // namespace fn_001dcab8

// ===== 0x1DCC38 GetEntry14 (was 001dcc38_GetEntry14.cpp) =====
// 0x1DCC38 GetEntry14(off): the word +0x14 of the entry at off + the base held at 0x33E664; 0 for off = 0.
#include "ps2x_decomp.h"
namespace fn_001dcc38 {
PS2X_DECOMP(0x1DCC38, GetEntry14, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t off = arg(ctx, 0);
    if (reg64(ctx, 4) == 0)
        return ret(ctx, 0);
    ret(ctx, g.ld32(off + g.ld32(0x33E664u) + 0x14));
}
} // namespace fn_001dcc38

// ===== 0x1DCC58 TakeSlotField1C (was 001dcc58_TakeSlotField1C.cpp) =====
// 0x1DCC58 TakeSlotField1C(obj): 0 for a null obj (whole register); else s = obj + (word at 0x33E664), returns
// s+0x1C and clears it.
#include "ps2x_decomp.h"
namespace fn_001dcc58 {
PS2X_DECOMP(0x1DCC58, TakeSlotField1C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 4) == 0)
        return ret(ctx, 0);
    const uint32_t s = arg(ctx, 0) + g.ld32(0x33E664u);
    const uint32_t v = g.ld32(s + 0x1Cu);
    g.st32(s + 0x1Cu, 0);
    ret(ctx, v);
}
} // namespace fn_001dcc58

// ===== 0x1DCC80 PushFreeSlot33E668 (was 001dcc80_PushFreeSlot33E668.cpp) =====
// 0x1DCC80 PushFreeSlot33E668(obj): pushes obj on the free list whose head is the word at 0x33E668: the link word at
// obj + (offset at 0x33E664) + 0x20 = the old head, head = obj. Returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001dcc80 {
PS2X_DECOMP(0x1DCC80, PushFreeSlot33E668, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t offset = g.ld32(0x33E664u);
    const uint32_t head = g.ld32(0x33E668u);
    g.st32(obj + offset + 0x20u, head);
    g.st32(0x33E668u, obj);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_001dcc80

// ===== 0x1DCCA8 SetSlotField14IfEmpty (was 001dcca8_SetSlotField14IfEmpty.cpp) =====
// 0x1DCCA8 SetSlotField14IfEmpty(obj, x): s = obj + (offset at 0x33E664); if the word at s+0x14 is 0, it becomes x.
// Returns the old word.
#include "ps2x_decomp.h"
namespace fn_001dcca8 {
PS2X_DECOMP(0x1DCCA8, SetSlotField14IfEmpty, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0) + g.ld32(0x33E664u);
    const uint32_t old = g.ld32(s + 0x14u);
    if (old == 0)
        g.st32(s + 0x14u, arg(ctx, 1));
    ret(ctx, old);
}
} // namespace fn_001dcca8

// ===== 0x1DCCD8 FlagIfAtBase_1DCCD8 (was 001dccd8_FlagIfAtBase_1DCCD8.cpp) =====
// 0x1DCCD8 FlagIfAtBase_1DCCD8(obj, out): asks GetAtBase33E6D4(obj, out); when it answers non-zero, *out = 1.
// Returns obj.
// (Its funcs2 start 0x1DCCC8 is the previous function's last words.)
#include "ps2x_decomp.h"
namespace fn_001dccd8 {
PS2X_DECOMP(0x1DCCD8, FlagIfAtBase_1DCCD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x0u)), &ctx->r[31], 8);
    const uint64_t obj = reg64(ctx, 4), out = reg64(ctx, 5);
    setReg64(ctx, 16, obj);
    setReg64(ctx, 17, out);
    call(rdram, ctx, runtime, 0x1E0438u, {}); // GetAtBase33E6D4(obj, out)
    const uint64_t found = reg64(ctx, 2);
    setReg(ctx, 2, 1u);
    if (found != 0)
        g.st32(static_cast<uint32_t>(out), 1u);
    setReg64(ctx, 2, obj);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001dccd8

// ===== 0x1DCD18 CountSlot1E0450 (was 001dcd18_CountSlot1E0450.cpp) =====
// 0x1DCD18 CountSlot1E0450(obj, count): only while *count < 2: if 0x1E0468(obj) is negative and the byte at obj+7
// is below 0xFF, *count = 1; then if n = 0x1E0450(obj) is not 0, *count = 0x1E0450(obj) + 1 (asked again). Returns
// obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001dcd18 {
PS2X_DECOMP(0x1DCD18, CountSlot1E0450, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    const uint32_t count = arg(ctx, 1);
    if (static_cast<int32_t>(g.ld32(count)) < 2)
    {
        call(rdram, ctx, runtime, 0x1E0468u, {obj});
        if (static_cast<int32_t>(reg(ctx, 2)) < 0 && g.ld8(obj + 7u) < 0xFFu)
            g.st32(count, 1);
        setReg64(ctx, 4, obj64);
        call(rdram, ctx, runtime, 0x1E0450u);
        if (reg64(ctx, 2) != 0)
        {
            setReg64(ctx, 4, obj64);
            call(rdram, ctx, runtime, 0x1E0450u);
            g.st32(count, reg(ctx, 2) + 1u);
        }
    }
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
} // namespace fn_001dcd18

// ===== 0x1DCD98 ToggleRenderState20 (was 001dcd98_ToggleRenderState20.cpp) =====
// 0x1DCD98 ToggleRenderState20(on): reads render state 20 (0x14) through the getter in the word at 0x730FEC
// (RwEngineInstance) into a word on the stack (0x40-byte frame: return address at +0x10, s1 at +0x20, s0 at +0x30).
// on: 0x33E640 = 3 and, if the state was 2, it is set to 3 (setter in the word at 0x730FE8); off: 0x33E640 = 2 and,
// if the state was 3, it is set to 2.
#include "ps2x_decomp.h"
namespace fn_001dcd98 {
PS2X_DECOMP(0x1DCD98, ToggleRenderState20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t on = reg64(ctx, 4);
    Frame f(ctx, 0x40);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t get = g.ld32(0x730FECu);
    setReg(ctx, 2, get);
    call(rdram, ctx, runtime, get, {0x14u, f.at(0)});
    setReg(ctx, 5, 0x340000u);
    const uint32_t mode = on != 0 ? 3u : 2u, from = on != 0 ? 2u : 3u;
    setReg(ctx, 3, mode);
    const uint32_t state = g.ld32(f.at(0));
    setReg(ctx, 4, state);
    setReg(ctx, 2, from);
    g.st32(0x33E640u, mode);
    if (state == from)
    {
        const uint32_t set = g.ld32(0x730FE8u);
        setReg(ctx, 2, set);
        call(rdram, ctx, runtime, set, {0x14u, mode});
    }
    retVoid(ctx);
}
} // namespace fn_001dcd98

// ===== 0x1DCE30 ReturnSelf_1DCE30 (was 001dce30_ReturnSelf_1DCE30.cpp) =====
// 0x1DCE30 ReturnSelf_1DCE30(obj): returns obj (a vtable stub).
#include "ps2x_decomp.h"
namespace fn_001dce30 {
PS2X_DECOMP(0x1DCE30, ReturnSelf_1DCE30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, arg(ctx, 0));
}
} // namespace fn_001dce30

// ===== 0x1DCE38 SetHandler48To1DCC80 (was 001dce38_SetHandler48To1DCC80.cpp) =====
// 0x1DCE38 SetHandler48To1DCC80(obj): obj+0x48 = 0x1DCC80 (a game function), and +8 of the entry at obj + the offset
// held at 0x33E664 = 1 (v0 keeps the upper half of that address).
#include "ps2x_decomp.h"
namespace fn_001dce38 {
PS2X_DECOMP(0x1DCE38, SetHandler48To1DCC80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x48, 0x1DCC80u); // (the code then tests that address for 0 and would store 0x2544B8: it never is)
    g.st32(obj + g.ld32(0x33E664u) + 8, 1);
    ret(ctx, 0x340000u);
}
} // namespace fn_001dce38

// ===== 0x1DCE70 StartSlotMode2 (was 001dce70_StartSlotMode2.cpp) =====
// 0x1DCE70 StartSlotMode2(obj, value): obj+0x48 = 0x1DCC80 (a handler); s = obj + (word at 0x33E664): s+0x18 =
// value, then (offset read again) s+8 = 2. Returns the first s.
#include "ps2x_decomp.h"
namespace fn_001dce70 {
PS2X_DECOMP(0x1DCE70, StartSlotMode2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x48u, 0x1DCC80u);
    const uint32_t s = obj + g.ld32(0x33E664u);
    g.st32(s + 0x18u, arg(ctx, 1));
    g.st32(obj + g.ld32(0x33E664u) + 8u, 2);
    ret(ctx, s);
}
} // namespace fn_001dce70

// ===== 0x1DCEC0 StartSlotMode3 (was 001dcec0_StartSlotMode3.cpp) =====
// 0x1DCEC0 StartSlotMode3(obj, value): as 0x1DCE70 with mode 3.
#include "ps2x_decomp.h"
namespace fn_001dcec0 {
PS2X_DECOMP(0x1DCEC0, StartSlotMode3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x48u, 0x1DCC80u);
    const uint32_t s = obj + g.ld32(0x33E664u);
    g.st32(s + 0x18u, arg(ctx, 1));
    g.st32(obj + g.ld32(0x33E664u) + 8u, 3);
    ret(ctx, s);
}
} // namespace fn_001dcec0

// ===== 0x1DCF10 StartSlotMode4 (was 001dcf10_StartSlotMode4.cpp) =====
// 0x1DCF10 StartSlotMode4(obj, value): as 0x1DCE70 with mode 4.
#include "ps2x_decomp.h"
namespace fn_001dcf10 {
PS2X_DECOMP(0x1DCF10, StartSlotMode4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x48u, 0x1DCC80u);
    const uint32_t s = obj + g.ld32(0x33E664u);
    g.st32(s + 0x18u, arg(ctx, 1));
    g.st32(obj + g.ld32(0x33E664u) + 8u, 4);
    ret(ctx, s);
}
} // namespace fn_001dcf10

// ===== 0x1DCF60 RunSlotHook33E670 (was 001dcf60_RunSlotHook33E670.cpp) =====
// 0x1DCF60 RunSlotHook33E670(obj): for a non-null obj (whole register): the function at 0x33E670 is called with obj,
// then the word at obj + (offset at 0x33E664) + 0x1C = 1. Returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001dcf60 {
PS2X_DECOMP(0x1DCF60, RunSlotHook33E670, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    if (obj64 == 0)
    {
        setReg64(ctx, 2, obj64);
        retVoid(ctx);
        return;
    }
    const uint32_t s = static_cast<uint32_t>(obj64) + g.ld32(0x33E664u);
    setReg(ctx, 2, g.ld32(s + 0x18u));
    setReg(ctx, 3, 0x340000u);
    const uint32_t fn = g.ld32(0x33E670u);
    setReg(ctx, 2, fn);
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, fn);
    g.st32(s + 0x1Cu, 1);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
} // namespace fn_001dcf60

// ===== 0x1DCFD0 ClearGlobal33E668 (was 001dcfd0_ClearGlobal33E668.cpp) =====
// 0x1DCFD0 ClearGlobal33E668(): the word at 0x33E668 = 0.
#include "ps2x_decomp.h"
namespace fn_001dcfd0 {
PS2X_DECOMP(0x1DCFD0, ClearGlobal33E668, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x33E668u, 0u);
    retVoid(ctx);
}
} // namespace fn_001dcfd0

// ===== 0x1DCFE0 RegisterPluginA06 (was 001dcfe0_RegisterPluginA06.cpp) =====
// 0x1DCFE0 RegisterPluginA06(): the RenderWare plugin 0xA06: if 0x255F90(0xA06) already gives its offset (kept at
// 0x33E664), returns 1. Else registers it: offset = 0x255E78(0x30 bytes, 0xA06, constructor 0x1DD530, destructor
// 0x1DD5D8, copy 0x1DC110) (kept at 0x33E664); returns 0 if that fails, else whether the stream registration
// 0x255F08(0xA06, read 0x1DD620, write 0x1DD708, size 0x1DD788) gave the same offset.
#include "ps2x_decomp.h"
namespace fn_001dcfe0 {
PS2X_DECOMP(0x1DCFE0, RegisterPluginA06, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x255F90u, {0xA06u});
    g.st32(0x33E664u, reg(ctx, 2));
    if (static_cast<int32_t>(reg(ctx, 2)) >= 0)
    {
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x255E78u, {0x30u, 0xA06u, 0x1DD530u, 0x1DD5D8u, 0x1DC110u});
    g.st32(0x33E664u, reg(ctx, 2));
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x255F08u, {0xA06u, 0x1DD620u, 0x1DD708u, 0x1DD788u});
    const uint64_t offset = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(0x33E664u))));
    setReg(ctx, 3, static_cast<uint32_t>(offset));
    ret(ctx, reg64(ctx, 2) == offset ? 1u : 0u);
}
} // namespace fn_001dcfe0

// ===== 0x1DD078 Call2314C0Kind2 (was 001dd078_Call2314C0Kind2.cpp) =====
// 0x1DD078 Call2314C0Kind2(): 0x2314C0(2, 0x33E67C).
#include "ps2x_decomp.h"
namespace fn_001dd078 {
PS2X_DECOMP(0x1DD078, Call2314C0Kind2, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x2314C0u, {2u, 0x33E67Cu});
    retVoid(ctx);
}
} // namespace fn_001dd078

// ===== 0x1DD0A0 BeginDraw33E664 (was 001dd0a0_BeginDraw33E664.cpp) =====
// 0x1DD0A0 BeginDraw33E664(obj): sets render states (10, 5) and (11, 6) through the function in the word at 0x730FE8
// (RwEngineInstance); then if obj is set, calls the hook in the word at 0x33E670 with obj and sets the word at +0x1C
// of its slot (obj + word at 0x33E664) to 1, returning 1.
#include "ps2x_decomp.h"
namespace fn_001dd0a0 {
PS2X_DECOMP(0x1DD0A0, BeginDraw33E664, ps2x_decomp::Calls)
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
    call(rdram, ctx, runtime, fn, {0xBu, 6u});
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
} // namespace fn_001dd0a0

// ===== 0x1DD138 BeginDraw33E664_2 (was 001dd138_BeginDraw33E664_2.cpp) =====
// 0x1DD138 BeginDraw33E664_2(obj): sets render states (10, 5) and (11, 6) through the function in the word at 0x730FE8
// (RwEngineInstance); then if obj is set, calls the hook in the word at 0x33E670 with obj and sets the word at +0x1C
// of its slot (obj + word at 0x33E664) to 1, returning 1.
#include "ps2x_decomp.h"
namespace fn_001dd138 {
PS2X_DECOMP(0x1DD138, BeginDraw33E664_2, ps2x_decomp::Calls)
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
    call(rdram, ctx, runtime, fn, {0xBu, 6u});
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
} // namespace fn_001dd138
