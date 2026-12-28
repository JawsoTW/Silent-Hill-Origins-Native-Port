// Hand-written game functions 0x172220 to 0x174958 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x172220 RemovePending_172220
//   0x1722D0 ReadRecords_1722D0
//   0x172420 FileStatics_172420
//   0x172498 New1724E0_172498
//   0x1724E0 Construct_1724E0
//   0x172578 SetVtables_172578
//   0x1725A8 CallDoNothing_1725A8
//   0x1725C8 IsNearOrigin_1725C8
//   0x172668 StaticConstructors_172668
//   0x172688 StaticDestructors_172688
//   0x1726A8 Destruct_1726A8
//   0x1727F0 ReleaseSounds_1727F0
//   0x172910 ReleaseSounds_172910
//   0x172A30 ReadRecords_172A30
//   0x172BC8 FileStatics_172BC8
//   0x172C40 New172C88_172C40
//   0x172C88 Construct_172C88
//   0x172D40 HandleMessageF_172D40
//   0x172DA8 Update_172DA8
//   0x172DD8 Update_172DD8
//   0x172E08 PlaySlotSound_172E08
//   0x172E98 StaticConstructors_172E98
//   0x172EB8 StaticDestructors_172EB8
//   0x172ED8 Destruct_172ED8
//   0x173048 ReadRecords_173048
//   0x173208 FileStatics_173208
//   0x173280 New1732C8_173280
//   0x1732C8 Construct_1732C8
//   0x1733A0 HandleMessage15_1733A0
//   0x1733F8 PlaySlotSound_1733F8
//   0x173488 StopSlotSound_173488
//   0x173510 StopSlotSound_173510
//   0x1735A0 DestroyStatics_1735A0
//   0x1735C0 StaticDestructors_1735C0
//   0x1735E0 ReadRecords_1735E0
//   0x1736A8 FileStatics_1736A8
//   0x173720 New173768_173720
//   0x173768 Construct_173768
//   0x1737C8 Destroy_1737C8
//   0x173860 HandleMessage17_173860
//   0x1738B0 PlaySlotSound_1738B0
//   0x173940 StaticConstructors_173940
//   0x173960 StaticDestructors_173960
//   0x173980 ReadRecords_173980
//   0x173A90 FileStatics_173A90
//   0x173B08 New173B50_173B08
//   0x173B50 Construct_173B50
//   0x173BB0 Destroy_173BB0
//   0x173C48 HandleMessage14_173C48
//   0x173C98 PlaySlotSound_173C98
//   0x173D28 StaticConstructors_173D28
//   0x173D48 StaticDestructors_173D48
//   0x173D68 ReadRecords_173D68
//   0x173FB0 FileStatics_173FB0
//   0x174028 New174070_174028
//   0x174070 Construct_174070
//   0x174148 FindChildFrames_174148
//   0x1741D0 Destroy_1741D0
//   0x174268 HandleMessage19_174268
//   0x1742B8 PlaySlotSound_1742B8
//   0x174348 CallOnEntry70_174348
//   0x174380 GetEntry18Word74
//   0x174398 GetWord78
//   0x1743A8 Collect_1743A8
//   0x174400 StaticConstructors_174400
//   0x174420 StaticDestructors_174420
//   0x174440 ReadRecords_174440
//   0x1745A0 FileStatics_1745A0
//   0x174618 New174660_174618
//   0x174660 Construct_174660
//   0x1746E0 Destruct_1746E0
//   0x174828 HandleMessage10_174828
//   0x174888 StopSound4C_174888
//   0x1748D8 StopSound54or5C_1748D8
//   0x174958 PlayHandleSound_174958

// ===== 0x172220 RemovePending_172220 (was 00172220_RemovePending_172220.cpp) =====
// 0x172220 RemovePending_172220(obj, x): takes x out of the array obj->+0x8 (count at +0x28) by moving the last
// entry into its place (x goes to the last slot and the count drops); then, when the owner obj->+0 has +0xE4 set,
// the owner's virtual method at vtable +0x34 slot 0x60 (int16 delta at +0x60, method at +0x64) runs
#include "ps2x_decomp.h"
namespace fn_00172220 {
PS2X_DECOMP(0x172220, RemovePending_172220, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    const uint32_t array = obj + 8;
    uint32_t i = 0;
    if (g.ld32(obj + 0x28) != 0 && x != 0)
    {
        setReg(ctx, 8, array);
        for (;;)
        {
            if (sext(g.ld32(array + (i << 2))) == x)
            {
                g.st32(array + (i << 2), g.ld32(array + ((g.ld32(obj + 0x28) - 1) << 2)));
                g.st32(array + ((g.ld32(obj + 0x28) - 1) << 2), static_cast<uint32_t>(x));
                g.st32(obj + 0x28, g.ld32(obj + 0x28) - 1);
                break;
            }
            ++i;
            if (!(i < sext(g.ld32(obj + 0x28))))
                break;
        }
    }
    setReg(ctx, 7, i);
    const uint32_t owner = g.ld32(obj);
    setReg(ctx, 6, owner);
    const uint32_t active = g.ld32(owner + 0xE4);
    if (active == 0)
        return ret(ctx, 0);
    const uint32_t vtable = g.ld32(owner + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x60));
    const uint32_t method = g.ld32(vtable + 0x64);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    setReg(ctx, 4, owner + delta);
    call(rdram, ctx, runtime, method);
    retVoid(ctx);
}
} // namespace fn_00172220

// ===== 0x1722D0 ReadRecords_1722D0 (was 001722d0_ReadRecords_1722D0.cpp) =====
// 0x1722D0 ReadRecords_1722D0(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x701A68)) and walks its records {size, type, data...} until a
// size of 0: a type 1 record copies its 0x40 data bytes to the matrix obj+0x50, then MatrixOptimize24B528 (0x24B528)
// (obj+0x50, 0), CopyMatrixFast (0x24B9F0)(obj+0x90, obj+0x50) and MatrixOptimize24B528(obj+0x90, 0). Each step
// moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_001722d0 {
PS2X_DECOMP(0x1722D0, ReadRecords_1722D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x60);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x701A68u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    const uint32_t matrix = obj + 0x50, copy = obj + 0x90;
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        if (g.ld32(record + 4) == 1)
        {
            for (uint32_t half = 0; half < 0x40; half += 0x20)
            {
                uint64_t d[4];
                for (uint32_t k = 0; k < 4; ++k)
                    d[k] = g.ldu64(record + 8 + half + k * 8);
                for (uint32_t k = 0; k < 4; ++k)
                    g.stu64(matrix + half + k * 8, d[k]);
            }
            call(rdram, ctx, runtime, 0x24B528u, {matrix, 0});
            call(rdram, ctx, runtime, 0x24B9F0u, {copy, matrix});
            call(rdram, ctx, runtime, 0x24B528u, {copy, 0});
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_001722d0

// ===== 0x172420 FileStatics_172420 (was 00172420_FileStatics_172420.cpp) =====
// 0x172420 FileStatics_172420(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF780 = func_1FC9A8 (0x1FC9A8)(0x6958D0) and the
// pool
// at 0x6BF788 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x6958D0, New1724E0_172498 (0x172498), 0xD0));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00172420 {
PS2X_DECOMP(0x172420, FileStatics_172420, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF780u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6958D0u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF788u, 0x6958D0u, 0x172498u, 0xD0});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF788u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00172420

