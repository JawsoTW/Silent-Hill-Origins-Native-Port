// Hand-written game functions 0x178438 to 0x17B9D8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x178438 GrowBoundsByBox
//   0x1786A0 FileStatics_1786A0
//   0x178758 DeleteList_178758
//   0x178808 New176660_178808
//   0x178858 Create_178858
//   0x1788A0 ClearField7C_1788A0
//   0x1788B0 DeleteList_1788B0
//   0x178960 GetField8Then4
//   0x178970 Shutdown_178970
//   0x1789E0 SetGlobal3384B0
//   0x178A00 Update1E48D8
//   0x178A68 SetFlag33849C
//   0x178AC8 BeginCameraAt_178AC8
//   0x178B50 ReleaseFlagC_178B50
//   0x178B90 DoNothing_178B90
//   0x178BA0 ReplaceChild_178BA0
//   0x178C30 CallHandler_178C30
//   0x178C58 CallWithPlayerContext_178C58
//   0x178CE0 AddItem_178CE0
//   0x178D98 RemoveItem_178D98
//   0x178E40 IncFieldBC
//   0x178E58 GetField80_178E58
//   0x178E60 Destroy_178E60
//   0x178EC8 LinkWorldSector_178EC8
//   0x178FB0 StaticConstructors_178FB0
//   0x178FD0 StaticDestructors_178FD0
//   0x178FF0 RenderScene_178FF0
//   0x1792E8 RenderSceneWithReflection_1792E8
//   0x1794C8 DoNothing_1794C8
//   0x1794D0 RenderWithFog_1794D0
//   0x179558 RenderPass_179558
//   0x1795E8 EnableFog_1795E8
//   0x179660 CallHook730FE8_179660
//   0x179688 CallDoNothing_179688
//   0x1796A8 Construct_1796A8
//   0x1798A8 Dtor_1798A8
//   0x179A18 HandleMessage_179A18
//   0x179B20 FindOrAdd_179B20
//   0x179C80 RenderAll_179C80
//   0x179DA0 RunCommands_179DA0
//   0x179FF8 Setup_179FF8
//   0x17A538 Reset_17A538
//   0x17A6F8 StartFade_17A6F8
//   0x17A7E8 Start_17A7E8
//   0x17A940 Unload_17A940
//   0x17AA98 SwapNamedLists_17AA98
//   0x17AC68 RayHitDistance
//   0x17AE08 StaticRefs_17AE08
//   0x17AF70 CreateSingleton_17AF70
//   0x17AFA8 ClearList_17AFA8
//   0x17B050 ForEachNodeB4Float
//   0x17B0A8 InitFromSource_17B0A8
//   0x17B138 SetFieldC4_17B138
//   0x17B158 HasField14
//   0x17B168 AddEntry_17B168
//   0x17B250 SetupChannels_17B250
//   0x17B2F0 Send15_17B2F0
//   0x17B320 StopChain_17B320
//   0x17B3D8 PlayCue_17B3D8
//   0x17B488 CallStrncpyThenDoNothingWithFrame_17B488
//   0x17B4C8 HandleMessage_17B4C8
//   0x17B550 ResetFieldC_17B550
//   0x17B580 SpawnFromMessage_17B580
//   0x17B5F0 DeleteNamedList_17B5F0
//   0x17B6C0 ShutDownSystems_17B6C0
//   0x17B700 ResetScene_17B700
//   0x17B7C0 Call1EFF88ReturnTrue_17B7C0
//   0x17B7E0 StepFade_17B7E0
//   0x17B888 StopGlobalSound_17B888
//   0x17B8D0 CallReturn1_17B8D0
//   0x17B8F0 CallAppendNodeB4_17B8F0
//   0x17B918 AppendNodeB4
//   0x17B950 UnlinkNodeB4
//   0x17B988 FindAndAttach_17B988
//   0x17B9D8 Call25E4B0OnItem

// ===== 0x178438 GrowBoundsByBox (was 00178438_GrowBoundsByBox.cpp) =====
// 0x178438 GrowBoundsByBox(box, bounds): widens the six plane distances bounds[0..5] to cover both corners
// box->+0x6C and box->+0x60 (against the six axis directions at 0x696900, copied to the stack each time) and adds
// the box's volume to bounds[6]; returns box (f0 = the box's z difference)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00178438 {
PS2X_DECOMP(0x178438, GrowBoundsByBox, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t boxWhole = reg64(ctx, 4);
    const uint32_t box = arg(ctx, 0), bounds = arg(ctx, 1);
    auto widen = [&](uint32_t corner) {
        float dirs[18];
        for (uint32_t i = 0; i < 18; ++i)
            dirs[i] = g.ldf(0x696900u + i * 4);
        for (uint32_t i = 0; i < 6; ++i)
        {
            const float* d = dirs + i * 3;
            const float v = FPU_NEG_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(corner + 0), d[0]), FPU_MUL_S(g.ldf(corner + 4), d[1])),
                                                FPU_MUL_S(g.ldf(corner + 8), d[2])));
            if (setCC(ctx, FPU_C_LT_S(g.ldf(bounds + i * 4), v)))
                g.stf(bounds + i * 4, v);
        }
    };
    widen(box + 0x6C);
    widen(box + 0x60);
    const uint32_t c = box + 0x60;
    const float dx = FPU_SUB_S(g.ldf(c + 0), g.ldf(c + 0xC));
    const float dy = FPU_SUB_S(g.ldf(c + 4), g.ldf(c + 0x10));
    const float dz = FPU_SUB_S(g.ldf(c + 8), g.ldf(c + 0x14));
    g.stf(bounds + 0x18, FPU_ADD_S(g.ldf(bounds + 0x18), FPU_MUL_S(FPU_MUL_S(dx, dy), dz)));
    ctx->f[0] = dz;
    setReg64(ctx, 2, boxWhole);
    retVoid(ctx);
}
} // namespace fn_00178438

// ===== 0x1786A0 FileStatics_1786A0 (was 001786a0_FileStatics_1786A0.cpp) =====
// 0x1786A0 FileStatics_1786A0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file with two types, at priority 0xFFFF: on initialize, for each type the word = func_1FC9A8
// (0x1FC9A8)(type)
// and its pool is set up (func_1FE1A8 (0x1FE1A8)(pool, type, constructor, size)): 0x696A60 -> 0x6BF850, pool
// 0x6BF858,
// New176660_178808 (0x178808), 0x144; 0x696A68 -> 0x6BF85C, pool 0x6BF860, func_178858 (0x178858), 0xCC; else both
// pools are destroyed, the second first (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_001786a0 {
PS2X_DECOMP(0x1786A0, FileStatics_1786A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF850u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x696A60u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF858u, 0x696A60u, 0x178808u, 0x144});
            g.st32(0x6BF85Cu, call(rdram, ctx, runtime, 0x1FC9A8u, {0x696A68u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF860u, 0x696A68u, 0x178858u, 0xCC});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF860u, 2});
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF858u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_001786a0

// ===== 0x178758 DeleteList_178758 (was 00178758_DeleteList_178758.cpp) =====
// 0x178758 DeleteList_178758(list, flags): the destructor of a linked list {+0 count, +4 head, +8 tail,
// +0xC vtable}: sets the vtable to 0x696A48, then takes each node off the front (node +4 next, +8 previous), frees it
// (func_2022E0 (0x2022E0)) and counts it off; when flags bit 0 is set the list itself is freed too
#include "ps2x_decomp.h"
namespace fn_00178758 {
PS2X_DECOMP(0x178758, DeleteList_178758, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(list + 0xC, 0x696A48u);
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
} // namespace fn_00178758

// ===== 0x178808 New176660_178808 (was 00178808_New176660_178808.cpp) =====
// 0x178808 New176660_178808(owner): allocates 0x144 bytes (func_2023C0 (0x2023C0)(0x144, 2)),
// constructs it with func_176660 (0x176660)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00178808 {
PS2X_DECOMP(0x178808, New176660_178808, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x144, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x176660u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00178808

// ===== 0x178858 Create_178858 (was 00178858_Create_178858.cpp) =====
// 0x178858 Create_178858(arg): factory: allocates 0xCC bytes (0x2023C0(0xCC, 2)), builds the object in them
// (Construct_177E10(obj, arg)) and returns its interface at obj+0x4, or 0 when there was no memory.
#include "ps2x_decomp.h"
namespace fn_00178858 {
PS2X_DECOMP(0x178858, Create_178858, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t argReg = reg64(ctx, 4);
    setReg(ctx, 5, 2u);
    setReg64(ctx, 16, argReg);
    setReg(ctx, 4, 0xCCu);
    call(rdram, ctx, runtime, 0x2023C0u, {}); // allocate 0xCC bytes from pool 2
    setReg64(ctx, 5, argReg);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x177E10u, {}); // Construct_177E10(obj, arg)
    const uint64_t obj = reg64(ctx, 2);
    const uint64_t face = obj == 0 ? 0u : sext(static_cast<uint32_t>(obj) + 0x4u);
    setReg64(ctx, 3, face);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    setReg64(ctx, 2, face);
    retVoid(ctx);
}
} // namespace fn_00178858

// ===== 0x1788A0 ClearField7C_1788A0 (was 001788a0_ClearField7C_1788A0.cpp) =====
// 0x1788A0 ClearField7C_1788A0(obj): obj->+0x7C = 0; returns obj
#include "ps2x_decomp.h"
namespace fn_001788a0 {
PS2X_DECOMP(0x1788A0, ClearField7C_1788A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    g.st32(static_cast<uint32_t>(obj) + 0x7C, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001788a0

// ===== 0x1788B0 DeleteList_1788B0 (was 001788b0_DeleteList_1788B0.cpp) =====
// 0x1788B0 DeleteList_1788B0(list, flags): the destructor of a linked list {+0 count, +4 head, +8 tail,
// +0xC vtable}: sets the vtable to 0x696A30, then takes each node off the front (node +4 next, +8 previous), frees it
// (func_2022E0 (0x2022E0)) and counts it off; when flags bit 0 is set the list itself is freed too
#include "ps2x_decomp.h"
namespace fn_001788b0 {
PS2X_DECOMP(0x1788B0, DeleteList_1788B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(list + 0xC, 0x696A30u);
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
} // namespace fn_001788b0

// ===== 0x178960 GetField8Then4 (was 00178960_GetField8Then4.cpp) =====
// 0x178960 GetField8Then4(obj): obj->+8->+4.
#include "ps2x_decomp.h"
namespace fn_00178960 {
PS2X_DECOMP(0x178960, GetField8Then4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(g.ld32(obj + 8) + 4));
}
} // namespace fn_00178960

// ===== 0x178970 Shutdown_178970 (was 00178970_Shutdown_178970.cpp) =====
// 0x178970 Shutdown_178970(obj): func_17B950 (0x17B950)(the object at 0x33870C, obj), func_177B88 (0x177B88)(obj),
// func_1AA078 (0x1AA078)(func_1A9F10 (0x1A9F10)()), func_1AA670 (0x1AA670)(func_1AA4A0 (0x1AA4A0)()), func_1A8850
// (0x1A8850)(0x6F81B0), func_2049A0 (0x2049A0)(obj->+8)
#include "ps2x_decomp.h"
namespace fn_00178970 {
PS2X_DECOMP(0x178970, Shutdown_178970, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x17B950u, {g.ld32(0x33870Cu), obj});
    call(rdram, ctx, runtime, 0x177B88u, {obj});
    call(rdram, ctx, runtime, 0x1AA078u, {call(rdram, ctx, runtime, 0x1A9F10u)});
    call(rdram, ctx, runtime, 0x1AA670u, {call(rdram, ctx, runtime, 0x1AA4A0u)});
    call(rdram, ctx, runtime, 0x1A8850u, {0x6F81B0u});
    call(rdram, ctx, runtime, 0x2049A0u, {g.ld32(obj + 8)});
    retVoid(ctx);
}
} // namespace fn_00178970

// ===== 0x1789E0 SetGlobal3384B0 (was 001789e0_SetGlobal3384B0.cpp) =====
// 0x1789E0 SetGlobal3384B0(obj, off): the word at 0x3384B0 = obj+0xC8 when off is 0, else 0 (v0 keeps the upper half
// of the address).
#include "ps2x_decomp.h"
namespace fn_001789e0 {
PS2X_DECOMP(0x1789E0, SetGlobal3384B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(0x3384B0u, reg64(ctx, 5) == 0 ? g.ld32(obj + 0xC8) : 0);
    ret(ctx, 0x340000u);
}
} // namespace fn_001789e0

// ===== 0x178A00 Update1E48D8 (was 00178a00_Update1E48D8.cpp) =====
// 0x178A00 Update1E48D8(obj): mode = obj->+0xDC (signed); on = 1 for mode 1, (obj->+0xC0 == 2) for mode 0,
// else 0; r = Global338980_17F618 (0x17F618)(obj, obj->+0xC0 == 2, mode); returns 0x1E48D8(r != 0 (all 64 bits) ?
// on : 0)
#include "ps2x_decomp.h"
namespace fn_00178a00 {
PS2X_DECOMP(0x178A00, Update1E48D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t is2 = g.ld32(obj + 0xC0) == 2 ? 1u : 0u;
    const uint32_t mode = g.ld32(obj + 0xDC);
    const int32_t m = static_cast<int32_t>(mode);
    const uint32_t on = m == 1 ? 1u : (m == 0 ? is2 : 0u);
    setReg(ctx, 5, is2);
    setReg(ctx, 6, mode);
    call(rdram, ctx, runtime, 0x17F618u); // obj (a0) as it came
    call(rdram, ctx, runtime, 0x1E48D8u, {reg64(ctx, 2) != 0 ? on : 0u});
    retVoid(ctx);
}
} // namespace fn_00178a00

// ===== 0x178A68 SetFlag33849C (was 00178a68_SetFlag33849C.cpp) =====
// 0x178A68 SetFlag33849C(obj, kind): returns obj+0xCC when it is set; else the word at 0x33849C = 0x100 (returned).
// Leftovers of the original: for kind 0 / 1 (whole register) f0 = 800.0 / 500.0, compared with the float obj+0x12C to
// no effect.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00178a68 {
PS2X_DECOMP(0x178A68, SetFlag33849C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t v = g.ld32(obj + 0xCC);
    if (v != 0)
        return ret(ctx, v);
    ctx->f[1] = g.ldf(obj + 0x12C);
    if (reg64(ctx, 5) == 0)
    {
        ctx->f[0] = 800.0f;
        setCC(ctx, FPU_C_LT_S(ctx->f[1], ctx->f[0]));
    }
    else if (reg64(ctx, 5) == 1)
    {
        ctx->f[0] = 500.0f;
        setCC(ctx, FPU_C_LT_S(ctx->f[1], ctx->f[0]));
    }
    g.st32(0x33849Cu, 0x100);
    ret(ctx, 0x100);
}
} // namespace fn_00178a68

// ===== 0x178AC8 BeginCameraAt_178AC8 (was 00178ac8_BeginCameraAt_178AC8.cpp) =====
// 0x178AC8 BeginCameraAt_178AC8(obj, view): puts obj->+0x5C (when set) and obj->+0x58 at the position of the camera
// view->+0xC (its frame ->+4, position at +0x40; func_252B00 (0x252B00)(it, &position)), AttachToCAtGp7A08
// (0x25E440)(obj->+0x58, camera), then returns RwCameraBeginUpdate (0x224E88)(camera) != 0
#include "ps2x_decomp.h"
namespace fn_00178ac8 {
PS2X_DECOMP(0x178AC8, BeginCameraAt_178AC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), view = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cameraFrame = g.ld32(g.ld32(view + 0xC) + 4);
    const uint32_t other = g.ld32(obj + 0x5C);
    const uint64_t xy = g.ldu64(cameraFrame + 0x40); // ldl / ldr
    const uint32_t z = g.ld32(cameraFrame + 0x48);
    g.stu64(frame.at(0), xy); // sdl / sdr
    g.st32(frame.at(8), z);
    if (other != 0)
        call(rdram, ctx, runtime, 0x252B00u, {other, frame.at(0)});
    call(rdram, ctx, runtime, 0x252B00u, {g.ld32(obj + 0x58), frame.at(0)});
    call(rdram, ctx, runtime, 0x25E440u, {g.ld32(obj + 0x58), g.ld32(view + 0xC)});
    const uint32_t ok = call(rdram, ctx, runtime, 0x224E88u, {g.ld32(view + 0xC)});
    ret(ctx, ok != 0 ? 1u : 0u);
}
} // namespace fn_00178ac8

// ===== 0x178B50 ReleaseFlagC_178B50 (was 00178b50_ReleaseFlagC_178B50.cpp) =====
// 0x178B50 ReleaseFlagC_178B50(obj, item): func_224E68 (0x224E68)(item->+0xC), then TakeFlagC_25E488
// (0x25E488)(obj->+0x58, item->+0xC); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00178b50 {
PS2X_DECOMP(0x178B50, ReleaseFlagC_178B50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x224E68u, {g.ld32(item + 0xC)});
    call(rdram, ctx, runtime, 0x25E488u, {g.ld32(obj + 0x58), g.ld32(item + 0xC)});
    retVoid(ctx);
}
} // namespace fn_00178b50

