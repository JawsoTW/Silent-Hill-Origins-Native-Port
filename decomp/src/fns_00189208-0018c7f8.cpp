// Hand-written game functions 0x189208 to 0x18C7F8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x189208 Destruct_189208
//   0x1892E8 AimOrIdle_1892E8
//   0x189328 Call188ED0_189328
//   0x189348 HasName_189348
//   0x189390 Matches_189390
//   0x189400 Finish_189400
//   0x1894A0 IsDifferent_1894A0
//   0x189500 MatchesLookup_189500
//   0x1895A0 StaticConstructors_1895A0
//   0x1895C0 StaticDestructors_1895C0
//   0x1895E0 ReadRecords_1895E0
//   0x189768 FileStatics_189768
//   0x1897E0 New189828_1897E0
//   0x189828 Construct_189828
//   0x189878 Destroy_189878
//   0x1898D8 QueryValue_1898D8
//   0x189950 StaticConstructors_189950
//   0x189970 StaticDestructors_189970
//   0x189990 ReadRecords_189990
//   0x189AF0 FileStatics_189AF0
//   0x189B68 New189BB0_189B68
//   0x189BB0 Construct_189BB0
//   0x189C48 Destruct_189C48
//   0x189D10 HandleMessage_189D10
//   0x189D90 GetEntryCWordC0
//   0x189DB8 Call1892E8_189DB8
//   0x189DD8 StaticConstructors_189DD8
//   0x189DF8 StaticDestructors_189DF8
//   0x189E18 Construct_189E18
//   0x189F30 Dtor_189F30
//   0x18A0A0 RemoveKey_18A0A0
//   0x18A170 PlaceItem_18A170
//   0x18A2A8 PickTwo_18A2A8
//   0x18A388 SideAxes_18A388
//   0x18A4E8 SaveTree_18A4E8
//   0x18A6C8 LoadNamedTracks_18A6C8
//   0x18A8A8 Clear_18A8A8
//   0x18AA80 FindOrAddNamed_18AA80
//   0x18AC48 FindOrAddNamed_18AC48
//   0x18ADB0 PlaceOnPath_18ADB0
//   0x18B008 DeleteList_18B008
//   0x18B0C8 DestroyList_18B0C8
//   0x18B178 DeleteList_18B178
//   0x18B228 CreateSingleton_18B228
//   0x18B268 HandleTreeMessage_18B268
//   0x18B320 ResetMatrix_18B320
//   0x18B3A8 AddKey_18B3A8
//   0x18B480 MapToRange_18B480
//   0x18B5A0 AngleTo_18B5A0
//   0x18B6C8 FindNameOrDefault_18B6C8
//   0x18B700 SyncName_18B700
//   0x18B7A0 FindByName2C
//   0x18B850 FindByName2CPlus24
//   0x18B8E8 SetMatrix50
//   0x18B978 ReadRecords_18B978
//   0x18BA50 PickItemName_18BA50
//   0x18BC20 FileStatics_18BC20
//   0x18BC98 New18BCE0_18BC98
//   0x18BCE0 Construct_18BCE0
//   0x18BD48 SetVtablesAndCall_18BD48
//   0x18BD88 ReleaseSceneEntry_18BD88
//   0x18BE10 StaticConstructors_18BE10
//   0x18BE30 StaticDestructors_18BE30
//   0x18BE50 ReadRecords_18BE50
//   0x18BF30 FileStatics_18BF30
//   0x18BFA8 New18BFF0_18BFA8
//   0x18BFF0 Construct_18BFF0
//   0x18C060 Destruct_18C060
//   0x18C118 HandleMessage_18C118
//   0x18C1C0 StaticConstructors_18C1C0
//   0x18C1E0 StaticDestructors_18C1E0
//   0x18C200 ReadSettings_18C200
//   0x18C730 FileStatics_18C730
//   0x18C7A8 New18C7F8_18C7A8
//   0x18C7F8 Construct_18C7F8

// ===== 0x189208 Destruct_189208 (was 00189208_Destruct_189208.cpp) =====
// 0x189208 Destruct_189208(obj, flags): puts back the vtables 0x698BA0 (+0x7C), 0x698BC0 (+0x74) and 0x698C08 (+0x30),
// frees the blocks +0x9C, +0xA8 and +0xB0 (OperatorDelete (0x2022E0)), unlinks the links +0x84, +0x8C and +0x94
// (func_1FEB08 (0x1FEB08)) and destroys them from the back (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)), destroys the
// member +0x40 (Destroy_13C210 (0x13C210)(member, 0)) and ends in Destroy_188358 (0x188358)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_00189208 {
PS2X_DECOMP(0x189208, Destruct_189208, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x60);
    g.st32(obj + 0x7C, 0x698BA0u);
    const uint32_t first = g.ld32(obj + 0x9C);
    g.st32(obj + 0x74, 0x698BC0u);
    g.st32(obj + 0x30, 0x698C08u);
    call(rdram, ctx, runtime, 0x2022E0u, {first});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0xA8)});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0xB0)});
    for (const uint32_t link : {obj + 0x84, obj + 0x8C, obj + 0x94})
        call(rdram, ctx, runtime, 0x1FEB08u, {link});
    for (const uint32_t link : {obj + 0x94, obj + 0x8C, obj + 0x84})
        call(rdram, ctx, runtime, 0x1FEFB0u, {link, 2});
    call(rdram, ctx, runtime, 0x13C210u, {obj + 0x40, 0});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x188358u);
    retVoid(ctx);
}
} // namespace fn_00189208

// ===== 0x1892E8 AimOrIdle_1892E8 (was 001892e8_AimOrIdle_1892E8.cpp) =====
// 0x1892E8 AimOrIdle_1892E8(obj, target): when obj->+0xB8 is set, AimFlatAtTarget_134C10 (0x134C10)(target,
// obj); else func_188ED0 (0x188ED0)(obj, target); returns what that returns
#include "ps2x_decomp.h"
namespace fn_001892e8 {
PS2X_DECOMP(0x1892E8, AimOrIdle_1892E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), target = reg64(ctx, 5);
    setReg64(ctx, 3, obj);
    const uint32_t aim = g.ld32(static_cast<uint32_t>(obj) + 0xB8);
    setReg(ctx, 2, aim);
    setReg64(ctx, 4, target);
    if (aim != 0)
    {
        setReg64(ctx, 5, obj);
        call(rdram, ctx, runtime, 0x134C10u);
    }
    else
    {
        setReg64(ctx, 4, obj);
        call(rdram, ctx, runtime, 0x188ED0u);
    }
    retVoid(ctx);
}
} // namespace fn_001892e8

// ===== 0x189328 Call188ED0_189328 (was 00189328_Call188ED0_189328.cpp) =====
// 0x189328 Call188ED0_189328(a0, a1, a2, a3): func_188ED0 (0x188ED0) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_00189328 {
PS2X_DECOMP(0x189328, Call188ED0_189328, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x188ED0u);
    retVoid(ctx);
}
} // namespace fn_00189328

// ===== 0x189348 HasName_189348 (was 00189348_HasName_189348.cpp) =====
// 0x189348 HasName_189348(obj): 1 when func_189500 (0x189500)(obj) is set and obj->+0xA8 is a non-empty
// string, else 0
#include "ps2x_decomp.h"
namespace fn_00189348 {
PS2X_DECOMP(0x189348, HasName_189348, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t ok = (call(rdram, ctx, runtime, 0x189500u), reg64(ctx, 2));
    setReg64(ctx, 2, 0);
    if (ok != 0)
    {
        const uint32_t name = g.ld32(obj + 0xA8);
        setReg(ctx, 4, name);
        if (name != 0)
        {
            const int8_t first = static_cast<int8_t>(g.ld8(name));
            setReg(ctx, 3, static_cast<uint32_t>(static_cast<int32_t>(first)));
            setReg(ctx, 2, first != 0 ? 1 : 0);
        }
    }
    retVoid(ctx);
}
} // namespace fn_00189348

// ===== 0x189390 Matches_189390 (was 00189390_Matches_189390.cpp) =====
// 0x189390 Matches_189390(obj, x): whether func_189500 (0x189500)(obj, x) says so, obj's name at +0xA8 is a
// non-empty string and func_1971A0 (0x1971A0)(name, x) says so (1 or 0)
#include "ps2x_decomp.h"
namespace fn_00189390 {
PS2X_DECOMP(0x189390, Matches_189390, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    if (call(rdram, ctx, runtime, 0x189500u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t name = g.ld32(obj + 0xA8);
    if (name == 0 || g.ld8(name) == 0)
    {
        setReg(ctx, 4, name);
        ret(ctx, 0);
        return;
    }
    const uint32_t r = call(rdram, ctx, runtime, 0x1971A0u, {name, x});
    ret(ctx, r != 0 ? 1u : 0u);
}
} // namespace fn_00189390

// ===== 0x189400 Finish_189400 (was 00189400_Finish_189400.cpp) =====
// 0x189400 Finish_189400(obj): asks obj's virtual method at vtable +0x30 slot 0x28 (int16 delta at +0x28, method at
// +0x2C); when it says yes: stops the sound handle +0x94 (func_1FF460 (0x1FF460)(&{handle, 0}); not the "none"
// handle 0x701A70 or when handle->+0 is 0) and, when +0xAC is set, func_190758 (0x190758)(the word 0x338B2C,
// obj->+0xA8) and logs VarArgsStub1691F0 (0x1691F0)(5, 0x698B70, 0, obj->+0x9C). Returns 0.
#include "ps2x_decomp.h"
namespace fn_00189400 {
PS2X_DECOMP(0x189400, Finish_189400, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t vtable = g.ld32(obj + 0x30);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x28));
    const uint32_t method = g.ld32(vtable + 0x2C);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    setReg(ctx, 4, obj + delta);
    call(rdram, ctx, runtime, method);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    const uint32_t handle = g.ld32(obj + 0x94);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
    {
        g.st32(frame.at(0), handle);
        g.st32(frame.at(4), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    }
    if (g.ld32(obj + 0xAC) != 0)
    {
        call(rdram, ctx, runtime, 0x190758u, {g.ld32(0x338B2Cu), g.ld32(obj + 0xA8)});
        call(rdram, ctx, runtime, 0x1691F0u, {5, 0x698B70u, 0, g.ld32(obj + 0x9C)});
    }
    ret(ctx, 0);
}
} // namespace fn_00189400

// ===== 0x1894A0 IsDifferent_1894A0 (was 001894a0_IsDifferent_1894A0.cpp) =====
// 0x1894A0 IsDifferent_1894A0(obj): 1 unless func_189500 (0x189500)(obj) says so and obj's name at +0x9C is a
// non-empty string; then whether func_190E98 (0x190E98)(the object at 0x338B2C, name) differs from obj->+0xA0
#include "ps2x_decomp.h"
namespace fn_001894a0 {
PS2X_DECOMP(0x1894A0, IsDifferent_1894A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (call(rdram, ctx, runtime, 0x189500u) == 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t name = g.ld32(obj + 0x9C);
    setReg(ctx, 2, 1);
    if (name == 0)
    {
        retVoid(ctx);
        return;
    }
    if (g.ld8(name) == 0)
    {
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x190E98u, {g.ld32(0x338B2Cu), name});
    ret(ctx, (sext(g.ld32(obj + 0xA0)) ^ reg64(ctx, 2)) != 0 ? 1u : 0u);
}
} // namespace fn_001894a0

// ===== 0x189500 MatchesLookup_189500 (was 00189500_MatchesLookup_189500.cpp) =====
// 0x189500 MatchesLookup_189500(obj): like MatchesLookup_16D270 (0x16D270) with the key at +0xB0, the table word
// 0x338AC4 and the value at +0xB4: 1 when there is no key, else whether func_1F48D0 (0x1F48D0) / func_1F4F58
// (0x1F4F58) / func_1F4D20 (0x1F4D20) find it and the result equals obj->+0xB4
#include "ps2x_decomp.h"
namespace fn_00189500 {
PS2X_DECOMP(0x189500, MatchesLookup_189500, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t key = g.ld32(obj + 0xB0);
    if (key == 0)
        return ret(ctx, 1);
    const uint32_t table = g.ld32(0x338AC4u);
    call(rdram, ctx, runtime, 0x1F48D0u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, table);
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x1F4F58u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, key);
    setReg(ctx, 6, frame.at(0));
    call(rdram, ctx, runtime, 0x1F4D20u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    ret(ctx, g.ld32(frame.at(0)) == g.ld32(obj + 0xB4) ? 1u : 0u);
}
} // namespace fn_00189500

// ===== 0x1895A0 StaticConstructors_1895A0 (was 001895a0_StaticConstructors_1895A0.cpp) =====
// 0x1895A0 StaticConstructors_1895A0(): runs the static constructors of one source file: func_188FD0 (0x188FD0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001895a0 {
PS2X_DECOMP(0x1895A0, StaticConstructors_1895A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x188FD0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001895a0

// ===== 0x1895C0 StaticDestructors_1895C0 (was 001895c0_StaticDestructors_1895C0.cpp) =====
// 0x1895C0 StaticDestructors_1895C0(): runs the static destructors of one source file: func_188FD0 (0x188FD0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001895c0 {
PS2X_DECOMP(0x1895C0, StaticDestructors_1895C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x188FD0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001895c0

// ===== 0x1895E0 ReadRecords_1895E0 (was 001895e0_ReadRecords_1895E0.cpp) =====
// 0x1895E0 ReadRecords_1895E0(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6CBD30)) and walks its records {size, type, data...} until a
// size of 0: types 0 / 1 keep the data's address in obj+0x44 / +0x48 unless the check at 0x7310BC(data) says 0,
// types 2 / 3 store the data word as an unsigned float in obj+0x4C / +0x50. Each step moves the cursor by the size
// and calls SkipToNextChunk (0x1FC320)(&reader, 1). Ends with AddKey_18B3A8 (0x18B3A8)(the word 0x338ACC, obj).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001895e0 {
PS2X_DECOMP(0x1895E0, ReadRecords_1895E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6CBD30u));
    call(rdram, ctx, runtime, 0x1FC700u);
    auto unsignedToFloat = [&](uint32_t v) {
        if (static_cast<int32_t>(v) >= 0)
            return cvtsw(static_cast<int32_t>(v));
        const float half = cvtsw(static_cast<int32_t>((v >> 1) | (v & 1)));
        return add_s(half, half);
    };
    if (g.ld32(g.ld32(reader)) != 0)
        do
        {
            const uint32_t record = g.ld32(reader);
            const uint32_t type = g.ld32(record + 4), data = record + 8;
            if (type == 0 || type == 1)
            {
                const uint32_t slot = obj + (type == 0 ? 0x44u : 0x48u);
                g.st32(slot, data);
                setReg(ctx, 5, type);
                if (call(rdram, ctx, runtime, g.ld32(0x7310BCu), {data}) == 0)
                    g.st32(slot, 0);
            }
            else if (type == 2 || type == 3)
            {
                ctx->f[0] = unsignedToFloat(g.ld32(data));
                g.stf(obj + (type == 2 ? 0x4Cu : 0x50u), ctx->f[0]);
            }
            const uint32_t at = g.ld32(reader);
            g.st32(reader, at + g.ld32(at));
            call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        } while (g.ld32(g.ld32(reader)) != 0);
    call(rdram, ctx, runtime, 0x18B3A8u, {g.ld32(0x338ACCu), obj});
    retVoid(ctx);
}
} // namespace fn_001895e0

// ===== 0x189768 FileStatics_189768 (was 00189768_FileStatics_189768.cpp) =====
// 0x189768 FileStatics_189768(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6CBD30 = func_1FC9A8 (0x1FC9A8)(0x698CF0) and the
// pool
// at 0x6CBD38 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x698CF0, New189828_1897E0 (0x1897E0), 0x54));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00189768 {
PS2X_DECOMP(0x189768, FileStatics_189768, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6CBD30u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x698CF0u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6CBD38u, 0x698CF0u, 0x1897E0u, 0x54});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6CBD38u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00189768