// ===== 0x172498 New1724E0_172498 (was 00172498_New1724E0_172498.cpp) =====
// 0x172498 New1724E0_172498(owner): allocates 0xD0 bytes (func_2023C0 (0x2023C0)(0xD0, 2)),
// constructs it with func_1724E0 (0x1724E0)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00172498 {
PS2X_DECOMP(0x172498, New1724E0_172498, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xD0, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x1724E0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00172498

// ===== 0x1724E0 Construct_1724E0 (was 001724e0_Construct_1724E0.cpp) =====
// 0x1724E0 Construct_1724E0(obj): base constructor func_13C168 (0x13C168)(obj), vtables +0x3C = 0x695860 and
// +0x34 = 0x695880, the matrix at +0x50 set to identity (right/up/at diagonal 1, the rest and pos 0) and its flags
// (+0x5C) |= 0x20003; returns obj
#include "ps2x_decomp.h"
namespace fn_001724e0 {
PS2X_DECOMP(0x1724E0, Construct_1724E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x695860u);
    g.st32(obj + 0x34, 0x695880u);
    const uint32_t matrix = obj + 0x50;
    ctx->f[1] = 1.0f;
    ctx->f[0] = 0.0f;
    for (const uint32_t one : {0x00u, 0x14u, 0x28u})
        g.stf(matrix + one, 1.0f);
    for (const uint32_t zero : {0x04u, 0x08u, 0x10u, 0x18u, 0x20u, 0x24u, 0x30u, 0x34u, 0x38u})
        g.stf(matrix + zero, 0.0f);
    g.st32(matrix + 0xC, g.ld32(matrix + 0xC) | 0x20003u);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_001724e0

// ===== 0x172578 SetVtables_172578 (was 00172578_SetVtables_172578.cpp) =====
// 0x172578 SetVtables_172578(obj, ...): part of a destructor: vtables +0x3C = 0x695860 and +0x34 = 0x695880,
// then hands over to func_13C210 (0x13C210) with the same arguments
#include "ps2x_decomp.h"
namespace fn_00172578 {
PS2X_DECOMP(0x172578, SetVtables_172578, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x3C, 0x695860u);
    g.st32(obj + 0x34, 0x695880u);
    setReg(ctx, 2, 0x695860u);
    setReg(ctx, 3, 0x695880u);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_00172578

// ===== 0x1725A8 CallDoNothing_1725A8 (was 001725a8_CallDoNothing_1725A8.cpp) =====
// 0x1725A8 CallDoNothing_1725A8(): DoNothing_13C2F0 (0x13C2F0)(); returns what that returns
#include "ps2x_decomp.h"
namespace fn_001725a8 {
PS2X_DECOMP(0x1725A8, CallDoNothing_1725A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13C2F0u);
    retVoid(ctx);
}
} // namespace fn_001725a8

// ===== 0x1725C8 IsNearOrigin_1725C8 (was 001725c8_IsNearOrigin_1725C8.cpp) =====
// 0x1725C8 IsNearOrigin_1725C8(obj, point): transforms point by obj's matrix +0x90 (ModuleHookC (0x24EBE8)(&out,
// point, 1, obj + 0x90)) and returns 1 when x, y and z of the result are all strictly between -0.5 and 0.5
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001725c8 {
PS2X_DECOMP(0x1725C8, IsNearOrigin_1725C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    setReg(ctx, 7, obj + 0x90);
    setReg(ctx, 4, frame.at(0));
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x24EBE8u);
    const float half = 0.5f, minusHalf = -0.5f;
    ctx->f[2] = half;
    setReg(ctx, 2, 0);
    // the game loads the next coordinate into f0 before it knows whether the lower bound held
    float v = g.ldf(frame.at(0));
    ctx->f[0] = v;
    if (!setCC(ctx, lt_s(v, half)))
        return retVoid(ctx);
    ctx->f[1] = minusHalf;
    for (uint32_t i = 0; i < 3; ++i)
    {
        const bool above = setCC(ctx, lt_s(minusHalf, v));
        if (i == 2)
        {
            if (above)
                setReg(ctx, 2, 1);
            return retVoid(ctx);
        }
        v = g.ldf(frame.at(4 * (i + 1)));
        ctx->f[0] = v;
        if (!above)
            return retVoid(ctx);
        if (!setCC(ctx, lt_s(v, half)))
            return retVoid(ctx);
    }
    retVoid(ctx);
}
} // namespace fn_001725c8

// ===== 0x172668 StaticConstructors_172668 (was 00172668_StaticConstructors_172668.cpp) =====
// 0x172668 StaticConstructors_172668(): runs the static constructors of one source file: func_172420 (0x172420)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00172668 {
PS2X_DECOMP(0x172668, StaticConstructors_172668, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x172420u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00172668

// ===== 0x172688 StaticDestructors_172688 (was 00172688_StaticDestructors_172688.cpp) =====
// 0x172688 StaticDestructors_172688(): runs the static destructors of one source file: func_172420 (0x172420)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00172688 {
PS2X_DECOMP(0x172688, StaticDestructors_172688, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x172420u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00172688

// ===== 0x1726A8 Destruct_1726A8 (was 001726a8_Destruct_1726A8.cpp) =====
// 0x1726A8 Destruct_1726A8(obj, flags): vtables 0x695970 (+0x3C) / 0x695990 (+0x34); clears the ref +0x5C, unregisters
// +0x8C from the list +0x38 (ReleaseRef 0x1FEC30) and clears it and the five refs +0x64..+0x84 (func_1FEB08
// 0x1FEB08), frees the five arrays +0x94..+0xA4 that are set (OperatorDeleteArray 0x202350, then cleared),
// SetChildOff_15C (0x1B28E0)(0x339168, 0xF), deletes +0x8C (DeletingDtor_1FEFB0 0x1FEFB0 with 2), the ref array
// +0x64..+0x84 (last to first, with 0) and +0x5C (with 2), and ends with Destruct_176088 (0x176088)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_001726a8 {
PS2X_DECOMP(0x1726A8, Destruct_1726A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x80);
    setReg(ctx, 2, 0x695970u);
    setReg(ctx, 3, 0x695990u);
    g.st32(obj + 0x3C, 0x695970u);
    g.st32(obj + 0x34, 0x695990u);
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x5C});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x8C});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x8C});
    for (uint32_t k = 0; k < 5; ++k)
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x64 + k * 8});
    for (uint32_t k = 0; k < 5; ++k)
    {
        const uint32_t slot = obj + 0x94 + k * 4, block = g.ld32(slot);
        setReg(ctx, 4, block);
        if (block != 0)
        {
            call(rdram, ctx, runtime, 0x202350u, {block});
            g.st32(slot, 0);
        }
    }
    call(rdram, ctx, runtime, 0x1B28E0u, {g.ld32(0x339168u), 0xF});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x8C, 2});
    const uint32_t first = obj + 0x64, end = obj + 0x8C;
    setReg(ctx, 4, obj + 0x5C);
    if (first != 0 && first != end)
    {
        for (uint32_t ref = end - 8;; ref -= 8)
        {
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 0});
            if (ref == first)
                break;
        }
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x5C, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x176088u);
    retVoid(ctx);
}
} // namespace fn_001726a8

// ===== 0x1727F0 ReleaseSounds_1727F0 (was 001727f0_ReleaseSounds_1727F0.cpp) =====
// 0x1727F0 ReleaseSounds_1727F0(obj): stops the sound handle +0x5C, then for each of the 5 names at 0x3386D8 asks the
// table entry 0x3386D0 (FindOrCreate_6B4144 0x1F48D0, FindOrAddByName (0x1F4F58)(.., 0x3386D0, 0), Call1F5340Kind1
// (0x1F4D20)(.., name, &flag)) and when the flag comes back set stops the matching handle obj+0x64 + k*8. A handle is
// stopped with {handle, 0} to NotifyAndRelease (0x1FF460) unless it is the null one (0x701A70) or empty.
#include "ps2x_decomp.h"
namespace fn_001727f0 {
PS2X_DECOMP(0x1727F0, ReleaseSounds_1727F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const uint32_t pair = frame.at(0), flag = frame.at(0x10);
    if (const uint32_t handle = g.ld32(obj + 0x5C); handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
    {
        g.st32(pair, handle);
        g.st32(pair + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
    }
    for (uint32_t k = 0; k < 5; ++k)
    {
        g.st32(flag, 0);
        const uint32_t key = g.ld32(0x3386D0u), name = g.ld32(0x3386D8u + k * 4);
        if (const uint32_t table = call(rdram, ctx, runtime, 0x1F48D0u); table != 0)
            if (const uint32_t entry = call(rdram, ctx, runtime, 0x1F4F58u, {table, key, 0}); entry != 0)
                call(rdram, ctx, runtime, 0x1F4D20u, {entry, name, flag});
        const uint32_t none = g.ld32(0x701A70u);
        setReg(ctx, 2, none);
        if (g.ld32(flag) == 0)
            continue;
        const uint32_t handle = g.ld32(obj + 0x64 + k * 8);
        if (handle == none)
            continue;
        setReg(ctx, 2, g.ld32(handle));
        if (g.ld32(handle) == 0)
            continue;
        g.st32(pair, handle);
        g.st32(pair + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
    }
    retVoid(ctx);
}
} // namespace fn_001727f0

// ===== 0x172910 ReleaseSounds_172910 (was 00172910_ReleaseSounds_172910.cpp) =====
// 0x172910 ReleaseSounds_172910(obj): the same code as ReleaseSounds_1727F0 (0x1727F0): stops the sound handle
// +0x5C, then for each of the 5 names at 0x3386D8 asks the table entry 0x3386D0 (FindOrCreate_6B4144 0x1F48D0,
// FindOrAddByName (0x1F4F58)(.., 0x3386D0, 0), Call1F5340Kind1 (0x1F4D20)(.., name, &flag)) and when the flag comes
// back set stops the matching handle obj+0x64 + k*8. A handle is stopped with {handle, 0} to NotifyAndRelease
// (0x1FF460) unless it is the null one (0x701A70) or empty.
#include "ps2x_decomp.h"
namespace fn_00172910 {
PS2X_DECOMP(0x172910, ReleaseSounds_172910, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const uint32_t pair = frame.at(0), flag = frame.at(0x10);
    if (const uint32_t handle = g.ld32(obj + 0x5C); handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
    {
        g.st32(pair, handle);
        g.st32(pair + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
    }
    for (uint32_t k = 0; k < 5; ++k)
    {
        g.st32(flag, 0);
        const uint32_t key = g.ld32(0x3386D0u), name = g.ld32(0x3386D8u + k * 4);
        if (const uint32_t table = call(rdram, ctx, runtime, 0x1F48D0u); table != 0)
            if (const uint32_t entry = call(rdram, ctx, runtime, 0x1F4F58u, {table, key, 0}); entry != 0)
                call(rdram, ctx, runtime, 0x1F4D20u, {entry, name, flag});
        const uint32_t none = g.ld32(0x701A70u);
        setReg(ctx, 2, none);
        if (g.ld32(flag) == 0)
            continue;
        const uint32_t handle = g.ld32(obj + 0x64 + k * 8);
        if (handle == none)
            continue;
        setReg(ctx, 2, g.ld32(handle));
        if (g.ld32(handle) == 0)
            continue;
        g.st32(pair, handle);
        g.st32(pair + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
    }
    retVoid(ctx);
}
} // namespace fn_00172910

// ===== 0x172A30 ReadRecords_172A30 (was 00172a30_ReadRecords_172A30.cpp) =====
// 0x172A30 ReadRecords_172A30(obj, src): ReadRecords_175E68 (0x175E68)(obj, src), then opens the chunk reader at the
// stack (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF790)) and walks its records {size, type, data...}
// until a size of 0 (jump table 0x695940): types 0-5 Call1FEB08Then1FE690 (0x1FF380)(obj+0x5C + 8*type, data, 0),
// types 6-10 keep DuplicateString (0x206D58)(data, 0) in obj+0x94 + 4*(type-6), type 11 AssignRef1FECD8 (0x1FF3D0)
// (obj+0x38, obj+0x8C, data, 0). Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)
// (&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_00172a30 {
PS2X_DECOMP(0x172A30, ReadRecords_172A30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x175E68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF790u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4), data = record + 8;
        setReg(ctx, 2, 0x690000u);
        if (type < 6)
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x5C + type * 8, data, 0});
        else if (type < 11)
            g.st32(obj + 0x94 + (type - 6) * 4, call(rdram, ctx, runtime, 0x206D58u, {data, 0}));
        else if (type == 11)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x8C, data, 0});
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00172a30

// ===== 0x172BC8 FileStatics_172BC8 (was 00172bc8_FileStatics_172BC8.cpp) =====
// 0x172BC8 FileStatics_172BC8(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF790 = func_1FC9A8 (0x1FC9A8)(0x6959F8) and the
// pool
// at 0x6BF798 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x6959F8, New172C88_172C40 (0x172C40), 0xA8));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00172bc8 {
PS2X_DECOMP(0x172BC8, FileStatics_172BC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF790u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6959F8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF798u, 0x6959F8u, 0x172C40u, 0xA8});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF798u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00172bc8

// ===== 0x172C40 New172C88_172C40 (was 00172c40_New172C88_172C40.cpp) =====
// 0x172C40 New172C88_172C40(owner): allocates 0xA8 bytes (func_2023C0 (0x2023C0)(0xA8, 2)),
// constructs it with func_172C88 (0x172C88)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00172c40 {
PS2X_DECOMP(0x172C40, New172C88_172C40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xA8, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x172C88u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00172c40

// ===== 0x172C88 Construct_172C88 (was 00172c88_Construct_172C88.cpp) =====
// 0x172C88 Construct_172C88(obj): base Construct_176030 (0x176030)(obj), vtables +0x3C = 0x695970 and +0x34 =
// 0x695990, the refs +0x5C, +0x64 .. +0x84 (every 8) and +0x8C cleared (ClearRef (0x1FEF98)), func_1727F0
// (0x1727F0)(obj), the 0x14 bytes at +0x94 cleared (memset (0x3124F4)), SetChildOn_15C (0x1B28A0)(the world at the
// word 0x339168, 0xF); returns obj
#include "ps2x_decomp.h"
namespace fn_00172c88 {
PS2X_DECOMP(0x172C88, Construct_172C88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x176030u);
    g.st32(obj + 0x3C, 0x695970u);
    g.st32(obj + 0x34, 0x695990u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x5C});
    for (uint32_t ref = obj + 0x64; ref != obj + 0x8C; ref += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {ref});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x8C});
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x1727F0u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x94, 0, 0x14});
    call(rdram, ctx, runtime, 0x1B28A0u, {g.ld32(0x339168u), 0xF});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_00172c88

