// Hand-written game functions 0x10F140 to 0x114098 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x10F140 InitVtable68A2D0
//   0x10F158 Destroy_10F158
//   0x10F1C8 SetIfEmpty
//   0x10F1F0 CallOnMain3_10F1F0
//   0x10F220 CallOnMain_10F220
//   0x10F248 CallOnMain3_10F248
//   0x10F280 CallOnMain_10F280
//   0x10F2A8 CallOnMain_10F2A8
//   0x10F2D0 CallFindEntry20ByPairUnsetEx_10F2D0
//   0x10F330 FindPairFloat20
//   0x10F398 FindEntry38ByName
//   0x10F438 ReadRecords_10F438
//   0x10F518 HandleMessage_10F518
//   0x10F670 OpenSound_10F670
//   0x10F968 StaticInit_10F968
//   0x10F9F8 New10FA88_10F9F8
//   0x10FA40 StopSoundWith_10FA40
//   0x10FA88 Construct_10FA88
//   0x10FBA8 Destroy_10FBA8
//   0x10FC90 Close_10FC90
//   0x10FCF8 IsPart54Flag2Clear
//   0x10FD18 StaticConstructors_10FD18
//   0x10FD38 StaticDestructors_10FD38
//   0x10FD58 ConstructUiSounds_10FD58
//   0x1104F8 Destruct_1104F8
//   0x1109B8 ReadRecords_1109B8
//   0x110D58 OnMessage_110D58
//   0x1111D0 FileStatics_1111D0
//   0x1115E0 New10FD58_1115E0
//   0x111630 InitFileStatics_111630
//   0x111650 StaticDestructors_111650
//   0x111670 ReadRecords_111670
//   0x111800 FileStatics_111800
//   0x111838 DoNothing_111838
//   0x111840 DoNothing_111840
//   0x111848 ClearTwoOut
//   0x111858 SetFlag50_111858
//   0x111868 ClearField50_111868
//   0x111870 Return0_111870
//   0x111878 Return0_111878
//   0x111880 Return0_111880
//   0x111888 DoNothing_111888
//   0x111890 Construct_111890
//   0x111978 Destroy_111978
//   0x111A68 HandleMessage_111A68
//   0x111B08 SetField44Float48
//   0x111B18 SetFov_111B18
//   0x111B70 BuildLookAxes
//   0x111CF0 StaticConstructors_111CF0
//   0x111D10 Construct_111D10
//   0x112018 Destruct_112018
//   0x112168 Remove_112168
//   0x112310 SwitchCamera_112310
//   0x1124F8 OnCameraMessage_1124F8
//   0x112C70 ShakeTargetPoint
//   0x112E58 StepFovBlend_112E58
//   0x112FB8 GetBlendedPose
//   0x1132F0 RenderView_1132F0
//   0x113718 UpdateCamera_113718
//   0x113900 StaticInit_113900
//   0x113A78 CreateSingleton_113A78
//   0x113AB8 ResetTransform
//   0x113B28 GetFlag19COf33830C
//   0x113B48 Push_113B48
//   0x113BA8 Add_113BA8
//   0x113C58 Remove_113C58
//   0x113D00 Select_113D00
//   0x113DB8 CopyPartIfOverC8
//   0x113E48 AdvanceFade4
//   0x113EB0 StepFade_113EB0
//   0x113F90 GetCurrentField88
//   0x113FC8 RemoveByKey_113FC8
//   0x114058 StaticConstructors_114058
//   0x114078 StaticDestructors_114078
//   0x114098 BlendCameras_114098

// ===== 0x10F140 InitVtable68A2D0 (was 0010f140_InitVtable68A2D0.cpp) =====
// 0x10F140 InitVtable68A2D0(obj): +0 = 0 and +4 = 0x68A2D0 (looks like a C++ object's table of methods); returns obj.
#include "ps2x_decomp.h"
namespace fn_0010f140 {
PS2X_DECOMP(0x10F140, InitVtable68A2D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0, 0);
    g.st32(obj + 4, 0x68A2D0u);
    ret(ctx, obj);
}
} // namespace fn_0010f140

// ===== 0x10F158 Destroy_10F158 (was 0010f158_Destroy_10F158.cpp) =====
// 0x10F158 Destroy_10F158(obj, flags): a destructor: obj->+4 = vtable 0x68A2D0, then with the manager at *0x3382F0
// func_10E528 (0x10E528)(manager, obj) and func_10C3A0 (0x10C3A0)(manager, obj), obj->+0 = 0, and when flags & 1
// frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0010f158 {
PS2X_DECOMP(0x10F158, Destroy_10F158, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 4, 0x68A2D0u);
    call(rdram, ctx, runtime, 0x10E528u, {g.ld32(0x3382F0u), obj});
    call(rdram, ctx, runtime, 0x10C3A0u, {g.ld32(0x3382F0u), obj});
    g.st32(obj, 0);
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_0010f158

// ===== 0x10F1C8 SetIfEmpty (was 0010f1c8_SetIfEmpty.cpp) =====
// 0x10F1C8 SetIfEmpty(p, value): when value is not 0 and *p is 0: *p = value and returns 1; else returns 0.
#include "ps2x_decomp.h"
namespace fn_0010f1c8 {
PS2X_DECOMP(0x10F1C8, SetIfEmpty, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    if (reg64(ctx, 5) == 0 || g.ld32(p) != 0)
        return ret(ctx, 0);
    g.st32(p, arg(ctx, 1));
    ret(ctx, 1);
}
} // namespace fn_0010f1c8

// ===== 0x10F1F0 CallOnMain3_10F1F0 (was 0010f1f0_CallOnMain3_10F1F0.cpp) =====
// 0x10F1F0 CallOnMain3_10F1F0(x, y, z): func_10C500 (0x10C500)(the object at 0x3382F0, y, x, z); returns what
// that returns
#include "ps2x_decomp.h"
namespace fn_0010f1f0 {
PS2X_DECOMP(0x10F1F0, CallOnMain3_10F1F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 4);
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 4, g.ld32(0x3382F0u));
    setReg64(ctx, 6, x);
    call(rdram, ctx, runtime, 0x10C500u);
    retVoid(ctx);
}
} // namespace fn_0010f1f0

// ===== 0x10F220 CallOnMain_10F220 (was 0010f220_CallOnMain_10F220.cpp) =====
// 0x10F220 CallOnMain_10F220(x, y): func_10C690 (0x10C690)(the object at 0x3382F0, y, x); returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_0010f220 {
PS2X_DECOMP(0x10F220, CallOnMain_10F220, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 6, reg64(ctx, 4));
    setReg(ctx, 4, g.ld32(0x3382F0u));
    call(rdram, ctx, runtime, 0x10C690u);
    retVoid(ctx);
}
} // namespace fn_0010f220

// ===== 0x10F248 CallOnMain3_10F248 (was 0010f248_CallOnMain3_10F248.cpp) =====
// 0x10F248 CallOnMain3_10F248(x, y, z): func_10C8C8 (0x10C8C8)(the object at 0x3382F0, y, x, z); returns what
// that returns
#include "ps2x_decomp.h"
namespace fn_0010f248 {
PS2X_DECOMP(0x10F248, CallOnMain3_10F248, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 4);
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 4, g.ld32(0x3382F0u));
    setReg64(ctx, 6, x);
    call(rdram, ctx, runtime, 0x10C8C8u);
    retVoid(ctx);
}
} // namespace fn_0010f248

// ===== 0x10F280 CallOnMain_10F280 (was 0010f280_CallOnMain_10F280.cpp) =====
// 0x10F280 CallOnMain_10F280(x, y): func_10CA90 (0x10CA90)(the object at 0x3382F0, y, x); returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_0010f280 {
PS2X_DECOMP(0x10F280, CallOnMain_10F280, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 6, reg64(ctx, 4));
    setReg(ctx, 4, g.ld32(0x3382F0u));
    call(rdram, ctx, runtime, 0x10CA90u);
    retVoid(ctx);
}
} // namespace fn_0010f280

// ===== 0x10F2A8 CallOnMain_10F2A8 (was 0010f2a8_CallOnMain_10F2A8.cpp) =====
// 0x10F2A8 CallOnMain_10F2A8(x, y): func_10E570 (0x10E570)(the object at 0x3382F0, y, x); returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_0010f2a8 {
PS2X_DECOMP(0x10F2A8, CallOnMain_10F2A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 6, reg64(ctx, 4));
    setReg(ctx, 4, g.ld32(0x3382F0u));
    call(rdram, ctx, runtime, 0x10E570u);
    retVoid(ctx);
}
} // namespace fn_0010f2a8

// ===== 0x10F2D0 CallFindEntry20ByPairUnsetEx_10F2D0 (was 0010f2d0_CallFindEntry20ByPairUnsetEx_10F2D0.cpp) =====
// 0x10F2D0 CallFindEntry20ByPairUnsetEx_10F2D0(value, value2): buf->+8 = value, then buf->+4 = value2, then
// buf->+0x1C (float) = 1.0f, then *buf = 0, then buf->+0xC = 0, then buf->+0x10 = 0, then buf->+0x14 (float) = 1.0f,
// then buf->+0x18 = 0, then buf->+0x20 = 0, then buf->+0x28 = 0, then buf->+0x24 = 0, then res =
// FindEntry20ByPairUnset (0x10E810)(*0x3382F0, buf), then returns res != 0 ? 1 : 0
#include "ps2x_decomp.h"
namespace fn_0010f2d0 {
PS2X_DECOMP(0x10F2D0, CallFindEntry20ByPairUnsetEx_10F2D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    const Frame frame(ctx, 0x40); // its stack frame (buffers the callees fill)
    const uint32_t t1 = g.ld32(0x3382F0u);
    g.st32(frame.at(8), value);
    g.st32(frame.at(4), value2);
    g.stf(frame.at(0x1C), 1.0f);
    g.st32(frame.at(0), 0);
    g.st32(frame.at(0xC), 0);
    g.st32(frame.at(0x10), 0);
    g.stf(frame.at(0x14), 1.0f);
    g.st32(frame.at(0x18), 0);
    g.st32(frame.at(0x20), 0);
    g.st32(frame.at(0x28), 0);
    g.st32(frame.at(0x24), 0);
    const uint32_t res = call(rdram, ctx, runtime, 0x10E810u, {t1, frame.at(0)});
    ret(ctx, res != 0 ? 1u : 0u);
}
} // namespace fn_0010f2d0

// ===== 0x10F330 FindPairFloat20 (was 0010f330_FindPairFloat20.cpp) =====
// 0x10F330 FindPairFloat20(a, b): FindEntry20ByPairUnset (0x10E810)(the word at 0x3382F0, a 0x2C-byte
// key on the stack: +4 = b, +8 = a, +0x14 = +0x1C = 1.0, the rest 0); returns what it returns, f0 = its +0x20
// (float) when that is non-zero (all 64 bits), else 0.0
#include "ps2x_decomp.h"
namespace fn_0010f330 {
PS2X_DECOMP(0x10F330, FindPairFloat20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t list = g.ld32(0x3382F0u);
    g.st32(frame.at(8), a);
    g.st32(frame.at(4), b);
    g.stf(frame.at(0x1C), 1.0f);
    g.stf(frame.at(0x14), 1.0f);
    g.st32(frame.at(0), 0);
    g.st32(frame.at(0xC), 0);
    g.st32(frame.at(0x10), 0);
    g.st32(frame.at(0x18), 0);
    g.st32(frame.at(0x20), 0);
    g.st32(frame.at(0x28), 0);
    g.st32(frame.at(0x24), 0);
    const uint32_t found = call(rdram, ctx, runtime, 0x10E810u, {list, frame.at(0)});
    ctx->f[0] = reg64(ctx, 2) != 0 ? g.ldf(found + 0x20) : 0.0f;
    retVoid(ctx);
}
} // namespace fn_0010f330

// ===== 0x10F398 FindEntry38ByName (was 0010f398_FindEntry38ByName.cpp) =====
// 0x10F398 FindEntry38ByName(obj, key): tab = *obj; 0 for no tab, no key (all 64 bits) or tab->+0 <= 0;
// else the first entry e = tab->+4 + i * 0x38 (i below tab->+0, signed; tab re-read after each call) whose
// 0x317258(key, *e) is 0 (all 64 bits), else 0
#include "ps2x_decomp.h"
namespace fn_0010f398 {
PS2X_DECOMP(0x10F398, FindEntry38ByName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), key = arg(ctx, 1);
    uint32_t tab = g.ld32(obj);
    if (tab == 0 || reg64(ctx, 5) == 0 || static_cast<int32_t>(g.ld32(tab)) <= 0)
    {
        ret(ctx, 0);
        return;
    }
    for (uint32_t i = 0, off = 0;; ++i, off += 0x38)
    {
        call(rdram, ctx, runtime, 0x317258u, {key, g.ld32(g.ld32(tab + 4) + off)});
        tab = g.ld32(obj);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, g.ld32(tab + 4) + off);
            return;
        }
        if (static_cast<int32_t>(i + 1) >= static_cast<int32_t>(g.ld32(tab)))
            break;
    }
    ret(ctx, 0);
}
} // namespace fn_0010f398

