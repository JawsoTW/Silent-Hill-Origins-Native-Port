// Hand-written game functions 0x13C398 to 0x13F660 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x13C398 GetPart40Vec20
//   0x13C3C0 GetPart30
//   0x13C3D0 GetPart40Vec30
//   0x13C3F8 GetPart40Matrix10
//   0x13C488 Call24B528ThenLinkIntoList731084_13C488
//   0x13C540 DeleteList_13C540
//   0x13C5F0 StaticConstructors_13C5F0
//   0x13C610 Construct_13C610
//   0x13C758 Destruct_13C758
//   0x13C8B0 CreateBody_13C8B0
//   0x13CBF0 Start_13CBF0
//   0x13CCD0 OnMessage_13CCD0
//   0x13CFB0 ReadRecords_13CFB0
//   0x13D168 ReadRecords_13D168
//   0x13D210 SegmentHitsBox_13D210
//   0x13D410 FileStatics_13D410
//   0x13D490 New13C610_13D490
//   0x13D4D8 LinkOrReturn_13D4D8
//   0x13D4F8 StartSoundIfSet_13D4F8
//   0x13D530 Release_13D530
//   0x13D5B8 Show_13D5B8
//   0x13D658 DoNothing_13D658
//   0x13D660 AnyAccepts_13D660
//   0x13D700 StaticConstructors_13D700
//   0x13D720 StaticDestructors_13D720
//   0x13D740 FileStatics_13D740
//   0x13D7C0 New13D808_13D7C0
//   0x13D808 Construct_13D808
//   0x13D888 Destroy_13D888
//   0x13D908 HandleMessage_13D908
//   0x13D970 StaticConstructors_13D970
//   0x13D990 StaticDestructors_13D990
//   0x13D9B0 Construct_13D9B0
//   0x13DB48 ReadRecords_13DB48
//   0x13DC90 OnMessage_13DC90
//   0x13DEF8 FileStatics_13DEF8
//   0x13DF78 New13DFC0_13DF78
//   0x13DFC0 Construct_13DFC0
//   0x13E080 StaticConstructors_13E080
//   0x13E0A0 StaticDestructors_13E0A0
//   0x13E0C0 ReadRecords_13E0C0
//   0x13E288 BuildCollision_13E288
//   0x13E750 FileStatics_13E750
//   0x13E7D0 New13E850_13E7D0
//   0x13E818 GetPos1A0AndAvgE0E8
//   0x13E850 Construct_13E850
//   0x13E930 Destroy_13E930
//   0x13EA08 Call13B510_13EA08
//   0x13EA28 HandleMessage_13EA28
//   0x13EAA8 StopSoundIfPlaying_13EAA8
//   0x13EAE8 CallTwice_13EAE8
//   0x13EB18 RestartIfDone_13EB18
//   0x13EB60 CountAndFinish_13EB60
//   0x13EB98 CountAndFinish_13EB98
//   0x13EBD0 DoNothing_13EBD0
//   0x13EBD8 DoNothing_13EBD8
//   0x13EBE0 Release_13EBE0
//   0x13EC98 StaticConstructors_13EC98
//   0x13ECB8 StaticDestructors_13ECB8
//   0x13ECD8 InitBounds_13ECD8
//   0x13EEA8 Start_13EEA8
//   0x13EFC0 OnMessage_13EFC0
//   0x13F168 FileStatics_13F168
//   0x13F1E8 New13F368_13F1E8
//   0x13F230 FitBounds_13F230
//   0x13F368 Construct_13F368
//   0x13F420 Destroy_13F420
//   0x13F508 CallThenCall13EFC0_13F508
//   0x13F548 HandleMessage_13F548
//   0x13F608 DoNothing_13F608
//   0x13F610 DoNothing_13F610
//   0x13F618 DoNothing_13F618
//   0x13F620 StaticConstructors_13F620
//   0x13F640 StaticDestructors_13F640
//   0x13F660 FileStatics_13F660

// ===== 0x13C398 GetPart40Vec20 (was 0013c398_GetPart40Vec20.cpp) =====
// 0x13C398 GetPart40Vec20(obj, p): copies the 12 bytes at +0x20 of obj->+0x40 to p (any alignment); returns
// obj->+0x40.
#include "ps2x_decomp.h"
namespace fn_0013c398 {
PS2X_DECOMP(0x13C398, GetPart40Vec20, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 0x40);
    const uint64_t t2 = g.ldu64(t1 + 0x20);
    const uint32_t t3 = g.ld32(t1 + 0x28);
    g.stu64(p, t2);
    g.st32(p + 8, t3);
    ret(ctx, t1);
}
} // namespace fn_0013c398

// ===== 0x13C3C0 GetPart30 (was 0013c3c0_GetPart30.cpp) =====
// 0x13C3C0 GetPart30(obj): the pointer at +0x40, plus 0x30. (Name from what it does; see GetPart40.)
#include "ps2x_decomp.h"
namespace fn_0013c3c0 {
PS2X_DECOMP(0x13C3C0, GetPart30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x40) + 0x30);
}
} // namespace fn_0013c3c0

// ===== 0x13C3D0 GetPart40Vec30 (was 0013c3d0_GetPart40Vec30.cpp) =====
// 0x13C3D0 GetPart40Vec30(obj, p): copies the 12 bytes at +0x30 of obj->+0x40 to p (any alignment); returns
// obj->+0x40.
#include "ps2x_decomp.h"
namespace fn_0013c3d0 {
PS2X_DECOMP(0x13C3D0, GetPart40Vec30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 0x40);
    const uint64_t t2 = g.ldu64(t1 + 0x30);
    const uint32_t t3 = g.ld32(t1 + 0x38);
    g.stu64(p, t2);
    g.st32(p + 8, t3);
    ret(ctx, t1);
}
} // namespace fn_0013c3d0

// ===== 0x13C3F8 GetPart40Matrix10 (was 0013c3f8_GetPart40Matrix10.cpp) =====
// 0x13C3F8 GetPart40Matrix10(obj, p): copies the 64 bytes at +0x10 of obj->+0x40 to p (any alignment); returns
// obj->+0x40.
#include "ps2x_decomp.h"
namespace fn_0013c3f8 {
PS2X_DECOMP(0x13C3F8, GetPart40Matrix10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 0x40);
    const uint64_t t2 = g.ldu64(t1 + 0x10);
    const uint64_t t3 = g.ldu64(t1 + 0x18);
    const uint64_t t4 = g.ldu64(t1 + 0x20);
    const uint64_t t5 = g.ldu64(t1 + 0x28);
    g.stu64(p, t2);
    g.stu64(p + 8, t3);
    g.stu64(p + 0x10, t4);
    g.stu64(p + 0x18, t5);
    const uint64_t t6 = g.ldu64(t1 + 0x30);
    const uint64_t t7 = g.ldu64(t1 + 0x38);
    const uint64_t t8 = g.ldu64(t1 + 0x40);
    const uint64_t t9 = g.ldu64(t1 + 0x48);
    g.stu64(p + 0x20, t6);
    g.stu64(p + 0x28, t7);
    g.stu64(p + 0x30, t8);
    g.stu64(p + 0x38, t9);
    ret(ctx, t1);
}
} // namespace fn_0013c3f8

// ===== 0x13C488 Call24B528ThenLinkIntoList731084_13C488 (was 0013c488_Call24B528ThenLinkIntoList731084_13C488.cpp) =====
// 0x13C488 Call24B528ThenLinkIntoList731084_13C488(obj, p): obj->+0x40->+0x10 (64-bit) = p->+0 (8 bytes), then
// obj->+0x40->+0x18 (64-bit) = p->+8 (8 bytes), then obj->+0x40->+0x20 (64-bit) = p->+0x10 (8 bytes), then
// obj->+0x40->+0x28 (64-bit) = p->+0x18 (8 bytes), then obj->+0x40->+0x30 (64-bit) = p->+0x20 (8 bytes), then
// obj->+0x40->+0x38 (64-bit) = p->+0x28 (8 bytes), then obj->+0x40->+0x40 (64-bit) = p->+0x30 (8 bytes), then
// obj->+0x40->+0x48 (64-bit) = p->+0x38 (8 bytes), then 0x24B528(obj->+0x40 + 0x10, 0, p->+0x30 (8 bytes), p->+0x38
// (8 bytes)), then LinkIntoList731084 (0x2264B8)(obj->+0x40); returns what the last call returns
#include "ps2x_decomp.h"
namespace fn_0013c488 {
PS2X_DECOMP(0x13C488, Call24B528ThenLinkIntoList731084_13C488, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 0x40);
    const uint64_t t2 = g.ldu64(p);
    const uint64_t t3 = g.ldu64(p + 8);
    const uint64_t t4 = g.ldu64(p + 0x10);
    const uint64_t t5 = g.ldu64(p + 0x18);
    g.stu64(t1 + 0x10, t2);
    g.stu64(t1 + 0x18, t3);
    g.stu64(t1 + 0x20, t4);
    g.stu64(t1 + 0x28, t5);
    const uint64_t t6 = g.ldu64(p + 0x20);
    const uint64_t t7 = g.ldu64(p + 0x28);
    const uint64_t t8 = g.ldu64(p + 0x30);
    const uint64_t t9 = g.ldu64(p + 0x38);
    g.stu64(t1 + 0x30, t6);
    g.stu64(t1 + 0x38, t7);
    g.stu64(t1 + 0x40, t8);
    g.stu64(t1 + 0x48, t9);
    setReg64(ctx, 6, t8);
    setReg64(ctx, 7, t9);
    call(rdram, ctx, runtime, 0x24B528u, {t1 + 0x10, 0});
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)});
    retVoid(ctx);
}
} // namespace fn_0013c488

// ===== 0x13C540 DeleteList_13C540 (was 0013c540_DeleteList_13C540.cpp) =====
// 0x13C540 DeleteList_13C540(list, flags): the destructor of a linked list {+0 count, +4 head, +8 tail,
// +0xC vtable}: sets the vtable to 0x68F7A8, then takes each node off the front (node +4 next, +8 previous), frees it
// (func_2022E0 (0x2022E0)) and counts it off; when flags bit 0 is set the list itself is freed too
#include "ps2x_decomp.h"
namespace fn_0013c540 {
PS2X_DECOMP(0x13C540, DeleteList_13C540, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(list + 0xC, 0x68F7A8u);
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
} // namespace fn_0013c540

// ===== 0x13C5F0 StaticConstructors_13C5F0 (was 0013c5f0_StaticConstructors_13C5F0.cpp) =====
// 0x13C5F0 StaticConstructors_13C5F0(): runs the static constructors of one source file: func_13C118 (0x13C118)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013c5f0 {
PS2X_DECOMP(0x13C5F0, StaticConstructors_13C5F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13C118u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0013c5f0

// ===== 0x13C610 Construct_13C610 (was 0013c610_Construct_13C610.cpp) =====
// 0x13C610 Construct_13C610(obj, parent): the base constructor func_13B6A8 (0x13B6A8), the vtables (0x68F930,
// 0x68F9F8, 0x68F9B8, 0x68F810), two lists (func_1FEF98 (0x1FEF98)), the object is pushed on the list *0x338420 (old
// head at +0x18C), registered with func_1FE338 (0x1FE338)(parent, 0x68F7D0) / func_255168 (0x255168)(.., 0x13D4D8,
// obj); with a model +0x188 the box size and +0x28 of func_21B3A8 (0x21B3A8) are copied; then func_1FF260
// (0x1FF260)(obj + 0x38, 0x6BF888, 0, 0x8000). Returns obj.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0013c610 {
PS2X_DECOMP(0x13C610, Construct_13C610, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), parent = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13B6A8u, {obj, parent});
    g.st32(obj + 0x34, 0x68F930u);
    g.st32(obj + 0x3C, 0x68F9F8u);
    g.st32(obj + 0x84, 0x68F9B8u);
    g.st32(obj + 0x48, 0x68F810u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xD8});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xE0});
    g.st32(obj + 0x184, 0);
    g.st32(obj + 0x188, 0);
    g.st32(obj + 0x148, 0);
    g.st32(obj + 0x14C, 0);
    g.st32(obj + 0x150, 0);
    g.st32(obj + 0x144, 0);
    g.st32(obj + 0x18C, g.ld32(0x338420u));
    g.st32(0x338420u, obj);
    const uint32_t node = call(rdram, ctx, runtime, 0x1FE338u, {parent, 0x68F7D0u});
    call(rdram, ctx, runtime, 0x255168u, {node, 0x13D4D8u, obj});
    const uint32_t model = g.ld32(obj + 0x188);
    g.st32(obj + 0xF4, 0);
    g.st32(obj + 0xF0, 0);
    g.st32(obj + 0x180, 0);
    g.st32(obj + 0x17C, 0);
    if (model != 0)
    {
        const uint32_t box = call(rdram, ctx, runtime, 0x21B3A8u, {model});
        if (box != 0)
        {
            ctx->f[0] = FPU_SUB_S(g.ldf(box + 0x10), g.ldf(box + 0x4));
            g.stf(obj + 0x148, ctx->f[0]);
            ctx->f[1] = FPU_SUB_S(g.ldf(box + 0x14), g.ldf(box + 0x8));
            g.stf(obj + 0x14C, ctx->f[1]);
            ctx->f[0] = FPU_SUB_S(g.ldf(box + 0x18), g.ldf(box + 0xC));
            g.stf(obj + 0x150, ctx->f[0]);
            ctx->f[1] = g.ldf(box + 0x28);
            g.stf(obj + 0x144, ctx->f[1]);
        }
    }
    else
        setReg(ctx, 4, 0);
    g.st32(obj + 0xE8, 0);
    g.st32(obj + 0x190, 0);
    g.st32(obj + 0xEC, 1);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6BF888u, 0, 0x8000u});
    ret(ctx, obj);
}
} // namespace fn_0013c610