// ===== 0x172D40 HandleMessageF_172D40 (was 00172d40_HandleMessageF_172D40.cpp) =====
// 0x172D40 HandleMessageF_172D40(obj, msg): when msg->+0 is obj->+0x44, func_1B0930 (0x1B0930)(the object at
// 0x339168, 0xF, obj, 1, 1); when it is obj->+0x8C, func_172910 (0x172910)(obj, msg); else func_176148
// (0x176148)(obj,
// msg) (the base class)
#include "ps2x_decomp.h"
namespace fn_00172d40 {
PS2X_DECOMP(0x172D40, HandleMessageF_172D40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), id = g.ld32(arg(ctx, 1));
    setReg(ctx, 3, id);
    if (id == g.ld32(o + 0x44))
    {
        setReg64(ctx, 6, obj);
        setReg64(ctx, 8, 1);
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0xF, o, 1});
    }
    else if (id == g.ld32(o + 0x8C))
    {
        call(rdram, ctx, runtime, 0x172910u);
    }
    else
    {
        call(rdram, ctx, runtime, 0x176148u);
    }
    retVoid(ctx);
}
} // namespace fn_00172d40

// ===== 0x172DA8 Update_172DA8 (was 00172da8_Update_172DA8.cpp) =====
// 0x172DA8 Update_172DA8(obj, ...): func_1727F0 (0x1727F0)(obj, ...), then returns StopSound4C_1761A8
// (0x1761A8)(obj)
#include "ps2x_decomp.h"
namespace fn_00172da8 {
PS2X_DECOMP(0x172DA8, Update_172DA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x1727F0u);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x1761A8u);
    retVoid(ctx);
}
} // namespace fn_00172da8

// ===== 0x172DD8 Update_172DD8 (was 00172dd8_Update_172DD8.cpp) =====
// 0x172DD8 Update_172DD8(obj, ...): func_1727F0 (0x1727F0)(obj, ...), then returns StopSound54_1761F0
// (0x1761F0)(obj)
#include "ps2x_decomp.h"
namespace fn_00172dd8 {
PS2X_DECOMP(0x172DD8, Update_172DD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x1727F0u);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x1761F0u);
    retVoid(ctx);
}
} // namespace fn_00172dd8

// ===== 0x172E08 PlaySlotSound_172E08 (was 00172e08_PlaySlotSound_172E08.cpp) =====
// 0x172E08 PlaySlotSound_172E08(obj, i): when slot i of the sound handles at obj + 0x94 is set, plays the
// sound at 0x6B42D8 at obj's position: func_1FF460 (0x1FF460)(&{sound, &{handle, the 12-byte position from
// GetPart40_13C330 (0x13C330)(obj)}}), unless the sound is the "none" handle (the word at 0x701A70) or sound->+0 is 0
#include "ps2x_decomp.h"
namespace fn_00172e08 {
PS2X_DECOMP(0x172E08, PlaySlotSound_172E08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t base = obj + 0x94;
    const uint32_t slot = base + (arg(ctx, 1) << 2);
    setReg(ctx, 5, arg(ctx, 1) << 2);
    setReg(ctx, 2, base);
    if (g.ld32(slot) == 0)
    {
        retVoid(ctx);
        return;
    }
    const Frame frame(ctx, 0x40);
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u);
    // frame: +0 handle, +4..+0xF the position, +0x10 sound, +0x14 = &frame
    g.st32(frame.at(0), g.ld32(slot));
    for (uint32_t k = 0; k < 12; ++k)
        g.st8(frame.at(4 + k), g.ld8(pos + k));
    const uint32_t sound = g.ld32(0x6B42D8u), none = g.ld32(0x701A70u);
    setReg(ctx, 5, sound);
    setReg(ctx, 4, none);
    g.st32(frame.at(0x10), sound);
    g.st32(frame.at(0x14), frame.at(0));
    if (sound != none)
    {
        setReg(ctx, 2, g.ld32(sound));
        if (g.ld32(sound) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x10)});
    }
    retVoid(ctx);
}
} // namespace fn_00172e08

// ===== 0x172E98 StaticConstructors_172E98 (was 00172e98_StaticConstructors_172E98.cpp) =====
// 0x172E98 StaticConstructors_172E98(): runs the static constructors of one source file: func_172BC8 (0x172BC8)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00172e98 {
PS2X_DECOMP(0x172E98, StaticConstructors_172E98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x172BC8u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00172e98

// ===== 0x172EB8 StaticDestructors_172EB8 (was 00172eb8_StaticDestructors_172EB8.cpp) =====
// 0x172EB8 StaticDestructors_172EB8(): runs the static destructors of one source file: func_172BC8 (0x172BC8)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00172eb8 {
PS2X_DECOMP(0x172EB8, StaticDestructors_172EB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x172BC8u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00172eb8

// ===== 0x172ED8 Destruct_172ED8 (was 00172ed8_Destruct_172ED8.cpp) =====
// 0x172ED8 Destruct_172ED8(obj, flags): sets the vtables obj+0x3C = 0x695B00 and obj+0x34 = 0x695B20, releases the
// ref obj+0x68 from the holder obj+0x38 (ReleaseRef (0x1FEC30)) and clears it and the two six-ref arrays obj+0x70
// and obj+0xA0 pairwise (func_1FEB08 (0x1FEB08)), deletes and clears the three buffers obj+0x5C..+0x64
// (OperatorDeleteArray (0x202350)), calls SetChildOff_15C (0x1B28E0)(the word 0x339168, 0x15), destroys both arrays
// from their last ref (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 0)) and obj+0x68 (ref, 2), and ends in Destruct_176088
// (0x176088)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_00172ed8 {
PS2X_DECOMP(0x172ED8, Destruct_172ED8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x80);
    const uint32_t ref = obj + 0x68, first = obj + 0x70, second = obj + 0xA0, secondEnd = obj + 0xD0;
    constexpr uint32_t kRefs = 6;
    g.st32(obj + 0x3C, 0x695B00u);
    g.st32(obj + 0x34, 0x695B20u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, ref});
    call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    for (uint32_t k = 0; k < kRefs; ++k)
    {
        call(rdram, ctx, runtime, 0x1FEB08u, {first + k * 8});
        call(rdram, ctx, runtime, 0x1FEB08u, {second + k * 8});
    }
    for (uint32_t slot = obj + 0x5C; slot <= obj + 0x64; slot += 4)
    {
        const uint32_t buffer = g.ld32(slot);
        if (buffer != 0)
        {
            call(rdram, ctx, runtime, 0x202350u, {buffer});
            g.st32(slot, 0);
        }
    }
    call(rdram, ctx, runtime, 0x1B28E0u, {g.ld32(0x339168u), 0x15});
    auto destroyArray = [&](uint32_t begin, uint32_t end) {
        if (begin == 0)
            return;
        for (uint32_t at = end; at != begin;)
        {
            at -= 8;
            call(rdram, ctx, runtime, 0x1FEFB0u, {at, 0});
        }
    };
    destroyArray(second, secondEnd);
    destroyArray(first, second);
    call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x176088u);
    retVoid(ctx);
}
} // namespace fn_00172ed8

