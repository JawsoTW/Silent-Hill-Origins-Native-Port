// Hand-written game functions 0x17E5D8 to 0x181060 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x17E5D8 GetTable3388B8
//   0x17E5F0 LookupValue_17E5F0
//   0x17E668 ApplyTableEntry3388B8
//   0x17E6E0 Destruct_17E6E0
//   0x17E788 Call1804A8_17E788
//   0x17E7A8 CompareFloat40
//   0x17E808 GetTable3388F0
//   0x17E820 LookupValue_17E820
//   0x17E898 ApplyTableEntry3388F0
//   0x17E910 Destruct_17E910
//   0x17E9B8 Call1805D0_17E9B8
//   0x17E9D8 StaticConstructors_17E9D8
//   0x17E9F8 StaticDestructors_17E9F8
//   0x17EA18 ResetOptions_17EA18
//   0x17EAE0 LoadSettings_17EAE0
//   0x17F0F0 PublishSettings_17F0F0
//   0x17F510 ResetAll_17F510
//   0x17F570 CallGetFloat10_17F570
//   0x17F598 CallGetFloat14_17F598
//   0x17F5C0 CallGetFloat18_17F5C0
//   0x17F600 Global338974_17F600
//   0x17F618 Global338980_17F618
//   0x17F628 Global338984_17F628
//   0x17F638 Global338988_17F638
//   0x17F648 Global33898C_17F648
//   0x17F658 Global338990_17F658
//   0x17F668 Global338994_17F668
//   0x17F678 Global338998_17F678
//   0x17F688 Global33899C_17F688
//   0x17F698 Global3389A4_17F698
//   0x17F6A8 CallWithGlobal3382F0_17F6A8
//   0x17F6D0 ForwardGlobal_17F6D0
//   0x17F6F8 ForwardGlobal_17F6F8
//   0x17F728 Call1E48E0Ex_17F728
//   0x17F758 SetGlobal338980Call178A00
//   0x17F790 SetGlobal338984_17F790
//   0x17F7A0 SetGlobal338988_17F7A0
//   0x17F7B0 SetGlobal33898C_17F7B0
//   0x17F7C0 SetGlobal338990_17F7C0
//   0x17F7D0 SetGlobal338994Call158808
//   0x17F820 CallSetGlobal33E700Ex_17F820
//   0x17F840 CallGlobal33861CThenSetGlobal338614_17F840
//   0x17F878 SelectEntry3389A4
//   0x17F8F0 Construct_17F8F0
//   0x17FBA8 Destruct_17FBA8
//   0x17FD58 ReadSettings_17FD58
//   0x17FF20 HandleMessage_17FF20
//   0x180158 UpdateStatPercentages_180158
//   0x1802F8 StaticRefs_1802F8
//   0x180450 New17F8F0_180450
//   0x1804A8 AddToList3389E8
//   0x180538 RemoveFromList3389E8
//   0x1805D0 AddToList3389EC
//   0x180660 RemoveFromList3389EC
//   0x1806F0 ClearFields_1806F0
//   0x180720 GetTable735080
//   0x180740 FindById3389EC
//   0x180798 StaticConstructors_180798
//   0x1807B8 StaticDestructors_1807B8
//   0x1807D8 OpenMovie_1807D8
//   0x180A38 Stop_180A38
//   0x180B88 FileStatics_180B88
//   0x180C00 Construct_180C00
//   0x180CA0 SetVtableAndCall_180CA0
//   0x180CD0 HandleMessage_180CD0
//   0x180D48 DoNothing_180D48
//   0x180D50 InitOnce_180D50
//   0x180DA8 InitOnce_180DA8
//   0x180DF8 Call1807D8On6BFA38
//   0x180E70 Set_180E70
//   0x180ED8 Clear_180ED8
//   0x180F38 Get_180F38
//   0x180F90 IsSet_180F90
//   0x180FF0 IsReady_6BFA38
//   0x181060 SetValue_181060

// ===== 0x17E5D8 GetTable3388B8 (was 0017e5d8_GetTable3388B8.cpp) =====
// 0x17E5D8 GetTable3388B8(value): the index-th word of the table at 0x3388B8.
#include "ps2x_decomp.h"
namespace fn_0017e5d8 {
PS2X_DECOMP(0x17E5D8, GetTable3388B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, g.ld32(0x3388B8u + (value << 2)));
}
} // namespace fn_0017e5d8

// ===== 0x17E5F0 LookupValue_17E5F0 (was 0017e5f0_LookupValue_17E5F0.cpp) =====
// 0x17E5F0 LookupValue_17E5F0(i): looks up entry i of the table at 0x3388B8 under the current item
// (the word at 0x33885C): r = func_1F48D0 (0x1F48D0)(), then func_1F4F58 (0x1F4F58)(r, current, 0), then
// func_1F4D20 (0x1F4D20)(that, entry, &value); returns value (0 when a step finds nothing)
#include "ps2x_decomp.h"
namespace fn_0017e5f0 {
PS2X_DECOMP(0x17E5F0, LookupValue_17E5F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t at = (arg(ctx, 0) << 2) + 0x3388B8u;
    const uint32_t entry = g.ld32(at), current = g.ld32(0x33885Cu);
    g.st32(frame.at(0), 0);
    if (const uint32_t r = call(rdram, ctx, runtime, 0x1F48D0u, {at}))
    {
        if (const uint32_t node = call(rdram, ctx, runtime, 0x1F4F58u, {r, current, 0}))
            call(rdram, ctx, runtime, 0x1F4D20u, {node, entry, frame.at(0)});
    }
    ret(ctx, g.ld32(frame.at(0)));
}
} // namespace fn_0017e5f0

// ===== 0x17E668 ApplyTableEntry3388B8 (was 0017e668_ApplyTableEntry3388B8.cpp) =====
// 0x17E668 ApplyTableEntry3388B8(index, x): with the current object from func_1F48D0 (0x1F48D0)(&table[index])
// (table at 0x3388B8), func_1F4F58 (0x1F4F58)(it, the word 0x33885C, 1) and, when that gives one,
// Call1F5080Mode1Ref (0x1F4BB8)(that, table[index], x)
#include "ps2x_decomp.h"
namespace fn_0017e668 {
PS2X_DECOMP(0x17E668, ApplyTableEntry3388B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 5);
    const uint32_t slot = (arg(ctx, 0) << 2) + 0x3388B8u;
    const uint32_t key = g.ld32(0x33885Cu);
    const uint32_t entry = g.ld32(slot);
    call(rdram, ctx, runtime, 0x1F48D0u, {slot});
    const uint64_t current = reg64(ctx, 2);
    if (current == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg64(ctx, 4, current);
    setReg(ctx, 5, key);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x1F4F58u);
    const uint64_t found = reg64(ctx, 2);
    if (found == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg64(ctx, 4, found);
    setReg(ctx, 5, entry);
    setReg64(ctx, 6, x);
    call(rdram, ctx, runtime, 0x1F4BB8u);
    retVoid(ctx);
}
} // namespace fn_0017e668

// ===== 0x17E6E0 Destruct_17E6E0 (was 0017e6e0_Destruct_17E6E0.cpp) =====
// 0x17E6E0 Destruct_17E6E0(obj, flags): vtable +0x30 = 0x697A58; takes obj off its registry list (RemoveFromList3389E8 (0x180538)(obj)),
// frees the buffers +0x44, +0x48, +0x4C, +0x50 (OperatorDelete (0x2022E0)) where set and clears them; then the base func_1FC470
// (0x1FC470)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0017e6e0 {
PS2X_DECOMP(0x17E6E0, Destruct_17E6E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x30, 0x697A58u);
    call(rdram, ctx, runtime, 0x180538u);
    for (const uint32_t off : {0x44u, 0x48u, 0x4Cu, 0x50u})
    {
        if (const uint32_t buffer = g.ld32(obj + off); buffer != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u, {buffer});
            g.st32(obj + off, 0);
        }
    }
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FC470u);
    retVoid(ctx);
}
} // namespace fn_0017e6e0

// ===== 0x17E788 Call1804A8_17E788 (was 0017e788_Call1804A8_17E788.cpp) =====
// 0x17E788 Call1804A8_17E788(a0, a1, a2, a3): func_1804A8 (0x1804A8) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_0017e788 {
PS2X_DECOMP(0x17E788, Call1804A8_17E788, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1804A8u);
    retVoid(ctx);
}
} // namespace fn_0017e788

// ===== 0x17E7A8 CompareFloat40 (was 0017e7a8_CompareFloat40.cpp) =====
// 0x17E7A8 CompareFloat40(obj): t = float obj->+0x38 of the table at 0x6BF9A0. 1 if +0x40 < t (obj+0x3C set) or t <
// +0x40 (+0x3C clear), else 0 (f0 = +0x40).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0017e7a8 {
PS2X_DECOMP(0x17E7A8, CompareFloat40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t dir = g.ld32(obj + 0x3C);
    ctx->f[1] = g.ldf((g.ld32(obj + 0x38) << 2) + 0x6BF9A0u);
    ctx->f[0] = g.ldf(obj + 0x40);
    const bool c = dir != 0 ? FPU_C_LT_S(ctx->f[0], ctx->f[1]) : FPU_C_LT_S(ctx->f[1], ctx->f[0]);
    ret(ctx, setCC(ctx, c) ? 1 : 0);
}
} // namespace fn_0017e7a8

// ===== 0x17E808 GetTable3388F0 (was 0017e808_GetTable3388F0.cpp) =====
// 0x17E808 GetTable3388F0(value): the index-th word of the table at 0x3388F0.
#include "ps2x_decomp.h"
namespace fn_0017e808 {
PS2X_DECOMP(0x17E808, GetTable3388F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, g.ld32(0x3388F0u + (value << 2)));
}
} // namespace fn_0017e808

// ===== 0x17E820 LookupValue_17E820 (was 0017e820_LookupValue_17E820.cpp) =====
// 0x17E820 LookupValue_17E820(i): looks up entry i of the table at 0x3388F0 under the current item
// (the word at 0x338860): r = func_1F48D0 (0x1F48D0)(), then func_1F4F58 (0x1F4F58)(r, current, 0), then
// func_1F4D20 (0x1F4D20)(that, entry, &value); returns value (0 when a step finds nothing)
#include "ps2x_decomp.h"
namespace fn_0017e820 {
PS2X_DECOMP(0x17E820, LookupValue_17E820, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t at = (arg(ctx, 0) << 2) + 0x3388F0u;
    const uint32_t entry = g.ld32(at), current = g.ld32(0x338860u);
    g.st32(frame.at(0), 0);
    if (const uint32_t r = call(rdram, ctx, runtime, 0x1F48D0u, {at}))
    {
        if (const uint32_t node = call(rdram, ctx, runtime, 0x1F4F58u, {r, current, 0}))
            call(rdram, ctx, runtime, 0x1F4D20u, {node, entry, frame.at(0)});
    }
    ret(ctx, g.ld32(frame.at(0)));
}
} // namespace fn_0017e820