// ===== 0x13C758 Destruct_13C758 (was 0013c758_Destruct_13C758.cpp) =====
// 0x13C758 Destruct_13C758(obj, x): the destructor body: the vtables 0x68F9F8 (+0x3C), 0x68F810 (+0x48),
// 0x68F9B8 (+0x84) and 0x68F930 (+0x34) go back in, +0xD8 and +0xE0 are taken off the listener list +0x38
// (func_1FEC30
// (0x1FEC30)) and freed (func_1FEB08 (0x1FEB08)), so are the listeners 0x6BF880, 0x6F8880 and 0x6BF888; obj is
// unlinked
// from the list *0x338420 (next at +0x18C; the game assumes it is in there), func_13D530 (0x13D530)(obj), func_1FEFB0
// (0x1FEFB0)(id, 2) for +0xE0 and +0xD8, then the base destructor func_13B858 (0x13B858)(obj, x)
#include "ps2x_decomp.h"
namespace fn_0013c758 {
PS2X_DECOMP(0x13C758, Destruct_13C758, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x68F9F8u);
    g.st32(obj + 0x48, 0x68F810u);
    g.st32(obj + 0x84, 0x68F9B8u);
    g.st32(obj + 0x34, 0x68F930u);
    const uint32_t list = obj + 0x38;
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0xD8});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xD8});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0xE0});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xE0});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6BF880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6BF888u});
    if (g.ld32(0x338420u) == obj)
        g.st32(0x338420u, g.ld32(obj + 0x18C));
    else
    {
        uint32_t prev = g.ld32(0x338420u);
        while (g.ld32(prev + 0x18C) != obj)
            prev = g.ld32(prev + 0x18C);
        g.st32(prev + 0x18C, g.ld32(obj + 0x18C));
    }
    call(rdram, ctx, runtime, 0x13D530u, {obj});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xE0, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xD8, 2});
    call(rdram, ctx, runtime, 0x13B858u, {obj, x});
    retVoid(ctx);
}
} // namespace fn_0013c758

// ===== 0x13C8B0 CreateBody_13C8B0 (was 0013c8b0_CreateBody_13C8B0.cpp) =====
// 0x13C8B0 CreateBody_13C8B0(obj): unless it has one (+0xF4), builds the physics body: the old atomic goes
// (Release_13D530 (0x13D530)), a new one (NewObject2552E0_2552E0 (0x2552E0), kept in +0xF0) gets a new frame
// (NewImageObject_226248 (0x226248), RpAtomicSetFrame_255FC0 (0x255FC0)). The frame's matrix (+0x40, +0x10..+0x4F) is
// copied and its three axes normalised, their lengths kept as the scale +0x160..+0x168 (Vec3Normalize_24EA20
// (0x24EA20)).
// The shape (CreateObject54_2D6FB0 (0x2D6FB0), its +0) is a box (+0x140 = 0: half the scale, or of +0x148..+0x150
// without
// +0x17C; ConstructWithVtable6AE300_2A81F8 (0x2A81F8)) or a sphere (1: radius +0x144, InitWithRadius_2A9038
// (0x2A9038)),
// the volume worked out from it; it gets +0x16C, +0x170 and the sphere's radius (SetTreeFloat50_2A9DE8 (0x2A9DE8),
// SetTreeFloat54_2A9D58 (0x2A9D58), SetFloat4C_2A9C68 (0x2A9C68)), the body the mass +0x174 * volume (func_2B2D88
// (0x2B2D88)). The body object (CreateObject34_2D6DC0 (0x2D6DC0), kept in +0xF4) is set up
// (DestroyUnlessField50_2D7000
// (0x2D7000)), attached to the atomic (SetAttachedChild_2D7278 (0x2D7278)) and given the normalised matrix (+0x10
// +8);
// +0x44 = 4.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0013c8b0 {
PS2X_DECOMP(0x13C8B0, CreateBody_13C8B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const uint32_t m = frame.at(0), half = frame.at(0x40);
    if (g.ld32(obj + 0xF4) != 0)
    {
        ret(ctx, g.ld32(obj + 0xF4));
        return;
    }
    if (g.ld32(obj + 0xF0) != 0)
        call(rdram, ctx, runtime, 0x13D530u, {obj});
    g.st32(obj + 0xF0, call(rdram, ctx, runtime, 0x2552E0u));
    const uint32_t atomicFrame = call(rdram, ctx, runtime, 0x226248u);
    call(rdram, ctx, runtime, 0x255FC0u, {g.ld32(obj + 0xF0), atomicFrame});
    const uint32_t from = g.ld32(obj + 0x40) + 0x10;
    for (uint32_t i = 0; i < 0x40; i += 4)
        g.st32(m + i, g.ld32(from + i));
    // a2 / a3 / t0: left by the 64-bit copy
    setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(from + 0x28 + 4)) << 32 | g.ld32(from + 0x28));
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(from + 0x30 + 4)) << 32 | g.ld32(from + 0x30));
    setReg64(ctx, 8, static_cast<uint64_t>(g.ld32(from + 0x38 + 4)) << 32 | g.ld32(from + 0x38));
    for (uint32_t axis = 0; axis < 3; ++axis)
    {
        call(rdram, ctx, runtime, 0x24EA20u, {m + 0x10 * axis, m + 0x10 * axis});
        g.stf(obj + 0x160 + 4 * axis, ctx->f[0]);
    }
    const uint32_t body = call(rdram, ctx, runtime, 0x2D6FB0u);
    const uint32_t shape = g.ld32(body);
    const float zero = 0.0f;
    float volume = zero, radius = zero;
    const uint32_t kind = g.ld32(obj + 0x140);
    if (kind == 0)
    {
        const uint32_t size = g.ld32(obj + 0x17C) != 0 ? obj + 0x160 : obj + 0x148;
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.stf(half + i, FPU_MUL_S(g.ldf(size + i), 0.5f));
        call(rdram, ctx, runtime, 0x2A81F8u, {shape, half});
        volume = FPU_MUL_S(FPU_MUL_S(g.ldf(size + 0), g.ldf(size + 4)), g.ldf(size + 8));
    }
    else if (kind == 1)
    {
        ctx->f[12] = g.ldf(obj + 0x144);
        call(rdram, ctx, runtime, 0x2A9038u, {shape});
        radius = g.ldf(obj + 0x144);
        // 4/3 pi r^3, in the game's order
        volume = FPU_MUL_S(FPU_MUL_S(radius, radius), radius);
        volume = FPU_MUL_S(volume, asFloat(0x40490FDBu));
        volume = FPU_MUL_S(volume, 4.0f);
        volume = FPU_DIV_S(volume, 3.0f);
    }
    ctx->f[12] = g.ldf(obj + 0x16C);
    call(rdram, ctx, runtime, 0x2A9DE8u, {shape});
    ctx->f[12] = g.ldf(obj + 0x170);
    call(rdram, ctx, runtime, 0x2A9D58u, {shape});
    ctx->f[12] = radius;
    call(rdram, ctx, runtime, 0x2A9C68u, {shape});
    ctx->f[12] = FPU_MUL_S(g.ldf(obj + 0x174), volume);
    call(rdram, ctx, runtime, 0x2B2D88u, {body, 0});
    g.st32(obj + 0xF4, call(rdram, ctx, runtime, 0x2D6DC0u, {body}));
    call(rdram, ctx, runtime, 0x2D7000u, {body});
    call(rdram, ctx, runtime, 0x2D7278u, {g.ld32(obj + 0xF0), g.ld32(obj + 0xF4)});
    const uint32_t to = g.ld32(g.ld32(g.ld32(obj + 0xF4) + 0x10) + 8);
    for (uint32_t i = 0; i < 0x40; i += 4)
        g.st32(to + i, g.ld32(m + i));
    g.st32(obj + 0x44, 4);
    setReg64(ctx, 2, static_cast<uint64_t>(g.ld32(m + 0x20 + 4)) << 32 | g.ld32(m + 0x20)); // v0: left by the copy
    retVoid(ctx);
}
} // namespace fn_0013c8b0

// ===== 0x13CBF0 Start_13CBF0 (was 0013cbf0_Start_13CBF0.cpp) =====
// 0x13CBF0 Start_13CBF0(obj): once (+0xE8 = 1 after): func_13C8B0 (0x13C8B0); with +0x178 set,
// func_24B9F0 (0x24B9F0)(obj + 0x100, +0xF4->+0x10->+8) and the squared sizes +0x154..+0x15C of either half of
// +0x160..+0x168
// (with +0x17C) or +0x148..+0x150; then the method +0x34/+0x68 (obj, +0xC) and func_1FF260 (0x1FF260)(obj + 0x38,
// 0x6F8880, 0, 0x8000); returns 1 (or +0xE8 when it was already set).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0013cbf0 {
PS2X_DECOMP(0x13CBF0, Start_13CBF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t started = g.ld32(obj + 0xE8);
    if (started != 0)
    {
        ret(ctx, started);
        return;
    }
    call(rdram, ctx, runtime, 0x13C8B0u);
    if (g.ld32(obj + 0x178) != 0)
    {
        call(rdram, ctx, runtime, 0x24B9F0u, {obj + 0x100, g.ld32(g.ld32(g.ld32(obj + 0xF4) + 0x10) + 8)});
        if (g.ld32(obj + 0x17C) != 0)
        {
            ctx->f[3] = 0.5f;
            ctx->f[0] = FPU_MUL_S(g.ldf(obj + 0x160), ctx->f[3]);
            ctx->f[1] = FPU_MUL_S(g.ldf(obj + 0x164), ctx->f[3]);
            ctx->f[2] = FPU_MUL_S(g.ldf(obj + 0x168), ctx->f[3]);
        }
        else
        {
            ctx->f[0] = g.ldf(obj + 0x148);
            ctx->f[1] = g.ldf(obj + 0x14C);
            ctx->f[2] = g.ldf(obj + 0x150);
        }
        ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[0]);
        ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[1]);
        ctx->f[2] = FPU_MUL_S(ctx->f[2], ctx->f[2]);
        g.stf(obj + 0x154, ctx->f[0]);
        g.stf(obj + 0x158, ctx->f[1]);
        g.stf(obj + 0x15C, ctx->f[2]);
    }
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x68));
    const uint32_t method = g.ld32(vtable + 0x6C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, g.ld32(obj + 0xC)});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    g.st32(obj + 0xE8, 1);
    ret(ctx, 1);
}
} // namespace fn_0013cbf0

// ===== 0x13CCD0 OnMessage_13CCD0 (was 0013ccd0_OnMessage_13CCD0.cpp) =====
// 0x13CCD0 OnMessage_13CCD0(obj, msg): after the base handler CallThenOnPart4C_13BA18 (0x13BA18) the message
// id (*msg) picks: while off (+0xE8 clear) +0xD8 starts the effect (Start_13CBF0 (0x13CBF0)), as 0x6BF880 always
// does;
// while on, +0xE0 or 0x6BF888 stop it: the light +0xF4 leaves the world list at 0x338BC4 (Remove_199028 (0x199028)),
// SetAttachedChild_2D7278 (0x2D7278)(+0xF0, 0), ReleaseAndFree_2D6E18 (0x2D6E18)), the atomic +0xF0 and its frame are
// destroyed (RpAtomicSetFrame_255FC0 (0x255FC0), RwFrameDestroy_226348 (0x226348), RpAtomicDestroy_2554D0
// (0x2554D0)),
// the update id 0x6F8880 is dropped from the set +0x38 (ReleaseRef_1FEC30 (0x1FEC30)) and +0xE8 = 0. The update id
// copies the light's matrix (+0xF4 +0x10 +8) into the frame +0x40, its rows scaled by +0x160 / +0x164 / +0x168 when
// +0x17C
// is set (ClearFlags20003_24B650 (0x24B650), LinkIntoList731084_2264B8 (0x2264B8)).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0013ccd0 {
PS2X_DECOMP(0x13CCD0, OnMessage_13CCD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x13BA18u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    auto stop = [&]() {
        const uint32_t light = g.ld32(obj + 0xF4);
        if (light != 0)
        {
            call(rdram, ctx, runtime, 0x199028u, {g.ld32(0x338BC4u), light});
            if (g.ld32(obj + 0xF0) != 0)
                call(rdram, ctx, runtime, 0x2D7278u, {g.ld32(obj + 0xF0), 0});
            call(rdram, ctx, runtime, 0x2D6E18u, {g.ld32(obj + 0xF4)});
            g.st32(obj + 0xF4, 0);
        }
        const uint32_t atomic = g.ld32(obj + 0xF0);
        if (atomic != 0)
        {
            const uint32_t atomicFrame = g.ld32(atomic + 4);
            call(rdram, ctx, runtime, 0x255FC0u, {atomic, 0});
            call(rdram, ctx, runtime, 0x226348u, {atomicFrame});
            call(rdram, ctx, runtime, 0x2554D0u, {g.ld32(obj + 0xF0)});
            g.st32(obj + 0xF0, 0);
        }
        const uint32_t v0 = call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
        g.st32(obj + 0xE8, 0);
        return v0;
    };
    if (g.ld32(obj + 0xE8) == 0)
    {
        if (id == g.ld32(obj + 0xD8))
        {
            (static_cast<void>(call(rdram, ctx, runtime, 0x13CBF0u, {obj})), retVoid(ctx));
            return;
        }
    }
    else if (id == g.ld32(obj + 0xE0))
    {
        ret(ctx, stop());
        return;
    }
    if (id == g.ld32(0x6F8880u))
    {
        const uint32_t light = g.ld32(obj + 0xF4);
        if (light == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t from = g.ld32(g.ld32(light + 0x10) + 8), m = g.ld32(obj + 0x40) + 0x10;
        for (uint32_t i = 0; i < 0x40; i += 4)
            g.st32(m + i, g.ld32(from + i));
        if (g.ld32(obj + 0x17C) != 0)
        {
            for (uint32_t row = 0; row < 3; ++row)
                for (uint32_t i = 0; i < 0xC; i += 4)
                    g.stf(m + 0x10 * row + i, FPU_MUL_S(g.ldf(m + 0x10 * row + i), g.ldf(obj + 0x160 + 4 * row)));
        }
        // a1 .. t0: left by the 64-bit copy
        setReg(ctx, 5, g.ld32(obj + 0x40));
        setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(from + 0x28 + 4)) << 32 | g.ld32(from + 0x28));
        setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(from + 0x30 + 4)) << 32 | g.ld32(from + 0x30));
        setReg64(ctx, 8, static_cast<uint64_t>(g.ld32(from + 0x38 + 4)) << 32 | g.ld32(from + 0x38));
        call(rdram, ctx, runtime, 0x24B650u, {m});
        (static_cast<void>(call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)})), retVoid(ctx));
        return;
    }
    if (id == g.ld32(0x6BF880u))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x13CBF0u, {obj})), retVoid(ctx));
        return;
    }
    if (id != g.ld32(0x6BF888u))
    {
        ret(ctx, 0x6C0000u); // the lui of the id's address, left in v0
        return;
    }
    if (g.ld32(obj + 0xE8) == 0)
    {
        ret(ctx, 0);
        return;
    }
    ret(ctx, stop());
}
} // namespace fn_0013ccd0