// ===== 0x178B90 DoNothing_178B90 (was 00178b90_DoNothing_178B90.cpp) =====
// 0x178B90 DoNothing_178B90(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00178b90 {
PS2X_DECOMP(0x178B90, DoNothing_178B90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00178b90

// ===== 0x178BA0 ReplaceChild_178BA0 (was 00178ba0_ReplaceChild_178BA0.cpp) =====
// 0x178BA0 ReplaceChild_178BA0(obj, a, b, c, d): releases the child obj->+0x7C (ReleaseAndClearC_199710 (0x199710)(the
// word 0x338BC4, it)) when set, then +0x6C = 0; when a is set, +0x7C = NewChild_199690 (0x199690)(the word 0x338BC4, a, b,
// c, d)
#include "ps2x_decomp.h"
namespace fn_00178ba0 {
PS2X_DECOMP(0x178BA0, ReplaceChild_178BA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t a = reg64(ctx, 5), b = reg64(ctx, 6), c = reg64(ctx, 7), d = reg64(ctx, 8);
    const uint32_t child = g.ld32(obj + 0x7C);
    if (child != 0)
    {
        call(rdram, ctx, runtime, 0x199710u, {g.ld32(0x338BC4u), child});
        g.st32(obj + 0x6C, 0);
    }
    setReg(ctx, 2, 0x340000u);
    if (a == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 4, g.ld32(0x338BC4u));
    setReg64(ctx, 5, a);
    setReg64(ctx, 6, b);
    setReg64(ctx, 7, c);
    setReg64(ctx, 8, d);
    g.st32(obj + 0x7C, call(rdram, ctx, runtime, 0x199690u));
    retVoid(ctx);
}
} // namespace fn_00178ba0

// ===== 0x178C30 CallHandler_178C30 (was 00178c30_CallHandler_178C30.cpp) =====
// 0x178C30 CallHandler_178C30(a0, h): when h->+0x4 (a function) is set, calls it with (a0, h->+0x8) and
// returns what it returns; else returns 0
#include "ps2x_decomp.h"
namespace fn_00178c30 {
PS2X_DECOMP(0x178C30, CallHandler_178C30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t h = arg(ctx, 1);
    const uint32_t fn = g.ld32(h + 4);
    setReg(ctx, 2, fn);
    if (fn != 0)
    {
        setReg(ctx, 5, g.ld32(h + 8));
        call(rdram, ctx, runtime, fn);
    }
    retVoid(ctx);
}
} // namespace fn_00178c30

// ===== 0x178C58 CallWithPlayerContext_178C58 (was 00178c58_CallWithPlayerContext_178C58.cpp) =====
// 0x178C58 CallWithPlayerContext_178C58(who, a, b, c, d): marks the object at the word 0x33870C as busy with who
// (its +8 = who) while func_1FDFC0 (0x1FDFC0)(a, b, 0, who, 0x178C30, &{who, c, d}) runs, clears it, then
// func_178CE0 (0x178CE0)(who, the result)
#include "ps2x_decomp.h"
namespace fn_00178c58 {
PS2X_DECOMP(0x178C58, CallWithPlayerContext_178C58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t who = reg64(ctx, 4), a = reg64(ctx, 5), b = reg64(ctx, 6);
    const uint32_t c = arg(ctx, 3), d = arg(ctx, 4);
    const uint64_t dWhole = reg64(ctx, 8);
    const Frame frame(ctx, 0x40);
    g.st32(g.ld32(0x33870Cu) + 8, static_cast<uint32_t>(who));
    g.st32(frame.at(4), c);
    g.st32(frame.at(0), static_cast<uint32_t>(who));
    g.st32(frame.at(8), d);
    setReg64(ctx, 4, a);
    setReg64(ctx, 5, b);
    setReg(ctx, 6, 0);
    setReg64(ctx, 7, who);
    setReg(ctx, 8, 0x178C30u);
    setReg(ctx, 9, frame.at(0));
    setReg64(ctx, 10, dWhole);
    call(rdram, ctx, runtime, 0x1FDFC0u);
    const uint64_t result = reg64(ctx, 2);
    g.st32(g.ld32(0x33870Cu) + 8, 0);
    setReg64(ctx, 4, who);
    setReg64(ctx, 5, result);
    call(rdram, ctx, runtime, 0x178CE0u);
    retVoid(ctx);
}
} // namespace fn_00178c58

// ===== 0x178CE0 AddItem_178CE0 (was 00178ce0_AddItem_178CE0.cpp) =====
// 0x178CE0 AddItem_178CE0(obj, item): appends item (not 0, not there yet) to the doubly linked list obj->+0xA4
// {count, head, tail} in a new 12-byte node {item, next, prev} (func_202160 (0x202160)(12)); returns the new count
// (item itself when it was there already)
#include "ps2x_decomp.h"
namespace fn_00178ce0 {
PS2X_DECOMP(0x178CE0, AddItem_178CE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), list = obj + 0xA4;
    const uint64_t item = reg64(ctx, 5);
    if (item == 0)
        return retVoid(ctx);
    for (uint32_t node = g.ld32(list + 4); node != 0; node = g.ld32(node + 4))
    {
        if (sext(g.ld32(node)) == item)
        {
            setReg64(ctx, 2, item);
            return retVoid(ctx);
        }
    }
    call(rdram, ctx, runtime, 0x202160u, {0xC});
    const uint32_t node = reg(ctx, 2);
    const uint32_t tail = g.ld32(list + 8);
    g.st32(node, static_cast<uint32_t>(item));
    g.st32(node + 8, tail);
    g.st32(node + 4, 0);
    if (tail != 0)
        g.st32(tail + 4, node);
    if (g.ld32(list + 4) == 0)
        g.st32(list + 4, node);
    g.st32(list + 8, node);
    const uint32_t count = g.ld32(list) + 1;
    g.st32(list, count);
    ret(ctx, count);
}
} // namespace fn_00178ce0

// ===== 0x178D98 RemoveItem_178D98 (was 00178d98_RemoveItem_178D98.cpp) =====
// 0x178D98 RemoveItem_178D98(obj, item): unlinks the first node {item, next, prev} holding item from the doubly
// linked list obj->+0xA4 {count, head, tail}, frees it (OperatorDelete (0x2022E0)) and counts it off; returns 1
// either way. (The game also keeps item in its stack frame.)
#include "ps2x_decomp.h"
namespace fn_00178d98 {
PS2X_DECOMP(0x178D98, RemoveItem_178D98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0) + 0xA4;
    const uint64_t item = reg64(ctx, 5);
    const Frame frame(ctx, 0x30);
    g.st32(frame.at(0), static_cast<uint32_t>(item));
    uint32_t node = g.ld32(list + 4);
    while (node != 0 && sext(g.ld32(node)) != item)
        node = g.ld32(node + 4);
    if (node == 0)
        return ret(ctx, 1);
    const uint32_t next = g.ld32(node + 4), prev = g.ld32(node + 8);
    g.st32(prev != 0 ? prev + 4 : list + 4, next);
    const uint32_t next2 = g.ld32(node + 4), prev2 = g.ld32(node + 8);
    g.st32(next2 != 0 ? next2 + 8 : list + 8, prev2);
    call(rdram, ctx, runtime, 0x2022E0u, {node});
    g.st32(list, g.ld32(list) - 1);
    ret(ctx, 1);
}
} // namespace fn_00178d98

// ===== 0x178E40 IncFieldBC (was 00178e40_IncFieldBC.cpp) =====
// 0x178E40 IncFieldBC(obj): obj+0xBC += 1; returns the new value.
#include "ps2x_decomp.h"
namespace fn_00178e40 {
PS2X_DECOMP(0x178E40, IncFieldBC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0xBC) + 1;
    g.st32(obj + 0xBC, t1);
    ret(ctx, t1);
}
} // namespace fn_00178e40

// ===== 0x178E58 GetField80_178E58 (was 00178e58_GetField80_178E58.cpp) =====
// 0x178E58 GetField80_178E58(obj): the word at +0x80 of the object.
#include "ps2x_decomp.h"
namespace fn_00178e58 {
PS2X_DECOMP(0x178E58, GetField80_178E58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x80));
}
} // namespace fn_00178e58

// ===== 0x178E60 Destroy_178E60 (was 00178e60_Destroy_178E60.cpp) =====
// 0x178E60 Destroy_178E60(obj, flags): a destructor: vtables +0x3C = 0x696948 and +0x34 = 0x696968; when obj->+0xC0
// is set it is freed (func_2022E0 (0x2022E0)) and +0xC0 = +0xC4 = 0; then the base destructor func_13C210
// (0x13C210)(obj,
// flags)
#include "ps2x_decomp.h"
namespace fn_00178e60 {
PS2X_DECOMP(0x178E60, Destroy_178E60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x696948u);
    g.st32(o + 0x34, 0x696968u);
    if (g.ld32(o + 0xC0) != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(o + 0xC0)});
        g.st32(o + 0xC0, 0);
        g.st32(o + 0xC4, 0);
    }
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_00178e60

// ===== 0x178EC8 LinkWorldSector_178EC8 (was 00178ec8_LinkWorldSector_178EC8.cpp) =====
// 0x178EC8 LinkWorldSector_178EC8(self): makes sure self has its world sector (+0xC8): the child named 0x696540
// of the clump +8 (its +0x18), or, when there is none, one built from scratch (a 0x34-byte parts object,
// CreateParts_219978, Start25CBC8_219AC0(parts, +0x44, 0), BuildWorldSector_218A40, then the parts object is
// destroyed). Then it fills the clump's first object's (+8 -> +0) link block: +0x6C = +0x44, +0x70 = self+0x48,
// +0x74/+0x78 = +0xC0/+0xC4, +0x80 = the sector, +0x84 = 1 when it was built here. Returns the sector.
#include "ps2x_decomp.h"
namespace fn_00178ec8 {
PS2X_DECOMP(0x178EC8, LinkWorldSector_178EC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x30}, {19, 0x10}, {16, 0x40}, {18, 0x20}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4);
    const uint32_t self = arg(ctx, 0);
    setReg64(ctx, 17, selfReg);
    uint32_t built = 0;
    setReg(ctx, 19, 0u);
    const uint32_t clump = g.ld32(self + 8u);
    setReg(ctx, 4, clump);
    const uint32_t target = g.ld32(clump);
    setReg(ctx, 18, target);
    setReg(ctx, 2, g.ld32(self + 0xC8u));
    if (g.ld32(self + 0xC8u) == 0)
    {
        setReg(ctx, 5, 0x696540u);
        call(rdram, ctx, runtime, 0x203DD0u, {}); // FindChildByName(clump, 0x696540)
        if (reg64(ctx, 2) != 0)
        {
            const uint32_t child = static_cast<uint32_t>(reg64(ctx, 2));
            setReg(ctx, 2, g.ld32(child + 0x18u));
            g.st32(self + 0xC8u, g.ld32(child + 0x18u));
        }
        setReg(ctx, 2, g.ld32(self + 0xC8u));
        if (g.ld32(self + 0xC8u) == 0)
        {
            setReg(ctx, 5, 2u);
            setReg(ctx, 4, 0x34u);
            call(rdram, ctx, runtime, 0x2023C0u, {}); // allocate 0x34 bytes from pool 2
            built = 1;
            setReg(ctx, 19, 1u);
            setReg64(ctx, 4, reg64(ctx, 2));
            call(rdram, ctx, runtime, 0x219978u, {}); // CreateParts_219978(block)
            const uint64_t parts = reg64(ctx, 2);
            setReg64(ctx, 16, parts);
            setReg(ctx, 5, g.ld32(self + 0x44u));
            setReg(ctx, 6, 0u);
            setReg64(ctx, 4, parts);
            call(rdram, ctx, runtime, 0x219AF0u, {}); // Start25CBC8_219AC0(parts, +0x44, 0)
            setReg64(ctx, 4, parts);
            call(rdram, ctx, runtime, 0x218A40u, {}); // BuildWorldSector_218A40(parts)
            g.st32(self + 0xC8u, static_cast<uint32_t>(reg64(ctx, 2)));
            if (parts != 0)
            {
                setReg64(ctx, 4, parts);
                setReg(ctx, 5, 3u);
                call(rdram, ctx, runtime, 0x219A30u, {}); // Dtor_219A30(parts, 3)
            }
        }
    }
    setReg(ctx, 2, g.ld32(self + 0x44u));
    setReg(ctx, 3, self + 0x48u);
    setReg(ctx, 4, g.ld32(self + 0xC0u));
    setReg(ctx, 5, g.ld32(self + 0xC4u));
    const uint32_t a = g.ld32(self + 0x44u), b = g.ld32(self + 0xC0u), c = g.ld32(self + 0xC4u);
    g.st32(target + 0x6Cu, a);
    g.st32(target + 0x70u, self + 0x48u);
    g.st32(target + 0x74u, b);
    g.st32(target + 0x78u, c);
    const uint32_t sector = g.ld32(self + 0xC8u);
    setReg(ctx, 2, sector);
    g.st32(target + 0x84u, built);
    g.st32(target + 0x80u, sector);
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_00178ec8