// ===== 0x10F438 ReadRecords_10F438 (was 0010f438_ReadRecords_10F438.cpp) =====
// 0x10F438 ReadRecords_10F438(obj, x): the base call func_13BF68 (0x13BF68)(obj, x), then func_1FC700
// (0x1FC700)(&cursor, x, *0x6B4378) finds x's records; for each record r (until one with r->+0 = 0; the next is r +
// r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)): records of kind 2, 1, 0 set +0x48, +0x4C, +0x50 to func_206D58
// (0x206D58)(r + 8, 0)
#include "ps2x_decomp.h"
namespace fn_0010f438 {
PS2X_DECOMP(0x10F438, ReadRecords_10F438, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4378u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            const uint32_t kind = g.ld32(r + 4);
            if (kind == 0 || kind == 1 || kind == 2)
            {
                const uint32_t at = kind == 2 ? 0x48u : kind == 1 ? 0x4Cu : 0x50u;
                g.st32(obj + at, call(rdram, ctx, runtime, 0x206D58u, {r + 8, 0}));
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_0010f438

// ===== 0x10F518 HandleMessage_10F518 (was 0010f518_HandleMessage_10F518.cpp) =====
// 0x10F518 HandleMessage_10F518(obj, msg): the base handler func_13C2F0 (0x13C2F0)(obj, msg), then by the message
// id msg->+0: *0x6B4318 clears +0x54; *0x6F8880 / *0x6F8898 move the state +0x44 on (1 -> 2 with func_10F670
// (0x10F670)(obj, +0x4C, 1), 3 -> 4 with func_10FC90 (0x10FC90)(obj) and obj->+8->+0x24 = 0, both only when
// func_10FCF8 (0x10FCF8)(obj) agrees); *0x6B4370 starts it (state 1, func_10F670(obj, +0x48, 0), obj->+8->+0x24 = 1)
// unless func_317258 (0x317258)(obj->+8->+4, msg->+4) says no; *0x6BF8C0 sends a started one to state 3
// (func_10F670(obj, +0x50, 0)); *0x6B4320 does nothing
#include "ps2x_decomp.h"
namespace fn_0010f518 {
PS2X_DECOMP(0x10F518, HandleMessage_10F518, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(0x6B4318u))
    {
        g.st32(obj + 0x54, 0);
        ret(ctx, 0x6B0000u);
        return;
    }
    if (id == g.ld32(0x6B4320u))
    {
        ret(ctx, 0x700000u);
        return;
    }
    if (id == g.ld32(0x6F8880u) || id == g.ld32(0x6F8898u))
    {
        const uint32_t state = g.ld32(obj + 0x44);
        if (state == 1)
        {
            if (call(rdram, ctx, runtime, 0x10FCF8u, {obj}) == 0)
            {
                retVoid(ctx);
                return;
            }
            call(rdram, ctx, runtime, 0x10F670u, {obj, g.ld32(obj + 0x4C), 1});
            g.st32(obj + 0x44, 2);
            ret(ctx, 2);
            return;
        }
        if (state == 3)
        {
            if (call(rdram, ctx, runtime, 0x10FCF8u, {obj}) == 0)
            {
                retVoid(ctx);
                return;
            }
            call(rdram, ctx, runtime, 0x10FC90u, {obj});
            g.st32(obj + 0x44, 4);
            g.st32(g.ld32(obj + 8) + 0x24, 0);
            ret(ctx, 4);
            return;
        }
        ret(ctx, 3);
        return;
    }
    if (id == g.ld32(0x6B4370u))
    {
        const uint32_t refused = call(rdram, ctx, runtime, 0x317258u, {g.ld32(g.ld32(obj + 8) + 4), g.ld32(msg + 4)});
        if (refused != 0)
        {
            retVoid(ctx);
            return;
        }
        call(rdram, ctx, runtime, 0x10F670u, {obj, g.ld32(obj + 0x48), 0});
        g.st32(obj + 0x44, 1);
        g.st32(g.ld32(obj + 8) + 0x24, 1);
        ret(ctx, 1);
        return;
    }
    if (id != g.ld32(0x6BF8C0u))
    {
        ret(ctx, 0x6C0000u);
        return;
    }
    if (g.ld32(obj + 0x44) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x10F670u, {obj, g.ld32(obj + 0x50), 0});
    g.st32(obj + 0x44, 3);
    ret(ctx, 3);
}
} // namespace fn_0010f518

// ===== 0x10F670 OpenSound_10F670 (was 0010f670_OpenSound_10F670.cpp) =====
// 0x10F670 OpenSound_10F670(src, name, loop): closes what src played (Close_10FC90 (0x10FC90)); with sound on
// (0x3382F4) and a name, takes a free voice (TakeFreeSlot6F8A68_1D9760 (0x1D9760), kept in +0x54) and finds the sound
// (FindInList6F89E0_1D9638 (0x1D9638); none frees the voice again, ReleaseSlot6F8A68_1D97A8 (0x1D97A8)). The voice
// gets
// the loop flag (+0x4C bit 2, handler key 8), the volume +0x58 = the two levels of the mixer at 0x3382F0 multiplied
// (GetFloat18_10E910 (0x10E910), GetFloat10_10E900 (0x10E900); key 5), +0x90 = 1, +0x94 = 0 and the rate (the sound's
// +0x2C word, unsigned, as a float) in +0x54 (key 4). A 3D sound (its +0x54 bit 2) takes the position src +0x58
// (+0x70,
// key 0) and the ranges 10 (+0x88, key 2) and 25 (+0x8C, key 3); others +0x5C = 0 (key 10). Every change also goes to
// the voice's handler +0x48 when it has one (CallHandlerEntryByRef_2D9C40 (0x2D9C40), CallHandlerEntryFloatRef_2D9D48
// (0x2D9D48), CallHandlerEntry_2D9BE8 (0x2D9BE8)). Then SetSoundSource_2E1EC0 (0x2E1EC0)(voice, sound) and
// SetActiveNow_2E1E70 (0x2E1E70)(voice, 1).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0010f670 {
PS2X_DECOMP(0x10F670, OpenSound_10F670, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0), name = arg(ctx, 1), loop = arg(ctx, 2);
    const Frame frame(ctx, 0x80);
    const uint32_t info = frame.at(0);
    call(rdram, ctx, runtime, 0x10FC90u, {src});
    if (g.ld32(0x3382F4u) == 0 || name == 0)
    {
        ret(ctx, 0x340000u); // the lui of the flag's address, left in v0
        return;
    }
    const uint32_t slot = call(rdram, ctx, runtime, 0x1D9760u);
    g.st32(src + 0x54, slot);
    if (slot == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t sound = call(rdram, ctx, runtime, 0x1D9638u, {name});
    if (sound == 0)
    {
        const uint32_t v0 = call(rdram, ctx, runtime, 0x1D97A8u, {g.ld32(src + 0x54)});
        g.st32(src + 0x54, 0);
        ret(ctx, v0);
        return;
    }
    for (uint32_t i = 0; i < 0x1C; i += 4)
        g.st32(info + i, g.ld32(sound + 0x2C + i));
    setReg(ctx, 5, g.ld32(sound + 0x44)); // a1: left by the copy
    call(rdram, ctx, runtime, 0x10E910u, {g.ld32(0x3382F0u)});
    const float level1 = ctx->f[0];
    call(rdram, ctx, runtime, 0x10E900u, {g.ld32(0x3382F0u)});
    const float volume = FPU_MUL_S(level1, ctx->f[0]);
    auto voice = [&]() { return g.ld32(src + 0x54); };
    auto handler = [&]() { return g.ld32(voice() + 0x48); };
    auto toFloat = [&](uint32_t u) {
        // unsigned to float: halve keeping the low bit, convert, double
        if (static_cast<int32_t>(u) >= 0)
            return FPU_CVT_S_W(static_cast<int32_t>(u));
        const float half = FPU_CVT_S_W(static_cast<int32_t>((u >> 1) | (u & 1)));
        return FPU_ADD_S(half, half);
    };
    if (loop != 0)
        g.st32(voice() + 0x4C, g.ld32(voice() + 0x4C) | 4);
    else
        g.st32(voice() + 0x4C, g.ld32(voice() + 0x4C) & 0xFFFFFFFBu);
    setReg(ctx, 7, loop); // a3: set in the branch's delay slot
    if (handler() != 0)
        call(rdram, ctx, runtime, 0x2D9C40u, {handler(), 8, 1, loop});
    g.stf(voice() + 0x58, volume);
    ctx->f[12] = volume;
    if (handler() != 0)
        call(rdram, ctx, runtime, 0x2D9D48u, {handler(), 5, 1});
    g.stf(voice() + 0x90, 1.0f);
    g.st32(voice() + 0x94, 0);
    g.stf(voice() + 0x54, toFloat(g.ld32(info)));
    if (handler() != 0)
    {
        ctx->f[12] = toFloat(g.ld32(info));
        call(rdram, ctx, runtime, 0x2D9D48u, {handler(), 4, 1});
    }
    if ((g.ld32(sound + 0x54) & 2) != 0)
    {
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(voice() + 0x70 + i, g.ld32(src + 0x58 + i));
        // a2 / a3: left by the copy and the delay slot
        setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(src + 0x58 + 4)) << 32 | g.ld32(src + 0x58));
        setReg(ctx, 7, src + 0x58);
        if (handler() != 0)
            call(rdram, ctx, runtime, 0x2D9BE8u, {handler(), 0, 1, src + 0x58});
        ctx->f[12] = 10.0f;
        g.stf(voice() + 0x88, ctx->f[12]);
        if (handler() != 0)
            call(rdram, ctx, runtime, 0x2D9D48u, {handler(), 2, 1});
        ctx->f[12] = 25.0f;
        g.stf(voice() + 0x8C, ctx->f[12]);
        if (handler() != 0)
            call(rdram, ctx, runtime, 0x2D9D48u, {handler(), 3, 1});
    }
    else
    {
        const uint32_t v = voice();
        g.st32(v + 0x5C, 0);
        if (handler() != 0)
        {
            ctx->f[12] = g.ldf(v + 0x5C);
            call(rdram, ctx, runtime, 0x2D9D48u, {handler(), 0xA, 1});
        }
    }
    call(rdram, ctx, runtime, 0x2E1EC0u, {voice(), sound});
    (static_cast<void>(call(rdram, ctx, runtime, 0x2E1E70u, {voice(), 1})), retVoid(ctx));
}
} // namespace fn_0010f670

// ===== 0x10F968 StaticInit_10F968 (was 0010f968_StaticInit_10F968.cpp) =====
// 0x10F968 StaticInit_10F968(initialize, priority): the file's static setup, only for priority 0xFFFF:
// initialize -> the member at 0x6B4370 set up (func_1FEF98 (0x1FEF98)), *0x6B4378 = func_1FC9A8 (0x1FC9A8)(the
// name 0x68A380) and func_1FE1A8 (0x1FE1A8)(0x6B4380, the name, 0x10F9F8, 100); otherwise undone
// (func_1FD730 (0x1FD730)(0x6B4380, 2), func_1FEFB0 (0x1FEFB0)(0x6B4370, 2))
#include "ps2x_decomp.h"
namespace fn_0010f968 {
PS2X_DECOMP(0x10F968, StaticInit_10F968, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFF);
    if (arg(ctx, 1) != 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    if (reg64(ctx, 4) != 0)
    {
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6B4370u});
        g.st32(0x6B4378u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68A380u}));
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4380u, 0x68A380u, 0x10F9F8u, 100});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FD730u, {0x6B4380u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6B4370u, 2});
    }
    retVoid(ctx);
}
} // namespace fn_0010f968

// ===== 0x10F9F8 New10FA88_10F9F8 (was 0010f9f8_New10FA88_10F9F8.cpp) =====
// 0x10F9F8 New10FA88_10F9F8(owner): allocates 0x64 bytes (func_2023C0 (0x2023C0)(0x64, 2)),
// constructs it with func_10FA88 (0x10FA88)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0010f9f8 {
PS2X_DECOMP(0x10F9F8, New10FA88_10F9F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x64, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x10FA88u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0010f9f8

// ===== 0x10FA40 StopSoundWith_10FA40 (was 0010fa40_StopSoundWith_10FA40.cpp) =====
// 0x10FA40 StopSoundWith_10FA40(x): sound = the word at 0x6B4370; unless it is the "none" handle (the word at
// 0x701A70) or sound->+0 is 0, func_1FF460 (0x1FF460)(&{sound, x}, sound, x); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0010fa40 {
PS2X_DECOMP(0x10FA40, StopSoundWith_10FA40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 4);
    const Frame frame(ctx, 0x20);
    const uint32_t sound = g.ld32(0x6B4370u), none = g.ld32(0x701A70u);
    setReg(ctx, 3, 0x700000u);
    setReg(ctx, 5, sound);
    setReg(ctx, 2, none);
    setReg64(ctx, 6, x);
    if (sound != none)
    {
        const uint32_t playing = g.ld32(sound);
        setReg(ctx, 2, playing);
        setReg(ctx, 4, frame.at(0));
        if (playing != 0)
        {
            g.st32(frame.at(0), sound);
            g.st32(frame.at(4), static_cast<uint32_t>(x));
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    retVoid(ctx);
}
} // namespace fn_0010fa40

// ===== 0x10FA88 Construct_10FA88 (was 0010fa88_Construct_10FA88.cpp) =====
// 0x10FA88 Construct_10FA88(obj): the base constructor func_13C168 (0x13C168)(obj), +0x44 to +0x60 cleared, the
// vtables 0x68A318 (+0x3C) and 0x68A338 (+0x34), func_1FE690 (0x1FE690)(0x6B4370, 0x68A2F8, 0x68A310), then
// func_1FF260 (0x1FF260)(obj + 0x38, id, 0, 0x8000) for the ids 0x6B4370, 0x6B4318, 0x6B4320, 0x6F8880, 0x6F8898 and
// 0x6BF8C0; returns obj
#include "ps2x_decomp.h"
namespace fn_0010fa88 {
PS2X_DECOMP(0x10FA88, Construct_10FA88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    for (uint32_t off = 0x48; off <= 0x60; off += 4)
        g.st32(obj + off, 0);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x3C, 0x68A318u);
    g.st32(obj + 0x34, 0x68A338u);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B4370u, 0x68A2F8u, 0x68A310u});
    const uint32_t ids[] = {0x6B4370u, 0x6B4318u, 0x6B4320u, 0x6F8880u, 0x6F8898u, 0x6BF8C0u};
    for (const uint32_t id : ids)
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, id, 0, 0x8000});
    ret(ctx, obj);
}
} // namespace fn_0010fa88

// ===== 0x10FBA8 Destroy_10FBA8 (was 0010fba8_Destroy_10FBA8.cpp) =====
// 0x10FBA8 Destroy_10FBA8(obj, flags): a destructor: vtables +0x3C = 0x68A318 and +0x34 = 0x68A338, the
// messages 0x6F8880, 0x6F8898, 0x6BF8C0, 0x6B4318, 0x6B4320, 0x6B4370 unregistered from obj + 0x38 (func_1FEC30
// (0x1FEC30)), func_1FEB08 (0x1FEB08)(0x6B4370), frees +0x48, +0x4C, +0x50 (func_2022E0 (0x2022E0)), then the base
// destructor func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0010fba8 {
PS2X_DECOMP(0x10FBA8, Destroy_10FBA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x68A318u);
    g.st32(obj + 0x34, 0x68A338u);
    for (const uint32_t msg : {0x6F8880u, 0x6F8898u, 0x6BF8C0u, 0x6B4318u, 0x6B4320u, 0x6B4370u})
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, msg});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6B4370u});
    for (const uint32_t at : {0x48u, 0x4Cu, 0x50u})
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + at)});
    call(rdram, ctx, runtime, 0x13C210u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_0010fba8

// ===== 0x10FC90 Close_10FC90 (was 0010fc90_Close_10FC90.cpp) =====
// 0x10FC90 Close_10FC90(obj): when h = obj->+0x54 is set: func_2E1E70 (0x2E1E70)(h, 0), h->+0x58 = 0, when
// h->+0x48 is set func_2D9D48 (0x2D9D48)(it, 5, 1) with the float at h->+0x58, then func_1D97A8 (0x1D97A8)(h) and
// obj->+0x54 = 0
#include "ps2x_decomp.h"
namespace fn_0010fc90 {
PS2X_DECOMP(0x10FC90, Close_10FC90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x54) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(obj + 0x54), 0});
    const uint32_t h = g.ld32(obj + 0x54);
    g.st32(h + 0x58, 0);
    const uint32_t inner = g.ld32(g.ld32(obj + 0x54) + 0x48);
    setReg(ctx, 5, 5);
    if (inner != 0)
    {
        ctx->f[12] = g.ldf(h + 0x58);
        call(rdram, ctx, runtime, 0x2D9D48u, {inner, 5, 1});
    }
    call(rdram, ctx, runtime, 0x1D97A8u, {g.ld32(obj + 0x54)});
    g.st32(obj + 0x54, 0);
    retVoid(ctx);
}
} // namespace fn_0010fc90

// ===== 0x10FCF8 IsPart54Flag2Clear (was 0010fcf8_IsPart54Flag2Clear.cpp) =====
// 0x10FCF8 IsPart54Flag2Clear(obj): 0 if obj->+0x54 is set and its +0x4C has bit 1 set, else 1.
#include "ps2x_decomp.h"
namespace fn_0010fcf8 {
PS2X_DECOMP(0x10FCF8, IsPart54Flag2Clear, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0x54);
    ret(ctx, p != 0 && (g.ld32(p + 0x4C) & 2) != 0 ? 0 : 1);
}
} // namespace fn_0010fcf8

// ===== 0x10FD18 StaticConstructors_10FD18 (was 0010fd18_StaticConstructors_10FD18.cpp) =====
// 0x10FD18 StaticConstructors_10FD18(): runs the static constructors of one source file: func_10F968 (0x10F968)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0010fd18 {
PS2X_DECOMP(0x10FD18, StaticConstructors_10FD18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x10F968u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0010fd18

// ===== 0x10FD38 StaticDestructors_10FD38 (was 0010fd38_StaticDestructors_10FD38.cpp) =====
// 0x10FD38 StaticDestructors_10FD38(): runs the static destructors of one source file: func_10F968 (0x10F968)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0010fd38 {
PS2X_DECOMP(0x10FD38, StaticDestructors_10FD38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x10F968u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0010fd38

// ===== 0x10FD58 ConstructUiSounds_10FD58 (was 0010fd58_ConstructUiSounds_10FD58.cpp) =====
// 0x10FD58 ConstructUiSounds_10FD58(obj, chunks): the constructor of the UI sound player (it plays the
// sounds for the menu messages). Base Construct_13C168, the part at +0x44 (InitVtable68A2D0_10F140), the vtables
// 0x68A6C8 / 0x68A6B0 / 0x68A6E8; the first one made is kept at *0x6B4388 (*0x6B438C = 1). +0x4C..+0xC4 are
// cleared. Only when no other is live (*0x338304) it becomes the live one, names the 33 UI message ids at 0x6B4390..
// 0x6B4490 ("MsgUiNavigateUp" .. "MsgUiKonamiCode", RefSetString_1FE690), listens to each (+0x38,
// Call1FECD8IfNot701A70_1FF260 with 0x8000) and gives its part the "rwID_AUDIOCUES" chunk (FindInChunks_1FE338,
// SetIfEmpty_10F1C8). Returns obj.
#include "ps2x_decomp.h"
namespace fn_0010fd58 {
PS2X_DECOMP(0x10FD58, ConstructUiSounds_10FD58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), chunks = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t part = obj + 0x44;
    g.st32(frame.at(0), chunks);
    g.st32(frame.at(4), part);
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    call(rdram, ctx, runtime, 0x10F140u, {part});
    g.st32(obj + 0x3C, 0x68A6C8u);
    g.st32(obj + 0x48, 0x68A6B0u);
    g.st32(obj + 0x34, 0x68A6E8u);
    if (g.ld32(0x6B438Cu) == 0)
    {
        g.st32(0x6B438Cu, 1);
        g.st32(0x6B4388u, obj);
    }
    for (uint32_t o = 0x4C; o <= 0xC4; o += 4)
        g.st32(obj + o, 0);
    if (g.ld32(0x338304u) != 0)
    {
        setReg(ctx, 2, obj);
        retVoid(ctx);
        return;
    }
    g.st32(0x338304u, obj);

    // the UI messages, by name ("MsgUiNavigateUp" .. "MsgUiKonamiCode")
    static const uint32_t kNames[33] = {
        0x68A3A0u, 0x68A3B0u, 0x68A3C8u, 0x68A3E0u, 0x68A3F8u, 0x68A410u, 0x68A420u, 0x68A430u, 0x68A448u,
        0x68A458u, 0x68A470u, 0x68A480u, 0x68A490u, 0x68A4A8u, 0x68A4B8u, 0x68A4D0u, 0x68A4E8u, 0x68A500u,
        0x68A518u, 0x68A538u, 0x68A548u, 0x68A558u, 0x68A568u, 0x68A578u, 0x68A588u, 0x68A598u, 0x68A5A8u,
        0x68A5B8u, 0x68A5C8u, 0x68A5E0u, 0x68A5F0u, 0x68A600u, 0x68A610u};
    const uint32_t kIds = 0x6B4390u; // 33 ids, 8 bytes apart
    for (uint32_t i = 0; i < 33; ++i)
        call(rdram, ctx, runtime, 0x1FE690u, {kIds + i * 8, kNames[i], 0});
    for (uint32_t i = 0; i < 33; ++i)
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, kIds + i * 8, 0, 0x8000});
    const uint32_t cues = call(rdram, ctx, runtime, 0x1FE338u, {g.ld32(frame.at(0)), 0x68A620u}); // "rwID_AUDIOCUES"
    call(rdram, ctx, runtime, 0x10F1C8u, {g.ld32(frame.at(4)), cues});
    setReg(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0010fd58

// ===== 0x1104F8 Destruct_1104F8 (was 001104f8_Destruct_1104F8.cpp) =====
// 0x1104F8 Destruct_1104F8(obj, flags): the CAudioUI destructor. Puts back its vtables (+0x48 = 0x68A6B0, +0x3C
// = 0x68A6C8, +0x34 = 0x68A6E8); when it is the current one (0x338304) it stops listening for its 33 messages
// (ReleaseRef_1FEC30 (0x1FEC30) on +0x38, refs 0x6B4390..0x6B4490), clears the refs (ClearRef_1FEB08 (0x1FEB08)) and
// 0x338304. Then destroys its sound player (+0x44, Destroy_10F158 (0x10F158)) and the base (Destroy_13C210
// (0x13C210))
// with flags.
#include "ps2x_decomp.h"
namespace fn_001104f8 {
PS2X_DECOMP(0x1104F8, Destruct_1104F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t kFirstRef = 0x6B4390u, kRefs = 33;
    g.st32(obj + 0x48, 0x68A6B0u);
    g.st32(obj + 0x3C, 0x68A6C8u);
    g.st32(obj + 0x34, 0x68A6E8u);
    setReg(ctx, 6, 0x68A6E8u); // a2: left from the vtable store
    g.st32(frame.at(0), flags);
    if (g.ld32(0x338304u) == obj)
    {
        for (uint32_t k = 0; k < kRefs; ++k)
            call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, kFirstRef + 8 * k});
        for (uint32_t k = 0; k < kRefs; ++k)
            call(rdram, ctx, runtime, 0x1FEB08u, {kFirstRef + 8 * k});
        g.st32(0x338304u, 0);
    }
    call(rdram, ctx, runtime, 0x10F158u, {obj + 0x44, 0});
    call(rdram, ctx, runtime, 0x13C210u, {obj, g.ld32(frame.at(0))});
    retVoid(ctx);
}
} // namespace fn_001104f8

