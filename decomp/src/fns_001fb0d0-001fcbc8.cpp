// Hand-written game functions 0x1FB0D0 to 0x1FCBC8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1FB0D0 SetVtable_6A2E98
//   0x1FB0E8 TypeInfoOf_bad_typeid
//   0x1FB138 Dtor_1FB138
//   0x1FB168 SetVtable_6A2EB0
//   0x1FB180 TypeInfoOf_bad_cast
//   0x1FB1D0 TypeInfoNotEqual
//   0x1FB1F0 TypeInfoName
//   0x1FB1F8 InitTypeInfo_6A2EC8
//   0x1FB210 GetOrInit_6B4150
//   0x1FB250 TypeInfoBefore
//   0x1FB278 PointerCatch_1FB278
//   0x1FB740 IsPointerTypeMatch
//   0x1FB790 InitTypeInfo_6A3048
//   0x1FB7B0 InitTypeInfo_6A3038
//   0x1FB7D8 InitTypeInfo_6A3018
//   0x1FB7F8 InitTypeInfo_6A3008
//   0x1FB818 InitTypeInfo_6A2FF8
//   0x1FB838 InitTypeInfo_6A2FE8
//   0x1FB858 CallVirtualWithGetters
//   0x1FB908 TypeInfo_void
//   0x1FB940 TypeInfo_long_long
//   0x1FB978 TypeInfo_long
//   0x1FB9B0 TypeInfo_int
//   0x1FB9E8 TypeInfo_short
//   0x1FBA20 TypeInfo_bool
//   0x1FBA58 TypeInfo_char
//   0x1FBA90 TypeInfo_wchar_t
//   0x1FBAC8 TypeInfo_long_double
//   0x1FBB00 TypeInfo_double
//   0x1FBB38 TypeInfo_float
//   0x1FBB70 TypeInfo_unsigned_int
//   0x1FBBA8 TypeInfo_unsigned_long
//   0x1FBBE0 TypeInfo_unsigned_long_long
//   0x1FBC18 TypeInfo_unsigned_short
//   0x1FBC50 TypeInfo_unsigned_char
//   0x1FBC88 TypeInfo_signed_char
//   0x1FBCC0 TypeInfoOf_array_type_info
//   0x1FBD10 TypeInfoDtor_1FBD10
//   0x1FBD30 TypeInfoOf_ptmd_type_info
//   0x1FBD80 TypeInfoDtor_1FBD80
//   0x1FBDA0 TypeInfoOf_ptmf_type_info
//   0x1FBDF0 TypeInfoDtor_1FBDF0
//   0x1FBE10 TypeInfoOf_func_type_info
//   0x1FBE60 TypeInfoDtor_1FBE60
//   0x1FBE80 TypeInfoOf_builtin_type_info
//   0x1FBED0 TypeInfoDtor_1FBED0
//   0x1FBEF0 TypeInfoOf_attr_type_info
//   0x1FBF40 TypeInfoDtor_1FBF40
//   0x1FBF60 TypeInfoOf_pointer_type_info
//   0x1FBFB0 TypeInfoDtor_1FBFB0
//   0x1FBFD0 ReadChunk1FC640Delete
//   0x1FC060 Call1FF298_701A78
//   0x1FC080 ReadChunk1FC640Apply
//   0x1FC118 LoadAndApply1FC738
//   0x1FC190 ReadTwoWords
//   0x1FC1D8 RegisterChunkReaders
//   0x1FC260 IndexChunkNames
//   0x1FC320 SkipToNextChunk
//   0x1FC3C8 DuplicateChunks
//   0x1FC470 DestroyDictionary_1FC470
//   0x1FC5E0 DoNothing_1FC5E0
//   0x1FC5E8 DoNothing_1FC5E8
//   0x1FC5F0 ClearOutPair
//   0x1FC600 ClearOut
//   0x1FC620 SetWord8_1FC620
//   0x1FC640 FindTag40000000
//   0x1FC6F0 SetWord_RetObj
//   0x1FC700 InitPair_1FC320
//   0x1FC738 ReadTaggedChunk_1FC738
//   0x1FC840 Release1FF460And2042F0
//   0x1FC8A0 AddTextureByName_1FC8A0
//   0x1FC9A8 InternString
//   0x1FCA90 FindInternedString
//   0x1FCB50 ResetPool_701A58
//   0x1FCBC8 GetStatic_701A58

// ===== 0x1FB0D0 SetVtable_6A2E98 (was 001fb0d0_SetVtable_6A2E98.cpp) =====
// 0x1FB0D0 SetVtable_6A2E98(obj): constructor body: the vtable (word at obj) = 0x6A2E98; returns obj.
#include "ps2x_decomp.h"
namespace fn_001fb0d0 {
PS2X_DECOMP(0x1FB0D0, SetVtable_6A2E98, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    st32(rdram, obj, 0x6A2E98u);
    setReg(ctx, 3, 0x6A2E98u);
    ret(ctx, obj);
}
} // namespace fn_001fb0d0

// ===== 0x1FB0E8 TypeInfoOf_bad_typeid (was 001fb0e8_TypeInfoOf_bad_typeid.cpp) =====
// 0x1FB0E8 TypeInfoOf_bad_typeid(): the type_info of class bad_typeid (gcc 2 __tf function): the first call (word at 0x7354E0
// still 0) makes sure the base class's one exists (0x1F9B08, exception) and builds 0x7354E0 with 0x1FAC18(node, name
// 0x6A2F20, base info 0x6B4148). Returns 0x7354E0.
#include "ps2x_decomp.h"
namespace fn_001fb0e8 {
PS2X_DECOMP(0x1FB0E8, TypeInfoOf_bad_typeid, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t info = 0x7354E0u;
    setReg(ctx, 3, 0x730000u);
    if (ld32(rdram, info) == 0)
    {
        call(rdram, ctx, runtime, 0x1F9B08u);
        call(rdram, ctx, runtime, 0x1FAC18u, {info, 0x6A2F20u, 0x6B4148u});
    }
    ret(ctx, info);
}
} // namespace fn_001fb0e8

// ===== 0x1FB138 Dtor_1FB138 (was 001fb138_Dtor_1FB138.cpp) =====
// 0x1FB138 Dtor_1FB138(obj, flags): destructor: the vtable (word at obj) goes back to the base one, 0x6A2CF8; obj is
// freed (operator delete, 0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"
namespace fn_001fb138 {
PS2X_DECOMP(0x1FB138, Dtor_1FB138, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 0), 0x6A2CF8u);
    setReg(ctx, 2, 0x6A2CF8u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_001fb138

// ===== 0x1FB168 SetVtable_6A2EB0 (was 001fb168_SetVtable_6A2EB0.cpp) =====
// 0x1FB168 SetVtable_6A2EB0(obj): constructor body: the vtable (word at obj) = 0x6A2EB0; returns obj.
#include "ps2x_decomp.h"
namespace fn_001fb168 {
PS2X_DECOMP(0x1FB168, SetVtable_6A2EB0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    st32(rdram, obj, 0x6A2EB0u);
    setReg(ctx, 3, 0x6A2EB0u);
    ret(ctx, obj);
}
} // namespace fn_001fb168

// ===== 0x1FB180 TypeInfoOf_bad_cast (was 001fb180_TypeInfoOf_bad_cast.cpp) =====
// 0x1FB180 TypeInfoOf_bad_cast(): the type_info of class bad_cast (gcc 2 __tf function): the first call (word at 0x7354F0
// still 0) makes sure the base class's one exists (0x1F9B08, exception) and builds 0x7354F0 with 0x1FAC18(node, name
// 0x6A2F30, base info 0x6B4148). Returns 0x7354F0.
#include "ps2x_decomp.h"
namespace fn_001fb180 {
PS2X_DECOMP(0x1FB180, TypeInfoOf_bad_cast, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t info = 0x7354F0u;
    setReg(ctx, 3, 0x730000u);
    if (ld32(rdram, info) == 0)
    {
        call(rdram, ctx, runtime, 0x1F9B08u);
        call(rdram, ctx, runtime, 0x1FAC18u, {info, 0x6A2F30u, 0x6B4148u});
    }
    ret(ctx, info);
}
} // namespace fn_001fb180

// ===== 0x1FB1D0 TypeInfoNotEqual (was 001fb1d0_TypeInfoNotEqual.cpp) =====
// 0x1FB1D0 TypeInfoNotEqual(a, b): type_info::operator!=: 1 - SameNamePtr(a, b) (0x1FABB0).
#include "ps2x_decomp.h"
namespace fn_001fb1d0 {
PS2X_DECOMP(0x1FB1D0, TypeInfoNotEqual, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t same = call(rdram, ctx, runtime, 0x1FABB0u);
    ret(ctx, same ^ 1u);
}
} // namespace fn_001fb1d0

// ===== 0x1FB1F0 TypeInfoName (was 001fb1f0_TypeInfoName.cpp) =====
// 0x1FB1F0 TypeInfoName(info): type_info::name(): the word at info+0.
#include "ps2x_decomp.h"
namespace fn_001fb1f0 {
PS2X_DECOMP(0x1FB1F0, TypeInfoName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, ld32(rdram, arg(ctx, 0)));
}
} // namespace fn_001fb1f0

// ===== 0x1FB1F8 InitTypeInfo_6A2EC8 (was 001fb1f8_InitTypeInfo_6A2EC8.cpp) =====
// 0x1FB1F8 InitTypeInfo_6A2EC8(obj, name): type_info constructor: name at obj+0, vtable (+4) = 0x6A2EC8; returns
// obj.
#include "ps2x_decomp.h"
namespace fn_001fb1f8 {
PS2X_DECOMP(0x1FB1F8, InitTypeInfo_6A2EC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    st32(rdram, obj, arg(ctx, 1));
    st32(rdram, obj + 4u, 0x6A2EC8u);
    setReg(ctx, 3, 0x6A2EC8u);
    ret(ctx, obj);
}
} // namespace fn_001fb1f8

// ===== 0x1FB210 GetOrInit_6B4150 (was 001fb210_GetOrInit_6B4150.cpp) =====
// 0x1FB210 GetOrInit_6B4150(): as 0x1F9B08 for the object at 0x6B4150, set up with 0x1FAC38(obj, 0x6A2F40).
#include "ps2x_decomp.h"
namespace fn_001fb210 {
PS2X_DECOMP(0x1FB210, GetOrInit_6B4150, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kObj = 0x6B4150u;
    if (g.ld32(kObj) == 0)
        call(rdram, ctx, runtime, 0x1FAC38u, {kObj, 0x6A2F40u});
    ret(ctx, kObj);
}
} // namespace fn_001fb210