// ===== 0x173048 ReadRecords_173048 (was 00173048_ReadRecords_173048.cpp) =====
// 0x173048 ReadRecords_173048(obj, src): ReadRecords_175E68 (0x175E68)(obj, src), then opens the chunk reader at the
// stack (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF7A0)) and walks its records {size, type, data...}
// until a size of 0 (jump table 0x695A40): types 0-2 keep DuplicateString (0x206D58)(data, 0) in obj+0x5C / +0x60 /
// +0x64, type 3 assigns the ref (AssignRef1FECD8 (0x1FF3D0)(obj+0x38, obj+0x68, data, 0)), types 4-15 set the names
// obj+0x70 ... +0xC8 (Call1FEB08Then1FE690 (0x1FF380)(obj+0x70 + 8 * (type - 4), data, 0)). Each step moves the
// cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_00173048 {
PS2X_DECOMP(0x173048, ReadRecords_173048, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x175E68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF7A0u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        if (type < 3)
            g.st32(obj + 0x5C + type * 4, call(rdram, ctx, runtime, 0x206D58u, {record + 8, 0}));
        else if (type == 3)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x68, record + 8, 0});
        else if (type < 16)
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x70 + (type - 4) * 8, record + 8, 0});
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00173048

// ===== 0x173208 FileStatics_173208 (was 00173208_FileStatics_173208.cpp) =====
// 0x173208 FileStatics_173208(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF7A0 = func_1FC9A8 (0x1FC9A8)(0x695B88) and the
// pool
// at 0x6BF7A8 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x695B88, New1732C8_173280 (0x173280), 0xD0));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00173208 {
PS2X_DECOMP(0x173208, FileStatics_173208, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF7A0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x695B88u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF7A8u, 0x695B88u, 0x173280u, 0xD0});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF7A8u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00173208

// ===== 0x173280 New1732C8_173280 (was 00173280_New1732C8_173280.cpp) =====
// 0x173280 New1732C8_173280(owner): allocates 0xD0 bytes (func_2023C0 (0x2023C0)(0xD0, 2)),
// constructs it with func_1732C8 (0x1732C8)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00173280 {
PS2X_DECOMP(0x173280, New1732C8_173280, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xD0, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x1732C8u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00173280

// ===== 0x1732C8 Construct_1732C8 (was 001732c8_Construct_1732C8.cpp) =====
// 0x1732C8 Construct_1732C8(obj): the base Construct_176030 (0x176030)(obj), the vtables 0x695B00 (+0x3C) and
// 0x695B20 (+0x34), the ref +0x68 and the two rows of six refs at +0x70 and +0xA0 (8 bytes apart) cleared (ClearRef
// (0x1FEF98)), the 12 bytes at +0x5C zeroed (memset (0x3124F4)) and the child 0x15 of the object at 0x339168 turned on
// (SetChildOn_15C (0x1B28A0)). Returns obj.
#include "ps2x_decomp.h"
namespace fn_001732c8 {
PS2X_DECOMP(0x1732C8, Construct_1732C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x60);
    call(rdram, ctx, runtime, 0x176030u);
    g.st32(obj + 0x3C, 0x695B00u);
    g.st32(obj + 0x34, 0x695B20u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x68});
    for (uint32_t i = 0; i < 6; ++i)
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x70 + i * 8});
    for (uint32_t i = 0; i < 6; ++i)
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xA0 + i * 8});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x5C, 0, 0xC});
    call(rdram, ctx, runtime, 0x1B28A0u, {g.ld32(0x339168u), 0x15});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_001732c8

// ===== 0x1733A0 HandleMessage15_1733A0 (was 001733a0_HandleMessage15_1733A0.cpp) =====
// 0x1733A0 HandleMessage15_1733A0(obj, msg): when msg->+0 is obj->+0x44 or obj->+0x68, func_1B0930
// (0x1B0930)(the object at 0x339168, 0x15, obj, 1, 1); else func_176148 (0x176148)(obj, msg) (the base class)
#include "ps2x_decomp.h"
namespace fn_001733a0 {
PS2X_DECOMP(0x1733A0, HandleMessage15_1733A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), id = g.ld32(arg(ctx, 1));
    setReg(ctx, 2, 0x340000u);
    if (id == g.ld32(o + 0x44) || id == g.ld32(o + 0x68))
    {
        setReg64(ctx, 6, obj);
        setReg64(ctx, 8, 1);
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0x15, o, 1});
    }
    else
    {
        call(rdram, ctx, runtime, 0x176148u);
    }
    retVoid(ctx);
}
} // namespace fn_001733a0

// ===== 0x1733F8 PlaySlotSound_1733F8 (was 001733f8_PlaySlotSound_1733F8.cpp) =====
// 0x1733F8 PlaySlotSound_1733F8(obj, i): when slot i of the sound handles at obj + 0x5C is set, plays the
// sound at 0x6B42D8 at obj's position: func_1FF460 (0x1FF460)(&{sound, &{handle, the 12-byte position from
// GetPart40_13C330 (0x13C330)(obj)}}), unless the sound is the "none" handle (the word at 0x701A70) or sound->+0 is 0
#include "ps2x_decomp.h"
namespace fn_001733f8 {
PS2X_DECOMP(0x1733F8, PlaySlotSound_1733F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t base = obj + 0x5C;
    const uint32_t slot = base + (arg(ctx, 1) << 2);
    setReg(ctx, 5, arg(ctx, 1) << 2);
    setReg(ctx, 2, base);
    if (g.ld32(slot) == 0)
    {
        retVoid(ctx);
        return;
    }
    const Frame frame(ctx, 0x40);
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u);
    // frame: +0 handle, +4..+0xF the position, +0x10 sound, +0x14 = &frame
    g.st32(frame.at(0), g.ld32(slot));
    for (uint32_t k = 0; k < 12; ++k)
        g.st8(frame.at(4 + k), g.ld8(pos + k));
    const uint32_t sound = g.ld32(0x6B42D8u), none = g.ld32(0x701A70u);
    setReg(ctx, 5, sound);
    setReg(ctx, 4, none);
    g.st32(frame.at(0x10), sound);
    g.st32(frame.at(0x14), frame.at(0));
    if (sound != none)
    {
        setReg(ctx, 2, g.ld32(sound));
        if (g.ld32(sound) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x10)});
    }
    retVoid(ctx);
}
} // namespace fn_001733f8