// ===== 0x178FB0 StaticConstructors_178FB0 (was 00178fb0_StaticConstructors_178FB0.cpp) =====
// 0x178FB0 StaticConstructors_178FB0(): runs the static constructors of one source file: func_1786A0 (0x1786A0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00178fb0 {
PS2X_DECOMP(0x178FB0, StaticConstructors_178FB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1786A0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00178fb0

// ===== 0x178FD0 StaticDestructors_178FD0 (was 00178fd0_StaticDestructors_178FD0.cpp) =====
// 0x178FD0 StaticDestructors_178FD0(): runs the static destructors of one source file: func_1786A0 (0x1786A0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00178fd0 {
PS2X_DECOMP(0x178FD0, StaticDestructors_178FD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1786A0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00178fd0

// ===== 0x178FF0 RenderScene_178FF0 (was 00178ff0_RenderScene_178FF0.cpp) =====
// 0x178FF0 RenderScene_178FF0(scene, camera): renders the scene's two worlds (+0x58 main, +0x5C second) through
// camera+0xC. With no second world: fog on (EnableFog_1795E8), ClearGlobal33E668, the main world's objects
// (WorldForAllWithStats25EA78 (world, 0x28, 0)), pass 0xD (func_25ECA0 (pass, 0, 0)), func_158D90 (0x158D90)(camera,
// 1), the hook CallHook730FE8_179660(scene) and pass 0x62. Otherwise it draws the second world first into the camera
// (render states 0xC = 0, 0x1E = 0x80 by the hook 0x730FE8; the camera moved between worlds with RwCameraEndUpdate /
// TakeFlagC / AttachToCAtGp7A08 / RwCameraBeginUpdate; ResetAll_146940, SetGlobal33E970(2), func_247F70 (0xFF000000
// then 0), pass 0x20, ResetAll_1469C8, func_1E7700 on the hud 0x33E780 when 0x3384A4 is set, func_247AA8(0)), then
// switches back to the main world (func_232918(3), fog, its objects, states 0xC = 1, 0xA = 5, 0xB = 6, 0x1E = 0,
// pass 4), gives the hud func_1E7458 the level 0x3384BC clamped to 0..2, ClearGlobal33E668, pass 3, func_158D90,
// and when func_146498 (0x146498)(camera+0xC) allows, draws pass 0x40 with render state 3 = 0x5C002 (func_2312A8)
// and ToggleRenderState20 around it (state 3 restored from 0x6B34D0), else plain pass 0x40; ends with the hook.
// Returns the last callee's answer.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_00178ff0 {
PS2X_DECOMP(0x178FF0, RenderScene_178FF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t scene = arg(ctx, 0);
    const uint32_t camera = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const uint32_t setState = 0x730FE8u, hud = 0x33E780u, level = 0x3384BCu;
    const auto pass = [&](uint32_t id) { return call(rdram, ctx, runtime, 0x25ECA0u, {id, 0, 0}); };
    const auto drawWorld = [&](uint32_t world) { call(rdram, ctx, runtime, 0x25EA78u, {world, 0x28, 0}); };
    const auto state = [&](uint32_t which, uint32_t value) {
        call(rdram, ctx, runtime, g.ld32(setState), {which, value});
    };
    // moves camera+0xC from one world to another
    const auto moveCamera = [&](uint32_t from, uint32_t to) {
        call(rdram, ctx, runtime, 0x224E68u, {g.ld32(camera + 0xC)}); // RwCameraEndUpdate
        call(rdram, ctx, runtime, 0x25E488u, {g.ld32(from), g.ld32(camera + 0xC)});
        call(rdram, ctx, runtime, 0x25E440u, {g.ld32(to), g.ld32(camera + 0xC)});
        call(rdram, ctx, runtime, 0x224E88u, {g.ld32(camera + 0xC)}); // RwCameraBeginUpdate
    };

    if (g.ld32(scene + 0x5C) == 0)
    {
        call(rdram, ctx, runtime, 0x1795E8u); // a0 / a1 still hold scene / camera
        call(rdram, ctx, runtime, 0x1DCFD0u);
        drawWorld(g.ld32(scene + 0x58));
        pass(0xD);
        call(rdram, ctx, runtime, 0x158D90u, {camera, 1});
        call(rdram, ctx, runtime, 0x179660u, {scene});
        return ret(ctx, pass(0x62));
    }

    // the second world
    state(0xC, 0);
    state(0x1E, 0x80);
    call(rdram, ctx, runtime, 0x1DCFD0u);
    moveCamera(scene + 0x58, scene + 0x5C);
    call(rdram, ctx, runtime, 0x146940u);
    call(rdram, ctx, runtime, 0x1F3018u, {2});
    call(rdram, ctx, runtime, 0x247F70u, {0xFF000000u});
    drawWorld(g.ld32(scene + 0x5C));
    pass(0x20);
    call(rdram, ctx, runtime, 0x247F70u, {0});
    call(rdram, ctx, runtime, 0x1469C8u);
    if (g.ld32(0x3384A4u) != 0)
        call(rdram, ctx, runtime, 0x1E7700u, {g.ld32(hud)});
    call(rdram, ctx, runtime, 0x247AA8u, {0});

    // back to the main world
    moveCamera(scene + 0x5C, scene + 0x58);
    call(rdram, ctx, runtime, 0x232918u, {3});
    call(rdram, ctx, runtime, 0x247F70u, {0xFF000000u});
    call(rdram, ctx, runtime, 0x1795E8u, {scene});
    drawWorld(g.ld32(scene + 0x58));
    state(0xC, 1);
    state(0xA, 5);
    state(0xB, 6);
    state(0x1E, 0);
    pass(4);
    call(rdram, ctx, runtime, 0x247F70u, {0});
    if (int32_t(g.ld32(level)) < 0)
        g.st32(level, 0);
    if (!(int32_t(g.ld32(level)) < 3))
        g.st32(level, 2);
    call(rdram, ctx, runtime, 0x1E7458u, {g.ld32(hud), g.ld32(level)});
    call(rdram, ctx, runtime, 0x1DCFD0u);
    pass(3);
    call(rdram, ctx, runtime, 0x158D90u, {camera, 1});
    if (call(rdram, ctx, runtime, 0x146498u, {g.ld32(camera + 0xC)}) != 0)
    {
        const uint32_t saved = g.ld32(0x6B34D0u); // the low word of the doubleword there
        call(rdram, ctx, runtime, 0x2312A8u, {3, 0x5C002});
        call(rdram, ctx, runtime, 0x247F70u, {0xFF000000u});
        call(rdram, ctx, runtime, 0x1DCD98u, {1});
        pass(0x40);
        call(rdram, ctx, runtime, 0x1DCD98u, {0});
        call(rdram, ctx, runtime, 0x247F70u, {0});
        call(rdram, ctx, runtime, 0x2312A8u, {3, saved});
    }
    else
        pass(0x40);
    (static_cast<void>(call(rdram, ctx, runtime, 0x179660u, {scene})), retVoid(ctx));
}
} // namespace fn_00178ff0

// ===== 0x1792E8 RenderSceneWithReflection_1792E8 (was 001792e8_RenderSceneWithReflection_1792E8.cpp) =====
// 0x1792E8 RenderSceneWithReflection(scene, view): one frame of the world render. With fog on (EnableFog_1795E8)
// and render states 12 / 30 set through the state hook at [0x730FE8], the world (scene+0x58) is drawn with stats
// (0x25EA78, 0x68) and the view's background (0x158D90, 1). If the scene has a second camera world (+0xC4) and
// [0x3384B8] is 0, the view camera (view+0xC) is moved to scene+0x5C for one reset pass (0x146940, state 15 off,
// 0x1469C8) and back. Then the classes 13 and 32, the scene hook (0x179660), the draw list (DrawAll_160468 with
// the three bytes at scene+0xF8), the states 12 / 10 / 11 / 30 and class 2.
#include "ps2x_decomp.h"
namespace fn_001792e8 {
PS2X_DECOMP(0x1792E8, RenderSceneWithReflection, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t scene = arg(ctx, 0);
    const uint64_t view = reg64(ctx, 5);
    const Frame frame(ctx, 0x60);
    const int saves[5][2] = {{17, 0x40}, {16, 0x50}, {18, 0x30}, {19, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    constexpr uint32_t kStateHook = 0x730FE8u;
    const auto call0 = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); };
    const auto call1 = [&](uint32_t fn, uint64_t a0) {
        setReg64(ctx, 4, a0);
        call0(fn);
    };
    const auto call2 = [&](uint32_t fn, uint64_t a0, uint64_t a1) {
        setReg64(ctx, 5, a1);
        call1(fn, a0);
    };
    const auto call3 = [&](uint32_t fn, uint64_t a0, uint64_t a1, uint64_t a2) {
        setReg64(ctx, 6, a2);
        call2(fn, a0, a1);
    };
    const auto state = [&](uint32_t which, uint32_t value) { call2(g.ld32(kStateHook), which, value); };
    const auto word = [&](uint32_t at) { return sext(g.ld32(at)); };
    const uint32_t viewAt = static_cast<uint32_t>(view);

    call0(0x1795E8u); // EnableFog_1795E8
    state(12u, 0u);
    state(30u, 0x80u);
    call0(0x1DCFD0u); // ClearGlobal33E668
    call1(0x247F70u, sext(0xFF000000u)); // SetDisplayParam247F70
    call3(0x25EA78u, word(scene + 0x58u), 0x68u, 0u); // WorldForAllWithStats25EA78
    call2(0x158D90u, view, 1u);
    state(12u, 0u);
    state(30u, 0x80u);
    if (g.ld32(scene + 0xC4u) != 0 && g.ld32(0x3384B8u) == 0)
    {
        call1(0x224E68u, word(viewAt + 0xCu)); // RwCameraEndUpdate
        call2(0x25E488u, word(scene + 0x58u), word(viewAt + 0xCu)); // TakeFlagC
        call2(0x25E440u, word(scene + 0x5Cu), word(viewAt + 0xCu)); // AttachToCAtGp7A08
        call1(0x224E88u, word(viewAt + 0xCu)); // RwCameraBeginUpdate
        call0(0x146940u); // ResetAll_146940
        state(15u, 0u);
        call0(0x1469C8u); // ResetAll_1469C8
        call1(0x224E68u, word(viewAt + 0xCu));
        call2(0x25E488u, word(scene + 0x5Cu), word(viewAt + 0xCu));
        call2(0x25E440u, word(scene + 0x58u), word(viewAt + 0xCu));
        call1(0x224E88u, word(viewAt + 0xCu));
    }
    call1(0x247F70u, 0u);
    call3(0x25ECA0u, 13u, 0u, 0u); // ForEachInClassMask25ECA0
    call1(0x179660u, sext(scene)); // CallHook730FE8_179660
    call3(0x25ECA0u, 0x20u, 0u, 0u);
    setReg(ctx, 7, g.ld8(scene + 0xFAu));
    call3(0x160468u, view, g.ld8(scene + 0xF8u), g.ld8(scene + 0xF9u)); // DrawAll_160468
    state(12u, 1u);
    state(10u, 5u);
    state(11u, 6u);
    state(30u, 0u);
    call3(0x25ECA0u, 2u, 0u, 0u);

    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    retVoid(ctx);
}
} // namespace fn_001792e8

// ===== 0x1794C8 DoNothing_1794C8 (was 001794c8_DoNothing_1794C8.cpp) =====
// 0x1794C8 DoNothing_1794C8(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_001794c8 {
PS2X_DECOMP(0x1794C8, DoNothing_1794C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001794c8

// ===== 0x1794D0 RenderWithFog_1794D0 (was 001794d0_RenderWithFog_1794D0.cpp) =====
// 0x1794D0 RenderWithFog_1794D0(obj, x): EnableFog_1795E8 (0x1795E8)(obj), ClearGlobal33E668 (0x1DCFD0)(),
// func_25EA78 (0x25EA78)(obj->+0x58, 0x28, 0), func_25ECA0 (0x25ECA0)(0xD, 0, 0), func_158D90 (0x158D90)(x, 1),
// CallHook730FE8_179660 (0x179660)(obj), func_25ECA0(0x62, 0, 0)
#include "ps2x_decomp.h"
namespace fn_001794d0 {
PS2X_DECOMP(0x1794D0, RenderWithFog_1794D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), x = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x1795E8u);
    call(rdram, ctx, runtime, 0x1DCFD0u);
    call(rdram, ctx, runtime, 0x25EA78u, {g.ld32(obj + 0x58), 0x28, 0});
    call(rdram, ctx, runtime, 0x25ECA0u, {0xD, 0, 0});
    setReg64(ctx, 4, x);
    setReg(ctx, 5, 1);
    call(rdram, ctx, runtime, 0x158D90u);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x179660u);
    call(rdram, ctx, runtime, 0x25ECA0u, {0x62, 0, 0});
    retVoid(ctx);
}
} // namespace fn_001794d0

// ===== 0x179558 RenderPass_179558 (was 00179558_RenderPass_179558.cpp) =====
// 0x179558 RenderPass_179558(obj, x): in mode 4 (obj->+0xC0) with fog: EnableFog_1795E8 (0x1795E8)(obj) and fog colour
// 0 (SetRenderState at 0x730FE8 (0xF, 0)); then func_1DC6E8 (0x1DC6E8)(1); in mode 4 also CallHook730FE8_179660
// (0x179660)(obj); then func_1605E0 (0x1605E0)(x)
#include "ps2x_decomp.h"
namespace fn_00179558 {
PS2X_DECOMP(0x179558, RenderPass_179558, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), x = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    if (g.ld32(obj + 0xC0) == 4)
    {
        call(rdram, ctx, runtime, 0x1795E8u);
        setReg(ctx, 3, 0x730000u);
        const uint32_t setRenderState = g.ld32(0x730FE8u);
        setReg(ctx, 2, setRenderState);
        call(rdram, ctx, runtime, setRenderState, {0xF, 0});
    }
    call(rdram, ctx, runtime, 0x1DC6E8u, {1});
    if (g.ld32(obj + 0xC0) == 4)
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x179660u);
    }
    setReg64(ctx, 4, x);
    call(rdram, ctx, runtime, 0x1605E0u);
    retVoid(ctx);
}
} // namespace fn_00179558