// ===== 0x17E898 ApplyTableEntry3388F0 (was 0017e898_ApplyTableEntry3388F0.cpp) =====
// 0x17E898 ApplyTableEntry3388F0(index, x): as ApplyTableEntry3388B8 with the table at 0x3388F0 and the key word
// 0x338860: func_1F48D0 (0x1F48D0)(&table[index]), func_1F4F58 (0x1F4F58)(it, key, 1), then Call1F5080Mode1Ref
// (0x1F4BB8)(that, table[index], x)
#include "ps2x_decomp.h"
namespace fn_0017e898 {
PS2X_DECOMP(0x17E898, ApplyTableEntry3388F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 5);
    const uint32_t slot = (arg(ctx, 0) << 2) + 0x3388F0u;
    const uint32_t key = g.ld32(0x338860u);
    const uint32_t entry = g.ld32(slot);
    call(rdram, ctx, runtime, 0x1F48D0u, {slot});
    const uint64_t current = reg64(ctx, 2);
    if (current == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg64(ctx, 4, current);
    setReg(ctx, 5, key);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x1F4F58u);
    const uint64_t found = reg64(ctx, 2);
    if (found == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg64(ctx, 4, found);
    setReg(ctx, 5, entry);
    setReg64(ctx, 6, x);
    call(rdram, ctx, runtime, 0x1F4BB8u);
    retVoid(ctx);
}
} // namespace fn_0017e898

// ===== 0x17E910 Destruct_17E910 (was 0017e910_Destruct_17E910.cpp) =====
// 0x17E910 Destruct_17E910(obj, flags): vtable +0x30 = 0x697A18; takes obj off its registry list (RemoveFromList3389EC (0x180660)(obj)),
// frees the buffers +0x3C, +0x40, +0x44, +0x48 (OperatorDelete (0x2022E0)) where set and clears them; then the base func_1FC470
// (0x1FC470)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0017e910 {
PS2X_DECOMP(0x17E910, Destruct_17E910, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x30, 0x697A18u);
    call(rdram, ctx, runtime, 0x180660u);
    for (const uint32_t off : {0x3Cu, 0x40u, 0x44u, 0x48u})
    {
        if (const uint32_t buffer = g.ld32(obj + off); buffer != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u, {buffer});
            g.st32(obj + off, 0);
        }
    }
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FC470u);
    retVoid(ctx);
}
} // namespace fn_0017e910

// ===== 0x17E9B8 Call1805D0_17E9B8 (was 0017e9b8_Call1805D0_17E9B8.cpp) =====
// 0x17E9B8 Call1805D0_17E9B8(a0, a1, a2, a3): func_1805D0 (0x1805D0) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_0017e9b8 {
PS2X_DECOMP(0x17E9B8, Call1805D0_17E9B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1805D0u);
    retVoid(ctx);
}
} // namespace fn_0017e9b8

// ===== 0x17E9D8 StaticConstructors_17E9D8 (was 0017e9d8_StaticConstructors_17E9D8.cpp) =====
// 0x17E9D8 StaticConstructors_17E9D8(): runs the static constructors of one source file: func_17E220 (0x17E220)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017e9d8 {
PS2X_DECOMP(0x17E9D8, StaticConstructors_17E9D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x17E220u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0017e9d8

// ===== 0x17E9F8 StaticDestructors_17E9F8 (was 0017e9f8_StaticDestructors_17E9F8.cpp) =====
// 0x17E9F8 StaticDestructors_17E9F8(): runs the static destructors of one source file: func_17E220 (0x17E220)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017e9f8 {
PS2X_DECOMP(0x17E9F8, StaticDestructors_17E9F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x17E220u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0017e9f8

// ===== 0x17EA18 ResetOptions_17EA18 (was 0017ea18_ResetOptions_17EA18.cpp) =====
// 0x17EA18 ResetOptions_17EA18(): puts the option globals 0x338974-0x3389A4 back to their defaults through their
// setters: 0x338974 = 1, 0x338980 = 0 and SetGlobal338980Call178A00 (0x17F758)(0); 0x338984 = 1 (first 1 or 0 by
// GetWord_33EAC4 (0x1F3580)(), then 1 anyway), 0x33898C = 1, 0x338990 = 0x338994 = 0, 0x338988 = 1 and
// SetGlobal338994Call158808 (0x17F7D0)(0); 0x338998 = 1 and CallSetGlobal33E700Ex_17F820 (0x17F820)(1); 0x33899C = 0
// and 0x17F840 (0); 0x3389A0 = 0 and Call1E48E0Ex_17F728 (0x17F728)(0); 0x3389A4 = 0 and SelectEntry3389A4
// (0x17F878)(0).
#include "ps2x_decomp.h"
namespace fn_0017ea18 {
PS2X_DECOMP(0x17EA18, ResetOptions_17EA18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    g.st32(0x338974u, 1);
    g.st32(0x338980u, 0);
    call(rdram, ctx, runtime, 0x17F758u, {0});
    call(rdram, ctx, runtime, 0x1F3580u);
    g.st32(0x338984u, reg64(ctx, 2) != 0 ? 1u : 0u);
    g.st32(0x338984u, 1);
    g.st32(0x33898Cu, 1);
    g.st32(0x338990u, 0);
    g.st32(0x338994u, 0);
    g.st32(0x338988u, 1);
    call(rdram, ctx, runtime, 0x17F7D0u, {0});
    g.st32(0x338998u, 1);
    call(rdram, ctx, runtime, 0x17F820u, {1});
    g.st32(0x33899Cu, 0);
    call(rdram, ctx, runtime, 0x17F840u, {0});
    g.st32(0x3389A0u, 0);
    call(rdram, ctx, runtime, 0x17F728u, {0});
    g.st32(0x3389A4u, 0);
    call(rdram, ctx, runtime, 0x17F878u, {0});
    retVoid(ctx);
}
} // namespace fn_0017ea18

// ===== 0x17EAE0 LoadSettings_17EAE0 (was 0017eae0_LoadSettings_17EAE0.cpp) =====
// 0x17EAE0 LoadSettings_17EAE0(): reads the game's settings back from the shared variable group (the reverse of
// PublishSettings_17F0F0). Each value starts as its current setting in a stack slot; when the group (FindOrCreate_6B4144,
// then FindOrAddByName(.., 0x3389A8's name, 0) without creating it) is there, the named variable overwrites the slot
// (Call1F5340Kind5 for floats, Kind2 / Kind1 for words). Then:
//  - the sound bank 0x3382F0 gets its four floats back (0x10E920 / 0x10EA00 / 0x10EAE0 / 0x10EBC8, value in f12),
//  - 0x3389A0 (Kind2, then Nothing_1E48E0), 0x338974, 0x338980 (then Update1E48D8 of 0x33870C -> +0xC when set),
//    0x338984..0x338990, 0x338994 (then SetGlobalFloat338618(Global33861C, 5.0 when set else 1.0)), 0x338998
//    (then SetGlobal33E700_1E48F8), 0x33899C (then SetGlobal338614_158818(Global33861C, it)) and 0x3389A4 (Kind2;
//    1..4 picks the resource named at 0x338960 + 4 * it, whose first word goes to SetGlobal338484, else 0).
// Returns 1.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0017eae0 {
PS2X_DECOMP(0x17EAE0, LoadSettings_17EAE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t bank = 0x3382F0u, groupName = 0x3389A8u;
    // reads the named variable into `slot` with `getter` when the group has it
    const auto read = [&](uint32_t nameAt, uint32_t getter, uint32_t slot) {
        const uint32_t group = g.ld32(groupName), name = g.ld32(nameAt);
        const uint32_t root = call(rdram, ctx, runtime, 0x1F48D0u); // FindOrCreate_6B4144
        if (root == 0)
            return;
        const uint32_t var = call(rdram, ctx, runtime, 0x1F4F58u, {root, group, 0}); // FindOrAddByName
        if (var != 0)
            call(rdram, ctx, runtime, getter, {var, name, slot});
    };
    // a word setting: its slot starts as the setting, is read back and stored
    const auto word = [&](uint32_t setting, uint32_t nameAt, uint32_t getter, uint32_t slot) {
        g.st32(slot, g.ld32(setting));
        read(nameAt, getter, slot);
        g.st32(setting, g.ld32(slot));
        return g.ld32(slot);
    };
    constexpr uint32_t kFloat = 0x1F4DA0u, kWord2 = 0x1F4D48u, kWord1 = 0x1F4D20u; // Call1F5340Kind5 / Kind2 / Kind1

    const uint32_t floatGetters[4] = {0x10E900u, 0x10E908u, 0x10E910u, 0x10E918u}; // GetFloat10 / 14 / 18 / 1C
    for (uint32_t k = 0; k < 4; ++k)
    {
        call(rdram, ctx, runtime, floatGetters[k], {g.ld32(bank)});
        g.stf(frame.at(4 * k), ctx->f[0]);
    }
    for (uint32_t k = 0; k < 4; ++k)
        read(0x3389ACu + 4 * k, kFloat, frame.at(4 * k));
    const uint32_t floatSetters[4] = {0x10E920u, 0x10EA00u, 0x10EAE0u, 0x10EBC8u};
    for (uint32_t k = 0; k < 4; ++k)
    {
        ctx->f[12] = g.ldf(frame.at(4 * k));
        call(rdram, ctx, runtime, floatSetters[k], {g.ld32(bank)});
    }

    call(rdram, ctx, runtime, 0x1E48E0u, {word(0x3389A0u, 0x3389BCu, kWord2, frame.at(0x10))}); // Nothing_1E48E0
    word(0x338974u, 0x3389C0u, kWord1, frame.at(0x14));
    word(0x338980u, 0x3389C4u, kWord1, frame.at(0x18));
    if (const uint32_t world = g.ld32(g.ld32(0x33870Cu) + 0xC); world != 0)
        call(rdram, ctx, runtime, 0x178A00u, {world}); // Update1E48D8
    word(0x338984u, 0x3389C8u, kWord1, frame.at(0x1C));
    word(0x338988u, 0x3389CCu, kWord1, frame.at(0x20));
    word(0x33898Cu, 0x3389D0u, kWord1, frame.at(0x24));
    word(0x338990u, 0x3389D4u, kWord1, frame.at(0x28));
    word(0x338994u, 0x3389D8u, kWord1, frame.at(0x2C));
    {
        const uint32_t target = call(rdram, ctx, runtime, 0x1586D8u); // Global33861C_1586D8
        ctx->f[12] = g.ld32(0x338994u) != 0 ? fbits(0x40A00000u) : fbits(0x3F800000u);
        call(rdram, ctx, runtime, 0x158808u, {target}); // SetGlobalFloat338618
    }
    call(rdram, ctx, runtime, 0x1E48F8u, {word(0x338998u, 0x3389DCu, kWord1, frame.at(0x30))}); // SetGlobal33E700_1E48F8
    word(0x33899Cu, 0x3389E0u, kWord1, frame.at(0x34));
    {
        const uint32_t target = call(rdram, ctx, runtime, 0x1586D8u); // Global33861C_1586D8
        call(rdram, ctx, runtime, 0x158818u, {target, g.ld32(0x33899Cu)}); // SetGlobal338614_158818
    }
    // PS2RECOMP-QUIRK: blez tests the low 32 bits.
    const int32_t pick = int32_t(word(0x3389A4u, 0x3389E4u, kWord2, frame.at(0x38)));
    uint32_t chosen = 0;
    if (pick > 0 && pick < 5)
        if (const uint32_t resource = call(rdram, ctx, runtime, 0x1B44D0u, {g.ld32(0x338960u + 4 * uint32_t(pick))}); resource != 0)
            chosen = g.ld32(resource); // FindResource_1B44D0
    call(rdram, ctx, runtime, 0x146A78u, {chosen}); // SetGlobal338484
    ret(ctx, 1);
}
} // namespace fn_0017eae0

// ===== 0x17F0F0 PublishSettings_17F0F0 (was 0017f0f0_PublishSettings_17F0F0.cpp) =====
// 0x17F0F0 PublishSettings_17F0F0(): copies the game's settings into the shared variable group: in the group
// (FindOrCreate_6B4144) under the name 0x3389A8, each named variable (FindOrAddByName, created when missing) gets
//  - the four floats of the sound bank 0x3382F0 (GetFloat10 / 14 / 18 / 1C) under the names at 0x3389AC..0x3389B8,
//  - the word 0x3389A0 (mode 2) under 0x3389BC, the words 0x338974 and 0x338980..0x33899C (mode 1) under
//    0x3389C0..0x3389E0, and the word 0x3389A4 (mode 2) under 0x3389E4.
// Returns 1.
#include "ps2x_decomp.h"
namespace fn_0017f0f0 {
PS2X_DECOMP(0x17F0F0, PublishSettings_17F0F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t groupName = 0x3389A8u, bank = 0x3382F0u;
    // the named variable in the settings group, or 0
    const auto variable = [&](uint32_t group) {
        if (group == 0)
            return 0u;
        return call(rdram, ctx, runtime, 0x1F4F58u, {group, g.ld32(groupName), 1}); // FindOrAddByName
    };
    const uint32_t floatGetters[4] = {0x10E900u, 0x10E908u, 0x10E910u, 0x10E918u}; // GetFloat10 / 14 / 18 / 1C
    for (uint32_t k = 0; k < 4; ++k)
    {
        call(rdram, ctx, runtime, floatGetters[k], {g.ld32(bank)});
        const float value = ctx->f[0];
        const uint32_t name = g.ld32(0x3389ACu + 4 * k);
        const uint32_t var = variable(call(rdram, ctx, runtime, 0x1F48D0u, {})); // FindOrCreate_6B4144
        if (var != 0)
        {
            ctx->f[12] = value;
            call(rdram, ctx, runtime, 0x1F4C30u, {var, name}); // Call1F5080Mode5Float
        }
    }
    struct Word
    {
        uint32_t value, name, setter;
    };
    static constexpr Word words[] = {
        {0x3389A0u, 0x3389BCu, 0x1F4BE0u}, // Call1F5080Mode2Ref
        {0x338974u, 0x3389C0u, 0x1F4BB8u}, // Call1F5080Mode1Ref from here
        {0x338980u, 0x3389C4u, 0x1F4BB8u},
        {0x338984u, 0x3389C8u, 0x1F4BB8u},
        {0x338988u, 0x3389CCu, 0x1F4BB8u},
        {0x33898Cu, 0x3389D0u, 0x1F4BB8u},
        {0x338990u, 0x3389D4u, 0x1F4BB8u},
        {0x338994u, 0x3389D8u, 0x1F4BB8u},
        {0x338998u, 0x3389DCu, 0x1F4BB8u},
        {0x33899Cu, 0x3389E0u, 0x1F4BB8u},
        {0x3389A4u, 0x3389E4u, 0x1F4BE0u},
    };
    for (const Word &w : words)
    {
        const uint32_t value = g.ld32(w.value), name = g.ld32(w.name);
        const uint32_t var = variable(call(rdram, ctx, runtime, 0x1F48D0u, {})); // FindOrCreate_6B4144
        if (var != 0)
            call(rdram, ctx, runtime, w.setter, {var, name, value});
    }
    ret(ctx, 1);
}
} // namespace fn_0017f0f0

// ===== 0x17F510 ResetAll_17F510 (was 0017f510_ResetAll_17F510.cpp) =====
// 0x17F510 ResetAll_17F510(): func_10E920, func_10EA00, func_10EAE0 and func_10EBC8 each (the object at
// 0x3382F0, 1.0)
#include "ps2x_decomp.h"
namespace fn_0017f510 {
PS2X_DECOMP(0x17F510, ResetAll_17F510, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t fn : {0x10E920u, 0x10EA00u, 0x10EAE0u, 0x10EBC8u})
    {
        ctx->f[12] = 1.0f;
        call(rdram, ctx, runtime, fn, {g.ld32(0x3382F0u)});
    }
    retVoid(ctx);
}
} // namespace fn_0017f510