// ===== 0x13CFB0 ReadRecords_13CFB0 (was 0013cfb0_ReadRecords_13CFB0.cpp) =====
// 0x13CFB0 ReadRecords_13CFB0(obj, x): the record reader as in
// ReadRecords_10B550 (records from func_1FC700 (0x1FC700)(&cursor, x, *0x6B47C0) after func_13B438 (0x13B438)(obj,
// x)):
// kinds 0, 1 give func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0xD8 / + 0xE0, r + 8, 0), kind 2 the flag +0xEC, kind 3
// copies r->+8 to +0x140, kinds 4-6 the floats +0x16C, +0x170, +0x174, kinds 7-10 the flags +0x178, +0x17C, +0x180,
// +0x190 (r->+8 != 0)
#include "ps2x_decomp.h"
namespace fn_0013cfb0 {
PS2X_DECOMP(0x13CFB0, ReadRecords_13CFB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13B438u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B47C0u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x68F7E0
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xD8, r + 8, 0});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xE0, r + 8, 0});
                break;
            case 2:
                g.st32(obj + 0xEC, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 3:
                g.st32(obj + 0x140, g.ld32(r + 8));
                break;
            case 4:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x16C, ctx->f[0]);
                break;
            case 5:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x170, ctx->f[0]);
                break;
            case 6:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x174, ctx->f[0]);
                break;
            case 7:
                g.st32(obj + 0x178, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 8:
                g.st32(obj + 0x17C, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 9:
                g.st32(obj + 0x180, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 10:
                g.st32(obj + 0x190, g.ld32(r + 8) != 0 ? 1u : 0u);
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
} // namespace fn_0013cfb0

// ===== 0x13D168 ReadRecords_13D168 (was 0013d168_ReadRecords_13D168.cpp) =====
// 0x13D168 ReadRecords_13D168(obj, x): the base call func_13B510 (0x13B510)(obj, x), then func_1FC700
// (0x1FC700)(&cursor, x, *0x701A68) finds x's records; for each record r (until one with r->+0 = 0; the next is r +
// r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)): a record of kind 1 gives func_1FE580 (0x1FE580)(obj->+0x40, r)
// when obj->+0x40 is set
#include "ps2x_decomp.h"
namespace fn_0013d168 {
PS2X_DECOMP(0x13D168, ReadRecords_13D168, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13B510u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x701A68u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 1 && g.ld32(obj + 0x40) != 0)
                call(rdram, ctx, runtime, 0x1FE580u, {g.ld32(obj + 0x40), r});
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_0013d168

// ===== 0x13D210 SegmentHitsBox_13D210 (was 0013d210_SegmentHitsBox_13D210.cpp) =====
// 0x13D210 SegmentHitsBox_13D210(box, from, to): both points are taken into the box's space (func_24EBA8
// (0x24EBA8) with the matrix +0x100); for each axis x, y, z that the segment crosses (the two coordinates differ in
// sign), the crossing point's other two coordinates, squared, are tested against the squared half sizes +0x154 /
// +0x158 /
// +0x15C. Returns 1 when one lies inside, else 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0013d210 {
PS2X_DECOMP(0x13D210, SegmentHitsBox_13D210, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2);
    const Frame frame(ctx, 0x70);
    const uint32_t p = frame.at(0), q = frame.at(0x10), hit = frame.at(0x20);
    call(rdram, ctx, runtime, 0x24EBA8u, {p, from, box + 0x100});
    call(rdram, ctx, runtime, 0x24EBA8u, {q, to, box + 0x100});
    // the crossing of plane a = 0; true when the point lies within the half sizes on axes b and c
    auto crosses = [&](uint32_t a, uint32_t b, uint32_t c) {
        ctx->f[2] = g.ldf(p + 4 * a);
        ctx->f[4] = g.ldf(q + 4 * a);
        ctx->f[1] = 0.0f;
        ctx->f[0] = FPU_MUL_S(ctx->f[2], ctx->f[4]);
        ctx->f[5] = g.ldf(p + 4 * b);
        if (!setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1])))
            return false;
        ctx->f[4] = FPU_SUB_S(ctx->f[4], ctx->f[2]);
        ctx->f[2] = FPU_NEG_S(ctx->f[2]);
        ctx->f[3] = g.ldf(p + 4 * c);
        ctx->f[0] = FPU_SUB_S(g.ldf(q + 4 * b), ctx->f[5]);
        if (ctx->f[4] == 0.0f)
            ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
        ctx->f[2] = FPU_DIV_S(ctx->f[2], ctx->f[4]);
        ctx->f[6] = g.ldf(box + 0x154 + 4 * b);
        ctx->f[1] = FPU_SUB_S(g.ldf(q + 4 * c), ctx->f[3]);
        ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[2]);
        ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[2]);
        ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[5]);
        ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[3]);
        ctx->f[2] = FPU_MUL_S(ctx->f[0], ctx->f[0]);
        g.stf(hit + 4 * b, ctx->f[0]);
        g.stf(hit + 4 * c, ctx->f[1]);
        if (!setCC(ctx, FPU_C_OLT_S(ctx->f[2], ctx->f[6])))
            return false;
        ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[1]);
        ctx->f[0] = g.ldf(box + 0x154 + 4 * c);
        return setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[0]));
    };
    ret(ctx, crosses(0, 1, 2) || crosses(1, 0, 2) || crosses(2, 0, 1) ? 1 : 0);
}
} // namespace fn_0013d210

// ===== 0x13D410 FileStatics_13D410 (was 0013d410_FileStatics_13D410.cpp) =====
// 0x13D410 FileStatics_13D410(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B47C0 = func_1FC9A8 (0x1FC9A8)(0x68FA18) and the
// pool
// at 0x6B47C8 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x68FA18, New13C610_13D490 (0x13D490), 0x1A0));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0013d410 {
PS2X_DECOMP(0x13D410, FileStatics_13D410, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B47C0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68FA18u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B47C8u, 0x68FA18u, 0x13D490u, 0x1A0});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B47C8u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0013d410

// ===== 0x13D490 New13C610_13D490 (was 0013d490_New13C610_13D490.cpp) =====
// 0x13D490 New13C610_13D490(owner): allocates 0x1A0 bytes (func_2023C0 (0x2023C0)(0x1A0, 2)),
// constructs it with func_13C610 (0x13C610)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0013d490 {
PS2X_DECOMP(0x13D490, New13C610_13D490, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x1A0, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x13C610u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0013d490

// ===== 0x13D4D8 LinkOrReturn_13D4D8 (was 0013d4d8_LinkOrReturn_13D4D8.cpp) =====
// 0x13D4D8 LinkOrReturn_13D4D8(item, box): when item->+0x18 is set, box->+0x188 = it, box->+0x184 = item
// and returns 0; else returns item
#include "ps2x_decomp.h"
namespace fn_0013d4d8 {
PS2X_DECOMP(0x13D4D8, LinkOrReturn_13D4D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t item = reg64(ctx, 4);
    const uint32_t box = arg(ctx, 1);
    const uint32_t next = g.ld32(static_cast<uint32_t>(item) + 0x18);
    if (next != 0)
    {
        g.st32(box + 0x188, next);
        g.st32(box + 0x184, static_cast<uint32_t>(item));
        setReg64(ctx, 2, 0);
    }
    else
    {
        setReg64(ctx, 2, item);
    }
    retVoid(ctx);
}
} // namespace fn_0013d4d8

// ===== 0x13D4F8 StartSoundIfSet_13D4F8 (was 0013d4f8_StartSoundIfSet_13D4F8.cpp) =====
// 0x13D4F8 StartSoundIfSet_13D4F8(obj): when obj->+0xEC is set, Call1FECD8IfNot701A70_1FF260 (0x1FF260)(obj +
// 0x38, 0x6BF880, 0, 0x8000); returns what that returns, else 0
#include "ps2x_decomp.h"
namespace fn_0013d4f8 {
PS2X_DECOMP(0x13D4F8, StartSoundIfSet_13D4F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t on = g.ld32(obj + 0xEC);
    setReg(ctx, 2, on);
    setReg(ctx, 5, 0x6C0000u);
    if (on != 0)
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6BF880u, 0, 0x8000});
    retVoid(ctx);
}
} // namespace fn_0013d4f8

// ===== 0x13D530 Release_13D530 (was 0013d530_Release_13D530.cpp) =====
// 0x13D530 Release_13D530(obj): when obj->+0xF4 is set: func_199028 (0x199028)(*0x338BC4, it),
// func_2D7278 (0x2D7278)(obj->+0xF0, 0) when that is set, func_2D6E18 (0x2D6E18)(obj->+0xF4) and +0xF4 = 0; then when
// m = obj->+0xF0 is set: func_255FC0 (0x255FC0)(m, 0), func_226348 (0x226348)(m->+4 as it was before),
// func_2554D0 (0x2554D0)(obj->+0xF0) and +0xF0 = 0
#include "ps2x_decomp.h"
namespace fn_0013d530 {
PS2X_DECOMP(0x13D530, Release_13D530, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(obj + 0xF4) != 0)
    {
        call(rdram, ctx, runtime, 0x199028u, {g.ld32(0x338BC4u), g.ld32(obj + 0xF4)});
        if (g.ld32(obj + 0xF0) != 0)
            call(rdram, ctx, runtime, 0x2D7278u, {g.ld32(obj + 0xF0), 0});
        call(rdram, ctx, runtime, 0x2D6E18u, {g.ld32(obj + 0xF4)});
        g.st32(obj + 0xF4, 0);
    }
    const uint32_t m = g.ld32(obj + 0xF0);
    setReg(ctx, 2, m);
    setReg(ctx, 5, 0);
    if (m != 0)
    {
        const uint32_t inner = g.ld32(m + 4);
        call(rdram, ctx, runtime, 0x255FC0u, {m, 0});
        call(rdram, ctx, runtime, 0x226348u, {inner});
        call(rdram, ctx, runtime, 0x2554D0u, {g.ld32(obj + 0xF0)});
        g.st32(obj + 0xF0, 0);
    }
    retVoid(ctx);
}
} // namespace fn_0013d530