// ===== 0x1795E8 EnableFog_1795E8 (was 001795e8_EnableFog_1795E8.cpp) =====
// 0x1795E8 EnableFog_1795E8(obj): through RenderWare's SetRenderState (the function pointer at 0x730FE8):
// fog on (state 0xE = 1), fog type 1 (state 0x10, linear), fog colour (state 0xF) = obj->+0xF8 .. +0xFA as
// 0x00RRGGBB
#include "ps2x_decomp.h"
namespace fn_001795e8 {
PS2X_DECOMP(0x1795E8, EnableFog_1795E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t setRenderState = 0x730FE8u; // RwEngineInstance (0x730FC8) + 0x20
    uint32_t fn = g.ld32(setRenderState);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0xE, 1});
    fn = g.ld32(setRenderState);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0x10, 1});
    const uint32_t red = g.ld8(obj + 0xF8), green = g.ld8(obj + 0xF9), blue = g.ld8(obj + 0xFA);
    fn = g.ld32(setRenderState);
    setReg(ctx, 2, fn);
    setReg(ctx, 3, green << 8);
    setReg(ctx, 6, blue);
    call(rdram, ctx, runtime, fn, {0xF, (red << 16) | (green << 8) | blue});
    retVoid(ctx);
}
} // namespace fn_001795e8

// ===== 0x179660 CallHook730FE8_179660 (was 00179660_CallHook730FE8_179660.cpp) =====
// 0x179660 CallHook730FE8_179660(): the function at 0x730FE8 called with (0xE, 0); returns what it
// returns
#include "ps2x_decomp.h"
namespace fn_00179660 {
PS2X_DECOMP(0x179660, CallHook730FE8_179660, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = g.ld32(0x730FE8u);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0xE, 0});
    retVoid(ctx);
}
} // namespace fn_00179660

// ===== 0x179688 CallDoNothing_179688 (was 00179688_CallDoNothing_179688.cpp) =====
// 0x179688 CallDoNothing_179688(): DoNothing_1794C8 (0x1794C8)(1, 0xFFFF); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00179688 {
PS2X_DECOMP(0x179688, CallDoNothing_179688, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1794C8u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00179688

// ===== 0x1796A8 Construct_1796A8 (was 001796a8_Construct_1796A8.cpp) =====
// 0x1796A8 Construct_1796A8(obj): obj+0 = 1, the vtable +4 = 0x696F10, an empty list at +0x14 (vtable +0x20 =
// 0x696F30), sets the eleven static names 0x6BF880 ... 0x6BF8D0 (func_1FE690 (0x1FE690)(name, text, 0)), takes the
// refs 0x6F8910, 0x6F8880, 0x6F8908 and 0x701A90 into obj (Call1FECD8IfNot701A70 (0x1FF260)(obj, name, 0, 0x8000))
// and initialises the fields: +0x28 = +0x2C = 1, +0xC0 = +0xC4 = -1, the rest 0. v0 = obj.
#include "ps2x_decomp.h"
namespace fn_001796a8 {
PS2X_DECOMP(0x1796A8, Construct_1796A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    static const uint32_t kText[11] = {0x696D48u, 0x696D58u, 0x696D68u, 0x696D78u, 0x696D88u, 0x696D98u,
                                       0x696DB0u, 0x696DC8u, 0x696DE0u, 0x696DF8u, 0x696E08u};
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    g.st32(obj + 4, 0x696F10u);
    g.st32(obj + 0, 1);
    const uint32_t list = obj + 0x14;
    g.st32(list + 0xC, 0x696F30u);
    g.st32(obj + 0x14, 0);
    g.st32(list + 8, 0);
    g.st32(list + 4, 0);
    for (uint32_t k = 0; k < 11; ++k)
        call(rdram, ctx, runtime, 0x1FE690u, {0x6BF880u + 8 * k, kText[k], 0});
    for (const uint32_t name : {0x6F8910u, 0x6F8880u, 0x6F8908u, 0x701A90u})
        call(rdram, ctx, runtime, 0x1FF260u, {obj, name, 0, 0x8000});
    g.st32(obj + 0x2C, 1);
    g.st32(obj + 0x28, 1);
    g.st32(obj + 0xC4, 0xFFFFFFFFu);
    for (const uint32_t off : {0xCu, 0x10u, 0x8u, 0xC8u, 0xCCu})
        g.st32(obj + off, 0);
    g.st32(obj + 0xC0, 0xFFFFFFFFu);
    for (const uint32_t off : {0x7Cu, 0x24u, 0x30u, 0x34u, 0x38u})
        g.st32(obj + off, 0);
    setReg(ctx, 3, 0xFFFFFFFFu);
    ret(ctx, obj);
}
} // namespace fn_001796a8

// ===== 0x1798A8 Dtor_1798A8 (was 001798a8_Dtor_1798A8.cpp) =====
// 0x1798A8 Dtor_1798A8(obj, flags): sets the vtable obj+4 = 0x696F10, releases 0x6F8910, 0x6F8880, 0x6F8908 and
// 0x701A90 from obj (ReleaseRef (0x1FEC30)), clears the eleven static refs 0x6BF880..0x6BF8D0 (func_1FEB08
// (0x1FEB08)), stamps the list obj+0x14 with the vtable 0x696F30 and unlinks all its nodes (head +4, tail +8, count
// +0; node next +0, prev +4; nothing is deleted), then ends in Dtor_6A35D0 (0x1FF188)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_001798a8 {
PS2X_DECOMP(0x1798A8, Dtor_1798A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x30);
    g.st32(obj + 4, 0x696F10u);
    for (uint32_t ref : {0x6F8910u, 0x6F8880u, 0x6F8908u, 0x701A90u})
        call(rdram, ctx, runtime, 0x1FEC30u, {obj, ref});
    for (uint32_t k = 0; k < 11; ++k)
        call(rdram, ctx, runtime, 0x1FEB08u, {0x6BF880u + k * 8});
    const uint32_t list = obj + 0x14;
    const uint32_t head = g.ld32(list + 4);
    g.st32(list + 0xC, 0x696F30u);
    if (head != 0)
    {
        uint32_t node;
        while ((node = g.ld32(list + 4)) != 0)
        {
            const uint32_t prev = g.ld32(node + 4), next = g.ld32(node);
            if (prev == 0)
                g.st32(list + 4, next);
            else
                g.st32(prev, next);
            const uint32_t after = g.ld32(node), before = g.ld32(node + 4);
            if (after == 0)
                g.st32(list + 8, before);
            else
                g.st32(after + 4, before);
            g.st32(list, g.ld32(list) - 1);
        }
    }
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FF188u);
    retVoid(ctx);
}
} // namespace fn_001798a8

// ===== 0x179A18 HandleMessage_179A18 (was 00179a18_HandleMessage_179A18.cpp) =====
// 0x179A18 HandleMessage_179A18(obj, msg): msg = {id, data}. The id at 0x6F8910 renders: with +0x28 set
// func_179C80 (0x179C80)(obj, data), otherwise one camera update of data->+0xC (RwCameraBeginUpdate 0x224E88,
// func_1D8340 0x1D8340, RwCameraEndUpdate 0x224E68); then the countdown +0x30 goes down by 1, or at 0 copies +0x2C
// into +0x28. The id at 0x6F8880 steps the nodes (ForEachNodeB4Float (0x17B050)(obj) with data->+8 as f12), the id
// at 0x6F8908 calls func_179DA0 (0x179DA0)(obj), and the id at 0x701A90 removes the item data->+8
// (RemoveItem_178D98 (0x178D98)(it, data->+4)).
#include "ps2x_decomp.h"
namespace fn_00179a18 {
PS2X_DECOMP(0x179A18, HandleMessage_179A18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t data = g.ld32(msg + 4); // read once, before anything runs
    setReg(ctx, 5, 0x700000u);
    if (g.ld32(msg) == g.ld32(0x6F8910u))
    {
        if (g.ld32(obj + 0x28) != 0)
            call(rdram, ctx, runtime, 0x179C80u, {obj, data});
        else if (call(rdram, ctx, runtime, 0x224E88u, {g.ld32(data + 0xC)}) != 0)
        {
            call(rdram, ctx, runtime, 0x1D8340u);
            call(rdram, ctx, runtime, 0x224E68u, {g.ld32(data + 0xC)});
        }
        if (const uint32_t countdown = g.ld32(obj + 0x30); countdown != 0)
            g.st32(obj + 0x30, countdown - 1);
        else
            g.st32(obj + 0x28, g.ld32(obj + 0x2C));
    }
    if (g.ld32(msg) == g.ld32(0x6F8880u))
    {
        ctx->f[12] = g.ldf(data + 8);
        call(rdram, ctx, runtime, 0x17B050u, {obj});
    }
    if (g.ld32(msg) == g.ld32(0x6F8908u))
        call(rdram, ctx, runtime, 0x179DA0u, {obj});
    setReg(ctx, 2, 0x700000u);
    if (g.ld32(msg) != g.ld32(0x701A90u))
        return retVoid(ctx);
    const uint32_t now = g.ld32(msg + 4);
    setReg(ctx, 2, now);
    if (const uint32_t item = g.ld32(now + 8); item != 0)
        call(rdram, ctx, runtime, 0x178D98u, {item, g.ld32(now + 4)});
    retVoid(ctx);
}
} // namespace fn_00179a18

// ===== 0x179B20 FindOrAdd_179B20 (was 00179b20_FindOrAdd_179B20.cpp) =====
// 0x179B20 FindOrAdd_179B20(owner, key, name, name2, a, b): returns the entry of owner's list (head +0x18, tail
// +0x1C, count +0x14; entry {next, prev, key, name, name2, a, b}) whose key matches and whose name matches too
// (no name asked, no name kept, or the compare function at 0x7310B0 says 0). Otherwise allocates a new 0x1C-byte
// entry (0x2023C0 (0x1C, 2)), fills it (copies of the names by DuplicateString (0x206D58)), appends it, counts it and
// calls SetGlobal338B30_192468 (0x192468)(0). v0 = the entry.
#include "ps2x_decomp.h"
namespace fn_00179b20 {
PS2X_DECOMP(0x179B20, FindOrAdd_179B20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), a = arg(ctx, 4), b = arg(ctx, 5);
    const uint64_t key = reg64(ctx, 5), name = reg64(ctx, 6), name2 = reg64(ctx, 7);
    const Frame frame(ctx, 0x90);
    constexpr uint32_t kCompare = 0x73108Cu + 0x24;
    auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    for (uint32_t entry = g.ld32(owner + 0x18); entry != 0; entry = g.ld32(entry))
    {
        if (sx(g.ld32(entry + 8)) != key)
            continue;
        bool same = true;
        if (name != 0)
        {
            const uint32_t kept = g.ld32(entry + 0xC);
            if (kept != 0)
            {
                setReg64(ctx, 4, name);
                setReg(ctx, 5, kept);
                same = call(rdram, ctx, runtime, g.ld32(kCompare)) == 0;
            }
        }
        if (same)
            return ret(ctx, entry);
    }
    const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x1C, 2});
    g.st32(entry + 8, static_cast<uint32_t>(key));
    g.st32(entry, 0);
    g.st32(entry + 4, 0);
    setReg64(ctx, 4, name);
    setReg(ctx, 5, 0);
    g.st32(entry + 0xC, call(rdram, ctx, runtime, 0x206D58u));
    setReg64(ctx, 4, name2);
    setReg(ctx, 5, 0);
    g.st32(entry + 0x10, call(rdram, ctx, runtime, 0x206D58u));
    g.st32(entry + 0x14, a);
    g.st32(entry + 0x18, b);
    const uint32_t tail = g.ld32(owner + 0x1C);
    g.st32(entry, 0);
    g.st32(entry + 4, tail);
    if (g.ld32(owner + 0x1C) != 0)
        g.st32(g.ld32(owner + 0x1C), entry);
    if (g.ld32(owner + 0x18) == 0)
        g.st32(owner + 0x18, entry);
    g.st32(owner + 0x1C, entry);
    g.st32(owner + 0x14, g.ld32(owner + 0x14) + 1);
    call(rdram, ctx, runtime, 0x192468u, {0});
    ret(ctx, entry);
}
} // namespace fn_00179b20

// ===== 0x179C80 RenderAll_179C80 (was 00179c80_RenderAll_179C80.cpp) =====
// 0x179C80 RenderAll_179C80(obj, camera): SetGlobal338850To1 (0x17D120), then for each node of the list obj->+0xC
// (next +0xB4, read first) that BeginCameraAt_178AC8 (0x178AC8)(node, camera) accepts: func_1D8340 (0x1D8340), the
// pass for its mode +0xC0 (jump table 0x696E20: 0 RenderWithFog_1794D0 (0x1794D0)(node, camera), 2 / 5 func_178FF0
// (0x178FF0)(node, camera), 3 / 4 func_1792E8 (0x1792E8)(node, camera, 1 / 0), others nothing), func_1D8340,
// RenderPass_179558 (0x179558)(node, camera), UpdateAll_146880 (0x146880)(camera), func_1E43B0 (0x1E43B0)(camera),
// func_1D8340 and ReleaseFlagC_178B50 (0x178B50)(node, camera).
#include "ps2x_decomp.h"
namespace fn_00179c80 {
PS2X_DECOMP(0x179C80, RenderAll_179C80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), camera = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x17D120u);
    for (uint32_t node = g.ld32(obj + 0xC); node != 0;)
    {
        const uint32_t next = g.ld32(node + 0xB4);
        if (call(rdram, ctx, runtime, 0x178AC8u, {node, camera}) != 0)
        {
            call(rdram, ctx, runtime, 0x1D8340u);
            const uint32_t mode = g.ld32(node + 0xC0);
            setReg(ctx, 3, mode);
            setReg(ctx, 2, 0x690000u);
            if (mode < 6)
            {
                setReg(ctx, 2, 0x696E20u);
                setReg(ctx, 3, 0x696E20u + mode * 4);
                setReg(ctx, 4, g.ld32(0x696E20u + mode * 4)); // the jr target, still in a0
            }
            switch (mode)
            {
            case 0: call(rdram, ctx, runtime, 0x1794D0u, {node, camera}); break;
            case 2:
            case 5: call(rdram, ctx, runtime, 0x178FF0u, {node, camera}); break;
            case 3: call(rdram, ctx, runtime, 0x1792E8u, {node, camera, 1}); break;
            case 4: call(rdram, ctx, runtime, 0x1792E8u, {node, camera, 0}); break;
            default: break;
            }
            call(rdram, ctx, runtime, 0x1D8340u);
            call(rdram, ctx, runtime, 0x179558u, {node, camera});
            call(rdram, ctx, runtime, 0x146880u, {camera});
            call(rdram, ctx, runtime, 0x1E43B0u, {camera});
            call(rdram, ctx, runtime, 0x1D8340u);
            call(rdram, ctx, runtime, 0x178B50u, {node, camera});
        }
        node = next;
    }
    retVoid(ctx);
}
} // namespace fn_00179c80