// ===== 0x17F570 CallGetFloat10_17F570 (was 0017f570_CallGetFloat10_17F570.cpp) =====
// 0x17F570 CallGetFloat10_17F570(): GetFloat10_10E900 (0x10E900)(*0x3382F0); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017f570 {
PS2X_DECOMP(0x17F570, CallGetFloat10_17F570, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x10E900u, {g.ld32(0x3382F0u)});
    retVoid(ctx);
}
} // namespace fn_0017f570

// ===== 0x17F598 CallGetFloat14_17F598 (was 0017f598_CallGetFloat14_17F598.cpp) =====
// 0x17F598 CallGetFloat14_17F598(): GetFloat14_10E908 (0x10E908)(*0x3382F0); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017f598 {
PS2X_DECOMP(0x17F598, CallGetFloat14_17F598, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x10E908u, {g.ld32(0x3382F0u)});
    retVoid(ctx);
}
} // namespace fn_0017f598

// ===== 0x17F5C0 CallGetFloat18_17F5C0 (was 0017f5c0_CallGetFloat18_17F5C0.cpp) =====
// 0x17F5C0 CallGetFloat18_17F5C0(): GetFloat18_10E910 (0x10E910)(*0x3382F0); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017f5c0 {
PS2X_DECOMP(0x17F5C0, CallGetFloat18_17F5C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x10E910u, {g.ld32(0x3382F0u)});
    retVoid(ctx);
}
} // namespace fn_0017f5c0

// ===== 0x17F600 Global338974_17F600 (was 0017f600_Global338974_17F600.cpp) =====
// 0x17F600 Global338974_17F600(): the word at 0x338974.
#include "ps2x_decomp.h"
namespace fn_0017f600 {
PS2X_DECOMP(0x17F600, Global338974_17F600, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x338974u));
}
} // namespace fn_0017f600

// ===== 0x17F618 Global338980_17F618 (was 0017f618_Global338980_17F618.cpp) =====
// 0x17F618 Global338980_17F618(): the word at 0x338980.
#include "ps2x_decomp.h"
namespace fn_0017f618 {
PS2X_DECOMP(0x17F618, Global338980_17F618, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x338980u));
}
} // namespace fn_0017f618

// ===== 0x17F628 Global338984_17F628 (was 0017f628_Global338984_17F628.cpp) =====
// 0x17F628 Global338984_17F628(): the word at 0x338984.
#include "ps2x_decomp.h"
namespace fn_0017f628 {
PS2X_DECOMP(0x17F628, Global338984_17F628, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x338984u));
}
} // namespace fn_0017f628

// ===== 0x17F638 Global338988_17F638 (was 0017f638_Global338988_17F638.cpp) =====
// 0x17F638 Global338988_17F638(): the word at 0x338988.
#include "ps2x_decomp.h"
namespace fn_0017f638 {
PS2X_DECOMP(0x17F638, Global338988_17F638, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x338988u));
}
} // namespace fn_0017f638

// ===== 0x17F648 Global33898C_17F648 (was 0017f648_Global33898C_17F648.cpp) =====
// 0x17F648 Global33898C_17F648(): the word at 0x33898C.
#include "ps2x_decomp.h"
namespace fn_0017f648 {
PS2X_DECOMP(0x17F648, Global33898C_17F648, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x33898Cu));
}
} // namespace fn_0017f648

// ===== 0x17F658 Global338990_17F658 (was 0017f658_Global338990_17F658.cpp) =====
// 0x17F658 Global338990_17F658(): the word at 0x338990.
#include "ps2x_decomp.h"
namespace fn_0017f658 {
PS2X_DECOMP(0x17F658, Global338990_17F658, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x338990u));
}
} // namespace fn_0017f658

// ===== 0x17F668 Global338994_17F668 (was 0017f668_Global338994_17F668.cpp) =====
// 0x17F668 Global338994_17F668(): the word at 0x338994.
#include "ps2x_decomp.h"
namespace fn_0017f668 {
PS2X_DECOMP(0x17F668, Global338994_17F668, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x338994u));
}
} // namespace fn_0017f668

// ===== 0x17F678 Global338998_17F678 (was 0017f678_Global338998_17F678.cpp) =====
// 0x17F678 Global338998_17F678(): the word at 0x338998.
#include "ps2x_decomp.h"
namespace fn_0017f678 {
PS2X_DECOMP(0x17F678, Global338998_17F678, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x338998u));
}
} // namespace fn_0017f678

// ===== 0x17F688 Global33899C_17F688 (was 0017f688_Global33899C_17F688.cpp) =====
// 0x17F688 Global33899C_17F688(): the word at 0x33899C.
#include "ps2x_decomp.h"
namespace fn_0017f688 {
PS2X_DECOMP(0x17F688, Global33899C_17F688, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x33899Cu));
}
} // namespace fn_0017f688

// ===== 0x17F698 Global3389A4_17F698 (was 0017f698_Global3389A4_17F698.cpp) =====
// 0x17F698 Global3389A4_17F698(): the word at 0x3389A4.
#include "ps2x_decomp.h"
namespace fn_0017f698 {
PS2X_DECOMP(0x17F698, Global3389A4_17F698, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x3389A4u));
}
} // namespace fn_0017f698

// ===== 0x17F6A8 CallWithGlobal3382F0_17F6A8 (was 0017f6a8_CallWithGlobal3382F0_17F6A8.cpp) =====
// 0x17F6A8 CallWithGlobal3382F0_17F6A8(): func_10E920 (0x10E920)(the word at 0x3382F0); returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_0017f6a8 {
PS2X_DECOMP(0x17F6A8, CallWithGlobal3382F0_17F6A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 4, g.ld32(0x3382F0u));
    call(rdram, ctx, runtime, 0x10E920u);
    retVoid(ctx);
}
} // namespace fn_0017f6a8

// ===== 0x17F6D0 ForwardGlobal_17F6D0 (was 0017f6d0_ForwardGlobal_17F6D0.cpp) =====
// 0x17F6D0 ForwardGlobal_17F6D0(): returns func_10EA00 (0x10EA00)(the object at 0x3382F0)
#include "ps2x_decomp.h"
namespace fn_0017f6d0 {
PS2X_DECOMP(0x17F6D0, ForwardGlobal_17F6D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x10EA00u, {g.ld32(0x3382F0u)});
    retVoid(ctx);
}
} // namespace fn_0017f6d0