// ===== 0x1109B8 ReadRecords_1109B8 (was 001109b8_ReadRecords_1109B8.cpp) =====
// 0x1109B8 ReadRecords_1109B8(obj, x): the sound set's record reader. After the base reader (ReadRecords_13BF68
// (0x13BF68)), and only for the sound set at 0x338304, the records func_1FC700 (0x1FC700) finds for the key at
// 0x6B4498
// each name a sound (FindEntry38ByName_10F398 (0x10F398) in obj+0x44) for one of 31 slots by kind (the jump table at
// 0x68A630; slots +0x4C..+0xC4). Returns the cursor (0 with no records; 0x340000, left from a lui, for another set).
#include "ps2x_decomp.h"
namespace fn_001109b8 {
PS2X_DECOMP(0x1109B8, ReadRecords_1109B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    // the slot of obj each record kind's sound goes to
    static const uint16_t kSlot[31] = {
        0x4C, 0x50, 0x54, 0x58, 0x5C, 0x60, 0x64, 0x68, 0x6C, 0x74, 0x78, 0x7C, 0x80, 0x84, 0x88, 0x8C,
        0x94, 0x98, 0x9C, 0x90, 0xA0, 0xA4, 0xA8, 0xAC, 0xB0, 0xB4, 0xB8, 0xBC, 0xC0, 0x70, 0xC4};
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    if (g.ld32(0x338304u) != obj)
    {
        ret(ctx, 0x340000u);
        return;
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4498u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            const uint32_t kind = g.ld32(r + 4);
            if (kind < 31) // the jump table at 0x68A630
                g.st32(obj + kSlot[kind], call(rdram, ctx, runtime, 0x10F398u, {obj + 0x44, r + 8}));
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_001109b8

// ===== 0x110D58 OnMessage_110D58 (was 00110d58_OnMessage_110D58.cpp) =====
// 0x110D58 OnMessage_110D58(obj, msg): the CAudioUI message handler; msg = {id, data}. After DoNothing_13C2F0
// (0x13C2F0), the 33 message refs at 0x6B4390 (8 apart) map to obj's sounds: ref k (0..16, 19..32) plays sound
// +0x4C + 4 * k (+0x8C for 16, from +0x90 on for 19..) at obj's position (GetPart40_13C330 (0x13C330),
// CallOnMain3_10F1F0
// (0x10F1F0) on the player at +0x44); ref 17 stops sound +0x8C (CallOnMain_10F220 (0x10F220)), ref 18 asks whether it
// plays (CallFindEntry20ByPairUnsetEx_10F2D0 (0x10F2D0)) and answers into data. Other ids leave v0 = 0x6B0000.
#include "ps2x_decomp.h"
namespace fn_00110d58 {
PS2X_DECOMP(0x110D58, OnMessage_110D58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    const uint32_t player = obj + 0x44;
    const uint32_t kFirstRef = 0x6B4390u;
    const uint32_t id = g.ld32(msg + 0);
    for (uint32_t k = 0; k < 33; ++k)
    {
        if (id != g.ld32(kFirstRef + 8 * k))
            continue;
        if (k == 17)
        {
            call(rdram, ctx, runtime, 0x10F220u, {player, g.ld32(obj + 0x8C)});
            retVoid(ctx);
            return;
        }
        if (k == 18)
        {
            const uint32_t playing = call(rdram, ctx, runtime, 0x10F2D0u, {player, g.ld32(obj + 0x8C)});
            g.st32(msg + 4, playing);
            ret(ctx, playing);
            return;
        }
        // the sound: +0x4C on for refs 0..16, +0x90 on for 19..32
        const uint32_t soundAt = k < 17 ? 0x4C + 4 * k : 0x90 + 4 * (k - 19);
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
        call(rdram, ctx, runtime, 0x10F1F0u, {player, g.ld32(obj + soundAt), pos});
        retVoid(ctx);
        return;
    }
    ret(ctx, 0x6B0000u); // v0: left from a lui
}
} // namespace fn_00110d58

// ===== 0x1111D0 FileStatics_1111D0 (was 001111d0_FileStatics_1111D0.cpp) =====
// 0x1111D0 FileStatics_1111D0(init, priority): the CAudioUI file's static objects; only for priority 0xFFFF
// (else v0 = 0xFFFF). With init: clears the 33 message refs at 0x6B4390..0x6B4490 (ClearRef_1FEF98 (0x1FEF98)),
// interns
// "CAudioUI" into 0x6B4498 (InternString_1FC9A8 (0x1FC9A8)) and registers its factory 0x1115E0 (size 0xC8) in the
// named
// set at 0x6B44A0 (NewNodeAndInsert_1FE1A8 (0x1FE1A8)). Without: destroys the set (DestroyNamedSet_1FD730 (0x1FD730))
// and the refs in reverse order (DeletingDtor_1FEFB0 (0x1FEFB0), flag 2).
#include "ps2x_decomp.h"
namespace fn_001111d0 {
PS2X_DECOMP(0x1111D0, FileStatics_1111D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t init = arg(ctx, 0), priority = arg(ctx, 1);
    const Frame frame(ctx, 0x20);
    if (priority != 0xFFFF)
    {
        ret(ctx, 0xFFFF);
        return;
    }
    const uint32_t kFirstRef = 0x6B4390u, kLastRef = 0x6B4490u, kSet = 0x6B44A0u;
    const uint32_t kName = 0x68A730u; // "CAudioUI"
    if (init != 0)
    {
        for (uint32_t ref = kFirstRef; ref <= kLastRef; ref += 8)
            call(rdram, ctx, runtime, 0x1FEF98u, {ref});
        g.st32(0x6B4498u, call(rdram, ctx, runtime, 0x1FC9A8u, {kName}));
        call(rdram, ctx, runtime, 0x1FE1A8u, {kSet, kName, 0x1115E0u, 0xC8});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FD730u, {kSet, 2});
        for (uint32_t ref = kLastRef; ref >= kFirstRef; ref -= 8)
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    }
    retVoid(ctx);
}
} // namespace fn_001111d0

// ===== 0x1115E0 New10FD58_1115E0 (was 001115e0_New10FD58_1115E0.cpp) =====
// 0x1115E0 New10FD58_1115E0(owner): allocates 0xC8 bytes (func_2023C0 (0x2023C0)(0xC8, 2)),
// constructs it with func_10FD58 (0x10FD58)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_001115e0 {
PS2X_DECOMP(0x1115E0, New10FD58_1115E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xC8, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x10FD58u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_001115e0

// ===== 0x111630 InitFileStatics_111630 (was 00111630_InitFileStatics_111630.cpp) =====
// 0x111630 InitFileStatics_111630(): a static initializer (in the list at 0x688C3C; funcs2 starts it 2 words early, a
// dead tail): FileStatics_1111D0(1, 0xFFFF).
#include "ps2x_decomp.h"
namespace fn_00111630 {
PS2X_DECOMP(0x111630, InitFileStatics_111630, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1111D0u, {1, 0xFFFF});
    retVoid(ctx);
}
} // namespace fn_00111630

// ===== 0x111650 StaticDestructors_111650 (was 00111650_StaticDestructors_111650.cpp) =====
// 0x111650 StaticDestructors_111650(): runs the static destructors of one source file: func_1111D0 (0x1111D0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00111650 {
PS2X_DECOMP(0x111650, StaticDestructors_111650, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1111D0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00111650

// ===== 0x111670 ReadRecords_111670 (was 00111670_ReadRecords_111670.cpp) =====
// 0x111670 ReadRecords_111670(obj, x): the record reader as in
// ReadRecords_10B550 (records from func_1FC700 (0x1FC700)(&cursor, x, *0x6B44A8) after func_13BF68 (0x13BF68)(obj,
// x)):
// kinds 0, 1 and 4 give func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0x60 / + 0x68 / + 0x70, r + 8, 0), kind 2 calls
// func_111B18 (0x111B18)(obj) with the float r->+8, kinds 3, 6 and 7 set the floats +0x5C, +0x7C, +0x80, kinds 5, 8
// and
// 9 the flags +0x78, +0x84, +0x88
#include "ps2x_decomp.h"
namespace fn_00111670 {
PS2X_DECOMP(0x111670, ReadRecords_111670, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B44A8u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x68A7D0
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x60, r + 8, 0});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x68, r + 8, 0});
                break;
            case 2:
                ctx->f[12] = g.ldf(r + 8);
                call(rdram, ctx, runtime, 0x111B18u, {obj});
                break;
            case 3:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x5C, ctx->f[0]);
                break;
            case 4:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x70, r + 8, 0});
                break;
            case 5:
                g.st32(obj + 0x78, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 6:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x7C, ctx->f[0]);
                break;
            case 7:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x80, ctx->f[0]);
                break;
            case 8:
                g.st32(obj + 0x84, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 9:
                g.st32(obj + 0x88, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            default:
                break;
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_00111670

// ===== 0x111800 FileStatics_111800 (was 00111800_FileStatics_111800.cpp) =====
// 0x111800 FileStatics_111800(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file: on initialize at priority 0xFFFF, the word at 0x6B44A8 = func_1FC9A8 (0x1FC9A8)(0x68A8B0); nothing to
// destroy
#include "ps2x_decomp.h"
namespace fn_00111800 {
PS2X_DECOMP(0x111800, FileStatics_111800, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu && reg64(ctx, 4) != 0)
    {
        const uint32_t made = call(rdram, ctx, runtime, 0x1FC9A8u, {0x68A8B0u});
        g.st32(0x6B44A8u, made);
    }
    retVoid(ctx);
}
} // namespace fn_00111800

// ===== 0x111838 DoNothing_111838 (was 00111838_DoNothing_111838.cpp) =====
// 0x111838 DoNothing_111838(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00111838 {
PS2X_DECOMP(0x111838, DoNothing_111838, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00111838

// ===== 0x111840 DoNothing_111840 (was 00111840_DoNothing_111840.cpp) =====
// 0x111840 DoNothing_111840(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00111840 {
PS2X_DECOMP(0x111840, DoNothing_111840, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00111840

// ===== 0x111848 ClearTwoOut (was 00111848_ClearTwoOut.cpp) =====
// 0x111848 ClearTwoOut(obj, p): writes 0 to *obj and *p.
#include "ps2x_decomp.h"
namespace fn_00111848 {
PS2X_DECOMP(0x111848, ClearTwoOut, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1), p = arg(ctx, 2);
    g.st32(obj, 0);
    g.st32(p, 0);
    retVoid(ctx);
}
} // namespace fn_00111848

// ===== 0x111858 SetFlag50_111858 (was 00111858_SetFlag50_111858.cpp) =====
// 0x111858 SetFlag50_111858(obj): obj+0x50 = 1; returns 1.
#include "ps2x_decomp.h"
namespace fn_00111858 {
PS2X_DECOMP(0x111858, SetFlag50_111858, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x50, 1);
    ret(ctx, 1);
}
} // namespace fn_00111858

// ===== 0x111868 ClearField50_111868 (was 00111868_ClearField50_111868.cpp) =====
// 0x111868 ClearField50_111868(obj): the word at +0x50 of the object = 0.
#include "ps2x_decomp.h"
namespace fn_00111868 {
PS2X_DECOMP(0x111868, ClearField50_111868, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x50, 0);
    retVoid(ctx);
}
} // namespace fn_00111868

// ===== 0x111870 Return0_111870 (was 00111870_Return0_111870.cpp) =====
// 0x111870 Return0_111870(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00111870 {
PS2X_DECOMP(0x111870, Return0_111870, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_00111870

// ===== 0x111878 Return0_111878 (was 00111878_Return0_111878.cpp) =====
// 0x111878 Return0_111878(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00111878 {
PS2X_DECOMP(0x111878, Return0_111878, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_00111878

// ===== 0x111880 Return0_111880 (was 00111880_Return0_111880.cpp) =====
// 0x111880 Return0_111880(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00111880 {
PS2X_DECOMP(0x111880, Return0_111880, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_00111880

// ===== 0x111888 DoNothing_111888 (was 00111888_DoNothing_111888.cpp) =====
// 0x111888 DoNothing_111888(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00111888 {
PS2X_DECOMP(0x111888, DoNothing_111888, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00111888

// ===== 0x111890 Construct_111890 (was 00111890_Construct_111890.cpp) =====
// 0x111890 Construct_111890(obj, x): a constructor: the base constructor func_13C168 (0x13C168)(obj, x),
// +0x44, +0x48, +0x50 .. +0x5C = 0, vtables +0x3C = 0x68A7F8 and +0x34 = 0x68A818, the members at +0x60, +0x68, +0x70
// set up (func_1FEF98 (0x1FEF98)), +0x7C = 1.0f, +0x80 = 0.2f, +0x84 = +0x88 = 1, +0x78 = 0, +0x4C = the list
// *0x33830C and obj added to it (func_113B48 (0x113B48)), then func_107A18 (0x107A18)(0x68A7B0) when func_1FE338
// (0x1FE338)(x, 0x68A7A0) is set; returns obj
#include "ps2x_decomp.h"
namespace fn_00111890 {
PS2X_DECOMP(0x111890, Construct_111890, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), x = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C168u);
    for (const uint32_t at : {0x44u, 0x48u, 0x50u, 0x54u, 0x58u, 0x5Cu})
        g.st32(o + at, 0);
    g.st32(o + 0x3C, 0x68A7F8u);
    g.st32(o + 0x34, 0x68A818u);
    for (const uint32_t at : {0x60u, 0x68u, 0x70u})
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    ctx->f[0] = 1.0f;
    ctx->f[1] = 0.2f;
    g.stf(o + 0x7C, 1.0f);
    g.stf(o + 0x80, 0.2f);
    g.st32(o + 0x88, 1);
    g.st32(o + 0x78, 0);
    g.st32(o + 0x84, 1);
    const uint32_t list = g.ld32(0x33830Cu);
    g.st32(o + 0x4C, list);
    setReg(ctx, 3, 1);
    call(rdram, ctx, runtime, 0x113B48u, {list, o});
    if (call(rdram, ctx, runtime, 0x1FE338u, {x, 0x68A7A0u}) != 0)
        call(rdram, ctx, runtime, 0x107A18u, {0x68A7B0u});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00111890

// ===== 0x111978 Destroy_111978 (was 00111978_Destroy_111978.cpp) =====
// 0x111978 Destroy_111978(obj, flags): a destructor: vtables +0x3C = 0x68A7F8 and +0x34 = 0x68A818, for
// the members at +0x60, +0x68, +0x70 func_1FEC30 (0x1FEC30)(obj + 0x38, member) and func_1FEB08 (0x1FEB08)(member),
// obj removed from its list (func_112168 (0x112168)(obj->+0x4C, obj)), the member destructors func_1FEFB0 (0x1FEFB0)
// (member, 2) in reverse order, then the base destructor func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_00111978 {
PS2X_DECOMP(0x111978, Destroy_111978, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x68A7F8u);
    g.st32(obj + 0x34, 0x68A818u);
    for (const uint32_t at : {0x60u, 0x68u, 0x70u})
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + at});
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + at});
    }
    call(rdram, ctx, runtime, 0x112168u, {g.ld32(obj + 0x4C), obj});
    for (const uint32_t at : {0x70u, 0x68u, 0x60u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + at, 2});
    call(rdram, ctx, runtime, 0x13C210u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_00111978

// ===== 0x111A68 HandleMessage_111A68 (was 00111a68_HandleMessage_111A68.cpp) =====
// 0x111A68 HandleMessage_111A68(obj, msg): by the id *msg: obj->+0x60 -> func_113D00 (0x113D00)(obj->+0x4C,
// obj, 0) and func_1FF098 (0x1FF098)(obj + 0x38, &{*0x6B46C0, obj + 0x84}, 0); obj->+0x68 -> func_113D00(obj->+0x4C,
// obj, 1); obj->+0x70 -> *msg->+4 = obj when that pointer is set
#include "ps2x_decomp.h"
namespace fn_00111a68 {
PS2X_DECOMP(0x111A68, HandleMessage_111A68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0x60))
    {
        call(rdram, ctx, runtime, 0x113D00u, {g.ld32(obj + 0x4C), obj, 0});
        g.st32(frame.at(4), obj + 0x84);
        g.st32(frame.at(0), g.ld32(0x6B46C0u));
        call(rdram, ctx, runtime, 0x1FF098u, {obj + 0x38, frame.at(0), 0});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(obj + 0x68))
    {
        call(rdram, ctx, runtime, 0x113D00u, {g.ld32(obj + 0x4C), obj, 1});
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0x70));
    if (id == g.ld32(obj + 0x70) && g.ld32(msg + 4) != 0)
        g.st32(g.ld32(msg + 4), obj);
    retVoid(ctx);
}
} // namespace fn_00111a68