// ===== 0x179DA0 RunCommands_179DA0 (was 00179da0_RunCommands_179DA0.cpp) =====
// 0x179DA0 RunCommands_179DA0(obj): runs the queued commands in the list at obj+0x14 (count, head, tail; nodes {next,
// prev, kind, +0xC / +0x10 buffers}) by kind (jump table 0x696E40): 0 func_17AA98, 1 PlayCue_17B3D8, 2
// CallStrncpyThenDoNothingWithFrame_17B488, 3 HandleMessage_17B4C8, 4 ResetFieldC_17B550, 5 StopChain_17B320, 6
// Unload_17A940, 8 SpawnFromMessage_17B580, 9 func_17B5F0, 10 Call1EFF88ReturnTrue_17B7C0, 11 ShutDownSystems_17B6C0,
// 12 StartFade_17A6F8, 13 Start_17A7E8, 14 ResetScene_17B700, 15 StepFade_17B7E0, 16 StopGlobalSound_17B888, 17
// CallReturn1_17B8D0 (obj, node); kind 7 and others count as not done. A done command is unlinked and deleted with its
// buffers (OperatorDelete (0x2022E0)); the first one not done stops the run. When the queue ends up empty it calls
// SetGlobal338B30_192468 (0x192468)(1) and returns its answer, else returns the count (0 for an empty queue).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_00179da0 {
PS2X_DECOMP(0x179DA0, RunCommands_179DA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    static const uint32_t kRun[18] = {0x17AA98u, 0x17B3D8u, 0x17B488u, 0x17B4C8u, 0x17B550u, 0x17B320u,
                                      0x17A940u, 0,         0x17B580u, 0x17B5F0u, 0x17B7C0u, 0x17B6C0u,
                                      0x17A6F8u, 0x17A7E8u, 0x17B700u, 0x17B7E0u, 0x17B888u, 0x17B8D0u};
    const uint32_t list = obj + 0x14;
    if (g.ld32(list) == 0)
        return ret(ctx, 0);
    uint32_t node = g.ld32(list + 4);
    while (node != 0)
    {
        const uint32_t next = g.ld32(node);
        const uint32_t kind = g.ld32(node + 8);
        const bool done = kind < 18 && kRun[kind] != 0 && call(rdram, ctx, runtime, kRun[kind], {obj, node}) != 0;
        if (!done)
            break;
        // unlink the node
        const uint32_t prev = g.ld32(node + 4);
        g.st32(prev == 0 ? list + 4 : prev, g.ld32(node));
        const uint32_t next2 = g.ld32(node);
        g.st32(next2 == 0 ? list + 8 : next2 + 4, g.ld32(node + 4));
        g.st32(list, g.ld32(list) - 1);
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(node + 0xC)});
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(node + 0x10)});
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        node = next;
    }
    const uint32_t count = g.ld32(list);
    if (count != 0)
        return ret(ctx, count);
    (static_cast<void>(call(rdram, ctx, runtime, 0x192468u, {1})), retVoid(ctx));
}
} // namespace fn_00179da0

// ===== 0x179FF8 Setup_179FF8 (was 00179ff8_Setup_179FF8.cpp) =====
// 0x179FF8 Setup_179FF8(obj, name, arg, flag, desc, start, pair): fills a command list (obj+0x14: count, head +4,
// tail +8; entries {next, prev, kind +8, name +0xC, name2 +0x10, a +0x14, b +0x18}). Releases the ref 0x6CBDD8
// when live (NotifyAndRelease), keeps desc+0x10 at obj+0x34 (and calls 0x10D908(0x3382F0's word, 0, 1, 1) when it
// is set) and sets obj+0xC4 = -1. If a kind 8 entry with the same name (no name, no kept name, or the compare
// hook 0x7310B0 says 0) is already there, returns 0. Otherwise it adds the start entry (AddEntry_17B168), a kind 0xC
// entry (a = 2), a kind 0xD entry with the pair's two names (a = 4, when the pair has a first name), kinds 5, 6, 0xB
// (with the flag) and, for a name, either kind 0xB "..." (0x696E88, with the flag) or kind 9 with the name of
// obj+0xC (GetField8Then4) when it differs, then kinds 1, 2 (name, that name), 3 and 8 (name, arg). With a pair it
// adds a kind 0xC entry (b = 1); then kind 0x10, then kind 0xB (0x696E98), a kind 0x11 entry, desc (AddEntry_17B168)
// and kind 0xA. Returns the kind 8 entry (0 without a name).
// The callees hash every argument register, so the registers the game leaves set are mirrored.
#include "ps2x_decomp.h"
namespace fn_00179ff8 {
PS2X_DECOMP(0x179FF8, Setup_179FF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1), start = arg(ctx, 5), pair = arg(ctx, 6);
    const Frame frame(ctx, 0xC0);
    const uint32_t box = frame.at(0), spill = frame.at(0x10);
    g.st32(spill, arg(ctx, 2));
    g.st32(spill + 4, arg(ctx, 3));
    g.st32(spill + 8, arg(ctx, 4));
    const auto argWord = [&]() { return g.ld32(spill); };
    const auto flag = [&]() { return g.ld32(spill + 4); };
    const auto desc = [&]() { return g.ld32(spill + 8); };
    const uint32_t list = obj + 0x14;
    const auto findOrAdd = [&](uint32_t key, uint32_t name1, uint32_t name2) {
        return call(rdram, ctx, runtime, 0x179B20u, {obj, key, name1, name2, 0, 0}); // FindOrAdd_179B20
    };
    // a new entry (0x2023C0(0x1C, 2)) at the tail of the list; `bFirst` is the store order of a / b
    const auto addEntry = [&](uint32_t kind, uint32_t name1, uint32_t name2, uint32_t a, uint32_t b, bool bFirst) {
        const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x1C, 2});
        g.st32(entry + 8, kind);
        g.st32(entry, 0);
        g.st32(entry + 4, 0);
        g.st32(entry + 0xC, call(rdram, ctx, runtime, 0x206D58u, {name1, 0})); // DuplicateString
        const uint32_t copy = call(rdram, ctx, runtime, 0x206D58u, {name2, 0});
        const uint32_t tail = g.ld32(list + 8);
        g.st32(entry + 0x10, copy);
        if (bFirst)
        {
            g.st32(entry + 0x18, b);
            g.st32(entry + 0x14, a);
        }
        else
        {
            g.st32(entry + 0x14, a);
            g.st32(entry + 0x18, b);
        }
        g.st32(entry + 4, tail);
        g.st32(entry, 0);
        if (tail != 0)
            g.st32(tail, entry);
        if (g.ld32(list + 4) == 0)
            g.st32(list + 4, entry);
        g.st32(list + 8, entry);
        g.st32(list, g.ld32(list) + 1);
        call(rdram, ctx, runtime, 0x192468u, {0}); // SetGlobal338B30_192468
    };

    const uint32_t ref = g.ld32(0x6CBDD8u);
    setReg(ctx, 11, ref); // t3, seen by the callees
    if (ref != g.ld32(0x701A70u) && g.ld32(ref) != 0)
    {
        g.st32(box, ref);
        g.st32(box + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {box}); // NotifyAndRelease
    }
    const uint32_t sound = g.ld32(desc() + 0x10);
    g.st32(obj + 0x34, sound);
    if (sound != 0)
        call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), 0, 1, 1});
    g.st32(obj + 0xC4, ~0u);
    uint32_t result = 0;

    for (uint32_t entry = g.ld32(list + 4); entry != 0; entry = g.ld32(entry))
    {
        if (g.ld32(entry + 8) != 8)
            continue;
        bool same = name == 0 || g.ld32(entry + 0xC) == 0;
        if (!same)
            same = call(rdram, ctx, runtime, g.ld32(0x7310B0u), {name, g.ld32(entry + 0xC)}) == 0;
        if (same)
            return ret(ctx, 0);
    }

    call(rdram, ctx, runtime, 0x17B168u, {obj, start}); // AddEntry_17B168
    addEntry(0xC, 0, 0, 2, 0, false);
    if (pair != 0)
        if (const uint32_t first = g.ld32(pair); first != 0)
        {
            const uint32_t second = g.ld32(pair + 4);
            addEntry(0xD, first, second, 4, 0, false);
        }
    findOrAdd(5, 0, 0);
    findOrAdd(6, 0, 0);
    if (flag() != 0)
        findOrAdd(0xB, 0, 0);
    if (name != 0)
    {
        uint32_t other = 0;
        if (flag() != 0)
            findOrAdd(0xB, 0x696E88u, 0);
        else if (const uint32_t owner = g.ld32(obj + 0xC); owner != 0)
        {
            other = call(rdram, ctx, runtime, 0x178960u, {owner}); // GetField8Then4
            if (call(rdram, ctx, runtime, 0x31287Cu, {name, other}) != 0) // strcmp
                findOrAdd(9, other, 0);
        }
        findOrAdd(1, name, other);
        findOrAdd(2, name, other);
        findOrAdd(3, name, argWord());
        result = findOrAdd(8, name, argWord());
    }
    if (pair != 0 && g.ld32(pair) != 0)
        addEntry(0xC, 0, 0, 0, 1, true);
    findOrAdd(0x10, 0, 0);
    findOrAdd(0xB, 0x696E98u, 0);
    addEntry(0x11, 0, 0, 0, 0, false);
    call(rdram, ctx, runtime, 0x17B168u, {obj, desc()}); // AddEntry_17B168
    findOrAdd(0xA, 0, 0);
    ret(ctx, result);
}
} // namespace fn_00179ff8

// ===== 0x17A538 Reset_17A538 (was 0017a538_Reset_17A538.cpp) =====
// 0x17A538 Reset_17A538(obj, value): Get_180F38 (0x180F38), clears the state's (the word 0x339168) +0x248 and, when
// there is a state, resets it (func_1AFB78 (0x1AFB78)(state, 0, 0), +0x240 = +0x244 = 0). Clears obj+0x34, then
// FindOrAdd_179B20 (0x179B20)(obj, id, 0, 0, 0, 0) for ids 12, 5, 6, 11, 14 (with value as the third argument) and
// 13, appends a new 0x1C-byte entry {next, prev, 13, DuplicateString (0x206D58)(0, 0) twice, 2, 0} (func_2023C0
// (0x2023C0)(0x1C, 2)) to the list obj+0x14 {count, head, tail}, calls SetGlobal338B30_192468 (0x192468)(0) and
// ends with FindOrAdd_179B20(obj, 10, 0, 0, 0, 0). v0 = its result.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_0017a538 {
PS2X_DECOMP(0x17A538, Reset_17A538, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x180F38u);
    g.st32(g.ld32(0x339168u) + 0x248, 0);
    const uint32_t state = g.ld32(0x339168u);
    if (state != 0)
    {
        call(rdram, ctx, runtime, 0x1AFB78u, {state, 0, 0});
        g.st32(state + 0x240, 0);
        g.st32(state + 0x244, 0);
    }
    g.st32(obj + 0x34, 0);
    for (const uint32_t id : {12u, 5u, 6u, 11u})
        call(rdram, ctx, runtime, 0x179B20u, {obj, id, 0, 0, 0, 0});
    call(rdram, ctx, runtime, 0x179B20u, {obj, 14, value, 0, 0, 0});
    call(rdram, ctx, runtime, 0x179B20u, {obj, 13, 0, 0, 0, 0});
    const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x1C, 2});
    g.st32(entry + 8, 13);
    g.st32(entry + 0, 0);
    g.st32(entry + 4, 0);
    g.st32(entry + 0xC, call(rdram, ctx, runtime, 0x206D58u, {0, 0}));
    g.st32(entry + 0x10, call(rdram, ctx, runtime, 0x206D58u, {0, 0}));
    const uint32_t list = obj + 0x14;
    g.st32(entry + 0x14, 2);
    g.st32(entry + 0x18, 0);
    const uint32_t tail = g.ld32(list + 8);
    g.st32(entry + 0, 0);
    g.st32(entry + 4, tail);
    const uint32_t last = g.ld32(list + 8);
    if (last != 0)
        g.st32(last + 0, entry);
    if (g.ld32(list + 4) == 0)
        g.st32(list + 4, entry);
    g.st32(list + 8, entry);
    g.st32(obj + 0x14, g.ld32(obj + 0x14) + 1);
    call(rdram, ctx, runtime, 0x192468u, {0});
    (static_cast<void>(call(rdram, ctx, runtime, 0x179B20u, {obj, 10, 0, 0, 0, 0})), retVoid(ctx));
}
} // namespace fn_0017a538

// ===== 0x17A6F8 StartFade_17A6F8 (was 0017a6f8_StartFade_17A6F8.cpp) =====
// 0x17A6F8 StartFade_17A6F8(obj, src): unless a fade is already running (HasNonZero10_6B4120 (0x1EF8E0)(), only asked
// when obj->+0x24 is 0; then returns 0), starts the fade of the kind src->+0x14 on the fader at 0x6B4120 at the speed
// 1 / (float)src->+0x18 (f12): kind 0 func_1EFC50 (0x1EFC50)(fader, 1, 1, 1, 0), kind 1 the same with 0, kind 3 with
// 2, kinds 2 and 4 ResetState1C (0x1EFC08)(fader). Returns 1.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0017a6f8 {
PS2X_DECOMP(0x17A6F8, StartFade_17A6F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), src = arg(ctx, 1);
    const Frame frame(ctx, 0x20);
    if (g.ld32(obj + 0x24) == 0)
    {
        call(rdram, ctx, runtime, 0x1EF8E0u);
        if (reg64(ctx, 2) != 0)
            return ret(ctx, 0u);
    }
    ctx->f[0] = cvtsw(static_cast<int32_t>(g.ld32(src + 0x18)));
    const uint32_t kind = g.ld32(src + 0x14);
    ctx->f[1] = 1.0f;
    ctx->f[12] = div_s(1.0f, ctx->f[0]);
    if (kind >= 5)
        return ret(ctx, 1u);
    const uint32_t fader = g.ld32(0x6B4120u);
    if (kind == 2 || kind == 4)
        call(rdram, ctx, runtime, 0x1EFC08u, {fader});
    else
        call(rdram, ctx, runtime, 0x1EFC50u, {fader, kind == 0 ? 1u : kind == 1 ? 0u : 2u, 1, 1, 0});
    ret(ctx, 1u);
}
} // namespace fn_0017a6f8