// ===== 0x13D5B8 Show_13D5B8 (was 0013d5b8_Show_13D5B8.cpp) =====
// 0x13D5B8 Show_13D5B8(obj, x): when x is set and the word at x->+0x7C (a pointer) is set and nonzero:
// func_199548 (0x199548)(*0x338BC4, that word, obj->+0xF4, -1, 1 when obj->+0x178 is set, else 7), then
// func_2ACEE0 (0x2ACEE0)(obj->+0xF4->+0x24, obj->+0xF4, 5 when obj->+0x190 is set, else 1)
#include "ps2x_decomp.h"
namespace fn_0013d5b8 {
PS2X_DECOMP(0x13D5B8, Show_13D5B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    const uint32_t mgr = g.ld32(0x338BC4u);
    setReg(ctx, 2, 0x340000u);
    if (x == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t p = g.ld32(static_cast<uint32_t>(x) + 0x7C);
    const uint32_t w = p != 0 ? g.ld32(p) : 0u;
    if (w == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t mode = g.ld32(obj + 0x178) != 0 ? 1u : 7u;
    call(rdram, ctx, runtime, 0x199548u, {mgr, w, g.ld32(obj + 0xF4), 0xFFFFFFFFu, mode});
    const uint32_t item = g.ld32(obj + 0xF4);
    const uint32_t how = g.ld32(obj + 0x190) != 0 ? 5u : 1u;
    call(rdram, ctx, runtime, 0x2ACEE0u, {g.ld32(g.ld32(obj + 0xF4) + 0x24), item, how});
    retVoid(ctx);
}
} // namespace fn_0013d5b8

// ===== 0x13D658 DoNothing_13D658 (was 0013d658_DoNothing_13D658.cpp) =====
// 0x13D658 DoNothing_13D658(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0013d658 {
PS2X_DECOMP(0x13D658, DoNothing_13D658, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0013d658

// ===== 0x13D660 AnyAccepts_13D660 (was 0013d660_AnyAccepts_13D660.cpp) =====
// 0x13D660 AnyAccepts_13D660(a, b): 1 when func_13D210 (0x13D210)(node, a, b) returns nonzero for a node of
// the list at *0x338420 (next at +0x18C) with +0x180, +0xE8 and +0x178 set and +0x140 0; else 0
#include "ps2x_decomp.h"
namespace fn_0013d660 {
PS2X_DECOMP(0x13D660, AnyAccepts_13D660, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    for (uint32_t node = g.ld32(0x338420u); node != 0; node = g.ld32(node + 0x18C))
    {
        if (g.ld32(node + 0x180) == 0 || g.ld32(node + 0xE8) == 0 || g.ld32(node + 0x178) == 0 ||
            g.ld32(node + 0x140) != 0)
            continue;
        if (call(rdram, ctx, runtime, 0x13D210u, {node, a, b}) != 0)
        {
            ret(ctx, 1);
            return;
        }
    }
    ret(ctx, 0);
}
} // namespace fn_0013d660

// ===== 0x13D700 StaticConstructors_13D700 (was 0013d700_StaticConstructors_13D700.cpp) =====
// 0x13D700 StaticConstructors_13D700(): runs the static constructors of one source file: func_13D410 (0x13D410)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013d700 {
PS2X_DECOMP(0x13D700, StaticConstructors_13D700, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13D410u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0013d700

// ===== 0x13D720 StaticDestructors_13D720 (was 0013d720_StaticDestructors_13D720.cpp) =====
// 0x13D720 StaticDestructors_13D720(): runs the static destructors of one source file: func_13D410 (0x13D410)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013d720 {
PS2X_DECOMP(0x13D720, StaticDestructors_13D720, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13D410u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0013d720

// ===== 0x13D740 FileStatics_13D740 (was 0013d740_FileStatics_13D740.cpp) =====
// 0x13D740 FileStatics_13D740(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B47D0 = func_1FC9A8 (0x1FC9A8)(0x68FC38) and the
// pool
// at 0x6B47D8 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x68FC38, New13D808_13D7C0 (0x13D7C0), 0xDC));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0013d740 {
PS2X_DECOMP(0x13D740, FileStatics_13D740, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B47D0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68FC38u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B47D8u, 0x68FC38u, 0x13D7C0u, 0xDC});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B47D8u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0013d740

// ===== 0x13D7C0 New13D808_13D7C0 (was 0013d7c0_New13D808_13D7C0.cpp) =====
// 0x13D7C0 New13D808_13D7C0(owner): allocates 0xDC bytes (func_2023C0 (0x2023C0)(0xDC, 2)),
// constructs it with func_13D808 (0x13D808)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0013d7c0 {
PS2X_DECOMP(0x13D7C0, New13D808_13D7C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xDC, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x13D808u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0013d7c0

// ===== 0x13D808 Construct_13D808 (was 0013d808_Construct_13D808.cpp) =====
// 0x13D808 Construct_13D808(obj): a constructor: the base constructor func_13B6A8 (0x13B6A8)(obj), vtables
// +0x3C = 0x68FB90, +0x84 = 0x68FA30, +0x34 = 0x68FBB0, +0x48 = 0x68FA70, the member at +0x4C set up (func_107C40
// (0x107C40)), then +0xD8 = func_108298 (0x108298)(func_107B60 (0x107B60)(obj + 0x4C)); returns obj
#include "ps2x_decomp.h"
namespace fn_0013d808 {
PS2X_DECOMP(0x13D808, Construct_13D808, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13B6A8u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x68FB90u);
    g.st32(o + 0x84, 0x68FA30u);
    g.st32(o + 0x34, 0x68FBB0u);
    g.st32(o + 0x48, 0x68FA70u);
    call(rdram, ctx, runtime, 0x107C40u, {o + 0x4C, 0x68FA30u, 0x68FBB0u});
    const uint32_t r = call(rdram, ctx, runtime, 0x107B60u, {o + 0x4C});
    g.st32(o + 0xD8, call(rdram, ctx, runtime, 0x108298u, {r}));
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0013d808

// ===== 0x13D888 Destroy_13D888 (was 0013d888_Destroy_13D888.cpp) =====
// 0x13D888 Destroy_13D888(obj, flags): a destructor: vtables +0x3C = 0x68FB90, +0x48 = 0x68FA70, +0x84 =
// 0x68FA30, +0x34 = 0x68FBB0, the object at +0xD8 destroyed and freed (func_1081F0 (0x1081F0)(it, 3)) when set and
// +0xD8 = 0, then the base destructor func_13B858 (0x13B858)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0013d888 {
PS2X_DECOMP(0x13D888, Destroy_13D888, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t d8 = g.ld32(o + 0xD8);
    g.st32(o + 0x3C, 0x68FB90u);
    g.st32(o + 0x84, 0x68FA30u);
    g.st32(o + 0x34, 0x68FBB0u);
    g.st32(o + 0x48, 0x68FA70u);
    setReg(ctx, 6, 0x68FBB0u);
    setReg(ctx, 7, d8);
    if (d8 != 0)
    {
        call(rdram, ctx, runtime, 0x1081F0u, {d8, 3});
        g.st32(o + 0xD8, 0);
    }
    call(rdram, ctx, runtime, 0x13B858u, {o, flags});
    retVoid(ctx);
}
} // namespace fn_0013d888

// ===== 0x13D908 HandleMessage_13D908 (was 0013d908_HandleMessage_13D908.cpp) =====
// 0x13D908 HandleMessage_13D908(obj, msg): func_107B18 (0x107B18)(obj + 0x4C, msg); then when msg->+0 is the word at
// 0x6F8880, obj->+0xD8 is set and msg->+4->+0x18 is set, func_107F58 (0x107F58)(obj->+0xD8, ...)
#include "ps2x_decomp.h"
namespace fn_0013d908 {
PS2X_DECOMP(0x13D908, HandleMessage_13D908, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x107B18u, {obj + 0x4C});
    setReg(ctx, 2, 0x700000u);
    if (g.ld32(msg) == g.ld32(0x6F8880u))
    {
        const uint32_t target = g.ld32(obj + 0xD8);
        setReg(ctx, 4, g.ld32(msg + 4));
        if (target != 0)
        {
            setReg(ctx, 2, g.ld32(g.ld32(msg + 4) + 0x18));
            if (g.ld32(g.ld32(msg + 4) + 0x18) != 0)
            {
                setReg(ctx, 4, target);
                call(rdram, ctx, runtime, 0x107F58u);
            }
        }
    }
    retVoid(ctx);
}
} // namespace fn_0013d908

// ===== 0x13D970 StaticConstructors_13D970 (was 0013d970_StaticConstructors_13D970.cpp) =====
// 0x13D970 StaticConstructors_13D970(): runs the static constructors of one source file: func_13D740 (0x13D740)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013d970 {
PS2X_DECOMP(0x13D970, StaticConstructors_13D970, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13D740u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0013d970

// ===== 0x13D990 StaticDestructors_13D990 (was 0013d990_StaticDestructors_13D990.cpp) =====
// 0x13D990 StaticDestructors_13D990(): runs the static destructors of one source file: func_13D740 (0x13D740)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013d990 {
PS2X_DECOMP(0x13D990, StaticDestructors_13D990, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13D740u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0013d990

// ===== 0x13D9B0 Construct_13D9B0 (was 0013d9b0_Construct_13D9B0.cpp) =====
// 0x13D9B0 Construct_13D9B0(obj, x): the type words +0x3C = 0x68FDD0, +0x48 = 0x68FCB0, +0x84 = 0x68FC70,
// +0x34 = 0x68FDF0; the six handles +0xEC, +0xF4, +0xFC, +0x104, +0x10C, +0x114 are each added to the list at +0x38
// (func_1FEC30 (0x1FEC30)) and set up (func_1FEB08 (0x1FEB08)); a +0xE8 is released (func_1081F0 (0x1081F0)(+0xE8,
// 3))
// and cleared; then the handles get func_1FEFB0 (0x1FEFB0)(h, 2) last to first, and func_13B858 (0x13B858)(obj, x)
// finishes; returns what that returns
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_0013d9b0 {
PS2X_DECOMP(0x13D9B0, Construct_13D9B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const uint32_t handles[] = {0xEC, 0xF4, 0xFC, 0x104, 0x10C, 0x114};
    g.st32(obj + 0x3C, 0x68FDD0u);
    g.st32(obj + 0x48, 0x68FCB0u);
    g.st32(obj + 0x84, 0x68FC70u);
    g.st32(obj + 0x34, 0x68FDF0u);
    for (const uint32_t h : handles)
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + h});
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + h});
    }
    if (g.ld32(obj + 0xE8) != 0)
    {
        call(rdram, ctx, runtime, 0x1081F0u, {g.ld32(obj + 0xE8), 3});
        g.st32(obj + 0xE8, 0);
    }
    for (uint32_t i = 6; i-- > 0;)
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + handles[i], 2});
    (static_cast<void>(call(rdram, ctx, runtime, 0x13B858u, {obj, x})), retVoid(ctx));
}
} // namespace fn_0013d9b0

// ===== 0x13DB48 ReadRecords_13DB48 (was 0013db48_ReadRecords_13DB48.cpp) =====
// 0x13DB48 ReadRecords_13DB48(obj, x): the record reader as in
// ReadRecords_10B550 but on the base reader func_13B438 (0x13B438)(obj, x) and the records from func_1FC700
// (0x1FC700)
// (&cursor, x, *0x6B47E0): kinds 0 and 1 the floats +0xD8 / +0xDC, kinds 2-7 func_1FF3D0 (0x1FF3D0)(obj + 0x38,
// obj + 0xEC / 0xF4 / 0xFC / 0x104 / 0x10C / 0x114, r + 8, 0)
#include "ps2x_decomp.h"
namespace fn_0013db48 {
PS2X_DECOMP(0x13DB48, ReadRecords_13DB48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13B438u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B47E0u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x68FC50
            {
            case 0:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0xD8, ctx->f[0]);
                break;
            case 1:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0xDC, ctx->f[0]);
                break;
            case 2:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xEC, r + 8, 0});
                break;
            case 3:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xF4, r + 8, 0});
                break;
            case 4:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xFC, r + 8, 0});
                break;
            case 5:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x104, r + 8, 0});
                break;
            case 6:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x10C, r + 8, 0});
                break;
            case 7:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x114, r + 8, 0});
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
} // namespace fn_0013db48

// ===== 0x13DC90 OnMessage_13DC90 (was 0013dc90_OnMessage_13DC90.cpp) =====
// 0x13DC90 OnMessage_13DC90(obj, msg): after the base handler CallThenOnPart4C_13BA18 (0x13BA18) the message
// id (*msg) picks: the update id at 0x6F8880 runs the level +0x4C (func_107B68 (0x107B68) reads it; while it is not
// held
// (+0xE4) and has reached +0xDC with +0xE0 clear, it is wound back by +0xDC - +0xD8 but not past +0xD8
// (SetLevel_107B70
// (0x107B70)), +0x80 = 0, and when the range is under 0.001 +0xE0 = 1 and func_1074A0 (0x1074A0) runs), then
// func_107F58
// (0x107F58)(+0xE8) while +0xE0 is clear. +0xEC resets the level (Reset_107C40 (0x107C40)) and clears +0xE0 / +0xE4;
// +0xF4
// holds it, +0xFC holds it at +0xDC (both reset first when +0xE0 was set); both and +0xEC set +0x80. +0x104 copies
// the
// message's matrix (msg + 4) into the frame +0x40 (func_2264B8 (0x2264B8)); +0x10C / +0x114 call ForEachChild_13BBC0
// (0x13BBC0)(obj, +0xC4, 0 / 1).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0013dc90 {
PS2X_DECOMP(0x13DC90, OnMessage_13DC90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x13BA18u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    const uint32_t level = obj + 0x4C;
    uint32_t v0 = 0;
    if (id == g.ld32(0x6F8880u))
    {
        call(rdram, ctx, runtime, 0x107B68u, {level});
        ctx->f[12] = ctx->f[0];
        float at = ctx->f[12];
        v0 = g.ld32(obj + 0xE4);
        if (v0 == 0)
        {
            ctx->f[0] = g.ldf(obj + 0xDC);
            if (setCC(ctx, FPU_C_OLE_S(ctx->f[0], at)) && (v0 = g.ld32(obj + 0xE0)) == 0)
            {
                g.st32(level + 0x34, 0);
                const float top = g.ldf(obj + 0xDC), bottom = g.ldf(obj + 0xD8);
                ctx->f[0] = FPU_SUB_S(top, bottom);
                at = FPU_SUB_S(at, ctx->f[0]);
                if (setCC(ctx, FPU_C_OLT_S(top, at)))
                    at = bottom;
                ctx->f[12] = at;
                call(rdram, ctx, runtime, 0x107B70u, {level});
                ctx->f[12] = g.ldf(obj + 0xD8);
                ctx->f[0] = FPU_SUB_S(g.ldf(obj + 0xDC), ctx->f[12]);
                ctx->f[1] = asFloat(0x3A83126Fu); // 0.001
                v0 = 1;
                if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1])))
                {
                    g.st32(obj + 0xE0, 1);
                    v0 = call(rdram, ctx, runtime, 0x1074A0u, {level});
                }
            }
        }
        const uint32_t next = g.ld32(obj + 0xE8);
        setReg(ctx, 4, next);
        if (next != 0)
        {
            v0 = g.ld32(obj + 0xE0);
            if (v0 == 0)
                v0 = call(rdram, ctx, runtime, 0x107F58u, {next});
        }
        ret(ctx, v0);
        return;
    }
    if (id == g.ld32(obj + 0xEC))
    {
        call(rdram, ctx, runtime, 0x107C40u, {level});
        g.st32(obj + 0xE0, 0);
        g.st32(obj + 0xE4, 0);
        g.st32(level + 0x34, 1);
        ret(ctx, 1);
        return;
    }
    if (id == g.ld32(obj + 0xF4))
    {
        if (g.ld32(obj + 0xE0) != 0)
        {
            g.st32(obj + 0xE0, 0);
            call(rdram, ctx, runtime, 0x107C40u, {level});
        }
        g.st32(obj + 0xE4, 1);
        g.st32(level + 0x34, 1);
        ret(ctx, 1);
        return;
    }
    if (id == g.ld32(obj + 0xFC))
    {
        if (g.ld32(obj + 0xE0) != 0)
        {
            g.st32(obj + 0xE0, 0);
            call(rdram, ctx, runtime, 0x107C40u, {level});
        }
        ctx->f[12] = g.ldf(obj + 0xDC);
        call(rdram, ctx, runtime, 0x107B70u, {level});
        g.st32(obj + 0xE4, 1);
        g.st32(level + 0x34, 1);
        ret(ctx, 1);
        return;
    }
    if (id == g.ld32(obj + 0x104))
    {
        const uint32_t from = g.ld32(msg + 4), to = g.ld32(obj + 0x40) + 0x10;
        for (uint32_t i = 0; i < 0x40; i += 4)
            g.st32(to + i, g.ld32(from + i));
        // a1 .. a3: left by the 64-bit copy
        setReg64(ctx, 5, static_cast<uint64_t>(g.ld32(from + 0x28 + 4)) << 32 | g.ld32(from + 0x28));
        setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(from + 0x30 + 4)) << 32 | g.ld32(from + 0x30));
        setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(from + 0x38 + 4)) << 32 | g.ld32(from + 0x38));
        (static_cast<void>(call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)})), retVoid(ctx));
        return;
    }
    if (id == g.ld32(obj + 0x10C))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x13BBC0u, {obj, g.ld32(obj + 0xC4), 0})), retVoid(ctx));
        return;
    }
    v0 = g.ld32(obj + 0x114);
    if (id == v0)
        v0 = call(rdram, ctx, runtime, 0x13BBC0u, {obj, g.ld32(obj + 0xC4), 1});
    ret(ctx, v0);
}
} // namespace fn_0013dc90