// ===== 0x111B08 SetField44Float48 (was 00111b08_SetField44Float48.cpp) =====
// 0x111B08 SetField44Float48(obj, value, f12): obj+0x44 = value, the float obj+0x48 = f12.
#include "ps2x_decomp.h"
namespace fn_00111b08 {
PS2X_DECOMP(0x111B08, SetField44Float48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.stf(obj + 0x48, farg(ctx, 0));
    g.st32(obj + 0x44, value);
    retVoid(ctx);
}
} // namespace fn_00111b08

// ===== 0x111B18 SetFov_111B18 (was 00111b18_SetFov_111B18.cpp) =====
// 0x111B18 SetFov_111B18(obj, f12): func_26C680 (0x26C680)(obj, f12 = half the angle f12 in radians); then
// +0x58 = the angle and +0x54 = that call's float result.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00111b18 {
PS2X_DECOMP(0x111B18, SetFov_111B18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float angle = ctx->f[12];
    ctx->f[0] = FPU_MUL_S(angle, 0.5f);
    ctx->f[12] = FPU_MUL_S(ctx->f[0], asFloat(0x3C8EFA35u)); // pi / 180
    const uint32_t v0 = call(rdram, ctx, runtime, 0x26C680u, {obj});
    g.stf(obj + 0x58, angle);
    g.stf(obj + 0x54, ctx->f[0]);
    ret(ctx, v0);
}
} // namespace fn_00111b18

// ===== 0x111B70 BuildLookAxes (was 00111b70_BuildLookAxes.cpp) =====
// 0x111B70 BuildLookAxes(unused, m, dir, up): forward m->+0x20 = dir made unit length (Vec3Normalize
// (0x24EA20)); right m->+0 = up x forward (up = the default at 0x68A8C0 when none), normalised; then m->+0x10 =
// forward x right; ClearFlags20003 (0x24B650)(m); returns what that returned

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00111b70 {
PS2X_DECOMP(0x111B70, BuildLookAxes, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t mWhole = reg64(ctx, 5), upWhole = reg64(ctx, 7);
    const uint32_t m = arg(ctx, 1);
    const uint32_t fwd = m + 0x20, up2 = m + 0x10;
    setReg64(ctx, 4, static_cast<uint64_t>(sext(fwd)));
    setReg64(ctx, 5, reg64(ctx, 6));
    call(rdram, ctx, runtime, 0x24EA20u);
    const uint32_t up = upWhole != 0 ? static_cast<uint32_t>(upWhole) : 0x68A8C0u;
    // right = up x forward, read and written in the game's order
    const float rx = FPU_SUB_S(FPU_MUL_S(g.ldf(up + 4), g.ldf(fwd + 8)), FPU_MUL_S(g.ldf(up + 8), g.ldf(fwd + 4)));
    g.stf(m + 0, rx);
    const float fx = g.ldf(fwd + 0);
    const float ry = FPU_SUB_S(FPU_MUL_S(g.ldf(up + 8), fx), FPU_MUL_S(g.ldf(up + 0), g.ldf(fwd + 8)));
    g.stf(m + 4, ry);
    const float a = FPU_MUL_S(g.ldf(up + 0), g.ldf(fwd + 4));
    const float rz = FPU_SUB_S(a, FPU_MUL_S(g.ldf(up + 4), fx));
    g.stf(m + 8, rz);
    setReg64(ctx, 7, upWhole != 0 ? upWhole : 0x68A8C0u);
    setReg64(ctx, 4, mWhole);
    setReg64(ctx, 5, mWhole);
    call(rdram, ctx, runtime, 0x24EA20u);
    // second axis = forward x right
    {
        const float fy = g.ldf(fwd + 4), r2 = g.ldf(m + 8), fz = g.ldf(fwd + 8), r1 = g.ldf(m + 4), r0 = g.ldf(m + 0);
        const float fx2 = g.ldf(fwd + 0);
        g.stf(up2 + 0, FPU_SUB_S(FPU_MUL_S(fy, r2), FPU_MUL_S(fz, r1)));
        g.stf(up2 + 4, FPU_SUB_S(FPU_MUL_S(g.ldf(fwd + 8), r0), FPU_MUL_S(fx2, r2)));
    }
    {
        const float fy = g.ldf(fwd + 4), fx = g.ldf(fwd + 0), r1 = g.ldf(m + 4), r0 = g.ldf(m + 0);
        g.stf(up2 + 8, FPU_SUB_S(FPU_MUL_S(fx, r1), FPU_MUL_S(fy, r0)));
    }
    setReg64(ctx, 4, mWhole);
    call(rdram, ctx, runtime, 0x24B650u);
    retVoid(ctx);
}
} // namespace fn_00111b70

// ===== 0x111CF0 StaticConstructors_111CF0 (was 00111cf0_StaticConstructors_111CF0.cpp) =====
// 0x111CF0 StaticConstructors_111CF0(): runs the static constructors of one source file: func_111800 (0x111800)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00111cf0 {
PS2X_DECOMP(0x111CF0, StaticConstructors_111CF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x111800u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00111cf0

// ===== 0x111D10 Construct_111D10 (was 00111d10_Construct_111D10.cpp) =====
// 0x111D10 Construct_111D10(cam): the camera's constructor: +0 = 1, the vtable +4 = 0x68AAF0, the block +0x158
// reset (ResetBlock3C_13BDE8 (0x13BDE8)), +8 = -1, the words +0xC .. +0x14, +0x9C, +0x1A8 and +0xD8 .. +0x154
// cleared,
// the transform reset (ResetTransform_113AB8 (0x113AB8)), +0xB8 .. +0xD7 cleared (memset_3124F4 (0x3124F4)) with
// +0xC4 =
// 1. The eight shared message ids at 0x6B44C8 .. 0x6B4510 are named (func_1FE690 (0x1FE690)(id, name, base)) and the
// camera listens to twelve ids (Call1FECD8IfNot701A70_1FF260 (0x1FF260)(cam, id, base, 0x8000)). Then +0x1A0 = 1 and
// +0x194 .. +0x19C, +0x1A4 = 0. Returns cam.
#include "ps2x_decomp.h"
namespace fn_00111d10 {
PS2X_DECOMP(0x111D10, Construct_111D10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    g.st32(cam + 0, 1);
    g.st32(cam + 4, 0x68AAF0u);
    call(rdram, ctx, runtime, 0x13BDE8u, {cam + 0x158});
    g.st32(cam + 0x1A8, 0);
    g.st32(cam + 8, 0xFFFFFFFFu);
    g.st32(cam + 0xC, 0);
    for (uint32_t i = 4; i-- > 0;)
        g.st8(cam + 0x10 + i, 0);
    g.st32(cam + 0x14, 0);
    for (uint32_t at = cam + 0x154; at >= cam + 0xD8; at -= 4)
        g.st32(at, 0);
    call(rdram, ctx, runtime, 0x113AB8u, {cam});
    g.st32(cam + 0x9C, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {cam + 0xB8, 0, 0x20});
    g.st32(cam + 0xC4, 1);
    struct Name { uint32_t id, name, base; };
    static const Name kNames[] = {{0x6B44C8u, 0x68A930u, 0x68A950u}, {0x6B44D0u, 0x68A968u, 0x68A978u},
                                  {0x6B44E8u, 0x68A988u, 0x68A9A0u}, {0x6B44F0u, 0x68A9B0u, 0x68A9A0u},
                                  {0x6B44F8u, 0x68A9C8u, 0x68A9A0u}, {0x6B4500u, 0x68A9E0u, 0x68A9F0u},
                                  {0x6B4508u, 0x68AA10u, 0x68AA20u}, {0x6B4510u, 0x68AA28u, 0x68AA40u}};
    for (const Name &n : kNames)
        call(rdram, ctx, runtime, 0x1FE690u, {n.id, n.name, n.base});
    struct Listen { uint32_t id, base; };
    static const Listen kListens[] = {{0x6BF880u, 0}, {0x6BF8D0u, 0}, {0x6F8988u, 0}, {0x6F8990u, 0},
                                      {0x6F8980u, 0x68AA58u}, {0x6F8978u, 0x68AA58u}, {0x6B44C8u, 0x68A950u},
                                      {0x6B44D0u, 0x68A978u}, {0x6B44D8u, 0}, {0x6B44E0u, 0}, {0x6B4510u, 0},
                                      {0x6F86C8u, 0}};
    for (const Listen &l : kListens)
        call(rdram, ctx, runtime, 0x1FF260u, {cam, l.id, l.base, 0x8000});
    g.st32(cam + 0x1A0, 1);
    g.st32(cam + 0x194, 0);
    g.st32(cam + 0x198, 0);
    g.st32(cam + 0x19C, 0);
    g.st32(cam + 0x1A4, 0);
    ret(ctx, cam);
}
} // namespace fn_00111d10

// ===== 0x112018 Destruct_112018 (was 00112018_Destruct_112018.cpp) =====
// 0x112018 Destruct_112018(obj, x): the destructor body: the vtable 0x68AAF0 (+4) goes back in, 0x6B44C8 and
// 0x6B44D0 are taken off the listener list obj (func_1FEC30 (0x1FEC30)), the file's ids are freed with func_1FEB08
// (0x1FEB08), eight more listeners are taken off, then the base destructor func_1FF188 (0x1FF188)(obj, x)
#include "ps2x_decomp.h"
namespace fn_00112018 {
PS2X_DECOMP(0x112018, Destruct_112018, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    g.st32(obj + 4, 0x68AAF0u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6B44C8u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6B44D0u});
    const uint32_t freed[] = {0x6B44C8u, 0x6B44D0u, 0x6B4500u, 0x6B4508u, 0x6B44E8u, 0x6B44F0u, 0x6B44F8u, 0x6B4510u};
    for (const uint32_t id : freed)
        call(rdram, ctx, runtime, 0x1FEB08u, {id});
    const uint32_t listeners[] = {0x6BF880u, 0x6BF8D0u, 0x6F8988u, 0x6F8990u,
                                   0x6F8980u, 0x6F8978u, 0x6B4510u, 0x6F86C8u};
    for (const uint32_t id : listeners)
        call(rdram, ctx, runtime, 0x1FEC30u, {obj, id});
    call(rdram, ctx, runtime, 0x1FF188u, {obj, x});
    retVoid(ctx);
}
} // namespace fn_00112018

// ===== 0x112168 Remove_112168 (was 00112168_Remove_112168.cpp) =====
// 0x112168 Remove_112168(obj, item): i = the index of item among the +0xC entries of the array at +0xD8 (-1
// when absent); when item's virtual call (+0x34 slot 0x68) says yes, the first node of the list at +0x1A8 (linked by
// +8) whose +0 is item is unlinked and freed (func_2022E0 (0x2022E0)); when i is the current entry +8, item's virtual
// call slot 0x60 runs and +8 = -1; the last entry moves into slot i (slot -1 is +0xD4, as the game has it), the count
// drops, a current entry that was the last becomes i, the old last slot is cleared, and +8 = -1 when the array is now
// empty
#include "ps2x_decomp.h"
namespace fn_00112168 {
PS2X_DECOMP(0x112168, Remove_112168, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const uint32_t list = obj + 0xD8;
    int32_t index = -1;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0xC)); ++i)
    {
        if (g.ld32(list + 4 * i) == item)
        {
            index = i;
            break;
        }
    }
    const uint32_t vtable = g.ld32(item + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x68));
    const uint32_t method = g.ld32(vtable + 0x6C);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    const uint32_t owned = call(rdram, ctx, runtime, method, {item + delta});
    if (owned != 0)
    {
        uint32_t prev = 0;
        for (uint32_t node = g.ld32(obj + 0x1A8); node != 0; node = g.ld32(node + 8))
        {
            if (g.ld32(node) != item)
            {
                prev = node;
                continue;
            }
            if (node == g.ld32(obj + 0x1A8))
                g.st32(obj + 0x1A8, g.ld32(node + 8));
            if (prev != 0)
                g.st32(prev + 8, g.ld32(node + 8));
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            break;
        }
    }
    const uint32_t slot = list + 4 * static_cast<uint32_t>(index);
    if (static_cast<int32_t>(g.ld32(obj + 8)) == index)
    {
        const uint32_t current = g.ld32(slot);
        const uint32_t vtable = g.ld32(current + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x60));
        const uint32_t method = g.ld32(vtable + 0x64);
        setReg(ctx, 3, vtable);
        setReg(ctx, 5, method);
        setReg(ctx, 6, current);
        call(rdram, ctx, runtime, method, {current + delta});
        g.st32(obj + 8, 0xFFFFFFFFu);
    }
    const uint32_t count = g.ld32(obj + 0xC) - 1;
    g.st32(obj + 0xC, count);
    g.st32(slot, g.ld32(list + 4 * count));
    if (g.ld32(obj + 8) == g.ld32(obj + 0xC))
        g.st32(obj + 8, static_cast<uint32_t>(index));
    g.st32(list + 4 * g.ld32(obj + 0xC), 0);
    if (static_cast<int32_t>(g.ld32(obj + 0xC)) > 0)
    {
        ret(ctx, list + 4 * g.ld32(obj + 0xC));
        return;
    }
    g.st32(obj + 8, 0xFFFFFFFFu);
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_00112168