// ===== 0x1FB250 TypeInfoBefore (was 001fb250_TypeInfoBefore.cpp) =====
// 0x1FB250 TypeInfoBefore(a, b): type_info::before(): 1 when strcmp(a->name, b->name) (0x31287C) is negative.
#include "ps2x_decomp.h"
namespace fn_001fb250 {
PS2X_DECOMP(0x1FB250, TypeInfoBefore, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const uint32_t diff = call(rdram, ctx, runtime, 0x31287Cu, {ld32(rdram, a), ld32(rdram, b)});
    ret(ctx, diff >> 31);
}
} // namespace fn_001fb250

// ===== 0x1FB278 PointerCatch_1FB278 (was 001fb278_PointerCatch_1FB278.cpp) =====
// 0x1FB278 PointerCatch(catchType, throwType, object): the type_info test of whether a thrown pointer is caught by
// a catch pointer type; returns the object (or what a class conversion gives), 0 when it is not caught.
// Type conversions go through 0x1FB858 (CallVirtualWithGetters) with a type's getter: 0x1FB030 (class-like, whose
// virtual slot does the conversion), 0x1FBF60 (pointer: +8 pointee), 0x1FBEF0 (qualified: +8 type, +0xC bits
// 1 const / 2 volatile), 0x1FBE10 (function-like).
// - The same type (SameNamePtr) is caught as it is (the full 64-bit object comes back).
// - A class-like thrown type hands the test to its virtual slot (vtable +0x10 this offset, +0x14 the function).
// - Both must be pointers. Their pointees lose their qualifiers; the catch side must keep every qualifier the throw
//   side has. Same pointee: caught. A void pointee catches all but function-like ones. A class-like pointee hands
//   it to the virtual slot. Otherwise both pointees must be pointers again and the test repeats a level down: from
//   there a qualifier lost at the catch side, or (once a catch level was not const) any difference, fails.
#include "ps2x_decomp.h"
namespace fn_001fb278 {
PS2X_DECOMP(0x1FB278, PointerCatch, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t catchType = arg(ctx, 0), throwType = arg(ctx, 1);
    const uint64_t object64 = reg64(ctx, 6);
    const uint32_t object = static_cast<uint32_t>(object64);
    const Frame frame(ctx, 0xB0);
    const int saves[9][2] = {{17, 0x20}, {16, 0x10}, {22, 0x70}, {30, 0x90}, {23, 0x80},
                             {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30}};
    for (const auto &sv : saves)
        st<uint64_t>(rdram, frame.at(static_cast<uint32_t>(sv[1])), reg64(ctx, sv[0]));
    st<uint64_t>(rdram, frame.at(0xA0), reg64(ctx, 31));

    constexpr uint32_t kClass = 0x1FB030u, kPointer = 0x1FBF60u, kQualified = 0x1FBEF0u, kFunction = 0x1FBE10u;
    const auto sameName = [&](uint32_t a, uint32_t b) {
        setReg(ctx, 4, a);
        setReg(ctx, 5, b);
        call(rdram, ctx, runtime, 0x1FABB0u, {}); // SameNamePtr
        return reg64(ctx, 2) != 0;
    };
    const auto as = [&](uint32_t type, uint32_t getter) -> uint32_t { // the type seen as getter's kind, or 0
        if (type == 0)
            return 0u;
        const uint32_t vt = g.ld32(type + 4u);
        setReg(ctx, 4, g.ld32(vt + 4u));
        setReg(ctx, 5, getter);
        setReg(ctx, 6, 1u);
        setReg(ctx, 7, type + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt)))));
        setReg(ctx, 8, 0x1FB210u);
        setReg(ctx, 9, type);
        call(rdram, ctx, runtime, 0x1FB858u, {});
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    const uint32_t result = frame.at(0);
    const auto done = [&]() { ret(ctx, g.ld32(result)); };
    const auto byClass = [&](uint32_t cls) { // the class's own test
        const uint32_t vt = g.ld32(cls + 4u);
        setReg(ctx, 4, cls + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x10u)))));
        setReg(ctx, 5, catchType);
        setReg(ctx, 6, 1u);
        setReg64(ctx, 7, object64);
        setReg(ctx, 8, 0u);
        setReg(ctx, 9, 0u);
        call(rdram, ctx, runtime, g.ld32(vt + 0x14u), {});
        g.st32(result, static_cast<uint32_t>(reg64(ctx, 2)));
        done();
    };
    uint32_t catchBits = 0, throwBits = 0;
    const auto unqualify = [&](uint32_t &type, uint32_t &bits) {
        bits = 0;
        if (const uint32_t q = as(type, kQualified))
        {
            type = g.ld32(q + 8u);
            bits = g.ld32(q + 0xCu);
        }
    };

    if (sameName(catchType, throwType))
    {
        setReg64(ctx, 2, object64);
        return retVoid(ctx);
    }
    g.st32(result, 0u);
    const uint32_t cls = as(throwType, kClass);
    setReg(ctx, 10, cls); // t2 holds it
    if (cls != 0)
        return byClass(cls);
    throwType = as(throwType, kPointer);
    if (throwType == 0)
        return done();
    const uint32_t catchPtr = as(catchType, kPointer);
    if (catchPtr == 0)
        return done();
    throwType = g.ld32(throwType + 8u);
    catchType = g.ld32(catchPtr + 8u);
    unqualify(throwType, throwBits);
    unqualify(catchType, catchBits);
    if ((catchBits & 1u) < (throwBits & 1u) || (catchBits & 2u) < (throwBits & 2u))
        return done();
    bool allConst = (catchBits & 1u) != 0;
    if (sameName(catchType, throwType))
    {
        g.st32(result, object);
        return done();
    }
    call(rdram, ctx, runtime, 0x1FB908u, {}); // TypeInfo_void
    if (sameName(catchType, static_cast<uint32_t>(reg64(ctx, 2))))
    {
        if (throwType == 0 || as(throwType, kFunction) == 0)
        {
            g.st32(result, object);
            return done();
        }
    }
    const uint32_t cls2 = as(throwType, kClass);
    setReg(ctx, 10, cls2);
    if (cls2 != 0)
        return byClass(cls2);
    throwType = as(throwType, kPointer);
    if (throwType == 0)
        return done();
    catchType = as(catchType, kPointer);
    if (catchType == 0)
        return done();
    catchType = g.ld32(catchType + 8u);
    throwType = g.ld32(throwType + 8u);
    for (;;)
    {
        unqualify(throwType, throwBits);
        unqualify(catchType, catchBits);
        const uint32_t c1 = catchBits & 1u, t1 = throwBits & 1u, c2 = catchBits & 2u, t2 = throwBits & 2u;
        if (c1 < t1 || c2 < t2)
            return done();
        if (!allConst && (t1 < c1 || t2 < c2))
            return done();
        setReg(ctx, 6, t1);
        if (sameName(catchType, throwType))
        {
            g.st32(result, object);
            return done();
        }
        catchType = as(catchType, kPointer);
        throwType = as(throwType, kPointer);
        if (catchType == 0 || throwType == 0)
            return done();
        catchType = g.ld32(catchType + 8u);
        if ((catchBits & 1u) == 0)
            allConst = false;
        throwType = g.ld32(throwType + 8u);
    }
}
} // namespace fn_001fb278

// ===== 0x1FB740 IsPointerTypeMatch (was 001fb740_IsPointerTypeMatch.cpp) =====
// 0x1FB740 IsPointerTypeMatch(obj): 0 for no obj; otherwise, with info = word obj+4 {+0 delta (int16), +4 name}:
// 1 when 0x1FB858(word info+4, 0x1FBF60, 1, obj + delta, 0x1FB210, obj) is non-zero, else 0.
#include "ps2x_decomp.h"
namespace fn_001fb740 {
PS2X_DECOMP(0x1FB740, IsPointerTypeMatch, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 3, obj);
    if (obj == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t info = ld32(rdram, obj + 4u);
    const int16_t delta = static_cast<int16_t>(ld16(rdram, info));
    const uint32_t result = call(rdram, ctx, runtime, 0x1FB858u,
                                 {ld32(rdram, info + 4u), 0x1FBF60u, 1u, obj + static_cast<uint32_t>(static_cast<int32_t>(delta)),
                                  0x1FB210u, obj});
    ret(ctx, result != 0 ? 1u : 0u);
}
} // namespace fn_001fb740

// ===== 0x1FB790 InitTypeInfo_6A3048 (was 001fb790_InitTypeInfo_6A3048.cpp) =====
// 0x1FB790 InitTypeInfo_6A3048(obj, name, a): when obj is not 0: {+0 name, +4 vtable 0x6A3048, +8 a}. v0 is left
// holding 0x6A3048 (0x6A0000 when obj is 0).
#include "ps2x_decomp.h"
namespace fn_001fb790 {
PS2X_DECOMP(0x1FB790, InitTypeInfo_6A3048, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    if (obj == 0)
    {
        ret(ctx, 0x6A0000u);
        return;
    }
    st32(rdram, obj + 8u, arg(ctx, 2));
    st32(rdram, obj, arg(ctx, 1));
    st32(rdram, obj + 4u, 0x6A3048u);
    ret(ctx, 0x6A3048u);
}
} // namespace fn_001fb790

// ===== 0x1FB7B0 InitTypeInfo_6A3038 (was 001fb7b0_InitTypeInfo_6A3038.cpp) =====
// 0x1FB7B0 InitTypeInfo_6A3038(obj, name, a, b): when obj is not 0: {+0 name, +4 vtable 0x6A3038, +8 b, +0xC a}.
// v0 is left holding 0x6A3038 (0x6A0000 when obj is 0).
#include "ps2x_decomp.h"
namespace fn_001fb7b0 {
PS2X_DECOMP(0x1FB7B0, InitTypeInfo_6A3038, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    if (obj == 0)
    {
        ret(ctx, 0x6A0000u);
        return;
    }
    st32(rdram, obj + 0xCu, arg(ctx, 2));
    st32(rdram, obj, arg(ctx, 1));
    st32(rdram, obj + 4u, 0x6A3038u);
    st32(rdram, obj + 8u, arg(ctx, 3));
    ret(ctx, 0x6A3038u);
}
} // namespace fn_001fb7b0

// ===== 0x1FB7D8 InitTypeInfo_6A3018 (was 001fb7d8_InitTypeInfo_6A3018.cpp) =====
// 0x1FB7D8 InitTypeInfo_6A3018(obj, name): when obj is not 0: name at obj+0, vtable (+4) = 0x6A3018. v0 is left holding
// 0x6A3018 (0x6A0000 when obj is 0).
#include "ps2x_decomp.h"
namespace fn_001fb7d8 {
PS2X_DECOMP(0x1FB7D8, InitTypeInfo_6A3018, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    if (obj == 0)
    {
        ret(ctx, 0x6A0000u);
        return;
    }
    st32(rdram, obj, arg(ctx, 1));
    st32(rdram, obj + 4u, 0x6A3018u);
    ret(ctx, 0x6A3018u);
}
} // namespace fn_001fb7d8