// ===== 0x13DEF8 FileStatics_13DEF8 (was 0013def8_FileStatics_13DEF8.cpp) =====
// 0x13DEF8 FileStatics_13DEF8(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B47E0 = func_1FC9A8 (0x1FC9A8)(0x68FE78) and the
// pool
// at 0x6B47E8 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x68FE78, New13DFC0_13DF78 (0x13DF78), 0x11C));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0013def8 {
PS2X_DECOMP(0x13DEF8, FileStatics_13DEF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B47E0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68FE78u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B47E8u, 0x68FE78u, 0x13DF78u, 0x11C});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B47E8u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0013def8

// ===== 0x13DF78 New13DFC0_13DF78 (was 0013df78_New13DFC0_13DF78.cpp) =====
// 0x13DF78 New13DFC0_13DF78(owner): allocates 0x11C bytes (func_2023C0 (0x2023C0)(0x11C, 2)),
// constructs it with func_13DFC0 (0x13DFC0)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0013df78 {
PS2X_DECOMP(0x13DF78, New13DFC0_13DF78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x11C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x13DFC0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0013df78

// ===== 0x13DFC0 Construct_13DFC0 (was 0013dfc0_Construct_13DFC0.cpp) =====
// 0x13DFC0 Construct_13DFC0(obj): a constructor: the base constructor func_13B6A8 (0x13B6A8)(obj), +0xE4 = 0,
// vtables +0x3C = 0x68FDD0, +0x34 = 0x68FDF0, +0x84 = 0x68FC70, +0x48 = 0x68FCB0, the members at +0xEC, +0xF4, +0xFC,
// +0x104, +0x10C, +0x114 set up (func_1FEF98 (0x1FEF98)), func_107C30 (0x107C30)(obj + 0x4C, 2), +0xE8 =
// func_108298 (0x108298)(func_107B60 (0x107B60)(obj + 0x4C)), +0xE0 = 0; returns obj
#include "ps2x_decomp.h"
namespace fn_0013dfc0 {
PS2X_DECOMP(0x13DFC0, Construct_13DFC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13B6A8u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0xE4, 0);
    g.st32(o + 0x3C, 0x68FDD0u);
    g.st32(o + 0x34, 0x68FDF0u);
    g.st32(o + 0x84, 0x68FC70u);
    g.st32(o + 0x48, 0x68FCB0u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xEC, 0x68FC70u, 0x68FDF0u});
    for (uint32_t at = 0xF4; at <= 0x114; at += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    call(rdram, ctx, runtime, 0x107C30u, {o + 0x4C, 2});
    const uint32_t r = call(rdram, ctx, runtime, 0x107B60u, {o + 0x4C});
    g.st32(o + 0xE8, call(rdram, ctx, runtime, 0x108298u, {r}));
    g.st32(o + 0xE0, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0013dfc0

// ===== 0x13E080 StaticConstructors_13E080 (was 0013e080_StaticConstructors_13E080.cpp) =====
// 0x13E080 StaticConstructors_13E080(): runs the static constructors of one source file: func_13DEF8 (0x13DEF8)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013e080 {
PS2X_DECOMP(0x13E080, StaticConstructors_13E080, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13DEF8u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0013e080

// ===== 0x13E0A0 StaticDestructors_13E0A0 (was 0013e0a0_StaticDestructors_13E0A0.cpp) =====
// 0x13E0A0 StaticDestructors_13E0A0(): runs the static destructors of one source file: func_13DEF8 (0x13DEF8)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013e0a0 {
PS2X_DECOMP(0x13E0A0, StaticDestructors_13E0A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13DEF8u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0013e0a0

// ===== 0x13E0C0 ReadRecords_13E0C0 (was 0013e0c0_ReadRecords_13E0C0.cpp) =====
// 0x13E0C0 ReadRecords_13E0C0(obj, x): the base reader func_13B438 (0x13B438)(obj, x); for the records of
// func_1FC700 (0x1FC700)(&c, x, *0x6B47F0): kind 0 copies r->+8 to +0xD8, kind 1 gives func_1FF380 (0x1FF380)(obj +
// 0xCC + 0x100, r + 8, 0); then each record of kind 1 that func_1FC700(&cursor, x, *0x701A68) finds is a 64-byte
// matrix
// handed (as a copy on the stack) to the virtual call +0x34 slot 0x38
#include "ps2x_decomp.h"
namespace fn_0013e0c0 {
PS2X_DECOMP(0x13E0C0, ReadRecords_13E0C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t first = frame.at(0), cursor = frame.at(0x10), matrix = frame.at(0x20);
    call(rdram, ctx, runtime, 0x13B438u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {first, x, g.ld32(0x6B47F0u)});
    while (g.ld32(g.ld32(first)) != 0)
    {
        const uint32_t r = g.ld32(first);
        if (g.ld32(r + 4) == 0)
            g.st32(obj + 0xD8, g.ld32(r + 8));
        else if (g.ld32(r + 4) == 1)
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x1CC, r + 8, 0});
        const uint32_t cur = g.ld32(first);
        g.st32(first, cur + g.ld32(cur));
        call(rdram, ctx, runtime, 0x1FC320u, {first, 1});
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x701A68u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 1)
            {
                for (uint32_t i = 0; i < 0x40; i += 8)
                    g.stu64(matrix + i, g.ldu64(r + 8 + i));
                for (int k = 0; k < 3; ++k) // a2, a3, t0 still hold the last words copied
                    setReg64(ctx, 6 + k, g.ldu64(r + 0x30 + 8 * k));
                const uint32_t vtable = g.ld32(obj + 0x34);
                const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
                const uint32_t method = g.ld32(vtable + 0x3C);
                setReg(ctx, 2, vtable);
                setReg(ctx, 3, method);
                call(rdram, ctx, runtime, method, {obj + delta, matrix});
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_0013e0c0

// ===== 0x13E288 BuildCollision_13E288 (was 0013e288_BuildCollision_13E288.cpp) =====
// 0x13E288 BuildCollision_13E288(obj): makes obj's two collision volumes once (+0x1C4). With the frame at identity
// (the vtable +0x34 slot 0x38 method, GetPart40Matrix10_13C3F8 (0x13C3F8) keeps the matrix) it measures the model's
// box (+0xC4, Call255168With1DE4D8_1DE530 (0x1DE530)): +0x1A0 = its centre, +0x1AC a point above it (y = 2 * centre y
// *
// 0.2) and +0x1B8 the unit direction to it (Vec3Normalize_24EA20 (0x24EA20)); +0xE0 = the half size and +0x140 the
// same
// 4 times as tall. With the matrix back it builds two matrices from the frame (OrthonormalizeMatrixCall_24B6F0
// (0x24B6F0)): +0x100 at the centre and +0x160 raised by the extra height (ClearFlags20003_24B650 (0x24B650)), then
// for
// each a collision shape (CreateObject54_2D6FB0 (0x2D6FB0), ConstructWithVtable6AE300_2A81F8 (0x2A81F8) with the
// size,
// CreateObject34_2D6DC0 (0x2D6DC0), DestroyUnlessField50_2D7000 (0x2D7000); owner obj + 0x44, matrix,
// CallEntryIfBitSet_2ABC18 (0x2ABC18)) joined to the collision world at 0x338BC4 (Add_1995E8 (0x1995E8) with the
// owner's ids, TakeFreeNode_198C60 (0x198C60), SetItemFlag2ACEE0_2ACEE0 (0x2ACEE0) 1 / 4, Register2AD1F8_2D6C00
// (0x2D6C00) when it has +0x24). Returns 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0013e288 {
PS2X_DECOMP(0x13E288, BuildCollision_13E288, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x1C4) != 0)
    {
        ret(ctx, g.ld32(obj + 0x1C4));
        return;
    }
    const Frame frame(ctx, 0x140);
    const uint32_t lo = frame.at(0), hi = frame.at(0x10), kept = frame.at(0x20), identity = frame.at(0x60);
    call(rdram, ctx, runtime, 0x13C3F8u, {obj, kept});
    // an identity matrix at the kept position
    g.st32(identity + 0xC, g.ld32(identity + 0xC) | 0x20003u);
    for (uint32_t o : {0x30u, 0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
        g.stf(identity + o, 0.0f);
    for (uint32_t o : {0x0u, 0x28u, 0x14u})
        g.stf(identity + o, 1.0f);
    auto copy3 = [&](uint32_t to, uint32_t from) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    copy3(identity + 0x30, kept + 0x30);
    const uint32_t vtablePlace = g.ld32(obj + 0x34);
    const int32_t deltaPlace = static_cast<int16_t>(g.ld16(vtablePlace + 0x38));
    const uint32_t methodPlace = g.ld32(vtablePlace + 0x3C);
    setReg(ctx, 2, vtablePlace);
    setReg(ctx, 3, methodPlace);
    call(rdram, ctx, runtime, methodPlace, {obj + deltaPlace, identity});
    call(rdram, ctx, runtime, 0x1DE530u, {g.ld32(obj + 0xC4), lo, hi});
    const float kHalf = 0.5f;
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(obj + 0x1A0 + o, FPU_MUL_S(FPU_ADD_S(g.ldf(lo + o), g.ldf(hi + o)), kHalf));
    copy3(obj + 0x1AC, obj + 0x1A0);
    setReg64(ctx, 6, g.ld64(obj + 0x1A0)); // a2: left by the copy
    const float cy = g.ldf(obj + 0x1A4);
    const float aboveY = FPU_MUL_S(FPU_ADD_S(g.ldf(obj + 0x1B0), cy), asFloat(0x3E4CCCCDu)); // 0.2
    g.stf(obj + 0x1B0, aboveY);
    g.stf(obj + 0x1BC, FPU_SUB_S(aboveY, cy));
    g.stf(obj + 0x1B8, FPU_SUB_S(g.ldf(obj + 0x1AC), g.ldf(obj + 0x1A0)));
    g.stf(obj + 0x1C0, FPU_SUB_S(g.ldf(obj + 0x1B4), g.ldf(obj + 0x1A8)));
    call(rdram, ctx, runtime, 0x24EA20u, {obj + 0x1B8, obj + 0x1B8});
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(obj + 0xE0 + o, FPU_MUL_S(FPU_SUB_S(g.ldf(hi + o), g.ldf(lo + o)), kHalf));
    copy3(obj + 0x140, obj + 0xE0);
    setReg64(ctx, 6, g.ld64(obj + 0xE0)); // a2: left by the copy
    g.stf(obj + 0x144, FPU_MUL_S(g.ldf(obj + 0x144), 4.0f));
    const uint32_t vtableBack = g.ld32(obj + 0x34);
    const int32_t deltaBack = static_cast<int16_t>(g.ld16(vtableBack + 0x38));
    const uint32_t methodBack = g.ld32(vtableBack + 0x3C);
    setReg(ctx, 3, vtableBack);
    setReg(ctx, 2, methodBack);
    call(rdram, ctx, runtime, methodBack, {obj + deltaBack, kept});
    const uint32_t centre = obj + 0x100, raised = obj + 0x160;
    call(rdram, ctx, runtime, 0x24B6F0u, {centre, g.ld32(obj + 0x40) + 0x10});
    for (uint32_t o = 0; o < 0x40; o += 4)
        g.st32(raised + o, g.ld32(centre + o));
    copy3(centre + 0x30, obj + 0x1A0);
    setReg64(ctx, 5, g.ld64(obj + 0x1A0)); // a1 / a2: left by the copy
    setReg(ctx, 6, g.ld32(obj + 0x1A8));
    call(rdram, ctx, runtime, 0x24B650u, {centre});
    copy3(raised + 0x30, obj + 0x1A0);
    setReg(ctx, 5, g.ld32(obj + 0x1A8)); // a1: left by the copy
    g.stf(raised + 0x34, FPU_ADD_S(g.ldf(raised + 0x34), FPU_SUB_S(g.ldf(obj + 0x144), g.ldf(obj + 0xE4))));
    call(rdram, ctx, runtime, 0x24B650u, {raised});
    const uint32_t world = g.ld32(0x338BC4u);
    const uint32_t owner = obj + 0x44;
    // a collision shape at obj + at (shape +4: object, +8 part, +0xC entry; +0x10 the size before it)
    auto makeShape = [&](uint32_t at, uint32_t size, uint32_t matrix) {
        const uint32_t made = call(rdram, ctx, runtime, 0x2D6FB0u);
        g.st32(obj + at + 4, made);
        g.st32(obj + at, g.ld32(made));
        call(rdram, ctx, runtime, 0x2A81F8u, {g.ld32(made), size});
        const uint32_t part = call(rdram, ctx, runtime, 0x2D6DC0u, {g.ld32(obj + at + 4)});
        g.st32(obj + at + 8, part);
        call(rdram, ctx, runtime, 0x2D7000u, {g.ld32(obj + at + 4)});
        g.st32(obj + at + 0xC, g.ld32(obj + at + 8));
        g.st32(g.ld32(obj + at + 8) + 0x28, owner);
        g.st32(g.ld32(g.ld32(obj + at + 8) + 0x10) + 8, matrix);
        call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(obj + at + 8), 0});
    };
    makeShape(0xEC, obj + 0xE0, centre);
    makeShape(0x14C, obj + 0x140, raised);
    // joins shape (its entry at +0xC) to the world
    auto join = [&](uint32_t at, uint32_t id, uint32_t flag) {
        const uint32_t entry = g.ld32(obj + at + 0xC);
        call(rdram, ctx, runtime, 0x1995E8u, {world, id, entry, 0xFFFFFFFFu, 1});
        call(rdram, ctx, runtime, 0x198C60u, {world, g.ld32(obj + at + 0xC), owner});
        const uint32_t again = g.ld32(obj + at + 0xC);
        call(rdram, ctx, runtime, 0x2ACEE0u, {g.ld32(again + 0x24), again, flag});
        if (g.ld32(g.ld32(obj + at + 8) + 0x24) != 0)
            call(rdram, ctx, runtime, 0x2D6C00u, {g.ld32(obj + at + 8)});
    };
    const uint32_t infoA = g.ld32(g.ld32(obj + 0xC) + 0x7C);
    join(0xEC, infoA != 0 ? g.ld32(infoA + 4) : 0u, 1);
    const uint32_t infoB = g.ld32(g.ld32(obj + 0xC) + 0x7C);
    join(0x14C, infoB != 0 ? g.ld32(infoB + 0) : 0u, 4);
    g.st32(obj + 0x1C4, 1);
    ret(ctx, 1);
}
} // namespace fn_0013e288

// ===== 0x13E750 FileStatics_13E750 (was 0013e750_FileStatics_13E750.cpp) =====
// 0x13E750 FileStatics_13E750(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B47F0 = func_1FC9A8 (0x1FC9A8)(0x6900B8) and the
// pool
// at 0x6B47F8 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x6900B8, New13E850_13E7D0 (0x13E7D0), 0x1E0));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0013e750 {
PS2X_DECOMP(0x13E750, FileStatics_13E750, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B47F0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6900B8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B47F8u, 0x6900B8u, 0x13E7D0u, 0x1E0});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B47F8u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0013e750

// ===== 0x13E7D0 New13E850_13E7D0 (was 0013e7d0_New13E850_13E7D0.cpp) =====
// 0x13E7D0 New13E850_13E7D0(owner): allocates 0x1E0 bytes (func_2023C0 (0x2023C0)(0x1E0, 2)),
// constructs it with func_13E850 (0x13E850)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0013e7d0 {
PS2X_DECOMP(0x13E7D0, New13E850_13E7D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x1E0, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x13E850u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0013e7d0

// ===== 0x13E818 GetPos1A0AndAvgE0E8 (was 0013e818_GetPos1A0AndAvgE0E8.cpp) =====
// 0x13E818 GetPos1A0AndAvgE0E8(obj, p): copies the 12 bytes at obj+0x1A0 to p (any alignment) and p+0xC = (obj+0xE8 +
// obj+0xE0) * 0.5 (f0).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0013e818 {
PS2X_DECOMP(0x13E818, GetPos1A0AndAvgE0E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t t1 = g.ldu64(obj + 0x1A0);
    const uint32_t t2 = g.ld32(obj + 0x1A8);
    g.stu64(p, t1);
    g.st32(p + 8, t2);
    const float t3 = g.ldf(obj + 0xE0);
    const float t4 = g.ldf(obj + 0xE8);
    const float t5 = FPU_ADD_S(t4, t3);
    const float t6 = FPU_MUL_S(t5, 0.5f);
    g.stf(p + 0xC, t6);
    ctx->f[0] = t6;
    setReg64(ctx, 2, t1);
    retVoid(ctx);
}
} // namespace fn_0013e818

// ===== 0x13E850 Construct_13E850 (was 0013e850_Construct_13E850.cpp) =====
// 0x13E850 Construct_13E850(obj): a constructor: the base constructor func_13B6A8 (0x13B6A8)(obj), +0xDC,
// +0xEC .. +0xF8, +0x14C .. +0x158, +0x1C4, +0x1C8 = 0, vtables +0x3C = 0x690000, +0x84 = 0x68FEA0, +0x34 =
// 0x690020, +0x48 = 0x68FEE0, the member at +0x1CC set up (func_1FEF98 (0x1FEF98)), +0x44 = 4, the messages 0x6BF880
// and 0x6BF888 registered on obj + 0x38 (func_1FF260 (0x1FF260)(.., 0, 0x8000)), then func_151360 (0x151360)
// (*0x3384FC, obj + 0x44); returns obj
#include "ps2x_decomp.h"
namespace fn_0013e850 {
PS2X_DECOMP(0x13E850, Construct_13E850, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13B6A8u);
    const uint32_t o = static_cast<uint32_t>(obj);
    for (const uint32_t at : {0xDCu, 0xECu, 0xF0u, 0xF4u, 0xF8u, 0x14Cu, 0x150u, 0x154u, 0x158u, 0x1C4u, 0x1C8u})
        g.st32(o + at, 0);
    g.st32(o + 0x3C, 0x690000u);
    g.st32(o + 0x84, 0x68FEA0u);
    g.st32(o + 0x34, 0x690020u);
    g.st32(o + 0x48, 0x68FEE0u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x1CC, 0x68FEA0u, 0x690020u});
    g.st32(o + 0x44, 4);
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6BF880u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6BF888u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x151360u, {g.ld32(0x3384FCu), o + 0x44});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0013e850

// ===== 0x13E930 Destroy_13E930 (was 0013e930_Destroy_13E930.cpp) =====
// 0x13E930 Destroy_13E930(obj, flags): a destructor: vtables +0x3C = 0x690000, +0x48 = 0x68FEE0, +0x84 =
// 0x68FEA0, +0x34 = 0x690020; func_1513F8 (0x1513F8)(*0x3384FC, obj + 0x44), func_13EBE0 (0x13EBE0)(obj) when +0x1C4
// is set, the messages 0x6BF880 and 0x6BF888 unregistered from obj + 0x38 (func_1FEC30 (0x1FEC30)), func_1FEB08
// (0x1FEB08) and the member destructor func_1FEFB0 (0x1FEFB0)(.., 2) on +0x1CC, then the base destructor func_13B858
// (0x13B858)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0013e930 {
PS2X_DECOMP(0x13E930, Destroy_13E930, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x690000u);
    g.st32(obj + 0x48, 0x68FEE0u);
    g.st32(obj + 0x84, 0x68FEA0u);
    g.st32(obj + 0x34, 0x690020u);
    setReg(ctx, 6, 0x68FEA0u); // a2/a3 still hold vtables at the call, as in the game
    setReg(ctx, 7, 0x690020u);
    call(rdram, ctx, runtime, 0x1513F8u, {g.ld32(0x3384FCu), obj + 0x44});
    if (g.ld32(obj + 0x1C4) != 0)
        call(rdram, ctx, runtime, 0x13EBE0u, {obj});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6BF880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6BF888u});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x1CC});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x1CC, 2});
    call(rdram, ctx, runtime, 0x13B858u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_0013e930

// ===== 0x13EA08 Call13B510_13EA08 (was 0013ea08_Call13B510_13EA08.cpp) =====
// 0x13EA08 Call13B510_13EA08(a0, a1, a2, a3): func_13B510 (0x13B510) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_0013ea08 {
PS2X_DECOMP(0x13EA08, Call13B510_13EA08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13B510u);
    retVoid(ctx);
}
} // namespace fn_0013ea08