// ===== 0x1897E0 New189828_1897E0 (was 001897e0_New189828_1897E0.cpp) =====
// 0x1897E0 New189828_1897E0(owner): allocates 0x54 bytes (func_2023C0 (0x2023C0)(0x54, 2)),
// constructs it with func_189828 (0x189828)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_001897e0 {
PS2X_DECOMP(0x1897E0, New189828_1897E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x54, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x189828u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_001897e0

// ===== 0x189828 Construct_189828 (was 00189828_Construct_189828.cpp) =====
// 0x189828 Construct_189828(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x698C88 and +0x34 = 0x698CA8, +0x44, +0x48, +0x4C, +0x50 = 0; returns obj
#include "ps2x_decomp.h"
namespace fn_00189828 {
PS2X_DECOMP(0x189828, Construct_189828, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x698C88u);
    g.st32(o + 0x34, 0x698CA8u);
    g.st32(o + 0x44, 0);
    g.st32(o + 0x48, 0);
    g.st32(o + 0x4C, 0);
    g.st32(o + 0x50, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00189828

// ===== 0x189878 Destroy_189878 (was 00189878_Destroy_189878.cpp) =====
// 0x189878 Destroy_189878(obj, flags): a destructor: vtables +0x3C = 0x698C88 and +0x34 = 0x698CA8,
// func_18A0A0 (0x18A0A0)(the object at 0x338ACC, obj), then the base destructor func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_00189878 {
PS2X_DECOMP(0x189878, Destroy_189878, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x698C88u);
    g.st32(o + 0x34, 0x698CA8u);
    call(rdram, ctx, runtime, 0x18A0A0u, {g.ld32(0x338ACCu), o});
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_00189878

// ===== 0x1898D8 QueryValue_1898D8 (was 001898d8_QueryValue_1898D8.cpp) =====
// 0x1898D8 QueryValue_1898D8(obj): when obj->+0x48 (a key) is set: with the current object from func_1F48D0
// (0x1F48D0)(), func_1F4F58 (0x1F4F58)(it, the word 0x338AC8, 0) and Call1F5340Kind1 (0x1F4D20)(that, key, &out);
// returns out when all of them gave something, else 0 (1 when there is no key)
#include "ps2x_decomp.h"
namespace fn_001898d8 {
PS2X_DECOMP(0x1898D8, QueryValue_1898D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t key = g.ld32(obj + 0x48);
    if (key == 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t table = g.ld32(0x338AC8u);
    bool ok = false;
    call(rdram, ctx, runtime, 0x1F48D0u); // a0 is still obj
    const uint64_t current = reg64(ctx, 2);
    if (current != 0)
    {
        setReg64(ctx, 4, current);
        setReg(ctx, 5, table);
        setReg(ctx, 6, 0);
        call(rdram, ctx, runtime, 0x1F4F58u);
        const uint64_t found = reg64(ctx, 2);
        if (found != 0)
        {
            setReg64(ctx, 4, found);
            setReg(ctx, 5, key);
            setReg(ctx, 6, frame.at(0));
            ok = call(rdram, ctx, runtime, 0x1F4D20u) != 0;
        }
    }
    setReg(ctx, 3, ok ? 1u : 0u);
    ret(ctx, ok ? g.ld32(frame.at(0)) : 0u);
}
} // namespace fn_001898d8

// ===== 0x189950 StaticConstructors_189950 (was 00189950_StaticConstructors_189950.cpp) =====
// 0x189950 StaticConstructors_189950(): runs the static constructors of one source file: func_189768 (0x189768)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00189950 {
PS2X_DECOMP(0x189950, StaticConstructors_189950, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x189768u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00189950

// ===== 0x189970 StaticDestructors_189970 (was 00189970_StaticDestructors_189970.cpp) =====
// 0x189970 StaticDestructors_189970(): runs the static destructors of one source file: func_189768 (0x189768)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00189970 {
PS2X_DECOMP(0x189970, StaticDestructors_189970, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x189768u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00189970

// ===== 0x189990 ReadRecords_189990 (was 00189990_ReadRecords_189990.cpp) =====
// 0x189990 ReadRecords_189990(obj, src): func_188CF8 (0x188CF8)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6CBD40)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x698D00): type 0 keeps the data in obj+0xD8 unless the check at 0x7310BC(data) says 0,
// types 1 / 3 keep data word + 1 (at most 0x26) in obj+0xC0 / +0xCC, types 2 / 4 AssignRef1FECD8 (0x1FF3D0)
// (obj+0x78, obj+0xC4 / +0xD0, data, 0). Each step moves the cursor by the size and calls SkipToNextChunk
// (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_00189990 {
PS2X_DECOMP(0x189990, ReadRecords_189990, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x188CF8u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6CBD40u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4), data = record + 8;
        setReg(ctx, 2, 0x6A0000u);
        switch (type)
        {
        case 0:
            g.st32(obj + 0xD8, data);
            if (call(rdram, ctx, runtime, g.ld32(0x7310BCu), {data}) == 0)
                g.st32(obj + 0xD8, 0);
            break;
        case 1:
        case 3:
        {
            const uint32_t level = g.ld32(data) + 1;
            g.st32(obj + (type == 1 ? 0xC0u : 0xCCu), level < 0x26 ? level : 0x26u);
            break;
        }
        case 2: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x78, obj + 0xC4, data, 0}); break;
        case 4: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x78, obj + 0xD0, data, 0}); break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00189990

// ===== 0x189AF0 FileStatics_189AF0 (was 00189af0_FileStatics_189AF0.cpp) =====
// 0x189AF0 FileStatics_189AF0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6CBD40 = func_1FC9A8 (0x1FC9A8)(0x698DD0) and the
// pool
// at 0x6CBD48 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x698DD0, New189BB0_189B68 (0x189B68), 0xE0));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00189af0 {
PS2X_DECOMP(0x189AF0, FileStatics_189AF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6CBD40u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x698DD0u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6CBD48u, 0x698DD0u, 0x189B68u, 0xE0});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6CBD48u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00189af0

// ===== 0x189B68 New189BB0_189B68 (was 00189b68_New189BB0_189B68.cpp) =====
// 0x189B68 New189BB0_189B68(owner): allocates 0xE0 bytes (func_2023C0 (0x2023C0)(0xE0, 2)),
// constructs it with func_189BB0 (0x189BB0)(it, owner) and returns a pointer to its base part (+0x44), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00189b68 {
PS2X_DECOMP(0x189B68, New189BB0_189B68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xE0, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x189BB0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x44u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00189b68

// ===== 0x189BB0 Construct_189BB0 (was 00189bb0_Construct_189BB0.cpp) =====
// 0x189BB0 Construct_189BB0(obj): base constructor func_1890B8 (0x1890B8)(obj), vtables +0x7C = 0x698D18,
// +0x74 = 0x698D38, +0x30 = 0x698D80, the refs +0xC4 and +0xD0 cleared (ClearRef (0x1FEF98)), +0xDC = -1,
// +0xD8 = 0; returns obj
#include "ps2x_decomp.h"
namespace fn_00189bb0 {
PS2X_DECOMP(0x189BB0, Construct_189BB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x1890B8u);
    g.st32(obj + 0x7C, 0x698D18u);
    g.st32(obj + 0x74, 0x698D38u);
    g.st32(obj + 0x30, 0x698D80u);
    for (uint32_t i = 0; i < 2; ++i)
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xC4 + i * 0xC});
    g.st32(obj + 0xDC, 0xFFFFFFFFu);
    g.st32(obj + 0xD8, 0);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_00189bb0

// ===== 0x189C48 Destruct_189C48 (was 00189c48_Destruct_189C48.cpp) =====
// 0x189C48 Destruct_189C48(obj, flags): puts back the vtables 0x698D18 (+0x7C), 0x698D38 (+0x74) and 0x698D80
// (+0x30), releases the two links +0xC4 and +0xD0 from the list +0x78 (ReleaseRef (0x1FEC30), func_1FEB08 (0x1FEB08)),
// destroys the 12-byte members +0xCC and +0xC0 from the back (DeletingDtor_1FEFB0 (0x1FEFB0)(member + 4, 2)) and ends in func_189208 (0x189208)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_00189c48 {
PS2X_DECOMP(0x189C48, Destruct_189C48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x50);
    g.st32(obj + 0x7C, 0x698D18u);
    g.st32(obj + 0x74, 0x698D38u);
    g.st32(obj + 0x30, 0x698D80u);
    for (uint32_t link = obj + 0xC4, i = 0; i < 2; ++i, link += 0xC)
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x78, link});
        call(rdram, ctx, runtime, 0x1FEB08u, {link});
    }
    // The member array starts at obj + 0xC0; the game skips it when that address is 0.
    if (obj + 0xC0 != 0)
    {
        for (uint32_t member = obj + 0xCC; member != obj + 0xB4; member -= 0xC)
            call(rdram, ctx, runtime, 0x1FEFB0u, {member + 4, 2});
    }
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x189208u);
    retVoid(ctx);
}
} // namespace fn_00189c48

// ===== 0x189D10 HandleMessage_189D10 (was 00189d10_HandleMessage_189D10.cpp) =====
// 0x189D10 HandleMessage_189D10(obj, msg): for each of the two ids at obj->+0xC4 and +0xD0 that msg->+0 matches:
// obj->+0xDC = its index and func_18A170 (0x18A170)(the word 0x338ACC, obj)
#include "ps2x_decomp.h"
namespace fn_00189d10 {
PS2X_DECOMP(0x189D10, HandleMessage_189D10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole), msg = arg(ctx, 1);
    for (uint32_t index = 0; index < 2; ++index)
    {
        const uint32_t id = g.ld32(obj + 0xC4 + index * 0xC);
        setReg(ctx, 3, id);
        setReg(ctx, 2, g.ld32(msg));
        if (g.ld32(msg) == id)
        {
            g.st32(obj + 0xDC, index);
            setReg(ctx, 4, g.ld32(0x338ACCu));
            setReg64(ctx, 5, objWhole);
            call(rdram, ctx, runtime, 0x18A170u);
        }
    }
    setReg(ctx, 2, 0);
    retVoid(ctx);
}
} // namespace fn_00189d10

// ===== 0x189D90 GetEntryCWordC0 (was 00189d90_GetEntryCWordC0.cpp) =====
// 0x189D90 GetEntryCWordC0(obj): for i = obj->+0xDC below 2, the word at +0xC0 of entry i (12 bytes each) of obj;
// else 0x26.
#include "ps2x_decomp.h"
namespace fn_00189d90 {
PS2X_DECOMP(0x189D90, GetEntryCWordC0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t i = g.ld32(obj + 0xDC);
    if (i >= 2u)
        return ret(ctx, 0x26);
    ret(ctx, g.ld32(i * 12u + obj + 0xC0));
}
} // namespace fn_00189d90

// ===== 0x189DB8 Call1892E8_189DB8 (was 00189db8_Call1892E8_189DB8.cpp) =====
// 0x189DB8 Call1892E8_189DB8(a0, a1, a2, a3): func_1892E8 (0x1892E8) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_00189db8 {
PS2X_DECOMP(0x189DB8, Call1892E8_189DB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1892E8u);
    retVoid(ctx);
}
} // namespace fn_00189db8

// ===== 0x189DD8 StaticConstructors_189DD8 (was 00189dd8_StaticConstructors_189DD8.cpp) =====
// 0x189DD8 StaticConstructors_189DD8(): runs the static constructors of one source file: func_189AF0 (0x189AF0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00189dd8 {
PS2X_DECOMP(0x189DD8, StaticConstructors_189DD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x189AF0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00189dd8

// ===== 0x189DF8 StaticDestructors_189DF8 (was 00189df8_StaticDestructors_189DF8.cpp) =====
// 0x189DF8 StaticDestructors_189DF8(): runs the static destructors of one source file: func_189AF0 (0x189AF0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00189df8 {
PS2X_DECOMP(0x189DF8, StaticDestructors_189DF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x189AF0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00189df8

// ===== 0x189E18 Construct_189E18 (was 00189e18_Construct_189E18.cpp) =====
// 0x189E18 Construct_189E18(obj): vtable 0x698E58 at +4, +0 = 1, two empty lists at +0x28 / +0x38 (vtables 0x698E90
// / 0x698E78 at their +0xC), +0x90..+0x9C = 0, clears +8..+0x27 (memset 0x3124F4), resets the transform at +0x50
// (identity rows, the rest 0; flags 0x20003 in +0x5C) and registers for 0x6F86D0 and 0x6F86C8 (Call1FECD8IfNot701A70
// (0x1FF260)(obj, id, 0, 0x8000)). Returns obj.
#include "ps2x_decomp.h"
namespace fn_00189e18 {
PS2X_DECOMP(0x189E18, Construct_189E18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    g.st32(obj + 4, 0x698E58u);
    g.st32(obj + 0, 1);
    g.st32(obj + 0x34, 0x698E90u);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x30, 0);
    g.st32(obj + 0x2C, 0);
    g.st32(obj + 0x44, 0x698E78u);
    g.st32(obj + 0x38, 0);
    g.st32(obj + 0x40, 0);
    g.st32(obj + 0x3C, 0);
    g.st32(obj + 0x90, 0);
    g.st32(obj + 0x94, 0);
    g.st32(obj + 0x98, 0);
    g.st32(obj + 0x9C, 0);
    setReg(ctx, 2, obj + 0x28);
    setReg(ctx, 3, obj + 0x38);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 8, 0, 0x20});
    const uint32_t m = obj + 0x50;
    ctx->f[1] = 1.0f;
    ctx->f[0] = 0.0f;
    g.stf(m + 0x28, 1.0f);
    g.stf(m + 0x14, 1.0f);
    g.stf(m + 0x00, 1.0f);
    for (uint32_t off : {0x10u, 0x08u, 0x04u, 0x24u, 0x20u, 0x18u, 0x34u, 0x38u, 0x30u})
        g.stf(m + off, 0.0f);
    setReg(ctx, 3, m);
    g.st32(obj + 0x5C, g.ld32(obj + 0x5C) | 0x20003u);
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6F86D0u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6F86C8u, 0, 0x8000u});
    ret(ctx, obj);
}
} // namespace fn_00189e18