// ===== 0x173488 StopSlotSound_173488 (was 00173488_StopSlotSound_173488.cpp) =====
// 0x173488 StopSlotSound_173488(obj, i): for the sound slot i of the 8-byte slots at obj + 0x70:
// func_1691F0 (0x1691F0)(4, 0x695A80, 0, the slot's handle ? handle->+0x14 : 0), then stops the handle (func_1FF460
// (0x1FF460)(&{handle, 0})) unless it is the "none" handle (the word at 0x701A70) or handle->+0 is 0
#include "ps2x_decomp.h"
namespace fn_00173488 {
PS2X_DECOMP(0x173488, StopSlotSound_173488, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t slot = obj + (arg(ctx, 1) << 3);
    const Frame frame(ctx, 0x40);
    {
        const uint32_t handle = g.ld32(slot + 0x70);
        setReg(ctx, 2, handle);
        call(rdram, ctx, runtime, 0x1691F0u, {4, 0x695A80u, 0, handle != 0 ? g.ld32(handle + 0x14) : 0u});
    }
    const uint32_t handle = g.ld32(slot + 0x70), none = g.ld32(0x701A70u);
    setReg(ctx, 2, slot);
    setReg(ctx, 5, handle);
    setReg(ctx, 3, none);
    setReg(ctx, 4, 0x700000u);
    if (handle != none)
    {
        setReg(ctx, 2, g.ld32(handle));
        setReg(ctx, 4, frame.at(0));
        if (g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00173488

// ===== 0x173510 StopSlotSound_173510 (was 00173510_StopSlotSound_173510.cpp) =====
// 0x173510 StopSlotSound_173510(obj, i): for the sound slot i of the 8-byte slots at obj + 0xA0:
// func_1691F0 (0x1691F0)(4, 0x695AC0, 0, the slot's handle ? handle->+0x14 : 0), then stops the handle (func_1FF460
// (0x1FF460)(&{handle, 0})) unless it is the "none" handle (the word at 0x701A70) or handle->+0 is 0
#include "ps2x_decomp.h"
namespace fn_00173510 {
PS2X_DECOMP(0x173510, StopSlotSound_173510, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t slot = obj + (arg(ctx, 1) << 3);
    const Frame frame(ctx, 0x40);
    {
        const uint32_t handle = g.ld32(slot + 0xA0);
        setReg(ctx, 2, handle);
        call(rdram, ctx, runtime, 0x1691F0u, {4, 0x695AC0u, 0, handle != 0 ? g.ld32(handle + 0x14) : 0u});
    }
    const uint32_t handle = g.ld32(slot + 0xA0), none = g.ld32(0x701A70u);
    setReg(ctx, 2, slot);
    setReg(ctx, 5, handle);
    setReg(ctx, 3, none);
    setReg(ctx, 4, 0x700000u);
    if (handle != none)
    {
        setReg(ctx, 2, g.ld32(handle));
        setReg(ctx, 4, frame.at(0));
        if (g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00173510

// ===== 0x1735A0 DestroyStatics_1735A0 (was 001735a0_DestroyStatics_1735A0.cpp) =====
// 0x1735A0 DestroyStatics_1735A0(): the file's static destructor (called from the .dtors list): FileStatics_173208(1, 0xFFFF), the
// "destroy, all priorities" call of the file's statics function.
#include "ps2x_decomp.h"
namespace fn_001735a0 {
PS2X_DECOMP(0x1735A0, DestroyStatics_1735A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 4, 1u);
    setReg(ctx, 5, 0xFFFFu);
    call(rdram, ctx, runtime, 0x173208u, {}); // FileStatics_173208(1, 0xFFFF)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001735a0

// ===== 0x1735C0 StaticDestructors_1735C0 (was 001735c0_StaticDestructors_1735C0.cpp) =====
// 0x1735C0 StaticDestructors_1735C0(): runs the static destructors of one source file: func_173208 (0x173208)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001735c0 {
PS2X_DECOMP(0x1735C0, StaticDestructors_1735C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x173208u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001735c0

// ===== 0x1735E0 ReadRecords_1735E0 (was 001735e0_ReadRecords_1735E0.cpp) =====
// 0x1735E0 ReadRecords_1735E0(obj, src): base func_175E68 (0x175E68)(obj, src), then walks the chunk records (reader
// at the stack: InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF7B0); {size, type, data...} until a size of
// 0): type 0 sets obj->+0x5C and type 1 obj->+0x60 to func_206D58 (0x206D58)(data, 0); each step moves the cursor by
// the size and calls func_1FC320 (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_001735e0 {
PS2X_DECOMP(0x1735E0, ReadRecords_1735E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x175E68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF7B0u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type == 0 || type == 1)
        {
            call(rdram, ctx, runtime, 0x206D58u, {record + 8, 0});
            g.st32(obj + (type == 0 ? 0x5C : 0x60), reg(ctx, 2));
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_001735e0

// ===== 0x1736A8 FileStatics_1736A8 (was 001736a8_FileStatics_1736A8.cpp) =====
// 0x1736A8 FileStatics_1736A8(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF7B0 = func_1FC9A8 (0x1FC9A8)(0x695C50) and the
// pool
// at 0x6BF7B8 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x695C50, New173768_173720 (0x173720), 0x64));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_001736a8 {
PS2X_DECOMP(0x1736A8, FileStatics_1736A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF7B0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x695C50u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF7B8u, 0x695C50u, 0x173720u, 0x64});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF7B8u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_001736a8

// ===== 0x173720 New173768_173720 (was 00173720_New173768_173720.cpp) =====
// 0x173720 New173768_173720(owner): allocates 0x64 bytes (func_2023C0 (0x2023C0)(0x64, 2)),
// constructs it with func_173768 (0x173768)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00173720 {
PS2X_DECOMP(0x173720, New173768_173720, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x64, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x173768u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00173720

// ===== 0x173768 Construct_173768 (was 00173768_Construct_173768.cpp) =====
// 0x173768 Construct_173768(obj): a constructor: the base constructor func_176030 (0x176030)(obj), vtables
// +0x34 = 0x695BE8 and +0x3C = 0x695BC8, the 0x8 bytes at +0x5C cleared (memset), SetChildOn_15C (0x1B28A0)(the
// object at 0x339168, 0x17); returns obj
#include "ps2x_decomp.h"
namespace fn_00173768 {
PS2X_DECOMP(0x173768, Construct_173768, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x176030u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x34, 0x695BE8u);
    g.st32(o + 0x3C, 0x695BC8u);
    call(rdram, ctx, runtime, 0x3124F4u, {o + 0x5C, 0, 0x8});
    call(rdram, ctx, runtime, 0x1B28A0u, {g.ld32(0x339168u), 0x17});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00173768

// ===== 0x1737C8 Destroy_1737C8 (was 001737c8_Destroy_1737C8.cpp) =====
// 0x1737C8 Destroy_1737C8(obj, flags): a destructor: vtables +0x3C = 0x695BC8 and +0x34 = 0x695BE8; releases
// each of the 2 handles at +0x5C (func_202350 (0x202350)) that is set and clears it; SetChildOff_15C (0x1B28E0)(the
// object at 0x339168, 0x17); then the base destructor func_176088 (0x176088)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_001737c8 {
PS2X_DECOMP(0x1737C8, Destroy_1737C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(obj + 0x3C, 0x695BC8u);
    g.st32(obj + 0x34, 0x695BE8u);
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t handle = obj + 0x5C + 4 * i;
        if (g.ld32(handle) != 0)
        {
            call(rdram, ctx, runtime, 0x202350u, {g.ld32(handle)});
            g.st32(handle, 0);
        }
    }
    call(rdram, ctx, runtime, 0x1B28E0u, {g.ld32(0x339168u), 0x17});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x176088u);
    retVoid(ctx);
}
} // namespace fn_001737c8

// ===== 0x173860 HandleMessage17_173860 (was 00173860_HandleMessage17_173860.cpp) =====
// 0x173860 HandleMessage17_173860(obj, msg): when msg->+0 is obj->+0x44 (its own id), func_1B0930
// (0x1B0930)(the object at 0x339168, 0x17, obj, 1, 1); else func_176148 (0x176148)(obj, msg) (the base class);
// returns what that returns
#include "ps2x_decomp.h"
namespace fn_00173860 {
PS2X_DECOMP(0x173860, HandleMessage17_173860, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t own = g.ld32(static_cast<uint32_t>(obj) + 0x44);
    setReg(ctx, 3, own);
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(arg(ctx, 1)) == own)
    {
        setReg64(ctx, 6, obj);
        setReg64(ctx, 8, 1);
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0x17, static_cast<uint32_t>(obj), 1});
    }
    else
    {
        call(rdram, ctx, runtime, 0x176148u);
    }
    retVoid(ctx);
}
} // namespace fn_00173860

// ===== 0x1738B0 PlaySlotSound_1738B0 (was 001738b0_PlaySlotSound_1738B0.cpp) =====
// 0x1738B0 PlaySlotSound_1738B0(obj, i): when slot i of the sound handles at obj + 0x5C is set, plays the
// sound at 0x6B42D8 at obj's position: func_1FF460 (0x1FF460)(&{sound, &{handle, the 12-byte position from
// GetPart40_13C330 (0x13C330)(obj)}}), unless the sound is the "none" handle (the word at 0x701A70) or sound->+0 is 0
#include "ps2x_decomp.h"
namespace fn_001738b0 {
PS2X_DECOMP(0x1738B0, PlaySlotSound_1738B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t base = obj + 0x5C;
    const uint32_t slot = base + (arg(ctx, 1) << 2);
    setReg(ctx, 5, arg(ctx, 1) << 2);
    setReg(ctx, 2, base);
    if (g.ld32(slot) == 0)
    {
        retVoid(ctx);
        return;
    }
    const Frame frame(ctx, 0x40);
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u);
    // frame: +0 handle, +4..+0xF the position, +0x10 sound, +0x14 = &frame
    g.st32(frame.at(0), g.ld32(slot));
    for (uint32_t k = 0; k < 12; ++k)
        g.st8(frame.at(4 + k), g.ld8(pos + k));
    const uint32_t sound = g.ld32(0x6B42D8u), none = g.ld32(0x701A70u);
    setReg(ctx, 5, sound);
    setReg(ctx, 4, none);
    g.st32(frame.at(0x10), sound);
    g.st32(frame.at(0x14), frame.at(0));
    if (sound != none)
    {
        setReg(ctx, 2, g.ld32(sound));
        if (g.ld32(sound) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x10)});
    }
    retVoid(ctx);
}
} // namespace fn_001738b0

// ===== 0x173940 StaticConstructors_173940 (was 00173940_StaticConstructors_173940.cpp) =====
// 0x173940 StaticConstructors_173940(): runs the static constructors of one source file: func_1736A8 (0x1736A8)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00173940 {
PS2X_DECOMP(0x173940, StaticConstructors_173940, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1736A8u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00173940

// ===== 0x173960 StaticDestructors_173960 (was 00173960_StaticDestructors_173960.cpp) =====
// 0x173960 StaticDestructors_173960(): runs the static destructors of one source file: func_1736A8 (0x1736A8)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00173960 {
PS2X_DECOMP(0x173960, StaticDestructors_173960, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1736A8u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00173960

// ===== 0x173980 ReadRecords_173980 (was 00173980_ReadRecords_173980.cpp) =====
// 0x173980 ReadRecords_173980(obj, src): ReadRecords_175E68 (0x175E68)(obj, src), then opens the chunk reader at the
// stack (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF7C0)) and walks its records {size, type, data...}
// until a size of 0: types 0 / 1 / 2 / 3 copy their data (DuplicateString (0x206D58)(data, 0)) to obj+0x5C / +0x60 /
// +0x64 / +0x68. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the
// last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_00173980 {
PS2X_DECOMP(0x173980, ReadRecords_173980, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x60);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x175E68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF7C0u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type <= 3)
        {
            // a2 is left as it was
            setReg(ctx, 4, record + 8);
            setReg(ctx, 5, 0);
            g.st32(obj + 0x5C + type * 4, call(rdram, ctx, runtime, 0x206D58u));
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00173980

// ===== 0x173A90 FileStatics_173A90 (was 00173a90_FileStatics_173A90.cpp) =====
// 0x173A90 FileStatics_173A90(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF7C0 = func_1FC9A8 (0x1FC9A8)(0x695D10) and the
// pool
// at 0x6BF7C8 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x695D10, New173B50_173B08 (0x173B08), 0x6C));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00173a90 {
PS2X_DECOMP(0x173A90, FileStatics_173A90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF7C0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x695D10u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF7C8u, 0x695D10u, 0x173B08u, 0x6C});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF7C8u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00173a90

// ===== 0x173B08 New173B50_173B08 (was 00173b08_New173B50_173B08.cpp) =====
// 0x173B08 New173B50_173B08(owner): allocates 0x6C bytes (func_2023C0 (0x2023C0)(0x6C, 2)),
// constructs it with func_173B50 (0x173B50)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00173b08 {
PS2X_DECOMP(0x173B08, New173B50_173B08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x6C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x173B50u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00173b08

// ===== 0x173B50 Construct_173B50 (was 00173b50_Construct_173B50.cpp) =====
// 0x173B50 Construct_173B50(obj): a constructor: the base constructor func_176030 (0x176030)(obj), vtables
// +0x34 = 0x695CA8 and +0x3C = 0x695C88, the 0x10 bytes at +0x5C cleared (memset), SetChildOn_15C (0x1B28A0)(the
// object at 0x339168, 0x14); returns obj
#include "ps2x_decomp.h"
namespace fn_00173b50 {
PS2X_DECOMP(0x173B50, Construct_173B50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x176030u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x34, 0x695CA8u);
    g.st32(o + 0x3C, 0x695C88u);
    call(rdram, ctx, runtime, 0x3124F4u, {o + 0x5C, 0, 0x10});
    call(rdram, ctx, runtime, 0x1B28A0u, {g.ld32(0x339168u), 0x14});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00173b50

// ===== 0x173BB0 Destroy_173BB0 (was 00173bb0_Destroy_173BB0.cpp) =====
// 0x173BB0 Destroy_173BB0(obj, flags): a destructor: vtables +0x3C = 0x695C88 and +0x34 = 0x695CA8; releases
// each of the 4 handles at +0x5C (func_202350 (0x202350)) that is set and clears it; SetChildOff_15C (0x1B28E0)(the
// object at 0x339168, 0x14); then the base destructor func_176088 (0x176088)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_00173bb0 {
PS2X_DECOMP(0x173BB0, Destroy_173BB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(obj + 0x3C, 0x695C88u);
    g.st32(obj + 0x34, 0x695CA8u);
    for (uint32_t i = 0; i < 4; ++i)
    {
        const uint32_t handle = obj + 0x5C + 4 * i;
        if (g.ld32(handle) != 0)
        {
            call(rdram, ctx, runtime, 0x202350u, {g.ld32(handle)});
            g.st32(handle, 0);
        }
    }
    call(rdram, ctx, runtime, 0x1B28E0u, {g.ld32(0x339168u), 0x14});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x176088u);
    retVoid(ctx);
}
} // namespace fn_00173bb0

// ===== 0x173C48 HandleMessage14_173C48 (was 00173c48_HandleMessage14_173C48.cpp) =====
// 0x173C48 HandleMessage14_173C48(obj, msg): when msg->+0 is obj->+0x44 (its own id), func_1B0930
// (0x1B0930)(the object at 0x339168, 0x14, obj, 1, 1); else func_176148 (0x176148)(obj, msg) (the base class);
// returns what that returns
#include "ps2x_decomp.h"
namespace fn_00173c48 {
PS2X_DECOMP(0x173C48, HandleMessage14_173C48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t own = g.ld32(static_cast<uint32_t>(obj) + 0x44);
    setReg(ctx, 3, own);
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(arg(ctx, 1)) == own)
    {
        setReg64(ctx, 6, obj);
        setReg64(ctx, 8, 1);
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0x14, static_cast<uint32_t>(obj), 1});
    }
    else
    {
        call(rdram, ctx, runtime, 0x176148u);
    }
    retVoid(ctx);
}
} // namespace fn_00173c48

// ===== 0x173C98 PlaySlotSound_173C98 (was 00173c98_PlaySlotSound_173C98.cpp) =====
// 0x173C98 PlaySlotSound_173C98(obj, i): when slot i of the sound handles at obj + 0x5C is set, plays the
// sound at 0x6B42D8 at obj's position: func_1FF460 (0x1FF460)(&{sound, &{handle, the 12-byte position from
// GetPart40_13C330 (0x13C330)(obj)}}), unless the sound is the "none" handle (the word at 0x701A70) or sound->+0 is 0
#include "ps2x_decomp.h"
namespace fn_00173c98 {
PS2X_DECOMP(0x173C98, PlaySlotSound_173C98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t base = obj + 0x5C;
    const uint32_t slot = base + (arg(ctx, 1) << 2);
    setReg(ctx, 5, arg(ctx, 1) << 2);
    setReg(ctx, 2, base);
    if (g.ld32(slot) == 0)
    {
        retVoid(ctx);
        return;
    }
    const Frame frame(ctx, 0x40);
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u);
    // frame: +0 handle, +4..+0xF the position, +0x10 sound, +0x14 = &frame
    g.st32(frame.at(0), g.ld32(slot));
    for (uint32_t k = 0; k < 12; ++k)
        g.st8(frame.at(4 + k), g.ld8(pos + k));
    const uint32_t sound = g.ld32(0x6B42D8u), none = g.ld32(0x701A70u);
    setReg(ctx, 5, sound);
    setReg(ctx, 4, none);
    g.st32(frame.at(0x10), sound);
    g.st32(frame.at(0x14), frame.at(0));
    if (sound != none)
    {
        setReg(ctx, 2, g.ld32(sound));
        if (g.ld32(sound) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x10)});
    }
    retVoid(ctx);
}
} // namespace fn_00173c98