// ===== 0x1FB7F8 InitTypeInfo_6A3008 (was 001fb7f8_InitTypeInfo_6A3008.cpp) =====
// 0x1FB7F8 InitTypeInfo_6A3008(obj, name): when obj is not 0: name at obj+0, vtable (+4) = 0x6A3008. v0 is left holding
// 0x6A3008 (0x6A0000 when obj is 0).
#include "ps2x_decomp.h"
namespace fn_001fb7f8 {
PS2X_DECOMP(0x1FB7F8, InitTypeInfo_6A3008, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    if (obj == 0)
    {
        ret(ctx, 0x6A0000u);
        return;
    }
    st32(rdram, obj, arg(ctx, 1));
    st32(rdram, obj + 4u, 0x6A3008u);
    ret(ctx, 0x6A3008u);
}
} // namespace fn_001fb7f8

// ===== 0x1FB818 InitTypeInfo_6A2FF8 (was 001fb818_InitTypeInfo_6A2FF8.cpp) =====
// 0x1FB818 InitTypeInfo_6A2FF8(obj, name): when obj is not 0: name at obj+0, vtable (+4) = 0x6A2FF8. v0 is left holding
// 0x6A2FF8 (0x6A0000 when obj is 0).
#include "ps2x_decomp.h"
namespace fn_001fb818 {
PS2X_DECOMP(0x1FB818, InitTypeInfo_6A2FF8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    if (obj == 0)
    {
        ret(ctx, 0x6A0000u);
        return;
    }
    st32(rdram, obj, arg(ctx, 1));
    st32(rdram, obj + 4u, 0x6A2FF8u);
    ret(ctx, 0x6A2FF8u);
}
} // namespace fn_001fb818

// ===== 0x1FB838 InitTypeInfo_6A2FE8 (was 001fb838_InitTypeInfo_6A2FE8.cpp) =====
// 0x1FB838 InitTypeInfo_6A2FE8(obj, name): when obj is not 0: name at obj+0, vtable (+4) = 0x6A2FE8. v0 is left holding
// 0x6A2FE8 (0x6A0000 when obj is 0).
#include "ps2x_decomp.h"
namespace fn_001fb838 {
PS2X_DECOMP(0x1FB838, InitTypeInfo_6A2FE8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    if (obj == 0)
    {
        ret(ctx, 0x6A0000u);
        return;
    }
    st32(rdram, obj, arg(ctx, 1));
    st32(rdram, obj + 4u, 0x6A2FE8u);
    ret(ctx, 0x6A2FE8u);
}
} // namespace fn_001fb838

// ===== 0x1FB858 CallVirtualWithGetters (was 001fb858_CallVirtualWithGetters.cpp) =====
// 0x1FB858 CallVirtualWithGetters(getObject, getFirst, a2, a3, getSecond, t1): obj = getObject(); first = getFirst();
// second = getSecond(); then calls obj's virtual function (vtable at obj+4, entry +0x10 {int16 delta, function at
// +0x14}) as fn(obj + delta, first, a2, a3, second, t1) and returns its result. (The getters see whatever the
// argument registers hold, as in the game.)
#include "ps2x_decomp.h"
namespace fn_001fb858 {
PS2X_DECOMP(0x1FB858, CallVirtualWithGetters, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t getObject = arg(ctx, 0), getFirst = arg(ctx, 1), a2 = arg(ctx, 2), a3 = arg(ctx, 3);
    const uint32_t getSecond = arg(ctx, 4), t1 = arg(ctx, 5);
    const uint32_t obj = call(rdram, ctx, runtime, getObject, {});
    const uint32_t entry = g.ld32(obj + 0x4u) + 0x10u;
    const int16_t delta = static_cast<int16_t>(g.ld16(entry));
    const uint32_t first = call(rdram, ctx, runtime, getFirst, {});
    const uint32_t second = call(rdram, ctx, runtime, getSecond, {});
    const uint32_t fn = g.ld32(entry + 0x4u);
    setReg(ctx, 3, fn);
    call(rdram, ctx, runtime, fn, {obj + static_cast<uint32_t>(static_cast<int32_t>(delta)), first, a2, a3, second, t1});
    retVoid(ctx);
}
} // namespace fn_001fb858

// ===== 0x1FB908 TypeInfo_void (was 001fb908_TypeInfo_void.cpp) =====
// 0x1FB908 TypeInfo_void(): __tfv, the type_info of 'void' (gcc 2): the first call builds the object at
// 0x5BFA08 {+0 name 0x6A2F60 ("v"), +4 vtable 0x6A3028 (__builtin_type_info)}; returns 0x5BFA08.
#include "ps2x_decomp.h"
namespace fn_001fb908 {
PS2X_DECOMP(0x1FB908, TypeInfo_void, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t info = 0x5BFA08u;
    setReg(ctx, 4, 0x5C0000u);
    setReg(ctx, 5, info);
    if (ld32(rdram, info) == 0)
    {
        st32(rdram, info + 4u, 0x6A3028u);
        st32(rdram, info, 0x6A2F60u);
        setReg(ctx, 3, 0x6A2F60u);
    }
    ret(ctx, info);
}
} // namespace fn_001fb908

// ===== 0x1FB940 TypeInfo_long_long (was 001fb940_TypeInfo_long_long.cpp) =====
// 0x1FB940 TypeInfo_long_long(): __tfx, the type_info of 'long long' (gcc 2): the first call builds the object at
// 0x5BFA10 {+0 name 0x6A2F68 ("x"), +4 vtable 0x6A3028 (__builtin_type_info)}; returns 0x5BFA10.
#include "ps2x_decomp.h"
namespace fn_001fb940 {
PS2X_DECOMP(0x1FB940, TypeInfo_long_long, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t info = 0x5BFA10u;
    setReg(ctx, 4, 0x5C0000u);
    setReg(ctx, 5, info);
    if (ld32(rdram, info) == 0)
    {
        st32(rdram, info + 4u, 0x6A3028u);
        st32(rdram, info, 0x6A2F68u);
        setReg(ctx, 3, 0x6A2F68u);
    }
    ret(ctx, info);
}
} // namespace fn_001fb940

// ===== 0x1FB978 TypeInfo_long (was 001fb978_TypeInfo_long.cpp) =====
// 0x1FB978 TypeInfo_long(): __tfl, the type_info of 'long' (gcc 2): the first call builds the object at
// 0x5BFA18 {+0 name 0x6A2F70 ("l"), +4 vtable 0x6A3028 (__builtin_type_info)}; returns 0x5BFA18.
#include "ps2x_decomp.h"
namespace fn_001fb978 {
PS2X_DECOMP(0x1FB978, TypeInfo_long, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t info = 0x5BFA18u;
    setReg(ctx, 4, 0x5C0000u);
    setReg(ctx, 5, info);
    if (ld32(rdram, info) == 0)
    {
        st32(rdram, info + 4u, 0x6A3028u);
        st32(rdram, info, 0x6A2F70u);
        setReg(ctx, 3, 0x6A2F70u);
    }
    ret(ctx, info);
}
} // namespace fn_001fb978

// ===== 0x1FB9B0 TypeInfo_int (was 001fb9b0_TypeInfo_int.cpp) =====
// 0x1FB9B0 TypeInfo_int(): __tfi, the type_info of 'int' (gcc 2): the first call builds the object at
// 0x5BFA20 {+0 name 0x6A2F78 ("i"), +4 vtable 0x6A3028 (__builtin_type_info)}; returns 0x5BFA20.
#include "ps2x_decomp.h"
namespace fn_001fb9b0 {
PS2X_DECOMP(0x1FB9B0, TypeInfo_int, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t info = 0x5BFA20u;
    setReg(ctx, 4, 0x5C0000u);
    setReg(ctx, 5, info);
    if (ld32(rdram, info) == 0)
    {
        st32(rdram, info + 4u, 0x6A3028u);
        st32(rdram, info, 0x6A2F78u);
        setReg(ctx, 3, 0x6A2F78u);
    }
    ret(ctx, info);
}
} // namespace fn_001fb9b0

// ===== 0x1FB9E8 TypeInfo_short (was 001fb9e8_TypeInfo_short.cpp) =====
// 0x1FB9E8 TypeInfo_short(): __tfs, the type_info of 'short' (gcc 2): the first call builds the object at
// 0x5BFA28 {+0 name 0x6A2F80 ("s"), +4 vtable 0x6A3028 (__builtin_type_info)}; returns 0x5BFA28.
#include "ps2x_decomp.h"
namespace fn_001fb9e8 {
PS2X_DECOMP(0x1FB9E8, TypeInfo_short, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t info = 0x5BFA28u;
    setReg(ctx, 4, 0x5C0000u);
    setReg(ctx, 5, info);
    if (ld32(rdram, info) == 0)
    {
        st32(rdram, info + 4u, 0x6A3028u);
        st32(rdram, info, 0x6A2F80u);
        setReg(ctx, 3, 0x6A2F80u);
    }
    ret(ctx, info);
}
} // namespace fn_001fb9e8

// ===== 0x1FBA20 TypeInfo_bool (was 001fba20_TypeInfo_bool.cpp) =====
// 0x1FBA20 TypeInfo_bool(): __tfb, the type_info of 'bool' (gcc 2): the first call builds the object at
// 0x5BFA30 {+0 name 0x6A2F88 ("b"), +4 vtable 0x6A3028 (__builtin_type_info)}; returns 0x5BFA30.
#include "ps2x_decomp.h"
namespace fn_001fba20 {
PS2X_DECOMP(0x1FBA20, TypeInfo_bool, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t info = 0x5BFA30u;
    setReg(ctx, 4, 0x5C0000u);
    setReg(ctx, 5, info);
    if (ld32(rdram, info) == 0)
    {
        st32(rdram, info + 4u, 0x6A3028u);
        st32(rdram, info, 0x6A2F88u);
        setReg(ctx, 3, 0x6A2F88u);
    }
    ret(ctx, info);
}
} // namespace fn_001fba20

// ===== 0x1FBA58 TypeInfo_char (was 001fba58_TypeInfo_char.cpp) =====
// 0x1FBA58 TypeInfo_char(): __tfc, the type_info of 'char' (gcc 2): the first call builds the object at
// 0x5BFA38 {+0 name 0x6A2F90 ("c"), +4 vtable 0x6A3028 (__builtin_type_info)}; returns 0x5BFA38.
#include "ps2x_decomp.h"
namespace fn_001fba58 {
PS2X_DECOMP(0x1FBA58, TypeInfo_char, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t info = 0x5BFA38u;
    setReg(ctx, 4, 0x5C0000u);
    setReg(ctx, 5, info);
    if (ld32(rdram, info) == 0)
    {
        st32(rdram, info + 4u, 0x6A3028u);
        st32(rdram, info, 0x6A2F90u);
        setReg(ctx, 3, 0x6A2F90u);
    }
    ret(ctx, info);
}
} // namespace fn_001fba58