// ===== 0x112310 SwitchCamera_112310 (was 00112310_SwitchCamera_112310.cpp) =====
// 0x112310 SwitchCamera_112310(cam, from, to, keep): with keep, the first time (+0x2C not 1) the view of camera
// from (+0xD8[from]->+0x40, 0x40 bytes from +0x10) and its +0x54 are kept at +0x40..+0x80 (+0x30 = from, +0x2C = 1,
// +0x24 = 0); without, +0x2C = 0. A pending field of view (+0x9C) is applied to the current camera (+8): func_111B18
// (0x111B18)(+0xA8) and its method +0x34/+0x70 (0, 0); a pending move (+0xBC within 0..+0xC8) puts it at +0xCC
// (func_13C330 (0x13C330)). +0xBC = 0, camera to gets its method +0x34/+0x58, and +8 = to.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00112310 {
PS2X_DECOMP(0x112310, SwitchCamera_112310, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), keep = arg(ctx, 3);
    const uint32_t cams = cam + 0xD8;
    if (keep == 0)
        g.st32(cam + 0x2C, 0);
    else if (g.ld32(cam + 0x2C) != 1)
    {
        g.st32(cam + 0x30, from);
        g.st32(cam + 0x2C, 1);
        g.st32(cam + 0x24, 0);
        const uint32_t view = g.ld32(g.ld32(cams + (from << 2)) + 0x40);
        for (uint32_t i = 0; i < 0x40; i += 4)
            g.st32(cam + 0x40 + i, g.ld32(view + 0x10 + i));
        // v0 / v1 / a1 / a2: left by the 64-bit copies
        setReg64(ctx, 5, static_cast<uint64_t>(g.ld32(view + 0x40 + 4)) << 32 | g.ld32(view + 0x40));
        setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(view + 0x48 + 4)) << 32 | g.ld32(view + 0x48));
        g.st32(cam + 0x80, g.ld32(g.ld32(cams + (g.ld32(cam + 0x30) << 2)) + 0x54));
    }
    if (g.ld32(cam + 0x9C) == 0)
        g.st32(cam + 0xBC, 0);
    else
    {
        g.st32(cam + 0x9C, 0);
        ctx->f[12] = g.ldf(cam + 0xA8);
        const float zero = 0.0f;
        call(rdram, ctx, runtime, 0x111B18u, {g.ld32(cams + (g.ld32(cam + 8) << 2))});
        ctx->f[12] = zero;
        const uint32_t now = g.ld32(cams + (g.ld32(cam + 8) << 2));
        setReg(ctx, 6, now); // a2: the camera, left in a2
        const uint32_t vtable = g.ld32(now + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x70));
        const uint32_t method = g.ld32(vtable + 0x74);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, method);
        call(rdram, ctx, runtime, method, {now + delta, 0});
        ctx->f[1] = g.ldf(cam + 0xBC);
        if (setCC(ctx, FPU_C_OLT_S(zero, ctx->f[1])))
        {
            ctx->f[0] = g.ldf(cam + 0xC8);
            if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1])))
            {
                const uint32_t at = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(cams + (g.ld32(cam + 8) << 2))});
                for (uint32_t i = 0; i < 0xC; i += 4)
                    g.st32(at + i, g.ld32(cam + 0xCC + i));
                g.stf(cam + 0xBC, zero);
            }
        }
        g.st32(cam + 0xBC, 0);
    }
    const uint32_t next = g.ld32(cams + (to << 2));
    const uint32_t vtable2 = g.ld32(next + 0x34);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x58));
    const uint32_t method2 = g.ld32(vtable2 + 0x5C);
    setReg(ctx, 3, vtable2);
    setReg(ctx, 2, method2);
    call(rdram, ctx, runtime, method2, {next + delta2, next});
    g.st32(cam + 8, to);
    retVoid(ctx);
}
} // namespace fn_00112310

// ===== 0x1124F8 OnCameraMessage_1124F8 (was 001124f8_OnCameraMessage_1124F8.cpp) =====
// 0x1124F8 OnCameraMessage_1124F8(cam, msg): the camera manager's message handler (msg +0 = id, +4 = data).
// Until it has views (+0xC <= 0 or the current view +8 < 0) it only draws (*0x6F8978): the view's camera (data +0xC)
// is cleared to the colour +0x10 (alpha 0, or all 0 with +0x14; RwCameraClear_225070 with 7 or 6 by +0x1A0), its
// frame set to identity (RwFrameSetIdentity_226810, LinkIntoList731084_2264B8) and the world drawn between
// RwCameraBeginUpdate_224E88 / RwCameraEndUpdate_224E68 (NotifyAll_1AE420), handles *0x6F8910 / *0x6F8918 told
// before and inside (NotifyAndRelease_1FF460, unless empty: *0x701A70 or nothing behind them). With views:
// *0x6BF880 resets the shake/fade state (+0x20..+0x78; flags +0x4C |= 0x20003); *0x6B44D0 answers the view in use
// (data = the +0x40 of the first override +0x1A8, else of view +8 in the array +0xD8, else view 0 after method 0x58
// of +0xD8 with +8 = 0); *0x6B44C8 keeps 0x3C bytes of data at +0x158; *0x6F8978 updates (dt = data +8 when data
// +0x10: SumOverList338650_161948, SetGlobalFloat33E708_1E4778, CopyPartIfOverC8_113DB8, UpdateCamera_113718 for
// view +8 and each override, ShakeTargetPoint_112C70, StepFade_113EB0, StepFovBlend_112E58) and draws
// (RenderView_1132F0); *0x6B44D8 starts a zoom (method 0x50 of the view into +0xB0/+0xB4; unless +0xB0 is 0:
// +0xAC / +0x90 from data (1 / data +4) or 1, the view's fov +0x58 into +0xA4 (and +0xA8 the first time),
// +0xA0 = atan(+0xAC * 8/3 * 1.25 / +0xB0) in degrees, +0x9C = 1, +0xB4 = data +8 when over 0); *0x6B44E0 ends
// it (when +0x9C); *0x6B4510 sets a look-at point (+0xB8.. from data, the view's GetPart40_13C330 into +0xCC);
// *0x6BF8D0 moves +0x158 by data; and then *0x6F86C8 sends the view's "Msg" data (+0x60 +0x14) and its method
// 0x80 / 0x78 "Dat" block (FindOrCreate_6B4144_1F48D0, FindOrAddByName_1F4F58 in *0x338308, Call1F5080Mode7
// _1F4C58 / Mode8_1F4CA8), or with none clears "Dat" (Call1F4EE0ByName_1F4E98, its method 8 with 3).PS2RECOMP-QUIRK:
// the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001124f8 {
PS2X_DECOMP(0x1124F8, OnCameraMessage_1124F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t color = frame.at(0), note = frame.at(0x10);
    const uint32_t id = g.ld32(msg);
    const uint32_t views = cam + 0xD8;
    auto vcall = [&](uint32_t obj, uint32_t vtable, uint32_t slot, std::initializer_list<uint32_t> rest) {
        // a method call; `rest` goes in a1.. as the game leaves them
        int reg = 5;
        for (uint32_t v : rest)
            setReg(ctx, reg++, v);
        const uint32_t self = obj + static_cast<int16_t>(g.ld16(vtable + slot));
        return call(rdram, ctx, runtime, g.ld32(vtable + slot + 4), {self});
    };

    if (static_cast<int32_t>(g.ld32(cam + 0xC)) <= 0 || static_cast<int32_t>(g.ld32(cam + 8)) < 0)
    {
        // no views yet: only draw
        if (id != g.ld32(0x6F8978u))
        {
            setReg(ctx, 2, 0x700000u);
            retVoid(ctx);
            return;
        }
        const uint32_t view = g.ld32(msg + 4);
        for (uint32_t i = 0; i < 4; ++i)
            g.st8(color + i, g.ld8(cam + 0x10 + i));
        if (g.ld32(cam + 0x14) == 0)
            g.st8(color + 3, 0);
        else
            for (uint32_t i = 0; i < 4; ++i)
                g.st8(color + i, 0);
        call(rdram, ctx, runtime, 0x225070u, {g.ld32(view + 0xC), color, g.ld32(cam + 0x1A0) != 0 ? 7u : 6u});
        const uint32_t camFrame = g.ld32(g.ld32(view + 0xC) + 4);
        call(rdram, ctx, runtime, 0x226810u, {camFrame});
        call(rdram, ctx, runtime, 0x2264B8u, {camFrame});
        auto tell = [&](uint32_t handle, uint32_t data, int handleReg) {
            // a handle that is empty (*0x701A70) or has nothing behind it is skipped, its registers left
            if (handle == g.ld32(0x701A70u) || g.ld32(handle) == 0)
            {
                setReg(ctx, handleReg, handle);
                setReg(ctx, handleReg == 5 ? 6 : 5, data);
                return;
            }
            g.st32(note, handle);
            g.st32(note + 4, data);
            call(rdram, ctx, runtime, 0x1FF460u, {note});
        };
        tell(g.ld32(0x6F8910u), g.ld32(msg + 4), 5);
        if (call(rdram, ctx, runtime, 0x224E88u, {g.ld32(view + 0xC)}) == 0)
        {
            setReg(ctx, 2, 0x700000u);
            retVoid(ctx);
            return;
        }
        tell(g.ld32(0x6F8918u), g.ld32(msg + 4), 6);
        call(rdram, ctx, runtime, 0x1AE420u, {g.ld32(view + 0xC)});
        call(rdram, ctx, runtime, 0x224E68u, {g.ld32(view + 0xC)});
        retVoid(ctx);
        return;
    }

    auto viewAt = [&](uint32_t index) { return g.ld32(views + index * 4); };
    if (id == g.ld32(0x6BF880u))
    {
        // reset the shake / fade state
        g.st32(cam + 0x30, 0xFFFFFFFFu);
        g.st32(cam + 0x24, 0);
        g.st32(cam + 0x28, 0);
        g.st32(cam + 0x2C, 0);
        g.stf(cam + 0x20, 1.0f);
        g.stf(cam + 0x68, 1.0f);
        g.stf(cam + 0x54, 1.0f);
        g.stf(cam + 0x40, 1.0f);
        for (uint32_t o : {0x50u, 0x48u, 0x44u, 0x64u, 0x60u, 0x58u, 0x74u, 0x78u, 0x70u})
            g.st32(cam + o, 0);
        const uint32_t flags = g.ld32(cam + 0x4C) | 0x20003u;
        g.st32(cam + 0x4C, flags);
        setReg(ctx, 2, flags);
        ctx->f[0] = 1.0f;
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B44D0u))
    {
        // which view is in use
        g.st32(msg + 4, 0);
        const uint32_t overrides = g.ld32(cam + 0x1A8);
        const uint32_t first = overrides != 0 ? g.ld32(overrides) : 0u;
        if (first != 0)
        {
            setReg(ctx, 2, g.ld32(first + 0x40));
            g.st32(msg + 4, g.ld32(first + 0x40));
            retVoid(ctx);
            return;
        }
        const uint32_t view = viewAt(g.ld32(cam + 8));
        if (view != 0)
        {
            setReg(ctx, 2, g.ld32(view + 0x40));
            g.st32(msg + 4, g.ld32(view + 0x40));
            retVoid(ctx);
            return;
        }
        // fall back to view 0
        const uint32_t view0 = g.ld32(cam + 0xD8);
        g.st32(cam + 8, 0);
        if (view0 == 0)
        {
            setReg(ctx, 2, 0);
            retVoid(ctx);
            return;
        }
        vcall(view0, g.ld32(view0 + 0x34), 0x58, {view0});
        const uint32_t index = g.ld32(cam + 8);
        g.st32(msg + 4, g.ld32(viewAt(index) + 0x40));
        setReg(ctx, 2, views + index * 4);
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B44C8u))
    {
        // keep 0x3C bytes of data at +0x158
        const uint32_t data = g.ld32(msg + 4);
        for (uint32_t o = 0; o < 0x38; o += 8)
            g.stu64(cam + 0x158 + o, g.ldu64(data + o));
        g.st32(cam + 0x190, g.ld32(data + 0x38));
        setReg(ctx, 2, data);
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6F8978u))
    {
        // update and draw
        const uint32_t data = g.ld32(msg + 4);
        const float dt = g.ld32(data + 0x10) != 0 ? g.ldf(data + 8) : 0.0f;
        ctx->f[12] = dt;
        call(rdram, ctx, runtime, 0x161948u);
        ctx->f[12] = FPU_ADD_S(ctx->f[0], 0.0f);
        call(rdram, ctx, runtime, 0x1E4778u);
        call(rdram, ctx, runtime, 0x113DB8u, {cam});
        ctx->f[12] = dt;
        call(rdram, ctx, runtime, 0x113718u, {cam, g.ld32(cam + 8)});
        for (uint32_t fn : {0x112C70u, 0x113EB0u, 0x112E58u})
        {
            ctx->f[12] = dt;
            call(rdram, ctx, runtime, fn, {cam});
        }
        for (uint32_t node = g.ld32(cam + 0x1A8); node != 0; node = g.ld32(node + 8))
        {
            ctx->f[12] = dt;
            call(rdram, ctx, runtime, 0x113718u, {cam, g.ld32(node + 4)});
        }
        call(rdram, ctx, runtime, 0x1132F0u, {cam, msg});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B44D8u))
    {
        // start a zoom
        const uint32_t view = viewAt(g.ld32(cam + 8));
        vcall(view, g.ld32(view + 0x34), 0x50, {cam + 0xB0, cam + 0xB4, view});
        if (setCC(ctx, FPU_C_EQ_S(g.ldf(cam + 0xB0), 0.0f)))
        {
            ctx->f[0] = 0.0f;
            retVoid(ctx);
            return;
        }
        const uint32_t data = g.ld32(msg + 4);
        if (data != 0)
        {
            g.stf(cam + 0xAC, g.ldf(data));
            g.stf(cam + 0x90, FPU_DIV_S(1.0f, g.ldf(data + 4)));
        }
        else
        {
            g.stf(cam + 0x90, 1.0f);
            g.stf(cam + 0xAC, 1.0f);
        }
        const float fov = g.ldf(viewAt(g.ld32(cam + 8)) + 0x58);
        g.stf(cam + 0xA4, fov);
        if (g.ld32(cam + 0x9C) == 0)
            g.stf(cam + 0xA8, fov);
        const float scaled = FPU_MUL_S(FPU_MUL_S(g.ldf(cam + 0xAC), asFloat(0x402AAAABu)), 1.25f);
        ctx->f[12] = FPU_DIV_S(scaled, g.ldf(cam + 0xB0));
        call(rdram, ctx, runtime, 0x26C020u); // Atanf
        g.st32(cam + 0x98, 0);
        g.st32(cam + 0x9C, 1);
        g.st32(cam + 0x94, 0);
        g.stf(cam + 0xA0, FPU_MUL_S(ctx->f[0], asFloat(0x42652EE0u)));
        const float limit = g.ldf(data + 8);
        if (setCC(ctx, FPU_C_LT_S(g.ldf(cam + 0x98), limit)))
            g.stf(cam + 0xB4, limit);
        ctx->f[0] = limit;
        setReg(ctx, 2, 1);
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B44E0u))
    {
        // end the zoom
        if (g.ld32(cam + 0x9C) == 0)
        {
            setReg(ctx, 2, 0);
            retVoid(ctx);
            return;
        }
        const uint32_t data = g.ld32(msg + 4);
        g.stf(cam + 0x90, data != 0 ? FPU_DIV_S(1.0f, g.ldf(data + 4)) : 1.0f);
        const uint32_t slot = cam + g.ld32(cam + 8) * 4;
        g.stf(cam + 0xA0, g.ldf(cam + 0xA8));
        const float fov = g.ldf(g.ld32(slot + 0xD8) + 0x58);
        g.stf(cam + 0xA4, fov);
        ctx->f[0] = fov;
        g.st32(cam + 0x94, 0);
        g.st32(cam + 0x98, 0);
        setReg(ctx, 2, slot);
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B4510u))
    {
        // a point to look at
        const uint32_t data = g.ld32(msg + 4);
        const uint32_t slot = cam + g.ld32(cam + 8) * 4;
        g.stf(cam + 0xB8, g.ldf(data));
        g.stf(cam + 0xBC, g.ldf(data + 4));
        g.stf(cam + 0xC0, g.ldf(data + 8));
        g.st32(cam + 0xC8, 0);
        g.st32(cam + 0xC4, g.ld32(data + 0xC));
        const uint32_t part = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(slot + 0xD8), slot});
        g.stu64(cam + 0xCC, g.ldu64(part));
        g.st32(cam + 0xD4, g.ld32(part + 8));
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6BF8D0u))
    {
        // move the kept point by data
        const uint32_t data = g.ld32(msg + 4);
        const float x = g.ldf(cam + 0x158), dx = g.ldf(data), y = g.ldf(cam + 0x15C), z = g.ldf(cam + 0x160);
        g.stf(cam + 0x158, FPU_ADD_S(x, dx));
        g.stf(cam + 0x15C, FPU_ADD_S(y, g.ldf(data + 4)));
        ctx->f[0] = g.ldf(data + 8);
        g.stf(cam + 0x160, FPU_ADD_S(z, ctx->f[0]));
    }
    if (g.ld32(msg) != g.ld32(0x6F86C8u))
    {
        setReg(ctx, 2, 0x700000u);
        retVoid(ctx);
        return;
    }

    // send the view's messages
    const uint32_t overrides = g.ld32(cam + 0x1A8);
    uint32_t view = overrides != 0 ? g.ld32(overrides) : 0u;
    if (view == 0)
        view = viewAt(g.ld32(cam + 8));
    const uint32_t msgData = g.ld32(view + 0x60) != 0 ? g.ld32(g.ld32(view + 0x60) + 0x14) : 0u;
    const uint32_t names = g.ld32(0x338308u);
    auto block = [&](uint32_t want) -> uint32_t {
        // FindOrCreate_6B4144, then FindOrAddByName in *0x338308
        const uint32_t root = call(rdram, ctx, runtime, 0x1F48D0u);
        if (root == 0)
            return 0;
        return call(rdram, ctx, runtime, 0x1F4F58u, {root, names, want});
    };
    {
        const uint32_t root = call(rdram, ctx, runtime, 0x1F48D0u);
        if (root == 0)
            setReg(ctx, 5, names);
        else if (const uint32_t node = call(rdram, ctx, runtime, 0x1F4F58u, {root, names, 1}); node == 0)
            setReg(ctx, 5, 0x68AAE0u);
        else
            call(rdram, ctx, runtime, 0x1F4C58u, {node, 0x68AAE0u, msgData});
    }
    const int32_t count = static_cast<int32_t>(vcall(view, g.ld32(view + 0x34), 0x80, {}));
    if (count > 0)
    {
        const uint32_t list = vcall(view, g.ld32(view + 0x34), 0x78, {});
        if (list == 0)
        {
            setReg(ctx, 2, 0x690000u);
            retVoid(ctx);
            return;
        }
        const uint32_t node = block(1);
        if (node != 0)
            call(rdram, ctx, runtime, 0x1F4CA8u, {node, 0x68AAE8u, list, static_cast<uint32_t>(count)});
        retVoid(ctx);
        return;
    }
    const uint32_t node = block(0);
    if (node == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t dat = call(rdram, ctx, runtime, 0x1F4E98u, {node, 0x68AAE8u, 1});
    if (dat == 0)
    {
        retVoid(ctx);
        return;
    }
    vcall(dat, g.ld32(dat + 0x24), 8, {3, dat});
    retVoid(ctx);
}
} // namespace fn_001124f8