// ===== 0x189F30 Dtor_189F30 (was 00189f30_Dtor_189F30.cpp) =====
// 0x189F30 Dtor_189F30(obj, flags): sets the vtable obj+4 = 0x698E58, clears obj+8..+0x27 (memset (0x3124F4)),
// releases 0x6F86D0 and 0x6F86C8 from obj (ReleaseRef (0x1FEC30)), stamps the lists obj+0x38 / obj+0x28 with the
// vtables 0x698E78 / 0x698E90 and unlinks and deletes all their nodes (head +4, tail +8, count +0; node next +4,
// prev +8), then ends in Dtor_6A35D0 (0x1FF188)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_00189f30 {
PS2X_DECOMP(0x189F30, Dtor_189F30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    g.st32(obj + 4, 0x698E58u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 8, 0, 0x20});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6F86D0u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6F86C8u});
    struct ListInfo { uint32_t off, vtable; };
    for (const ListInfo &info : {ListInfo{0x38u, 0x698E78u}, ListInfo{0x28u, 0x698E90u}})
    {
        const uint32_t list = obj + info.off;
        const uint32_t head = g.ld32(list + 4);
        g.st32(list + 0xC, info.vtable);
        if (head == 0)
            continue;
        uint32_t node;
        while ((node = g.ld32(list + 4)) != 0)
        {
            const uint32_t prev = g.ld32(node + 8), next = g.ld32(node + 4);
            if (prev == 0)
                g.st32(list + 4, next);
            else
                g.st32(prev + 4, next);
            const uint32_t after = g.ld32(node + 4), before = g.ld32(node + 8);
            if (after == 0)
                g.st32(list + 8, before);
            else
                g.st32(after + 8, before);
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            g.st32(list, g.ld32(list) - 1);
        }
    }
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FF188u);
    retVoid(ctx);
}
} // namespace fn_00189f30

// ===== 0x18A0A0 RemoveKey_18A0A0 (was 0018a0a0_RemoveKey_18A0A0.cpp) =====
// 0x18A0A0 RemoveKey_18A0A0(obj, key): finds the node with the key in the list at obj+0x38 {count, head +4, tail +8;
// node {key, next +4, prev +8}}; if there is one, the first node with that same key is unlinked, freed
// (OperatorDelete (0x2022E0)) and the count lowered. Returns the new count, the node when none was unlinked, or 0
// without a match. The key is also left in a word on the stack.
#include "ps2x_decomp.h"
namespace fn_0018a0a0 {
PS2X_DECOMP(0x18A0A0, RemoveKey_18A0A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t key = reg64(ctx, 5);
    const Frame frame(ctx, 0x30);
    g.st32(frame.at(0), static_cast<uint32_t>(key));
    uint32_t match = 0;
    for (uint32_t node = g.ld32(obj + 0x3C); node != 0; node = g.ld32(node + 4))
    {
        if (sext(g.ld32(node)) == key)
        {
            match = node;
            break;
        }
    }
    if (match == 0)
        return ret(ctx, 0u);
    const uint32_t list = obj + 0x38;
    uint32_t victim = g.ld32(list + 4), last = match;
    while (victim != 0)
    {
        last = g.ld32(victim);
        if (last == g.ld32(match))
            break;
        victim = g.ld32(victim + 4);
    }
    if (victim == 0)
        return ret(ctx, last);
    const uint32_t prev = g.ld32(victim + 8);
    g.st32(prev == 0 ? list + 4 : prev + 4, g.ld32(victim + 4));
    const uint32_t next = g.ld32(victim + 4);
    g.st32(next == 0 ? list + 8 : next + 8, g.ld32(victim + 8));
    call(rdram, ctx, runtime, 0x2022E0u, {victim});
    const uint32_t count = g.ld32(list) - 1;
    g.st32(list, count);
    ret(ctx, count);
}
} // namespace fn_0018a0a0

// ===== 0x18A170 PlaceItem_18A170 (was 0018a170_PlaceItem_18A170.cpp) =====
// 0x18A170 PlaceItem_18A170(map, item): finds the item's marker by name (item->+0xD8, else FindNameOrDefault_18B6C8
// 0x18B6C8; FindByName2C 0x18B7A0), makes its entry (func_18AC48 0x18AC48)(map, marker, item->+4, 1) and fills it:
// +0x24 / +0x28 = the map position of the item's x / z (GetPart40 0x13C330 on item + 0x40, MapToRange_18B480
// 0x18B480), +0x2C = the angle of the item's facing (the vector at item->+0x80 + 0x30, AngleTo_18B5A0 0x18B5A0), +0x30
// = GetEntryCWordC0 (0x189D90)(item).
#include "ps2x_decomp.h"
namespace fn_0018a170 {
PS2X_DECOMP(0x18A170, PlaceItem_18A170, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t map = arg(ctx, 0), item = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    const uint32_t pos = frame.at(0), facing = frame.at(0x10), facingCopy = frame.at(0x20), mx = frame.at(0x30),
                   mz = frame.at(0x34);
    uint32_t name = g.ld32(item + 0xD8);
    const uint32_t owner = g.ld32(item + 4);
    if (name == 0)
    {
        name = call(rdram, ctx, runtime, 0x18B6C8u);
        call(rdram, ctx, runtime, 0x18B7A0u, {map, name});
        name = 0; // the name passed on below stays 0 in this case
    }
    else
        call(rdram, ctx, runtime, 0x18B7A0u, {map, name});
    const uint32_t marker = static_cast<uint32_t>(reg64(ctx, 2));
    const uint32_t entry = call(rdram, ctx, runtime, 0x18AC48u, {map, marker, owner, 1});
    g.st32(mx, 0);
    g.st32(mz, 0);
    const uint32_t part = item + 0x40;
    ctx->f[0] = g.ldf(call(rdram, ctx, runtime, 0x13C330u, {part}));
    g.stf(pos, ctx->f[0]);
    ctx->f[0] = g.ldf(call(rdram, ctx, runtime, 0x13C330u, {part}) + 8);
    g.stf(pos + 4, ctx->f[0]);
    call(rdram, ctx, runtime, 0x18B480u, {map, pos, mx, mz, name});
    g.st32(entry + 0x24, g.ld32(mx));
    g.st32(entry + 0x28, g.ld32(mz));
    const uint32_t matrix = g.ld32(part + 0x40);
    const uint64_t xy = g.ldu64(matrix + 0x30);
    const uint32_t z = g.ld32(matrix + 0x38);
    g.stu64(facing, xy);
    g.st32(facing + 8, z);
    g.stu64(facingCopy, g.ldu64(facing));
    g.st32(facingCopy + 8, g.ld32(facing + 8));
    setReg64(ctx, 2, xy);
    setReg(ctx, 3, z);
    setReg(ctx, 7, z);
    call(rdram, ctx, runtime, 0x18B5A0u, {map, facingCopy, name});
    g.stf(entry + 0x2C, ctx->f[0]);
    g.st32(entry + 0x30, call(rdram, ctx, runtime, 0x189D90u, {item}));
    retVoid(ctx);
}
} // namespace fn_0018a170

// ===== 0x18A2A8 PickTwo_18A2A8 (was 0018a2a8_PickTwo_18A2A8.cpp) =====
// 0x18A2A8 PickTwo_18A2A8(obj, out, name): goes through the list obj->+0x3C {entry, next} and writes up to two
// entries to out[]: without a name the ones QueryValue_1898D8 (0x1898D8)(entry) says yes to, with a name the ones
// whose name entry->+0x44 is the same ignoring case (StrEqualNoCase (0x1971A0)). Returns 1 when it found two.
#include "ps2x_decomp.h"
namespace fn_0018a2a8 {
PS2X_DECOMP(0x18A2A8, PickTwo_18A2A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t out = arg(ctx, 1);
    const uint64_t name = reg64(ctx, 6);
    const Frame frame(ctx, 0x60);
    uint32_t found = 0;
    for (uint32_t link = g.ld32(obj + 0x3C); link != 0; link = g.ld32(link + 4))
    {
        const uint32_t entry = g.ld32(link);
        if (name == 0)
        {
            call(rdram, ctx, runtime, 0x1898D8u, {entry});
        }
        else
        {
            setReg64(ctx, 4, name);
            setReg(ctx, 5, g.ld32(entry + 0x44));
            call(rdram, ctx, runtime, 0x1971A0u);
        }
        if (reg64(ctx, 2) != 0 && found < 2)
        {
            g.st32(out, entry);
            ++found;
            out += 4;
        }
    }
    ret(ctx, found == 2 ? 1u : 0u);
}
} // namespace fn_0018a2a8

// ===== 0x18A388 SideAxes_18A388 (was 0018a388_SideAxes_18A388.cpp) =====
// 0x18A388 SideAxes_18A388(obj, forward, side, which): PickTwo_18A2A8 (0x18A2A8)(obj, &picked, which). With a pick,
// takes the picked object's (+0x40) direction +0x30 with y = 0, scales it to length 1 (sqrt of Dot3 (0x1190B0);
// a zero length leaves it as is) and stores 0 minus it in forward (z, x, y order, z from a cleared word); without a
// pick forward = (0, 0, -1). Then side = forward x (0, 1, 0), written x, y, z.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ. The c.lt.s compare follows IEEE rules (NaN, Inf,
// denormals), which the EE FPU does not have (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0018a388 {
PS2X_DECOMP(0x18A388, SideAxes_18A388, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t forward = arg(ctx, 1), side = arg(ctx, 2);
    const uint64_t which = reg64(ctx, 7);
    const Frame frame(ctx, 0x50);
    const uint32_t picked = frame.at(0), dir = frame.at(0x10);
    setReg(ctx, 5, picked);
    setReg64(ctx, 6, which);
    if (call(rdram, ctx, runtime, 0x18A2A8u) != 0)
    {
        const uint32_t from = g.ld32(g.ld32(picked) + 0x40);
        g.stu64(dir, g.ldu64(from + 0x30));
        g.st32(dir + 8, g.ld32(from + 0x38));
        g.st32(dir + 4, 0);
        call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
        const float length = sqrt_s(ctx->f[0]);
        float scale = length;
        if (setCC(ctx, lt_s(0.0f, length)))
            scale = div_s(1.0f, length);
        const float x = mul_s(g.ldf(dir), scale), y = mul_s(g.ldf(dir + 4), scale), z = mul_s(g.ldf(dir + 8), scale);
        g.stf(dir, x);
        g.stf(dir + 4, y);
        g.stf(dir + 8, z);
        g.st32(forward + 8, 0);
        const float zero = g.ldf(forward + 8);
        const float nz = sub_s(zero, z), nx = sub_s(zero, x), ny = sub_s(zero, y);
        g.stf(forward + 8, nz);
        g.stf(forward, nx);
        g.stf(forward + 4, ny);
    }
    else
    {
        g.st32(forward, 0);
        g.stf(forward + 8, -1.0f);
        g.st32(forward + 4, 0);
    }
    g.st32(dir + 8, 0);
    g.stf(dir + 4, 1.0f);
    g.st32(dir, 0);
    const float upZ = g.ldf(dir + 8);
    const float yz = mul_s(g.ldf(forward + 4), upZ);
    g.stf(side, sub_s(yz, g.ldf(forward + 8)));
    const float zz = mul_s(g.ldf(forward + 8), upZ), xz = mul_s(g.ldf(forward), upZ);
    g.stf(side + 4, sub_s(zz, xz));
    const float yz2 = mul_s(g.ldf(forward + 4), upZ);
    const float sideZ = sub_s(g.ldf(forward), yz2);
    g.stf(side + 8, sideZ);
    ctx->f[0] = yz2;
    ctx->f[1] = sideZ;
    ctx->f[2] = upZ;
    retVoid(ctx);
}
} // namespace fn_0018a388

// ===== 0x18A4E8 SaveTree_18A4E8 (was 0018a4e8_SaveTree_18A4E8.cpp) =====
// 0x18A4E8 SaveTree_18A4E8(obj): v0 = 0x26 when the name obj+8 is empty. Otherwise it finds the save tree's branch
// for the word 0x338AD0 (FindOrCreate_6B4144 (0x1F48D0), FindOrAddByName (0x1F4F58)(root, it, 1); v0 = 0 when there
// is none), then the node for obj's name under it (FindOrAddByName(branch, obj+8, 1)), clears it (DeleteListItems
// (0x1F4B28)), stores the count obj+0x28 as 0x698E40 (Call1F5080Mode2Ref (0x1F4BE0)), and for each entry of the
// list obj+0x28 {count, head, tail; nodes {entry, next, prev}} makes a child keyed 0x10000, 1, 2 ...
// (FindInTreeOrCreate (0x1F4FD0)(node, key, 1)) holding the entry's name (Call1F5080Mode7_1F4C80 (0x1F4C80)(child,
// 0x698E48, entry)), its item count +0x24 (as 0x698E50) and each item of its list +0x24 as a 0x30-byte record
// (32 bytes copied, then +0x24 / +0x28 / the float +0x2C / +0x30; Call1F50E8Mode8 (0x1F4CF8)(child, index, &record,
// 0x30)). v0 = the last call's result.
#include "ps2x_decomp.h"
namespace fn_0018a4e8 {
PS2X_DECOMP(0x18A4E8, SaveTree_18A4E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xD0);
    const uint32_t record = frame.at(0);
    if (g.ld8(obj + 8) == 0)
        return ret(ctx, 0x26);
    g.st32(record + 0x2C, 0x26);
    g.st32(record + 0x20, 0);
    g.st32(record + 0x24, 0);
    g.st32(record + 0x28, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {record, 0, 0x20});
    const uint32_t root = call(rdram, ctx, runtime, 0x1F48D0u);
    const uint32_t branch = call(rdram, ctx, runtime, 0x1F4F58u, {root, g.ld32(0x338AD0u), 1});
    if (branch == 0)
        return ret(ctx, 0);
    const uint32_t node = call(rdram, ctx, runtime, 0x1F4F58u, {branch, obj + 8, 1});
    call(rdram, ctx, runtime, 0x1F4B28u, {node});
    uint32_t last = call(rdram, ctx, runtime, 0x1F4BE0u, {node, 0x698E40u, g.ld32(obj + 0x28)});
    uint32_t key = 0x10000;
    for (uint32_t link = g.ld32(obj + 0x2C); link != 0; link = g.ld32(link + 4))
    {
        const uint32_t entry = g.ld32(link);
        const uint32_t child = call(rdram, ctx, runtime, 0x1F4FD0u, {node, key, 1});
        call(rdram, ctx, runtime, 0x1F4C80u, {child, 0x698E48u, entry});
        const uint32_t nextKey = key + 1;
        last = call(rdram, ctx, runtime, 0x1F4BE0u, {child, 0x698E50u, g.ld32(entry + 0x24)});
        uint32_t index = 0;
        for (uint32_t item = g.ld32(entry + 0x28); item != 0; item = g.ld32(item + 4))
        {
            const uint32_t data = g.ld32(item);
            const uint64_t w0 = g.ldu64(data), w1 = g.ldu64(data + 8);
            const uint64_t w2 = g.ldu64(data + 0x10), w3 = g.ldu64(data + 0x18);
            g.stu64(record, w0);
            g.stu64(record + 8, w1);
            g.stu64(record + 0x10, w2);
            g.stu64(record + 0x18, w3);
            g.st32(record + 0x20, g.ld32(data + 0x24));
            g.st32(record + 0x24, g.ld32(data + 0x28));
            ctx->f[0] = g.ldf(data + 0x2C);
            g.stf(record + 0x28, ctx->f[0]);
            g.st32(record + 0x2C, g.ld32(data + 0x30));
            setReg(ctx, 8, data);
            setReg64(ctx, 9, w3);
            last = call(rdram, ctx, runtime, 0x1F4CF8u, {child, index, record, 0x30});
            ++index;
        }
        key = nextKey;
    }
    ret(ctx, last);
}
} // namespace fn_0018a4e8