// ===== 0x1FBA90 TypeInfo_wchar_t (was 001fba90_TypeInfo_wchar_t.cpp) =====
// 0x1FBA90 TypeInfo_wchar_t(): __tfw, the type_info of 'wchar t' (gcc 2): the first call builds the object at
// 0x5BFA40 {+0 name 0x6A2F98 ("w"), +4 vtable 0x6A3028 (__builtin_type_info)}; returns 0x5BFA40.
#include "ps2x_decomp.h"
namespace fn_001fba90 {
PS2X_DECOMP(0x1FBA90, TypeInfo_wchar_t, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t info = 0x5BFA40u;
    setReg(ctx, 4, 0x5C0000u);
    setReg(ctx, 5, info);
    if (ld32(rdram, info) == 0)
    {
        st32(rdram, info + 4u, 0x6A3028u);
        st32(rdram, info, 0x6A2F98u);
        setReg(ctx, 3, 0x6A2F98u);
    }
    ret(ctx, info);
}
} // namespace fn_001fba90

// ===== 0x1FBAC8 TypeInfo_long_double (was 001fbac8_TypeInfo_long_double.cpp) =====
// 0x1FBAC8 TypeInfo_long_double(): __tfr, the type_info of 'long double' (gcc 2): the first call builds the object at
// 0x5BFA48 {+0 name 0x6A2FA0 ("r"), +4 vtable 0x6A3028 (__builtin_type_info)}; returns 0x5BFA48.
#include "ps2x_decomp.h"
namespace fn_001fbac8 {
PS2X_DECOMP(0x1FBAC8, TypeInfo_long_double, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t info = 0x5BFA48u;
    setReg(ctx, 4, 0x5C0000u);
    setReg(ctx, 5, info);
    if (ld32(rdram, info) == 0)
    {
        st32(rdram, info + 4u, 0x6A3028u);
        st32(rdram, info, 0x6A2FA0u);
        setReg(ctx, 3, 0x6A2FA0u);
    }
    ret(ctx, info);
}
} // namespace fn_001fbac8

// ===== 0x1FBB00 TypeInfo_double (was 001fbb00_TypeInfo_double.cpp) =====
// 0x1FBB00 TypeInfo_double(): __tfd, the type_info of 'double' (gcc 2): the first call builds the object at
// 0x5BFA50 {+0 name 0x6A2FA8 ("d"), +4 vtable 0x6A3028 (__builtin_type_info)}; returns 0x5BFA50.
#include "ps2x_decomp.h"
namespace fn_001fbb00 {
PS2X_DECOMP(0x1FBB00, TypeInfo_double, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t info = 0x5BFA50u;
    setReg(ctx, 4, 0x5C0000u);
    setReg(ctx, 5, info);
    if (ld32(rdram, info) == 0)
    {
        st32(rdram, info + 4u, 0x6A3028u);
        st32(rdram, info, 0x6A2FA8u);
        setReg(ctx, 3, 0x6A2FA8u);
    }
    ret(ctx, info);
}
} // namespace fn_001fbb00

// ===== 0x1FBB38 TypeInfo_float (was 001fbb38_TypeInfo_float.cpp) =====
// 0x1FBB38 TypeInfo_float(): __tff, the type_info of 'float' (gcc 2): the first call builds the object at
// 0x5BFA58 {+0 name 0x6A2FB0 ("f"), +4 vtable 0x6A3028 (__builtin_type_info)}; returns 0x5BFA58.
#include "ps2x_decomp.h"
namespace fn_001fbb38 {
PS2X_DECOMP(0x1FBB38, TypeInfo_float, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t info = 0x5BFA58u;
    setReg(ctx, 4, 0x5C0000u);
    setReg(ctx, 5, info);
    if (ld32(rdram, info) == 0)
    {
        st32(rdram, info + 4u, 0x6A3028u);
        st32(rdram, info, 0x6A2FB0u);
        setReg(ctx, 3, 0x6A2FB0u);
    }
    ret(ctx, info);
}
} // namespace fn_001fbb38

// ===== 0x1FBB70 TypeInfo_unsigned_int (was 001fbb70_TypeInfo_unsigned_int.cpp) =====
// 0x1FBB70 TypeInfo_unsigned_int(): __tfUi, the type_info of 'unsigned int' (gcc 2): the first call builds the object at
// 0x5BFA60 {+0 name 0x6A2FB8 ("Ui"), +4 vtable 0x6A3028 (__builtin_type_info)}; returns 0x5BFA60.
#include "ps2x_decomp.h"
namespace fn_001fbb70 {
PS2X_DECOMP(0x1FBB70, TypeInfo_unsigned_int, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t info = 0x5BFA60u;
    setReg(ctx, 4, 0x5C0000u);
    setReg(ctx, 5, info);
    if (ld32(rdram, info) == 0)
    {
        st32(rdram, info + 4u, 0x6A3028u);
        st32(rdram, info, 0x6A2FB8u);
        setReg(ctx, 3, 0x6A2FB8u);
    }
    ret(ctx, info);
}
} // namespace fn_001fbb70

// ===== 0x1FBBA8 TypeInfo_unsigned_long (was 001fbba8_TypeInfo_unsigned_long.cpp) =====
// 0x1FBBA8 TypeInfo_unsigned_long(): __tfUl, the type_info of 'unsigned long' (gcc 2): the first call builds the object at
// 0x5BFA68 {+0 name 0x6A2FC0 ("Ul"), +4 vtable 0x6A3028 (__builtin_type_info)}; returns 0x5BFA68.
#include "ps2x_decomp.h"
namespace fn_001fbba8 {
PS2X_DECOMP(0x1FBBA8, TypeInfo_unsigned_long, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t info = 0x5BFA68u;
    setReg(ctx, 4, 0x5C0000u);
    setReg(ctx, 5, info);
    if (ld32(rdram, info) == 0)
    {
        st32(rdram, info + 4u, 0x6A3028u);
        st32(rdram, info, 0x6A2FC0u);
        setReg(ctx, 3, 0x6A2FC0u);
    }
    ret(ctx, info);
}
} // namespace fn_001fbba8

// ===== 0x1FBBE0 TypeInfo_unsigned_long_long (was 001fbbe0_TypeInfo_unsigned_long_long.cpp) =====
// 0x1FBBE0 TypeInfo_unsigned_long_long(): __tfUx, the type_info of 'unsigned long long' (gcc 2): the first call builds the object at
// 0x5BFA70 {+0 name 0x6A2FC8 ("Ux"), +4 vtable 0x6A3028 (__builtin_type_info)}; returns 0x5BFA70.
#include "ps2x_decomp.h"
namespace fn_001fbbe0 {
PS2X_DECOMP(0x1FBBE0, TypeInfo_unsigned_long_long, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t info = 0x5BFA70u;
    setReg(ctx, 4, 0x5C0000u);
    setReg(ctx, 5, info);
    if (ld32(rdram, info) == 0)
    {
        st32(rdram, info + 4u, 0x6A3028u);
        st32(rdram, info, 0x6A2FC8u);
        setReg(ctx, 3, 0x6A2FC8u);
    }
    ret(ctx, info);
}
} // namespace fn_001fbbe0

// ===== 0x1FBC18 TypeInfo_unsigned_short (was 001fbc18_TypeInfo_unsigned_short.cpp) =====
// 0x1FBC18 TypeInfo_unsigned_short(): __tfUs, the type_info of 'unsigned short' (gcc 2): the first call builds the object at
// 0x5BFA78 {+0 name 0x6A2FD0 ("Us"), +4 vtable 0x6A3028 (__builtin_type_info)}; returns 0x5BFA78.
#include "ps2x_decomp.h"
namespace fn_001fbc18 {
PS2X_DECOMP(0x1FBC18, TypeInfo_unsigned_short, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t info = 0x5BFA78u;
    setReg(ctx, 4, 0x5C0000u);
    setReg(ctx, 5, info);
    if (ld32(rdram, info) == 0)
    {
        st32(rdram, info + 4u, 0x6A3028u);
        st32(rdram, info, 0x6A2FD0u);
        setReg(ctx, 3, 0x6A2FD0u);
    }
    ret(ctx, info);
}
} // namespace fn_001fbc18

// ===== 0x1FBC50 TypeInfo_unsigned_char (was 001fbc50_TypeInfo_unsigned_char.cpp) =====
// 0x1FBC50 TypeInfo_unsigned_char(): __tfUc, the type_info of 'unsigned char' (gcc 2): the first call builds the object at
// 0x5BFA80 {+0 name 0x6A2FD8 ("Uc"), +4 vtable 0x6A3028 (__builtin_type_info)}; returns 0x5BFA80.
#include "ps2x_decomp.h"
namespace fn_001fbc50 {
PS2X_DECOMP(0x1FBC50, TypeInfo_unsigned_char, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t info = 0x5BFA80u;
    setReg(ctx, 4, 0x5C0000u);
    setReg(ctx, 5, info);
    if (ld32(rdram, info) == 0)
    {
        st32(rdram, info + 4u, 0x6A3028u);
        st32(rdram, info, 0x6A2FD8u);
        setReg(ctx, 3, 0x6A2FD8u);
    }
    ret(ctx, info);
}
} // namespace fn_001fbc50

// ===== 0x1FBC88 TypeInfo_signed_char (was 001fbc88_TypeInfo_signed_char.cpp) =====
// 0x1FBC88 TypeInfo_signed_char(): __tfSc, the type_info of 'signed char' (gcc 2): the first call builds the object at
// 0x5BFA88 {+0 name 0x6A2FE0 ("Sc"), +4 vtable 0x6A3028 (__builtin_type_info)}; returns 0x5BFA88.
#include "ps2x_decomp.h"
namespace fn_001fbc88 {
PS2X_DECOMP(0x1FBC88, TypeInfo_signed_char, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t info = 0x5BFA88u;
    setReg(ctx, 4, 0x5C0000u);
    setReg(ctx, 5, info);
    if (ld32(rdram, info) == 0)
    {
        st32(rdram, info + 4u, 0x6A3028u);
        st32(rdram, info, 0x6A2FE0u);
        setReg(ctx, 3, 0x6A2FE0u);
    }
    ret(ctx, info);
}
} // namespace fn_001fbc88

// ===== 0x1FBCC0 TypeInfoOf_array_type_info (was 001fbcc0_TypeInfoOf_array_type_info.cpp) =====
// 0x1FBCC0 TypeInfoOf_array_type_info(): the type_info of class array_type_info (gcc 2 __tf function): the first call (word at 0x735500
// still 0) makes sure the base class's one exists (0x1FB210, type_info) and builds 0x735500 with 0x1FAC18(node, name
// 0x6A3058, base info 0x6B4150). Returns 0x735500.
#include "ps2x_decomp.h"
namespace fn_001fbcc0 {
PS2X_DECOMP(0x1FBCC0, TypeInfoOf_array_type_info, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t info = 0x735500u;
    setReg(ctx, 3, 0x730000u);
    if (ld32(rdram, info) == 0)
    {
        call(rdram, ctx, runtime, 0x1FB210u);
        call(rdram, ctx, runtime, 0x1FAC18u, {info, 0x6A3058u, 0x6B4150u});
    }
    ret(ctx, info);
}
} // namespace fn_001fbcc0