// ===== 0x17A7E8 Start_17A7E8 (was 0017a7e8_Start_17A7E8.cpp) =====
// 0x17A7E8 Start_17A7E8(obj, info): v0 = 0 while obj+0x24 is clear and HasNonZero10_6B4120 (0x1EF8E0) says
// something is busy. Unless IsOne1C (0x1EFC20)(the word 0x6B4120) or obj+0x34 is clear, releases the ref 0x6CBD10
// when live (NotifyAndRelease (0x1FF460)({ref, 0})) and, when the box's second word stays 0, clears obj+0x38 and
// returns 0. Then by info+0x14 (jump table 0x696EE0): 0 / 1 func_1EFD78 (0x1EFD78)(0x6B4120's word, 0, 1, 0;
// f12 = 1.0 / info+0x18 as a float), 2-4 ResetSend6BF8C0 (0x1EFB90)(0x6B4120's word); clears obj+0x34, sets
// obj+0x38 and returns 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0017a7e8 {
PS2X_DECOMP(0x17A7E8, Start_17A7E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), info = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    if (g.ld32(obj + 0x24) == 0 && call(rdram, ctx, runtime, 0x1EF8E0u) != 0)
        return ret(ctx, 0u);
    const float rate = cvtsw(g.ld32(info + 0x18));
    const float scale = div_s(1.0f, rate);
    constexpr uint32_t kSender = 0x6B4120u;
    uint32_t started = 1;
    if (call(rdram, ctx, runtime, 0x1EFC20u, {g.ld32(kSender)}) == 0 && g.ld32(obj + 0x34) != 0)
    {
        const uint32_t box = frame.at(0), ref = g.ld32(0x6CBD10u);
        g.st32(box, ref);
        g.st32(box + 4, 0);
        if (ref != g.ld32(0x701A70u) && g.ld32(ref) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {box});
        started = g.ld32(box + 4) != 0 ? 1u : 0u;
        if (started == 0)
        {
            g.st32(obj + 0x38, 0);
            return ret(ctx, 0u);
        }
    }
    switch (g.ld32(info + 0x14))
    {
    case 0:
    case 1:
        ctx->f[12] = scale;
        call(rdram, ctx, runtime, 0x1EFD78u, {g.ld32(kSender), 0, 1, 0});
        break;
    case 2:
    case 3:
    case 4: call(rdram, ctx, runtime, 0x1EFB90u, {g.ld32(kSender)}); break;
    default: break;
    }
    g.st32(obj + 0x34, 0);
    g.st32(obj + 0x38, 1);
    ret(ctx, started);
}
} // namespace fn_0017a7e8

// ===== 0x17A940 Unload_17A940 (was 0017a940_Unload_17A940.cpp) =====
// 0x17A940 Unload_17A940(obj): v0 = 1 at once when obj+0xC holds no objects; v0 = 0 when obj+0x24 is clear and
// HasNonZero10_6B4120 (0x1EF8E0) says something is still busy. Otherwise releases the ref 0x6CBCD8 when live
// (NotifyAndRelease (0x1FF460)({ref, 0})), then for each object of the chain obj+0xC (linked by +0xB4) calls
// Shutdown_178970 (0x178970) and, when it has a block (+8), func_203758 (0x203758)(block), deletes block+4, stamps
// the block's list (block+0xC) with the vtable 0x696A48, unlinks and deletes every node of that list (head +4,
// tail +8, count +0; node next +4, prev +8) and deletes the block. v0 = 1.
#include "ps2x_decomp.h"
namespace fn_0017a940 {
PS2X_DECOMP(0x17A940, Unload_17A940, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    if (g.ld32(obj + 0xC) == 0)
        return ret(ctx, 1u);
    if (g.ld32(obj + 0x24) == 0 && call(rdram, ctx, runtime, 0x1EF8E0u) != 0)
        return ret(ctx, 0u);
    const uint32_t ref = g.ld32(0x6CBCD8u);
    if (ref != g.ld32(0x701A70u) && g.ld32(ref) != 0)
    {
        const uint32_t box = frame.at(0);
        g.st32(box, ref);
        g.st32(box + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {box});
    }
    constexpr uint32_t kListVtable = 0x696A48u;
    for (uint32_t item = g.ld32(obj + 0xC); item != 0;)
    {
        const uint32_t next = g.ld32(item + 0xB4);
        call(rdram, ctx, runtime, 0x178970u, {item});
        const uint32_t block = g.ld32(item + 8);
        if (block != 0)
        {
            const uint32_t list = block + 0xC;
            call(rdram, ctx, runtime, 0x203758u, {block});
            call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(block + 4)});
            const uint32_t head = g.ld32(list + 4);
            g.st32(list + 0xC, kListVtable);
            if (head != 0)
            {
                uint32_t node;
                while ((node = g.ld32(list + 4)) != 0)
                {
                    const uint32_t nodeNext = g.ld32(node + 4), nodePrev = g.ld32(node + 8);
                    if (nodePrev == 0)
                        g.st32(list + 4, nodeNext);
                    else
                        g.st32(nodePrev + 4, nodeNext);
                    const uint32_t after = g.ld32(node + 4), before = g.ld32(node + 8);
                    if (after == 0)
                        g.st32(list + 8, before);
                    else
                        g.st32(after + 8, before);
                    call(rdram, ctx, runtime, 0x2022E0u, {node});
                    g.st32(list, g.ld32(list) - 1);
                }
            }
            call(rdram, ctx, runtime, 0x2022E0u, {block});
        }
        item = next;
    }
    ret(ctx, 1u);
}
} // namespace fn_0017a940

// ===== 0x17AA98 SwapNamedLists_17AA98 (was 0017aa98_SwapNamedLists_17AA98.cpp) =====
// 0x17AA98 SwapNamedLists(owner, names): unless owner+0x24 is 0 and HasNonZero10_6B4120 says something is still
// busy (then it answers 0), the two holders at owner+0xC8 are compared with the two names at names+0xC: a holder
// whose name (its +4) differs from a given name, or that has no name to keep, is destroyed (DestroyHolder_203758,
// its buffer freed, its list (count +0xC, head +0x10, tail +0x14, vtable 0x696A48 at +0x18) unlinked node by node
// and freed, the holder freed) and its slot cleared. After 0x2012A0, every named slot that is empty is opened again
// (Call2052A8With1 0x206030 (name, 0)) and counted (IncCountChain20 0x204970). Answers 1.
#include "ps2x_decomp.h"
namespace fn_0017aa98 {
PS2X_DECOMP(0x17AA98, SwapNamedLists, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), names = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const auto saveArea = [&](int r) { return frame.at(r == 31 ? 0u : 0x80u - static_cast<uint32_t>(r - 16) * 0x10u); };
    for (int r = 16; r <= 23; ++r)
        std::memcpy(mem(rdram, saveArea(r)), &ctx->r[r], 16);
    std::memcpy(mem(rdram, saveArea(31)), &ctx->r[31], 8);
    const auto finish = [&](uint32_t v0) {
        for (int r = 16; r <= 23; ++r)
            std::memcpy(&ctx->r[r], mem(rdram, saveArea(r)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, saveArea(31)), 8);
        ret(ctx, v0);
    };
    constexpr uint32_t kDelete = 0x2022E0u;
    const auto callWith = [&](uint32_t fn, uint32_t a0) {
        setReg64(ctx, 4, sext(a0));
        call(rdram, ctx, runtime, fn, {});
        return static_cast<uint32_t>(reg64(ctx, 2));
    };

    if (g.ld32(owner + 0x24u) == 0)
    {
        call(rdram, ctx, runtime, 0x1EF8E0u, {}); // HasNonZero10_6B4120
        if (static_cast<uint32_t>(reg64(ctx, 2)) != 0)
            return finish(0u);
    }

    const uint32_t slots = owner + 0xC8u, wanted = names + 0xCu;
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t slot = slots + i * 4u;
        const uint32_t current = g.ld32(slot);
        if (current == 0)
            continue;
        const uint32_t name = g.ld32(wanted + i * 4u);
        if (name != 0)
        {
            setReg64(ctx, 5, sext(name));
            if (callWith(0x31287Cu, g.ld32(current + 4u)) == 0) // strcmp: the same, keep it
                continue;
        }
        const uint32_t holder = g.ld32(slot);
        if (holder != 0)
        {
            callWith(0x203758u, holder); // DestroyHolder_203758
            const uint32_t list = holder + 0xCu;
            callWith(kDelete, g.ld32(holder + 4u));
            const uint32_t head = g.ld32(list + 4u);
            g.st32(list + 0xCu, 0x696A48u);
            if (head != 0)
            {
                uint32_t node = g.ld32(list + 4u);
                for (;;)
                {
                    if (node == 0) // the branch-likely: exits unless the head is back
                    {
                        if (g.ld32(list + 4u) == 0)
                            break;
                        node = g.ld32(list + 4u);
                        continue;
                    }
                    const uint32_t prev = g.ld32(node + 8u), next = g.ld32(node + 4u);
                    g.st32(prev != 0 ? prev + 4u : list + 4u, next);
                    const uint32_t next2 = g.ld32(node + 4u), prev2 = g.ld32(node + 8u);
                    g.st32(next2 != 0 ? next2 + 8u : list + 8u, prev2);
                    callWith(kDelete, node);
                    g.st32(list, g.ld32(list) - 1u);
                    if (g.ld32(list + 4u) == 0)
                        break;
                    node = g.ld32(list + 4u);
                }
            }
            callWith(kDelete, holder);
        }
        g.st32(slots + i * 4u, 0u);
    }

    call(rdram, ctx, runtime, 0x2012A0u, {});
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t name = g.ld32(wanted + i * 4u);
        if (name == 0 || g.ld32(slots + i * 4u) != 0)
            continue;
        setReg(ctx, 5, 0u);
        const uint32_t opened = callWith(0x206030u, name); // Call2052A8With1
        g.st32(slots + i * 4u, opened);
        callWith(0x204970u, opened); // IncCountChain20
    }
    finish(1u);
}
} // namespace fn_0017aa98

// ===== 0x17AC68 RayHitDistance (was 0017ac68_RayHitDistance.cpp) =====
// 0x17AC68 RayHitDistance(who, from, dir, len f12): with a who and its GetField80 (0x178E58) set, casts
// from .. from + dir * len (0x218558(that, from, &end, &hit), on the stack); returns in f0 the distance to the hit
// when there is one (len when the hit is at from itself or there is none), 0.0 without a who or field (v0 as the
// last call left it, or the bits of the offset's z after a hit)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0017ac68 {
PS2X_DECOMP(0x17AC68, RayHitDistance, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t fromWhole = reg64(ctx, 5);
    const uint32_t from = arg(ctx, 1), dir = arg(ctx, 2);
    const float len = farg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    if (reg64(ctx, 4) == 0)
    {
        ctx->f[0] = 0.0f;
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x178E58u);
    const uint64_t field = reg64(ctx, 2);
    if (field == 0)
    {
        ctx->f[0] = 0.0f;
        retVoid(ctx);
        return;
    }
    const uint32_t step = frame.at(0x40), end = frame.at(0x30), hit = frame.at(0);
    {
        const float z = FPU_MUL_S(g.ldf(dir + 8), len), x = FPU_MUL_S(g.ldf(dir + 0), len), y = FPU_MUL_S(g.ldf(dir + 4), len);
        g.stf(step + 0, x);
        g.stf(step + 4, y);
        g.stf(step + 8, z);
    }
    g.stf(end + 0, FPU_ADD_S(g.ldf(from + 0), g.ldf(step + 0)));
    g.stf(end + 4, FPU_ADD_S(g.ldf(from + 4), g.ldf(step + 4)));
    g.stf(end + 8, FPU_ADD_S(g.ldf(from + 8), g.ldf(step + 8)));
    setReg64(ctx, 4, field);
    setReg64(ctx, 5, fromWhole);
    setReg(ctx, 6, end);
    setReg(ctx, 7, hit);
    call(rdram, ctx, runtime, 0x218558u);
    ctx->f[0] = len;
    if (reg64(ctx, 2) == 0)
    {
        retVoid(ctx);
        return;
    }
    const float fz = g.ldf(from + 8), fx = g.ldf(from + 0), fy = g.ldf(from + 4);
    const float dx = FPU_SUB_S(g.ldf(hit + 0), fx), dy = FPU_SUB_S(g.ldf(hit + 4), fy), dz = FPU_SUB_S(g.ldf(hit + 8), fz);
    const float d2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
    setReg(ctx, 2, asBits(dz)); // the game's last copy of the offset leaves its z in v0
    if (setCC(ctx, FPU_C_LT_S(0.0f, d2)))
        ctx->f[0] = FPU_SQRT_S(d2);
    retVoid(ctx);
}
} // namespace fn_0017ac68

// ===== 0x17AE08 StaticRefs_17AE08 (was 0017ae08_StaticRefs_17AE08.cpp) =====
// 0x17AE08 StaticRefs_17AE08(init, key): the static-ref helper for key 0xFFFF (any other key: v0 = 0xFFFF). With
// init set it clears the eleven refs 0x6BF880..0x6BF8D0 (ClearRef (0x1FEF98)); with init 0 it destroys them from
// the last (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)).
#include "ps2x_decomp.h"
namespace fn_0017ae08 {
PS2X_DECOMP(0x17AE08, StaticRefs_17AE08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    if (reg64(ctx, 5) != 0xFFFFu)
        return ret(ctx, 0xFFFFu);
    constexpr uint32_t kRefs = 0x6BF880u, kCount = 11;
    if (reg64(ctx, 4) != 0)
        for (uint32_t k = 0; k < kCount; ++k)
            call(rdram, ctx, runtime, 0x1FEF98u, {kRefs + k * 8});
    else
        for (uint32_t k = kCount; k-- > 0;)
            call(rdram, ctx, runtime, 0x1FEFB0u, {kRefs + k * 8, 2});
    retVoid(ctx);
}
} // namespace fn_0017ae08

// ===== 0x17AF70 CreateSingleton_17AF70 (was 0017af70_CreateSingleton_17AF70.cpp) =====
// 0x17AF70 CreateSingleton_17AF70(): allocates 0xD0 bytes (func_2023C0 (0x2023C0)(0xD0, 2)),
// constructs it (func_1796A8 (0x1796A8)) and keeps it in the word at 0x33870C; returns it
#include "ps2x_decomp.h"
namespace fn_0017af70 {
PS2X_DECOMP(0x17AF70, CreateSingleton_17AF70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xD0, 2});
    const uint32_t made = call(rdram, ctx, runtime, 0x1796A8u, {memory});
    g.st32(0x33870Cu, made);
    retVoid(ctx);
}
} // namespace fn_0017af70