// ===== 0x18A6C8 LoadNamedTracks_18A6C8 (was 0018a6c8_LoadNamedTracks_18A6C8.cpp) =====
// 0x18A6C8 LoadNamedTracks(owner, name): reads the tracks of name from the data tree. The root (FindOrCreate_6B4144)
// is searched for the section named [0x338AD0] (FindOrAddByName 0x1F4F58, creating it) and in it for name (not
// creating). The section's count of 0x698E40 (Call1F5340Kind2 0x1F4D48) gives the tracks; each one (node 0x10000 +
// i, FindInTreeOrCreate 0x1F4FD0) names its target (0x698E48, Call1F5340Kind7b 0x1F4DF8, found or added with
// FindOrAddNamed_18AA80 (owner, it, 1)) and has a count of 0x698E50 keys. Each key is read into a cleared 0x20-byte
// record with a type word 0x26 after it (Call1F53D0Kind8 0x1F4E70) and added to the target (FindOrAddNamed_18AC48
// (owner, target, key, 1)), which then gets the four words after the record at its +0x24..+0x30.
#include "ps2x_decomp.h"
namespace fn_0018a6c8 {
PS2X_DECOMP(0x18A6C8, LoadNamedTracks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t name = arg(ctx, 1);
    const Frame frame(ctx, 0xE0);
    const uint32_t key = frame.at(0), trackCount = frame.at(0x30), targetName = frame.at(0x34);
    const uint32_t keyCount = frame.at(0x38), keyExtra = frame.at(0x3C);
    const auto saveArea = [&](int r) { return frame.at(r == 31 ? 0x40u : 0xD0u - static_cast<uint32_t>(r - 16) * 0x10u); };
    for (int r = 16; r <= 23; ++r)
        std::memcpy(mem(rdram, saveArea(r)), &ctx->r[r], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[30], 16);
    std::memcpy(mem(rdram, saveArea(31)), &ctx->r[31], 8);
    const auto finish = [&]() {
        for (int r = 16; r <= 23; ++r)
            std::memcpy(&ctx->r[r], mem(rdram, saveArea(r)), 16);
        std::memcpy(&ctx->r[30], mem(rdram, frame.at(0x50)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, saveArea(31)), 8);
        retVoid(ctx);
    };
    const auto callWith = [&](uint32_t fn, uint64_t a0, uint64_t a1, uint64_t a2) {
        setReg64(ctx, 4, a0);
        setReg64(ctx, 5, a1);
        setReg64(ctx, 6, a2);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    constexpr uint32_t kFindByName = 0x1F4F58u, kCount = 0x1F4D48u;

    if (name == 0)
        return finish();
    setReg64(ctx, 2, sext(static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(name))))));
    if (g.ld8(name) == 0)
        return finish();
    call(rdram, ctx, runtime, 0x1F48D0u, {}); // FindOrCreate_6B4144
    const uint64_t section = callWith(kFindByName, reg64(ctx, 2), sext(g.ld32(0x338AD0u)), 1u);
    if (static_cast<uint32_t>(section) == 0)
        return finish();
    const uint64_t tracks = callWith(kFindByName, section, sext(static_cast<uint32_t>(owner) + 8u), 0u);
    if (static_cast<uint32_t>(tracks) == 0)
        return finish();
    g.st32(trackCount, 0u);
    callWith(kCount, tracks, 0x698E40u, trackCount); // Call1F5340Kind2
    if (g.ld32(trackCount) == 0)
        return finish();

    for (uint32_t i = 0; i < g.ld32(trackCount); ++i)
    {
        const uint64_t track = callWith(0x1F4FD0u, tracks, sext(i + 0x10000u), 0u); // FindInTreeOrCreate
        if (static_cast<uint32_t>(track) == 0)
            continue;
        g.st32(targetName, 0u);
        callWith(0x1F4DF8u, track, 0x698E48u, targetName); // Call1F5340Kind7b
        const uint64_t target = callWith(0x18AA80u, owner, sext(g.ld32(targetName)), 1u); // FindOrAddNamed_18AA80
        g.st32(keyExtra, 0u);
        g.st32(keyCount, 0u);
        callWith(kCount, track, 0x698E50u, keyCount);
        if (g.ld32(keyCount) == 0)
            continue;
        for (uint32_t k = 0; k < g.ld32(keyCount);)
        {
            g.st32(key + 0x20u, 0u);
            g.st32(key + 0x24u, 0u);
            g.st32(key + 0x28u, 0u);
            g.st32(key + 0x2Cu, 0x26u);
            callWith(0x3124F4u, key, 0u, 0x20u); // memset
            setReg(ctx, 7, keyExtra);
            callWith(0x1F4E70u, track, k, key); // Call1F53D0Kind8
            ++k;
            setReg(ctx, 7, 1u);
            const uint32_t added = static_cast<uint32_t>(callWith(0x18AC48u, owner, target, key)); // FindOrAddNamed_18AC48
            g.st32(added + 0x24u, g.ld32(key + 0x20u));
            g.st32(added + 0x28u, g.ld32(key + 0x24u));
            ctx->f[0] = g.ldf(key + 0x28u);
            g.stf(added + 0x2Cu, ctx->f[0]);
            g.st32(added + 0x30u, g.ld32(key + 0x2Cu));
        }
    }
    setReg(ctx, 2, 0u); // the loop's last sltu
    finish();
}
} // namespace fn_0018a6c8

// ===== 0x18A8A8 Clear_18A8A8 (was 0018a8a8_Clear_18A8A8.cpp) =====
// 0x18A8A8 Clear_18A8A8(table): for each entry in the list table+0x28 {count, head, tail; nodes {data, next, prev}}
// it deletes the data of every node in the entry's own list +0x24 (OperatorDelete (0x2022E0)), empties that list
// (unlink + delete each node), resets its vtable +0x30 = 0x698EA8, empties it again and deletes the entry. Then it
// empties the table's list the same way. v0 = 0.
#include "ps2x_decomp.h"
namespace fn_0018a8a8 {
PS2X_DECOMP(0x18A8A8, Clear_18A8A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    // unlinks and deletes every node of the list {count, head, tail}, head first
    const auto empty = [&](uint32_t list) {
        while (g.ld32(list + 4) != 0)
        {
            const uint32_t node = g.ld32(list + 4);
            const uint32_t prev = g.ld32(node + 8), next = g.ld32(node + 4);
            if (prev == 0)
                g.st32(list + 4, next);
            else
                g.st32(prev + 4, next);
            const uint32_t after = g.ld32(node + 4), before = g.ld32(node + 8);
            if (after == 0)
                g.st32(list + 8, before);
            else
                g.st32(after + 8, before);
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            g.st32(list, g.ld32(list) - 1);
        }
    };
    for (uint32_t node = g.ld32(table + 0x2C); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t entry = g.ld32(node);
        if (entry == 0)
            continue;
        const uint32_t own = entry + 0x24;
        for (uint32_t item = g.ld32(own + 4); item != 0; item = g.ld32(item + 4))
            call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(item)});
        empty(own);
        g.st32(own + 0xC, 0x698EA8u);
        empty(own);
        call(rdram, ctx, runtime, 0x2022E0u, {entry});
    }
    empty(table + 0x28);
    ret(ctx, 0);
}
} // namespace fn_0018a8a8

// ===== 0x18AA80 FindOrAddNamed_18AA80 (was 0018aa80_FindOrAddNamed_18AA80.cpp) =====
// 0x18AA80 FindOrAddNamed_18AA80(table, name, create): v0 = 0 without a name. Looks for an entry with name's hash
// (IdHash (0x197100)(name, -1)) at +0x20 and the same name (StrEqualNoCase (0x1971A0)(name, entry)) in the list
// table+0x28 {count, head, tail; nodes {entry, next, prev}} and returns it. If there is none and create is set it
// makes a 0x34-byte entry (func_2023C0 (0x2023C0)(0x34, 2)): an empty list at +0x24 with the vtable +0x30 =
// 0x698EA8, the name area +0..+0x1F cleared (memset (0x3124F4)), appends a node for it (func_202160 (0x202160)(12)),
// counts the table up, copies the name (TerminateThenHook731098 (0x206E68)(entry, name, 0x20)), hashes it into +0x20
// and empties the entry's own list (unlink + OperatorDelete (0x2022E0) each node). v0 = the entry (0 when not found
// and not created).
#include "ps2x_decomp.h"
namespace fn_0018aa80 {
PS2X_DECOMP(0x18AA80, FindOrAddNamed_18AA80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), name = arg(ctx, 1), create = arg(ctx, 2);
    const Frame frame(ctx, 0x70);
    if (name == 0)
        return ret(ctx, 0);
    const uint32_t hash = call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu});
    for (uint32_t node = g.ld32(table + 0x2C); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t entry = g.ld32(node);
        if (hash == g.ld32(entry + 0x20) && call(rdram, ctx, runtime, 0x1971A0u, {name, entry}) != 0)
            return ret(ctx, entry);
    }
    if (create == 0)
        return ret(ctx, 0);
    const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x34, 2});
    const uint32_t own = entry + 0x24; // the entry's list {count, head, tail}
    g.st32(entry + 0x20, 0);
    g.st32(own + 0xC, 0x698EA8u);
    g.st32(entry + 0x24, 0);
    g.st32(own + 4, 0);
    g.st32(own + 8, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {entry, 0, 0x20});
    const uint32_t list = table + 0x28;
    const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {12});
    g.st32(node + 0, entry);
    const uint32_t tail = g.ld32(list + 8);
    g.st32(node + 4, 0);
    g.st32(node + 8, tail);
    const uint32_t last = g.ld32(list + 8);
    if (last != 0)
        g.st32(last + 4, node);
    if (g.ld32(list + 4) == 0)
        g.st32(list + 4, node);
    g.st32(list + 8, node);
    g.st32(table + 0x28, g.ld32(table + 0x28) + 1);
    call(rdram, ctx, runtime, 0x206E68u, {entry, name, 0x20});
    g.st32(entry + 0x20, call(rdram, ctx, runtime, 0x197100u, {entry, 0xFFFFFFFFu}));
    while (g.ld32(own + 4) != 0)
    {
        const uint32_t first = g.ld32(own + 4);
        const uint32_t prev = g.ld32(first + 8);
        const uint32_t next = g.ld32(first + 4);
        if (prev == 0)
            g.st32(own + 4, next);
        else
            g.st32(prev + 4, next);
        const uint32_t after = g.ld32(first + 4);
        const uint32_t before = g.ld32(first + 8);
        if (after == 0)
            g.st32(own + 8, before);
        else
            g.st32(after + 8, before);
        call(rdram, ctx, runtime, 0x2022E0u, {first});
        g.st32(own, g.ld32(own) - 1);
    }
    ret(ctx, entry);
}
} // namespace fn_0018aa80

// ===== 0x18AC48 FindOrAddNamed_18AC48 (was 0018ac48_FindOrAddNamed_18AC48.cpp) =====
// 0x18AC48 FindOrAddNamed_18AC48(unused, owner, name, create): looks name up in owner's list (count +0x24, head
// +0x28, tail +0x2C; node {entry, next, prev}) by IdHash (0x197100)(name, -1) against entry+0x20 and
// StrEqualNoCase (0x1971A0). When it is missing and create is set, allocates a 0x34-byte entry (0x2023C0 (0x34, 2)),
// clears it, copies the name in (TerminateThenHook731098 (0x206E68)(entry, name, 0x20)), keeps its hash, sets +0x30 =
// 0x26 and appends it in a new 12-byte node (0x202160). v0 = the entry (0 when none).
#include "ps2x_decomp.h"
namespace fn_0018ac48 {
PS2X_DECOMP(0x18AC48, FindOrAddNamed_18AC48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 1);
    const uint64_t name = reg64(ctx, 6), create = reg64(ctx, 7);
    const Frame frame(ctx, 0x70);
    auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    auto hashOf = [&]() {
        setReg64(ctx, 4, name);
        setReg(ctx, 5, 0xFFFFFFFFu);
        call(rdram, ctx, runtime, 0x197100u);
        return reg64(ctx, 2);
    };
    uint32_t found = 0;
    if (owner != 0 && name != 0)
    {
        const uint64_t hash = hashOf();
        for (uint32_t node = g.ld32(owner + 0x28); node != 0; node = g.ld32(node + 4))
        {
            const uint32_t entry = g.ld32(node);
            if (hash != sx(g.ld32(entry + 0x20)))
                continue;
            setReg64(ctx, 4, name);
            setReg(ctx, 5, entry);
            if (call(rdram, ctx, runtime, 0x1971A0u) != 0)
            {
                found = entry;
                break;
            }
        }
    }
    if (create == 0 || found != 0 || name == 0 || owner == 0)
        return ret(ctx, found);
    const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x34, 2});
    g.st32(entry + 0x30, 0x26);
    for (uint32_t off : {0x20u, 0x24u, 0x28u, 0x2Cu})
        g.st32(entry + off, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {entry, 0, 0x20});
    setReg(ctx, 4, entry);
    setReg64(ctx, 5, name);
    setReg(ctx, 6, 0x20);
    call(rdram, ctx, runtime, 0x206E68u);
    g.st32(entry + 0x20, static_cast<uint32_t>(hashOf()));
    const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xC});
    const uint32_t list = owner + 0x24;
    g.st32(node, entry);
    const uint32_t tail = g.ld32(list + 8);
    g.st32(node + 4, 0);
    g.st32(node + 8, tail);
    if (g.ld32(list + 8) != 0)
        g.st32(g.ld32(list + 8) + 4, node);
    if (g.ld32(list + 4) == 0)
        g.st32(list + 4, node);
    g.st32(list + 8, node);
    g.st32(owner + 0x24, g.ld32(owner + 0x24) + 1);
    ret(ctx, entry);
}
} // namespace fn_0018ac48