// ===== 0x1FBD10 TypeInfoDtor_1FBD10 (was 001fbd10_TypeInfoDtor_1FBD10.cpp) =====
// 0x1FBD10 TypeInfoDtor_1FBD10(obj, flags): destructor of a type_info subclass: passes straight on to type_info's
// (0x1FAB80, which resets the vtable and frees obj when bit 0 of flags is set).
#include "ps2x_decomp.h"
namespace fn_001fbd10 {
PS2X_DECOMP(0x1FBD10, TypeInfoDtor_1FBD10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FAB80u);
    retVoid(ctx);
}
} // namespace fn_001fbd10

// ===== 0x1FBD30 TypeInfoOf_ptmd_type_info (was 001fbd30_TypeInfoOf_ptmd_type_info.cpp) =====
// 0x1FBD30 TypeInfoOf_ptmd_type_info(): the type_info of class ptmd_type_info (gcc 2 __tf function): the first call (word at 0x735510
// still 0) makes sure the base class's one exists (0x1FB210, type_info) and builds 0x735510 with 0x1FAC18(node, name
// 0x6A3070, base info 0x6B4150). Returns 0x735510.
#include "ps2x_decomp.h"
namespace fn_001fbd30 {
PS2X_DECOMP(0x1FBD30, TypeInfoOf_ptmd_type_info, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t info = 0x735510u;
    setReg(ctx, 3, 0x730000u);
    if (ld32(rdram, info) == 0)
    {
        call(rdram, ctx, runtime, 0x1FB210u);
        call(rdram, ctx, runtime, 0x1FAC18u, {info, 0x6A3070u, 0x6B4150u});
    }
    ret(ctx, info);
}
} // namespace fn_001fbd30

// ===== 0x1FBD80 TypeInfoDtor_1FBD80 (was 001fbd80_TypeInfoDtor_1FBD80.cpp) =====
// 0x1FBD80 TypeInfoDtor_1FBD80(obj, flags): destructor of a type_info subclass: passes straight on to type_info's
// (0x1FAB80, which resets the vtable and frees obj when bit 0 of flags is set).
#include "ps2x_decomp.h"
namespace fn_001fbd80 {
PS2X_DECOMP(0x1FBD80, TypeInfoDtor_1FBD80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FAB80u);
    retVoid(ctx);
}
} // namespace fn_001fbd80

// ===== 0x1FBDA0 TypeInfoOf_ptmf_type_info (was 001fbda0_TypeInfoOf_ptmf_type_info.cpp) =====
// 0x1FBDA0 TypeInfoOf_ptmf_type_info(): the type_info of class ptmf_type_info (gcc 2 __tf function): the first call (word at 0x735520
// still 0) makes sure the base class's one exists (0x1FB210, type_info) and builds 0x735520 with 0x1FAC18(node, name
// 0x6A3088, base info 0x6B4150). Returns 0x735520.
#include "ps2x_decomp.h"
namespace fn_001fbda0 {
PS2X_DECOMP(0x1FBDA0, TypeInfoOf_ptmf_type_info, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t info = 0x735520u;
    setReg(ctx, 3, 0x730000u);
    if (ld32(rdram, info) == 0)
    {
        call(rdram, ctx, runtime, 0x1FB210u);
        call(rdram, ctx, runtime, 0x1FAC18u, {info, 0x6A3088u, 0x6B4150u});
    }
    ret(ctx, info);
}
} // namespace fn_001fbda0

// ===== 0x1FBDF0 TypeInfoDtor_1FBDF0 (was 001fbdf0_TypeInfoDtor_1FBDF0.cpp) =====
// 0x1FBDF0 TypeInfoDtor_1FBDF0(obj, flags): destructor of a type_info subclass: passes straight on to type_info's
// (0x1FAB80, which resets the vtable and frees obj when bit 0 of flags is set).
#include "ps2x_decomp.h"
namespace fn_001fbdf0 {
PS2X_DECOMP(0x1FBDF0, TypeInfoDtor_1FBDF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FAB80u);
    retVoid(ctx);
}
} // namespace fn_001fbdf0

// ===== 0x1FBE10 TypeInfoOf_func_type_info (was 001fbe10_TypeInfoOf_func_type_info.cpp) =====
// 0x1FBE10 TypeInfoOf_func_type_info(): the type_info of class func_type_info (gcc 2 __tf function): the first call (word at 0x735530
// still 0) makes sure the base class's one exists (0x1FB210, type_info) and builds 0x735530 with 0x1FAC18(node, name
// 0x6A30A0, base info 0x6B4150). Returns 0x735530.
#include "ps2x_decomp.h"
namespace fn_001fbe10 {
PS2X_DECOMP(0x1FBE10, TypeInfoOf_func_type_info, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t info = 0x735530u;
    setReg(ctx, 3, 0x730000u);
    if (ld32(rdram, info) == 0)
    {
        call(rdram, ctx, runtime, 0x1FB210u);
        call(rdram, ctx, runtime, 0x1FAC18u, {info, 0x6A30A0u, 0x6B4150u});
    }
    ret(ctx, info);
}
} // namespace fn_001fbe10

// ===== 0x1FBE60 TypeInfoDtor_1FBE60 (was 001fbe60_TypeInfoDtor_1FBE60.cpp) =====
// 0x1FBE60 TypeInfoDtor_1FBE60(obj, flags): destructor of a type_info subclass: passes straight on to type_info's
// (0x1FAB80, which resets the vtable and frees obj when bit 0 of flags is set).
#include "ps2x_decomp.h"
namespace fn_001fbe60 {
PS2X_DECOMP(0x1FBE60, TypeInfoDtor_1FBE60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FAB80u);
    retVoid(ctx);
}
} // namespace fn_001fbe60

// ===== 0x1FBE80 TypeInfoOf_builtin_type_info (was 001fbe80_TypeInfoOf_builtin_type_info.cpp) =====
// 0x1FBE80 TypeInfoOf_builtin_type_info(): the type_info of class builtin_type_info (gcc 2 __tf function): the first call (word at 0x735540
// still 0) makes sure the base class's one exists (0x1FB210, type_info) and builds 0x735540 with 0x1FAC18(node, name
// 0x6A30B8, base info 0x6B4150). Returns 0x735540.
#include "ps2x_decomp.h"
namespace fn_001fbe80 {
PS2X_DECOMP(0x1FBE80, TypeInfoOf_builtin_type_info, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t info = 0x735540u;
    setReg(ctx, 3, 0x730000u);
    if (ld32(rdram, info) == 0)
    {
        call(rdram, ctx, runtime, 0x1FB210u);
        call(rdram, ctx, runtime, 0x1FAC18u, {info, 0x6A30B8u, 0x6B4150u});
    }
    ret(ctx, info);
}
} // namespace fn_001fbe80

// ===== 0x1FBED0 TypeInfoDtor_1FBED0 (was 001fbed0_TypeInfoDtor_1FBED0.cpp) =====
// 0x1FBED0 TypeInfoDtor_1FBED0(obj, flags): destructor of a type_info subclass: passes straight on to type_info's
// (0x1FAB80, which resets the vtable and frees obj when bit 0 of flags is set).
#include "ps2x_decomp.h"
namespace fn_001fbed0 {
PS2X_DECOMP(0x1FBED0, TypeInfoDtor_1FBED0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FAB80u);
    retVoid(ctx);
}
} // namespace fn_001fbed0

// ===== 0x1FBEF0 TypeInfoOf_attr_type_info (was 001fbef0_TypeInfoOf_attr_type_info.cpp) =====
// 0x1FBEF0 TypeInfoOf_attr_type_info(): the type_info of class attr_type_info (gcc 2 __tf function): the first call (word at 0x735550
// still 0) makes sure the base class's one exists (0x1FB210, type_info) and builds 0x735550 with 0x1FAC18(node, name
// 0x6A30D0, base info 0x6B4150). Returns 0x735550.
#include "ps2x_decomp.h"
namespace fn_001fbef0 {
PS2X_DECOMP(0x1FBEF0, TypeInfoOf_attr_type_info, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t info = 0x735550u;
    setReg(ctx, 3, 0x730000u);
    if (ld32(rdram, info) == 0)
    {
        call(rdram, ctx, runtime, 0x1FB210u);
        call(rdram, ctx, runtime, 0x1FAC18u, {info, 0x6A30D0u, 0x6B4150u});
    }
    ret(ctx, info);
}
} // namespace fn_001fbef0

// ===== 0x1FBF40 TypeInfoDtor_1FBF40 (was 001fbf40_TypeInfoDtor_1FBF40.cpp) =====
// 0x1FBF40 TypeInfoDtor_1FBF40(obj, flags): destructor of a type_info subclass: passes straight on to type_info's
// (0x1FAB80, which resets the vtable and frees obj when bit 0 of flags is set).
#include "ps2x_decomp.h"
namespace fn_001fbf40 {
PS2X_DECOMP(0x1FBF40, TypeInfoDtor_1FBF40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FAB80u);
    retVoid(ctx);
}
} // namespace fn_001fbf40

// ===== 0x1FBF60 TypeInfoOf_pointer_type_info (was 001fbf60_TypeInfoOf_pointer_type_info.cpp) =====
// 0x1FBF60 TypeInfoOf_pointer_type_info(): the type_info of class pointer_type_info (gcc 2 __tf function): the first call (word at 0x735560
// still 0) makes sure the base class's one exists (0x1FB210, type_info) and builds 0x735560 with 0x1FAC18(node, name
// 0x6A30E8, base info 0x6B4150). Returns 0x735560.
#include "ps2x_decomp.h"
namespace fn_001fbf60 {
PS2X_DECOMP(0x1FBF60, TypeInfoOf_pointer_type_info, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t info = 0x735560u;
    setReg(ctx, 3, 0x730000u);
    if (ld32(rdram, info) == 0)
    {
        call(rdram, ctx, runtime, 0x1FB210u);
        call(rdram, ctx, runtime, 0x1FAC18u, {info, 0x6A30E8u, 0x6B4150u});
    }
    ret(ctx, info);
}
} // namespace fn_001fbf60

// ===== 0x1FBFB0 TypeInfoDtor_1FBFB0 (was 001fbfb0_TypeInfoDtor_1FBFB0.cpp) =====
// 0x1FBFB0 TypeInfoDtor_1FBFB0(obj, flags): destructor of a type_info subclass: passes straight on to type_info's
// (0x1FAB80, which resets the vtable and frees obj when bit 0 of flags is set).
#include "ps2x_decomp.h"
namespace fn_001fbfb0 {
PS2X_DECOMP(0x1FBFB0, TypeInfoDtor_1FBFB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FAB80u);
    retVoid(ctx);
}
} // namespace fn_001fbfb0