// ===== 0x17F6F8 ForwardGlobal_17F6F8 (was 0017f6f8_ForwardGlobal_17F6F8.cpp) =====
// 0x17F6F8 ForwardGlobal_17F6F8(): returns func_10EAE0 (0x10EAE0)(the object at 0x3382F0)
#include "ps2x_decomp.h"
namespace fn_0017f6f8 {
PS2X_DECOMP(0x17F6F8, ForwardGlobal_17F6F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x10EAE0u, {g.ld32(0x3382F0u)});
    retVoid(ctx);
}
} // namespace fn_0017f6f8

// ===== 0x17F728 Call1E48E0Ex_17F728 (was 0017f728_Call1E48E0Ex_17F728.cpp) =====
// 0x17F728 Call1E48E0Ex_17F728(value): *0x3389A0 = value, then 0x1E48E0(); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017f728 {
PS2X_DECOMP(0x17F728, Call1E48E0Ex_17F728, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x3389A0u, value);
    call(rdram, ctx, runtime, 0x1E48E0u);
    retVoid(ctx);
}
} // namespace fn_0017f728

// ===== 0x17F758 SetGlobal338980Call178A00 (was 0017f758_SetGlobal338980Call178A00.cpp) =====
// 0x17F758 SetGlobal338980Call178A00(value): the word at 0x338980 = value; p = (the word at 0x33870C)->+0xC;
// none: returns 0x340000 (an address's upper half, as the code leaves it); else returns 0x178A00(p, 0x340000)
#include "ps2x_decomp.h"
namespace fn_0017f758 {
PS2X_DECOMP(0x17F758, SetGlobal338980Call178A00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x338980u, value);
    const uint32_t p = g.ld32(g.ld32(0x33870Cu) + 0xC);
    if (p == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    call(rdram, ctx, runtime, 0x178A00u, {p, 0x340000u}); // a1: left from building the addresses
    retVoid(ctx);
}
} // namespace fn_0017f758

// ===== 0x17F790 SetGlobal338984_17F790 (was 0017f790_SetGlobal338984_17F790.cpp) =====
// 0x17F790 SetGlobal338984_17F790(value): the word at 0x338984 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"
namespace fn_0017f790 {
PS2X_DECOMP(0x17F790, SetGlobal338984_17F790, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x338984u, value);
    ret(ctx, 0x340000u);
}
} // namespace fn_0017f790

// ===== 0x17F7A0 SetGlobal338988_17F7A0 (was 0017f7a0_SetGlobal338988_17F7A0.cpp) =====
// 0x17F7A0 SetGlobal338988_17F7A0(value): the word at 0x338988 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"
namespace fn_0017f7a0 {
PS2X_DECOMP(0x17F7A0, SetGlobal338988_17F7A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x338988u, value);
    ret(ctx, 0x340000u);
}
} // namespace fn_0017f7a0

// ===== 0x17F7B0 SetGlobal33898C_17F7B0 (was 0017f7b0_SetGlobal33898C_17F7B0.cpp) =====
// 0x17F7B0 SetGlobal33898C_17F7B0(value): the word at 0x33898C = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"
namespace fn_0017f7b0 {
PS2X_DECOMP(0x17F7B0, SetGlobal33898C_17F7B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x33898Cu, value);
    ret(ctx, 0x340000u);
}
} // namespace fn_0017f7b0

// ===== 0x17F7C0 SetGlobal338990_17F7C0 (was 0017f7c0_SetGlobal338990_17F7C0.cpp) =====
// 0x17F7C0 SetGlobal338990_17F7C0(value): the word at 0x338990 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"
namespace fn_0017f7c0 {
PS2X_DECOMP(0x17F7C0, SetGlobal338990_17F7C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x338990u, value);
    ret(ctx, 0x340000u);
}
} // namespace fn_0017f7c0

// ===== 0x17F7D0 SetGlobal338994Call158808 (was 0017f7d0_SetGlobal338994Call158808.cpp) =====
// 0x17F7D0 SetGlobal338994Call158808(value): the word at 0x338994 = value; r = 0x1586D8(value); returns
// 0x158808(r, f12 = 5.0 when the word at 0x338994 is set, else 1.0)
#include "ps2x_decomp.h"
namespace fn_0017f7d0 {
PS2X_DECOMP(0x17F7D0, SetGlobal338994Call158808, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x338994u, value);
    const uint32_t r = call(rdram, ctx, runtime, 0x1586D8u); // value (a0) as it came
    ctx->f[12] = g.ld32(0x338994u) != 0 ? 5.0f : 1.0f;
    call(rdram, ctx, runtime, 0x158808u, {r});
    retVoid(ctx);
}
} // namespace fn_0017f7d0

// ===== 0x17F820 CallSetGlobal33E700Ex_17F820 (was 0017f820_CallSetGlobal33E700Ex_17F820.cpp) =====
// 0x17F820 CallSetGlobal33E700Ex_17F820(value): *0x338998 = value, then SetGlobal33E700_1E48F8 (0x1E48F8)(a0 as it
// came); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017f820 {
PS2X_DECOMP(0x17F820, CallSetGlobal33E700Ex_17F820, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x338998u, value);
    call(rdram, ctx, runtime, 0x1E48F8u);
    retVoid(ctx);
}
} // namespace fn_0017f820

// ===== 0x17F840 CallGlobal33861CThenSetGlobal338614_17F840 (was 0017f840_CallGlobal33861CThenSetGlobal338614_17F840.cpp) =====
// 0x17F840 CallGlobal33861CThenSetGlobal338614_17F840(value): *0x33899C = value, then res1 = Global33861C_1586D8
// (0x1586D8)(), then SetGlobal338614_158818 (0x158818)(res1, *0x33899C); returns what the last call returns
#include "ps2x_decomp.h"
namespace fn_0017f840 {
PS2X_DECOMP(0x17F840, CallGlobal33861CThenSetGlobal338614_17F840, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x33899Cu, value);
    const uint32_t res1 = call(rdram, ctx, runtime, 0x1586D8u);
    call(rdram, ctx, runtime, 0x158818u, {res1, g.ld32(0x33899Cu)});
    retVoid(ctx);
}
} // namespace fn_0017f840

// ===== 0x17F878 SelectEntry3389A4 (was 0017f878_SelectEntry3389A4.cpp) =====
// 0x17F878 SelectEntry3389A4(index): the word 0x3389A4 = index; for index 1..4, SetGlobal338484 (0x146A78)(the first
// word of func_1B44D0 (0x1B44D0)(table[index]), table at 0x338960), or SetGlobal338484(0) when that gives none or
// the index is out of range

// PS2RECOMP-QUIRK: the "index > 0" test (blez) looks only at the low 32 bits of the register in PS2Recomp; the
// real EE tests all 64 bits (the same for the callers' sign-extended ints).
#include "ps2x_decomp.h"
namespace fn_0017f878 {
PS2X_DECOMP(0x17F878, SelectEntry3389A4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t indexWhole = reg64(ctx, 4);
    const uint32_t index = static_cast<uint32_t>(indexWhole);
    g.st32(0x3389A4u, index);
    const bool inRange = static_cast<int32_t>(index) > 0 && static_cast<int64_t>(indexWhole) < 5;
    uint32_t value = 0;
    if (inRange)
    {
        const uint32_t slot = (index << 2) + 0x338960u;
        setReg(ctx, 3, slot);
        call(rdram, ctx, runtime, 0x1B44D0u, {g.ld32(slot)});
        const uint32_t found = reg(ctx, 2);
        if (found != 0)
            value = g.ld32(found);
    }
    else
        setReg(ctx, 2, 0);
    call(rdram, ctx, runtime, 0x146A78u, {value});
    retVoid(ctx);
}
} // namespace fn_0017f878

// ===== 0x17F8F0 Construct_17F8F0 (was 0017f8f0_Construct_17F8F0.cpp) =====
// 0x17F8F0 Construct_17F8F0(obj): the game-settings object: the base constructor Construct_13C168 (0x13C168), the
// vtables (+0x3C = 0x697D58, +0x34 = 0x697D78), registers itself in 0x3389F4, clears the tables 0x734FC8 (0x18
// bytes), 0x735048 (0x1C), 0x6B4128 (4), 0x735080 (0x38) with memset, the words 0x3389E8..0x3389F0 and +0x44, then
// ClearTable6BF9A0 (0x17E458). Makes the message refs (func_1FE690 (0x1FE690)(ref, name, "")) for the master /
// music / sfx volume up and down (0x6BF9E8..0x6BFA10) and subscribes obj+0x38 (Call1FECD8IfNot701A70 (0x1FF260)
// (sub, ref, 0, 0x8000)) to 0x6F86C8, 0x6F86D0 and those six, then the same for MsgStartFiremanTimer (0x6BFA18) and
// MsgStopFiremanTimer (0x6BFA20). Returns obj.
#include "ps2x_decomp.h"
namespace fn_0017f8f0 {
PS2X_DECOMP(0x17F8F0, Construct_17F8F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const uint32_t subscriber = obj + 0x38;
    const uint32_t noType = 0x697C68u; // ""
    const auto subscribe = [&](uint32_t ref) { call(rdram, ctx, runtime, 0x1FF260u, {subscriber, ref, 0, 0x8000}); };

    call(rdram, ctx, runtime, 0x13C168u); // a0 still holds obj
    g.st32(obj + 0x3C, 0x697D58u);
    g.st32(obj + 0x34, 0x697D78u);
    g.st32(0x3389F4u, obj);
    call(rdram, ctx, runtime, 0x3124F4u, {0x734FC8u, 0, 0x18});
    call(rdram, ctx, runtime, 0x3124F4u, {0x735048u, 0, 0x1C});
    call(rdram, ctx, runtime, 0x3124F4u, {0x6B4128u, 0, 4});
    call(rdram, ctx, runtime, 0x3124F4u, {0x735080u, 0, 0x38});
    g.st32(0x3389F0u, 0);
    g.st32(0x3389E8u, 0);
    g.st32(0x3389ECu, 0);
    g.st32(obj + 0x44, 0);
    call(rdram, ctx, runtime, 0x17E458u);

    static const uint32_t kVolumeRefs[6][2] = {
        {0x6BF9E8u, 0x697C50u}, // MsgIncreaseMasterVolume
        {0x6BF9F0u, 0x697C70u}, // MsgDecreaseMasterVolume
        {0x6BF9F8u, 0x697C88u}, // MsgIncreaseMusicVolume
        {0x6BFA00u, 0x697CA0u}, // MsgDecreaseMusicVolume
        {0x6BFA08u, 0x697CB8u}, // MsgIncreaseSfxVolume
        {0x6BFA10u, 0x697CD0u}, // MsgDecreaseSfxVolume
    };
    for (const auto &ref : kVolumeRefs)
        call(rdram, ctx, runtime, 0x1FE690u, {ref[0], ref[1], noType});
    subscribe(0x6F86C8u);
    subscribe(0x6F86D0u);
    for (const auto &ref : kVolumeRefs)
        subscribe(ref[0]);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BFA18u, 0x697CE8u, noType}); // MsgStartFiremanTimer
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BFA20u, 0x697D00u, noType}); // MsgStopFiremanTimer
    subscribe(0x6BFA18u);
    subscribe(0x6BFA20u);
    ret(ctx, obj);
}
} // namespace fn_0017f8f0