// ===== 0x18ADB0 PlaceOnPath_18ADB0 (was 0018adb0_PlaceOnPath_18ADB0.cpp) =====
// 0x18ADB0 PlaceOnPath_18ADB0(obj): for the position (x, z) = (obj+0x80, obj+0x88), PickTwo_18A2A8 (0x18A2A8)(obj,
// &pair, 0) picks the two path points around it; when it finds them, obj+0x94 / +0x98 get the values +0x4C / +0x50 of
// the two points interpolated by x / z between their parts' +0 / +8 coordinates (GetPart40 (0x13C330), turned into
// integers by SoftFloatToUInt (0x1F8088)). Then the direction obj+0x70..+0x78, flattened (y = 0) and normalised (Dot3
// (0x1190B0), sqrt; left as it is when the length is not above 0), gives obj+0x9C = the angle to the forward axis
// from SideAxes_18A388 (0x18A388)(obj, &forward, &side, 0) (Acosf26CC80 (0x26CC80)), turned into 2pi - angle when it
// points against the side axis. Clears obj+0x90.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ. The c.lt.s compares follow IEEE rules (NaN, Inf, denormals)
// where the EE has none (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0018adb0 {
PS2X_DECOMP(0x18ADB0, PlaceOnPath_18ADB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t pos = frame.at(0), pair = frame.at(0x10), dir = frame.at(0x20), forward = frame.at(0x30),
                   side = frame.at(0x40);
    ctx->f[1] = g.ldf(obj + 0x80);
    ctx->f[0] = g.ldf(obj + 0x88);
    g.stf(pos, ctx->f[1]);
    g.stf(pos + 4, ctx->f[0]);
    if (call(rdram, ctx, runtime, 0x18A2A8u, {obj, pair, 0}) != 0)
    {
        // one coordinate: the position between the two points' parts, mapped onto their values at +value
        const auto interpolate = [&](uint32_t coord, uint32_t at, uint32_t value) {
            const float a0 = g.ldf(call(rdram, ctx, runtime, 0x13C330u, {g.ld32(pair)}) + coord);
            const float b = g.ldf(call(rdram, ctx, runtime, 0x13C330u, {g.ld32(pair + 4)}) + coord);
            const float a = g.ldf(call(rdram, ctx, runtime, 0x13C330u, {g.ld32(pair)}) + coord);
            const float span = sub_s(b, a);
            const float offset = sub_s(g.ldf(at), a0);
            const float hi = g.ldf(g.ld32(pair + 4) + value), lo = g.ldf(g.ld32(pair) + value);
            ctx->f[1] = lo;
            ctx->f[0] = sub_s(hi, lo);
            ctx->f[12] = add_s(mul_s(div_s(offset, span), ctx->f[0]), lo);
            return call(rdram, ctx, runtime, 0x1F8088u);
        };
        g.st32(obj + 0x94, interpolate(0, pos, 0x4C));
        g.st32(obj + 0x98, interpolate(8, pos + 4, 0x50));
    }

    // the direction, through the stack as the game copies it (t0 / t1 keep the last copy)
    g.stu64(pair, g.ldu64(obj + 0x70));
    g.st32(pair + 8, g.ld32(obj + 0x78));
    const uint64_t xy = g.ldu64(pair);
    const uint32_t z = g.ld32(pair + 8);
    g.stu64(dir, xy);
    g.st32(dir + 8, z);
    setReg64(ctx, 8, xy);
    setReg(ctx, 9, z);
    call(rdram, ctx, runtime, 0x18A388u, {obj, forward, side, 0});
    g.st32(dir + 4, 0);
    call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
    const float length = sqrt_s(ctx->f[0]);
    ctx->f[1] = length;
    ctx->f[0] = 0.0f;
    float scale = length;
    if (lt_s(0.0f, length))
    {
        ctx->f[0] = 1.0f;
        scale = div_s(1.0f, length);
    }
    const float x = mul_s(g.ldf(dir), scale), y = mul_s(g.ldf(dir + 4), scale), zz = mul_s(g.ldf(dir + 8), scale);
    g.stf(dir, x);
    g.stf(dir + 4, y);
    g.stf(dir + 8, zz);
    ctx->f[2] = g.ldf(forward);
    ctx->f[4] = g.ldf(forward + 4);
    ctx->f[3] = g.ldf(forward + 8);
    ctx->f[0] = mul_s(y, ctx->f[4]);
    ctx->f[1] = mul_s(zz, ctx->f[3]);
    ctx->f[12] = add_s(add_s(mul_s(x, ctx->f[2]), ctx->f[0]), ctx->f[1]);
    call(rdram, ctx, runtime, 0x26CC80u);
    float angle = ctx->f[0];
    ctx->f[3] = g.ldf(side);
    ctx->f[4] = g.ldf(side + 4);
    const float px = mul_s(g.ldf(dir), ctx->f[3]);
    ctx->f[2] = mul_s(g.ldf(dir + 4), ctx->f[4]);
    ctx->f[3] = g.ldf(side + 8);
    ctx->f[4] = 0.0f;
    ctx->f[0] = mul_s(g.ldf(dir + 8), ctx->f[3]);
    ctx->f[1] = add_s(add_s(px, ctx->f[2]), ctx->f[0]);
    if (lt_s(ctx->f[1], 0.0f))
    {
        ctx->f[0] = fbits(0x40C90FDBu); // 2pi
        angle = sub_s(ctx->f[0], angle);
    }
    ctx->f[5] = angle;
    g.stf(obj + 0x9C, angle);
    g.st32(obj + 0x90, 0);
    retVoid(ctx);
}
} // namespace fn_0018adb0

// ===== 0x18B008 DeleteList_18B008 (was 0018b008_DeleteList_18B008.cpp) =====
// 0x18B008 DeleteList_18B008(list, flags): the destructor of a linked list {+0 count, +4 head, +8 tail,
// +0xC vtable}: sets the vtable to 0x698EA8, then takes each node off the front (node +4 next, +8 previous), frees it
// (func_2022E0 (0x2022E0)) and counts it off; when flags bit 0 is set the list itself is freed too
#include "ps2x_decomp.h"
namespace fn_0018b008 {
PS2X_DECOMP(0x18B008, DeleteList_18B008, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(list + 0xC, 0x698EA8u);
    while (const uint32_t node = g.ld32(list + 4))
    {
        // unlink it
    const uint32_t next = g.ld32(node + 0x4), prev = g.ld32(node + 0x8);
        if (prev == 0)
        g.st32(list + 4, next);
        else
            g.st32(prev + 0x4, next);
        if (next == 0)
        g.st32(list + 8, prev);
        else
            g.st32(next + 0x8, prev);
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1);
    }
    setReg(ctx, 2, static_cast<uint32_t>(flags & 1));
        if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {list});
    retVoid(ctx);
}
} // namespace fn_0018b008

// ===== 0x18B0C8 DestroyList_18B0C8 (was 0018b0c8_DestroyList_18B0C8.cpp) =====
// 0x18B0C8 DestroyList_18B0C8(list, flags): destructor of a linked list (+0 count, +4 head, +8 tail, vtable +0xC =
// 0x698E90): unlinks and deletes every node from the head (node +4 next, +8 prev), counting down, then deletes
// the list itself when flags bit 0 is set.
#include "ps2x_decomp.h"
namespace fn_0018b0c8 {
PS2X_DECOMP(0x18B0C8, DestroyList_18B0C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint64_t listReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t list = arg(ctx, 0);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    setReg64(ctx, 16, listReg);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 2, 0x698E90u);
    g.st32(list + 0xCu, 0x698E90u);
    setReg(ctx, 3, g.ld32(list + 4u));
    setReg64(ctx, 17, flagsReg);
    if (g.ld32(list + 4u) != 0)
    {
        uint32_t node = g.ld32(list + 4u);
        setReg(ctx, 4, node);
        for (;;)
        {
            if (node != 0)
            {
                const uint32_t prev = g.ld32(node + 8u);
                setReg(ctx, 3, prev);
                setReg(ctx, 2, g.ld32(node + 4u));
                g.st32(prev == 0 ? list + 4u : prev + 4u, g.ld32(node + 4u));
                const uint32_t next = g.ld32(node + 4u);
                setReg(ctx, 3, next);
                setReg(ctx, 2, g.ld32(node + 8u));
                g.st32(next == 0 ? list + 8u : next + 8u, g.ld32(node + 8u));
                call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(node)
                setReg(ctx, 2, g.ld32(list) - 1u);
                g.st32(list, g.ld32(list) - 1u);
            }
            setReg(ctx, 2, g.ld32(list + 4u));
            if (g.ld32(list + 4u) == 0)
                break;
            node = g.ld32(list + 4u);
            setReg(ctx, 4, node);
        }
    }
    setReg64(ctx, 2, flagsReg & 1u);
    if ((flagsReg & 1u) != 0)
    {
        setReg64(ctx, 4, listReg);
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(list)
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0018b0c8

// ===== 0x18B178 DeleteList_18B178 (was 0018b178_DeleteList_18B178.cpp) =====
// 0x18B178 DeleteList_18B178(list, flags): the destructor of a linked list {+0 count, +4 head, +8 tail,
// +0xC vtable}: sets the vtable to 0x698E78, then takes each node off the front (node +4 next, +8 previous), frees it
// (func_2022E0 (0x2022E0)) and counts it off; when flags bit 0 is set the list itself is freed too
#include "ps2x_decomp.h"
namespace fn_0018b178 {
PS2X_DECOMP(0x18B178, DeleteList_18B178, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(list + 0xC, 0x698E78u);
    while (const uint32_t node = g.ld32(list + 4))
    {
        // unlink it
    const uint32_t next = g.ld32(node + 0x4), prev = g.ld32(node + 0x8);
        if (prev == 0)
        g.st32(list + 4, next);
        else
            g.st32(prev + 0x4, next);
        if (next == 0)
        g.st32(list + 8, prev);
        else
            g.st32(next + 0x8, prev);
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1);
    }
    setReg(ctx, 2, static_cast<uint32_t>(flags & 1));
        if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {list});
    retVoid(ctx);
}
} // namespace fn_0018b178

// ===== 0x18B228 CreateSingleton_18B228 (was 0018b228_CreateSingleton_18B228.cpp) =====
// 0x18B228 CreateSingleton_18B228(): allocates 0xA0 bytes (func_2023C0 (0x2023C0)(0xA0, 2)),
// constructs it (func_189E18 (0x189E18)) and keeps it in the word at 0x338ACC; returns it
#include "ps2x_decomp.h"
namespace fn_0018b228 {
PS2X_DECOMP(0x18B228, CreateSingleton_18B228, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xA0, 2});
    const uint32_t made = call(rdram, ctx, runtime, 0x189E18u, {memory});
    g.st32(0x338ACCu, made);
    retVoid(ctx);
}
} // namespace fn_0018b228

// ===== 0x18B268 HandleTreeMessage_18B268 (was 0018b268_HandleTreeMessage_18B268.cpp) =====
// 0x18B268 HandleTreeMessage_18B268(self, msg): message handler: message [0x6F86D0] resets it (Clear_18A8A8, the
// 0x20 bytes at +8 zeroed, the matrix at +0x50 set to the identity with the position zero, +0x5C |= 0x20003);
// message [0x6F86C8] saves it (SaveTree_18A4E8).
#include "ps2x_decomp.h"
namespace fn_0018b268 {
PS2X_DECOMP(0x18B268, HandleTreeMessage_18B268, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint64_t selfReg = reg64(ctx, 4);
    const uint32_t self = arg(ctx, 0), msg = arg(ctx, 1);
    setReg(ctx, 2, 0x700000u);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 3, g.ld32(0x6F86D0u));
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 5, id);
    setReg64(ctx, 16, selfReg);
    if (id == g.ld32(0x6F86D0u))
    {
        call(rdram, ctx, runtime, 0x18A8A8u, {}); // Clear_18A8A8(self, id)
        setReg(ctx, 4, self + 8u);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 0x20u);
        call(rdram, ctx, runtime, 0x3124F4u, {}); // memset(self+8, 0, 0x20)
        const uint32_t m = self + 0x50u;
        setReg(ctx, 3, m);
        setReg(ctx, 1, 0x3F800000u);
        ctx->f[1] = 1.0f;
        setReg(ctx, 4, 0x20003u);
        ctx->f[0] = 0.0f;
        g.stf(m + 0x28u, 1.0f);
        g.stf(m + 0x14u, 1.0f);
        g.stf(self + 0x50u, 1.0f);
        g.stf(m + 0x10u, 0.0f);
        g.stf(m + 0x8u, 0.0f);
        g.stf(self + 0x54u, 0.0f);
        g.stf(m + 0x24u, 0.0f);
        g.stf(m + 0x20u, 0.0f);
        g.stf(self + 0x68u, 0.0f);
        g.stf(m + 0x34u, 0.0f);
        g.stf(m + 0x38u, 0.0f);
        g.stf(self + 0x80u, 0.0f);
        setReg(ctx, 2, g.ld32(self + 0x5Cu) | 0x20003u);
        g.st32(self + 0x5Cu, g.ld32(self + 0x5Cu) | 0x20003u);
    }
    else
    {
        setReg(ctx, 2, 0x700000u);
        setReg(ctx, 3, g.ld32(0x6F86C8u));
        if (id == g.ld32(0x6F86C8u))
        {
            setReg64(ctx, 4, selfReg);
            call(rdram, ctx, runtime, 0x18A4E8u, {}); // SaveTree_18A4E8(self)
        }
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0018b268

// ===== 0x18B320 ResetMatrix_18B320 (was 0018b320_ResetMatrix_18B320.cpp) =====
// 0x18B320 ResetMatrix_18B320(obj): func_18A8A8 (0x18A8A8)(obj); clears 0x20 bytes at +8 (memset (0x3124F4)); sets
// the RwMatrix at +0x50 to the identity (right +0x50, up +0x60, at +0x70, pos +0x80) and its flags +0x5C |= 0x20003
#include "ps2x_decomp.h"
namespace fn_0018b320 {
PS2X_DECOMP(0x18B320, ResetMatrix_18B320, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x18A8A8u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 8, 0, 0x20});
    const uint32_t matrix = obj + 0x50;
    const uint32_t one = 0x3F800000u; // 1.0f
    g.st32(matrix + 0x28, one);       // at.z
    g.st32(matrix + 0x14, one);       // up.y
    g.st32(matrix + 0x00, one);       // right.x
    for (const uint32_t field : {0x10u, 0x08u, 0x04u, 0x24u, 0x20u, 0x18u, 0x34u, 0x38u, 0x30u})
        g.st32(matrix + field, 0);
    const uint32_t flags = g.ld32(obj + 0x5C) | 0x20003u;
    g.st32(obj + 0x5C, flags);
    ctx->f[0] = 0.0f;
    ctx->f[1] = 1.0f;
    setReg(ctx, 3, matrix);
    setReg(ctx, 4, 0x20003u);
    ret(ctx, flags);
}
} // namespace fn_0018b320