// ===== 0x17AFA8 ClearList_17AFA8 (was 0017afa8_ClearList_17AFA8.cpp) =====
// 0x17AFA8 ClearList_17AFA8(list, flags): the destructor of a linked list {+0 count, +4 head, +8 tail,
// +0xC vtable} that does not own its nodes: sets the vtable to 0x696F30, then takes each node off the front (node +0
// next,
// +4 previous) and counts it off; when flags bit 0 is set the list itself is freed (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0017afa8 {
PS2X_DECOMP(0x17AFA8, ClearList_17AFA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(list + 0xC, 0x696F30u);
    while (const uint32_t node = g.ld32(list + 4))
    {
        // unlink it
        const uint32_t next = g.ld32(node), prev = g.ld32(node + 4);
        if (prev == 0)
            g.st32(list + 4, next);
        else
            g.st32(prev, next);
        if (next == 0)
            g.st32(list + 8, prev);
        else
            g.st32(next + 4, prev);
        g.st32(list, g.ld32(list) - 1);
    }
    setReg(ctx, 2, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_0017afa8

// ===== 0x17B050 ForEachNodeB4Float (was 0017b050_ForEachNodeB4Float.cpp) =====
// 0x17B050 ForEachNodeB4Float(obj, f12): for each e in the list obj->+0xC (next at +0xB4, read before the
// call): 0x178B90(e, f12); v0 is the last call's (as it came with no entries)
#include "ps2x_decomp.h"
namespace fn_0017b050 {
PS2X_DECOMP(0x17B050, ForEachNodeB4Float, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float x = farg(ctx, 0);
    uint32_t e = g.ld32(obj + 0xC);
    while (e != 0)
    {
        const uint32_t next = g.ld32(e + 0xB4);
        ctx->f[12] = x;
        call(rdram, ctx, runtime, 0x178B90u, {e});
        e = next;
    }
    retVoid(ctx);
}
} // namespace fn_0017b050

// ===== 0x17B0A8 InitFromSource_17B0A8 (was 0017b0a8_InitFromSource_17B0A8.cpp) =====
// 0x17B0A8 InitFromSource_17B0A8(obj, src, mode): with the record r = (src ? src + 4 : 0)->+8: copies the name
// GetField8Then4 (0x178960)(r) to obj + 0x3C and, when r->+0x50 is set, that name to obj + 0x80 (through the string copy
// hook at the word 0x731094) with obj->+0x7C pointing at it (else +0x7C = 0); obj->+0xC0 = mode
#include "ps2x_decomp.h"
namespace fn_0017b0a8 {
PS2X_DECOMP(0x17B0A8, InitFromSource_17B0A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), mode = arg(ctx, 2);
    const uint32_t holder = reg64(ctx, 5) != 0 ? arg(ctx, 1) + 4 : 0u;
    const uint32_t record = g.ld32(holder + 8);
    const uint32_t name = call(rdram, ctx, runtime, 0x178960u, {record});
    const uint32_t copyHook = 0x731094u; // the string copy hook (0x73108C + 8)
    uint32_t fn = g.ld32(copyHook);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {obj + 0x3C, name});
    const uint32_t other = g.ld32(record + 0x50);
    g.st32(obj + 0x7C, other);
    if (other != 0)
    {
        fn = g.ld32(copyHook);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {obj + 0x80, other});
        g.st32(obj + 0x7C, obj + 0x80);
    }
    g.st32(obj + 0xC0, mode);
    retVoid(ctx);
}
} // namespace fn_0017b0a8

// ===== 0x17B138 SetFieldC4_17B138 (was 0017b138_SetFieldC4_17B138.cpp) =====
// 0x17B138 SetFieldC4_17B138(obj, value): the word at +0xC4 of the object = value.
#include "ps2x_decomp.h"
namespace fn_0017b138 {
PS2X_DECOMP(0x17B138, SetFieldC4_17B138, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 2);
    g.st32(obj + 0xC4, value);
    retVoid(ctx);
}
} // namespace fn_0017b138

// ===== 0x17B158 HasField14 (was 0017b158_HasField14.cpp) =====
// 0x17B158 HasField14(obj): 1 when obj+0x14 is not 0, else 0.
#include "ps2x_decomp.h"
namespace fn_0017b158 {
PS2X_DECOMP(0x17B158, HasField14, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x14) != 0 ? 1u : 0u);
}
} // namespace fn_0017b158

// ===== 0x17B168 AddEntry_17B168 (was 0017b168_AddEntry_17B168.cpp) =====
// 0x17B168 AddEntry_17B168(obj, src): for a source {flag, value +4, float +8}, a new 0x1C-byte entry (func_2023C0
// (0x2023C0)(0x1C, 2)) {links +0/+4, kind +8 (0xC when the flag is 0, else 0xD), two empty strings +0xC/+0x10
// (DuplicateString (0x206D58)(0, 0)), value +0x14, (int)float +0x18} goes at the tail of the list at obj+0x14 {count,
// head +4, tail +8}; then SetGlobal338B30_192468 (0x192468)(0).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0017b168 {
PS2X_DECOMP(0x17B168, AddEntry_17B168, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), src = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    if (reg64(ctx, 5) == 0)
        return retVoid(ctx);
    const uint32_t kind = g.ld32(src) == 0 ? 0xCu : 0xDu, value = g.ld32(src + 4);
    ctx->f[0] = g.ldf(src + 8);
    const int32_t whole = cvtws(ctx->f[0]);
    call(rdram, ctx, runtime, 0x2023C0u, {0x1C, 2});
    const uint32_t entry = reg(ctx, 2);
    g.st32(entry + 8, kind);
    g.st32(entry, 0);
    g.st32(entry + 4, 0);
    g.st32(entry + 0xC, call(rdram, ctx, runtime, 0x206D58u, {0, 0}));
    g.st32(entry + 0x10, call(rdram, ctx, runtime, 0x206D58u, {0, 0}));
    const uint32_t list = obj + 0x14;
    g.st32(entry + 0x14, value);
    g.st32(entry + 0x18, static_cast<uint32_t>(whole));
    const uint32_t tail = g.ld32(list + 8);
    g.st32(entry, 0);
    g.st32(entry + 4, tail);
    if (const uint32_t last = g.ld32(list + 8); last != 0)
        g.st32(last, entry);
    if (g.ld32(list + 4) == 0)
        g.st32(list + 4, entry);
    g.st32(list + 8, entry);
    g.st32(obj + 0x14, g.ld32(obj + 0x14) + 1);
    call(rdram, ctx, runtime, 0x192468u, {0});
    retVoid(ctx);
}
} // namespace fn_0017b168

// ===== 0x17B250 SetupChannels_17B250 (was 0017b250_SetupChannels_17B250.cpp) =====
// 0x17B250 SetupChannels_17B250(obj, extra): func_179B20 (0x179B20)(obj, channel, data, 0, 0, 0) for channels 5 and
// 6, channel 0xB with the data 0x696EA8 when extra is set, then channel 0x11
#include "ps2x_decomp.h"
namespace fn_0017b250 {
PS2X_DECOMP(0x17B250, SetupChannels_17B250, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4), extra = reg64(ctx, 5);
    auto setChannel = [&](uint32_t channel, uint32_t data) {
        setReg64(ctx, 4, obj);
        setReg(ctx, 5, channel);
        setReg(ctx, 6, data);
        setReg(ctx, 7, 0);
        setReg(ctx, 8, 0);
        setReg(ctx, 9, 0);
        call(rdram, ctx, runtime, 0x179B20u);
    };
    setChannel(5, 0);
    setChannel(6, 0);
    if (extra != 0)
        setChannel(0xB, 0x696EA8u);
    setChannel(0x11, 0);
    retVoid(ctx);
}
} // namespace fn_0017b250

// ===== 0x17B2F0 Send15_17B2F0 (was 0017b2f0_Send15_17B2F0.cpp) =====
// 0x17B2F0 Send15_17B2F0(a, b): returns func_179B20 (0x179B20)(a, 0xF, b, 0, 0, 0)
#include "ps2x_decomp.h"
namespace fn_0017b2f0 {
PS2X_DECOMP(0x17B2F0, Send15_17B2F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t b = reg64(ctx, 5);
    setReg64(ctx, 6, b);
    setReg(ctx, 5, 0xF);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0);
    setReg(ctx, 9, 0);
    call(rdram, ctx, runtime, 0x179B20u);
    retVoid(ctx);
}
} // namespace fn_0017b2f0

// ===== 0x17B320 StopChain_17B320 (was 0017b320_StopChain_17B320.cpp) =====
// 0x17B320 StopChain_17B320(obj): 0 while the fader is busy (HasNonZero10_6B4120 (0x1EF8E0)(), only asked when
// obj->+0x24 is 0); else walks the chain obj->+0xC (next at +0xB4): for each stops the sound handle at the word
// 0x6BF8A8 with it (func_1FF460 (0x1FF460)(&{handle, it}); not the "none" handle 0x701A70 or when handle->+0 is 0)
// and calls func_177CA0 (0x177CA0)(it); returns 1
#include "ps2x_decomp.h"
namespace fn_0017b320 {
PS2X_DECOMP(0x17B320, StopChain_17B320, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    if (g.ld32(obj + 0x24) == 0)
    {
        call(rdram, ctx, runtime, 0x1EF8E0u);
        if (reg64(ctx, 2) != 0)
            return ret(ctx, 0);
    }
    for (uint32_t it = g.ld32(obj + 0xC); it != 0;)
    {
        const uint32_t handle = g.ld32(0x6BF8A8u);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), it);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
        const uint32_t next = g.ld32(it + 0xB4);
        call(rdram, ctx, runtime, 0x177CA0u, {it});
        it = next;
    }
    ret(ctx, 1);
}
} // namespace fn_0017b320

// ===== 0x17B3D8 PlayCue_17B3D8 (was 0017b3d8_PlayCue_17B3D8.cpp) =====
// 0x17B3D8 PlayCue_17B3D8(obj, state): 0 while the fader is busy (HasNonZero10_6B4120 (0x1EF8E0)(), only asked when
// obj->+0x24 is 0); 1 at once when func_204530 (0x204530)(state->+0xC) is set; else plays the cue named by
// sprintf (0x313F10) with the format 0x696EF8 (state->+0x10, state->+0xC) when +0x10 is set, falling back to the
// format 0x696F08 (state->+0xC) when that gave nothing (func_19C668 (0x19C668)(text)); returns 1
#include "ps2x_decomp.h"
namespace fn_0017b3d8 {
PS2X_DECOMP(0x17B3D8, PlayCue_17B3D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), state = arg(ctx, 1);
    const Frame frame(ctx, 0x130);
    const uint32_t text = frame.at(0);
    if (g.ld32(obj + 0x24) == 0)
    {
        call(rdram, ctx, runtime, 0x1EF8E0u);
        if (reg64(ctx, 2) != 0)
            return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x204530u, {g.ld32(state + 0xC)});
    if (reg64(ctx, 2) != 0)
        return ret(ctx, 1);
    uint64_t played = 0;
    const uint32_t group = g.ld32(state + 0x10);
    setReg(ctx, 6, group);
    setReg(ctx, 5, 0x690000u);
    if (group != 0)
    {
        call(rdram, ctx, runtime, 0x313F10u, {text, 0x696EF8u, group, g.ld32(state + 0xC)});
        call(rdram, ctx, runtime, 0x19C668u, {text});
        played = reg64(ctx, 2);
    }
    if (played == 0)
    {
        call(rdram, ctx, runtime, 0x313F10u, {text, 0x696F08u, g.ld32(state + 0xC)});
        call(rdram, ctx, runtime, 0x19C668u, {text});
    }
    ret(ctx, 1);
}
} // namespace fn_0017b3d8

// ===== 0x17B488 CallStrncpyThenDoNothingWithFrame_17B488 (was 0017b488_CallStrncpyThenDoNothingWithFrame_17B488.cpp) =====
// 0x17B488 CallStrncpyThenDoNothingWithFrame_17B488(obj): strncpy (0x312FA8)(buf, obj->+0xC, 2), then buf->+2 (byte)
// = 0, then DoNothingWithFrame (0x190250)(*0x338B2C, buf), then returns 1
#include "ps2x_decomp.h"
namespace fn_0017b488 {
PS2X_DECOMP(0x17B488, CallStrncpyThenDoNothingWithFrame_17B488, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    const Frame frame(ctx, 0x20); // its stack frame (buffers the callees fill)
    call(rdram, ctx, runtime, 0x312FA8u, {frame.at(0), g.ld32(obj + 0xC), 2});
    g.st8(frame.at(2), 0);
    call(rdram, ctx, runtime, 0x190250u, {g.ld32(0x338B2Cu), frame.at(0)});
    ret(ctx, 1);
}
} // namespace fn_0017b488

// ===== 0x17B4C8 HandleMessage_17B4C8 (was 0017b4c8_HandleMessage_17B4C8.cpp) =====
// 0x17B4C8 HandleMessage_17B4C8(obj, msg): with no key (msg->+0xC == 0) returns 1. Otherwise returns 0 unless obj->+0x24
// is set or HasNonZero10_6B4120 (0x1EF8E0)() says no, and the object at the word 0x339168 is in state 0x1B (+0x150);
// then, when func_204530 (0x204530)(key) doesn't find the key, Call2052A8With1 (0x206030)(key, 0); returns 1.
#include "ps2x_decomp.h"
namespace fn_0017b4c8 {
PS2X_DECOMP(0x17B4C8, HandleMessage_17B4C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    if (g.ld32(msg + 0xC) == 0)
    {
        ret(ctx, 1);
        return;
    }
    if (g.ld32(obj + 0x24) == 0)
    {
        if (call(rdram, ctx, runtime, 0x1EF8E0u) != 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    const uint32_t world = g.ld32(0x339168u);
    if ((g.ld32(world + 0x150) ^ 0x1Bu) != 0)
    {
        ret(ctx, 0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x204530u, {g.ld32(msg + 0xC)}) == 0)
        call(rdram, ctx, runtime, 0x206030u, {g.ld32(msg + 0xC), 0});
    ret(ctx, 1);
}
} // namespace fn_0017b4c8

// ===== 0x17B550 ResetFieldC_17B550 (was 0017b550_ResetFieldC_17B550.cpp) =====
// 0x17B550 ResetFieldC_17B550(unused, obj): when obj->+0xC is set, func_2052A8 (0x2052A8)(it, 0, 0); returns 1
#include "ps2x_decomp.h"
namespace fn_0017b550 {
PS2X_DECOMP(0x17B550, ResetFieldC_17B550, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t it = g.ld32(arg(ctx, 1) + 0xC);
    setReg(ctx, 4, it);
    setReg(ctx, 5, 0);
    if (it != 0)
        call(rdram, ctx, runtime, 0x2052A8u, {it, 0, 0});
    ret(ctx, 1);
}
} // namespace fn_0017b550

// ===== 0x17B580 SpawnFromMessage_17B580 (was 0017b580_SpawnFromMessage_17B580.cpp) =====
// 0x17B580 SpawnFromMessage_17B580(unused, msg): looks up msg->+0xC (func_204530 (0x204530)); when found,
// func_203A40 (0x203A40)(it, msg->+0x10, 0, 0, 0, 0) gives a record whose first word is the object; then
// ClearIfZero_339CEC (0x1D75D8)() and func_177828 (0x177828)(that object, msg->+0x10). Returns 1, or 0 when not
// found.
#include "ps2x_decomp.h"
namespace fn_0017b580 {
PS2X_DECOMP(0x17B580, SpawnFromMessage_17B580, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x204530u, {g.ld32(msg + 0xC)});
    const uint64_t found = reg64(ctx, 2);
    if (found == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, found);
    setReg(ctx, 5, g.ld32(msg + 0x10));
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0);
    setReg(ctx, 9, 0);
    const uint32_t record = call(rdram, ctx, runtime, 0x203A40u);
    const uint32_t object = g.ld32(record);
    call(rdram, ctx, runtime, 0x1D75D8u); // a0 left as func_203A40 left it
    call(rdram, ctx, runtime, 0x177828u, {object, g.ld32(msg + 0x10)});
    ret(ctx, 1);
}
} // namespace fn_0017b580