// ===== 0x17FBA8 Destruct_17FBA8 (was 0017fba8_Destruct_17FBA8.cpp) =====
// 0x17FBA8 Destruct_17FBA8(obj, flags): sets the vtables obj+0x3C = 0x697D58 and +0x34 = 0x697D78, clears the word
// 0x3389F4, releases the refs 0x6BFA20 and 0x6BFA18 from the holder obj+0x38 (ReleaseRef (0x1FEC30)) and destroys
// them (func_1FEB08 (0x1FEB08)), does the same for 0x6BF9E8 ... 0x6BFA10 and 0x6F86C8 / 0x6F86D0 (all released
// first, then all destroyed), and ends with Destroy_13C210 (0x13C210)(obj, flags). v0 = its result.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_0017fba8 {
PS2X_DECOMP(0x17FBA8, Destruct_17FBA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    static const uint32_t kRefs[8] = {0x6BF9E8u, 0x6BF9F0u, 0x6BF9F8u, 0x6BFA00u,
                                      0x6BFA08u, 0x6BFA10u, 0x6F86C8u, 0x6F86D0u};
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    g.st32(frame.at(0), arg(ctx, 1));
    g.st32(obj + 0x3C, 0x697D58u);
    g.st32(obj + 0x34, 0x697D78u);
    g.st32(0x3389F4u, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6BFA20u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6BFA18u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BFA20u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BFA18u});
    for (const uint32_t ref : kRefs)
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, ref});
    for (const uint32_t ref : kRefs)
        call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    (static_cast<void>(call(rdram, ctx, runtime, 0x13C210u, {obj, g.ld32(frame.at(0))})), retVoid(ctx));
}
} // namespace fn_0017fba8

// ===== 0x17FD58 ReadSettings_17FD58 (was 0017fd58_ReadSettings_17FD58.cpp) =====
// 0x17FD58 ReadSettings_17FD58(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BFA28)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x697D20), storing the data into globals: types 0-3 / 8 / 13 the word into 0x734FC8 /
// 0x734FCC / 0x734FD0 / 0x734FD4 / 0x734FD8 / 0x734FDC, types 4-7 / 9 / 10 / 11 the float into 0x735048 / 0x73504C
// / 0x735050 / 0x735054 / 0x735058 / 0x73505C / 0x735060, type 12 the (unaligned) word into 0x6B4128. Each step
// moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without
// records).
#include "ps2x_decomp.h"
namespace fn_0017fd58 {
PS2X_DECOMP(0x17FD58, ReadSettings_17FD58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    // per type: the destination and whether it is a float (copied through f0)
    static const struct { uint32_t to; bool isFloat; } kField[14] = {
        {0x734FC8u, false}, {0x734FCCu, false}, {0x734FD0u, false}, {0x734FD4u, false}, {0x735048u, true},
        {0x73504Cu, true},  {0x735050u, true},  {0x735054u, true},  {0x734FD8u, false}, {0x735058u, true},
        {0x73505Cu, true},  {0x735060u, true},  {0x6B4128u, false}, {0x734FDCu, false}};
    const Guest g{rdram, ctx, runtime};
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x30);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BFA28u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        if (type == 12)
        {
            setReg(ctx, 7, 0x6B4128u);
            g.stu32(0x6B4128u, g.ldu32(record + 8));
        }
        else if (type < 14 && kField[type].isFloat)
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(kField[type].to, ctx->f[0]);
        }
        else if (type < 14)
            g.st32(kField[type].to, g.ld32(record + 8));
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0017fd58

// ===== 0x17FF20 HandleMessage_17FF20 (was 0017ff20_HandleMessage_17FF20.cpp) =====
// 0x17FF20 HandleMessage_17FF20(obj, msg): matches the message id *msg against the ids in 0x6BF9E8..0x6BFA10 (step
// 0x05 up / down on the values behind CallGetFloat10_17F570 (0x17F570) / CallGetFloat14_17F598 (0x17F598) /
// CallGetFloat18_17F5C0 (0x17F5C0), stored with CallWithGlobal3382F0_17F6A8 (0x17F6A8) / ForwardGlobal_17F6D0
// (0x17F6D0) / ForwardGlobal_17F6F8 (0x17F6F8)), 0x6F86D0 (func_17EAE0 (0x17EAE0) then ApplyTable_17E488
// (0x17E488)), 0x6F86C8 (func_17F0F0 (0x17F0F0) then ApplyFloatTable_17E530 (0x17E530)), 0x6BFA18 (turns obj+0x44
// on and adds the ref 0x6F8880 to obj+0x38) and 0x6BFA20 (turns it off and drops the ref); with obj+0x44 on, a
// message with the id in 0x6F8880 adds the float at *(msg+4)+8 to float 0x10 (GetFloat6BF9A0 (0x17E428) /
// SetFloat6BF9A0 (0x17E440)). Returns the last callee's answer, or the value left in v0 (obj+0x44, or 0x700000).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0017ff20 {
PS2X_DECOMP(0x17FF20, HandleMessage_17FF20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    const Frame frame(ctx, 0x20);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 5, id);  // a1 = the id and a2 = obj, as the getters below see them
    setReg(ctx, 6, obj);
    const float kStep = fbits(0x3D4CCCCDu); // 0.05
    // PS2RECOMP-QUIRK: add.s / sub.s go through the recompiler's FPU helpers.
    const auto step = [&](uint32_t getter, uint32_t setter, bool up) {
        call(rdram, ctx, runtime, getter, {});
        ctx->f[12] = up ? add_s(ctx->f[0], kStep) : sub_s(ctx->f[0], kStep);
        (static_cast<void>(call(rdram, ctx, runtime, setter, {})), retVoid(ctx));
    };
    const auto pair = [&](uint32_t first, uint32_t second) {
        call(rdram, ctx, runtime, first, {});
        (static_cast<void>(call(rdram, ctx, runtime, second, {})), retVoid(ctx));
    };
    if (id == g.ld32(0x6BF9E8u))
        return step(0x17F570u, 0x17F6A8u, true);
    if (id == g.ld32(0x6BF9F0u))
        return step(0x17F570u, 0x17F6A8u, false);
    if (id == g.ld32(0x6BF9F8u))
        return step(0x17F598u, 0x17F6D0u, true);
    if (id == g.ld32(0x6BFA00u))
        return step(0x17F598u, 0x17F6D0u, false);
    if (id == g.ld32(0x6BFA08u))
        return step(0x17F5C0u, 0x17F6F8u, true);
    if (id == g.ld32(0x6BFA10u))
        return step(0x17F5C0u, 0x17F6F8u, false);
    if (id == g.ld32(0x6F86D0u))
        return pair(0x17EAE0u, 0x17E488u);
    if (id == g.ld32(0x6F86C8u))
        return pair(0x17F0F0u, 0x17E530u);

    const uint32_t refs = obj + 0x38;
    if (id == g.ld32(0x6BFA18u))
    {
        const uint32_t on = g.ld32(obj + 0x44);
        if (on != 0)
        {
            ret(ctx, on);
            return;
        }
        g.st32(obj + 0x44, 1);
        (static_cast<void>(call(rdram, ctx, runtime, 0x1FF260u, {refs, 0x6F8880u, 0, 0x8000})), retVoid(ctx));
        return;
    }
    const uint32_t on = g.ld32(obj + 0x44);
    if (id == g.ld32(0x6BFA20u))
    {
        if (on == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(obj + 0x44, 0);
        (static_cast<void>(call(rdram, ctx, runtime, 0x1FEC30u, {refs, 0x6F8880u})), retVoid(ctx));
        return;
    }
    if (on == 0 || g.ld32(msg) != g.ld32(0x6F8880u))
    {
        ret(ctx, 0x700000u); // the lui left in v0
        return;
    }
    call(rdram, ctx, runtime, 0x17E428u, {0x10});
    ctx->f[12] = add_s(ctx->f[0], g.ldf(g.ld32(msg + 4) + 8));
    (static_cast<void>(call(rdram, ctx, runtime, 0x17E440u, {0x10})), retVoid(ctx));
}
} // namespace fn_0017ff20

// ===== 0x180158 UpdateStatPercentages_180158 (was 00180158_UpdateStatPercentages_180158.cpp) =====
// 0x180158 UpdateStatPercentages(): turns the three tallies 0..2 of the float table (GetFloat6BF9A0 0x17E428) into
// shares of 100 in entries 13..15 (SetFloat6BF9A0 0x17E440), or 0 when they add up to nothing. Then for every item
// in the list at [0x3389E8] (next at +4) whose CompareFloat40 (0x17E7A8) passes, kept in the table 0x735080 by the
// item's index +0x34, and whose value LookupValue_17E5F0 says is 0, applies table entry 0x3388B8 (0x17E668, 1).
// Then [0x3389F0] = 1 and every item of the list at [0x3389EC] with a value for its +0x38 applies 0x3388F0
// (0x17E898, its +0x34, 1).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00180158 {
PS2X_DECOMP(0x180158, UpdateStatPercentages, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    g.stf(frame.at(0x40), ctx->f[22]);
    g.stf(frame.at(0x38), ctx->f[21]);
    g.stf(frame.at(0x30), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0)), &ctx->r[31], 8);
    constexpr uint32_t kGet = 0x17E428u, kSet = 0x17E440u, kLookup = 0x17E5F0u;
    const auto get = [&](uint32_t i) {
        setReg(ctx, 4, i);
        call(rdram, ctx, runtime, kGet, {});
        return ctx->f[0];
    };
    const auto set = [&](uint32_t i, float v) {
        setReg(ctx, 4, i);
        ctx->f[12] = v;
        call(rdram, ctx, runtime, kSet, {});
    };
    const auto callWith = [&](uint32_t fn, uint32_t a0) {
        setReg64(ctx, 4, sext(a0));
        call(rdram, ctx, runtime, fn, {});
        return static_cast<uint32_t>(reg64(ctx, 2));
    };

    // PS2RECOMP-QUIRK: add.s / div.s / mul.s / c.lt.s with host float rules
    const float a = get(0u), b = get(1u);
    const float total = add_s(add_s(a, b), get(2u));
    if (lt_s(0.0f, total))
    {
        for (uint32_t i = 0; i < 3; ++i)
        {
            const float share = div_s(get(i), total);
            set(13u + i, mul_s(share, 100.0f));
        }
    }
    else
        for (uint32_t i = 13; i <= 15; ++i)
            set(i, 0.0f);

    for (uint32_t node = g.ld32(0x3389E8u); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t passed = callWith(0x17E7A8u, g.ld32(node)); // CompareFloat40
        g.st32(0x735080u + (g.ld32(g.ld32(node) + 0x34u) << 2), passed);
        if (passed == 0)
            continue;
        if (callWith(kLookup, g.ld32(g.ld32(node) + 0x34u)) != 0)
            continue;
        setReg(ctx, 5, 1u);
        callWith(0x17E668u, g.ld32(g.ld32(node) + 0x34u)); // ApplyTableEntry3388B8
    }
    const uint32_t second = g.ld32(0x3389ECu);
    g.st32(0x3389F0u, 1u);
    setReg(ctx, 2, 0x340000u);
    for (uint32_t node = second; node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t found = callWith(kLookup, g.ld32(g.ld32(node) + 0x38u));
        setReg(ctx, 5, 1u);
        if (found != 0)
            callWith(0x17E898u, g.ld32(g.ld32(node) + 0x34u)); // ApplyTableEntry3388F0
    }

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0)), 8);
    ctx->f[22] = g.ldf(frame.at(0x40));
    ctx->f[21] = g.ldf(frame.at(0x38));
    ctx->f[20] = g.ldf(frame.at(0x30));
    retVoid(ctx);
}
} // namespace fn_00180158