// ===== 0x18B3A8 AddKey_18B3A8 (was 0018b3a8_AddKey_18B3A8.cpp) =====
// 0x18B3A8 AddKey_18B3A8(obj, key): when the key is not yet in the list at obj+0x38 {count, head +4, tail +8; node
// {key, next +4, prev +8}}: SyncName_18B700 (0x18B700)(obj), a new 12-byte node (func_202160 (0x202160)(0xC)) for it
// goes at the tail, the count goes up and func_18AA80 (0x18AA80)(obj, key->+0x44, 1) runs. Returns the node found,
// or what func_18AA80 returns. The key is also left in a word on the stack.
#include "ps2x_decomp.h"
namespace fn_0018b3a8 {
PS2X_DECOMP(0x18B3A8, AddKey_18B3A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), key = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x50);
    const uint32_t word = frame.at(0);
    g.st32(word, static_cast<uint32_t>(key));
    for (uint32_t node = g.ld32(obj + 0x3C); node != 0; node = g.ld32(node + 4))
        if (sext(g.ld32(node)) == key)
            return ret(ctx, node);
    call(rdram, ctx, runtime, 0x18B700u);
    const uint32_t list = obj + 0x38, value = g.ld32(word);
    call(rdram, ctx, runtime, 0x202160u, {0xC});
    const uint32_t node = reg(ctx, 2);
    g.st32(node, value);
    g.st32(node + 4, 0);
    g.st32(node + 8, g.ld32(list + 8));
    if (const uint32_t tail = g.ld32(list + 8); tail != 0)
        g.st32(tail + 4, node);
    if (g.ld32(list + 4) == 0)
        g.st32(list + 4, node);
    g.st32(list + 8, node);
    g.st32(obj + 0x38, g.ld32(obj + 0x38) + 1);
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, g.ld32(g.ld32(word) + 0x44));
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x18AA80u);
    retVoid(ctx);
}
} // namespace fn_0018b3a8

// ===== 0x18B480 MapToRange_18B480 (was 0018b480_MapToRange_18B480.cpp) =====
// 0x18B480 MapToRange_18B480(obj, pos, outX, outY, key t0): picks the two parts around the key (PickTwo_18A2A8
// (0x18A2A8)(obj, &pair, key); returns 0 without them), then maps pos linearly between the two parts' positions
// (GetPart40 0x13C330: x from +0, y from +8) onto their values +0x4C / +0x50 and stores the results as unsigned ints
// (SoftFloatToUInt 0x1F8088) in *outX / *outY.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0018b480 {
PS2X_DECOMP(0x18B480, MapToRange_18B480, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pos = arg(ctx, 1), outX = arg(ctx, 2), outY = arg(ctx, 3);
    const uint64_t key = reg64(ctx, 8);
    const float savedF20 = ctx->f[20], savedF21 = ctx->f[21];
    const Frame frame(ctx, 0x60);
    const uint32_t pair = frame.at(0);
    setReg(ctx, 5, pair);
    setReg64(ctx, 6, key);
    if (call(rdram, ctx, runtime, 0x18A2A8u) == 0)
        return ret(ctx, 0u);
    // one axis: from = part(a), to = part(b): (pos - from) / (to - from) * (b.value - a.value) + a.value
    const auto axis = [&](uint32_t partOff, uint32_t posOff, uint32_t valueOff) {
        const float from = g.ldf(call(rdram, ctx, runtime, 0x13C330u, {g.ld32(pair)}) + partOff);
        ctx->f[21] = from;
        const float to = g.ldf(call(rdram, ctx, runtime, 0x13C330u, {g.ld32(pair + 4)}) + partOff);
        ctx->f[20] = to;
        const float fromAgain = g.ldf(call(rdram, ctx, runtime, 0x13C330u, {g.ld32(pair)}) + partOff);
        const float span = sub_s(to, fromAgain);
        ctx->f[20] = span;
        const uint32_t a = g.ld32(pair), b = g.ld32(pair + 4);
        setReg(ctx, 3, b);
        setReg(ctx, 2, a);
        const float low = g.ldf(a + valueOff);
        const float range = sub_s(g.ldf(b + valueOff), low);
        ctx->f[0] = range;
        ctx->f[1] = low;
        ctx->f[12] = add_s(mul_s(div_s(sub_s(g.ldf(pos + posOff), ctx->f[21]), span), range), low);
        return call(rdram, ctx, runtime, 0x1F8088u);
    };
    g.st32(outX, axis(0, 0, 0x4C));
    g.st32(outY, axis(8, 4, 0x50));
    ctx->f[20] = savedF20;
    ctx->f[21] = savedF21;
    retVoid(ctx);
}
} // namespace fn_0018b480

// ===== 0x18B5A0 AngleTo_18B5A0 (was 0018b5a0_AngleTo_18B5A0.cpp) =====
// 0x18B5A0 AngleTo_18B5A0(obj, dir, arg): gets two direction vectors from GetAxes_18A388 (0x18A388)(obj, &forward,
// &side, arg), flattens dir (y = 0) and normalises it (length from Dot3 0x1190B0 and sqrt; left as it is when the
// length is not above 0). Returns in f0 the angle acos(dir . forward) (Acosf 0x26CC80), turned into 2pi - angle when
// dir . side is below 0, so the result runs 0..2pi.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ. The c.lt.s compares follow IEEE rules (NaN, Inf, denormals)
// where the EE has none (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0018b5a0 {
PS2X_DECOMP(0x18B5A0, AngleTo_18B5A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), dir = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t forward = frame.at(0), side = frame.at(0x10);
    setReg64(ctx, 7, reg64(ctx, 6)); // the third argument goes on as the fourth
    setReg(ctx, 5, forward);
    setReg(ctx, 6, side);
    call(rdram, ctx, runtime, 0x18A388u);
    g.st32(dir + 4, 0);
    call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
    const float length = sqrt_s(ctx->f[0]);
    ctx->f[1] = length;
    ctx->f[0] = 0.0f;
    float scale = length;
    if (lt_s(0.0f, length))
    {
        ctx->f[0] = 1.0f;
        scale = div_s(1.0f, length);
    }
    const float x = mul_s(g.ldf(dir), scale), y = mul_s(g.ldf(dir + 4), scale), z = mul_s(g.ldf(dir + 8), scale);
    g.stf(dir, x);
    g.stf(dir + 4, y);
    g.stf(dir + 8, z);
    ctx->f[2] = g.ldf(forward);
    ctx->f[4] = g.ldf(forward + 4);
    ctx->f[3] = g.ldf(forward + 8);
    ctx->f[12] = add_s(add_s(mul_s(x, ctx->f[2]), mul_s(y, ctx->f[4])), mul_s(z, ctx->f[3]));
    ctx->f[0] = mul_s(y, ctx->f[4]);
    ctx->f[1] = mul_s(z, ctx->f[3]);
    call(rdram, ctx, runtime, 0x26CC80u);
    float angle = ctx->f[0];
    const float sx = g.ldf(side), sy = g.ldf(side + 4);
    ctx->f[2] = mul_s(g.ldf(dir + 4), sy);
    const float px = mul_s(g.ldf(dir), sx);
    ctx->f[3] = g.ldf(side + 8);
    ctx->f[4] = 0.0f;
    const float pz = mul_s(g.ldf(dir + 8), ctx->f[3]);
    ctx->f[1] = add_s(add_s(px, ctx->f[2]), pz);
    if (lt_s(ctx->f[1], 0.0f))
        angle = sub_s(fbits(0x40C90FDBu), angle); // 2pi
    ctx->f[5] = angle;
    ctx->f[0] = angle;
    retVoid(ctx);
}
} // namespace fn_0018b5a0

// ===== 0x18B6C8 FindNameOrDefault_18B6C8 (was 0018b6c8_FindNameOrDefault_18B6C8.cpp) =====
// 0x18B6C8 FindNameOrDefault_18B6C8(key): func_18A2A8 (0x18A2A8)(key, &found, 0); when that returns non-zero,
// returns found->+0x44, else the default at 0x698E18
#include "ps2x_decomp.h"
namespace fn_0018b6c8 {
PS2X_DECOMP(0x18B6C8, FindNameOrDefault_18B6C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t found = frame.at(0);
    setReg64(ctx, 6, 0);
    setReg(ctx, 5, found);
    const uint32_t hit = call(rdram, ctx, runtime, 0x18A2A8u);
    const uint32_t item = g.ld32(found);
    setReg(ctx, 3, item);
    if (hit != 0)
        setReg(ctx, 2, g.ld32(item + 0x44));
    else
        setReg(ctx, 2, 0x698E18u);
    retVoid(ctx);
}
} // namespace fn_0018b6c8

// ===== 0x18B700 SyncName_18B700 (was 0018b700_SyncName_18B700.cpp) =====
// 0x18B700 SyncName_18B700(obj): name = the player's (word 0x33870C)->+0xC->+0x54, or the default 0x698E28 when
// there is none; when it differs from obj's name at +8 (StrEqualNoCase (0x1971A0)(name, obj + 8) is 0):
// func_18A4E8 (0x18A4E8)(obj) when obj had a name, func_18A8A8 (0x18A8A8)(obj), copies the name in (func_206E68
// (0x206E68)(obj + 8, name, 0x20)), func_18A6C8 (0x18A6C8)(obj, obj + 8) and returns 1; 0 when they are equal
#include "ps2x_decomp.h"
namespace fn_0018b700 {
PS2X_DECOMP(0x18B700, SyncName_18B700, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole), ownName = obj + 8;
    uint32_t name = g.ld32(g.ld32(g.ld32(0x33870Cu) + 0xC) + 0x54);
    if (name == 0)
        name = 0x698E28u;
    call(rdram, ctx, runtime, 0x1971A0u, {name, ownName});
    if (reg64(ctx, 2) != 0)
        return ret(ctx, 0);
    if (static_cast<int8_t>(g.ld8(ownName)) != 0)
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x18A4E8u);
    }
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x18A8A8u);
    call(rdram, ctx, runtime, 0x206E68u, {ownName, name, 0x20});
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, ownName);
    call(rdram, ctx, runtime, 0x18A6C8u);
    ret(ctx, 1);
}
} // namespace fn_0018b700

// ===== 0x18B7A0 FindByName2C (was 0018b7a0_FindByName2C.cpp) =====
// 0x18B7A0 FindByName2C(obj, name): 0 for no name (all 64 bits); h = IdHash (0x197100)(name, -1); the first
// item of the list obj->+0x2C (next at +4, item at +0) with item->+0x20 == h (all 64 bits) and StrEqualNoCase
// (0x1971A0)(name, item) non-zero (all 64 bits); else 0
#include "ps2x_decomp.h"
namespace fn_0018b7a0 {
PS2X_DECOMP(0x18B7A0, FindByName2C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu});
    const uint64_t h = reg64(ctx, 2);
    for (uint32_t e = g.ld32(obj + 0x2C); e != 0; e = g.ld32(e + 4))
    {
        const uint32_t it = g.ld32(e);
        if (sext(g.ld32(it + 0x20)) != h)
            continue;
        call(rdram, ctx, runtime, 0x1971A0u, {name, it});
        if (reg64(ctx, 2) != 0)
        {
            ret(ctx, it);
            return;
        }
    }
    ret(ctx, 0);
}
} // namespace fn_0018b7a0

// ===== 0x18B850 FindByName2CPlus24 (was 0018b850_FindByName2CPlus24.cpp) =====
// 0x18B850 FindByName2CPlus24(obj, name): FindByName2C (0x18B7A0)'s search (IdHash (0x197100) of name
// against item->+0x20, then StrEqualNoCase (0x1971A0)) done inline; returns the item found + 0x24, else 0 (also for
// no name)
#include "ps2x_decomp.h"
namespace fn_0018b850 {
PS2X_DECOMP(0x18B850, FindByName2CPlus24, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu});
    const uint64_t h = reg64(ctx, 2);
    for (uint32_t e = g.ld32(obj + 0x2C); e != 0; e = g.ld32(e + 4))
    {
        const uint32_t it = g.ld32(e);
        if (sext(g.ld32(it + 0x20)) != h)
            continue;
        call(rdram, ctx, runtime, 0x1971A0u, {name, it});
        if (reg64(ctx, 2) != 0)
        {
            ret(ctx, it != 0 ? it + 0x24 : 0u);
            return;
        }
    }
    ret(ctx, 0);
}
} // namespace fn_0018b850

// ===== 0x18B8E8 SetMatrix50 (was 0018b8e8_SetMatrix50.cpp) =====
// 0x18B8E8 SetMatrix50(obj, p): copies the 64 bytes at p (any alignment) to obj+0x50 and sets obj+0x90 = 1; returns
// 1.
#include "ps2x_decomp.h"
namespace fn_0018b8e8 {
PS2X_DECOMP(0x18B8E8, SetMatrix50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t t1 = g.ldu64(p);
    const uint64_t t2 = g.ldu64(p + 8);
    const uint64_t t3 = g.ldu64(p + 0x10);
    const uint64_t t4 = g.ldu64(p + 0x18);
    g.stu64(obj + 0x50, t1);
    g.stu64(obj + 0x58, t2);
    g.stu64(obj + 0x60, t3);
    g.stu64(obj + 0x68, t4);
    const uint64_t t5 = g.ldu64(p + 0x20);
    const uint64_t t6 = g.ldu64(p + 0x28);
    const uint64_t t7 = g.ldu64(p + 0x30);
    const uint64_t t8 = g.ldu64(p + 0x38);
    g.stu64(obj + 0x70, t5);
    g.stu64(obj + 0x78, t6);
    g.stu64(obj + 0x80, t7);
    g.stu64(obj + 0x88, t8);
    g.st32(obj + 0x90, 1);
    ret(ctx, 1);
}
} // namespace fn_0018b8e8

// ===== 0x18B978 ReadRecords_18B978 (was 0018b978_ReadRecords_18B978.cpp) =====
// 0x18B978 ReadRecords_18B978(obj, src): func_1915F0 (0x1915F0)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6CBD50)) and walks its records {size, type, data...} until a
// size of 0: the first data word of type 0, 1 and 2 goes to obj+0x120, +0x124 and +0x128. Each step moves the cursor
// by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). At the end +0xC4 = 0. v0 = the last cursor (0
// without records).
#include "ps2x_decomp.h"
namespace fn_0018b978 {
PS2X_DECOMP(0x18B978, ReadRecords_18B978, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x50);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x1915F0u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6CBD50u));
    call(rdram, ctx, runtime, 0x1FC700u);
    uint32_t cursor = 0;
    if (g.ld32(g.ld32(reader)) != 0)
    {
        do
        {
            const uint32_t record = g.ld32(reader);
            const uint32_t type = g.ld32(record + 4);
            if (type <= 2)
                g.st32(obj + 0x120 + type * 4, g.ld32(record + 8));
            const uint32_t at = g.ld32(reader);
            g.st32(reader, at + g.ld32(at));
            call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
            cursor = g.ld32(reader);
        } while (g.ld32(cursor) != 0);
    }
    g.st32(obj + 0xC4, 0);
    ret(ctx, cursor);
}
} // namespace fn_0018b978