// ===== 0x1FBFD0 ReadChunk1FC640Delete (was 001fbfd0_ReadChunk1FC640Delete.cpp) =====
// 0x1FBFD0 ReadChunk1FC640Delete(obj, stream): buf = 0x2023C0(word obj+4, 2) (allocate), 0x24D518(stream, buf,
// word obj+4) (read), 0x1FC640(&ref, buf) (ref on the stack); item = 0x204D00(&ref); when item is not 0, its
// virtual deleting destructor (vtable at item+0x30, entry +8: {delta (int16), function at +0xC}) runs with
// (item + delta, 3). Then operator delete(buf) (0x2022E0).
#include "ps2x_decomp.h"
namespace fn_001fbfd0 {
PS2X_DECOMP(0x1FBFD0, ReadChunk1FC640Delete, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t obj = arg(ctx, 0), stream = arg(ctx, 1);
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16); // s2
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t ref = frame.at(0);
    const uint32_t buffer = call(rdram, ctx, runtime, 0x2023C0u, {g.ld32(obj + 4u), 2u});
    call(rdram, ctx, runtime, 0x24D518u, {stream, buffer, g.ld32(obj + 4u)});
    call(rdram, ctx, runtime, 0x1FC640u, {ref, buffer});
    const uint32_t item = call(rdram, ctx, runtime, 0x204D00u, {ref});
    setReg(ctx, 6, item);
    setReg(ctx, 5, 3); // a1 = 3 even when there is no item (seen by the free below)
    if (item != 0)
    {
        const uint32_t vtable = g.ld32(item + 0x30u);
        const int16_t delta = static_cast<int16_t>(g.ld16(vtable + 0x8u));
        const uint32_t fn = g.ld32(vtable + 0xCu);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {item + static_cast<uint32_t>(static_cast<int32_t>(delta)), 3u});
    }
    call(rdram, ctx, runtime, 0x2022E0u, {buffer});
    retVoid(ctx);
}
} // namespace fn_001fbfd0

// ===== 0x1FC060 Call1FF298_701A78 (was 001fc060_Call1FF298_701A78.cpp) =====
// 0x1FC060 Call1FF298_701A78(): 0x1FF298(0x701A78).
#include "ps2x_decomp.h"
namespace fn_001fc060 {
PS2X_DECOMP(0x1FC060, Call1FF298_701A78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FF298u, {0x701A78u});
    retVoid(ctx);
}
} // namespace fn_001fc060

// ===== 0x1FC080 ReadChunk1FC640Apply (was 001fc080_ReadChunk1FC640Apply.cpp) =====
// 0x1FC080 ReadChunk1FC640Apply(obj, stream): buf = 0x2023C0(word obj+4, 2) (allocate), 0x24D518(stream, buf,
// word obj+4) (read), 0x1FC260(buf), 0x1FC640(&ref, buf) (ref on the stack); item = 0x204D00(&ref); when item is
// not 0, its virtual function (vtable at item+0x30, entry +0x18: {delta (int16), function at +0x1C}) runs with
// (item + delta, buf). Then operator delete(buf) (0x2022E0).
#include "ps2x_decomp.h"
namespace fn_001fc080 {
PS2X_DECOMP(0x1FC080, ReadChunk1FC640Apply, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t obj = arg(ctx, 0), stream = arg(ctx, 1);
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16); // s2
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t ref = frame.at(0);
    const uint32_t buffer = call(rdram, ctx, runtime, 0x2023C0u, {g.ld32(obj + 4u), 2u});
    call(rdram, ctx, runtime, 0x24D518u, {stream, buffer, g.ld32(obj + 4u)});
    call(rdram, ctx, runtime, 0x1FC260u, {buffer});
    call(rdram, ctx, runtime, 0x1FC640u, {ref, buffer});
    const uint32_t item = call(rdram, ctx, runtime, 0x204D00u, {ref});
    setReg(ctx, 6, item);
    setReg(ctx, 5, buffer); // a1 = buffer even when there is no item (seen by the free below)
    if (item != 0)
    {
        const uint32_t vtable = g.ld32(item + 0x30u);
        const int16_t delta = static_cast<int16_t>(g.ld16(vtable + 0x18u));
        const uint32_t fn = g.ld32(vtable + 0x1Cu);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {item + static_cast<uint32_t>(static_cast<int32_t>(delta)), buffer});
    }
    call(rdram, ctx, runtime, 0x2022E0u, {buffer});
    retVoid(ctx);
}
} // namespace fn_001fc080

// ===== 0x1FC118 LoadAndApply1FC738 (was 001fc118_LoadAndApply1FC738.cpp) =====
// 0x1FC118 LoadAndApply1FC738(obj, stream): buf = 0x2023C0(word obj+4, 2) (allocate), 0x24D518(stream, buf, word
// obj+4) (read), 0x1FC260(buf+4), 0x1FC738(buf+4, stream), then operator delete(buf) (0x2022E0).
#include "ps2x_decomp.h"
namespace fn_001fc118 {
PS2X_DECOMP(0x1FC118, LoadAndApply1FC738, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t obj = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t buffer = call(rdram, ctx, runtime, 0x2023C0u, {g.ld32(obj + 4u), 2u});
    call(rdram, ctx, runtime, 0x24D518u, {stream, buffer, g.ld32(obj + 4u)});
    call(rdram, ctx, runtime, 0x1FC260u, {buffer + 4u});
    call(rdram, ctx, runtime, 0x1FC738u, {buffer + 4u, stream});
    call(rdram, ctx, runtime, 0x2022E0u, {buffer});
    retVoid(ctx);
}
} // namespace fn_001fc118

// ===== 0x1FC190 ReadTwoWords (was 001fc190_ReadTwoWords.cpp) =====
// 0x1FC190 ReadTwoWords(unused, stream): 0x24D518(stream, &a, 4) then 0x24D518(stream, &b, 4) into two stack words
// (b set to 0 first); the words are dropped. Returns what the second call returns.
#include "ps2x_decomp.h"
namespace fn_001fc190 {
PS2X_DECOMP(0x1FC190, ReadTwoWords, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const uint32_t stream = arg(ctx, 1);
    Frame frame(ctx, 0x30);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    st32(rdram, frame.at(4), 0);
    call(rdram, ctx, runtime, 0x24D518u, {stream, frame.at(0), 4u});
    call(rdram, ctx, runtime, 0x24D518u, {stream, frame.at(0) | 4u, 4u});
    retVoid(ctx);
}
} // namespace fn_001fc190

// ===== 0x1FC1D8 RegisterChunkReaders (was 001fc1d8_RegisterChunkReaders.cpp) =====
// 0x1FC1D8 RegisterChunkReaders(): 0x200148(id, reader) for 0x704 -> 0x1FC118, 0x705 -> 0x1FC080,
// 0x70D -> 0x1FBFD0, 0x70E -> 0x1FC060, 0x71A -> 0x1FC190 and 0x71B -> 0x1FC118.
#include "ps2x_decomp.h"
namespace fn_001fc1d8 {
PS2X_DECOMP(0x1FC1D8, RegisterChunkReaders, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    static const uint32_t kReaders[][2] = {
        {0x704u, 0x1FC118u}, {0x705u, 0x1FC080u}, {0x70Du, 0x1FBFD0u},
        {0x70Eu, 0x1FC060u}, {0x71Au, 0x1FC190u}, {0x71Bu, 0x1FC118u},
    };
    for (const auto &reader : kReaders)
        call(rdram, ctx, runtime, 0x200148u, {reader[0], reader[1]});
    retVoid(ctx);
}
} // namespace fn_001fc1d8

// ===== 0x1FC260 IndexChunkNames (was 001fc260_IndexChunkNames.cpp) =====
// 0x1FC260 IndexChunkNames(data): walks the chunks of data from the iterator 0x1FC6F0(&it, data) makes (chunks
// {+0 size, +4 type, +8 name}, ending at a 0 size). Every 0x80000000 chunk gets its name replaced by the interned
// one (0x1FCA90) and the previous such chunk's +0xC set to the distance to it; the last one's +0xC gets the
// distance to the end. Returns that last distance, or the end when there was no such chunk.
#include "ps2x_decomp.h"
namespace fn_001fc260 {
PS2X_DECOMP(0x1FC260, IndexChunkNames, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTagged = 0x80000000u;
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16); // s2
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t it = frame.at(0x0);
    call(rdram, ctx, runtime, 0x1FC6F0u, {it, arg(ctx, 0)});
    uint32_t prev = 0;
    while (g.ld32(ld32(rdram, it)) != 0)
    {
        const uint32_t chunk = ld32(rdram, it);
        const uint32_t type = g.ld32(chunk + 0x4u);
        if (type == kTagged)
        {
            if (prev != 0)
                g.st32(prev + 0xCu, chunk - prev);
            const uint32_t name = call(rdram, ctx, runtime, 0x1FCA90u, {chunk + 0x8u, chunk});
            g.st32(chunk + 0x8u, name); // (the game kept chunk from before the call)
            prev = ld32(rdram, it);
        }
        const uint32_t cur = ld32(rdram, it);
        st32(rdram, it, cur + g.ld32(cur));
    }
    const uint32_t end = ld32(rdram, it);
    if (prev != 0)
    {
        g.st32(prev + 0xCu, end - prev);
        ret(ctx, end - prev);
        return;
    }
    ret(ctx, end);
}
} // namespace fn_001fc260

// ===== 0x1FC320 SkipToNextChunk (was 001fc320_SkipToNextChunk.cpp) =====
// 0x1FC320 SkipToNextChunk(it, found): it {+0 current chunk, +4 wanted id}; chunks {+0 size, +4 type, +8 id,
// +0xC header size} end at a 0 size. Steps over chunks: 0x20000000 / 0x40000000 by size; 0x80000000 by size when
// its id is the wanted one (found = 1), else by its header size (found = 0); any other type stops the walk once
// found is set, else is stepped over by size. Returns the current chunk (or, when stopped, the game's last compare:
// 1 for types above 0x40000000, else 0).
#include "ps2x_decomp.h"
namespace fn_001fc320 {
PS2X_DECOMP(0x1FC320, SkipToNextChunk, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t it = arg(ctx, 0);
    uint32_t found = arg(ctx, 1);
    constexpr uint32_t kGroup = 0x20000000u, kList = 0x40000000u, kTagged = 0x80000000u;
    while (g.ld32(g.ld32(it)) != 0)
    {
        const uint32_t chunk = g.ld32(it);
        const uint32_t type = g.ld32(chunk + 0x4u);
        uint32_t step = g.ld32(chunk);
        if (type == kTagged)
        {
            if (g.ld32(it + 0x4u) == g.ld32(chunk + 0x8u))
                found = 1;
            else
            {
                found = 0;
                step = g.ld32(chunk + 0xCu);
            }
        }
        else if (type != kGroup && type != kList && found != 0)
        {
            setReg(ctx, 5, found);
            ret(ctx, type > kList ? 1u : 0u);
            return;
        }
        g.st32(it, chunk + step);
    }
    setReg(ctx, 5, found);
    ret(ctx, g.ld32(it));
}
} // namespace fn_001fc320