// ===== 0x17B5F0 DeleteNamedList_17B5F0 (was 0017b5f0_DeleteNamedList_17B5F0.cpp) =====
// 0x17B5F0 DeleteNamedList(-, entry): finds the holder named by entry+0xC (FindByName_702CE0 0x204530). If there
// is one, it is destroyed (DestroyHolder_203758), its buffer (+4) freed, the list at +0xC (count, head +0x10, tail
// +0x14) gets the vtable 0x696A48 at +0x18 and every node (next +4, prev +8) is unlinked and freed, then the holder
// itself is freed. Either way 0x2012A0 runs after. Answers 1.
#include "ps2x_decomp.h"
namespace fn_0017b5f0 {
PS2X_DECOMP(0x17B5F0, DeleteNamedList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t entry = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0)), &ctx->r[31], 8);
    constexpr uint32_t kDelete = 0x2022E0u;
    const auto callWith = [&](uint32_t fn, uint32_t a0) {
        setReg(ctx, 4, a0);
        call(rdram, ctx, runtime, fn, {});
    };

    callWith(0x204530u, g.ld32(entry + 0xCu)); // FindByName_702CE0
    const uint32_t holder = static_cast<uint32_t>(reg64(ctx, 2));
    setReg64(ctx, 4, reg64(ctx, 2));
    if (holder != 0)
    {
        call(rdram, ctx, runtime, 0x203758u, {}); // DestroyHolder_203758
        const uint32_t list = holder + 0xCu;
        callWith(kDelete, g.ld32(holder + 4u));
        const uint32_t head = g.ld32(list + 4u);
        g.st32(list + 0xCu, 0x696A48u);
        if (head != 0)
        {
            uint32_t node = g.ld32(list + 4u);
            for (;;)
            {
                if (node == 0) // the branch-likely: exits unless the head is back
                {
                    if (g.ld32(list + 4u) == 0)
                        break;
                    node = g.ld32(list + 4u);
                    continue;
                }
                const uint32_t prev = g.ld32(node + 8u), next = g.ld32(node + 4u);
                g.st32(prev != 0 ? prev + 4u : list + 4u, next);
                const uint32_t next2 = g.ld32(node + 4u), prev2 = g.ld32(node + 8u);
                g.st32(next2 != 0 ? next2 + 8u : list + 8u, prev2);
                callWith(kDelete, node);
                g.st32(list, g.ld32(list) - 1u);
                if (g.ld32(list + 4u) == 0)
                    break;
                node = g.ld32(list + 4u);
            }
        }
        callWith(kDelete, holder);
    }
    call(rdram, ctx, runtime, 0x2012A0u, {});

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0)), 8);
    ret(ctx, 1u);
}
} // namespace fn_0017b5f0

// ===== 0x17B6C0 ShutDownSystems_17B6C0 (was 0017b6c0_ShutDownSystems_17B6C0.cpp) =====
// 0x17B6C0 ShutDownSystems_17B6C0(): func_204108 (0x204108)(0), func_1FD0E0 (0x1FD0E0)(0), func_2012A0
// (0x2012A0), func_19DA28 (0x19DA28), then Shutdown_5C0270_202730 (0x202730)(0x19); returns 1
#include "ps2x_decomp.h"
namespace fn_0017b6c0 {
PS2X_DECOMP(0x17B6C0, ShutDownSystems_17B6C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x204108u, {0});
    call(rdram, ctx, runtime, 0x1FD0E0u, {0});
    call(rdram, ctx, runtime, 0x2012A0u);
    call(rdram, ctx, runtime, 0x19DA28u);
    call(rdram, ctx, runtime, 0x202730u, {0x19});
    ret(ctx, 1);
}
} // namespace fn_0017b6c0

// ===== 0x17B700 ResetScene_17B700 (was 0017b700_ResetScene_17B700.cpp) =====
// 0x17B700 ResetScene_17B700(obj, state): 0 while the fader is busy (HasNonZero10_6B4120 (0x1EF8E0)(), only asked when
// obj->+0x24 is 0); else Shutdown_5C0270 (0x202730)(0x19), ResetMatrix_18B320 (0x18B320)(the word 0x338ACC),
// Reset_190260 (0x190260)(the word 0x338B2C), func_1B2430 (0x1B2430)(the world 0x339168, 0), func_10D908
// (0x10D908)(the word 0x3382F0, 0, 0, 1) and, when state->+0xC is 0, func_1B0930 (0x1B0930)(world, 0, 0, 1, 1);
// returns 1
#include "ps2x_decomp.h"
namespace fn_0017b700 {
PS2X_DECOMP(0x17B700, ResetScene_17B700, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), state = arg(ctx, 1);
    if (g.ld32(obj + 0x24) == 0)
    {
        call(rdram, ctx, runtime, 0x1EF8E0u);
        if (reg64(ctx, 2) != 0)
            return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x202730u, {0x19});
    call(rdram, ctx, runtime, 0x18B320u, {g.ld32(0x338ACCu)});
    call(rdram, ctx, runtime, 0x190260u, {g.ld32(0x338B2Cu)});
    call(rdram, ctx, runtime, 0x1B2430u, {g.ld32(0x339168u), 0});
    call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), 0, 0, 1});
    if (g.ld32(state + 0xC) == 0)
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0, 0, 1, 1});
    ret(ctx, 1);
}
} // namespace fn_0017b700

// ===== 0x17B7C0 Call1EFF88ReturnTrue_17B7C0 (was 0017b7c0_Call1EFF88ReturnTrue_17B7C0.cpp) =====
// 0x17B7C0 Call1EFF88ReturnTrue_17B7C0(...): Call1F0C28_1EFF88 (0x1EFF88) with the same arguments; returns 1
#include "ps2x_decomp.h"
namespace fn_0017b7c0 {
PS2X_DECOMP(0x17B7C0, Call1EFF88ReturnTrue_17B7C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1EFF88u);
    ret(ctx, 1);
}
} // namespace fn_0017b7c0

// ===== 0x17B7E0 StepFade_17B7E0 (was 0017b7e0_StepFade_17B7E0.cpp) =====
// 0x17B7E0 StepFade_17B7E0(obj, state): returns 0 while the fader is busy (HasNonZero10_6B4120 (0x1EF8E0)(), only
// asked when obj->+0x24 is 0). On the first step (state->+0x14 == 0) sends the trigger state->+0xC
// (Call1807D8On6BFA38 (0x180DF8)(it, 0)), resets the fader at the word 0x6B4120 (ResetSend6BF8C0 (0x1EFB90)) when that
// worked, marks the step done and returns 0; later steps return 1 (and reset the fader) once IsSet_180F90
// (0x180F90)() is 0
#include "ps2x_decomp.h"
namespace fn_0017b7e0 {
PS2X_DECOMP(0x17B7E0, StepFade_17B7E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), state = arg(ctx, 1);
    if (g.ld32(obj + 0x24) == 0)
    {
        call(rdram, ctx, runtime, 0x1EF8E0u);
        if (reg64(ctx, 2) != 0)
            return ret(ctx, 0);
    }
    if (g.ld32(state + 0x14) == 0)
    {
        call(rdram, ctx, runtime, 0x180DF8u, {g.ld32(state + 0xC), 0});
        if (reg64(ctx, 2) != 0)
            call(rdram, ctx, runtime, 0x1EFB90u, {g.ld32(0x6B4120u)});
        g.st32(state + 0x14, 1);
        return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x180F90u);
    if (reg64(ctx, 2) != 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x1EFB90u, {g.ld32(0x6B4120u)});
    ret(ctx, 1);
}
} // namespace fn_0017b7e0

// ===== 0x17B888 StopGlobalSound_17B888 (was 0017b888_StopGlobalSound_17B888.cpp) =====
// 0x17B888 StopGlobalSound_17B888(): sound = the word at 0x6BF8B0; unless it is the "none" handle (the word
// at 0x701A70) or sound->+0 is 0, func_1FF460 (0x1FF460)(&{sound, 0}); returns 1
#include "ps2x_decomp.h"
namespace fn_0017b888 {
PS2X_DECOMP(0x17B888, StopGlobalSound_17B888, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t sound = g.ld32(0x6BF8B0u), none = g.ld32(0x701A70u);
    setReg(ctx, 3, none);
    setReg(ctx, 5, sound);
    setReg(ctx, 4, 0x700000u);
    if (sound != none)
    {
        setReg(ctx, 4, frame.at(0));
        if (g.ld32(sound) != 0)
        {
            g.st32(frame.at(0), sound);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    ret(ctx, 1);
}
} // namespace fn_0017b888

// ===== 0x17B8D0 CallReturn1_17B8D0 (was 0017b8d0_CallReturn1_17B8D0.cpp) =====
// 0x17B8D0 CallReturn1_17B8D0(...): func_1D9A00 (0x1D9A00)(...) with the same arguments; returns 1
#include "ps2x_decomp.h"
namespace fn_0017b8d0 {
PS2X_DECOMP(0x17B8D0, CallReturn1_17B8D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D9A00u);
    ret(ctx, 1);
}
} // namespace fn_0017b8d0

// ===== 0x17B8F0 CallAppendNodeB4_17B8F0 (was 0017b8f0_CallAppendNodeB4_17B8F0.cpp) =====
// 0x17B8F0 CallAppendNodeB4_17B8F0(): AppendNodeB4 (0x17B918)(a0 as it came, a1 as it came); returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_0017b8f0 {
PS2X_DECOMP(0x17B8F0, CallAppendNodeB4_17B8F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x17B918u);
    retVoid(ctx);
}
} // namespace fn_0017b8f0

// ===== 0x17B918 AppendNodeB4 (was 0017b918_AppendNodeB4.cpp) =====
// 0x17B918 AppendNodeB4(list, node): puts node at the end of the list (head +0xC, tail +0x10; node links +0xB4 next,
// +0xB8 previous), list+8 = node; returns the old tail (0 when the list was empty).
#include "ps2x_decomp.h"
namespace fn_0017b918 {
PS2X_DECOMP(0x17B918, AppendNodeB4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), node = arg(ctx, 1);
    const uint32_t head = g.ld32(list + 0xC);
    g.st32(list + 8, node);
    uint32_t v0 = head;
    if (head == 0)
    {
        g.st32(list + 0xC, node);
        g.st32(node + 0xB8, 0);
    }
    else
    {
        v0 = g.ld32(list + 0x10);
        g.st32(v0 + 0xB4, node);
        g.st32(node + 0xB8, g.ld32(list + 0x10));
    }
    g.st32(list + 0x10, node);
    g.st32(node + 0xB4, 0);
    ret(ctx, v0);
}
} // namespace fn_0017b918

// ===== 0x17B950 UnlinkNodeB4 (was 0017b950_UnlinkNodeB4.cpp) =====
// 0x17B950 UnlinkNodeB4(list, node): takes node out of the list of AppendNodeB4; returns node's previous link.
#include "ps2x_decomp.h"
namespace fn_0017b950 {
PS2X_DECOMP(0x17B950, UnlinkNodeB4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), node = arg(ctx, 1);
    const uint32_t prev = g.ld32(node + 0xB8), next = g.ld32(node + 0xB4);
    if (prev != 0)
        g.st32(prev + 0xB4, next);
    else
        g.st32(list + 0xC, next);
    const uint32_t next2 = g.ld32(node + 0xB4), prev2 = g.ld32(node + 0xB8);
    if (next2 != 0)
        g.st32(next2 + 0xB8, prev2);
    else
        g.st32(list + 0x10, prev2);
    ret(ctx, prev2);
}
} // namespace fn_0017b950

// ===== 0x17B988 FindAndAttach_17B988 (was 0017b988_FindAndAttach_17B988.cpp) =====
// 0x17B988 FindAndAttach_17B988(obj, a, b): r = func_200748 (0x200748)(a, b); when found, func_17B9D8
// (0x17B9D8)(obj, r, 0); returns r
#include "ps2x_decomp.h"
namespace fn_0017b988 {
PS2X_DECOMP(0x17B988, FindAndAttach_17B988, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg64(ctx, 5, reg64(ctx, 6));
    const uint32_t r = call(rdram, ctx, runtime, 0x200748u);
    if (r != 0)
    {
        setReg64(ctx, 4, obj);
        call(rdram, ctx, runtime, 0x17B9D8u, {static_cast<uint32_t>(obj), r, 0});
    }
    ret(ctx, r);
}
} // namespace fn_0017b988

// ===== 0x17B9D8 Call25E4B0OnItem (was 0017b9d8_Call25E4B0OnItem.cpp) =====
// 0x17B9D8 Call25E4B0OnItem(obj, x, item): item = obj->+8 when item is 0 (all 64 bits); then
// 0x25E4B0(item->+0x58, x, item); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017b9d8 {
PS2X_DECOMP(0x17B9D8, Call25E4B0OnItem, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (reg64(ctx, 6) == 0)
        setReg(ctx, 6, g.ld32(obj + 8));
    const uint32_t item = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x25E4B0u, {g.ld32(item + 0x58)}); // x (a1) as it came
    retVoid(ctx);
}
} // namespace fn_0017b9d8