// ===== 0x173D28 StaticConstructors_173D28 (was 00173d28_StaticConstructors_173D28.cpp) =====
// 0x173D28 StaticConstructors_173D28(): runs the static constructors of one source file: func_173A90 (0x173A90)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00173d28 {
PS2X_DECOMP(0x173D28, StaticConstructors_173D28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x173A90u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00173d28

// ===== 0x173D48 StaticDestructors_173D48 (was 00173d48_StaticDestructors_173D48.cpp) =====
// 0x173D48 StaticDestructors_173D48(): runs the static destructors of one source file: func_173A90 (0x173A90)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00173d48 {
PS2X_DECOMP(0x173D48, StaticDestructors_173D48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x173A90u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00173d48

// ===== 0x173D68 ReadRecords_173D68 (was 00173d68_ReadRecords_173D68.cpp) =====
// 0x173D68 ReadRecords_173D68(obj, src): the base ReadRecords_175E68 (0x175E68)(obj, src), then two passes over src
// with the chunk reader (InitPair_1FC320 (0x1FC700)(&reader, src, tag)). Pass 1 (tag = the word 0x6BF7D0; jump table
// 0x695DA0): types 0-4 copy the data string to obj+0x5C..+0x6C (DuplicateString (0x206D58)(data, 0)). Pass 2 (tag =
// the word 0x701A68): a type 0 record names a resource (FindByKey16 (0x2018F0)(data, &kind, 0, &label)); when the
// hook in 0x7310B0 (0x695D68, kind) answers 0 and the label is "0x695D78" (StrEqualNoCase (0x1971A0)), it looks the
// name up with func_163568 (0x163568)(the word 0x338668, data, 0x695D90, 0, 1) and, for a found object whose +0x660
// is set, stores its +0x40 in obj+0xE8. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)
// (&reader, 1). v0 = the last cursor of pass 2 (0x730000 without records).
#include "ps2x_decomp.h"
namespace fn_00173d68 {
PS2X_DECOMP(0x173D68, ReadRecords_173D68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    call(rdram, ctx, runtime, 0x175E68u);
    const auto next = [&](uint32_t reader) {
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        return g.ld32(reader);
    };

    // pass 1: the five strings
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {reader, src, g.ld32(0x6BF7D0u)});
    if (g.ld32(g.ld32(reader)) != 0)
    {
        uint32_t cursor;
        do
        {
            const uint32_t record = g.ld32(reader);
            const uint32_t type = g.ld32(record + 4);
            setReg(ctx, 2, 0x690000u);
            if (type < 5)
                g.st32(obj + 0x5C + 4 * type, call(rdram, ctx, runtime, 0x206D58u, {record + 8, 0}));
            cursor = next(reader);
        } while (g.ld32(cursor) != 0);
    }

    // pass 2: the linked object
    const uint32_t reader2 = frame.at(0x10), kind = frame.at(0x20), label = frame.at(0x24);
    call(rdram, ctx, runtime, 0x1FC700u, {reader2, src, g.ld32(0x701A68u)});
    if (g.ld32(g.ld32(reader2)) == 0)
        return ret(ctx, 0x730000u); // the lui left in v0
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader2);
        if (g.ld32(record + 4) == 0)
        {
            const uint32_t data = record + 8;
            if (call(rdram, ctx, runtime, 0x2018F0u, {data, kind, 0, label}) != 0 &&
                call(rdram, ctx, runtime, g.ld32(0x7310B0u), {0x695D68u, g.ld32(kind)}) == 0)
            {
                const uint32_t text = g.ld32(label);
                if (text != 0 && call(rdram, ctx, runtime, 0x1971A0u, {0x695D78u, text}) != 0)
                {
                    const uint32_t found = call(rdram, ctx, runtime, 0x163568u, {g.ld32(0x338668u), data, 0x695D90u, 0, 1});
                    if (found != 0 && g.ld32(found + 0x660) != 0)
                        g.st32(obj + 0xE8, g.ld32(found + 0x40));
                }
            }
        }
        cursor = next(reader2);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00173d68

// ===== 0x173FB0 FileStatics_173FB0 (was 00173fb0_FileStatics_173FB0.cpp) =====
// 0x173FB0 FileStatics_173FB0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF7D0 = func_1FC9A8 (0x1FC9A8)(0x695E40) and the
// pool
// at 0x6BF7D8 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x695E40, New174070_174028 (0x174028), 0xEC));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00173fb0 {
PS2X_DECOMP(0x173FB0, FileStatics_173FB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF7D0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x695E40u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF7D8u, 0x695E40u, 0x174028u, 0xEC});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF7D8u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00173fb0

// ===== 0x174028 New174070_174028 (was 00174028_New174070_174028.cpp) =====
// 0x174028 New174070_174028(owner): allocates 0xEC bytes (func_2023C0 (0x2023C0)(0xEC, 2)),
// constructs it with func_174070 (0x174070)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00174028 {
PS2X_DECOMP(0x174028, New174070_174028, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xEC, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x174070u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00174028

// ===== 0x174070 Construct_174070 (was 00174070_Construct_174070.cpp) =====
// 0x174070 Construct_174070(obj, src): the base Construct_176030 (0x176030)(obj), the vtables 0x695DD8 (+0x34) and
// 0x695DB8 (+0x3C), 20 bytes at +0x5C zeroed (memset (0x3124F4)), the child 0x19 of the object at 0x339168 turned on
// (SetChildOn_15C (0x1B28A0)) and +0xE8 = 0. Then five 0x18-byte slots from +0x70 each get the part
// func_1FE428 (0x1FE428)(src, 0x695D58, i) (+0) and its data + 0x10 (+4); the first part's data also goes to
// FindChildFrames_174148 (0x174148)(obj, data, 0). Returns obj.
#include "ps2x_decomp.h"
namespace fn_00174070 {
PS2X_DECOMP(0x174070, Construct_174070, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), src = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x60);
    call(rdram, ctx, runtime, 0x176030u);
    g.st32(obj + 0x34, 0x695DD8u);
    g.st32(obj + 0x3C, 0x695DB8u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x5C, 0, 0x14});
    call(rdram, ctx, runtime, 0x1B28A0u, {g.ld32(0x339168u), 0x19});
    g.st32(obj + 0xE8, 0);
    for (uint32_t i = 0, slot = obj + 0x70; i < 5; ++i, slot += 0x18)
    {
        setReg64(ctx, 4, src);
        setReg(ctx, 5, 0x695D58u);
        setReg(ctx, 6, i);
        call(rdram, ctx, runtime, 0x1FE428u);
        const uint32_t part = reg(ctx, 2), data = g.ld32(part + 4);
        g.st32(slot, part);
        g.st32(slot + 4, data + 0x10);
        if (i == 0)
        {
            setReg64(ctx, 4, objWhole);
            setReg(ctx, 5, data);
            setReg(ctx, 6, 0);
            call(rdram, ctx, runtime, 0x174148u);
        }
    }
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_00174070

// ===== 0x174148 FindChildFrames_174148 (was 00174148_FindChildFrames_174148.cpp) =====
// 0x174148 FindChildFrames_174148(obj, frame, row): for the numbers 1 to 4, looks through frame's children for that
// number (RwFrameForAllChildren (0x2266F0)(frame, 0x1743A8, &{found = 0, number})) and stores what was found in
// obj->+0x78 + row * 0x18 + 4 * (number - 1)
#include "ps2x_decomp.h"
namespace fn_00174148 {
PS2X_DECOMP(0x174148, FindChildFrames_174148, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t frameWhole = reg64(ctx, 5);
    uint32_t slot = arg(ctx, 2) * 0x18u + (arg(ctx, 0) + 0x78);
    const Frame frame(ctx, 0x60);
    for (uint32_t number = 1; number <= 4; ++number)
    {
        g.st32(frame.at(0), 0);
        g.st32(frame.at(4), number);
        setReg64(ctx, 4, frameWhole);
        setReg(ctx, 5, 0x1743A8u);
        setReg(ctx, 6, frame.at(0));
        call(rdram, ctx, runtime, 0x2266F0u);
        g.st32(slot, g.ld32(frame.at(0)));
        slot += 4;
    }
    ret(ctx, 0);
}
} // namespace fn_00174148

// ===== 0x1741D0 Destroy_1741D0 (was 001741d0_Destroy_1741D0.cpp) =====
// 0x1741D0 Destroy_1741D0(obj, flags): a destructor: vtables +0x3C = 0x695DB8 and +0x34 = 0x695DD8; releases
// each of the 5 handles at +0x5C (func_202350 (0x202350)) that is set and clears it; SetChildOff_15C (0x1B28E0)(the
// object at 0x339168, 0x19); then the base destructor func_176088 (0x176088)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_001741d0 {
PS2X_DECOMP(0x1741D0, Destroy_1741D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(obj + 0x3C, 0x695DB8u);
    g.st32(obj + 0x34, 0x695DD8u);
    for (uint32_t i = 0; i < 5; ++i)
    {
        const uint32_t handle = obj + 0x5C + 4 * i;
        if (g.ld32(handle) != 0)
        {
            call(rdram, ctx, runtime, 0x202350u, {g.ld32(handle)});
            g.st32(handle, 0);
        }
    }
    call(rdram, ctx, runtime, 0x1B28E0u, {g.ld32(0x339168u), 0x19});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x176088u);
    retVoid(ctx);
}
} // namespace fn_001741d0