// ===== 0x13EA28 HandleMessage_13EA28 (was 0013ea28_HandleMessage_13EA28.cpp) =====
// 0x13EA28 HandleMessage_13EA28(obj, msg): func_13BA18 (0x13BA18)(obj, msg), then by the id *msg: the
// message at *0x6BF880 -> func_13E288 (0x13E288)(obj) when obj->+0x1C4 is 0; the one at *0x6BF888 ->
// func_13EBE0 (0x13EBE0)(obj) when obj->+0x1C4 is set
#include "ps2x_decomp.h"
namespace fn_0013ea28 {
PS2X_DECOMP(0x13EA28, HandleMessage_13EA28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13BA18u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(0x6BF880u))
    {
        setReg(ctx, 2, g.ld32(obj + 0x1C4));
        if (g.ld32(obj + 0x1C4) == 0)
            call(rdram, ctx, runtime, 0x13E288u, {obj});
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x6C0000u);
    if (id != g.ld32(0x6BF888u))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0x1C4));
    if (g.ld32(obj + 0x1C4) != 0)
        call(rdram, ctx, runtime, 0x13EBE0u, {obj});
    retVoid(ctx);
}
} // namespace fn_0013ea28

// ===== 0x13EAA8 StopSoundIfPlaying_13EAA8 (was 0013eaa8_StopSoundIfPlaying_13EAA8.cpp) =====
// 0x13EAA8 StopSoundIfPlaying_13EAA8(obj): sound = obj->+0x1CC; unless it is the "none" handle (the word at
// 0x701A70) or sound->+0 is 0, func_1FF460 (0x1FF460)(&{sound, obj}); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013eaa8 {
PS2X_DECOMP(0x13EAA8, StopSoundIfPlaying_13EAA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    const uint32_t none = g.ld32(0x701A70u);
    const uint32_t sound = g.ld32(obj + 0x1CC);
    setReg(ctx, 3, none);
    setReg(ctx, 5, sound);
    setReg(ctx, 2, 0x700000u);
    g.st32(frame.at(4), obj);
    g.st32(frame.at(0), sound);
    if (sound != none)
    {
        const uint32_t playing = g.ld32(sound);
        setReg(ctx, 2, playing);
        if (playing != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    }
    retVoid(ctx);
}
} // namespace fn_0013eaa8

// ===== 0x13EAE8 CallTwice_13EAE8 (was 0013eae8_CallTwice_13EAE8.cpp) =====
// 0x13EAE8 CallTwice_13EAE8(obj): func_13EBE0 (0x13EBE0)(obj), then func_107380 (0x107380)(obj + 0x4C);
// returns what the second returns
#include "ps2x_decomp.h"
namespace fn_0013eae8 {
PS2X_DECOMP(0x13EAE8, CallTwice_13EAE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x13EBE0u);
    call(rdram, ctx, runtime, 0x107380u, {obj + 0x4C});
    retVoid(ctx);
}
} // namespace fn_0013eae8

// ===== 0x13EB18 RestartIfDone_13EB18 (was 0013eb18_RestartIfDone_13EB18.cpp) =====
// 0x13EB18 RestartIfDone_13EB18(obj): when GetField18_107C38 (0x107C38)(obj + 0x4C) is 1 and obj->+0x1C4 is
// set, func_13EBE0 (0x13EBE0)(obj); returns what the last call returned (or the value that failed the test)
#include "ps2x_decomp.h"
namespace fn_0013eb18 {
PS2X_DECOMP(0x13EB18, RestartIfDone_13EB18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x107C38u, {static_cast<uint32_t>(obj) + 0x4Cu});
    setReg(ctx, 3, 1);
    if (reg64(ctx, 2) == 1)
    {
        const uint32_t on = g.ld32(static_cast<uint32_t>(obj) + 0x1C4);
        setReg(ctx, 2, on);
        if (on != 0)
        {
            setReg64(ctx, 4, obj);
            call(rdram, ctx, runtime, 0x13EBE0u);
        }
    }
    retVoid(ctx);
}
} // namespace fn_0013eb18

// ===== 0x13EB60 CountAndFinish_13EB60 (was 0013eb60_CountAndFinish_13EB60.cpp) =====
// 0x13EB60 CountAndFinish_13EB60(obj): obj->+0xDC += 1; when it reaches obj->+0xD8, obj->+0x80 = 1 and
// func_107C40 (0x107C40)(obj + 0x4C) (and returns what that returns); else returns the new count
#include "ps2x_decomp.h"
namespace fn_0013eb60 {
PS2X_DECOMP(0x13EB60, CountAndFinish_13EB60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t count = g.ld32(obj + 0xDC) + 1;
    const uint32_t total = g.ld32(obj + 0xD8);
    setReg(ctx, 3, total);
    setReg(ctx, 2, count);
    g.st32(obj + 0xDC, count);
    if (count == total)
    {
        g.st32(obj + 0x80, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x107C40u, {obj + 0x4C});
    }
    retVoid(ctx);
}
} // namespace fn_0013eb60

// ===== 0x13EB98 CountAndFinish_13EB98 (was 0013eb98_CountAndFinish_13EB98.cpp) =====
// 0x13EB98 CountAndFinish_13EB98(obj): obj->+0xDC += 1; when it reaches obj->+0xD8, obj->+0x80 = 1 and
// func_107C40 (0x107C40)(obj + 0x4C) (and returns what that returns); else returns the new count
#include "ps2x_decomp.h"
namespace fn_0013eb98 {
PS2X_DECOMP(0x13EB98, CountAndFinish_13EB98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t count = g.ld32(obj + 0xDC) + 1;
    const uint32_t total = g.ld32(obj + 0xD8);
    setReg(ctx, 3, total);
    setReg(ctx, 2, count);
    g.st32(obj + 0xDC, count);
    if (count == total)
    {
        g.st32(obj + 0x80, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x107C40u, {obj + 0x4C});
    }
    retVoid(ctx);
}
} // namespace fn_0013eb98