// ===== 0x1FC3C8 DuplicateChunks (was 001fc3c8_DuplicateChunks.cpp) =====
// 0x1FC3C8 DuplicateChunks(data): measures a chain of chunks {size, type, ..., header size at +0xC} ending in a 0
// word (a chunk of type 0x80000000 is stepped over by its header size, any other by its size), allocates that
// length + 4 with the RenderWare engine's malloc (word 0x730FC8 + 0x108, hint 0x40000) and copies the data there
// (0x1D7F70 = memcpy). Returns the copy.
#include "ps2x_decomp.h"
namespace fn_001fc3c8 {
PS2X_DECOMP(0x1FC3C8, DuplicateChunks, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t data = arg(ctx, 0);
    constexpr uint32_t kEngine = 0x730FC8u;
    uint32_t chunk = data;
    while (g.ld32(chunk) != 0)
        chunk += g.ld32(chunk + 4u) == 0x80000000u ? g.ld32(chunk + 0xCu) : g.ld32(chunk);
    const uint32_t length = chunk - data + 4u;
    const uint32_t copy = call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {length, 0x40000u});
    call(rdram, ctx, runtime, 0x1D7F70u, {copy, data, length});
    ret(ctx, copy);
}
} // namespace fn_001fc3c8

// ===== 0x1FC470 DestroyDictionary_1FC470 (was 001fc470_DestroyDictionary_1FC470.cpp) =====
// 0x1FC470 DestroyDictionary(obj, flags): destructor. obj +0x30 gets the base vtable 0x6A32D0, Release1FE170AndNext_
// 204CC0(obj) runs and the name (+0xC) is freed. Every item in the list at +0x10 ({+0 count, +4 first, +8 last},
// nodes {+0 item, +4 next, +8 prev}) loses one reference (item +0x54), the list's nodes are unlinked and freed one by
// one, the list gets its vtable 0x68F7A8 (+0x1C) and is emptied again the same way. With flags bit 0 the object
// itself is freed. Returns what the game leaves in v0.
#include "ps2x_decomp.h"
namespace fn_001fc470 {
PS2X_DECOMP(0x1FC470, DestroyDictionary, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    g.st32(obj + 0x30u, 0x6A32D0u);
    call(rdram, ctx, runtime, 0x204CC0u, {obj});                // Release1FE170AndNext_204CC0
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0xCu)}); // OperatorDelete
    const uint32_t list = obj + 0x10u;
    for (uint32_t node = g.ld32(obj + 0x14u); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t item = g.ld32(node);
        g.st32(item + 0x54u, g.ld32(item + 0x54u) - 1u);
    }

    uint32_t v0 = 0;
    const auto empty = [&] {
        while ((v0 = g.ld32(list + 4u)) != 0)
        {
            const uint32_t node = g.ld32(list + 4u);
            const uint32_t prev = g.ld32(node + 8u), next = g.ld32(node + 4u);
            if (prev == 0)
                g.st32(list + 4u, next);
            else
                g.st32(prev + 4u, next);
            const uint32_t next2 = g.ld32(node + 4u), prev2 = g.ld32(node + 8u);
            if (next2 == 0)
                g.st32(list + 8u, prev2);
            else
                g.st32(next2 + 8u, prev2);
            call(rdram, ctx, runtime, 0x2022E0u, {node}); // OperatorDelete
            g.st32(list, g.ld32(list) - 1u);
        }
    };
    empty();
    g.st32(list + 0xCu, 0x68F7A8u);
    v0 = 0x68F7A8u;
    if (g.ld32(list + 4u) != 0)
        empty();
    if ((flags & 1u) != 0)
        v0 = call(rdram, ctx, runtime, 0x2022E0u, {obj}); // OperatorDelete
    ret(ctx, v0);
}
} // namespace fn_001fc470

// ===== 0x1FC5E0 DoNothing_1FC5E0 (was 001fc5e0_DoNothing_1FC5E0.cpp) =====
// 0x1FC5E0 DoNothing_1FC5E0(): returns straight away.
#include "ps2x_decomp.h"
namespace fn_001fc5e0 {
PS2X_DECOMP(0x1FC5E0, DoNothing_1FC5E0, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    ps2x_decomp::retVoid(ctx);
}
} // namespace fn_001fc5e0

// ===== 0x1FC5E8 DoNothing_1FC5E8 (was 001fc5e8_DoNothing_1FC5E8.cpp) =====
// 0x1FC5E8 DoNothing_1FC5E8(): returns straight away.
#include "ps2x_decomp.h"
namespace fn_001fc5e8 {
PS2X_DECOMP(0x1FC5E8, DoNothing_1FC5E8, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    ps2x_decomp::retVoid(ctx);
}
} // namespace fn_001fc5e8

// ===== 0x1FC5F0 ClearOutPair (was 001fc5f0_ClearOutPair.cpp) =====
// 0x1FC5F0 ClearOutPair(a, b, outA, outB): *outA = 0, *outB = 0; returns 0.
#include "ps2x_decomp.h"
namespace fn_001fc5f0 {
PS2X_DECOMP(0x1FC5F0, ClearOutPair, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 2), 0);
    st32(rdram, arg(ctx, 3), 0);
    ret(ctx, 0);
}
} // namespace fn_001fc5f0

// ===== 0x1FC600 ClearOut (was 001fc600_ClearOut.cpp) =====
// 0x1FC600 ClearOut(a, out): *out = 0; returns 0.
#include "ps2x_decomp.h"
namespace fn_001fc600 {
PS2X_DECOMP(0x1FC600, ClearOut, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 1), 0);
    ret(ctx, 0);
}
} // namespace fn_001fc600

// ===== 0x1FC620 SetWord8_1FC620 (was 001fc620_SetWord8_1FC620.cpp) =====
// 0x1FC620 SetWord8_1FC620(obj, v): obj+8 = v.
#include "ps2x_decomp.h"
namespace fn_001fc620 {
PS2X_DECOMP(0x1FC620, SetWord8_1FC620, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 8u, arg(ctx, 1));
    retVoid(ctx);
}
} // namespace fn_001fc620

// ===== 0x1FC640 FindTag40000000 (was 001fc640_FindTag40000000.cpp) =====
// 0x1FC640 FindTag40000000(out, x): walks the records that 0x1FC6F0(&it, x) starts on the stack (next = it +
// it->size) until one has the tag 0x40000000 at +4 (the walk goes one record past it); copies that record's 16
// bytes at +8 to out. Returns out. (0x50-byte frame: the 16 bytes at +0, it at +0x10, return address +0x20, s1 +0x30,
// s0 +0x40.)
#include "ps2x_decomp.h"
namespace fn_001fc640 {
PS2X_DECOMP(0x1FC640, FindTag40000000, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t out = reg64(ctx, 4);
    Frame f(ctx, 0x50);
    auto save128 = [&](uint32_t at, int r) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[r], 16);
        g.st64(at, q[0]);
        g.st64(at + 8u, q[1]);
    };
    save128(f.at(0x30), 17);
    save128(f.at(0x40), 16);
    g.st64(f.at(0x20), reg64(ctx, 31));
    const uint32_t it = f.at(0x10);
    setReg(ctx, 4, it);
    call(rdram, ctx, runtime, 0x1FC6F0u);
    bool found = false;
    do
    {
        const uint32_t v1 = g.ld32(it);
        if (g.ld32(v1 + 4u) == 0x40000000u)
        {
            uint8_t b[16];
            for (uint32_t i = 0; i < 16; ++i)
                b[i] = g.ld8(v1 + 8u + i);
            for (uint32_t i = 0; i < 16; ++i)
                g.st8(f.at(0) + i, b[i]);
            found = true;
        }
        const uint32_t p = g.ld32(it);
        g.st32(it, p + g.ld32(p));
    } while (!found);
    uint8_t b[16];
    for (uint32_t i = 0; i < 16; ++i)
        b[i] = g.ld8(f.at(0) + i);
    for (uint32_t i = 0; i < 16; ++i)
        g.st8(static_cast<uint32_t>(out) + i, b[i]);
    setReg64(ctx, 2, out);
    retVoid(ctx);
}
} // namespace fn_001fc640