// ===== 0x174268 HandleMessage19_174268 (was 00174268_HandleMessage19_174268.cpp) =====
// 0x174268 HandleMessage19_174268(obj, msg): when msg->+0 is obj->+0x44 (its own id), func_1B0930
// (0x1B0930)(the object at 0x339168, 0x19, obj, 1, 1); else func_176148 (0x176148)(obj, msg) (the base class);
// returns what that returns
#include "ps2x_decomp.h"
namespace fn_00174268 {
PS2X_DECOMP(0x174268, HandleMessage19_174268, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t own = g.ld32(static_cast<uint32_t>(obj) + 0x44);
    setReg(ctx, 3, own);
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(arg(ctx, 1)) == own)
    {
        setReg64(ctx, 6, obj);
        setReg64(ctx, 8, 1);
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0x19, static_cast<uint32_t>(obj), 1});
    }
    else
    {
        call(rdram, ctx, runtime, 0x176148u);
    }
    retVoid(ctx);
}
} // namespace fn_00174268

// ===== 0x1742B8 PlaySlotSound_1742B8 (was 001742b8_PlaySlotSound_1742B8.cpp) =====
// 0x1742B8 PlaySlotSound_1742B8(obj, i): when slot i of the sound handles at obj + 0x5C is set, plays the
// sound at 0x6B42D8 at obj's position: func_1FF460 (0x1FF460)(&{sound, &{handle, the 12-byte position from
// GetPart40_13C330 (0x13C330)(obj)}}), unless the sound is the "none" handle (the word at 0x701A70) or sound->+0 is 0
#include "ps2x_decomp.h"
namespace fn_001742b8 {
PS2X_DECOMP(0x1742B8, PlaySlotSound_1742B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t base = obj + 0x5C;
    const uint32_t slot = base + (arg(ctx, 1) << 2);
    setReg(ctx, 5, arg(ctx, 1) << 2);
    setReg(ctx, 2, base);
    if (g.ld32(slot) == 0)
    {
        retVoid(ctx);
        return;
    }
    const Frame frame(ctx, 0x40);
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u);
    // frame: +0 handle, +4..+0xF the position, +0x10 sound, +0x14 = &frame
    g.st32(frame.at(0), g.ld32(slot));
    for (uint32_t k = 0; k < 12; ++k)
        g.st8(frame.at(4 + k), g.ld8(pos + k));
    const uint32_t sound = g.ld32(0x6B42D8u), none = g.ld32(0x701A70u);
    setReg(ctx, 5, sound);
    setReg(ctx, 4, none);
    g.st32(frame.at(0x10), sound);
    g.st32(frame.at(0x14), frame.at(0));
    if (sound != none)
    {
        setReg(ctx, 2, g.ld32(sound));
        if (g.ld32(sound) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x10)});
    }
    retVoid(ctx);
}
} // namespace fn_001742b8

// ===== 0x174348 CallOnEntry70_174348 (was 00174348_CallOnEntry70_174348.cpp) =====
// 0x174348 CallOnEntry70_174348(table, i): entry i of the 0x18-byte entries of table: func_255658
// (0x255658)(entry->+0x70) when that is set, returning what that returns; else returns 0
#include "ps2x_decomp.h"
namespace fn_00174348 {
PS2X_DECOMP(0x174348, CallOnEntry70_174348, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t entry = arg(ctx, 1) * 0x18u + arg(ctx, 0);
    setReg(ctx, 3, arg(ctx, 1) * 0x18u);
    const uint32_t target = g.ld32(entry + 0x70);
    setReg(ctx, 4, target);
    setReg64(ctx, 2, 0);
    if (target != 0)
        call(rdram, ctx, runtime, 0x255658u);
    retVoid(ctx);
}
} // namespace fn_00174348

// ===== 0x174380 GetEntry18Word74 (was 00174380_GetEntry18Word74.cpp) =====
// 0x174380 GetEntry18Word74(value, value2): the word at +0x74 of entry value2 (24 bytes each) of value.
#include "ps2x_decomp.h"
namespace fn_00174380 {
PS2X_DECOMP(0x174380, GetEntry18Word74, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    ret(ctx, g.ld32((value2 * 24u) + value + 0x74));
}
} // namespace fn_00174380

// ===== 0x174398 GetWord78 (was 00174398_GetWord78.cpp) =====
// 0x174398 GetWord78(value, value2): word value2 of the array at value+0x78.
#include "ps2x_decomp.h"
namespace fn_00174398 {
PS2X_DECOMP(0x174398, GetWord78, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    ret(ctx, g.ld32(value + (value2 << 2) + 0x78));
}
} // namespace fn_00174398