// ===== 0x13EBD0 DoNothing_13EBD0 (was 0013ebd0_DoNothing_13EBD0.cpp) =====
// 0x13EBD0 DoNothing_13EBD0(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0013ebd0 {
PS2X_DECOMP(0x13EBD0, DoNothing_13EBD0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0013ebd0

// ===== 0x13EBD8 DoNothing_13EBD8 (was 0013ebd8_DoNothing_13EBD8.cpp) =====
// 0x13EBD8 DoNothing_13EBD8(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0013ebd8 {
PS2X_DECOMP(0x13EBD8, DoNothing_13EBD8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0013ebd8

// ===== 0x13EBE0 Release_13EBE0 (was 0013ebe0_Release_13EBE0.cpp) =====
// 0x13EBE0 Release_13EBE0(obj): when obj->+0x1C4 is set: the items +0xF8 and +0x158 get +0x28 = 0 and,
// with the manager at *0x338BC4 set, func_199448 (0x199448)(manager, item) and func_199028 (0x199028)(manager, item);
// then func_2D6E18 (0x2D6E18) on +0xF4 and +0x154, and +0x1C4, +0xEC, +0x14C, +0xF0, +0x150, +0xF4, +0x154, +0xF8,
// +0x158 = 0
#include "ps2x_decomp.h"
namespace fn_0013ebe0 {
PS2X_DECOMP(0x13EBE0, Release_13EBE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(obj + 0x1C4) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t mgr = g.ld32(0x338BC4u);
    for (const uint32_t at : {0xF8u, 0x158u})
    {
        g.st32(g.ld32(obj + at) + 0x28, 0);
        if (mgr != 0)
        {
            call(rdram, ctx, runtime, 0x199448u, {mgr, g.ld32(obj + at)});
            call(rdram, ctx, runtime, 0x199028u, {mgr, g.ld32(obj + at)});
        }
    }
    call(rdram, ctx, runtime, 0x2D6E18u, {g.ld32(obj + 0xF4)});
    call(rdram, ctx, runtime, 0x2D6E18u, {g.ld32(obj + 0x154)});
    for (const uint32_t at : {0x1C4u, 0xECu, 0x14Cu, 0xF0u, 0x150u, 0xF4u, 0x154u, 0xF8u, 0x158u})
        g.st32(obj + at, 0);
    retVoid(ctx);
}
} // namespace fn_0013ebe0

// ===== 0x13EC98 StaticConstructors_13EC98 (was 0013ec98_StaticConstructors_13EC98.cpp) =====
// 0x13EC98 StaticConstructors_13EC98(): runs the static constructors of one source file: func_13E750 (0x13E750)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013ec98 {
PS2X_DECOMP(0x13EC98, StaticConstructors_13EC98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13E750u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0013ec98

// ===== 0x13ECB8 StaticDestructors_13ECB8 (was 0013ecb8_StaticDestructors_13ECB8.cpp) =====
// 0x13ECB8 StaticDestructors_13ECB8(): runs the static destructors of one source file: func_13E750 (0x13E750)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013ecb8 {
PS2X_DECOMP(0x13ECB8, StaticDestructors_13ECB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13E750u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0013ecb8

// ===== 0x13ECD8 InitBounds_13ECD8 (was 0013ecd8_InitBounds_13ECD8.cpp) =====
// 0x13ECD8 InitBounds_13ECD8(obj): the box func_1DE530 (0x1DE530)(+0xC4, &min, &max) gives the centre +0x384,
// copied to +0x390 with its y set to (y + y) * 0.2, the axis +0x39C =
// +0x390 - +0x384 normalised (func_24EA20 (0x24EA20)), the half size +0x314 (y * 8), +0x310 -> it, and the identity
// matrix at +0x340 (+0x330 -> it, flags +0xC |= 0x20003) placed at the centre (func_24B650 (0x24B650)); +0x44 = 4.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0013ecd8 {
PS2X_DECOMP(0x13ECD8, InitBounds_13ECD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t lo = frame.at(0), hi = frame.at(0x10);
    const float half = 0.5f;
    call(rdram, ctx, runtime, 0x1DE530u, {g.ld32(obj + 0xC4), lo, hi});
    ctx->f[3] = FPU_ADD_S(g.ldf(lo + 0), g.ldf(hi + 0));
    ctx->f[2] = FPU_ADD_S(g.ldf(lo + 4), g.ldf(hi + 4));
    ctx->f[1] = FPU_ADD_S(g.ldf(lo + 8), g.ldf(hi + 8));
    ctx->f[3] = FPU_MUL_S(ctx->f[3], half);
    ctx->f[2] = FPU_MUL_S(ctx->f[2], half);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], half);
    g.stf(obj + 0x384, ctx->f[3]);
    g.stf(obj + 0x388, ctx->f[2]);
    g.stf(obj + 0x38C, ctx->f[1]);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0x390 + i, g.ld32(obj + 0x384 + i));
    ctx->f[0] = asFloat(0x3E4CCCCDu); // 0.2
    ctx->f[3] = g.ldf(obj + 0x388);
    ctx->f[1] = FPU_ADD_S(g.ldf(obj + 0x394), ctx->f[3]);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[0]);
    g.stf(obj + 0x394, ctx->f[1]);
    ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[3]);
    ctx->f[2] = FPU_SUB_S(g.ldf(obj + 0x390), g.ldf(obj + 0x384));
    g.stf(obj + 0x3A0, ctx->f[1]);
    ctx->f[3] = g.ldf(obj + 0x38C);
    ctx->f[0] = FPU_SUB_S(g.ldf(obj + 0x398), ctx->f[3]);
    g.stf(obj + 0x39C, ctx->f[2]);
    g.stf(obj + 0x3A4, ctx->f[0]);
    call(rdram, ctx, runtime, 0x24EA20u, {obj + 0x39C, obj + 0x39C});
    ctx->f[1] = FPU_SUB_S(g.ldf(hi + 4), g.ldf(lo + 4));
    ctx->f[2] = FPU_SUB_S(g.ldf(hi + 0), g.ldf(lo + 0));
    ctx->f[1] = FPU_MUL_S(ctx->f[1], half);
    ctx->f[3] = 8.0f;
    ctx->f[0] = FPU_SUB_S(g.ldf(hi + 8), g.ldf(lo + 8));
    g.st32(obj + 0x310, obj + 0x314);
    ctx->f[2] = FPU_MUL_S(ctx->f[2], half);
    g.st32(obj + 0x330, obj + 0x340);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[3]);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], half);
    g.stf(obj + 0x314, ctx->f[2]);
    g.stf(obj + 0x318, ctx->f[1]);
    g.stf(obj + 0x31C, ctx->f[0]);
    ctx->f[1] = 1.0f;
    ctx->f[0] = 0.0f;
    g.stf(obj + 0x340 + 0x14, ctx->f[1]);
    g.stf(obj + 0x340 + 0x28, ctx->f[1]);
    g.stf(obj + 0x340, ctx->f[1]);
    for (const uint32_t at : {0x4u, 0x10u, 0x8u, 0x18u, 0x24u, 0x20u, 0x30u, 0x38u, 0x34u})
        g.stf(g.ld32(obj + 0x330) + at, ctx->f[0]);
    const uint32_t m = g.ld32(obj + 0x330);
    g.st32(m + 0xC, g.ld32(m + 0xC) | 0x20003u);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(m + 0x30 + i, g.ld32(obj + 0x384 + i));
    // a2: left by the 64-bit copy
    setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(obj + 0x384 + 4)) << 32 | g.ld32(obj + 0x384));
    call(rdram, ctx, runtime, 0x24B650u, {g.ld32(obj + 0x330)});
    setReg(ctx, 3, 4);
    g.st32(obj + 0x44, 4);
    retVoid(ctx);
}
} // namespace fn_0013ecd8

// ===== 0x13EEA8 Start_13EEA8 (was 0013eea8_Start_13EEA8.cpp) =====
// 0x13EEA8 Start_13EEA8(obj): unless +0x380 is set: +0x324 = func_2D6FB0 (0x2D6FB0)(obj), +0x320 = its +0,
// func_2A81F8 (0x2A81F8)(+0x320, obj->+0x310), +0x328 = +0x32C = func_2D6DC0 (0x2D6DC0)(+0x324) (func_2D7000
// (0x2D7000)(+0x324) also called), the item's +0x28 = obj + 0x44 and its model's +8 = obj->+0x330,
// func_2ABC18 (0x2ABC18)(item, 0), func_1995E8 (0x1995E8)(*0x338BC4, obj->+0xC->+0x7C->+0 or 0, item, -1, 1),
// func_198C60 (0x198C60)(*0x338BC4, item, obj + 0x44), func_2D6C00 (0x2D6C00)(item) when item->+0x24 is set,
// func_13F230 (0x13F230)(obj, obj->+0x40 + 0x10), and +0x380 = 1
#include "ps2x_decomp.h"
namespace fn_0013eea8 {
PS2X_DECOMP(0x13EEA8, Start_13EEA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0x380));
    if (g.ld32(obj + 0x380) != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t mgr = g.ld32(0x338BC4u);
    const uint32_t r = call(rdram, ctx, runtime, 0x2D6FB0u, {obj});
    g.st32(obj + 0x324, r);
    g.st32(obj + 0x320, g.ld32(r));
    call(rdram, ctx, runtime, 0x2A81F8u, {g.ld32(r), g.ld32(obj + 0x310)});
    const uint32_t item = call(rdram, ctx, runtime, 0x2D6DC0u, {g.ld32(obj + 0x324)});
    g.st32(obj + 0x328, item);
    call(rdram, ctx, runtime, 0x2D7000u, {g.ld32(obj + 0x324)});
    g.st32(obj + 0x32C, g.ld32(obj + 0x328));
    g.st32(g.ld32(obj + 0x328) + 0x28, obj + 0x44);
    g.st32(g.ld32(g.ld32(obj + 0x328) + 0x10) + 8, g.ld32(obj + 0x330));
    call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(obj + 0x328), 0});
    const uint32_t list = g.ld32(g.ld32(obj + 0xC) + 0x7C);
    call(rdram, ctx, runtime, 0x1995E8u, {mgr, list != 0 ? g.ld32(list) : 0u, g.ld32(obj + 0x32C), 0xFFFFFFFFu, 1});
    call(rdram, ctx, runtime, 0x198C60u, {mgr, g.ld32(obj + 0x32C), obj + 0x44});
    if (g.ld32(g.ld32(obj + 0x328) + 0x24) != 0)
        call(rdram, ctx, runtime, 0x2D6C00u, {g.ld32(obj + 0x328)});
    call(rdram, ctx, runtime, 0x13F230u, {obj, g.ld32(obj + 0x40) + 0x10});
    g.st32(obj + 0x380, 1);
    ret(ctx, 1);
}
} // namespace fn_0013eea8

// ===== 0x13EFC0 OnMessage_13EFC0 (was 0013efc0_OnMessage_13EFC0.cpp) =====
// 0x13EFC0 OnMessage_13EFC0(obj, msg): func_1019C0 (0x1019C0)(obj, msg); then over the records of msg
// (func_1FC700 (0x1FC700) with *0x701A68, stepped with func_1FC320 (0x1FC320)), each record of kind 1 refits the
// bounds
// when +0x380 is set: the centre of the box func_1DE530 (0x1DE530)(+0xC4) goes to +0x384, +0x390 (y = the bottom) and
// (+0x330)->+0x30, and with a world *0x338BC4 and a shape +0x32C->+0x24 the collision is rebuilt as in
// FitBounds_13F230. Returns the last record cursor (0 with none).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0013efc0 {
PS2X_DECOMP(0x13EFC0, OnMessage_13EFC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t cursor = frame.at(0), lo = frame.at(0x10), hi = frame.at(0x20);
    const float half = 0.5f;
    call(rdram, ctx, runtime, 0x1019C0u, {obj, msg});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, msg, g.ld32(0x701A68u)});
    if (g.ld32(g.ld32(cursor)) == 0)
    {
        ret(ctx, 0);
        return;
    }
    do
    {
        const uint32_t r = g.ld32(cursor);
        if (g.ld32(r + 4) == 1 && g.ld32(obj + 0x380) != 0)
        {
            const uint32_t world = g.ld32(0x338BC4u);
            call(rdram, ctx, runtime, 0x1DE530u, {g.ld32(obj + 0xC4), lo, hi});
            ctx->f[4] = g.ldf(lo + 4);
            ctx->f[2] = FPU_ADD_S(g.ldf(lo + 0), g.ldf(hi + 0));
            ctx->f[1] = FPU_ADD_S(ctx->f[4], g.ldf(hi + 4));
            ctx->f[0] = FPU_ADD_S(g.ldf(lo + 8), g.ldf(hi + 8));
            ctx->f[3] = g.ldf(hi + 8);
            ctx->f[2] = FPU_MUL_S(ctx->f[2], half);
            ctx->f[1] = FPU_MUL_S(ctx->f[1], half);
            g.stf(obj + 0x384, ctx->f[2]);
            ctx->f[0] = FPU_MUL_S(ctx->f[0], half);
            g.stf(obj + 0x388, ctx->f[1]);
            g.stf(obj + 0x38C, ctx->f[0]);
            for (uint32_t i = 0; i < 0xC; i += 4)
                g.st32(obj + 0x390 + i, g.ld32(obj + 0x384 + i));
            const uint32_t node = g.ld32(obj + 0x330);
            g.stf(obj + 0x394, ctx->f[4]);
            g.st32(obj + 0x39C, 0);
            g.st32(obj + 0x3A0, 0);
            g.st32(obj + 0x3A4, 0);
            for (uint32_t i = 0; i < 0xC; i += 4)
                g.st32(node + 0x30 + i, g.ld32(obj + 0x384 + i));
            const uint32_t shape = g.ld32(g.ld32(obj + 0x32C) + 0x24);
            if (world != 0 && shape != 0)
            {
                call(rdram, ctx, runtime, 0x199448u, {world, g.ld32(obj + 0x32C)});
                call(rdram, ctx, runtime, 0x199028u, {world, g.ld32(obj + 0x32C)});
                call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(obj + 0x328), 0});
                call(rdram, ctx, runtime, 0x1995B0u, {world, shape, g.ld32(obj + 0x32C), 0xFFFFFFFFu, 1});
                call(rdram, ctx, runtime, 0x198C60u, {world, g.ld32(obj + 0x32C), obj + 0x44});
            }
        }
        const uint32_t at = g.ld32(cursor);
        g.st32(cursor, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        setReg(ctx, 4, 1); // a0: set in the loop branch's delay slot
    } while (g.ld32(g.ld32(cursor)) != 0);
    ret(ctx, g.ld32(cursor));
}
} // namespace fn_0013efc0