// ===== 0x1802F8 StaticRefs_1802F8 (was 001802f8_StaticRefs_1802F8.cpp) =====
// 0x1802F8 StaticRefs_1802F8(init, key): the static-object helper for key 0xFFFF (any other key: v0 = 0xFFFF).
// With init set it clears the eight refs 0x6BF9E8..0x6BFA20 (ClearRef (0x1FEF98)), keeps InternString (0x1FC9A8)
// (0x697DC0) in 0x6BFA28 and builds the table 0x6BFA30 (NewNodeAndInsert (0x1FE1A8)(0x6BFA30, 0x697DC0, 0x180450,
// 0x48)); with init 0 it tears the table down (func_1FD730 (0x1FD730)(0x6BFA30, 2)) and destroys the eight refs
// from the last (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)).
#include "ps2x_decomp.h"
namespace fn_001802f8 {
PS2X_DECOMP(0x1802F8, StaticRefs_1802F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    if (reg64(ctx, 5) != 0xFFFFu)
        return ret(ctx, 0xFFFFu);
    constexpr uint32_t kRefs = 0x6BF9E8u, kName = 0x697DC0u, kTable = 0x6BFA30u;
    if (reg64(ctx, 4) != 0)
    {
        for (uint32_t k = 0; k < 8; ++k)
            call(rdram, ctx, runtime, 0x1FEF98u, {kRefs + k * 8});
        g.st32(0x6BFA28u, call(rdram, ctx, runtime, 0x1FC9A8u, {kName}));
        call(rdram, ctx, runtime, 0x1FE1A8u, {kTable, kName, 0x180450u, 0x48});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FD730u, {kTable, 2});
        for (uint32_t k = 8; k-- > 0;)
            call(rdram, ctx, runtime, 0x1FEFB0u, {kRefs + k * 8, 2});
    }
    retVoid(ctx);
}
} // namespace fn_001802f8

// ===== 0x180450 New17F8F0_180450 (was 00180450_New17F8F0_180450.cpp) =====
// 0x180450 New17F8F0_180450(owner): allocates 0x48 bytes (func_2023C0 (0x2023C0)(0x48, 2)),
// constructs it with func_17F8F0 (0x17F8F0)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00180450 {
PS2X_DECOMP(0x180450, New17F8F0_180450, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x48, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x17F8F0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00180450

// ===== 0x1804A8 AddToList3389E8 (was 001804a8_AddToList3389E8.cpp) =====
// 0x1804A8 AddToList3389E8(item): the list at the word 0x3389E8 (nodes {item, next}) is searched for a node whose
// item has the same key (+0x34) as item; that node (or a new 8-byte one from func_2023C0 (0x2023C0)(8, 2)) gets
// item and is put in front: node->next = the old head, head = node. Returns the old head.
#include "ps2x_decomp.h"
namespace fn_001804a8 {
PS2X_DECOMP(0x1804A8, AddToList3389E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kHead = 0x3389E8u;
    const uint32_t item = arg(ctx, 0);
    const uint32_t key = g.ld32(item + 0x34);
    uint32_t node = g.ld32(kHead);
    for (; node != 0; node = g.ld32(node + 4))
    {
        const uint32_t other = g.ld32(node);
        if (other != 0 && g.ld32(other + 0x34) == key)
            break;
    }
    if (node == 0)
    {
        call(rdram, ctx, runtime, 0x2023C0u, {8, 2});
        node = reg(ctx, 2);
    }
    g.st32(node, item);
    const uint32_t oldHead = g.ld32(kHead);
    g.st32(node + 4, oldHead);
    g.st32(kHead, node);
    ret(ctx, oldHead);
}
} // namespace fn_001804a8

// ===== 0x180538 RemoveFromList3389E8 (was 00180538_RemoveFromList3389E8.cpp) =====
// 0x180538 RemoveFromList3389E8(item): unlinks the first node {item, next} of the list at the word 0x3389E8 that
// holds item and frees it (func_2022E0 (0x2022E0)). Without a match v0 is the last node's item (0x340000 for an
// empty list).
#include "ps2x_decomp.h"
namespace fn_00180538 {
PS2X_DECOMP(0x180538, RemoveFromList3389E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kHead = 0x3389E8u;
    const uint64_t item = reg64(ctx, 4);
    uint64_t v0 = 0x340000u;
    uint32_t prev = 0;
    for (uint32_t node = g.ld32(kHead); node != 0; node = g.ld32(node + 4))
    {
        v0 = sext(g.ld32(node));
        if (v0 == item)
        {
            if (node == g.ld32(kHead))
                g.st32(kHead, g.ld32(node + 4));
            if (prev != 0)
                g.st32(prev + 4, g.ld32(node + 4));
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            return retVoid(ctx);
        }
        prev = node;
    }
    setReg64(ctx, 2, v0);
    retVoid(ctx);
}
} // namespace fn_00180538

// ===== 0x1805D0 AddToList3389EC (was 001805d0_AddToList3389EC.cpp) =====
// 0x1805D0 AddToList3389EC(item): the same as AddToList3389E8 (0x1804A8) for the list at the word 0x3389EC: the
// node whose item has the same key (+0x34), or a new 8-byte one (func_2023C0 (0x2023C0)(8, 2)), gets item and goes
// in front. Returns the old head.
#include "ps2x_decomp.h"
namespace fn_001805d0 {
PS2X_DECOMP(0x1805D0, AddToList3389EC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kHead = 0x3389ECu;
    const uint32_t item = arg(ctx, 0);
    const uint32_t key = g.ld32(item + 0x34);
    uint32_t node = g.ld32(kHead);
    for (; node != 0; node = g.ld32(node + 4))
    {
        const uint32_t other = g.ld32(node);
        if (other != 0 && g.ld32(other + 0x34) == key)
            break;
    }
    if (node == 0)
    {
        call(rdram, ctx, runtime, 0x2023C0u, {8, 2});
        node = reg(ctx, 2);
    }
    g.st32(node, item);
    const uint32_t oldHead = g.ld32(kHead);
    g.st32(node + 4, oldHead);
    g.st32(kHead, node);
    ret(ctx, oldHead);
}
} // namespace fn_001805d0

// ===== 0x180660 RemoveFromList3389EC (was 00180660_RemoveFromList3389EC.cpp) =====
// 0x180660 RemoveFromList3389EC(item): the same as RemoveFromList3389E8 (0x180538) for the list at the word
// 0x3389EC: the first node holding item is unlinked and freed (func_2022E0 (0x2022E0)).
#include "ps2x_decomp.h"
namespace fn_00180660 {
PS2X_DECOMP(0x180660, RemoveFromList3389EC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kHead = 0x3389ECu;
    const uint64_t item = reg64(ctx, 4);
    uint64_t v0 = 0x340000u;
    uint32_t prev = 0;
    for (uint32_t node = g.ld32(kHead); node != 0; node = g.ld32(node + 4))
    {
        v0 = sext(g.ld32(node));
        if (v0 == item)
        {
            if (node == g.ld32(kHead))
                g.st32(kHead, g.ld32(node + 4));
            if (prev != 0)
                g.st32(prev + 4, g.ld32(node + 4));
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            return retVoid(ctx);
        }
        prev = node;
    }
    setReg64(ctx, 2, v0);
    retVoid(ctx);
}
} // namespace fn_00180660

// ===== 0x1806F0 ClearFields_1806F0 (was 001806f0_ClearFields_1806F0.cpp) =====
// 0x1806F0 ClearFields_1806F0(): *0x3389F0 = 0, then memset (0x3124F4)(0x735080, 0, 56); returns what that returns
#include "ps2x_decomp.h"
namespace fn_001806f0 {
PS2X_DECOMP(0x1806F0, ClearFields_1806F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x3389F0u, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {0x735080u, 0, 56u});
    retVoid(ctx);
}
} // namespace fn_001806f0

// ===== 0x180720 GetTable735080 (was 00180720_GetTable735080.cpp) =====
// 0x180720 GetTable735080(value): word value of the table at 0x735080.
#include "ps2x_decomp.h"
namespace fn_00180720 {
PS2X_DECOMP(0x180720, GetTable735080, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, g.ld32(0x735080u + (value << 2)));
}
} // namespace fn_00180720

// ===== 0x180740 FindById3389EC (was 00180740_FindById3389EC.cpp) =====
// 0x180740 FindById3389EC(id): the first item of the list at 0x3389EC (nodes {item, next}) whose +0x34 is id (whole
// register compared), or 0.
#include "ps2x_decomp.h"
namespace fn_00180740 {
PS2X_DECOMP(0x180740, FindById3389EC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t n = g.ld32(0x3389ECu); n != 0; n = g.ld32(n + 4))
    {
        const uint32_t item = g.ld32(n);
        if (item != 0 && sext(g.ld32(item + 0x34)) == reg64(ctx, 4))
            return ret(ctx, g.ld32(n));
    }
    ret(ctx, 0);
}
} // namespace fn_00180740