// ===== 0x1743A8 Collect_1743A8 (was 001743a8_Collect_1743A8.cpp) =====
// 0x1743A8 Collect_1743A8(obj, out): when func_2506C8 (0x2506C8)(obj, out) is out->+4, out->+0 = obj; else
// the search goes on into obj's children: func_2266F0 (0x2266F0)(obj, Collect_1743A8, out); returns obj
#include "ps2x_decomp.h"
namespace fn_001743a8 {
PS2X_DECOMP(0x1743A8, Collect_1743A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t out = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x2506C8u);
    if (reg64(ctx, 2) == sext(g.ld32(out + 4)))
        g.st32(out, static_cast<uint32_t>(obj));
    else
        call(rdram, ctx, runtime, 0x2266F0u, {static_cast<uint32_t>(obj), 0x1743A8u, out});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001743a8

// ===== 0x174400 StaticConstructors_174400 (was 00174400_StaticConstructors_174400.cpp) =====
// 0x174400 StaticConstructors_174400(): runs the static constructors of one source file: func_173FB0 (0x173FB0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00174400 {
PS2X_DECOMP(0x174400, StaticConstructors_174400, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x173FB0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00174400

// ===== 0x174420 StaticDestructors_174420 (was 00174420_StaticDestructors_174420.cpp) =====
// 0x174420 StaticDestructors_174420(): runs the static destructors of one source file: func_173FB0 (0x173FB0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00174420 {
PS2X_DECOMP(0x174420, StaticDestructors_174420, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x173FB0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00174420

// ===== 0x174440 ReadRecords_174440 (was 00174440_ReadRecords_174440.cpp) =====
// 0x174440 ReadRecords_174440(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF7E0)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x695E50): type 0 AssignRef1FECD8 (0x1FF3D0)(obj+0x38, obj+0x44, data, 0), types 1-3
// Call1FEB08Then1FE690 (0x1FF380)(obj+0x4C / +0x54 / +0x5C, data, 0), types 4-7 keep DuplicateString (0x206D58)
// (data, 0) in obj+0x64 + 4*(type-4). Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)
// (&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_00174440 {
PS2X_DECOMP(0x174440, ReadRecords_174440, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF7E0u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4), data = record + 8;
        setReg(ctx, 2, 0x690000u);
        if (type == 0)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, data, 0});
        else if (type < 4)
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x4C + (type - 1) * 8, data, 0});
        else if (type < 8)
            g.st32(obj + 0x64 + (type - 4) * 4, call(rdram, ctx, runtime, 0x206D58u, {data, 0}));
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00174440

// ===== 0x1745A0 FileStatics_1745A0 (was 001745a0_FileStatics_1745A0.cpp) =====
// 0x1745A0 FileStatics_1745A0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF7E0 = func_1FC9A8 (0x1FC9A8)(0x695ED8) and the
// pool
// at 0x6BF7E8 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x695ED8, New174660_174618 (0x174618), 0x74));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_001745a0 {
PS2X_DECOMP(0x1745A0, FileStatics_1745A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF7E0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x695ED8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF7E8u, 0x695ED8u, 0x174618u, 0x74});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF7E8u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_001745a0

// ===== 0x174618 New174660_174618 (was 00174618_New174660_174618.cpp) =====
// 0x174618 New174660_174618(owner): allocates 0x74 bytes (func_2023C0 (0x2023C0)(0x74, 2)),
// constructs it with func_174660 (0x174660)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00174618 {
PS2X_DECOMP(0x174618, New174660_174618, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x74, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x174660u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00174618

// ===== 0x174660 Construct_174660 (was 00174660_Construct_174660.cpp) =====
// 0x174660 Construct_174660(obj): base constructor func_13C168 (0x13C168)(obj), vtables +0x3C = 0x695E70 and
// +0x34 = 0x695E90, the refs at +0x44 +0x4C +0x54 +0x5C cleared (ClearRef (0x1FEF98)), +0x64 ... +0x70 = 0, then
// SetChildOn_15C (0x1B28A0)(the word 0x339168, 0x10); returns obj
#include "ps2x_decomp.h"
namespace fn_00174660 {
PS2X_DECOMP(0x174660, Construct_174660, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x695E70u);
    g.st32(obj + 0x34, 0x695E90u);
    for (uint32_t ref = 0x44; ref <= 0x5C; ref += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + ref});
    for (uint32_t field = 0x64; field <= 0x70; field += 4)
        g.st32(obj + field, 0);
    call(rdram, ctx, runtime, 0x1B28A0u, {g.ld32(0x339168u), 0x10});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_00174660

// ===== 0x1746E0 Destruct_1746E0 (was 001746e0_Destruct_1746E0.cpp) =====
// 0x1746E0 Destruct_1746E0(obj, flags): vtables 0x695E70 (+0x3C) / 0x695E90 (+0x34), frees the blocks +0x64..+0x70
// that are set (OperatorDelete 0x2022E0, then cleared), unregisters +0x44 from the list +0x38 (ReleaseRef 0x1FEC30),
// clears the refs +0x44..+0x5C (func_1FEB08 0x1FEB08), SetChildOff_15C (0x1B28E0)(0x339168, 0x10), deletes the refs
// (DeletingDtor_1FEFB0 0x1FEFB0 with 2) and ends with Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_001746e0 {
PS2X_DECOMP(0x1746E0, Destruct_1746E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x70);
    setReg(ctx, 2, 0x695E70u);
    setReg(ctx, 3, 0x695E90u);
    g.st32(obj + 0x3C, 0x695E70u);
    g.st32(obj + 0x34, 0x695E90u);
    for (uint32_t off : {0x64u, 0x68u, 0x6Cu, 0x70u})
    {
        const uint32_t block = g.ld32(obj + off);
        setReg(ctx, 4, block);
        if (block != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u, {block});
            g.st32(obj + off, 0);
        }
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    for (uint32_t off : {0x44u, 0x4Cu, 0x54u, 0x5Cu})
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + off});
    call(rdram, ctx, runtime, 0x1B28E0u, {g.ld32(0x339168u), 0x10});
    for (uint32_t off : {0x5Cu, 0x54u, 0x4Cu, 0x44u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_001746e0

// ===== 0x174828 HandleMessage10_174828 (was 00174828_HandleMessage10_174828.cpp) =====
// 0x174828 HandleMessage10_174828(obj, msg): first the base class (func_13C2F0 (0x13C2F0)(obj,
// msg)), then when msg->+0 is obj->+0x44 (its own id), func_1B0930 (0x1B0930)(the object at 0x339168, 0x10, obj, 1,
// 1)
#include "ps2x_decomp.h"
namespace fn_00174828 {
PS2X_DECOMP(0x174828, HandleMessage10_174828, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t own = g.ld32(static_cast<uint32_t>(obj) + 0x44);
    setReg(ctx, 2, own);
    if (g.ld32(msg) == own)
    {
        setReg64(ctx, 6, obj);
        setReg64(ctx, 8, 1);
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0x10, static_cast<uint32_t>(obj), 1});
    }
    retVoid(ctx);
}
} // namespace fn_00174828

// ===== 0x174888 StopSound4C_174888 (was 00174888_StopSound4C_174888.cpp) =====
// 0x174888 StopSound4C_174888(obj): when the half-word at obj + 0x52 is set, stops the sound handle at
// obj + 0x4C
#include "ps2x_decomp.h"
namespace fn_00174888 {
PS2X_DECOMP(0x174888, StopSound4C_174888, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t on = static_cast<uint32_t>(static_cast<int16_t>(g.ld16(obj + 0x52)));
    setReg(ctx, 2, on);
    if (on != 0)
    {
        const uint32_t handle = g.ld32(obj + 0x4C);
        setReg(ctx, 2, g.ld32(0x701A70u));
        if (handle != g.ld32(0x701A70u))
        {
            setReg(ctx, 2, g.ld32(handle));
            if (g.ld32(handle) != 0)
            {
                const Frame frame(ctx, 0x20);
                g.st32(frame.at(0), handle);
                g.st32(frame.at(4), 0);
                call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
            }
        }
    }
    retVoid(ctx);
}
} // namespace fn_00174888

// ===== 0x1748D8 StopSound54or5C_1748D8 (was 001748d8_StopSound54or5C_1748D8.cpp) =====
// 0x1748D8 StopSound54or5C_1748D8(obj, which): stops the sound handle obj->+0x5C (which != 0) or obj->+0x54
// (which == 0) with func_1FF460 (0x1FF460)(&{handle, 0}); not for the "none" handle at 0x701A70 or when handle->+0
// is 0
#include "ps2x_decomp.h"
namespace fn_001748d8 {
PS2X_DECOMP(0x1748D8, StopSound54or5C_1748D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    const uint32_t handle = g.ld32(obj + (reg64(ctx, 5) != 0 ? 0x5C : 0x54));
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 3, 0x700000u);
    setReg(ctx, 2, none);
    if (handle != none)
    {
        setReg(ctx, 2, g.ld32(handle));
        if (g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    retVoid(ctx);
}
} // namespace fn_001748d8

// ===== 0x174958 PlayHandleSound_174958 (was 00174958_PlayHandleSound_174958.cpp) =====
// 0x174958 PlayHandleSound_174958(obj): when obj's sound handle at +0x68 is set, plays the sound at
// 0x6B42D8 at obj's position: func_1FF460 (0x1FF460)(&{sound, &{handle, the 12-byte position from GetPart40_13C330
// (0x13C330)(obj)}}), unless the sound is the "none" handle (the word at 0x701A70) or sound->+0 is 0
#include "ps2x_decomp.h"
namespace fn_00174958 {
PS2X_DECOMP(0x174958, PlayHandleSound_174958, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0x68));
    if (g.ld32(obj + 0x68) == 0)
    {
        retVoid(ctx);
        return;
    }
    const Frame frame(ctx, 0x40);
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u);
    // frame: +0 handle, +4..+0xF the position, +0x10 sound, +0x14 = &frame
    g.st32(frame.at(0), g.ld32(obj + 0x68));
    for (uint32_t k = 0; k < 12; ++k)
        g.st8(frame.at(4 + k), g.ld8(pos + k));
    const uint32_t sound = g.ld32(0x6B42D8u), none = g.ld32(0x701A70u);
    setReg(ctx, 5, sound);
    setReg(ctx, 4, none);
    setReg(ctx, 6, g.ld32(pos + 8));
    g.st32(frame.at(0x10), sound);
    g.st32(frame.at(0x14), frame.at(0));
    if (sound != none)
    {
        setReg(ctx, 2, g.ld32(sound));
        if (g.ld32(sound) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x10)});
    }
    retVoid(ctx);
}
} // namespace fn_00174958