// ===== 0x18BA50 PickItemName_18BA50 (was 0018ba50_PickItemName_18BA50.cpp) =====
// 0x18BA50 PickItemName_18BA50(self): when the list [0x338B2C] doesn't have self's name (+0xC0) yet
// (HasName_190DF0), it gives self a display name (+0xC4). First it asks the text table 0x698F50 (FindOrCreate_6B4144,
// FindOrAddByName(.., 0), Call1F5340Kind7(.., self+0xC0, self+0xC4)); when that finds nothing it picks one of the
// size names [0x338AD4] / [0x338AD8] / [0x338ADC] / [0x338AE0] by comparing the list's total size
// (SumScaled_190F28, plus SoftFloatToUInt(extra+0xBDC) when Addr6F8948's extra block +0x14 is set) with the limits
// +0x120 / +0x124 / +0x128. Then it registers the name in the text table (FindOrAddByName(.., 1),
// Call1F5080Mode7): a real name (not 0 and not the default [0x338AE0]) also gets its item (+0xC8 =
// FindOrAddNamed_18D538(list, name)) set up (SetupItem_191B50); otherwise the default name is registered for +0xC0.
#include "ps2x_decomp.h"
namespace fn_0018ba50 {
PS2X_DECOMP(0x18BA50, PickItemName_18BA50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x50}, {20, 0x20}, {16, 0x60}, {18, 0x40}, {19, 0x30}, {21, 0x10}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4);
    const uint32_t self = arg(ctx, 0);
    const auto finish = [&]() {
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        retVoid(ctx);
    };
    const uint32_t textTable = 0x698F50u;
    setReg(ctx, 2, 0x340000u);
    setReg64(ctx, 17, selfReg);
    const uint32_t list = g.ld32(0x338B2Cu);
    setReg(ctx, 20, list);
    setReg(ctx, 5, g.ld32(self + 0xC0u));
    setReg(ctx, 4, list);
    call(rdram, ctx, runtime, 0x190DF0u, {}); // HasName_190DF0(list, self+0xC0)
    if (reg64(ctx, 2) != 0)
        return finish();

    // Ask the text table for a name.
    const uint32_t name0 = g.ld32(self + 0xC0u);
    setReg(ctx, 16, 0x6A0000u);
    setReg(ctx, 19, name0);
    setReg(ctx, 21, 0x6A0000u);
    call(rdram, ctx, runtime, 0x1F48D0u, {}); // FindOrCreate_6B4144()
    setReg(ctx, 16, textTable);
    setReg(ctx, 18, self + 0xC4u);
    bool found = false;
    if (reg64(ctx, 2) != 0)
    {
        setReg64(ctx, 4, reg64(ctx, 2));
        setReg(ctx, 5, textTable);
        setReg(ctx, 6, 0u);
        call(rdram, ctx, runtime, 0x1F4F58u, {}); // FindOrAddByName(table, 0x698F50, 0)
        const uint64_t entry = reg64(ctx, 2);
        setReg64(ctx, 4, entry);
        if (entry != 0)
        {
            setReg(ctx, 5, name0);
            setReg(ctx, 6, self + 0xC4u);
            call(rdram, ctx, runtime, 0x1F4DD0u, {}); // Call1F5340Kind7(entry, self+0xC0, self+0xC4)
            found = reg64(ctx, 2) != 0;
        }
    }
    setReg(ctx, 2, found ? 1u : 0u);
    setReg(ctx, 18, 0x340000u);

    if (!found)
    {
        // Pick a size name from the list's total size.
        setReg(ctx, 4, list);
        call(rdram, ctx, runtime, 0x190F28u, {}); // SumScaled_190F28(list)
        uint64_t total = reg64(ctx, 2);
        setReg64(ctx, 16, total);
        call(rdram, ctx, runtime, 0x1D8030u, {}); // Addr6F8948_1D8030()
        const uint32_t frameInfo = static_cast<uint32_t>(reg64(ctx, 2));
        const uint32_t extra = g.ld32(frameInfo + 0x14u);
        setReg(ctx, 2, extra);
        if (extra != 0)
        {
            ctx->f[12] = g.ldf(extra + 0xBDCu);
            call(rdram, ctx, runtime, 0x1F8088u, {}); // SoftFloatToUInt([+0xBDC])
            total = static_cast<uint64_t>(sext(static_cast<uint32_t>(total) + static_cast<uint32_t>(reg64(ctx, 2))));
            setReg64(ctx, 16, total);
        }
        uint32_t pick;
        const uint64_t limit0 = sext(g.ld32(self + 0x120u));
        if (!(limit0 < total))
        {
            pick = 0x338AD4u;
            setReg(ctx, 3, 0x340000u);
        }
        else
        {
            const uint64_t limit1 = sext(g.ld32(self + 0x124u));
            if (!(limit1 < total))
            {
                pick = 0x338AD8u;
                setReg(ctx, 3, 0x340000u);
            }
            else
            {
                const uint64_t limit2 = sext(g.ld32(self + 0x128u));
                if (limit2 < total)
                    pick = 0x338AE0u;
                else
                {
                    pick = 0x338ADCu;
                    setReg(ctx, 3, 0x340000u);
                }
            }
        }
        const uint32_t name = g.ld32(pick);
        setReg(ctx, 2, name);
        g.st32(self + 0xC4u, name);
    }

    // Register the name.
    const uint32_t name = g.ld32(self + 0xC4u);
    setReg(ctx, 4, name);
    bool real = false;
    if (name != 0)
    {
        setReg(ctx, 5, g.ld32(0x338AE0u));
        call(rdram, ctx, runtime, 0x197160u, {}); // StrEqual(name, [0x338AE0])
        real = reg64(ctx, 2) == 0;
    }
    if (real)
    {
        setReg(ctx, 5, g.ld32(self + 0xC4u));
        setReg(ctx, 4, list);
        setReg(ctx, 16, textTable);
        call(rdram, ctx, runtime, 0x18D538u, {}); // FindOrAddNamed_18D538(list, name)
        g.st32(self + 0xC8u, static_cast<uint32_t>(reg64(ctx, 2)));
        setReg64(ctx, 4, selfReg);
        call(rdram, ctx, runtime, 0x191B50u, {}); // SetupItem_191B50(self)
        const uint32_t key = g.ld32(self + 0xC0u);
        setReg(ctx, 18, key);
        call(rdram, ctx, runtime, 0x1F48D0u, {}); // FindOrCreate_6B4144()
        setReg64(ctx, 4, reg64(ctx, 2));
        if (reg64(ctx, 2) == 0)
            return finish();
        setReg(ctx, 5, textTable);
        setReg(ctx, 6, 1u);
        call(rdram, ctx, runtime, 0x1F4F58u, {}); // FindOrAddByName(table, 0x698F50, 1)
        setReg64(ctx, 4, reg64(ctx, 2));
        if (reg64(ctx, 2) == 0)
            return finish();
        setReg(ctx, 6, g.ld32(self + 0xC4u));
        setReg(ctx, 5, key);
        call(rdram, ctx, runtime, 0x1F4C58u, {}); // Call1F5080Mode7_1F4C58(entry, self+0xC0, self+0xC4)
        return finish();
    }
    const uint32_t key = g.ld32(self + 0xC0u);
    setReg(ctx, 17, key);
    setReg(ctx, 16, textTable);
    call(rdram, ctx, runtime, 0x1F48D0u, {}); // FindOrCreate_6B4144()
    setReg64(ctx, 4, reg64(ctx, 2));
    if (reg64(ctx, 2) == 0)
        return finish();
    setReg(ctx, 5, textTable);
    setReg(ctx, 6, 1u);
    call(rdram, ctx, runtime, 0x1F4F58u, {}); // FindOrAddByName(table, 0x698F50, 1)
    setReg(ctx, 6, g.ld32(0x338AE0u));
    if (reg64(ctx, 2) == 0)
        return finish();
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, key);
    call(rdram, ctx, runtime, 0x1F4C58u, {}); // Call1F5080Mode7_1F4C58(entry, self+0xC0, [0x338AE0])
    finish();
}
} // namespace fn_0018ba50

// ===== 0x18BC20 FileStatics_18BC20 (was 0018bc20_FileStatics_18BC20.cpp) =====
// 0x18BC20 FileStatics_18BC20(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6CBD50 = func_1FC9A8 (0x1FC9A8)(0x699028) and the
// pool
// at 0x6CBD58 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x699028, New18BCE0_18BC98 (0x18BC98), 0x130));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0018bc20 {
PS2X_DECOMP(0x18BC20, FileStatics_18BC20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6CBD50u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x699028u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6CBD58u, 0x699028u, 0x18BC98u, 0x130});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6CBD58u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0018bc20

// ===== 0x18BC98 New18BCE0_18BC98 (was 0018bc98_New18BCE0_18BC98.cpp) =====
// 0x18BC98 New18BCE0_18BC98(owner): allocates 0x130 bytes (func_2023C0 (0x2023C0)(0x130, 2)),
// constructs it with func_18BCE0 (0x18BCE0)(it, owner) and returns a pointer to its base part (+0x44), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0018bc98 {
PS2X_DECOMP(0x18BC98, New18BCE0_18BC98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x130, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x18BCE0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x44u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0018bc98

// ===== 0x18BCE0 Construct_18BCE0 (was 0018bce0_Construct_18BCE0.cpp) =====
// 0x18BCE0 Construct_18BCE0(obj): a constructor: the base constructor func_191F50 (0x191F50)(obj), vtables +0x74
// = 0x698F78, +0x7C = 0x698F58, +0x30 = 0x698FC0, and +0x120 = 50, +0x124 = 150, +0x128 = 250; returns obj
#include "ps2x_decomp.h"
namespace fn_0018bce0 {
PS2X_DECOMP(0x18BCE0, Construct_18BCE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x191F50u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x74, 0x698F78u);
    g.st32(o + 0x7C, 0x698F58u);
    g.st32(o + 0x30, 0x698FC0u);
    g.st32(o + 0x120, 50);
    g.st32(o + 0x124, 150);
    g.st32(o + 0x128, 250);
    setReg(ctx, 4, 0x698FC0u);
    setReg(ctx, 5, 50);
    setReg(ctx, 6, 150);
    setReg(ctx, 7, 250);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0018bce0

// ===== 0x18BD48 SetVtablesAndCall_18BD48 (was 0018bd48_SetVtablesAndCall_18BD48.cpp) =====
// 0x18BD48 SetVtablesAndCall_18BD48(obj, ...): obj->+0x7C = 0x698F58, obj->+0x74 = 0x698F78, obj->+0x30 =
// 0x698FC0 (its vtables), then func_191418 (0x191418)(obj, a1, 0x698F78, 0x698FC0) (a destructor handing over to its
// base class); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0018bd48 {
PS2X_DECOMP(0x18BD48, SetVtablesAndCall_18BD48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 2, obj);
    setReg(ctx, 3, 0x698F58u);
    setReg(ctx, 6, 0x698F78u);
    setReg(ctx, 7, 0x698FC0u);
    g.st32(static_cast<uint32_t>(obj) + 0x7C, 0x698F58u);
    g.st32(static_cast<uint32_t>(obj) + 0x74, 0x698F78u);
    g.st32(static_cast<uint32_t>(obj) + 0x30, 0x698FC0u);
    call(rdram, ctx, runtime, 0x191418u);
    retVoid(ctx);
}
} // namespace fn_0018bd48

// ===== 0x18BD88 ReleaseSceneEntry_18BD88 (was 0018bd88_ReleaseSceneEntry_18BD88.cpp) =====
// 0x18BD88 ReleaseSceneEntry_18BD88(obj): RemoveFromSceneList_1920F0 (0x1920F0)(obj); with the current object from
// func_1F48D0 (0x1F48D0)(), func_1F4F58 (0x1F4F58)(it, 0x698F50, 0) and Call1F4EE0ByName (0x1F4E98)(that, obj->+0xC0,
// 1) find an entry; its virtual method (vtable +0x24, int16 delta at +8, method at +0xC)(entry + delta, 3, entry) runs
#include "ps2x_decomp.h"
namespace fn_0018bd88 {
PS2X_DECOMP(0x18BD88, ReleaseSceneEntry_18BD88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1920F0u);
    const uint32_t name = g.ld32(obj + 0xC0);
    call(rdram, ctx, runtime, 0x1F48D0u); // a0 left as the call before left it
    const uint64_t current = reg64(ctx, 2);
    setReg(ctx, 5, 0x698F50u);
    if (current == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg64(ctx, 4, current);
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x1F4F58u);
    const uint64_t found = reg64(ctx, 2);
    setReg(ctx, 6, 1);
    if (found == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg64(ctx, 4, found);
    setReg(ctx, 5, name);
    const uint32_t entry = call(rdram, ctx, runtime, 0x1F4E98u);
    setReg(ctx, 6, entry);
    setReg(ctx, 5, 3);
    if (entry == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t vtable = g.ld32(entry + 0x24);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 8));
    const uint32_t method = g.ld32(vtable + 0xC);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {entry + delta, 3, entry});
    retVoid(ctx);
}
} // namespace fn_0018bd88

// ===== 0x18BE10 StaticConstructors_18BE10 (was 0018be10_StaticConstructors_18BE10.cpp) =====
// 0x18BE10 StaticConstructors_18BE10(): runs the static constructors of one source file: func_18BC20 (0x18BC20)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0018be10 {
PS2X_DECOMP(0x18BE10, StaticConstructors_18BE10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x18BC20u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0018be10

// ===== 0x18BE30 StaticDestructors_18BE30 (was 0018be30_StaticDestructors_18BE30.cpp) =====
// 0x18BE30 StaticDestructors_18BE30(): runs the static destructors of one source file: func_18BC20 (0x18BC20)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0018be30 {
PS2X_DECOMP(0x18BE30, StaticDestructors_18BE30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x18BC20u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0018be30

// ===== 0x18BE50 ReadRecords_18BE50 (was 0018be50_ReadRecords_18BE50.cpp) =====
// 0x18BE50 ReadRecords_18BE50(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6CBD60)) and walks its records {size, type, data...} until a
// size of 0: type 0 goes to AssignRef1FECD8 (0x1FF3D0)(obj + 0x38, obj + 0x44, its data, 0); for type 1 and 2 the
// address of the data is kept at obj+0x4C and +0x50. Each step moves the cursor by the size and calls SkipToNextChunk
// (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_0018be50 {
PS2X_DECOMP(0x18BE50, ReadRecords_18BE50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x50);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6CBD60u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type == 1)
            g.st32(obj + 0x4C, record + 8);
        else if (type == 0)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, record + 8, 0});
        else if (type == 2)
            g.st32(obj + 0x50, record + 8);
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0018be50

// ===== 0x18BF30 FileStatics_18BF30 (was 0018bf30_FileStatics_18BF30.cpp) =====
// 0x18BF30 FileStatics_18BF30(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6CBD60 = func_1FC9A8 (0x1FC9A8)(0x6990E0) and the
// pool
// at 0x6CBD68 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x6990E0, New18BFF0_18BFA8 (0x18BFA8), 0x58));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0018bf30 {
PS2X_DECOMP(0x18BF30, FileStatics_18BF30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6CBD60u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6990E0u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6CBD68u, 0x6990E0u, 0x18BFA8u, 0x58});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6CBD68u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0018bf30