// ===== 0x180798 StaticConstructors_180798 (was 00180798_StaticConstructors_180798.cpp) =====
// 0x180798 StaticConstructors_180798(): runs the static constructors of one source file: func_1802F8 (0x1802F8)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00180798 {
PS2X_DECOMP(0x180798, StaticConstructors_180798, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1802F8u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00180798

// ===== 0x1807B8 StaticDestructors_1807B8 (was 001807b8_StaticDestructors_1807B8.cpp) =====
// 0x1807B8 StaticDestructors_1807B8(): runs the static destructors of one source file: func_1802F8 (0x1802F8)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001807b8 {
PS2X_DECOMP(0x1807B8, StaticDestructors_1807B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1802F8u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001807b8

// ===== 0x1807D8 OpenMovie_1807D8 (was 001807d8_OpenMovie_1807D8.cpp) =====
// 0x1807D8 OpenMovie_1807D8(player, name, arg): unless 0x338A30 is set (returns 0), builds the movie path and opens
// it. The folder is "%c/" of name[0] (sprintf (0x313F10) into an 8-byte buffer that starts as the byte 0x697E08); it
// stores arg in player+0xC, clears +0x20, stops the sound (Clear_10E3B0 / StopAll_10C278 on the word 0x3382F0, once:
// +0x10, skipped while +0x24 is set) and opens the stream port (Run2E8E00Mode44 / OpenStreamPort (0x2EB9F8)(1), once:
// +0x14), and sets mode 1 (SetMode_339D94 (0x1D82C8), noted in 0x3389F8) unless Global339D94_1D82B8 says one is set.
// The name "%s%s%s%s" = (GetOrDefault_702D28 (0x205D68)(0), folder, name, "W" or "N" by the word 0x33830C's +0x198)
// with "pss" goes through func_1F3040 (0x1F3040)(name, buffer, "pss", 1); a found file is opened as
// "cdrom0:/" + it by func_1821A0 (0x1821A0)(path, arg) into player+8. Opened: SetGlobal339CEC (0x1D75F8),
// SetField2C (0x17BB88)(the word 0x33870C, 0), SetFlag339D90 (0x1D81A0)(0, 1), and player+0x1C takes (and clears)
// the word 0x33830C's +0x1A0. Not opened: undoes the port, the sound and the mode. Returns "player+8 set".
#include "ps2x_decomp.h"
namespace fn_001807d8 {
PS2X_DECOMP(0x1807D8, OpenMovie_1807D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0);
    const uint32_t name = arg(ctx, 1);
    const uint32_t extra = arg(ctx, 2);
    const Frame frame(ctx, 0x390);
    if (g.ld32(0x338A30u) != 0)
        return ret(ctx, 0);
    const uint32_t folder = frame.at(0), path = frame.at(0x10), found = frame.at(0x110), full = frame.at(0x210);
    const uint32_t sound = 0x3382F0u, settings = 0x33830Cu, modeSet = 0x3389F8u;
    g.st8(folder, g.ld8(0x697E08u));
    call(rdram, ctx, runtime, 0x3124F4u, {folder + 1, 0, 7});
    call(rdram, ctx, runtime, 0x313F10u, {folder, 0x697E20u, uint32_t(int32_t(int8_t(g.ld8(name))))}); // "%c/"
    const uint32_t busy = g.ld32(player + 0x24);
    g.st32(player + 0xC, extra);
    g.st32(player + 0x20, 0);
    if (busy == 0 && g.ld32(player + 0x10) == 0)
    {
        call(rdram, ctx, runtime, 0x10E3B0u, {g.ld32(sound)});
        call(rdram, ctx, runtime, 0x10C278u, {g.ld32(sound)});
        g.st32(player + 0x10, 1);
    }
    if (g.ld32(player + 0x14) == 0)
    {
        call(rdram, ctx, runtime, 0x2EB958u, {1});
        call(rdram, ctx, runtime, 0x2EB9F8u, {1});
        g.st32(player + 0x14, 1);
    }
    if (call(rdram, ctx, runtime, 0x1D82B8u) == 0)
    {
        g.st32(modeSet, 1);
        call(rdram, ctx, runtime, 0x1D82C8u, {1});
    }
    const uint32_t region = g.ld32(g.ld32(settings) + 0x198) == 0 ? 0x697E28u : 0x697E30u; // "N" / "W"
    const uint32_t root = call(rdram, ctx, runtime, 0x205D68u, {0});
    call(rdram, ctx, runtime, 0x313F10u, {path, 0x697E38u, root, folder, name, region}); // "%s%s%s%s"
    const uint32_t file = call(rdram, ctx, runtime, 0x1F3040u, {path, found, 0x697E48u, 1}); // "pss"
    if (file != 0)
    {
        call(rdram, ctx, runtime, 0x313F10u, {full, 0x697E50u, 0x697E10u, file}); // "%s%s", "cdrom0:/"
        const uint32_t stream = call(rdram, ctx, runtime, 0x1821A0u, {full, g.ld32(player + 0xC)});
        g.st32(player + 8, stream);
        if (stream != 0)
        {
            call(rdram, ctx, runtime, 0x1D75F8u);
            call(rdram, ctx, runtime, 0x17BB88u, {g.ld32(0x33870Cu), 0});
            call(rdram, ctx, runtime, 0x1D81A0u, {0, 1});
            g.st32(player + 0x1C, g.ld32(g.ld32(settings) + 0x1A0));
            g.st32(g.ld32(settings) + 0x1A0, 0);
        }
        else
        {
            if (g.ld32(player + 0x14) != 0)
            {
                call(rdram, ctx, runtime, 0x2EB9A8u, {1});
                call(rdram, ctx, runtime, 0x2EBA88u, {1});
                g.st32(player + 0x14, 0);
            }
            if (g.ld32(player + 0x10) != 0)
            {
                call(rdram, ctx, runtime, 0x10E398u, {g.ld32(sound)});
                call(rdram, ctx, runtime, 0x10E340u, {g.ld32(sound)});
                g.st32(player + 0x10, 0);
            }
            if (g.ld32(modeSet) != 0)
            {
                g.st32(modeSet, 0);
                call(rdram, ctx, runtime, 0x1D82C8u, {0});
            }
        }
    }
    ret(ctx, g.ld32(player + 8) != 0 ? 1 : 0);
}
} // namespace fn_001807d8

// ===== 0x180A38 Stop_180A38 (was 00180a38_Stop_180A38.cpp) =====
// 0x180A38 Stop_180A38(obj): does nothing while obj+8 is 0. Otherwise clears obj+0x20 with
// SetGlobal338A10_182B98 (0x182B98)(0) when set, stores obj+0x1C's word at (0x33830C)+0x1A0 and calls
// SetFlag_339DA4 (0x1D8890)(it), Shutdown_182468 (0x182468)(obj+8's word) and clears obj+8; for a set obj+0x14
// Run2E8E00Mode46 (0x2EB9A8)(1), ClearBit24AndNotify (0x2EBA88)(1) and clears it; for a set obj+0x10
// SetFieldCOnce (0x10E398) and Open_10E340 (0x10E340) on the word 0x3382F0 and clears it; clears a set 0x3389F8 with
// SetMode_339D94 (0x1D82C8)(0); then ClearIfZero_339CEC (0x1D75D8), SetField2C (0x17BB88)(the word 0x33870C, 1),
// SetFlag339D90 (0x1D81A0)(0, 0), and releases the refs 0x6CBCD8 and 0x6BFA68 when live (not the empty ref and with
// a set first word) through NotifyAndRelease (0x1FF460)({ref, 0}).
#include "ps2x_decomp.h"
namespace fn_00180a38 {
PS2X_DECOMP(0x180A38, Stop_180A38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    if (g.ld32(obj + 8) == 0)
        return ret(ctx, 0u);
    if (g.ld32(obj + 0x20) != 0)
    {
        g.st32(obj + 0x20, 0);
        call(rdram, ctx, runtime, 0x182B98u, {0});
    }
    const uint32_t mode = g.ld32(obj + 0x1C);
    g.st32(g.ld32(0x33830Cu) + 0x1A0, mode);
    call(rdram, ctx, runtime, 0x1D8890u, {mode});
    call(rdram, ctx, runtime, 0x182468u, {g.ld32(obj + 8)});
    const uint32_t playing = g.ld32(obj + 0x14);
    g.st32(obj + 8, 0);
    if (playing != 0)
    {
        call(rdram, ctx, runtime, 0x2EB9A8u, {1});
        call(rdram, ctx, runtime, 0x2EBA88u, {1});
        g.st32(obj + 0x14, 0);
    }
    if (g.ld32(obj + 0x10) != 0)
    {
        call(rdram, ctx, runtime, 0x10E398u, {g.ld32(0x3382F0u)});
        call(rdram, ctx, runtime, 0x10E340u, {g.ld32(0x3382F0u)});
        g.st32(obj + 0x10, 0);
    }
    if (g.ld32(0x3389F8u) != 0)
    {
        g.st32(0x3389F8u, 0);
        call(rdram, ctx, runtime, 0x1D82C8u, {0});
    }
    call(rdram, ctx, runtime, 0x1D75D8u);
    call(rdram, ctx, runtime, 0x17BB88u, {g.ld32(0x33870Cu), 1});
    call(rdram, ctx, runtime, 0x1D81A0u, {0, 0});
    const uint32_t box = frame.at(0);
    constexpr uint32_t kEmptyRef = 0x701A70u;
    const uint32_t first = g.ld32(0x6CBCD8u);
    setReg(ctx, 2, g.ld32(kEmptyRef));
    if (first != g.ld32(kEmptyRef))
    {
        setReg(ctx, 2, g.ld32(first));
        if (g.ld32(first) != 0)
        {
            g.st32(box, first);
            g.st32(box + 4, 0);
            call(rdram, ctx, runtime, 0x1FF460u, {box});
        }
    }
    setReg(ctx, 2, 0x6C0000u);
    const uint32_t second = g.ld32(0x6BFA68u);
    if (second == g.ld32(kEmptyRef))
        return ret(ctx, 0x6C0000u);
    if (g.ld32(second) == 0)
        return ret(ctx, 0u);
    g.st32(box, second);
    g.st32(box + 4, 0);
    call(rdram, ctx, runtime, 0x1FF460u, {box});
    retVoid(ctx);
}
} // namespace fn_00180a38

// ===== 0x180B88 FileStatics_180B88 (was 00180b88_FileStatics_180B88.cpp) =====
// 0x180B88 FileStatics_180B88(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize ClearRef_1FEF98 (0x1FEF98)(the static at 0x6BFA68), else
// DeletingDtor_1FEFB0 (0x1FEFB0)(it, 2)
#include "ps2x_decomp.h"
namespace fn_00180b88 {
PS2X_DECOMP(0x180B88, FileStatics_180B88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            call(rdram, ctx, runtime, 0x1FEF98u, {0x6BFA68u});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BFA68u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00180b88

// ===== 0x180C00 Construct_180C00 (was 00180c00_Construct_180C00.cpp) =====
// 0x180C00 Construct_180C00(obj): +0 = 1, +4 = 0x697E58 (vtable), +0xC = +0x10 = +0x14 = +0x24 = 0;
// func_1FE690 (0x1FE690)(0x6BFA68, 0x697DF0, 0); joins the lists 0x6F88A8 (func_1FF260 (0x1FF260)(obj, list, 0,
// 0x8000)) and 0x6F8910 (with 0x697DF8 and 0x100); +0x18 = 0x8000, +0x20 = 0; returns obj
#include "ps2x_decomp.h"
namespace fn_00180c00 {
PS2X_DECOMP(0x180C00, Construct_180C00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    for (const uint32_t off : {0xCu, 0x10u, 0x14u, 0x24u})
        g.st32(obj + off, 0);
    g.st32(obj, 1);
    g.st32(obj + 4, 0x697E58u);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BFA68u, 0x697DF0u, 0});
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, 0x6F88A8u);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0x8000);
    call(rdram, ctx, runtime, 0x1FF260u);
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, 0x6F8910u);
    setReg(ctx, 6, 0x697DF8u);
    setReg(ctx, 7, 0x100);
    call(rdram, ctx, runtime, 0x1FF260u);
    g.st32(obj + 0x18, 0x8000);
    g.st32(obj + 0x20, 0);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_00180c00