// ===== 0x1FC6F0 SetWord_RetObj (was 001fc6f0_SetWord_RetObj.cpp) =====
// 0x1FC6F0 SetWord_RetObj(obj, value): *obj = value; returns obj.
#include "ps2x_decomp.h"
namespace fn_001fc6f0 {
PS2X_DECOMP(0x1FC6F0, SetWord_RetObj, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj, value);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_001fc6f0

// ===== 0x1FC700 InitPair_1FC320 (was 001fc700_InitPair_1FC320.cpp) =====
// 0x1FC700 InitPair_1FC320(obj, a, b): obj[0] = a, obj[1] = b, 0x1FC320(obj, 0); returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001fc700 {
PS2X_DECOMP(0x1FC700, InitPair_1FC320, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    g.st32(arg(ctx, 0), arg(ctx, 1));
    g.st32(arg(ctx, 0) + 4u, arg(ctx, 2));
    setReg(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x1FC320u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001fc700

// ===== 0x1FC738 ReadTaggedChunk_1FC738 (was 001fc738_ReadTaggedChunk_1FC738.cpp) =====
// 0x1FC738 ReadTaggedChunk(stream, owner): walks the stream's chunk records from the start (SetWord_RetObj(&at,
// stream); record {+0 size, +4 tag, ...}; at += size) until the one tagged 0x40000000, whose 16 bytes at +8 are kept
// (copied to the stack twice; ReturnZero_204D00 gets the copy). Then a second reader (SetWord_RetObj(&at2, stream))
// finds the object (0x1FCE48(at2 + 8, stream)); when there is one it is registered (0x204AD8(owner, object, stream,
// copy)). Returns the object.
#include "ps2x_decomp.h"
namespace fn_001fc738 {
PS2X_DECOMP(0x1FC738, ReadTaggedChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), owner = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t copy = frame.at(0), found = frame.at(0x10), at = frame.at(0x20), at2 = frame.at(0x24);

    call(rdram, ctx, runtime, 0x1FC6F0u, {at, stream}); // SetWord_RetObj
    bool done = false;
    while (!done)
    {
        const uint32_t record = g.ld32(at);
        if (g.ld32(record + 4u) == 0x40000000u)
        {
            g.stu64(found, g.ldu64(record + 8u));
            g.stu64(found + 8u, g.ldu64(record + 0x10u));
            done = true;
        }
        const uint32_t now = g.ld32(at);
        g.st32(at, now + g.ld32(now));
    }
    g.stu64(copy, g.ldu64(found));
    g.stu64(copy + 8u, g.ldu64(found + 8u));
    setReg64(ctx, 5, g.ldu64(found + 8u));
    call(rdram, ctx, runtime, 0x204D00u, {copy}); // ReturnZero_204D00
    call(rdram, ctx, runtime, 0x1FC6F0u, {at2, stream}); // SetWord_RetObj
    const uint32_t object = call(rdram, ctx, runtime, 0x1FCE48u, {g.ld32(at2) + 8u, stream});
    if (object != 0)
        call(rdram, ctx, runtime, 0x204AD8u, {owner, object, stream, copy});
    ret(ctx, object);
}
} // namespace fn_001fc738

// ===== 0x1FC840 Release1FF460And2042F0 (was 001fc840_Release1FF460And2042F0.cpp) =====
// 0x1FC840 Release1FF460And2042F0(obj): ref = {word 0x701A90, obj} on the stack; unless ref.p is the shared empty
// one (word 0x701A70) or *ref.p is 0, 0x1FF460(&ref). Then 0x2042F0(obj).
#include "ps2x_decomp.h"
namespace fn_001fc840 {
PS2X_DECOMP(0x1FC840, Release1FF460And2042F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    Frame frame(ctx, 0x30);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t ref = frame.at(0);
    const uint32_t p = ld32(rdram, 0x701A90u);
    const uint32_t empty = ld32(rdram, 0x701A70u);
    st32(rdram, ref, p);
    st32(rdram, ref + 4u, obj);
    setReg(ctx, 5, p);
    setReg(ctx, 3, 0x700000u);
    setReg(ctx, 2, empty);
    if (p != empty)
    {
        const uint32_t first = ld32(rdram, p);
        setReg(ctx, 2, first);
        if (first != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {ref});
    }
    call(rdram, ctx, runtime, 0x2042F0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001fc840

// ===== 0x1FC8A0 AddTextureByName_1FC8A0 (was 001fc8a0_AddTextureByName_1FC8A0.cpp) =====
// 0x1FC8A0 AddTextureByName(owner, name): finds a texture by name, first in the current texture dictionary
// (Global339078_19D978, RwTexDictionaryFindNamedTexture), then in the dictionary of the owner's child named 0x6A31A0
// (FindChildByName(owner+4, ..), its +0x18). A texture found is added at the end of the owner's texture list (+0x10
// {count, first, last}; 0x202160(0xC) link {texture, next, prev}) and its ref count (+0x54) raised. Returns the
// texture's first word, or 0 when there is no name or no texture.
#include "ps2x_decomp.h"
namespace fn_001fc8a0 {
PS2X_DECOMP(0x1FC8A0, AddTextureByName, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), name = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    constexpr uint32_t kFind = 0x22AFD8u; // RwTexDictionaryFindNamedTexture

    uint32_t texture = 0;
    if (name != 0)
    {
        const uint32_t dict = call(rdram, ctx, runtime, 0x19D978u, {}); // Global339078_19D978
        if (dict != 0)
            texture = call(rdram, ctx, runtime, kFind, {dict, name});
        if (texture == 0 && g.ld32(owner + 4u) != 0)
        {
            const uint32_t child = call(rdram, ctx, runtime, 0x203DD0u, {g.ld32(owner + 4u), 0x6A31A0u}); // FindChildByName
            if (child != 0)
                texture = call(rdram, ctx, runtime, kFind, {g.ld32(child + 0x18u), name});
        }
    }
    if (texture == 0)
        return ret(ctx, 0);
    const uint32_t list = owner + 0x10u;
    const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    g.st32(link + 0u, texture);
    g.st32(link + 4u, 0);
    g.st32(link + 8u, g.ld32(list + 8u));
    if (g.ld32(list + 8u) != 0)
        g.st32(g.ld32(list + 8u) + 4u, link);
    if (g.ld32(list + 4u) == 0)
        g.st32(list + 4u, link);
    g.st32(list + 8u, link);
    g.st32(list, g.ld32(list) + 1u);
    g.st32(texture + 0x54u, g.ld32(texture + 0x54u) + 1u);
    ret(ctx, g.ld32(texture));
}
} // namespace fn_001fc8a0

// ===== 0x1FC9A8 InternString (was 001fc9a8_InternString.cpp) =====
// 0x1FC9A8 InternString(text): the interning table of 128 buckets at 0x5BFF10 (hash as in FindInternedString:
// h = (h * 7 ^ c) ^ (h >> 29) over the signed bytes): a node {next, string} whose string equals text (0x31287C =
// strcmp) gives its string; otherwise a new 8-byte node (0x2023C0(8, 2)) holding text goes first in its bucket and
// text is returned.
#include "ps2x_decomp.h"
namespace fn_001fc9a8 {
PS2X_DECOMP(0x1FC9A8, InternString, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t text = arg(ctx, 0);
    constexpr uint32_t kBuckets = 0x5BFF10u;
    uint32_t hash = 0;
    for (uint32_t p = text; g.ld8(p) != 0; ++p)
        hash = ((hash * 7u) ^ static_cast<uint32_t>(static_cast<int8_t>(g.ld8(p)))) ^ (hash >> 29);
    const uint32_t bucket = kBuckets + (hash & 0x7Fu) * 4u;
    for (uint32_t node = g.ld32(bucket); node != 0; node = g.ld32(node))
    {
        if (call(rdram, ctx, runtime, 0x31287Cu, {text, g.ld32(node + 0x4u)}) == 0)
        {
            ret(ctx, g.ld32(node + 0x4u));
            return;
        }
    }
    const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {8u, 2u});
    g.st32(node + 0x4u, text);
    g.st32(node + 0x0u, g.ld32(bucket));
    g.st32(bucket, node);
    ret(ctx, text);
}
} // namespace fn_001fc9a8

// ===== 0x1FCA90 FindInternedString (was 001fca90_FindInternedString.cpp) =====
// 0x1FCA90 FindInternedString(text): hashes text (h = (h * 7 ^ c) ^ (h >> 29) over its signed bytes) into one of
// the 128 buckets at 0x5BFF10 and walks the bucket's chain {+0 next, +4 string}, comparing with the compare
// function at 0x7310B0 (strcmp). Returns the stored string that equals text, or the empty string 0x6A32B8.
#include "ps2x_decomp.h"
namespace fn_001fca90 {
PS2X_DECOMP(0x1FCA90, FindInternedString, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t text = arg(ctx, 0);
    constexpr uint32_t kBuckets = 0x5BFF10u, kCompareFn = 0x7310B0u, kEmpty = 0x6A32B8u;
    uint32_t hash = 0;
    for (uint32_t p = text; g.ld8(p) != 0; ++p)
        hash = ((hash * 7u) ^ static_cast<uint32_t>(static_cast<int8_t>(g.ld8(p)))) ^ (hash >> 29);
    for (uint32_t node = g.ld32(kBuckets + (hash & 0x7Fu) * 4u); node != 0; node = g.ld32(node))
    {
        if (call(rdram, ctx, runtime, g.ld32(kCompareFn), {text, g.ld32(node + 0x4u)}) == 0)
        {
            ret(ctx, g.ld32(node + 0x4u));
            return;
        }
    }
    ret(ctx, kEmpty);
}
} // namespace fn_001fca90

// ===== 0x1FCB50 ResetPool_701A58 (was 001fcb50_ResetPool_701A58.cpp) =====
// 0x1FCB50 ResetPool_701A58(): pool = {+0 block, +4 count} at 0x701A58. When the count is set: 0x1FE238(pool, word block+4), then
// the block is emptied (block+8 = block, block+4 = 0, block+0xC = block; each with block read again) and the count
// cleared. Then block+0 = the list head at 0x338298 and the head = block. Returns 0x338290.
#include "ps2x_decomp.h"
namespace fn_001fcb50 {
PS2X_DECOMP(0x1FCB50, ResetPool_701A58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t pool = 0x701A58u;
    const uint32_t count = g.ld32(pool + 4u);
    setReg(ctx, 2, g.ld32(pool));
    if (count != 0)
    {
        call(rdram, ctx, runtime, 0x1FE238u, {pool, g.ld32(g.ld32(pool) + 4u)});
        uint32_t block = g.ld32(pool);
        g.st32(block + 8u, block);
        g.st32(g.ld32(pool) + 4u, 0);
        block = g.ld32(pool);
        g.st32(block + 0xCu, block);
        g.st32(pool + 4u, 0);
    }
    const uint32_t block = g.ld32(pool);
    const uint32_t head = g.ld32(0x338298u);
    g.st32(block, head);
    g.st32(0x338298u, block);
    setReg(ctx, 3, head);
    setReg(ctx, 4, block);
    ret(ctx, 0x338290u);
}
} // namespace fn_001fcb50

// ===== 0x1FCBC8 GetStatic_701A58 (was 001fcbc8_GetStatic_701A58.cpp) =====
// 0x1FCBC8 GetStatic_701A58(): the function-local static map at 0x701A58 (guard 0x701A64): the first time, its
// 0x18-byte header node comes from the free list at 0x338290+8 (or 0x1DA4D8(0x18) when that is empty) and is set
// up empty as in InitMapHeader ({+0 0, +4 0, +8 itself, +0xC itself}; map {+0 header, +4 size 0, +8 byte 0}), the
// guard is set and the destructor 0x1FCB50 is registered with atexit (0x314EB8). Returns 0x701A58.
#include "ps2x_decomp.h"
namespace fn_001fcbc8 {
PS2X_DECOMP(0x1FCBC8, GetStatic_701A58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kMap = 0x701A58u, kGuard = 0x701A64u, kNodePool = 0x338290u;
    if (g.ld32(kGuard) == 0)
    {
        uint32_t header = g.ld32(kNodePool + 0x8u);
        g.st32(kMap + 0x0u, 0);
        if (header == 0)
            header = call(rdram, ctx, runtime, 0x1DA4D8u, {0x18u});
        else
            g.st32(kNodePool + 0x8u, g.ld32(header));
        g.st32(kMap + 0x0u, header);
        g.st8(kMap + 0x8u, 0);
        g.st32(kMap + 0x4u, 0);
        g.st32(header + 0x0u, 0);
        g.st32(g.ld32(kMap) + 0x4u, 0);
        const uint32_t h1 = g.ld32(kMap);
        g.st32(h1 + 0x8u, h1);
        const uint32_t h2 = g.ld32(kMap);
        g.st32(h2 + 0xCu, h2);
        g.st32(kGuard, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1FCB50u, 1u});
    }
    ret(ctx, kMap);
}
} // namespace fn_001fcbc8