// ===== 0x13F168 FileStatics_13F168 (was 0013f168_FileStatics_13F168.cpp) =====
// 0x13F168 FileStatics_13F168(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B4800 = func_1FC9A8 (0x1FC9A8)(0x690328) and the
// pool
// at 0x6B4808 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x690328, New13F368_13F1E8 (0x13F1E8), 0x3B0));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0013f168 {
PS2X_DECOMP(0x13F168, FileStatics_13F168, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B4800u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x690328u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4808u, 0x690328u, 0x13F1E8u, 0x3B0});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4808u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0013f168

// ===== 0x13F1E8 New13F368_13F1E8 (was 0013f1e8_New13F368_13F1E8.cpp) =====
// 0x13F1E8 New13F368_13F1E8(owner): allocates 0x3B0 bytes (func_2023C0 (0x2023C0)(0x3B0, 2)),
// constructs it with func_13F368 (0x13F368)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0013f1e8 {
PS2X_DECOMP(0x13F1E8, New13F368_13F1E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x3B0, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x13F368u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0013f1e8

// ===== 0x13F230 FitBounds_13F230 (was 0013f230_FitBounds_13F230.cpp) =====
// 0x13F230 FitBounds_13F230(obj): the box func_1DE530 (0x1DE530)(+0xC4, &min, &max) gives the centre +0x384..+0x38C
// (half the sum), copied to +0x390 with y = the bottom (+0x394 = min y), +0x39C..+0x3A4 = 0, and to (+0x330)->+0x30;
// with a
// world *0x338BC4 and a shape +0x32C->+0x24 the collision is rebuilt: func_199448 (0x199448), func_199028 (0x199028),
// func_2ABC18 (0x2ABC18)(+0x328, 0), func_1995B0 (0x1995B0)(world, shape, +0x32C, -1, 1) and func_198C60
// (0x198C60)(world,
// +0x32C, obj + 0x44). Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0013f230 {
PS2X_DECOMP(0x13F230, FitBounds_13F230, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t lo = frame.at(0), hi = frame.at(0x10);
    const uint32_t world = g.ld32(0x338BC4u);
    call(rdram, ctx, runtime, 0x1DE530u, {g.ld32(obj + 0xC4), lo, hi});
    ctx->f[4] = g.ldf(lo);
    ctx->f[0] = g.ldf(hi);
    ctx->f[5] = g.ldf(lo + 4);
    ctx->f[3] = g.ldf(hi + 4);
    ctx->f[4] = FPU_ADD_S(ctx->f[4], ctx->f[0]);
    ctx->f[1] = g.ldf(lo + 8);
    ctx->f[2] = g.ldf(hi + 8);
    ctx->f[3] = FPU_ADD_S(ctx->f[5], ctx->f[3]);
    ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[2]);
    ctx->f[0] = 0.5f;
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[0]);
    ctx->f[4] = FPU_MUL_S(ctx->f[4], ctx->f[0]);
    ctx->f[3] = FPU_MUL_S(ctx->f[3], ctx->f[0]);
    g.stf(obj + 0x38C, ctx->f[1]);
    g.stf(obj + 0x384, ctx->f[4]);
    g.stf(obj + 0x388, ctx->f[3]);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0x390 + i, g.ld32(obj + 0x384 + i));
    const uint32_t node = g.ld32(obj + 0x330);
    g.stf(obj + 0x394, ctx->f[5]);
    g.st32(obj + 0x39C, 0);
    g.st32(obj + 0x3A0, 0);
    g.st32(obj + 0x3A4, 0);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(node + 0x30 + i, g.ld32(obj + 0x384 + i));
    // a2: left by the 64-bit copy
    setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(obj + 0x384 + 4)) << 32 | g.ld32(obj + 0x384));
    const uint32_t shape = g.ld32(g.ld32(obj + 0x32C) + 0x24);
    if (world == 0 || shape == 0)
    {
        ret(ctx, node);
        return;
    }
    call(rdram, ctx, runtime, 0x199448u, {world, g.ld32(obj + 0x32C)});
    call(rdram, ctx, runtime, 0x199028u, {world, g.ld32(obj + 0x32C)});
    call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(obj + 0x328), 0});
    call(rdram, ctx, runtime, 0x1995B0u, {world, shape, g.ld32(obj + 0x32C), 0xFFFFFFFFu, 1});
    (static_cast<void>(call(rdram, ctx, runtime, 0x198C60u, {world, g.ld32(obj + 0x32C), obj + 0x44})), retVoid(ctx));
}
} // namespace fn_0013f230

// ===== 0x13F368 Construct_13F368 (was 0013f368_Construct_13F368.cpp) =====
// 0x13F368 Construct_13F368(obj): a constructor: the base constructor func_100000 (0x100000)(obj), +0x310,
// +0x320, +0x324, +0x328, +0x32C, +0x380 = 0, vtables +0x3C = 0x690248, +0x48 = 0x690128, +0x84 = 0x6900E8, +0x34 =
// 0x690268, func_13ECD8 (0x13ECD8)(obj), then the messages *0x6BF880 and *0x6BF888 registered on obj + 0x38
// (func_1FF260 (0x1FF260)(obj + 0x38, message, 0, 0x8000)); returns obj
#include "ps2x_decomp.h"
namespace fn_0013f368 {
PS2X_DECOMP(0x13F368, Construct_13F368, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x100000u);
    const uint32_t o = static_cast<uint32_t>(obj);
    for (const uint32_t at : {0x310u, 0x320u, 0x324u, 0x328u, 0x32Cu, 0x380u})
        g.st32(o + at, 0);
    g.st32(o + 0x3C, 0x690248u);
    g.st32(o + 0x48, 0x690128u);
    g.st32(o + 0x84, 0x6900E8u);
    g.st32(o + 0x34, 0x690268u);
    call(rdram, ctx, runtime, 0x13ECD8u, {o, 0x6900E8u, 0x690268u});
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6BF880u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6BF888u, 0, 0x8000});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0013f368

// ===== 0x13F420 Destroy_13F420 (was 0013f420_Destroy_13F420.cpp) =====
// 0x13F420 Destroy_13F420(obj, flags): a destructor: vtables +0x3C = 0x690248, +0x48 = 0x690128, +0x84 =
// 0x6900E8, +0x34 = 0x690268; when +0x380 is set: with the manager at *0x338BC4 set and the item +0x32C having +0x24
// set, func_199448 (0x199448)(manager, item) and func_199028 (0x199028)(manager, item); func_2D6E18 (0x2D6E18)(obj->
// +0x328), and +0x320 .. +0x32C, +0x380 = 0; then the messages 0x6BF880 and 0x6BF888 unregistered from obj + 0x38
// (func_1FEC30 (0x1FEC30)) and the base destructor func_100340 (0x100340)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0013f420 {
PS2X_DECOMP(0x13F420, Destroy_13F420, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x690248u);
    g.st32(obj + 0x48, 0x690128u);
    g.st32(obj + 0x84, 0x6900E8u);
    g.st32(obj + 0x34, 0x690268u);
    setReg(ctx, 6, 0x690268u); // a2/a3 still hold a vtable and +0x380 at the calls, as in the game
    setReg(ctx, 7, g.ld32(obj + 0x380));
    if (g.ld32(obj + 0x380) != 0)
    {
        const uint32_t mgr = g.ld32(0x338BC4u);
        const uint32_t item = g.ld32(obj + 0x32C);
        setReg(ctx, 5, item); // a1 is loaded before the tests, so func_2D6E18 sees it too
        if (mgr != 0 && g.ld32(item + 0x24) != 0)
        {
            call(rdram, ctx, runtime, 0x199448u, {mgr, item});
            call(rdram, ctx, runtime, 0x199028u, {mgr, g.ld32(obj + 0x32C)});
        }
        call(rdram, ctx, runtime, 0x2D6E18u, {g.ld32(obj + 0x328)});
        for (const uint32_t at : {0x320u, 0x324u, 0x328u, 0x32Cu, 0x380u})
            g.st32(obj + at, 0);
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6BF880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6BF888u});
    call(rdram, ctx, runtime, 0x100340u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_0013f420

// ===== 0x13F508 CallThenCall13EFC0_13F508 (was 0013f508_CallThenCall13EFC0_13F508.cpp) =====
// 0x13F508 CallThenCall13EFC0_13F508(obj, x): func_1004C8 (0x1004C8)(obj, x), then func_13EFC0 (0x13EFC0)(obj,
// x); returns what the second returns
#include "ps2x_decomp.h"
namespace fn_0013f508 {
PS2X_DECOMP(0x13F508, CallThenCall13EFC0_13F508, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4), x = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1004C8u);
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, x);
    call(rdram, ctx, runtime, 0x13EFC0u);
    retVoid(ctx);
}
} // namespace fn_0013f508

// ===== 0x13F548 HandleMessage_13F548 (was 0013f548_HandleMessage_13F548.cpp) =====
// 0x13F548 HandleMessage_13F548(obj, msg): the base handler func_101908 (0x101908)(obj, msg); then the
// message *0x6BF880 -> func_13EEA8 (0x13EEA8)(obj) when +0x380 is 0; the message *0x6BF888 -> when +0x380 is set:
// with the manager at *0x338BC4 set and the item +0x32C having +0x24 set, func_199448 (0x199448)(manager, item) and
// func_199028 (0x199028)(manager, item); func_2D6E18 (0x2D6E18)(obj->+0x328), and +0x380, +0x320, +0x324, +0x328,
// +0x32C = 0
#include "ps2x_decomp.h"
namespace fn_0013f548 {
PS2X_DECOMP(0x13F548, HandleMessage_13F548, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x101908u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(0x6BF880u))
    {
        setReg(ctx, 2, g.ld32(obj + 0x380));
        if (g.ld32(obj + 0x380) == 0)
            call(rdram, ctx, runtime, 0x13EEA8u, {obj});
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x6C0000u);
    if (id != g.ld32(0x6BF888u))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(obj + 0x380) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t mgr = g.ld32(0x338BC4u);
    const uint32_t item = g.ld32(obj + 0x32C);
    setReg(ctx, 5, item); // a1 is loaded before the tests, so func_2D6E18 sees it too
    setReg(ctx, 2, g.ld32(item + 0x24));
    if (mgr != 0 && g.ld32(item + 0x24) != 0)
    {
        call(rdram, ctx, runtime, 0x199448u, {mgr, item});
        call(rdram, ctx, runtime, 0x199028u, {mgr, g.ld32(obj + 0x32C)});
    }
    call(rdram, ctx, runtime, 0x2D6E18u, {g.ld32(obj + 0x328)});
    for (const uint32_t at : {0x380u, 0x320u, 0x324u, 0x328u, 0x32Cu})
        g.st32(obj + at, 0);
    retVoid(ctx);
}
} // namespace fn_0013f548

// ===== 0x13F608 DoNothing_13F608 (was 0013f608_DoNothing_13F608.cpp) =====
// 0x13F608 DoNothing_13F608(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0013f608 {
PS2X_DECOMP(0x13F608, DoNothing_13F608, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0013f608

// ===== 0x13F610 DoNothing_13F610 (was 0013f610_DoNothing_13F610.cpp) =====
// 0x13F610 DoNothing_13F610(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0013f610 {
PS2X_DECOMP(0x13F610, DoNothing_13F610, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0013f610

// ===== 0x13F618 DoNothing_13F618 (was 0013f618_DoNothing_13F618.cpp) =====
// 0x13F618 DoNothing_13F618(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0013f618 {
PS2X_DECOMP(0x13F618, DoNothing_13F618, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0013f618

// ===== 0x13F620 StaticConstructors_13F620 (was 0013f620_StaticConstructors_13F620.cpp) =====
// 0x13F620 StaticConstructors_13F620(): runs the static constructors of one source file: func_13F168 (0x13F168)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013f620 {
PS2X_DECOMP(0x13F620, StaticConstructors_13F620, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13F168u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0013f620

// ===== 0x13F640 StaticDestructors_13F640 (was 0013f640_StaticDestructors_13F640.cpp) =====
// 0x13F640 StaticDestructors_13F640(): runs the static destructors of one source file: func_13F168 (0x13F168)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013f640 {
PS2X_DECOMP(0x13F640, StaticDestructors_13F640, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13F168u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0013f640

// ===== 0x13F660 FileStatics_13F660 (was 0013f660_FileStatics_13F660.cpp) =====
// 0x13F660 FileStatics_13F660(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file with two types, at priority 0xFFFF: on initialize, for each type the word = func_1FC9A8
// (0x1FC9A8)(type)
// and its pool is set up (func_1FE1A8 (0x1FE1A8)(pool, type, constructor, size)): 0x690780 -> 0x6B4810, pool
// 0x6B4818,
// New13F768_13F720 (0x13F720), 0xD8; 0x690790 -> 0x6B481C, pool 0x6B4820, New13F878_13F810 (0x13F810), 0x310; else
// both
// pools are destroyed, the second first (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0013f660 {
PS2X_DECOMP(0x13F660, FileStatics_13F660, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B4810u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x690780u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4818u, 0x690780u, 0x13F720u, 0xD8});
            g.st32(0x6B481Cu, call(rdram, ctx, runtime, 0x1FC9A8u, {0x690790u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4820u, 0x690790u, 0x13F810u, 0x310});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4820u, 2});
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4818u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0013f660