// ===== 0x112C70 ShakeTargetPoint (was 00112c70_ShakeTargetPoint.cpp) =====
// 0x112C70 ShakeTargetPoint(obj, dt f12): when Global339CE0 (0x1D7550) is set and the shake time obj->+0xBC
// is running (0 < obj->+0xC8 < it): the point GetPart40 (0x13C330)(obj->+0xD8[obj->+8]) is saved at obj->+0xCC and
// moved by two random amounts (rand 0x281910, -256..255 / 256) along the +0x20 and +0x10 axes of that part's +0x40,
// scaled by obj->+0xB8 * fade^2 (fade = 1 - elapsed / time when obj->+0xC4 is set, else 1); the elapsed time
// grows by dt; returns the last random amount (or the early result)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00112c70 {
PS2X_DECOMP(0x112C70, ShakeTargetPoint, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = farg(ctx, 0);
    call(rdram, ctx, runtime, 0x1D7550u);
    if (reg64(ctx, 2) == 0)
    {
        retVoid(ctx);
        return;
    }
    const float time = g.ldf(obj + 0xBC);
    ctx->f[0] = time;
    if (!setCC(ctx, FPU_C_LT_S(0.0f, time)))
    {
        retVoid(ctx);
        return;
    }
    const float elapsed = g.ldf(obj + 0xC8);
    if (!setCC(ctx, FPU_C_LT_S(elapsed, time)))
    {
        retVoid(ctx);
        return;
    }
    if (setCC(ctx, FPU_C_LT_S(time, elapsed)))
    {
        g.stf(obj + 0xBC, 0.0f);
        retVoid(ctx);
        return;
    }
    const uint32_t parts = obj + 0xD8;
    const uint32_t point = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(parts + g.ld32(obj + 8) * 4)});
    const uint32_t axes = g.ld32(g.ld32(parts + g.ld32(obj + 8) * 4) + 0x40);
    g.stu64(obj + 0xCC, g.ldu64(point));
    g.st32(obj + 0xD4, g.ld32(point + 8));
    float fade = 1.0f;
    if (g.ld32(obj + 0xC4) != 0)
        fade = FPU_SUB_S(1.0f, FPU_DIV_S(g.ldf(obj + 0xC8), g.ldf(obj + 0xBC)));
    const float size = FPU_MUL_S(FPU_MUL_S(g.ldf(obj + 0xB8), fade), fade);
    const int32_t r1 = static_cast<int32_t>(call(rdram, ctx, runtime, 0x281910u) & 0x1FF) - 0x100;
    const int32_t r2 = static_cast<int32_t>(call(rdram, ctx, runtime, 0x281910u) & 0x1FF) - 0x100;
    const float k = asFloat(0x3B800000u); // 1/256
    const float a = FPU_MUL_S(FPU_MUL_S(FPU_CVT_S_W(static_cast<uint32_t>(r1)), k), size);
    const float b = FPU_MUL_S(FPU_MUL_S(FPU_CVT_S_W(static_cast<uint32_t>(r2)), k), size);
    float x = g.ldf(point + 0), y = g.ldf(point + 4), z = g.ldf(point + 8);
    x = FPU_ADD_S(x, FPU_MUL_S(g.ldf(axes + 0x20), a));
    g.stf(point + 0, x);
    y = FPU_ADD_S(y, FPU_MUL_S(g.ldf(axes + 0x24), a));
    g.stf(point + 4, y);
    z = FPU_ADD_S(z, FPU_MUL_S(g.ldf(axes + 0x28), a));
    g.stf(point + 8, z);
    x = FPU_ADD_S(x, FPU_MUL_S(g.ldf(axes + 0x10), b));
    g.stf(point + 0, x);
    y = FPU_ADD_S(y, FPU_MUL_S(g.ldf(axes + 0x14), b));
    g.stf(point + 4, y);
    z = FPU_ADD_S(z, FPU_MUL_S(g.ldf(axes + 0x18), b));
    g.stf(point + 8, z);
    ctx->f[0] = FPU_ADD_S(g.ldf(obj + 0xC8), dt);
    g.stf(obj + 0xC8, ctx->f[0]);
    ret(ctx, static_cast<uint32_t>(r2));
}
} // namespace fn_00112c70

// ===== 0x112E58 StepFovBlend_112E58 (was 00112e58_StepFovBlend_112E58.cpp) =====
// 0x112E58 StepFovBlend_112E58(cam): while a blend runs (+0x9C), the current camera (+0xD8[+8]) gets the field of
// view +0xA4 + (+0xA0 - +0xA4) * t (+0x98) (func_113E48 (0x113E48)(+0x90) first, then func_111B18 (0x111B18)), and
// its
// method +0x34/+0x70 (1) takes a weight eased by (1 - (1 - +0x94)^2) between +0xB4 and 0.5625 * +0xB4 (the other way
// when
// +0xA0 == +0xA8). At t = 1 with +0xA0 == +0xA8 the blend ends (+0x9C = 0) and the method is called again with (0,
// 0).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00112e58 {
PS2X_DECOMP(0x112E58, StepFovBlend_112E58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0);
    if (g.ld32(cam + 0x9C) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const bool same = setCC(ctx, FPU_C_EQ_S(g.ldf(cam + 0xA0), g.ldf(cam + 0xA8)));
    call(rdram, ctx, runtime, 0x113E48u, {cam + 0x90});
    const uint32_t views = cam + 0xD8;
    ctx->f[1] = g.ldf(cam + 0xA4);
    ctx->f[0] = g.ldf(cam + 0x98);
    ctx->f[12] = FPU_SUB_S(g.ldf(cam + 0xA0), ctx->f[1]);
    ctx->f[12] = FPU_MUL_S(ctx->f[12], ctx->f[0]);
    ctx->f[12] = FPU_ADD_S(ctx->f[12], ctx->f[1]);
    call(rdram, ctx, runtime, 0x111B18u, {g.ld32(views + (g.ld32(cam + 8) << 2))});
    ctx->f[3] = 1.0f;
    ctx->f[0] = g.ldf(cam + 0x94);
    ctx->f[2] = 0.75f;
    ctx->f[12] = FPU_SUB_S(ctx->f[3], ctx->f[0]);
    ctx->f[4] = g.ldf(cam + 0xB4);
    ctx->f[1] = FPU_MUL_S(ctx->f[4], ctx->f[2]);
    ctx->f[0] = FPU_MUL_S(ctx->f[12], ctx->f[12]);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[2]);
    ctx->f[12] = FPU_SUB_S(ctx->f[3], ctx->f[0]);
    if (same)
    {
        ctx->f[0] = FPU_SUB_S(ctx->f[4], ctx->f[1]);
        ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[12]);
        ctx->f[12] = FPU_ADD_S(ctx->f[0], ctx->f[1]);
    }
    else
    {
        ctx->f[0] = FPU_SUB_S(ctx->f[1], ctx->f[4]);
        ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[12]);
        ctx->f[12] = FPU_ADD_S(ctx->f[0], ctx->f[4]);
    }
    const uint32_t view = g.ld32(views + (g.ld32(cam + 8) << 2));
    setReg(ctx, 6, view); // a2: the camera, left in a2
    const uint32_t vtable = g.ld32(view + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x70));
    const uint32_t method = g.ld32(vtable + 0x74);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {view + delta, 1});
    ctx->f[1] = g.ldf(cam + 0x98);
    ctx->f[0] = 1.0f;
    if (!setCC(ctx, FPU_C_EQ_S(ctx->f[1], ctx->f[0])))
    {
        retVoid(ctx);
        return;
    }
    if (!same)
    {
        setReg(ctx, 5, 0); // a1: set in the branch's delay slot
        retVoid(ctx);
        return;
    }
    g.st32(cam + 0x9C, 0);
    ctx->f[12] = 0.0f;
    const uint32_t last = g.ld32(views + (g.ld32(cam + 8) << 2));
    setReg(ctx, 6, last); // a2: the camera, left in a2
    const uint32_t vtable2 = g.ld32(last + 0x34);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x70));
    const uint32_t method2 = g.ld32(vtable2 + 0x74);
    setReg(ctx, 3, vtable2);
    setReg(ctx, 2, method2);
    call(rdram, ctx, runtime, method2, {last + delta2, 0});
    retVoid(ctx);
}
} // namespace fn_00112e58

// ===== 0x112FB8 GetBlendedPose (was 00112fb8_GetBlendedPose.cpp) =====
// 0x112FB8 GetBlendedPose(obj, out): the matrix to draw obj with: with a pose override (obj->+0x1A8)->+0 its
// +0x40 + 0x10, or without blending (obj->+0x2C clear) that of the current part obj->+0xD8[obj->+8]; else out is
// built from the part's matrix and the one at obj->+0x50 blended by obj->+0x28: row 3 and the forward row 2 (then
// normalised, Vec3Normalize (0x24EA20)) and the up row 1 are blended, row 0 = row 1 x row 2 (normalised) and row 1 =
// row 2 x row 0; returns out

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00112fb8 {
PS2X_DECOMP(0x112FB8, GetBlendedPose, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    const uint64_t outWhole = reg64(ctx, 5);
    const uint32_t pose = g.ld32(obj + 0x1A8);
    const uint32_t over = pose != 0 ? g.ld32(pose) : 0;
    if (over != 0)
    {
        ret(ctx, g.ld32(over + 0x40) + 0x10);
        return;
    }
    const uint32_t part = g.ld32(g.ld32(obj + 0xD8 + g.ld32(obj + 8) * 4) + 0x40);
    if (g.ld32(obj + 0x2C) == 0)
    {
        ret(ctx, part + 0x10);
        return;
    }
    // dst = a + (b - a) * blend, worked through dst in memory as the game does
    auto blendRow = [&](uint32_t dst, uint32_t a, uint32_t b) {
        const float t = g.ldf(obj + 0x28);
        for (uint32_t c = 0; c < 12; c += 4)
            g.stf(dst + c, FPU_SUB_S(g.ldf(b + c), g.ldf(a + c)));
        for (uint32_t c = 0; c < 12; c += 4)
            g.stf(dst + c, FPU_MUL_S(g.ldf(dst + c), t));
        for (uint32_t c = 0; c < 12; c += 4)
            g.stf(dst + c, FPU_ADD_S(g.ldf(dst + c), g.ldf(a + c)));
    };
    // dst = p x q, each part stored before the next is worked out
    auto cross = [&](uint32_t dst, uint32_t p, uint32_t q) {
        g.stf(dst + 0, FPU_SUB_S(FPU_MUL_S(g.ldf(p + 4), g.ldf(q + 8)), FPU_MUL_S(g.ldf(p + 8), g.ldf(q + 4))));
        g.stf(dst + 4, FPU_SUB_S(FPU_MUL_S(g.ldf(p + 8), g.ldf(q + 0)), FPU_MUL_S(g.ldf(p + 0), g.ldf(q + 8))));
        ctx->f[0] = FPU_SUB_S(FPU_MUL_S(g.ldf(p + 0), g.ldf(q + 4)), FPU_MUL_S(g.ldf(p + 4), g.ldf(q + 0)));
        g.stf(dst + 8, ctx->f[0]);
    };
    blendRow(out + 0x30, obj + 0x70, part + 0x40);
    blendRow(out + 0x20, obj + 0x60, part + 0x30);
    call(rdram, ctx, runtime, 0x24EA20u, {out + 0x20, out + 0x20});
    blendRow(out + 0x10, obj + 0x50, part + 0x20);
    cross(out + 0x00, out + 0x10, out + 0x20);
    setReg64(ctx, 4, outWhole);
    setReg64(ctx, 5, outWhole);
    call(rdram, ctx, runtime, 0x24EA20u);
    cross(out + 0x10, out + 0x20, out + 0x00);
    setReg64(ctx, 2, outWhole);
    retVoid(ctx);
}
} // namespace fn_00112fb8

// ===== 0x1132F0 RenderView_1132F0 (was 001132f0_RenderView_1132F0.cpp) =====
// 0x1132F0 RenderView_1132F0(obj, msg): draws obj's camera view for the render messages 0x6F8978 / 0x6F8980
// (msg = {id, view}; others leave). Picks obj's track +0x198 when it changed (0x338310, PickTrack_1B24A0 (0x1B24A0));
// if
// the current camera animation (+0xD8 + 4 * +8) is gone it falls back to the first (+8 = 0, its vtable +0x34 slot
// 0x58
// method), and leaves when there is none or the view has no camera (+0xC). The camera frame takes the attached
// object's
// matrix (+0x1A8) or the blended pose (GetBlendedPose_112FB8 (0x112FB8)) (RwFrameTransform_2267A0 (0x2267A0)), the
// view window (ScaleAspect_225158_1DA998 (0x1DA998)) gets the animation's +0x5C and its +0x54 (or the attached one's,
// or
// blended with +0x80 by +0x28 when +0x2C is set). Then RwCameraClear_225070 (0x225070) with obj's colour +0x10 (rgb 0
// when +0x14 is set, alpha 0; flags 7, or 6 when +0x1A0 is 0), the frame matrix made orthonormal when it is out of
// limits (InLimits2B4740_2B4740 (0x2B4740), OrthonormalizeMatrixCall_24B6F0 (0x24B6F0), MatrixOptimize24B528_24B528
// (0x24B528)), a notice through 0x6F8910, and the world drawn from the frame set to identity (the matrix kept on the
// stack, RwFrameSetIdentity_226810 (0x226810), LinkIntoList731084_2264B8 (0x2264B8)) between
// RwCameraBeginUpdate_224E88
// (0x224E88) / RwCameraEndUpdate_224E68 (0x224E68) (a notice through 0x6F8918, NotifyAll_1AE420 (0x1AE420)); the
// matrix
// goes back after.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001132f0 {
PS2X_DECOMP(0x1132F0, RenderView_1132F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x110);
    const uint32_t clearColour = frame.at(0x40), saved = frame.at(0x50), notice = frame.at(0xA0);
    const uint32_t id = g.ld32(msg + 0), view = g.ld32(msg + 4);
    if (id != g.ld32(0x6F8978u) && id != g.ld32(0x6F8980u))
    {
        ret(ctx, 0x700000u); // v0: left from a lui
        return;
    }
    const uint32_t track = g.ld32(obj + 0x198);
    if (track != g.ld32(0x338310u))
    {
        g.st32(0x338310u, track);
        call(rdram, ctx, runtime, 0x1B24A0u, {g.ld32(0x339168u)});
    }
    const uint32_t index = g.ld32(obj + 0x8);
    if (g.ld32(obj + 0xD8 + 4 * index) == 0)
    {
        const uint32_t first = g.ld32(obj + 0xD8);
        g.st32(obj + 0x8, 0);
        if (first == 0)
        {
            ret(ctx, index << 2);
            return;
        }
        const uint32_t vtable = g.ld32(first + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58));
        const uint32_t method = g.ld32(vtable + 0x5C);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {first + delta, first});
    }
    const uint32_t camera = g.ld32(view + 0xC);
    if (camera == 0)
    {
        ret(ctx, 0);
        return;
    }
    // the camera frame's matrix: the attached object's, or the blended pose
    const uint32_t attached = g.ld32(obj + 0x1A8);
    const uint32_t holder = attached != 0 ? g.ld32(attached) : 0u;
    uint32_t pose;
    if (holder != 0)
        pose = g.ld32(holder + 0x40) + 0x10;
    else
        pose = call(rdram, ctx, runtime, 0x112FB8u, {obj, frame.at(0)});
    call(rdram, ctx, runtime, 0x2267A0u, {g.ld32(g.ld32(view + 0xC) + 4), pose, 0});
    const uint32_t anim = g.ld32(obj + 0xD8 + 4 * g.ld32(obj + 0x8));
    ctx->f[13] = g.ldf(anim + 0x5C);
    const uint32_t holderNow = g.ld32(obj + 0x1A8) != 0 ? g.ld32(g.ld32(obj + 0x1A8)) : 0u;
    if (holderNow != 0)
    {
        ctx->f[12] = g.ldf(holderNow + 0x54);
    }
    else if (g.ld32(obj + 0x2C) == 0)
    {
        ctx->f[12] = g.ldf(anim + 0x54);
    }
    else
    {
        // blended: from +0x80 toward the animation's by +0x28
        const float base = g.ldf(obj + 0x80);
        ctx->f[2] = base;
        ctx->f[1] = g.ldf(obj + 0x28);
        ctx->f[0] = FPU_MUL_S(FPU_SUB_S(g.ldf(anim + 0x54), base), ctx->f[1]);
        ctx->f[12] = FPU_ADD_S(ctx->f[0], base);
    }
    call(rdram, ctx, runtime, 0x1DA998u, {g.ld32(obj + 0x198), g.ld32(view + 0xC)});
    // the clear colour: obj's, rgb 0 when +0x14 is set, alpha 0
    g.st32(clearColour, g.ld32(obj + 0x10));
    if (g.ld32(obj + 0x14) != 0)
        for (uint32_t b = 0; b < 3; ++b)
            g.st8(clearColour + b, 0);
    g.st8(clearColour + 3, 0);
    const uint32_t clearFlags = g.ld32(obj + 0x1A0) == 0 ? 6u : 7u;
    call(rdram, ctx, runtime, 0x225070u, {g.ld32(view + 0xC), clearColour, clearFlags});
    g.st32(g.ld32(g.ld32(view + 0xC) + 4) + 0x1C, 3);
    const uint32_t camFrame = g.ld32(g.ld32(view + 0xC) + 4);
    // copies the frame matrix (+0x10, 0x40 bytes) to or from the stack
    auto saveMatrix = [&](uint32_t from) {
        for (uint32_t o = 0; o < 0x40; o += 4)
            g.st32(saved + o, g.ld32(from + 0x10 + o));
    };
    if (call(rdram, ctx, runtime, 0x2B4740u, {camFrame + 0x10}) == 0)
    {
        saveMatrix(camFrame);
        setReg64(ctx, 6, g.ld64(camFrame + 0x40)); // a2 / a3: left by the copy
        setReg64(ctx, 7, g.ld64(camFrame + 0x48));
        call(rdram, ctx, runtime, 0x24B6F0u, {camFrame + 0x10, saved});
    }
    call(rdram, ctx, runtime, 0x24B528u, {g.ld32(g.ld32(view + 0xC) + 4) + 0x10, 0});
    const uint32_t kNone = 0x701A70u; // the empty handle
    const uint32_t before = g.ld32(0x6F8910u), viewNow = g.ld32(msg + 4);
    setReg(ctx, 5, before);
    setReg(ctx, 6, viewNow);
    if (before != g.ld32(kNone) && g.ld32(before) != 0)
    {
        g.st32(saved + 0, before);
        g.st32(saved + 4, viewNow);
        call(rdram, ctx, runtime, 0x1FF460u, {saved});
    }
    // draw with the frame at identity, the matrix kept on the stack
    const uint32_t drawFrame = g.ld32(g.ld32(view + 0xC) + 4);
    saveMatrix(drawFrame);
    setReg64(ctx, 5, g.ld64(drawFrame + 0x40)); // a1 / a2: left by the copy
    setReg64(ctx, 6, g.ld64(drawFrame + 0x48));
    call(rdram, ctx, runtime, 0x226810u, {drawFrame});
    call(rdram, ctx, runtime, 0x2264B8u, {drawFrame});
    if (call(rdram, ctx, runtime, 0x224E88u, {g.ld32(view + 0xC)}) != 0)
    {
        const uint32_t during = g.ld32(0x6F8918u), viewAgain = g.ld32(msg + 4);
        setReg(ctx, 5, viewAgain);
        setReg(ctx, 6, during);
        if (during != g.ld32(kNone) && g.ld32(during) != 0)
        {
            g.st32(notice + 0, during);
            g.st32(notice + 4, viewAgain);
            call(rdram, ctx, runtime, 0x1FF460u, {notice});
        }
        call(rdram, ctx, runtime, 0x1AE420u, {g.ld32(view + 0xC)});
        call(rdram, ctx, runtime, 0x224E68u, {g.ld32(view + 0xC)});
    }
    for (uint32_t o = 0; o < 0x40; o += 4)
        g.st32(drawFrame + 0x10 + o, g.ld32(saved + o));
    setReg64(ctx, 5, g.ld64(saved + 0x38)); // a1 / a3: left by the copy back
    setReg64(ctx, 7, g.ld64(saved + 0x20));
    call(rdram, ctx, runtime, 0x2264B8u, {drawFrame});
    retVoid(ctx);
}
} // namespace fn_001132f0