// ===== 0x18BFA8 New18BFF0_18BFA8 (was 0018bfa8_New18BFF0_18BFA8.cpp) =====
// 0x18BFA8 New18BFF0_18BFA8(owner): allocates 0x58 bytes (func_2023C0 (0x2023C0)(0x58, 2)),
// constructs it with func_18BFF0 (0x18BFF0)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0018bfa8 {
PS2X_DECOMP(0x18BFA8, New18BFF0_18BFA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x58, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x18BFF0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0018bfa8

// ===== 0x18BFF0 Construct_18BFF0 (was 0018bff0_Construct_18BFF0.cpp) =====
// 0x18BFF0 Construct_18BFF0(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x6990C0 and +0x34 = 0x699078, the members at +0x44 set up (func_1FEF98 (0x1FEF98)); +0x4C, +0x50,
// +0x54 = 0; then func_1FF260 (0x1FF260)(obj + 0x38, 0x6BF898, 0, 0x8000); returns obj
#include "ps2x_decomp.h"
namespace fn_0018bff0 {
PS2X_DECOMP(0x18BFF0, Construct_18BFF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x6990C0u);
    g.st32(o + 0x34, 0x699078u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x44});
    g.st32(o + 0x4C, 0);
    g.st32(o + 0x50, 0);
    g.st32(o + 0x54, 0);
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6BF898u, 0, 0x8000});
    g.st32(o + 0x4C, 0);
    g.st32(o + 0x50, 0);
    g.st32(o + 0x54, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0018bff0

// ===== 0x18C060 Destruct_18C060 (was 0018c060_Destruct_18C060.cpp) =====
// 0x18C060 Destruct_18C060(obj, flags): vtables +0x3C = 0x6990C0 and +0x34 = 0x699078; leaves the list 0x6BF898
// (func_1FEC30 (0x1FEC30)(obj + 0x38, list)), func_1FEC30(obj + 0x38, obj + 0x44), func_1FEB08 (0x1FEB08)(obj +
// 0x44); when +0x54 is set deselects it (SelectByName_190338 (0x190338)(the word 0x338B2C, obj->+0x50), +0x54 = 0);
// destroys the member +0x44 (DeletingDtor (0x1FEFB0)(obj + 0x44, 2)); then the base func_13C210 (0x13C210)(obj,
// flags)
#include "ps2x_decomp.h"
namespace fn_0018c060 {
PS2X_DECOMP(0x18C060, Destruct_18C060, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x6990C0u);
    g.st32(obj + 0x34, 0x699078u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6BF898u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    if (g.ld32(obj + 0x54) != 0)
    {
        call(rdram, ctx, runtime, 0x190338u, {g.ld32(0x338B2Cu), g.ld32(obj + 0x50)});
        g.st32(obj + 0x54, 0);
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x44, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0018c060

// ===== 0x18C118 HandleMessage_18C118 (was 0018c118_HandleMessage_18C118.cpp) =====
// 0x18C118 HandleMessage_18C118(obj, msg): id obj->+0x44: stops the sound handle at the word 0x6B4488 (func_1FF460
// (0x1FF460)(&{handle, 0}); not the "none" handle 0x701A70 or when handle->+0 is 0) and func_18DBA8 (0x18DBA8)(the
// word 0x338B2C, obj->+0x50, obj->+0x4C, 1, 0); the id at the word 0x6BF898: when obj->+0x50 is set, +0x54 =
// func_18D538 (0x18D538)(the word 0x338B2C, it)
#include "ps2x_decomp.h"
namespace fn_0018c118 {
PS2X_DECOMP(0x18C118, HandleMessage_18C118, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t id = g.ld32(arg(ctx, 1));
    setReg(ctx, 5, id);
    if (id == g.ld32(obj + 0x44))
    {
        const uint32_t handle = g.ld32(0x6B4488u);
        setReg(ctx, 4, 0x700000u);
        setReg(ctx, 5, handle);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
        call(rdram, ctx, runtime, 0x18DBA8u, {g.ld32(0x338B2Cu), g.ld32(obj + 0x50), g.ld32(obj + 0x4C), 1, 0});
        return retVoid(ctx);
    }
    if (id != g.ld32(0x6BF898u))
        return ret(ctx, 0x6C0000u);
    const uint32_t thing = g.ld32(obj + 0x50);
    setReg(ctx, 5, thing);
    if (thing == 0)
        return ret(ctx, 0x340000u);
    call(rdram, ctx, runtime, 0x18D538u, {g.ld32(0x338B2Cu)});
    g.st32(obj + 0x54, reg(ctx, 2));
    retVoid(ctx);
}
} // namespace fn_0018c118

// ===== 0x18C1C0 StaticConstructors_18C1C0 (was 0018c1c0_StaticConstructors_18C1C0.cpp) =====
// 0x18C1C0 StaticConstructors_18C1C0(): runs the static constructors of one source file: func_18BF30 (0x18BF30)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0018c1c0 {
PS2X_DECOMP(0x18C1C0, StaticConstructors_18C1C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x18BF30u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0018c1c0

// ===== 0x18C1E0 StaticDestructors_18C1E0 (was 0018c1e0_StaticDestructors_18C1E0.cpp) =====
// 0x18C1E0 StaticDestructors_18C1E0(): runs the static destructors of one source file: func_18BF30 (0x18BF30)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0018c1e0 {
PS2X_DECOMP(0x18C1E0, StaticDestructors_18C1E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x18BF30u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0018c1e0

// ===== 0x18C200 ReadSettings_18C200 (was 0018c200_ReadSettings_18C200.cpp) =====
// 0x18C200 ReadSettings_18C200(item, stream): reads an item's settings chunks. After 0x13BF68(item, stream) it walks
// the records of the stream's settings chunk (InitPair_1FC320 with the id at 0x6CBD70; records {size, kind, value at
// +8}; SkipToNextChunk after each). Kinds 0-36 set one field: words, pointers to the value, flags (value != 0),
// floats, counts where 0 means 999999 (kinds 16 and 18), a colour (kind 23: four bytes over 255 to +0xD4..+0xE0)
// and a level (kind 34: value + 1 when below 14). Then it walks the chunk with the id at 0x701A68: a kind 0 record
// names a file key (FindByKey16) whose type equals the string at 0x699138 (StrEqual), and that file's +0x18 goes to
// item+0x6C. Returns the end record of the second walk (0 when it was empty).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0018c200 {
PS2X_DECOMP(0x18C200, ReadSettings_18C200, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0), stream = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t reader = frame.at(0), keys = frame.at(0x10), type = frame.at(0x30);
    const auto next = [&](uint32_t at) {
        const uint32_t record = g.ld32(at);
        g.st32(at, record + g.ld32(record));
        call(rdram, ctx, runtime, 0x1FC320u, {at, 1}); // SkipToNextChunk
    };

    call(rdram, ctx, runtime, 0x13BF68u, {item, stream});
    call(rdram, ctx, runtime, 0x1FC700u, {reader, stream, g.ld32(0x6CBD70u)}); // InitPair_1FC320
    while (g.ld32(g.ld32(reader)) != 0)
    {
        const uint32_t record = g.ld32(reader), kind = g.ld32(record + 4), value = record + 8;
        const uint32_t word = g.ld32(value);
        const auto countOr999999 = [&](uint32_t to) { g.st32(item + to, word != 0 ? word : 999999u); };
        switch (kind)
        {
        case 0: g.st32(item + 0x44, word); break;
        case 1: g.st32(item + 0x48, word); break;
        case 2: g.st32(item + 0x4C, value); break;
        case 3: g.st32(item + 0x50, value); break;
        case 4: g.st32(item + 0x54, value); break;
        case 5: g.st32(item + 0x58, value); break;
        case 6: g.st32(item + 0x5C, value); break;
        case 7: g.st32(item + 0x70, word != 0); break;
        case 8: g.st32(item + 0x74, word != 0); break;
        case 9: g.st32(item + 0x78, word != 0); break;
        case 10: g.st32(item + 0x7C, word != 0); break;
        case 11: g.st32(item + 0x80, word != 0); break;
        case 12: g.st32(item + 0x84, word); break;
        case 13: g.st32(item + 0x88, word); break;
        case 14: g.st32(item + 0x8C, word); break;
        case 15: g.st32(item + 0x90, word); break;
        case 16: countOr999999(0x94); break;
        case 17: g.st32(item + 0x98, word); break; // a float
        case 18: countOr999999(0x9C); break;
        case 19: g.st32(item + 0xA0, word); break;
        case 20: g.st32(item + 0xA4, value); break;
        case 21: g.st32(item + 0xE4, word != 0); break;
        case 22: g.st32(item + 0xC8, word); break;
        case 23:
        {
            // PS2RECOMP-QUIRK: cvt.s.w / mul.s go through the recompiler's FPU helpers.
            const float scale = fbits(0x3B808081u); // 1 / 255
            const float r = mul_s(cvtsw(int32_t(g.ld8(value))), scale);
            const float gr = mul_s(cvtsw(int32_t(g.ld8(value + 1))), scale);
            const float a = mul_s(cvtsw(int32_t(g.ld8(value + 3))), scale);
            const float b = mul_s(cvtsw(int32_t(g.ld8(value + 2))), scale);
            g.stf(item + 0xD4, r);
            g.stf(item + 0xD8, gr);
            g.stf(item + 0xE0, a);
            g.stf(item + 0xDC, b);
            break;
        }
        case 24: g.st32(item + 0xB4, word); break; // floats
        case 25: g.st32(item + 0xB8, word); break;
        case 26: g.st32(item + 0xC4, word); break;
        case 27: g.st32(item + 0xBC, word); break;
        case 28: g.st32(item + 0xC0, word); break;
        case 29: g.st32(item + 0xA8, value); break;
        case 30: g.st32(item + 0xAC, value); break;
        case 31: g.st32(item + 0xB0, value); break;
        case 32: g.st32(item + 0xCC, word); break; // floats
        case 33: g.st32(item + 0xD0, word); break;
        case 34:
            if (word < 14)
                g.st32(item + 0xE8, word + 1);
            break;
        case 36: g.st32(item + 0x60, value); break;
        default: break; // 35 and unknown kinds
        }
        next(reader);
    }

    call(rdram, ctx, runtime, 0x1FC700u, {keys, stream, g.ld32(0x701A68u)}); // InitPair_1FC320
    if (g.ld32(g.ld32(keys)) == 0)
        return ret(ctx, 0);
    do
    {
        const uint32_t record = g.ld32(keys);
        if (g.ld32(record + 4) == 0)
        {
            g.st32(type, 0);
            const uint32_t file = call(rdram, ctx, runtime, 0x2018F0u, {record + 8, type, 0, 0}); // FindByKey16
            if (file != 0 && g.ld32(type) != 0 &&
                call(rdram, ctx, runtime, 0x197160u, {0x699138u, g.ld32(type)}) != 0) // StrEqual
                g.st32(item + 0x6C, g.ld32(file + 0x18));
        }
        next(keys);
    } while (g.ld32(g.ld32(keys)) != 0);
    ret(ctx, g.ld32(keys));
}
} // namespace fn_0018c200

// ===== 0x18C730 FileStatics_18C730 (was 0018c730_FileStatics_18C730.cpp) =====
// 0x18C730 FileStatics_18C730(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6CBD70 = func_1FC9A8 (0x1FC9A8)(0x699250) and the
// pool
// at 0x6CBD78 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x699250, New18C7F8_18C7A8 (0x18C7A8), 0xEC));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0018c730 {
PS2X_DECOMP(0x18C730, FileStatics_18C730, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6CBD70u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x699250u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6CBD78u, 0x699250u, 0x18C7A8u, 0xEC});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6CBD78u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0018c730

// ===== 0x18C7A8 New18C7F8_18C7A8 (was 0018c7a8_New18C7F8_18C7A8.cpp) =====
// 0x18C7A8 New18C7F8_18C7A8(owner): allocates 0xEC bytes (func_2023C0 (0x2023C0)(0xEC, 2)),
// constructs it with func_18C7F8 (0x18C7F8)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0018c7a8 {
PS2X_DECOMP(0x18C7A8, New18C7F8_18C7A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xEC, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x18C7F8u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0018c7a8

// ===== 0x18C7F8 Construct_18C7F8 (was 0018c7f8_Construct_18C7F8.cpp) =====
// 0x18C7F8 Construct_18C7F8(obj, owner): base constructor Construct_13C168 (0x13C168)(obj, owner), vtables 0x6991E8
// (+0x3C) / 0x699208 (+0x34), +0x44 = 6, +0x48 = 0x12, +0xB4 = 10.0, +0xB8 = +0xBC = +0xC0 = 1.0, +0xE4 = 1, the
// rest 0; makes its two parts (Call1FE338_6A3640 (0x200F70)(owner, obj + 0x38, 6, 0x12, 1) into +0x64,
// Call1FE428_6A3640 (0x200F90)(1, owner, obj + 0x38) into +0x68) and uses the first one's +4 (ReplaceField40_13C2A8
// (0x13C2A8)(obj, it)). Returns obj.
#include "ps2x_decomp.h"
namespace fn_0018c7f8 {
PS2X_DECOMP(0x18C7F8, Construct_18C7F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t owner = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x13C168u);
    for (uint32_t off = 0x4C; off <= 0x80; off += 4)
        g.st32(obj + off, 0);
    for (uint32_t off : {0xA4u, 0xA8u, 0xACu, 0xB0u, 0xC4u, 0xCCu, 0xD0u, 0xE8u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x34, 0x699208u);
    g.st32(obj + 0x48, 0x12);
    g.stf(obj + 0xB4, 10.0f);
    g.stf(obj + 0xC0, 1.0f);
    g.st32(obj + 0xE4, 1);
    g.stf(obj + 0xB8, 1.0f);
    g.stf(obj + 0xBC, 1.0f);
    g.st32(obj + 0x44, 6);
    g.st32(obj + 0x3C, 0x6991E8u);
    ctx->f[0] = 1.0f;
    ctx->f[1] = 10.0f;
    setReg(ctx, 2, 0x6991E8u);
    setReg(ctx, 3, 0x699208u);
    setReg64(ctx, 4, owner);
    setReg(ctx, 5, obj + 0x38);
    setReg(ctx, 6, 6);
    setReg(ctx, 7, 0x12);
    setReg(ctx, 8, 1);
    g.st32(obj + 0x64, call(rdram, ctx, runtime, 0x200F70u));
    setReg(ctx, 4, 1);
    setReg64(ctx, 5, owner);
    setReg(ctx, 6, obj + 0x38);
    g.st32(obj + 0x68, call(rdram, ctx, runtime, 0x200F90u));
    const uint32_t first = g.ld32(obj + 0x64);
    setReg(ctx, 2, first);
    call(rdram, ctx, runtime, 0x13C2A8u, {obj, g.ld32(first + 4)});
    ret(ctx, obj);
}
} // namespace fn_0018c7f8