// ===== 0x180CA0 SetVtableAndCall_180CA0 (was 00180ca0_SetVtableAndCall_180CA0.cpp) =====
// 0x180CA0 SetVtableAndCall_180CA0(obj, ...): obj->+0x4 (its vtable) = 0x697E58, then func_1FF188 (0x1FF188)
// with the same arguments (a destructor handing over to its base class); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00180ca0 {
PS2X_DECOMP(0x180CA0, SetVtableAndCall_180CA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 3, obj);
    setReg(ctx, 2, 0x697E58u);
    g.st32(static_cast<uint32_t>(obj) + 4, 0x697E58u);
    call(rdram, ctx, runtime, 0x1FF188u);
    retVoid(ctx);
}
} // namespace fn_00180ca0

// ===== 0x180CD0 HandleMessage_180CD0 (was 00180cd0_HandleMessage_180CD0.cpp) =====
// 0x180CD0 HandleMessage_180CD0(self, msg): message handler: for the message [0x6F88A8] it calls DoNothing_180D48;
// for the message [0x6F8910], when self is running (+8) and 0x182568(self+0x20) says so, it stops (Stop_180A38).
#include "ps2x_decomp.h"
namespace fn_00180cd0 {
PS2X_DECOMP(0x180CD0, HandleMessage_180CD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint64_t selfReg = reg64(ctx, 4);
    const uint32_t self = arg(ctx, 0), msg = arg(ctx, 1);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    setReg(ctx, 2, 0x700000u);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        retVoid(ctx);
    };
    setReg(ctx, 3, g.ld32(0x6F88A8u));
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 5, id);
    setReg64(ctx, 16, selfReg);
    if (id == g.ld32(0x6F88A8u))
    {
        call(rdram, ctx, runtime, 0x180D48u, {}); // DoNothing_180D48(self, id)
        return finish();
    }
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 3, g.ld32(0x6F8910u));
    if (id != g.ld32(0x6F8910u))
        return finish();
    setReg(ctx, 2, g.ld32(self + 8u));
    if (g.ld32(self + 8u) == 0)
        return finish();
    setReg(ctx, 4, g.ld32(self + 0x20u));
    call(rdram, ctx, runtime, 0x182568u, {}); // 0x182568(self+0x20)
    if (reg64(ctx, 2) == 0)
        return finish();
    setReg64(ctx, 4, selfReg);
    call(rdram, ctx, runtime, 0x180A38u, {}); // Stop_180A38(self)
    finish();
}
} // namespace fn_00180cd0

// ===== 0x180D48 DoNothing_180D48 (was 00180d48_DoNothing_180D48.cpp) =====
// 0x180D48 DoNothing_180D48(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00180d48 {
PS2X_DECOMP(0x180D48, DoNothing_180D48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00180d48

// ===== 0x180D50 InitOnce_180D50 (was 00180d50_InitOnce_180D50.cpp) =====
// 0x180D50 InitOnce_180D50(): the first time only (flag at 0x6BFA60): func_180C00 (0x180C00)(the object at
// 0x6BFA38), then registers func_1810C8 (0x1810C8) with func_314EB8 (0x314EB8) (atexit) to undo it
#include "ps2x_decomp.h"
namespace fn_00180d50 {
PS2X_DECOMP(0x180D50, InitOnce_180D50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, g.ld32(0x6BFA60u));
    if (g.ld32(0x6BFA60u) == 0)
    {
        call(rdram, ctx, runtime, 0x180C00u, {0x6BFA38u});
        setReg(ctx, 3, 1);
        g.st32(0x6BFA60u, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1810C8u});
    }
    retVoid(ctx);
}
} // namespace fn_00180d50

// ===== 0x180DA8 InitOnce_180DA8 (was 00180da8_InitOnce_180DA8.cpp) =====
// 0x180DA8 InitOnce_180DA8(): the first time only (flag at 0x6BFA60): func_180C00 (0x180C00)(the object at
// 0x6BFA38), then registers func_1810C8 (0x1810C8) with func_314EB8 (0x314EB8) (atexit) to undo it
#include "ps2x_decomp.h"
namespace fn_00180da8 {
PS2X_DECOMP(0x180DA8, InitOnce_180DA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, g.ld32(0x6BFA60u));
    if (g.ld32(0x6BFA60u) == 0)
    {
        call(rdram, ctx, runtime, 0x180C00u, {0x6BFA38u});
        setReg(ctx, 3, 1);
        g.st32(0x6BFA60u, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1810C8u});
    }
    retVoid(ctx);
}
} // namespace fn_00180da8

// ===== 0x180DF8 Call1807D8On6BFA38 (was 00180df8_Call1807D8On6BFA38.cpp) =====
// 0x180DF8 Call1807D8On6BFA38(a, b): sets up the object at 0x6BFA38 the first time (func_180C00 (0x180C00)(it),
// the flag 0x6BFA60 = 1, atexit (0x314EB8)(0x1810C8)), then func_1807D8 (0x1807D8)(it, a, b)
#include "ps2x_decomp.h"
namespace fn_00180df8 {
PS2X_DECOMP(0x180DF8, Call1807D8On6BFA38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5);
    const uint32_t object = 0x6BFA38u;
    if (g.ld32(0x6BFA60u) == 0)
    {
        call(rdram, ctx, runtime, 0x180C00u, {object});
        g.st32(0x6BFA60u, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1810C8u});
    }
    setReg(ctx, 4, object);
    setReg64(ctx, 5, a);
    setReg64(ctx, 6, b);
    call(rdram, ctx, runtime, 0x1807D8u);
    retVoid(ctx);
}
} // namespace fn_00180df8

// ===== 0x180E70 Set_180E70 (was 00180e70_Set_180E70.cpp) =====
// 0x180E70 Set_180E70(): the first time only (flag at 0x6BFA60) func_180C00 (0x180C00)(the object at 0x6BFA38) and
// func_314EB8
// (0x314EB8)(func_1810C8) (atexit) to undo it; then the object's +0x20 = 1 and returns func_182B98 (0x182B98)(1)
#include "ps2x_decomp.h"
namespace fn_00180e70 {
PS2X_DECOMP(0x180E70, Set_180E70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x6BFA60u) == 0)
    {
        call(rdram, ctx, runtime, 0x180C00u, {0x6BFA38u});
        g.st32(0x6BFA60u, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1810C8u});
    }
    g.st32(0x6BFA58u, 1);
    call(rdram, ctx, runtime, 0x182B98u, {1});
    retVoid(ctx);
}
} // namespace fn_00180e70

// ===== 0x180ED8 Clear_180ED8 (was 00180ed8_Clear_180ED8.cpp) =====
// 0x180ED8 Clear_180ED8(): the first time only (flag at 0x6BFA60) func_180C00 (0x180C00)(the object at 0x6BFA38) and
// func_314EB8
// (0x314EB8)(func_1810C8) (atexit) to undo it; then the object's +0x20 = 0 and returns func_182B98 (0x182B98)(0)
#include "ps2x_decomp.h"
namespace fn_00180ed8 {
PS2X_DECOMP(0x180ED8, Clear_180ED8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x6BFA60u) == 0)
    {
        call(rdram, ctx, runtime, 0x180C00u, {0x6BFA38u});
        g.st32(0x6BFA60u, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1810C8u});
    }
    g.st32(0x6BFA58u, 0);
    call(rdram, ctx, runtime, 0x182B98u, {0});
    retVoid(ctx);
}
} // namespace fn_00180ed8

// ===== 0x180F38 Get_180F38 (was 00180f38_Get_180F38.cpp) =====
// 0x180F38 Get_180F38(): the first time only (flag at 0x6BFA60) func_180C00 (0x180C00)(the object at 0x6BFA38) and
// func_314EB8
// (0x314EB8)(func_1810C8) (atexit) to undo it; then returns func_180A38 (0x180A38)(the object)
#include "ps2x_decomp.h"
namespace fn_00180f38 {
PS2X_DECOMP(0x180F38, Get_180F38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x6BFA60u) == 0)
    {
        call(rdram, ctx, runtime, 0x180C00u, {0x6BFA38u});
        g.st32(0x6BFA60u, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1810C8u});
    }
    call(rdram, ctx, runtime, 0x180A38u, {0x6BFA38u});
    retVoid(ctx);
}
} // namespace fn_00180f38

// ===== 0x180F90 IsSet_180F90 (was 00180f90_IsSet_180F90.cpp) =====
// 0x180F90 IsSet_180F90(): the first time only (flag at 0x6BFA60) func_180C00 (0x180C00)(the object at 0x6BFA38) and
// func_314EB8
// (0x314EB8)(func_1810C8) (atexit) to undo it; then returns whether the object's +8 is set
#include "ps2x_decomp.h"
namespace fn_00180f90 {
PS2X_DECOMP(0x180F90, IsSet_180F90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x6BFA60u) == 0)
    {
        call(rdram, ctx, runtime, 0x180C00u, {0x6BFA38u});
        g.st32(0x6BFA60u, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1810C8u});
    }
    setReg(ctx, 3, 0x6BFA38u);
    ret(ctx, g.ld32(0x6BFA40u) != 0 ? 1u : 0u);
}
} // namespace fn_00180f90

// ===== 0x180FF0 IsReady_6BFA38 (was 00180ff0_IsReady_6BFA38.cpp) =====
// 0x180FF0 IsReady_6BFA38(): sets up the object at 0x6BFA38 the first time (func_180C00 (0x180C00)(it), the flag
// 0x6BFA60 = 1, atexit (0x314EB8)(0x1810C8)); returns Return1_182BA8 (0x182BA8)(1) when its +8 is set, else 1
#include "ps2x_decomp.h"
namespace fn_00180ff0 {
PS2X_DECOMP(0x180FF0, IsReady_6BFA38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = 0x6BFA38u;
    if (g.ld32(0x6BFA60u) == 0)
    {
        call(rdram, ctx, runtime, 0x180C00u, {object});
        g.st32(0x6BFA60u, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1810C8u});
    }
    setReg(ctx, 3, object);
    if (g.ld32(object + 8) == 0)
    {
        setReg(ctx, 4, 1);
        ret(ctx, 1);
        return;
    }
    const uint32_t result = call(rdram, ctx, runtime, 0x182BA8u, {1});
    setReg(ctx, 4, result);
    retVoid(ctx);
}
} // namespace fn_00180ff0

// ===== 0x181060 SetValue_181060 (was 00181060_SetValue_181060.cpp) =====
// 0x181060 SetValue_181060(x): the first time only (flag at 0x6BFA60) func_180C00 (0x180C00)(the object at 0x6BFA38)
// and func_314EB8
// (0x314EB8)(func_1810C8) (atexit) to undo it; then the object's +0x24 = x; returns the object (0x6BFA38)
#include "ps2x_decomp.h"
namespace fn_00181060 {
PS2X_DECOMP(0x181060, SetValue_181060, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 0);
    if (g.ld32(0x6BFA60u) == 0)
    {
        call(rdram, ctx, runtime, 0x180C00u, {0x6BFA38u});
        g.st32(0x6BFA60u, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1810C8u});
    }
    g.st32(0x6BFA5Cu, x);
    ret(ctx, 0x6BFA38u);
}
} // namespace fn_00181060