// ===== 0x113718 UpdateCamera_113718 (was 00113718_UpdateCamera_113718.cpp) =====
// 0x113718 UpdateCamera_113718(cam, index, f12 dt): with no camera at +0xD8[index] while it is the current one
// (+8), the current is reset to 0 and camera 0 gets its method +0x34/+0x58 (nothing happens without a camera 0). A
// pending field of view (+0x9C) sets flag 0x20 of +0x18C and the weight +0x190 (1 - +0x98 when +0xA0 == +0xA8, else
// 1),
// otherwise both are cleared. While the player's target (func_1D8030 (0x1D8030)()->+0x14) passes func_137A60
// (0x137A60), the game state (*0x339168)->+0x150 is 0x1B and the message *0x6CBDA8 (func_1FF460 (0x1FF460)) has bit
// 0x400, the camera's method +0x34/+0x48 (cam + 0x158, dt) runs once (+0x1A4); then its method +0x34/+0x40 (cam +
// 0x158, dt) runs. Returns what the code leaves in v0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00113718 {
PS2X_DECOMP(0x113718, UpdateCamera_113718, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), index = arg(ctx, 1);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x80);
    const uint32_t msg = frame.at(0);
    const uint32_t cams = cam + 0xD8, view = cam + 0x158;
    if (g.ld32(cams + (index << 2)) == 0 && index == g.ld32(cam + 8))
    {
        const uint32_t first = g.ld32(cams);
        g.st32(cam + 8, 0);
        if (first == 0)
        {
            ret(ctx, index);
            return;
        }
        const uint32_t vtable = g.ld32(first + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58));
        const uint32_t method = g.ld32(vtable + 0x5C);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {first + delta, first});
    }
    if (g.ld32(cam + 0x9C) != 0)
    {
        ctx->f[1] = g.ldf(cam + 0xA0);
        ctx->f[0] = g.ldf(cam + 0xA8);
        g.st8(cam + 0x18C, g.ld8(cam + 0x18C) | 0x20);
        if (setCC(ctx, FPU_C_EQ_S(ctx->f[1], ctx->f[0])))
        {
            ctx->f[1] = g.ldf(cam + 0x98);
            ctx->f[0] = FPU_SUB_S(1.0f, ctx->f[1]);
            g.stf(cam + 0x190, ctx->f[0]);
            setReg(ctx, 3, 1);
        }
        else
        {
            ctx->f[0] = 1.0f;
            g.stf(cam + 0x190, ctx->f[0]);
            setReg(ctx, 3, 0);
        }
    }
    else
    {
        g.st32(cam + 0x190, 0);
        g.st8(cam + 0x18C, g.ld8(cam + 0x18C) & 0xDF);
    }
    const uint32_t target = g.ld32(call(rdram, ctx, runtime, 0x1D8030u) + 0x14);
    if (target != 0 && call(rdram, ctx, runtime, 0x137A60u, {target}) != 0 &&
        (g.ld32(g.ld32(0x339168u) + 0x150) ^ 0x1B) == 0)
    {
        const uint32_t to = g.ld32(0x6CBDA8u);
        g.st32(msg + 0, to);
        g.st32(msg + 4, 0);
        if (to != g.ld32(0x701A70u) && g.ld32(to) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {msg});
        if ((g.ld32(msg + 4) & 0x400) == 0)
            g.st32(cam + 0x1A4, 0);
        else if (g.ld32(cam + 0x1A4) == 0)
        {
            const uint32_t now = g.ld32(cams + (index << 2));
            ctx->f[12] = dt;
            setReg(ctx, 6, now); // a2: the camera, left in a2
            const uint32_t vtable2 = g.ld32(now + 0x34);
            const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x48));
            const uint32_t method2 = g.ld32(vtable2 + 0x4C);
            setReg(ctx, 2, vtable2);
            setReg(ctx, 3, method2);
            call(rdram, ctx, runtime, method2, {now + delta2, view});
            g.st32(cam + 0x1A4, 1);
        }
    }
    const uint32_t now = g.ld32(cams + (index << 2));
    ctx->f[12] = dt;
    setReg(ctx, 6, now); // a2: the camera, left in a2
    const uint32_t vtable3 = g.ld32(now + 0x34);
    const int32_t delta3 = static_cast<int16_t>(g.ld16(vtable3 + 0x40));
    const uint32_t method3 = g.ld32(vtable3 + 0x44);
    setReg(ctx, 2, vtable3);
    setReg(ctx, 3, method3);
    call(rdram, ctx, runtime, method3, {now + delta3, view});
    retVoid(ctx);
}
} // namespace fn_00113718

// ===== 0x113900 StaticInit_113900 (was 00113900_StaticInit_113900.cpp) =====
// 0x113900 StaticInit_113900(init, priority): the file's statics, for priority 0xFFFF only: on init *0x6B44C4 =
// func_1FC9A8 (0x1FC9A8)(0x68AB40) and func_1FEF98 (0x1FEF98) for the ten ids 0x6B44C8 to 0x6B4510; on exit
// func_1FEFB0 (0x1FEFB0)(id, 2) for them in reverse
#include "ps2x_decomp.h"
namespace fn_00113900 {
PS2X_DECOMP(0x113900, StaticInit_113900, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t init = arg(ctx, 0), priority = arg(ctx, 1);
    setReg(ctx, 2, 0xFFFF);
    if (priority != 0xFFFF)
    {
        retVoid(ctx);
        return;
    }
    if (init != 0)
    {
        g.st32(0x6B44C4u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68AB40u}));
        for (uint32_t id = 0x6B44C8u; id <= 0x6B4510u; id += 8)
            call(rdram, ctx, runtime, 0x1FEF98u, {id});
    }
    else
    {
        for (uint32_t id = 0x6B4510u; id >= 0x6B44C8u; id -= 8)
            call(rdram, ctx, runtime, 0x1FEFB0u, {id, 2});
    }
    retVoid(ctx);
}
} // namespace fn_00113900

// ===== 0x113A78 CreateSingleton_113A78 (was 00113a78_CreateSingleton_113A78.cpp) =====
// 0x113A78 CreateSingleton_113A78(): allocates 0x1B0 bytes (func_2023C0 (0x2023C0)(0x1B0, 2)),
// constructs it (func_111D10 (0x111D10)) and keeps it in the word at 0x33830C; returns it
#include "ps2x_decomp.h"
namespace fn_00113a78 {
PS2X_DECOMP(0x113A78, CreateSingleton_113A78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x1B0, 2});
    const uint32_t made = call(rdram, ctx, runtime, 0x111D10u, {memory});
    g.st32(0x33830Cu, made);
    retVoid(ctx);
}
} // namespace fn_00113a78

// ===== 0x113AB8 ResetTransform (was 00113ab8_ResetTransform.cpp) =====
// 0x113AB8 ResetTransform(obj): the scale floats (+0x20, +0x40, +0x54, +0x68) = 1.0, the rest 0, +0x30 = -1, flags
// 0x20003 set in +0x4C; returns the flags.
#include "ps2x_decomp.h"
namespace fn_00113ab8 {
PS2X_DECOMP(0x113AB8, ResetTransform, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x30, 0xFFFFFFFFu);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x2C, 0);
    g.stf(obj + 0x20, 1.0f);
    g.stf(obj + 0x68, 1.0f);
    g.stf(obj + 0x54, 1.0f);
    g.stf(obj + 0x40, 1.0f);
    g.stf(obj + 0x50, 0.0f);
    g.stf(obj + 0x48, 0.0f);
    g.stf(obj + 0x44, 0.0f);
    g.stf(obj + 0x64, 0.0f);
    g.stf(obj + 0x60, 0.0f);
    g.stf(obj + 0x58, 0.0f);
    g.stf(obj + 0x74, 0.0f);
    g.stf(obj + 0x78, 0.0f);
    g.stf(obj + 0x70, 0.0f);
    const uint32_t t1 = g.ld32(obj + 0x4C) | 0x20003u;
    g.st32(obj + 0x4C, t1);
    ctx->f[0] = 0.0f;
    ret(ctx, t1);
}
} // namespace fn_00113ab8

// ===== 0x113B28 GetFlag19COf33830C (was 00113b28_GetFlag19COf33830C.cpp) =====
// 0x113B28 GetFlag19COf33830C(): +0x19C of the object held at 0x33830C, or 1 when there is none.
#include "ps2x_decomp.h"
namespace fn_00113b28 {
PS2X_DECOMP(0x113B28, GetFlag19COf33830C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(0x33830Cu);
    ret(ctx, p == 0 ? 1 : g.ld32(p + 0x19C));
}
} // namespace fn_00113b28

// ===== 0x113B48 Push_113B48 (was 00113b48_Push_113B48.cpp) =====
// 0x113B48 Push_113B48(obj, x): x goes into the next slot of obj + 0xD8 (count at +0xC); when the count is
// then above 0 and obj->+8 is negative, +8 = 0 and the first slot's virtual method at vtable (+0x34) +0x58 is called
#include "ps2x_decomp.h"
namespace fn_00113b48 {
PS2X_DECOMP(0x113B48, Push_113B48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, obj + (g.ld32(obj + 0xC) << 2));
    g.st32(obj + 0xD8 + (g.ld32(obj + 0xC) << 2), arg(ctx, 1));
    const int32_t n = static_cast<int32_t>(g.ld32(obj + 0xC) + 1);
    g.st32(obj + 0xC, static_cast<uint32_t>(n));
    if (n > 0)
    {
        setReg(ctx, 2, g.ld32(obj + 8));
        if (static_cast<int32_t>(g.ld32(obj + 8)) < 0)
        {
            const uint32_t first = g.ld32(obj + 0xD8);
            g.st32(obj + 8, 0);
            setReg(ctx, 5, first);
            const uint32_t vtable = g.ld32(first + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58));
            const uint32_t method = g.ld32(vtable + 0x5C);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, method);
            call(rdram, ctx, runtime, method, {first + delta});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00113b48

// ===== 0x113BA8 Add_113BA8 (was 00113ba8_Add_113BA8.cpp) =====
// 0x113BA8 Add_113BA8(obj, item): when item is one of the obj->+0xC entries at obj + 0xD8 (index i): it is
// taken off the list at obj + 0x1A8 (func_113FC8 (0x113FC8)), a new 12-byte node {item, i, old head} (func_2023C0
// (0x2023C0)(12, 2)) becomes the head, then method 0x58 of item (vtable at +0x34)
#include "ps2x_decomp.h"
namespace fn_00113ba8 {
PS2X_DECOMP(0x113BA8, Add_113BA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    setReg(ctx, 2, g.ld32(obj + 0xC));
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0xC)); ++i)
    {
        setReg(ctx, 2, 0);
        if (g.ld32(obj + 0xD8 + static_cast<uint32_t>(i) * 4) != item)
            continue;
        call(rdram, ctx, runtime, 0x113FC8u, {obj + 0x1A8, item});
        const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {12, 2});
        const uint32_t head = g.ld32(obj + 0x1A8);
        g.st32(obj + 0x1A8, node);
        g.st32(node + 4, static_cast<uint32_t>(i));
        g.st32(node + 8, head);
        g.st32(node, item);
        const uint32_t vtable = g.ld32(item + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58));
        const uint32_t method = g.ld32(vtable + 0x5C);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {item + delta});
        break;
    }
    retVoid(ctx);
}
} // namespace fn_00113ba8

// ===== 0x113C58 Remove_113C58 (was 00113c58_Remove_113C58.cpp) =====
// 0x113C58 Remove_113C58(obj, item): unlinks and frees (func_2022E0 (0x2022E0)) the first node of the list at
// obj->+0x1A8 (next at +8) whose word +0 is item, then method 0x60 of item (vtable at +0x34)
#include "ps2x_decomp.h"
namespace fn_00113c58 {
PS2X_DECOMP(0x113C58, Remove_113C58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const uint32_t list = obj + 0x1A8;
    uint32_t prev = 0;
    for (uint32_t node = g.ld32(list); node != 0; node = g.ld32(node + 8))
    {
        setReg(ctx, 2, g.ld32(node));
        if (g.ld32(node) != item)
        {
            prev = node;
            continue;
        }
        if (node == g.ld32(list))
            g.st32(list, g.ld32(node + 8));
        if (prev != 0)
            g.st32(prev + 8, g.ld32(node + 8));
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        break;
    }
    const uint32_t vtable = g.ld32(item + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x60));
    const uint32_t method = g.ld32(vtable + 0x64);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {item + delta});
    retVoid(ctx);
}
} // namespace fn_00113c58

// ===== 0x113D00 Select_113D00 (was 00113d00_Select_113D00.cpp) =====
// 0x113D00 Select_113D00(obj, item, x): method 0x60 of the current entry obj->+0xD8[obj->+8] (vtable at
// +0x34), then func_112310 (0x112310)(obj, obj->+8, i, x) for each index i of the obj->+0xC entries at obj + 0xD8
// that
// is item
#include "ps2x_decomp.h"
namespace fn_00113d00 {
PS2X_DECOMP(0x113D00, Select_113D00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1), x = arg(ctx, 2);
    const uint32_t cur = g.ld32(obj + 0xD8 + g.ld32(obj + 8) * 4);
    const uint32_t vt = g.ld32(cur + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vt + 0x60));
    const uint32_t method = g.ld32(vt + 0x64);
    setReg(ctx, 2, obj + 0xD8 + g.ld32(obj + 8) * 4);
    setReg(ctx, 3, vt);
    call(rdram, ctx, runtime, method, {cur + delta, method, cur});
    setReg(ctx, 2, g.ld32(obj + 0xC));
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0xC)); ++i)
    {
        if (g.ld32(obj + 0xD8 + static_cast<uint32_t>(i) * 4) == item)
            call(rdram, ctx, runtime, 0x112310u, {obj, g.ld32(obj + 8), static_cast<uint32_t>(i), x});
        setReg(ctx, 2, 0);
    }
    retVoid(ctx);
}
} // namespace fn_00113d00

// ===== 0x113DB8 CopyPartIfOverC8 (was 00113db8_CopyPartIfOverC8.cpp) =====
// 0x113DB8 CopyPartIfOverC8(obj): 0x1D7550(obj); when that is non-zero (all 64 bits), 0 < obj->+0xBC and
// obj->+0xC8 < obj->+0xBC (floats): copies the 12 bytes at obj + 0xCC to GetPart40 (0x13C330)(word obj->+8 of
// the table at obj + 0xD8) and returns that; else returns the first call's result (f0 = 0.0 or obj->+0xC8, as the
// compares leave it)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00113db8 {
PS2X_DECOMP(0x113DB8, CopyPartIfOverC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1D7550u); // obj (a0) as it came
    if (reg64(ctx, 2) == 0)
    {
        retVoid(ctx);
        return;
    }
    const float level = g.ldf(obj + 0xBC);
    if (!setCC(ctx, FPU_C_LT_S(0.0f, level)))
    {
        ctx->f[0] = 0.0f;
        retVoid(ctx);
        return;
    }
    const float limit = g.ldf(obj + 0xC8);
    if (!setCC(ctx, FPU_C_LT_S(limit, level)))
    {
        ctx->f[0] = limit;
        retVoid(ctx);
        return;
    }
    const uint32_t dst = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(obj + (g.ld32(obj + 8) << 2) + 0xD8)});
    const uint64_t v = g.ldu64(obj + 0xCC);
    const uint32_t w = g.ld32(obj + 0xD4);
    g.stu64(dst, v);
    g.st32(dst + 8, w);
    retVoid(ctx);
}
} // namespace fn_00113db8

// ===== 0x113E48 AdvanceFade4 (was 00113e48_AdvanceFade4.cpp) =====
// 0x113E48 AdvanceFade4(obj, f12): t = obj->+4 + obj->+0 * f12 (floats), stored at +4; t >= 1.0: +8 = +4 =
// 1.0 (f0 = obj->+0 * f12, v0 as it came); else +8 = 0x164F28(obj, f12 = t, f13 = f14 = 0.25)'s float result

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00113e48 {
PS2X_DECOMP(0x113E48, AdvanceFade4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float step = FPU_MUL_S(g.ldf(obj), farg(ctx, 0));
    const float t = FPU_ADD_S(g.ldf(obj + 4), step);
    const bool full = setCC(ctx, FPU_C_LE_S(1.0f, t));
    g.stf(obj + 4, t);
    if (full)
    {
        g.stf(obj + 8, 1.0f);
        g.stf(obj + 4, 1.0f);
        ctx->f[0] = step;
        retVoid(ctx);
        return;
    }
    ctx->f[12] = t;
    ctx->f[13] = 0.25f;
    ctx->f[14] = 0.25f;
    call(rdram, ctx, runtime, 0x164F28u); // obj (a0) as it came
    g.stf(obj + 8, ctx->f[0]);
    retVoid(ctx);
}
} // namespace fn_00113e48

// ===== 0x113EB0 StepFade_113EB0 (was 00113eb0_StepFade_113EB0.cpp) =====
// 0x113EB0 StepFade_113EB0(obj, f12): while +0x2C is set the fade +0x24 runs toward 1 (stops when it is 1 or the
// track +0xD8[+0x30] is missing): func_113718 (0x113718)(obj, +0x30), +0x24 += +0x20 * f12, and at 1 or above +0x24 =
// +0x28 = 1, else +0x28 = func_164F28 (0x164F28)(f12 = +0x24, 0.25, 0.25)'s float. Returns what the code leaves in
// v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00113eb0 {
PS2X_DECOMP(0x113EB0, StepFade_113EB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float step = ctx->f[12];
    const uint32_t on = g.ld32(obj + 0x2C);
    if (on == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = g.ldf(obj + 0x24);
    const float one = 1.0f;
    if (setCC(ctx, FPU_C_EQ_S(ctx->f[0], one)))
    {
        g.st32(obj + 0x2C, 0);
        ret(ctx, on);
        return;
    }
    const uint32_t track = g.ld32(obj + 0x30);
    ctx->f[12] = step;
    if (g.ld32(obj + 0xD8 + 4 * track) == 0)
    {
        g.st32(obj + 0x2C, 0);
        ret(ctx, obj + 4 * track);
        return;
    }
    uint32_t v0 = call(rdram, ctx, runtime, 0x113718u, {obj, track});
    const uint32_t fade = obj + 0x20;
    ctx->f[0] = g.ldf(obj + 0x20);
    ctx->f[1] = g.ldf(fade + 4);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], step);
    ctx->f[12] = FPU_ADD_S(ctx->f[1], ctx->f[0]);
    const bool done = setCC(ctx, FPU_C_OLE_S(one, ctx->f[12]));
    g.stf(fade + 4, ctx->f[12]);
    if (done)
    {
        g.stf(fade + 8, one);
        g.stf(fade + 4, one);
        ret(ctx, v0);
        return;
    }
    ctx->f[13] = 0.25f;
    ctx->f[14] = ctx->f[13];
    v0 = call(rdram, ctx, runtime, 0x164F28u);
    g.stf(fade + 8, ctx->f[0]);
    ret(ctx, v0);
}
} // namespace fn_00113eb0

// ===== 0x113F90 GetCurrentField88 (was 00113f90_GetCurrentField88.cpp) =====
// 0x113F90 GetCurrentField88(obj): +0x88 of the current item: the one obj+0x1A8 points to, or else entry (obj+8) of
// the table at obj+0xD8.
#include "ps2x_decomp.h"
namespace fn_00113f90 {
PS2X_DECOMP(0x113F90, GetCurrentField88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t p = g.ld32(obj + 0x1A8);
    uint32_t cur = p == 0 ? 0 : g.ld32(p);
    if (cur == 0)
        cur = g.ld32(obj + (g.ld32(obj + 8) << 2) + 0xD8);
    ret(ctx, g.ld32(cur + 0x88));
}
} // namespace fn_00113f90

// ===== 0x113FC8 RemoveByKey_113FC8 (was 00113fc8_RemoveByKey_113FC8.cpp) =====
// 0x113FC8 RemoveByKey_113FC8(list, key): unlinks and frees (func_2022E0 (0x2022E0)) the first node of the
// singly linked list at list->+0 (next at +8) whose word +0 is key
#include "ps2x_decomp.h"
namespace fn_00113fc8 {
PS2X_DECOMP(0x113FC8, RemoveByKey_113FC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), key = arg(ctx, 1);
    uint32_t prev = 0;
    for (uint32_t node = g.ld32(list); node != 0; node = g.ld32(node + 8))
    {
        setReg(ctx, 2, g.ld32(node));
        if (g.ld32(node) != key)
        {
            prev = node;
            continue;
        }
        if (node == g.ld32(list))
            g.st32(list, g.ld32(node + 8));
        if (prev != 0)
            g.st32(prev + 8, g.ld32(node + 8));
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        break;
    }
    retVoid(ctx);
}
} // namespace fn_00113fc8

// ===== 0x114058 StaticConstructors_114058 (was 00114058_StaticConstructors_114058.cpp) =====
// 0x114058 StaticConstructors_114058(): runs the static constructors of one source file: func_113900 (0x113900)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00114058 {
PS2X_DECOMP(0x114058, StaticConstructors_114058, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x113900u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00114058

// ===== 0x114078 StaticDestructors_114078 (was 00114078_StaticDestructors_114078.cpp) =====
// 0x114078 StaticDestructors_114078(): runs the static destructors of one source file: func_113900 (0x113900)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00114078 {
PS2X_DECOMP(0x114078, StaticDestructors_114078, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x113900u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00114078

// ===== 0x114098 BlendCameras_114098 (was 00114098_BlendCameras_114098.cpp) =====
// 0x114098 BlendCameras_114098(cam, arg, f12 = dt): blends between the two cameras at +0xE0 (A) and +0xE4 (B).
// The blend *0x338314 runs toward 1 (A) while *0x33831C is set, else toward 0, by 2 * dt * +0xE8, and jumps to the
// end
// when it gets there or +0xF0 asks (then cleared); *0x338318 = (sin(pi * (blend - 0.5)) + 1) / 2 (Sinf26C590_26C590).
// Both cameras update (method 0x40 of the vtable at their +0x34, with arg and dt); +0x58 and +0x54 are blended. At 0
// or 1 the matrix at +0x40 is B's or A's (rows +0x10 .. +0x4F); between, the position and the forward row (+0x30) are
// blended (+0xF0 = 1 if A's and B's forward rows point more than 120 degrees apart) and normalised
// (Vec3Normalize_24EA20),
// the up row (+0x20) blended too, or (0, 1, 0) with +0xF4, and the side (+0x10) and up rows rebuilt from them by
// cross
// products. Then a sound handle (*0x6CBDA8) is let go (NotifyAndRelease_1FF460) unless it is *0x701A70 or empty,
// +0xFC
// counts down by dt (not below 0) and +0xF8 = 0. (Code after that, run only if *0x33831C changed in between, tells
// the
// camera being blended to with method 0x48 when +0xEC and sets +0xFC = 0.5.) Gives back *0x33831C.PS2RECOMP-QUIRK:
// the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00114098 {
PS2X_DECOMP(0x114098, BlendCameras_114098, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), info = arg(ctx, 1);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xE0);
    const uint32_t camA = g.ld32(cam + 0xE0);
    if (camA == 0 || g.ld32(cam + 0xE4) == 0)
    {
        setReg(ctx, 2, 0);
        retVoid(ctx);
        return;
    }
    const uint32_t blendAt = 0x338314u, easedAt = 0x338318u, towardAAt = 0x33831Cu;
    // a camera's method at slot of the vtable at its +0x34, with (arg, dt)
    auto method = [&](uint32_t camera, uint32_t slot) {
        const uint32_t vtable = g.ld32(camera + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
        setReg(ctx, 6, camera); // a2: left from finding the method
        ctx->f[12] = dt;
        call(rdram, ctx, runtime, g.ld32(vtable + slot + 4), {camera + delta, info});
    };
    auto lerp = [&](float a, float b, float w) { return FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(a, b), w), b); };
    // dst = p x q
    auto cross = [&](uint32_t dst, uint32_t p, uint32_t q) {
        g.stf(dst + 0, FPU_SUB_S(FPU_MUL_S(g.ldf(p + 4), g.ldf(q + 8)), FPU_MUL_S(g.ldf(p + 8), g.ldf(q + 4))));
        g.stf(dst + 4, FPU_SUB_S(FPU_MUL_S(g.ldf(p + 8), g.ldf(q + 0)), FPU_MUL_S(g.ldf(p + 0), g.ldf(q + 8))));
        g.stf(dst + 8, FPU_SUB_S(FPU_MUL_S(g.ldf(p + 0), g.ldf(q + 4)), FPU_MUL_S(g.ldf(p + 4), g.ldf(q + 0))));
    };

    // run the blend toward its end
    const float step = FPU_MUL_S(dt, g.ldf(cam + 0xE8));
    bool atEnd;
    float end;
    if (g.ld32(towardAAt) != 0)
    {
        end = 1.0f;
        g.stf(blendAt, FPU_ADD_S(g.ldf(blendAt), FPU_ADD_S(step, step)));
        atEnd = setCC(ctx, FPU_C_LT_S(end, g.ldf(blendAt)));
    }
    else
    {
        end = 0.0f;
        g.stf(blendAt, FPU_SUB_S(g.ldf(blendAt), FPU_ADD_S(step, step)));
        atEnd = setCC(ctx, FPU_C_LT_S(g.ldf(blendAt), end));
    }
    if (atEnd || g.ld32(cam + 0xF0) != 0)
        g.stf(blendAt, end);
    g.st32(cam + 0xF0, 0);
    ctx->f[12] = FPU_MUL_S(FPU_SUB_S(g.ldf(blendAt), 0.5f), asFloat(0x40490FDBu)); // pi
    call(rdram, ctx, runtime, 0x26C590u);
    g.stf(easedAt, FPU_MUL_S(FPU_ADD_S(ctx->f[0], 1.0f), 0.5f));

    const uint32_t camB = g.ld32(cam + 0xE4);
    method(camB, 0x40);
    method(g.ld32(cam + 0xE0), 0x40);
    const uint32_t a = g.ld32(cam + 0xE0), b = g.ld32(cam + 0xE4);
    g.stf(cam + 0x58, lerp(g.ldf(a + 0x58), g.ldf(b + 0x58), g.ldf(easedAt)));
    g.stf(cam + 0x54, lerp(g.ldf(a + 0x54), g.ldf(b + 0x54), g.ldf(easedAt)));
    const float w = g.ldf(easedAt);
    const bool allB = setCC(ctx, FPU_C_LE_S(w, 0.0f));
    if (allB || setCC(ctx, FPU_C_LE_S(1.0f, w)))
    {
        // all one camera: its matrix rows as they are
        const uint32_t src = g.ld32((allB ? b : a) + 0x40), dst = g.ld32(cam + 0x40);
        for (uint32_t o = 0x10; o < 0x50; o += 8)
            g.stu64(dst + o, g.ldu64(src + o));
        setReg64(ctx, 7, g.ldu64(src + 0x40)); // a3: left from the copy
    }
    else
    {
        const uint32_t mb = g.ld32(b + 0x40), ma = g.ld32(a + 0x40), dst = g.ld32(cam + 0x40);
        const uint32_t side = dst + 0x10, up = dst + 0x20, ahead = dst + 0x30;
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(dst + 0x40 + o, lerp(g.ldf(ma + 0x40 + o), g.ldf(mb + 0x40 + o), w));
        // facing more than 120 degrees apart: snap next time
        const float fx = FPU_MUL_S(g.ldf(mb + 0x30), g.ldf(ma + 0x30));
        const float fy = FPU_MUL_S(g.ldf(mb + 0x34), g.ldf(ma + 0x34));
        const float facing = FPU_ADD_S(FPU_ADD_S(fx, fy), FPU_MUL_S(g.ldf(mb + 0x38), g.ldf(ma + 0x38)));
        if (setCC(ctx, FPU_C_LT_S(facing, -0.5f)))
            g.st32(cam + 0xF0, 1);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(ahead + o, lerp(g.ldf(ma + 0x30 + o), g.ldf(mb + 0x30 + o), g.ldf(easedAt)));
        call(rdram, ctx, runtime, 0x24EA20u, {ahead, ahead});
        if (g.ld32(cam + 0xF4) != 0)
        {
            g.stf(up + 0, 0.0f);
            g.stf(up + 4, 1.0f);
            g.stf(up + 8, 0.0f);
        }
        else
        {
            const float wu = g.ldf(easedAt);
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(up + o, lerp(g.ldf(ma + 0x20 + o), g.ldf(mb + 0x20 + o), wu));
        }
        cross(side, up, ahead);
        call(rdram, ctx, runtime, 0x24EA20u, {side, side});
        cross(up, ahead, side);
    }

    // let go of the sound handle
    const uint32_t handle = g.ld32(0x6CBDA8u);
    g.st32(frame.at(0), handle);
    g.st32(frame.at(4), 0);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    const float wait = FPU_SUB_S(g.ldf(cam + 0xFC), dt);
    const uint32_t towardA = g.ld32(towardAAt);
    g.stf(cam + 0xFC, wait);
    if (setCC(ctx, FPU_C_LT_S(wait, 0.0f)))
        g.stf(cam + 0xFC, 0.0f);
    ctx->f[0] = wait;
    setReg(ctx, 2, g.ld32(towardAAt));
    if (towardA != g.ld32(towardAAt))
    {
        g.st32(towardAAt, towardA);
        if (g.ld32(cam + 0xEC) != 0)
            method(g.ld32(cam + (towardA != 0 ? 0xE0 : 0xE4)), 0x48);
        g.st32(cam + 0xF8, 1);
        ctx->f[0] = 0.5f;
        g.stf(cam + 0xFC, 0.5f);
        setReg(ctx, 2, 1);
    }
    g.st32(cam + 0xF8, 0);
    retVoid(ctx);
}
} // namespace fn_00114098
