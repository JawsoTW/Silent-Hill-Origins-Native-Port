// Hand-written game functions 0x2D6988 to 0x2D9AD0 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x2D6988 IncrementField6C
//   0x2D69A0 GetField4_2D69A0
//   0x2D69A8 Record60At
//   0x2D69C0 FindFarthestSupport
//   0x2D6B10 ReturnTrue2D6B10
//   0x2D6B18 Init6AEDD0
//   0x2D6B48 ReturnFalse2D6B48
//   0x2D6B50 InitScaleAndClear
//   0x2D6B90 ReturnFalse2D6B90
//   0x2D6B98 ReturnFalse2D6B98
//   0x2D6BA0 ReturnFalse2D6BA0
//   0x2D6BA8 ReturnFalse2D6BA8
//   0x2D6BB0 ReturnFalse2D6BB0
//   0x2D6BB8 ReturnZeroFloat2D6BB8
//   0x2D6BC8 ReturnFalse2D6BC8
//   0x2D6BD0 Call2A9CC0ForData
//   0x2D6C00 Register2AD1F8
//   0x2D6C50 UpdateBoneMatrix
//   0x2D6D00 AddInstance
//   0x2D6D78 ReleaseAndDecrement
//   0x2D6DC0 CreateObject34
//   0x2D6E18 ReleaseAndFree
//   0x2D6E50 ConstructLinkedObject
//   0x2D6EC8 ReleaseObject2D6EC8
//   0x2D6EF8 SetRef4
//   0x2D6F48 AddCounts2D6F48
//   0x2D6FB0 CreateObject54
//   0x2D7000 DestroyUnlessField50
//   0x2D7048 CreateModel4C
//   0x2D70A0 ReleaseWhenCountZero2D70A0
//   0x2D70E8 LoadEffectFile
//   0x2D71C0 Call2D6BD0
//   0x2D71E0 Forward2D71E0To2D6C00
//   0x2D7200 Forward2D7200To2D6C50
//   0x2D7228 RegisterCollisionPlugin
//   0x2D7278 SetAttachedChild
//   0x2D72F8 Call2D6C50AndRelease30
//   0x2D7338 ClearSlotAtGlobalOffset
//   0x2D7350 ReturnSelf2D7350
//   0x2D7358 ReturnSelf2D7358
//   0x2D7360 SetupInstanceParts
//   0x2D7918 UpdateBones2D7918
//   0x2D7AB8 GetModelBoundsA
//   0x2D7B98 UpdateModelBoundsA
//   0x2D7C88 ReleaseModelInstanceA
//   0x2D7D88 InitTransformSetSized
//   0x2D80F8 ReadMeshBlock2D80F8
//   0x2D8338 DestroyUnlessOwned2D8380
//   0x2D8380 ReleaseModelDataA
//   0x2D84A0 LoadVersionedFile2D80F8
//   0x2D8520 InstallCollisionHook
//   0x2D8540 Call2D7918AndRelease34
//   0x2D8588 Call2D7AB8
//   0x2D85A8 Forward2D85A8To2D7B98
//   0x2D85C8 Forward2D85C8To2D7918
//   0x2D85E8 SetupInstanceParts2
//   0x2D8BA0 UpdateBones2D8BA0
//   0x2D8D40 GetModelBoundsB
//   0x2D8E20 UpdateModelBoundsB
//   0x2D8F10 ReleaseModelInstanceB
//   0x2D9000 AddCounts2D9000
//   0x2D9088 InitTransformSet
//   0x2D9390 ReadMeshBlockChecked2D9390
//   0x2D9610 DestroyUnlessOwned2D9658
//   0x2D9658 ReleaseModelDataB
//   0x2D9738 LoadVersionedFile2D9390
//   0x2D9800 CallChannelUpdate
//   0x2D9820 Forward2D9820To2D8E20
//   0x2D9840 Forward2D9840To2D8BA0
//   0x2D9860 InstallHandler2D9880
//   0x2D9880 Call2D8BA0AndRelease34
//   0x2D98D0 InitChannelPool
//   0x2D9930 FreeAllInRing7040
//   0x2D9990 CreateSoundRef
//   0x2D9AD0 ReleaseSoundRef

// ===== 0x2D6988 IncrementField6C (was 002d6988_IncrementField6C.cpp) =====
// 0x2D6988 IncrementField6C(obj): obj+0x6C += 1; returns obj.
#include "ps2x_decomp.h"
namespace fn_002d6988 {
PS2X_DECOMP(0x2D6988, IncrementField6C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0x6C) + 1;
    g.st32(obj + 0x6C, t1);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_002d6988

// ===== 0x2D69A0 GetField4_2D69A0 (was 002d69a0_GetField4_2D69A0.cpp) =====
// 0x2D69A0 GetField4_2D69A0(obj): the word at +4 of the object.
#include "ps2x_decomp.h"
namespace fn_002d69a0 {
PS2X_DECOMP(0x2D69A0, GetField4_2D69A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 4));
}
} // namespace fn_002d69a0

// ===== 0x2D69A8 Record60At (was 002d69a8_Record60At.cpp) =====
// 0x2D69A8 Record60At(table, i): the address of the i-th 0x60-byte record of the array at table->+0.
#include "ps2x_decomp.h"
namespace fn_002d69a8 {
PS2X_DECOMP(0x2D69A8, Record60At, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0)) + arg(ctx, 1) * 0x60u);
}
} // namespace fn_002d69a8

// ===== 0x2D69C0 FindFarthestSupport (was 002d69c0_FindFarthestSupport.cpp) =====
// 0x2D69C0 FindFarthestSupport (list, dir, out): for each shape of the list (+0 array of 0x60-byte entries, count +4) asks 0x2A9890(shape, shape,
// dir, &tmp) for its support point; the one reaching farthest along dir (its dot product plus the shape's radius +0x4C,
// starting from the floor at 0x6B3B80) goes to out, pushed out by the radius; returns out, or 0 when none beat the floor
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002d69c0 {
PS2X_DECOMP(0x2D69C0, FindFarthestSupport, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t list = arg(ctx, 0), dir = arg(ctx, 1), out = arg(ctx, 2);
    const uint64_t dir64 = reg64(ctx, 5), out64 = reg64(ctx, 6);
    const uint32_t tmp = frame.at(0);
    float best = g.ldf(0x6B3B80u);
    for (uint32_t i = 0, off = 0; i < g.ld32(list + 4); i++, off += 0x60)
    {
        const uint32_t shape = g.ld32(list) + off;
        setReg(ctx, 4, shape);
        setReg(ctx, 5, shape);
        setReg64(ctx, 6, dir64);
        setReg(ctx, 7, tmp);
        jal(rdram, ctx, runtime, 0x2A9890u);
        const uint32_t p = static_cast<uint32_t>(reg64(ctx, 2));
        if (reg64(ctx, 2) == 0)
            continue;
        const float dx = g.ldf(dir), px = g.ldf(p);
        const float r = g.ldf(off + g.ld32(list) + 0x4C);
        const float reach = add_s(add_s(add_s(mul_s(dx, px), mul_s(g.ldf(dir + 4), g.ldf(p + 4))), mul_s(g.ldf(dir + 8), g.ldf(p + 8))), r);
        if (lt_s(best, reach))
        {
            best = reach;
            g.stf(out, add_s(px, mul_s(dx, r)));
            g.stf(out + 4, add_s(g.ldf(p + 4), mul_s(g.ldf(dir + 4), r)));
            ctx->f[0] = add_s(g.ldf(p + 8), mul_s(g.ldf(dir + 8), r));
            g.stf(out + 8, ctx->f[0]);
        }
    }
    ctx->f[0] = g.ldf(0x6B3B80u);
    if (lt_s(ctx->f[0], best))
        setReg64(ctx, 2, out64);
    else
        setReg(ctx, 2, 0);
    retVoid(ctx);
}
} // namespace fn_002d69c0

// ===== 0x2D6B10 ReturnTrue2D6B10 (was 002d6b10_ReturnTrue2D6B10.cpp) =====
// 0x2D6B10 ReturnTrue2D6B10 (): an empty handler: returns 1
#include "decomp_d.h"
namespace fn_002d6b10 {
PS2X_DECOMP(0x2D6B10, ReturnTrue2D6B10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 1);
}
} // namespace fn_002d6b10

// ===== 0x2D6B18 Init6AEDD0 (was 002d6b18_Init6AEDD0.cpp) =====
// 0x2D6B18 Init6AEDD0 (obj): 0x2AA1C8(obj, 0x6AEDD0); returns obj
#include "decomp_d.h"
namespace fn_002d6b18 {
PS2X_DECOMP(0x2D6B18, Init6AEDD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2AA1C8u, {obj, 0x6AEDD0u});
    ret(ctx, obj);
}
} // namespace fn_002d6b18

// ===== 0x2D6B48 ReturnFalse2D6B48 (was 002d6b48_ReturnFalse2D6B48.cpp) =====
// 0x2D6B48 ReturnFalse2D6B48 (): an empty handler: returns 0
#include "decomp_d.h"
namespace fn_002d6b48 {
PS2X_DECOMP(0x2D6B48, ReturnFalse2D6B48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
} // namespace fn_002d6b48

// ===== 0x2D6B50 InitScaleAndClear (was 002d6b50_InitScaleAndClear.cpp) =====
// 0x2D6B50 InitScaleAndClear (unused, t, v): t = {1, 1, 1, 0 (as a word), 0, 0, 1} (scale, offset, last 1.0 at +0x18), then
// v = {t->+0xC, ...} three times (x, z, y order); f0 = that value (0), v0 untouched
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002d6b50 {
PS2X_DECOMP(0x2D6B50, InitScaleAndClear, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = arg(ctx, 1), v = arg(ctx, 2);
    const float one = fbits(0x3F800000u);
    g.stf(t + 0, one);
    g.stf(t + 4, one);
    g.stf(t + 8, one);
    g.st32(t + 0xC, 0);
    g.stf(t + 0x18, one);
    g.st32(t + 0x10, 0);
    g.st32(t + 0x14, 0);
    const float z = g.ldf(t + 0xC);
    g.stf(v + 0, z);
    ctx->f[0] = z;
    g.stf(v + 8, z);
    g.stf(v + 4, z);
    retVoid(ctx);
}
} // namespace fn_002d6b50

// ===== 0x2D6B90 ReturnFalse2D6B90 (was 002d6b90_ReturnFalse2D6B90.cpp) =====
// 0x2D6B90 ReturnFalse2D6B90 (): an empty handler: returns 0
#include "decomp_d.h"
namespace fn_002d6b90 {
PS2X_DECOMP(0x2D6B90, ReturnFalse2D6B90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
} // namespace fn_002d6b90

// ===== 0x2D6B98 ReturnFalse2D6B98 (was 002d6b98_ReturnFalse2D6B98.cpp) =====
// 0x2D6B98 ReturnFalse2D6B98 (): an empty handler: returns 0
#include "decomp_d.h"
namespace fn_002d6b98 {
PS2X_DECOMP(0x2D6B98, ReturnFalse2D6B98, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
} // namespace fn_002d6b98

// ===== 0x2D6BA0 ReturnFalse2D6BA0 (was 002d6ba0_ReturnFalse2D6BA0.cpp) =====
// 0x2D6BA0 ReturnFalse2D6BA0 (): an empty handler: returns 0
#include "decomp_d.h"
namespace fn_002d6ba0 {
PS2X_DECOMP(0x2D6BA0, ReturnFalse2D6BA0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
} // namespace fn_002d6ba0

// ===== 0x2D6BA8 ReturnFalse2D6BA8 (was 002d6ba8_ReturnFalse2D6BA8.cpp) =====
// 0x2D6BA8 ReturnFalse2D6BA8 (): an empty handler: returns 0
#include "decomp_d.h"
namespace fn_002d6ba8 {
PS2X_DECOMP(0x2D6BA8, ReturnFalse2D6BA8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
} // namespace fn_002d6ba8

// ===== 0x2D6BB0 ReturnFalse2D6BB0 (was 002d6bb0_ReturnFalse2D6BB0.cpp) =====
// 0x2D6BB0 ReturnFalse2D6BB0 (): an empty handler: returns 0
#include "decomp_d.h"
namespace fn_002d6bb0 {
PS2X_DECOMP(0x2D6BB0, ReturnFalse2D6BB0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
} // namespace fn_002d6bb0

// ===== 0x2D6BB8 ReturnZeroFloat2D6BB8 (was 002d6bb8_ReturnZeroFloat2D6BB8.cpp) =====
// 0x2D6BB8 ReturnZeroFloat2D6BB8 (): an empty float handler: f0 = 0.0, v0 untouched
#include "decomp_d.h"
namespace fn_002d6bb8 {
PS2X_DECOMP(0x2D6BB8, ReturnZeroFloat2D6BB8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ctx->f[0] = 0.0f;
    retVoid(ctx);
}
} // namespace fn_002d6bb8

// ===== 0x2D6BC8 ReturnFalse2D6BC8 (was 002d6bc8_ReturnFalse2D6BC8.cpp) =====
// 0x2D6BC8 ReturnFalse2D6BC8 (): an empty handler: returns 0
#include "decomp_d.h"
namespace fn_002d6bc8 {
PS2X_DECOMP(0x2D6BC8, ReturnFalse2D6BC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
} // namespace fn_002d6bc8

// ===== 0x2D6BD0 Call2A9CC0ForData (was 002d6bd0_Call2A9CC0ForData.cpp) =====
// 0x2D6BD0 Call2A9CC0ForData (obj, b): returns 0x2A9CC0(obj->+0x10->+0, obj->+0x10->+8, 1, b)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002d6bd0 {
PS2X_DECOMP(0x2D6BD0, Call2A9CC0ForData, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t data = g.ld32(arg(ctx, 0) + 0x10);
    const uint32_t b = arg(ctx, 1);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2A9CC0u, {g.ld32(data), g.ld32(data + 8), 1u, b})), retVoid(ctx));
}
} // namespace fn_002d6bd0

// ===== 0x2D6C00 Register2AD1F8 (was 002d6c00_Register2AD1F8.cpp) =====
// 0x2D6C00 Register2AD1F8 (obj): r = 0x2A9CC0(obj->+0x10->+0, obj->+0x10->+8, 1, frame) with a 0x40-byte stack frame, then
// 0x2AD1F8(obj->+0x24, obj, r); returns obj
#include "decomp_d.h"
namespace fn_002d6c00 {
PS2X_DECOMP(0x2D6C00, Register2AD1F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0);
    const uint32_t info = g.ld32(obj + 0x10);
    const uint32_t r = jal(rdram, ctx, runtime, 0x2A9CC0u, {g.ld32(info), g.ld32(info + 8), 1u, frame.at(0)});
    jal(rdram, ctx, runtime, 0x2AD1F8u, {g.ld32(obj + 0x24), obj, r});
    ret(ctx, obj);
}
} // namespace fn_002d6c00

// ===== 0x2D6C50 UpdateBoneMatrix (was 002d6c50_UpdateBoneMatrix.cpp) =====
// 0x2D6C50 UpdateBoneMatrix (b): with the bone n = b->+0x10->+4 and its matrix out = b->+0x10->+8: out = the model's matrix n->+4 (64 bytes
// each in n->+0->+0x10->+0), then 0x24BCD0(out, &-pivot, 1, that source) with pivot = n->+8..+0x10 (on the stack) and
// 0x24B650(out); returns b
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002d6c50 {
PS2X_DECOMP(0x2D6C50, UpdateBoneMatrix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t b64 = reg64(ctx, 4);
    const uint32_t link = g.ld32(static_cast<uint32_t>(b64) + 0x10);
    const uint32_t n = g.ld32(link + 4);
    Frame frame(ctx, 0x40);
    const uint32_t pivot = frame.at(0);
    g.stf(pivot + 0, neg_s(g.ldf(n + 8)));
    g.stf(pivot + 4, neg_s(g.ldf(n + 0xC)));
    ctx->f[0] = neg_s(g.ldf(n + 0x10));
    g.stf(pivot + 8, ctx->f[0]);
    const uint32_t out = g.ld32(link + 8);
    const uint32_t src = (g.ld32(n + 4) << 6) + g.ld32(g.ld32(g.ld32(n) + 0x10));
    for (uint32_t row = 0; row < 0x40; row += 0x10) // lq / sq: whole 16-byte rows (the low four address bits are ignored)
    {
        const uint32_t from = (src + row) & ~15u, to = (out + row) & ~15u;
        const uint64_t lo = g.ld64(from), hi = g.ld64(from + 8);
        g.st64(to, lo);
        g.st64(to + 8, hi);
    }
    jal(rdram, ctx, runtime, 0x24BCD0u, {out, pivot, 1u, src});
    jal(rdram, ctx, runtime, 0x24B650u, {out});
    setReg64(ctx, 2, b64);
    retVoid(ctx);
}
} // namespace fn_002d6c50

// ===== 0x2D6D00 AddInstance (was 002d6d00_AddInstance.cpp) =====
// 0x2D6D00 AddInstance (obj): 0 when the owner (obj->+0) is full (count +0xC not below capacity +8); else r = 0x2AE030(obj->+0x24, obj->+4,
// obj->+0x10->+8), obj->+0x10->+4 = r, the count += 1, the word at gp-0x74E0 is cleared; returns obj, or 0 when r is 0
#include "decomp_d.h"
namespace fn_002d6d00 {
PS2X_DECOMP(0x2D6D00, AddInstance, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t owner = g.ld32(obj);
    if (!(g.ld32(owner + 0xC) < g.ld32(owner + 8)))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t r = jal(rdram, ctx, runtime, 0x2AE030u, {g.ld32(obj + 0x24), g.ld32(obj + 4), g.ld32(g.ld32(obj + 0x10) + 8)});
    const uint64_t r64 = reg64(ctx, 2);
    const uint32_t ownerAgain = g.ld32(obj);
    const uint32_t info = g.ld32(obj + 0x10);
    const uint32_t count = g.ld32(ownerAgain + 0xC);
    g.st32(info + 4, r);
    g.st32(ownerAgain + 0xC, count + 1);
    g.st32(reg(ctx, 28) - 0x74E0, 0);
    setReg64(ctx, 2, r64 != 0 ? obj64 : 0);
    retVoid(ctx);
}
} // namespace fn_002d6d00

// ===== 0x2D6D78 ReleaseAndDecrement (was 002d6d78_ReleaseAndDecrement.cpp) =====
// 0x2D6D78 ReleaseAndDecrement (obj): 0x2AE098(obj->+0x10->+4), then clears obj->+0x10->+4 and takes one off obj->+0->+0xC;
// returns obj
#include "decomp_d.h"
namespace fn_002d6d78 {
PS2X_DECOMP(0x2D6D78, ReleaseAndDecrement, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2AE098u, {g.ld32(g.ld32(obj + 0x10) + 4)});
    const uint32_t owner = g.ld32(obj);
    const uint32_t sub = g.ld32(obj + 0x10);
    const uint32_t count = g.ld32(owner + 0xC);
    g.st32(sub + 4, 0);
    g.st32(owner + 0xC, count - 1);
    ret(ctx, obj);
}
} // namespace fn_002d6d78

// ===== 0x2D6DC0 CreateObject34 (was 002d6dc0_CreateObject34.cpp) =====
// 0x2D6DC0 CreateObject34 (arg): allocates 0x34 bytes (alloc hook, tag 0x30900) and calls 0x2D6E50(object, arg) even if the
// allocation failed, as the game does; returns the object
#include "decomp_d.h"
namespace fn_002d6dc0 {
PS2X_DECOMP(0x2D6DC0, CreateObject34, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kHook3 = 0x7310DCu;
    const uint32_t param = arg(ctx, 0);
    const uint32_t obj = jal(rdram, ctx, runtime, g.ld32(kAllocHook), {0x34u, 0x30900u});
    jal(rdram, ctx, runtime, 0x2D6E50u, {obj, param});
    ret(ctx, obj);
}
} // namespace fn_002d6dc0

// ===== 0x2D6E18 ReleaseAndFree (was 002d6e18_ReleaseAndFree.cpp) =====
// 0x2D6E18 ReleaseAndFree (obj): calls 0x2D6EC8(obj), then the free hook (0x7310D4)(obj) (its other argument registers as the
// first call left them); returns 1
#include "decomp_d.h"
namespace fn_002d6e18 {
PS2X_DECOMP(0x2D6E18, ReleaseAndFree, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kHook3 = 0x7310DCu;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2D6EC8u, {obj});
    jal(rdram, ctx, runtime, g.ld32(kFreeHook), {obj});
    ret(ctx, 1);
}
} // namespace fn_002d6e18

// ===== 0x2D6E50 ConstructLinkedObject (was 002d6e50_ConstructLinkedObject.cpp) =====
// 0x2D6E50 ConstructLinkedObject (obj, owner): obj->vtable = 0x684038, base setup 0x2ABA90(obj, 1, 0), SetRef4 (0x2D6EF8)(obj, owner), then
// the halfword +0xC = 1, +8 = 11, +0x30 = 0 and *obj->+0x10 = owner->+0x4C; returns obj
#include "decomp_d.h"
namespace fn_002d6e50 {
PS2X_DECOMP(0x2D6E50, ConstructLinkedObject, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), owner = arg(ctx, 1);
    g.st32(obj, 0x684038u);
    jal(rdram, ctx, runtime, 0x2ABA90u, {obj, 1u, 0u});
    jal(rdram, ctx, runtime, 0x2D6EF8u, {obj, owner});
    g.st16(obj + 0xC, 1);
    const uint32_t value = g.ld32(owner + 0x4C);
    const uint32_t target = g.ld32(obj + 0x10);
    g.st32(obj + 8, 11);
    g.st32(obj + 0x30, 0);
    g.st32(target, value);
    ret(ctx, obj);
}
} // namespace fn_002d6e50

// ===== 0x2D6EC8 ReleaseObject2D6EC8 (was 002d6ec8_ReleaseObject2D6EC8.cpp) =====
// 0x2D6EC8 ReleaseObject2D6EC8 (obj): ClearChainAndFree(obj) (0x2ABB88), then DestroyUnlessField50(obj->+4) (0x2D7000); returns 1
#include "decomp_d.h"
namespace fn_002d6ec8 {
PS2X_DECOMP(0x2D6EC8, ReleaseObject2D6EC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2ABB88u);
    jal(rdram, ctx, runtime, 0x2D7000u, {g.ld32(obj + 4)});
    ret(ctx, 1);
}
} // namespace fn_002d6ec8

// ===== 0x2D6EF8 SetRef4 (was 002d6ef8_SetRef4.cpp) =====
// 0x2D6EF8 SetRef4 (obj, ref): 0x2D7000(old ref) when there was one, obj->+4 = ref, then ref->+0x50 += 1 when ref != 0
// (v0 = the new count)
#include "decomp_d.h"
namespace fn_002d6ef8 {
PS2X_DECOMP(0x2D6EF8, SetRef4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), ref = arg(ctx, 1);
    const uint64_t ref64 = reg64(ctx, 5);
    const uint32_t old = g.ld32(obj + 4);
    if (old != 0)
        jal(rdram, ctx, runtime, 0x2D7000u, {old});
    g.st32(obj + 4, ref);
    if (ref64 == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t count = g.ld32(ref + 0x50) + 1;
    g.st32(ref + 0x50, count);
    ret(ctx, count);
}
} // namespace fn_002d6ef8

// ===== 0x2D6F48 AddCounts2D6F48 (was 002d6f48_AddCounts2D6F48.cpp) =====
// 0x2D6F48 AddCounts2D6F48 (obj, a, b): obj->+4 += 1, +8 += a, +0x10 += b, +0x14 += b, +0x1C += b * 5, +0x20 += b * 5; the word
// at 0x684040 = b; returns obj
#include "decomp_d.h"
namespace fn_002d6f48 {
PS2X_DECOMP(0x2D6F48, AddCounts2D6F48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const uint32_t c4 = g.ld32(obj + 4) + 1, c8 = g.ld32(obj + 8) + a, c10 = g.ld32(obj + 0x10) + b,
                   c14 = g.ld32(obj + 0x14) + b, c1c = g.ld32(obj + 0x1C) + b * 5, c20 = g.ld32(obj + 0x20) + b * 5;
    g.st32(obj + 4, c4);
    g.st32(obj + 8, c8);
    g.st32(obj + 0x10, c10);
    g.st32(obj + 0x14, c14);
    g.st32(obj + 0x1C, c1c);
    g.st32(obj + 0x20, c20);
    g.st32(0x684040u, b);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_002d6f48

// ===== 0x2D6FB0 CreateObject54 (was 002d6fb0_CreateObject54.cpp) =====
// 0x2D6FB0 CreateObject54 (): allocates 0x54 bytes (alloc hook, tag 0x30900) and, if that worked, initialises them with
// 0x2D7048; returns the object or 0
#include "decomp_d.h"
namespace fn_002d6fb0 {
PS2X_DECOMP(0x2D6FB0, CreateObject54, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kHook3 = 0x7310DCu;
    const uint32_t obj = jal(rdram, ctx, runtime, g.ld32(kAllocHook), {0x54u, 0x30900u});
    if (obj != 0)
        jal(rdram, ctx, runtime, 0x2D7048u, {obj});
    ret(ctx, obj);
}
} // namespace fn_002d6fb0

// ===== 0x2D7000 DestroyUnlessField50 (was 002d7000_DestroyUnlessField50.cpp) =====
// 0x2D7000 DestroyUnlessField50 (obj): calls 0x2D70A0(obj), then frees obj through the free hook (0x7310D4) unless obj->+0x50 is
// still set (its other argument registers as the first call left them); returns 1
#include "decomp_d.h"
namespace fn_002d7000 {
PS2X_DECOMP(0x2D7000, DestroyUnlessField50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kHook3 = 0x7310DCu;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2D70A0u, {obj});
    if (g.ld32(obj + 0x50) == 0)
        jal(rdram, ctx, runtime, g.ld32(kFreeHook), {obj});
    ret(ctx, 1);
}
} // namespace fn_002d7000

// ===== 0x2D7048 CreateModel4C (was 002d7048_CreateModel4C.cpp) =====
// 0x2D7048 CreateModel4C (obj): obj->+0x50 = 1, obj->+0x4C = 0x2B4AD0(0x60, 0x10, 0x30900), then 0x2B2CA0(obj, it) and
// 0x2D6B18(obj->+0x4C); returns obj
#include "decomp_d.h"
namespace fn_002d7048 {
PS2X_DECOMP(0x2D7048, CreateModel4C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x50, 1);
    const uint32_t model = jal(rdram, ctx, runtime, 0x2B4AD0u, {0x60u, 0x10u, 0x30900u});
    g.st32(obj + 0x4C, model);
    jal(rdram, ctx, runtime, 0x2B2CA0u, {obj, model});
    jal(rdram, ctx, runtime, 0x2D6B18u, {g.ld32(obj + 0x4C)});
    ret(ctx, obj);
}
} // namespace fn_002d7048

// ===== 0x2D70A0 ReleaseWhenCountZero2D70A0 (was 002d70a0_ReleaseWhenCountZero2D70A0.cpp) =====
// 0x2D70A0 ReleaseWhenCountZero2D70A0 (obj): counts obj +0x50 down; when it reaches 0 it calls 0x2B2D68 (obj still in a0) and frees obj +0x4C through
// 0x2B4B40. Returns 1
#include "decomp_d.h"
namespace fn_002d70a0 {
PS2X_DECOMP(0x2D70A0, ReleaseWhenCountZero2D70A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t left = g.ld32(obj + 0x50) - 1;
    g.st32(obj + 0x50, left);
    if (left == 0)
    {
        jal(rdram, ctx, runtime, 0x2B2D68u); // a0 is still obj
        jal(rdram, ctx, runtime, 0x2B4B40u, {g.ld32(obj + 0x4C)});
    }
    ret(ctx, 1);
}
} // namespace fn_002d70a0

// ===== 0x2D70E8 LoadEffectFile (was 002d70e8_LoadEffectFile.cpp) =====
// 0x2D70E8 LoadEffectFile (name): looks the file up with 0x249C28(name, 1, &a, &size); only sizes 0x35000 .. 0x37002 are taken: the
// file is read into a local buffer (0x30D060(buf, name, 1)), a 0x54-byte effect allocated by the hook at 0x7310D0 and set up
// (0x2D7048) and loaded from it (0x30C0A8(fx, buf)); returns fx, or 0
#include "decomp_d.h"
namespace fn_002d70e8 {
PS2X_DECOMP(0x2D70E8, LoadEffectFile, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t name = reg64(ctx, 4);
    Frame frame(ctx, 0x50);
    const uint32_t buf = frame.at(0), size = frame.at(0x14);
    jal(rdram, ctx, runtime, 0x249C28u, {static_cast<uint32_t>(name), 1u, frame.at(0x10), size});
    if (reg64(ctx, 2) == 0 || g.ld32(size) - 0x35000u >= 0x2003u)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 4, buf);
    setReg64(ctx, 5, name);
    setReg(ctx, 6, 1);
    jal(rdram, ctx, runtime, 0x30D060u);
    jal(rdram, ctx, runtime, g.ld32(0x7310D0u), {0x54u, 0x30900u});
    const uint64_t fx = reg64(ctx, 2);
    if (fx == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, fx);
    jal(rdram, ctx, runtime, 0x2D7048u);
    setReg64(ctx, 4, fx);
    setReg(ctx, 5, buf);
    jal(rdram, ctx, runtime, 0x30C0A8u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 2, fx);
    retVoid(ctx);
}
} // namespace fn_002d70e8

// ===== 0x2D71C0 Call2D6BD0 (was 002d71c0_Call2D6BD0.cpp) =====
// 0x2D71C0 Call2D6BD0(...): calls Call2A9CC0ForData 0x2D6BD0 with the arguments as they are and returns what it
// returns. 0x10-byte frame: ra +0.
// Reached only through a pointer; its funcs2 entry 0x2D71A8 starts with six dead instructions of the functions before.
#include "ps2x_decomp.h"
namespace fn_002d71c0 {
PS2X_DECOMP(0x2D71C0, Call2D6BD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x2D6BD0u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_002d71c0

// ===== 0x2D71E0 Forward2D71E0To2D6C00 (was 002d71e0_Forward2D71E0To2D6C00.cpp) =====
// 0x2D71E0 Forward2D71E0To2D6C00 (...): calls 0x2D6C00 with the same arguments and returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002d71e0 {
PS2X_DECOMP(0x2D71E0, Forward2D71E0To2D6C00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2D6C00u)), retVoid(ctx));
}
} // namespace fn_002d71e0

// ===== 0x2D7200 Forward2D7200To2D6C50 (was 002d7200_Forward2D7200To2D6C50.cpp) =====
// 0x2D7200 Forward2D7200To2D6C50 (...): calls 0x2D6C50 with the same arguments and returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002d7200 {
PS2X_DECOMP(0x2D7200, Forward2D7200To2D6C50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2D6C50u)), retVoid(ctx));
}
} // namespace fn_002d7200

// ===== 0x2D7228 RegisterCollisionPlugin (was 002d7228_RegisterCollisionPlugin.cpp) =====
// 0x2D7228 RegisterCollisionPlugin(): registers a 4-byte atomic plugin, id 0x901 (RpAtomicRegisterPlugin
// 0x255E78(4, 0x901, constructor 0x2D7338, destructor 0x2D7350, copy 0x2D7358)), keeps its offset at gp-0x74D4 and
// puts 0x2D72F8 into the hook word 0x684058. Returns 1. 0x10-byte frame: ra +0.
// Reached only through a pointer; its funcs2 entry 0x2D7220 starts with two dead instructions of the function before.
#include "ps2x_decomp.h"
namespace fn_002d7228 {
PS2X_DECOMP(0x2D7228, RegisterCollisionPlugin, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    setReg(ctx, 4, 4);
    setReg(ctx, 5, 0x901u);
    setReg(ctx, 6, 0x2D7338u);
    setReg(ctx, 7, 0x2D7350u);
    setReg(ctx, 8, 0x2D7358u);
    call(rdram, ctx, runtime, 0x255E78u);
    g.st32(reg(ctx, 28) - 0x74D4u, reg(ctx, 2));
    setReg(ctx, 3, 0x2D72F8u);
    g.st32(0x684058u, 0x2D72F8u);
    setReg64(ctx, 31, g.ld64(sp));
    setReg(ctx, 2, 1);
    retVoid(ctx);
}
} // namespace fn_002d7228

// ===== 0x2D7278 SetAttachedChild (was 002d7278_SetAttachedChild.cpp) =====
// 0x2D7278 SetAttachedChild (obj, child): the slot at obj + (the offset at gp-0x74D4): detaches the old child (+0x30 and +0x10->+8 cleared);
// when child != 0 points child->+0x10->+8 at obj->+4 + 0x10, CallEntryIfBitSet (0x2ABC18)(child, 0) and child->+0x30 =
// obj; then the slot = child; returns obj
#include "decomp_d.h"
namespace fn_002d7278 {
PS2X_DECOMP(0x2D7278, SetAttachedChild, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), child = arg(ctx, 1);
    const uint64_t child64 = reg64(ctx, 5);
    const uint32_t slot = obj + g.ld32(reg(ctx, 28) - 0x74D4);
    const uint32_t old = g.ld32(slot);
    if (old != 0)
    {
        const uint32_t info = g.ld32(old + 0x10);
        g.st32(old + 0x30, 0);
        g.st32(info + 8, 0);
    }
    if (child64 != 0)
    {
        const uint32_t base = g.ld32(obj + 4);
        const uint32_t info = g.ld32(child + 0x10);
        g.st32(info + 8, base + 0x10);
        jal(rdram, ctx, runtime, 0x2ABC18u, {child, 0u});
        g.st32(child + 0x30, obj);
    }
    g.st32(slot, child);
    ret(ctx, obj);
}
} // namespace fn_002d7278

// ===== 0x2D72F8 Call2D6C50AndRelease30 (was 002d72f8_Call2D6C50AndRelease30.cpp) =====
// 0x2D72F8 Call2D6C50AndRelease30 (obj): 0x2D6C50(obj); then, if obj->+0x30 is set, 0x2264B8(obj->+0x30->+4); returns obj
#include "decomp_d.h"
namespace fn_002d72f8 {
PS2X_DECOMP(0x2D72F8, Call2D6C50AndRelease30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2D6C50u);
    const uint32_t sub = g.ld32(obj + 0x30);
    if (sub != 0)
        jal(rdram, ctx, runtime, 0x2264B8u, {g.ld32(sub + 4)});
    ret(ctx, obj);
}
} // namespace fn_002d72f8

// ===== 0x2D7338 ClearSlotAtGlobalOffset (was 002d7338_ClearSlotAtGlobalOffset.cpp) =====
// 0x2D7338 ClearSlotAtGlobalOffset (base): clears the word at base + (gp-0x74D4 word); returns base
#include "decomp_d.h"
namespace fn_002d7338 {
PS2X_DECOMP(0x2D7338, ClearSlotAtGlobalOffset, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t base = arg(ctx, 0);
    g.st32(base + g.ld32(reg(ctx, 28) - 0x74D4), 0);
    ret(ctx, base);
}
} // namespace fn_002d7338

// ===== 0x2D7350 ReturnSelf2D7350 (was 002d7350_ReturnSelf2D7350.cpp) =====
// 0x2D7350 ReturnSelf2D7350 (obj): returns obj
#include "decomp_d.h"
namespace fn_002d7350 {
PS2X_DECOMP(0x2D7350, ReturnSelf2D7350, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, arg(ctx, 0));
}
} // namespace fn_002d7350

// ===== 0x2D7358 ReturnSelf2D7358 (was 002d7358_ReturnSelf2D7358.cpp) =====
// 0x2D7358 ReturnSelf2D7358 (obj): returns obj
#include "decomp_d.h"
namespace fn_002d7358 {
PS2X_DECOMP(0x2D7358, ReturnSelf2D7358, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, arg(ctx, 0));
}
} // namespace fn_002d7358

// ===== 0x2D7360 SetupInstanceParts (was 002d7360_SetupInstanceParts.cpp) =====
// 0x2D7360 SetupInstanceParts(obj): fills an instance from its description obj+4 (desc). Returns obj, or 0 when
// the pool at obj+0 is full (its +0xC count not below its +8 size) or the heap obj+0x24 has fewer free slots
// than desc+8 (0x2AD618) or desc+0xA (0x2AD620) asks for. Otherwise the pool count goes up, gp-0x74D0 = 0 and:
// - for each of desc+8 entries i of the table at obj+0x10 (12 bytes each): +4 = 0x2AE030(heap,
//   desc[0x14] + i * 0x4C, its +8); obj+0xC (halfword) = the count.
// - for each of desc+0xA pairs i of halfwords at desc+0x1C: the frame gets (obj, first) at +0 and (obj, second)
//   at +0x10, and obj+0x18 [i] = 0x3096C8(heap, desc[0x18] + i * 0xB4, frame, frame + 0x10); obj+0x14
//   (halfword) = the count.
// - when obj+8 has bit 0x10000: for each of desc+0x20 entries of the word list at desc+0x2C that is not -1:
//   0x24B9F0(frame + 0x20, obj[0x3C] + it * 0x40), the 64 bytes at obj[0x3C] + i * 0x40 copied to obj[0x38]
//   + i * 0x40, and 0x24BE90(that copy, frame + 0x20, 2).
// The first two loops are unrolled four times by the compiler (the remainder first); the registers each
// unrolled step leaves in a3..t2 are set as the game sets them, since they are compared at the calls.
// 0x110-byte frame: the two pairs +0 / +0x10, a 64-byte block +0x20, the counts +0x60 / +0x64, the result
// +0x68, ra +0x70, fp +0x80, s7..s0 +0x90..+0x100.
#include "mpeg_mmi.h"
namespace fn_002d7360 {
PS2X_DECOMP(0x2D7360, SetupInstanceParts, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = reg(ctx, 4);
    const uint64_t objReg = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x110);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const uint32_t slotOf[9] = {0x100u, 0xF0u, 0xE0u, 0xD0u, 0xC0u, 0xB0u, 0xA0u, 0x90u, 0x80u}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x70u, reg64(ctx, 31));
    setReg64(ctx, 19, objReg);
    g.st32(sp + 0x68u, 0);

    const auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 9; ++i)
        {
            saved[2 * i] = g.ld64(sp + slotOf[i]);
            saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
        }
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, g.ld64(sp + 0x70u));
        retVoid(ctx);
    };

    {
        const uint32_t pool = g.ld32(obj);
        if (!(g.ld32(pool + 0xCu) < g.ld32(pool + 8u)))
            return finish(sext(g.ld32(sp + 0x68u)));
    }
    g.st32(sp + 0x68u, obj);
    const uint32_t desc = g.ld32(obj + 4u);
    const uint32_t heap = g.ld32(obj + 0x24u);
    setReg(ctx, 30, desc);
    setReg(ctx, 23, heap);
    g.st32(sp + 0x60u, g.ld16(desc + 8u));
    g.st32(sp + 0x64u, g.ld16(desc + 0xAu));
    setReg(ctx, 4, heap);
    call(rdram, ctx, runtime, 0x2AD618u);
    if (static_cast<uint64_t>(reg64(ctx, 2)) < static_cast<uint64_t>(sext(g.ld32(sp + 0x60u))))
        return finish(0);
    setReg(ctx, 4, heap);
    call(rdram, ctx, runtime, 0x2AD620u);
    if (static_cast<uint64_t>(reg64(ctx, 2)) < static_cast<uint64_t>(sext(g.ld32(sp + 0x64u))))
        return finish(0);
    {
        const uint32_t pool = g.ld32(g.ld32(sp + 0x68u));
        g.st32(pool + 0xCu, g.ld32(pool + 0xCu) + 1u);
    }
    g.st32(gp - 0x74D0u, 0);

    // The entries of the table at obj+0x10.
    const uint32_t count1 = g.ld32(sp + 0x60u);
    if (count1 != 0)
    {
        const uint32_t rest = count1 & 3u;
        uint32_t i = 0;
        // The remainder, one at a time (3: steps A, B, C; 2: B, C; 1: C).
        for (uint32_t step = 3u - rest; rest != 0 && step < 3u; ++step, ++i)
        {
            const uint32_t tableBase = step < 2u ? g.ld32(g.ld32(sp + 0x68u) + 0x10u) : g.ld32(obj + 0x10u);
            setReg(ctx, 4, heap);
            setReg(ctx, 5, g.ld32(desc + 0x14u) + i * 0x4Cu);
            setReg(ctx, 6, g.ld32(tableBase + i * 0xCu + 8u));
            call(rdram, ctx, runtime, 0x2AE030u);
            const uint32_t result = reg(ctx, 2);
            const uint32_t back = step < 2u ? g.ld32(g.ld32(sp + 0x68u) + 0x10u) : g.ld32(obj + 0x10u);
            g.st32(back + i * 0xCu + 4u, result);
        }
        setReg(ctx, 20, i);
        // Then four at a time.
        while (i < count1)
        {
            const uint32_t s5 = i * 0xCu, s6 = i * 0x4Cu;
            setReg(ctx, 4, heap);
            setReg(ctx, 5, g.ld32(desc + 0x14u) + s6);
            setReg(ctx, 6, g.ld32(g.ld32(obj + 0x10u) + s5 + 8u));
            call(rdram, ctx, runtime, 0x2AE030u);
            uint32_t result = reg(ctx, 2);
            for (uint32_t k = 1; k < 4u; ++k)
            {
                const uint32_t table = g.ld32(obj + 0x10u);
                setReg(ctx, 4, heap);
                setReg(ctx, 6, g.ld32(table + s5 + k * 0xCu + 8u));
                setReg(ctx, 5, g.ld32(desc + 0x14u) + s6 + k * 0x4Cu);
                if (k == 1u)
                {
                    setReg(ctx, 7, table + s5);
                    setReg(ctx, 8, s6 + 0x4Cu);
                }
                else
                {
                    setReg(ctx, 7, s6 + k * 0x4Cu);
                }
                g.st32(table + s5 + (k - 1u) * 0xCu + 4u, result);
                call(rdram, ctx, runtime, 0x2AE030u);
                result = reg(ctx, 2);
            }
            i += 4u;
            setReg(ctx, 20, i);
            g.st32(g.ld32(obj + 0x10u) + s5 + 3u * 0xCu + 4u, result);
        }
    }

    // The pairs at desc+0x1C.
    g.st16(obj + 0xCu, static_cast<uint16_t>(g.ld32(sp + 0x60u)));
    g.st32(sp, obj);
    const uint32_t count2 = g.ld32(sp + 0x64u);
    g.st32(sp + 0x10u, obj);
    if (count2 != 0)
    {
        const uint32_t rest = count2 & 3u;
        uint32_t i = 0;
        const auto setPair = [&](uint32_t pair) {
            g.st16(sp + 4u, g.ld16(pair));
            g.st16(sp + 0x14u, g.ld16(pair + 2u));
        };
        for (uint32_t step = 3u - rest; rest != 0 && step < 3u; ++step, ++i)
        {
            const uint32_t pairs = g.ld32(desc + 0x1Cu);
            const uint32_t self = g.ld32(obj + 4u);
            setReg(ctx, 8, step == 0u ? pairs : self);
            setReg(ctx, 4, heap);
            setReg(ctx, 6, sp);
            setReg(ctx, 7, sp + 0x10u);
            setReg(ctx, 5, g.ld32(self + 0x18u) + i * 0xB4u);
            setPair(pairs + i * 4u);
            call(rdram, ctx, runtime, 0x3096C8u);
            g.st32(g.ld32(obj + 0x18u) + i * 4u, reg(ctx, 2));
        }
        setReg(ctx, 20, i);
        while (i < count2)
        {
            const uint32_t s5 = i * 4u, s6 = i * 0xB4u;
            {
                const uint32_t pairs = g.ld32(desc + 0x1Cu);
                const uint32_t self = g.ld32(obj + 4u);
                setReg(ctx, 6, sp);
                setReg(ctx, 8, self);
                setReg(ctx, 7, sp + 0x10u);
                setReg(ctx, 4, heap);
                setReg(ctx, 5, g.ld32(self + 0x18u) + s6);
                setPair(pairs + s5);
                call(rdram, ctx, runtime, 0x3096C8u);
            }
            uint32_t result = reg(ctx, 2);
            for (uint32_t k = 1; k < 4u; ++k)
            {
                const uint32_t pair = g.ld32(desc + 0x1Cu) + s5 + k * 4u;
                const uint32_t self = g.ld32(obj + 4u);
                const uint32_t results = g.ld32(obj + 0x18u);
                const uint16_t first = g.ld16(pair);
                setReg(ctx, 9, self);
                setReg(ctx, 10, s6 + k * 0xB4u);
                setReg(ctx, 8, k == 1u ? pair : first);
                setReg(ctx, 6, sp);
                setReg(ctx, 7, sp + 0x10u);
                setReg(ctx, 5, g.ld32(self + 0x18u) + s6 + k * 0xB4u);
                g.st16(sp + 4u, first);
                g.st32(results + s5 + (k - 1u) * 4u, result);
                g.st16(sp + 0x14u, g.ld16(pair + 2u));
                setReg(ctx, 4, heap);
                call(rdram, ctx, runtime, 0x3096C8u);
                result = reg(ctx, 2);
            }
            i += 4u;
            setReg(ctx, 20, i);
            g.st32(g.ld32(obj + 0x18u) + s5 + 3u * 4u, result);
        }
    }

    // The 64-byte blocks.
    g.st16(obj + 0x14u, static_cast<uint16_t>(g.ld32(sp + 0x64u)));
    if ((g.ld32(obj + 8u) & 0x10000u) != 0 && g.ld32(g.ld32(obj + 4u) + 0x20u) != 0)
    {
        setReg64(ctx, 18, ~0ull);
        setReg(ctx, 17, sp + 0x20u);
        for (uint32_t i = 0; i < g.ld32(g.ld32(obj + 4u) + 0x20u);)
        {
            setReg(ctx, 16, i * 0x40u);
            setReg(ctx, 21, i * 4u);
            const int32_t index = static_cast<int32_t>(g.ld32(g.ld32(desc + 0x2Cu) + i * 4u));
            if (index != -1)
            {
                setReg(ctx, 4, sp + 0x20u);
                setReg(ctx, 5, g.ld32(obj + 0x3Cu) + static_cast<uint32_t>(index) * 0x40u);
                call(rdram, ctx, runtime, 0x24B9F0u);
                const uint32_t from = g.ld32(obj + 0x3Cu) + i * 0x40u;
                const uint32_t to = g.ld32(obj + 0x38u) + i * 0x40u;
                for (uint32_t q = 0; q < 0x40u; q += 0x10u)
                    mpeg_mmi::sq(g, to + q, mpeg_mmi::lq(g, from + q));
                setReg(ctx, 4, g.ld32(obj + 0x38u) + i * 0x40u);
                setReg(ctx, 5, sp + 0x20u);
                setReg(ctx, 6, 2);
                setReg(ctx, 7, from);
                call(rdram, ctx, runtime, 0x24BE90u);
            }
            ++i;
            setReg(ctx, 20, i);
        }
    }
    finish(sext(g.ld32(sp + 0x68u)));
}
} // namespace fn_002d7360

// ===== 0x2D7918 UpdateBones2D7918 (was 002d7918_UpdateBones2D7918.cpp) =====
// 0x2D7918 UpdateBones2D7918 (obj): for each of the u16 +0xC links of +0x10 (12 bytes: +4 a joint, +8 its matrix), copies the joint's rest matrix
// (the 64-byte entry +4 of the joint's skeleton +0 -> +0x10 -> +0) into the link's matrix, translates it by minus the joint
// offset +8 (0x24BCD0(matrix, -offset, 1)) and fixes it up (0x24B650). With +8 bit 16 set it then, for each of the +0x20
// bones of the model +4 with a parent (+0x2C, -1 for none), copies the local matrix +0x38[i] to +0x3C[i] and multiplies it
// by the parent's (0x24BE90(+0x3C[i], +0x3C[parent], 2)). Returns obj
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002d7918 {
PS2X_DECOMP(0x2D7918, UpdateBones2D7918, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t offset = frame.at(0);
    const uint32_t model = g.ld32(obj + 4);
    auto copy64 = [&](uint32_t to, uint32_t from) {
        for (uint32_t k = 0; k < 0x40; k += 0x10)
        {
            const mpeg_mmi::Quad q = mpeg_mmi::lq(g, from + k); // lq / sq drop the low four address bits
            mpeg_mmi::sq(g, to + k, q);
        }
    };
    for (uint32_t i = 0; i < g.ld16(obj + 0xC); ++i)
    {
        const uint32_t link = g.ld32(obj + 0x10) + 0xC * i;
        const uint32_t joint = g.ld32(link + 4), matrix = g.ld32(link + 8);
        copy64(matrix, g.ld32(g.ld32(g.ld32(joint) + 0x10)) + (g.ld32(joint + 4) << 6));
        g.stf(offset + 0, neg_s(g.ldf(joint + 8)));
        g.stf(offset + 4, neg_s(g.ldf(joint + 0xC)));
        g.stf(offset + 8, neg_s(g.ldf(joint + 0x10)));
        ctx->f[0] = g.ldf(offset + 8);
        ctx->f[1] = g.ldf(offset + 4);
        jal(rdram, ctx, runtime, 0x24BCD0u, {matrix, offset, 1});
        jal(rdram, ctx, runtime, 0x24B650u, {matrix});
    }
    if ((g.ld32(obj + 8) & 0x10000) == 0)
    {
        ret(ctx, obj);
        return;
    }
    for (uint32_t i = 0; i < g.ld32(model + 0x20); ++i)
    {
        const uint32_t parent = g.ld32(g.ld32(model + 0x2C) + 4 * i);
        if (parent == 0xFFFFFFFFu)
            continue;
        const uint32_t local = g.ld32(obj + 0x38) + 0x40 * i;
        copy64(g.ld32(obj + 0x3C) + 0x40 * i, local);
        const uint32_t world = g.ld32(obj + 0x3C);
        setReg(ctx, 7, local);
        jal(rdram, ctx, runtime, 0x24BE90u, {world + 0x40 * i, world + (parent << 6), 2});
    }
    ret(ctx, obj);
}
} // namespace fn_002d7918

// ===== 0x2D7AB8 GetModelBoundsA (was 002d7ab8_GetModelBoundsA.cpp) =====
// 0x2D7AB8 GetModelBoundsA (m, box): the 32-byte bounds of each of the m->+4->+8 parts (12 bytes each at m->+0x10: {model, _, matrix}) from
// DrawWithTransform-style 0x2A9CC0(model, matrix, 1, &b) are merged into box: the first one copied, the rest joined with
// 0x2B4168(box, box, &b); returns box, or 0 when no part had any
#include "decomp_d.h"
namespace fn_002d7ab8 {
PS2X_DECOMP(0x2D7AB8, GetModelBoundsA, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t box64 = reg64(ctx, 5);
    const uint32_t m = arg(ctx, 0), box = static_cast<uint32_t>(box64);
    Frame frame(ctx, 0x90);
    const uint32_t b = frame.at(0);
    uint32_t found = 0;
    for (uint32_t i = 0; i < g.ld16(g.ld32(m + 4) + 8); ++i)
    {
        const uint32_t part = g.ld32(m + 0x10) + i * 0xC;
        jal(rdram, ctx, runtime, 0x2A9CC0u, {g.ld32(part), g.ld32(part + 8), 1u, b});
        if (reg64(ctx, 2) == 0)
            continue;
        if (++found == 1)
        {
            for (uint32_t k = 0; k < 0x20; k += 8) // lq / sq: whole 16-byte rows
                g.st64((box & ~15u) + k, g.ld64((b & ~15u) + k));
        }
        else
        {
            setReg64(ctx, 4, box64);
            setReg64(ctx, 5, box64);
            setReg(ctx, 6, b);
            jal(rdram, ctx, runtime, 0x2B4168u);
        }
    }
    setReg64(ctx, 2, found != 0 ? box64 : 0);
    retVoid(ctx);
}
} // namespace fn_002d7ab8

// ===== 0x2D7B98 UpdateModelBoundsA (was 002d7b98_UpdateModelBoundsA.cpp) =====
// 0x2D7B98 UpdateModelBoundsA (m): merges the 32-byte bounds of each of the m->+4->+8 parts (12 bytes each at m->+0x10: {model, _, matrix}, from
// 0x2A9CC0(model, matrix, 1, &b)) into a local box (the first copied, the rest joined with 0x2B4168), then hands it to the
// set m->+0x24 with 0x2AD1F8(set, m, box or 0 when no part had any); returns m
#include "decomp_d.h"
namespace fn_002d7b98 {
PS2X_DECOMP(0x2D7B98, UpdateModelBoundsA, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t m64 = reg64(ctx, 4);
    const uint32_t m = static_cast<uint32_t>(m64);
    Frame frame(ctx, 0xB0);
    const uint32_t box = frame.at(0), b = frame.at(0x20);
    uint32_t found = 0;
    for (uint32_t i = 0; i < g.ld16(g.ld32(m + 4) + 8); ++i)
    {
        const uint32_t part = g.ld32(m + 0x10) + i * 0xC;
        jal(rdram, ctx, runtime, 0x2A9CC0u, {g.ld32(part), g.ld32(part + 8), 1u, b});
        if (reg64(ctx, 2) == 0)
            continue;
        if (++found == 1)
        {
            for (uint32_t k = 0; k < 0x20; k += 8)
                g.st64(box + k, g.ld64(b + k));
        }
        else
            jal(rdram, ctx, runtime, 0x2B4168u, {box, box, b});
    }
    setReg64(ctx, 5, m64);
    setReg(ctx, 6, found != 0 ? box : 0);
    jal(rdram, ctx, runtime, 0x2AD1F8u, {g.ld32(m + 0x24)});
    setReg64(ctx, 2, m64);
    retVoid(ctx);
}
} // namespace fn_002d7b98

// ===== 0x2D7C88 ReleaseModelInstanceA (was 002d7c88_ReleaseModelInstanceA.cpp) =====
// 0x2D7C88 ReleaseModelInstanceA (m): with the header h = m->+4: frees each of the h->+8 parts' textures (0x2AE098(part->+4), 12-byte parts at
// m->+0x10) and clears them, each of the h->+0xA objects at m->+0x18 with 0x309738, clears +0x14 and drops the use count of
// the model data m->+0->+0xC; returns m
#include "decomp_d.h"
namespace fn_002d7c88 {
PS2X_DECOMP(0x2D7C88, ReleaseModelInstanceA, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t m64 = reg64(ctx, 4);
    const uint32_t m = static_cast<uint32_t>(m64);
    if (g.ld16(g.ld32(m + 4) + 8) != 0)
        for (int32_t i = 0;;)
        {
            jal(rdram, ctx, runtime, 0x2AE098u, {g.ld32(g.ld32(m + 0x10) + i * 0xC + 4)});
            const int32_t parts = g.ld16(g.ld32(m + 4) + 8); // the count is read before the part is cleared
            g.st32(g.ld32(m + 0x10) + i * 0xC + 4, 0);
            if (++i >= parts)
                break;
        }
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld16(g.ld32(m + 4) + 0xA)); ++i)
        jal(rdram, ctx, runtime, 0x309738u, {g.ld32(g.ld32(m + 0x18) + i * 4)});
    const uint32_t data = g.ld32(m);
    g.st16(m + 0x14, 0);
    g.st32(data + 0xC, g.ld32(data + 0xC) - 1);
    setReg64(ctx, 2, m64);
    retVoid(ctx);
}
} // namespace fn_002d7c88

// ===== 0x2D7D88 InitTransformSetSized (was 002d7d88_InitTransformSetSized.cpp) =====
// 0x2D7D88 InitTransformSetSized(set, matrices, entries): InitTransformSet 0x2D9088 with the counts given (both
// taken as 16 bits): +0 = 1; +0x14 = the source records (0x4C bytes each, from the game's alloc hook
// *(0x730FC8 +0x108)(n * 0x4C, 0x30900)); +0x10 = the matrices (0x2B4AD0(n * 0x60, 0x10, 0x30900)), each set from
// its record (0x2B2CA0(record, matrix)) and then 0x2D6B18(matrix); +0xC = 0x2B49A8(n, n); +0x18 = the 0xB4-byte
// entries (alloc), each started with 0x309880; +0x1C = alloc entries * 4; +0x28 and +0x24 = alloc n * 4 each;
// +4 = n, +6 = entries (halfwords); +0x2C, +0x20, +8 and +0xA cleared. Returns set. (No failure checks.)
// The loops are unrolled by four in the game; only where the first pass starts changes which registers are
// copied whole (a1 / a0 straight from the allocation when the count is 3 more than a multiple of four).
// 0xA0-byte frame: ra +0, fp +0x10, s7..s0 +0x20..+0x90.
#include "ps2x_decomp.h"
namespace fn_002d7d88 {
PS2X_DECOMP(0x2D7D88, InitTransformSetSized, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = reg(ctx, 4), n = reg(ctx, 5) & 0xFFFFu, m = reg(ctx, 6) & 0xFFFFu;
    Frame f(ctx, 0xA0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[8] = {0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x10u, saved[16]);
    g.st64(sp + 0x18u, saved[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg(ctx, 2); };
    constexpr uint32_t kHooks = 0x730FC8u; // +0x108 alloc
    // (inA2: the game calls through a2 this time, so a2 holds the hook at the call)
    const auto alloc = [&](uint32_t size, bool inA2 = false) {
        const uint32_t hook = g.ld32(kHooks + 0x108u);
        if (inA2)
            setReg(ctx, 6, hook);
        setReg(ctx, 4, size);
        setReg(ctx, 5, 0x30900u);
        return fn(hook);
    };
    setReg(ctx, 7, 1); // a3
    g.st32(set, 1);
    g.st32(set + 0x14u, alloc(n * 0x4Cu));
    setReg(ctx, 4, n * 0x60u);
    setReg(ctx, 5, 0x10u);
    setReg(ctx, 6, 0x30900u);
    fn(0x2B4AD0u);
    const uint64_t matrices64 = reg64(ctx, 2);
    g.st32(set + 0x10u, static_cast<uint32_t>(matrices64));
    for (uint32_t i = 0; i < n; ++i)
    {
        setReg(ctx, 4, g.ld32(set + 0x14u) + i * 0x4Cu);
        if (i == 0 && n % 4u == 3u)
            setReg64(ctx, 5, matrices64);
        else
            setReg(ctx, 5, g.ld32(set + 0x10u) + i * 0x60u);
        fn(0x2B2CA0u);
        setReg(ctx, 4, g.ld32(set + 0x10u) + i * 0x60u);
        fn(0x2D6B18u);
    }
    setReg(ctx, 4, n);
    setReg(ctx, 5, n);
    g.st32(set + 0xCu, fn(0x2B49A8u));
    alloc(m * 0xB4u, true);
    const uint64_t entries64 = reg64(ctx, 2);
    setReg64(ctx, 4, entries64);
    g.st32(set + 0x18u, static_cast<uint32_t>(entries64));
    for (uint32_t k = 0; k < m; ++k)
    {
        if (k == 0 && m % 4u == 3u)
            setReg64(ctx, 4, entries64);
        else
            setReg(ctx, 4, g.ld32(set + 0x18u) + k * 0xB4u);
        fn(0x309880u);
    }
    g.st32(set + 0x1Cu, alloc(m * 4u));
    g.st32(set + 0x28u, alloc(n * 4u));
    g.st32(set + 0x24u, alloc(n * 4u, true));
    g.st16(set + 4u, n);
    g.st16(set + 6u, m);
    g.st32(set + 0x2Cu, 0);
    g.st32(set + 0x20u, 0);
    g.st16(set + 8u, 0);
    g.st16(set + 0xAu, 0);
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    setReg(ctx, 2, set);
    retVoid(ctx);
}
} // namespace fn_002d7d88

// ===== 0x2D80F8 ReadMeshBlock2D80F8 (was 002d80f8_ReadMeshBlock2D80F8.cpp) =====
// 0x2D80F8 ReadMeshBlock2D80F8 (stream, out): reads two u16s (0x30D130) into the stack, allocates a 0x30-byte block through the allocator hook
// at 0x7310D0 (0x30, 0x30900) and sets it up with them (0x2D7D88(block, first, second)). Then reads the block's two u16
// counts +8 / +0xA, +8 records of 0x4C bytes at +0x14 (0x30C0A8), +0xA records of 0xB4 bytes at +0x18 (0x30C888), +0xA
// pairs of u16s at +0x1C, refreshes +0xC (0x2B4A18) and reads it (0x30CD58), which must hold the +8 count twice, then +0x20
// (0x30D090) and +8 entries into +0x24 (0x30D1D0). Every reader answers 0 on failure. On success stores the block at
// out and returns 1; on a failure after the allocation it tears the block down (0x2D8380) and, when its +0 is then 0,
// gives it back through the hook at 0x7310D4. Returns 0
#include "decomp_d.h"
namespace fn_002d80f8 {
PS2X_DECOMP(0x2D80F8, ReadMeshBlock2D80F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), out = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    // every reader answers 0 on failure (the game tests the whole 64-bit v0)
    auto read = [&](uint32_t fn, std::initializer_list<uint32_t> args) {
        jal(rdram, ctx, runtime, fn, args);
        return reg64(ctx, 2) != 0; };
    if (!read(0x30D130u, {frame.at(0), stream}) || !read(0x30D130u, {frame.at(0) | 2, stream}))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t first = g.ld16(frame.at(0)), second = g.ld16(frame.at(2));
    const uint32_t block = jal(rdram, ctx, runtime, g.ld32(0x7310D0u), {0x30, 0x30900u});
    jal(rdram, ctx, runtime, 0x2D7D88u, {block, first, second});
    if (block == 0)
    {
        ret(ctx, 0);
        return;
    }
    auto fail = [&]() {
        jal(rdram, ctx, runtime, 0x2D8380u, {block});
        if (g.ld32(block + 0) == 0)
            jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {block});
        ret(ctx, 0); };
    if (!read(0x30D130u, {block + 8, stream}) || !read(0x30D130u, {block + 0xA, stream}))
        return fail();
    for (uint32_t i = 0; i < g.ld16(block + 8); ++i)
        if (!read(0x30C0A8u, {g.ld32(block + 0x14) + i * 0x4C, stream}))
            return fail();
    for (uint32_t i = 0; i < g.ld16(block + 0xA); ++i)
        if (!read(0x30C888u, {g.ld32(block + 0x18) + i * 0xB4, stream}))
            return fail();
    for (uint32_t i = 0; i < g.ld16(block + 0xA); ++i)
    {
        if (!read(0x30D130u, {g.ld32(block + 0x1C) + i * 4, stream}))
        {
            setReg(ctx, 5, stream); // the game's delay slot sets a1 for the next read
            return fail();
        }
        if (!read(0x30D130u, {g.ld32(block + 0x1C) + i * 4 + 2, stream}))
            return fail();
    }
    jal(rdram, ctx, runtime, 0x2B4A18u, {g.ld32(block + 0xC)});
    if (!read(0x30CD58u, {block + 0xC, stream}))
        return fail();
    const uint32_t header = g.ld32(block + 0xC), count = g.ld16(block + 8);
    if (g.ld32(header + 0) != count || g.ld32(header + 4) != count)
        return fail();
    if (!read(0x30D090u, {block + 0x20, stream}))
    {
        setReg(ctx, 6, stream); // the game's delay slot sets a2 for the next read
        return fail();
    }
    if (!read(0x30D1D0u, {g.ld32(block + 0x24), g.ld16(block + 8), stream}))
        return fail();
    g.st32(out, block);
    ret(ctx, 1);
}
} // namespace fn_002d80f8

// ===== 0x2D8338 DestroyUnlessOwned2D8380 (was 002d8338_DestroyUnlessOwned2D8380.cpp) =====
// 0x2D8338 DestroyUnlessOwned2D8380 (obj): calls 0x2D8380(obj), then frees obj through the free hook (0x7310D4) unless obj->+0x0 is
// still set (its other argument registers as the first call left them); returns 1
#include "decomp_d.h"
namespace fn_002d8338 {
PS2X_DECOMP(0x2D8338, DestroyUnlessOwned2D8380, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kHook3 = 0x7310DCu;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2D8380u, {obj});
    if (g.ld32(obj + 0x0) == 0)
        jal(rdram, ctx, runtime, g.ld32(kFreeHook), {obj});
    ret(ctx, 1);
}
} // namespace fn_002d8338

// ===== 0x2D8380 ReleaseModelDataA (was 002d8380_ReleaseModelDataA.cpp) =====
// 0x2D8380 ReleaseModelDataA (d): drops one reference (+0); at 0 it frees its d->+4 0x4C-byte meshes at +0x14 (0x2B2D68 each), the +0x10 array
// (0x2B4B40), the buffers +0x14, +0x18, +0x1C, +0x28, +0x24 with the free hook at 0x7310D4, +0xC with 0x2B4A18 and +0x2C
// (when set) with the hook; returns 1
#include "decomp_d.h"
namespace fn_002d8380 {
PS2X_DECOMP(0x2D8380, ReleaseModelDataA, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t d = arg(ctx, 0);
    const uint32_t refs = g.ld32(d) - 1;
    g.st32(d, refs);
    if (refs != 0)
    {
        ret(ctx, 1);
        return;
    }
    for (uint32_t i = 0; i < g.ld16(d + 4); ++i)
        jal(rdram, ctx, runtime, 0x2B2D68u, {g.ld32(d + 0x14) + i * 0x4C});
    jal(rdram, ctx, runtime, 0x2B4B40u, {g.ld32(d + 0x10)});
    const uint32_t hook = 0x730FC8u + 0x10C;
    for (uint32_t field : {0x14u, 0x18u, 0x1Cu, 0x28u, 0x24u})
        jal(rdram, ctx, runtime, g.ld32(hook), {g.ld32(d + field)});
    jal(rdram, ctx, runtime, 0x2B4A18u, {g.ld32(d + 0xC)});
    const uint32_t extra = g.ld32(d + 0x2C);
    if (extra != 0)
        jal(rdram, ctx, runtime, g.ld32(hook), {extra});
    ret(ctx, 1);
}
} // namespace fn_002d8380

// ===== 0x2D84A0 LoadVersionedFile2D80F8 (was 002d84a0_LoadVersionedFile2D80F8.cpp) =====
// 0x2D84A0 LoadVersionedFile2D80F8 (name): opens name with 0x249C28(name, 1, &info, &version) (a 0x40-byte stack frame); 0 unless that works and the
// version is 0x35000 ... 0x37002; then 0x30D060(&info, name, 1) and returns the value 0x2D80F8(&info, &value) gives, or 0
#include "decomp_d.h"
namespace fn_002d84a0 {
PS2X_DECOMP(0x2D84A0, LoadVersionedFile2D80F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t name = arg(ctx, 0), info = frame.at(0);
    jal(rdram, ctx, runtime, 0x249C28u, {name, 1u, frame.at(0x10), frame.at(0x14)});
    const uint32_t version = g.ld32(frame.at(0x14));
    if (reg64(ctx, 2) == 0 || !(version - 0x35000u < 0x2003u))
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x30D060u, {info, name, 1u});
    jal(rdram, ctx, runtime, 0x2D80F8u, {info, frame.at(0x18)});
    const uint64_t ok = reg64(ctx, 2);
    const uint32_t value = g.ld32(frame.at(0x18));
    ret(ctx, ok != 0 ? value : 0u);
}
} // namespace fn_002d84a0

// ===== 0x2D8520 InstallCollisionHook (was 002d8520_InstallCollisionHook.cpp) =====
// 0x2D8520 InstallCollisionHook(): puts the handler 0x2D8540 into the hook word 0x684080 and sets the flag at
// gp-0x74C4. Returns 1.
// Reached only through a pointer; its funcs2 entry 0x2D8518 starts with two dead instructions of the function before.
#include "ps2x_decomp.h"
namespace fn_002d8520 {
PS2X_DECOMP(0x2D8520, InstallCollisionHook, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x684080u, 0x2D8540u);
    g.st32(reg(ctx, 28) - 0x74C4u, 1);
    setReg(ctx, 2, 1);
    retVoid(ctx);
}
} // namespace fn_002d8520

// ===== 0x2D8540 Call2D7918AndRelease34 (was 002d8540_Call2D7918AndRelease34.cpp) =====
// 0x2D8540 Call2D7918AndRelease34 (obj): 0x2D7918(obj); then, if obj->+0x34 is set, 0x2267A0(obj->+0x34, obj->+0x10->+8, 0); returns obj
#include "decomp_d.h"
namespace fn_002d8540 {
PS2X_DECOMP(0x2D8540, Call2D7918AndRelease34, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2D7918u);
    const uint32_t p = g.ld32(obj + 0x34);
    setReg(ctx, 4, p);
    setReg(ctx, 6, 0);
    if (p != 0)
        jal(rdram, ctx, runtime, 0x2267A0u, {p, g.ld32(g.ld32(obj + 0x10) + 8), 0u});
    ret(ctx, obj);
}
} // namespace fn_002d8540

// ===== 0x2D8588 Call2D7AB8 (was 002d8588_Call2D7AB8.cpp) =====
// 0x2D8588 Call2D7AB8(...): calls 0x2D7AB8 with the arguments as they are and returns what it returns. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"
namespace fn_002d8588 {
PS2X_DECOMP(0x2D8588, Call2D7AB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x2D7AB8u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_002d8588

// ===== 0x2D85A8 Forward2D85A8To2D7B98 (was 002d85a8_Forward2D85A8To2D7B98.cpp) =====
// 0x2D85A8 Forward2D85A8To2D7B98 (...): calls 0x2D7B98 with the same arguments and returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002d85a8 {
PS2X_DECOMP(0x2D85A8, Forward2D85A8To2D7B98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2D7B98u)), retVoid(ctx));
}
} // namespace fn_002d85a8

// ===== 0x2D85C8 Forward2D85C8To2D7918 (was 002d85c8_Forward2D85C8To2D7918.cpp) =====
// 0x2D85C8 Forward2D85C8To2D7918 (...): calls 0x2D7918 with the same arguments and returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002d85c8 {
PS2X_DECOMP(0x2D85C8, Forward2D85C8To2D7918, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2D7918u)), retVoid(ctx));
}
} // namespace fn_002d85c8

// ===== 0x2D85E8 SetupInstanceParts2 (was 002d85e8_SetupInstanceParts2.cpp) =====
// 0x2D85E8 SetupInstanceParts2(obj): the twin of 0x2D7360 (gp-0x74C0 cleared instead of gp-0x74D0, the result
// kept at frame +0x64 and the second count at +0x68, and obj+0xC written after the second loop). It fills an instance from its description obj+4 (desc). Returns obj, or 0 when
// the pool at obj+0 is full (its +0xC count not below its +8 size) or the heap obj+0x24 has fewer free slots
// than desc+8 (0x2AD618) or desc+0xA (0x2AD620) asks for. Otherwise the pool count goes up, gp-0x74D0 = 0 and:
// - for each of desc+8 entries i of the table at obj+0x10 (12 bytes each): +4 = 0x2AE030(heap,
//   desc[0x14] + i * 0x4C, its +8); obj+0xC (halfword) = the count.
// - for each of desc+0xA pairs i of halfwords at desc+0x1C: the frame gets (obj, first) at +0 and (obj, second)
//   at +0x10, and obj+0x18 [i] = 0x3096C8(heap, desc[0x18] + i * 0xB4, frame, frame + 0x10); obj+0x14
//   (halfword) = the count.
// - when obj+8 has bit 0x10000: for each of desc+0x20 entries of the word list at desc+0x2C that is not -1:
//   0x24B9F0(frame + 0x20, obj[0x3C] + it * 0x40), the 64 bytes at obj[0x3C] + i * 0x40 copied to obj[0x38]
//   + i * 0x40, and 0x24BE90(that copy, frame + 0x20, 2).
// The first two loops are unrolled four times by the compiler (the remainder first); the registers each
// unrolled step leaves in a3..t2 are set as the game sets them, since they are compared at the calls.
// 0x110-byte frame: the two pairs +0 / +0x10, a 64-byte block +0x20, the counts +0x60 / +0x68, the result
// +0x64, ra +0x70, fp +0x80, s7..s0 +0x90..+0x100.
#include "mpeg_mmi.h"
namespace fn_002d85e8 {
PS2X_DECOMP(0x2D85E8, SetupInstanceParts2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = reg(ctx, 4);
    const uint64_t objReg = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x110);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const uint32_t slotOf[9] = {0x100u, 0xF0u, 0xE0u, 0xD0u, 0xC0u, 0xB0u, 0xA0u, 0x90u, 0x80u}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x70u, reg64(ctx, 31));
    setReg64(ctx, 19, objReg);
    g.st32(sp + 0x64u, 0);

    const auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 9; ++i)
        {
            saved[2 * i] = g.ld64(sp + slotOf[i]);
            saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
        }
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, g.ld64(sp + 0x70u));
        retVoid(ctx);
    };

    {
        const uint32_t pool = g.ld32(obj);
        if (!(g.ld32(pool + 0xCu) < g.ld32(pool + 8u)))
            return finish(sext(g.ld32(sp + 0x64u)));
    }
    g.st32(sp + 0x64u, obj);
    const uint32_t desc = g.ld32(obj + 4u);
    const uint32_t heap = g.ld32(obj + 0x24u);
    setReg(ctx, 30, desc);
    setReg(ctx, 23, heap);
    g.st32(sp + 0x60u, g.ld16(desc + 8u));
    g.st32(sp + 0x68u, g.ld16(desc + 0xAu));
    setReg(ctx, 4, heap);
    call(rdram, ctx, runtime, 0x2AD618u);
    if (static_cast<uint64_t>(reg64(ctx, 2)) < static_cast<uint64_t>(sext(g.ld32(sp + 0x60u))))
        return finish(0);
    setReg(ctx, 4, heap);
    call(rdram, ctx, runtime, 0x2AD620u);
    if (static_cast<uint64_t>(reg64(ctx, 2)) < static_cast<uint64_t>(sext(g.ld32(sp + 0x68u))))
        return finish(0);
    {
        const uint32_t pool = g.ld32(g.ld32(sp + 0x64u));
        g.st32(pool + 0xCu, g.ld32(pool + 0xCu) + 1u);
    }
    g.st32(gp - 0x74C0u, 0);

    // The entries of the table at obj+0x10.
    const uint32_t count1 = g.ld32(sp + 0x60u);
    if (count1 != 0)
    {
        const uint32_t rest = count1 & 3u;
        uint32_t i = 0;
        // The remainder, one at a time (3: steps A, B, C; 2: B, C; 1: C).
        for (uint32_t step = 3u - rest; rest != 0 && step < 3u; ++step, ++i)
        {
            const uint32_t tableBase = step < 2u ? g.ld32(g.ld32(sp + 0x64u) + 0x10u) : g.ld32(obj + 0x10u);
            setReg(ctx, 4, heap);
            setReg(ctx, 5, g.ld32(desc + 0x14u) + i * 0x4Cu);
            setReg(ctx, 6, g.ld32(tableBase + i * 0xCu + 8u));
            call(rdram, ctx, runtime, 0x2AE030u);
            const uint32_t result = reg(ctx, 2);
            const uint32_t back = step < 2u ? g.ld32(g.ld32(sp + 0x64u) + 0x10u) : g.ld32(obj + 0x10u);
            g.st32(back + i * 0xCu + 4u, result);
        }
        setReg(ctx, 20, i);
        // Then four at a time.
        while (i < count1)
        {
            const uint32_t s5 = i * 0xCu, s6 = i * 0x4Cu;
            setReg(ctx, 4, heap);
            setReg(ctx, 5, g.ld32(desc + 0x14u) + s6);
            setReg(ctx, 6, g.ld32(g.ld32(obj + 0x10u) + s5 + 8u));
            call(rdram, ctx, runtime, 0x2AE030u);
            uint32_t result = reg(ctx, 2);
            for (uint32_t k = 1; k < 4u; ++k)
            {
                const uint32_t table = g.ld32(obj + 0x10u);
                setReg(ctx, 4, heap);
                setReg(ctx, 6, g.ld32(table + s5 + k * 0xCu + 8u));
                setReg(ctx, 5, g.ld32(desc + 0x14u) + s6 + k * 0x4Cu);
                if (k == 1u)
                {
                    setReg(ctx, 7, table + s5);
                    setReg(ctx, 8, s6 + 0x4Cu);
                }
                else
                {
                    setReg(ctx, 7, s6 + k * 0x4Cu);
                }
                g.st32(table + s5 + (k - 1u) * 0xCu + 4u, result);
                call(rdram, ctx, runtime, 0x2AE030u);
                result = reg(ctx, 2);
            }
            i += 4u;
            setReg(ctx, 20, i);
            g.st32(g.ld32(obj + 0x10u) + s5 + 3u * 0xCu + 4u, result);
        }
    }

    // The pairs at desc+0x1C.
    g.st32(sp, obj);
    const uint32_t count2 = g.ld32(sp + 0x68u);
    g.st32(sp + 0x10u, obj);
    if (count2 != 0)
    {
        const uint32_t rest = count2 & 3u;
        uint32_t i = 0;
        const auto setPair = [&](uint32_t pair) {
            g.st16(sp + 4u, g.ld16(pair));
            g.st16(sp + 0x14u, g.ld16(pair + 2u));
        };
        for (uint32_t step = 3u - rest; rest != 0 && step < 3u; ++step, ++i)
        {
            const uint32_t pairs = g.ld32(desc + 0x1Cu);
            const uint32_t self = g.ld32(obj + 4u);
            setReg(ctx, 8, step == 0u ? pairs : self);
            setReg(ctx, 4, heap);
            setReg(ctx, 6, sp);
            setReg(ctx, 7, sp + 0x10u);
            setReg(ctx, 5, g.ld32(self + 0x18u) + i * 0xB4u);
            setPair(pairs + i * 4u);
            call(rdram, ctx, runtime, 0x3096C8u);
            g.st32(g.ld32(obj + 0x18u) + i * 4u, reg(ctx, 2));
        }
        setReg(ctx, 20, i);
        while (i < count2)
        {
            const uint32_t s5 = i * 4u, s6 = i * 0xB4u;
            {
                const uint32_t pairs = g.ld32(desc + 0x1Cu);
                const uint32_t self = g.ld32(obj + 4u);
                setReg(ctx, 6, sp);
                setReg(ctx, 8, self);
                setReg(ctx, 7, sp + 0x10u);
                setReg(ctx, 4, heap);
                setReg(ctx, 5, g.ld32(self + 0x18u) + s6);
                setPair(pairs + s5);
                call(rdram, ctx, runtime, 0x3096C8u);
            }
            uint32_t result = reg(ctx, 2);
            for (uint32_t k = 1; k < 4u; ++k)
            {
                const uint32_t pair = g.ld32(desc + 0x1Cu) + s5 + k * 4u;
                const uint32_t self = g.ld32(obj + 4u);
                const uint32_t results = g.ld32(obj + 0x18u);
                const uint16_t first = g.ld16(pair);
                setReg(ctx, 9, self);
                setReg(ctx, 10, s6 + k * 0xB4u);
                setReg(ctx, 8, k == 1u ? pair : first);
                setReg(ctx, 6, sp);
                setReg(ctx, 7, sp + 0x10u);
                setReg(ctx, 5, g.ld32(self + 0x18u) + s6 + k * 0xB4u);
                g.st16(sp + 4u, first);
                g.st32(results + s5 + (k - 1u) * 4u, result);
                g.st16(sp + 0x14u, g.ld16(pair + 2u));
                setReg(ctx, 4, heap);
                call(rdram, ctx, runtime, 0x3096C8u);
                result = reg(ctx, 2);
            }
            i += 4u;
            setReg(ctx, 20, i);
            g.st32(g.ld32(obj + 0x18u) + s5 + 3u * 4u, result);
        }
    }

    // The 64-byte blocks.
    g.st16(obj + 0x14u, static_cast<uint16_t>(g.ld32(sp + 0x68u)));
    g.st16(obj + 0xCu, static_cast<uint16_t>(g.ld32(sp + 0x60u)));
    if ((g.ld32(obj + 8u) & 0x10000u) != 0 && g.ld32(g.ld32(obj + 4u) + 0x20u) != 0)
    {
        setReg64(ctx, 18, ~0ull);
        setReg(ctx, 17, sp + 0x20u);
        for (uint32_t i = 0; i < g.ld32(g.ld32(obj + 4u) + 0x20u);)
        {
            setReg(ctx, 16, i * 0x40u);
            setReg(ctx, 21, i * 4u);
            const int32_t index = static_cast<int32_t>(g.ld32(g.ld32(desc + 0x2Cu) + i * 4u));
            if (index != -1)
            {
                setReg(ctx, 4, sp + 0x20u);
                setReg(ctx, 5, g.ld32(obj + 0x3Cu) + static_cast<uint32_t>(index) * 0x40u);
                call(rdram, ctx, runtime, 0x24B9F0u);
                const uint32_t from = g.ld32(obj + 0x3Cu) + i * 0x40u;
                const uint32_t to = g.ld32(obj + 0x38u) + i * 0x40u;
                for (uint32_t q = 0; q < 0x40u; q += 0x10u)
                    mpeg_mmi::sq(g, to + q, mpeg_mmi::lq(g, from + q));
                setReg(ctx, 4, g.ld32(obj + 0x38u) + i * 0x40u);
                setReg(ctx, 5, sp + 0x20u);
                setReg(ctx, 6, 2);
                setReg(ctx, 7, from);
                call(rdram, ctx, runtime, 0x24BE90u);
            }
            ++i;
            setReg(ctx, 20, i);
        }
    }
    finish(sext(g.ld32(sp + 0x64u)));
}
} // namespace fn_002d85e8

// ===== 0x2D8BA0 UpdateBones2D8BA0 (was 002d8ba0_UpdateBones2D8BA0.cpp) =====
// 0x2D8BA0 UpdateBones2D8BA0 (obj): the same code as UpdateBones2D7918, a second copy in the game (another object type's table points here):
// rest matrices into the links, translated by minus the joint offset (0x24BCD0) and fixed up (0x24B650); with +8 bit 16
// each bone with a parent gets local * parent (0x24BE90). Returns obj
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002d8ba0 {
PS2X_DECOMP(0x2D8BA0, UpdateBones2D8BA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t offset = frame.at(0);
    const uint32_t model = g.ld32(obj + 4);
    auto copy64 = [&](uint32_t to, uint32_t from) {
        for (uint32_t k = 0; k < 0x40; k += 0x10)
        {
            const mpeg_mmi::Quad q = mpeg_mmi::lq(g, from + k); // lq / sq drop the low four address bits
            mpeg_mmi::sq(g, to + k, q);
        }
    };
    for (uint32_t i = 0; i < g.ld16(obj + 0xC); ++i)
    {
        const uint32_t link = g.ld32(obj + 0x10) + 0xC * i;
        const uint32_t joint = g.ld32(link + 4), matrix = g.ld32(link + 8);
        copy64(matrix, g.ld32(g.ld32(g.ld32(joint) + 0x10)) + (g.ld32(joint + 4) << 6));
        g.stf(offset + 0, neg_s(g.ldf(joint + 8)));
        g.stf(offset + 4, neg_s(g.ldf(joint + 0xC)));
        g.stf(offset + 8, neg_s(g.ldf(joint + 0x10)));
        ctx->f[0] = g.ldf(offset + 8);
        ctx->f[1] = g.ldf(offset + 4);
        jal(rdram, ctx, runtime, 0x24BCD0u, {matrix, offset, 1});
        jal(rdram, ctx, runtime, 0x24B650u, {matrix});
    }
    if ((g.ld32(obj + 8) & 0x10000) == 0)
    {
        ret(ctx, obj);
        return;
    }
    for (uint32_t i = 0; i < g.ld32(model + 0x20); ++i)
    {
        const uint32_t parent = g.ld32(g.ld32(model + 0x2C) + 4 * i);
        if (parent == 0xFFFFFFFFu)
            continue;
        const uint32_t local = g.ld32(obj + 0x38) + 0x40 * i;
        copy64(g.ld32(obj + 0x3C) + 0x40 * i, local);
        const uint32_t world = g.ld32(obj + 0x3C);
        setReg(ctx, 7, local);
        jal(rdram, ctx, runtime, 0x24BE90u, {world + 0x40 * i, world + (parent << 6), 2});
    }
    ret(ctx, obj);
}
} // namespace fn_002d8ba0

// ===== 0x2D8D40 GetModelBoundsB (was 002d8d40_GetModelBoundsB.cpp) =====
// 0x2D8D40 GetModelBoundsB (m, box): the 32-byte bounds of each of the m->+4->+8 parts (12 bytes each at m->+0x10: {model, _, matrix}) from
// DrawWithTransform-style 0x2A9CC0(model, matrix, 1, &b) are merged into box: the first one copied, the rest joined with
// 0x2B4168(box, box, &b); returns box, or 0 when no part had any
#include "decomp_d.h"
namespace fn_002d8d40 {
PS2X_DECOMP(0x2D8D40, GetModelBoundsB, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t box64 = reg64(ctx, 5);
    const uint32_t m = arg(ctx, 0), box = static_cast<uint32_t>(box64);
    Frame frame(ctx, 0x90);
    const uint32_t b = frame.at(0);
    uint32_t found = 0;
    for (uint32_t i = 0; i < g.ld16(g.ld32(m + 4) + 8); ++i)
    {
        const uint32_t part = g.ld32(m + 0x10) + i * 0xC;
        jal(rdram, ctx, runtime, 0x2A9CC0u, {g.ld32(part), g.ld32(part + 8), 1u, b});
        if (reg64(ctx, 2) == 0)
            continue;
        if (++found == 1)
        {
            for (uint32_t k = 0; k < 0x20; k += 8) // lq / sq: whole 16-byte rows
                g.st64((box & ~15u) + k, g.ld64((b & ~15u) + k));
        }
        else
        {
            setReg64(ctx, 4, box64);
            setReg64(ctx, 5, box64);
            setReg(ctx, 6, b);
            jal(rdram, ctx, runtime, 0x2B4168u);
        }
    }
    setReg64(ctx, 2, found != 0 ? box64 : 0);
    retVoid(ctx);
}
} // namespace fn_002d8d40

// ===== 0x2D8E20 UpdateModelBoundsB (was 002d8e20_UpdateModelBoundsB.cpp) =====
// 0x2D8E20 UpdateModelBoundsB (m): merges the 32-byte bounds of each of the m->+4->+8 parts (12 bytes each at m->+0x10: {model, _, matrix}, from
// 0x2A9CC0(model, matrix, 1, &b)) into a local box (the first copied, the rest joined with 0x2B4168), then hands it to the
// set m->+0x24 with 0x2AD1F8(set, m, box or 0 when no part had any); returns m
#include "decomp_d.h"
namespace fn_002d8e20 {
PS2X_DECOMP(0x2D8E20, UpdateModelBoundsB, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t m64 = reg64(ctx, 4);
    const uint32_t m = static_cast<uint32_t>(m64);
    Frame frame(ctx, 0xB0);
    const uint32_t box = frame.at(0), b = frame.at(0x20);
    uint32_t found = 0;
    for (uint32_t i = 0; i < g.ld16(g.ld32(m + 4) + 8); ++i)
    {
        const uint32_t part = g.ld32(m + 0x10) + i * 0xC;
        jal(rdram, ctx, runtime, 0x2A9CC0u, {g.ld32(part), g.ld32(part + 8), 1u, b});
        if (reg64(ctx, 2) == 0)
            continue;
        if (++found == 1)
        {
            for (uint32_t k = 0; k < 0x20; k += 8)
                g.st64(box + k, g.ld64(b + k));
        }
        else
            jal(rdram, ctx, runtime, 0x2B4168u, {box, box, b});
    }
    setReg64(ctx, 5, m64);
    setReg(ctx, 6, found != 0 ? box : 0);
    jal(rdram, ctx, runtime, 0x2AD1F8u, {g.ld32(m + 0x24)});
    setReg64(ctx, 2, m64);
    retVoid(ctx);
}
} // namespace fn_002d8e20

// ===== 0x2D8F10 ReleaseModelInstanceB (was 002d8f10_ReleaseModelInstanceB.cpp) =====
// 0x2D8F10 ReleaseModelInstanceB (m): with the header h = m->+4: frees each of the h->+8 parts' textures (0x2AE098(part->+4), 12-byte parts at
// m->+0x10) and clears them, each of the h->+0xA objects at m->+0x18 with 0x309738, clears +0x14 and drops the use count of
// the model data m->+0->+0xC; returns m
#include "decomp_d.h"
namespace fn_002d8f10 {
PS2X_DECOMP(0x2D8F10, ReleaseModelInstanceB, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t m64 = reg64(ctx, 4);
    const uint32_t m = static_cast<uint32_t>(m64);
    if (g.ld16(g.ld32(m + 4) + 8) != 0)
        for (int32_t i = 0;;)
        {
            jal(rdram, ctx, runtime, 0x2AE098u, {g.ld32(g.ld32(m + 0x10) + i * 0xC + 4)});
            const int32_t parts = g.ld16(g.ld32(m + 4) + 8); // the count is read before the part is cleared
            g.st32(g.ld32(m + 0x10) + i * 0xC + 4, 0);
            if (++i >= parts)
                break;
        }
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld16(g.ld32(m + 4) + 0xA)); ++i)
        jal(rdram, ctx, runtime, 0x309738u, {g.ld32(g.ld32(m + 0x18) + i * 4)});
    const uint32_t data = g.ld32(m);
    g.st16(m + 0x14, 0);
    g.st32(data + 0xC, g.ld32(data + 0xC) - 1);
    setReg64(ctx, 2, m64);
    retVoid(ctx);
}
} // namespace fn_002d8f10

// ===== 0x2D9000 AddCounts2D9000 (was 002d9000_AddCounts2D9000.cpp) =====
// 0x2D9000 AddCounts2D9000 (obj, a, b): obj->+4 += 1, +8 += a, +0x10 += b, +0x14 += b * 11, +0x18 and +0x1C += b * 10, +0x20 +=
// b * 25; the word at 0x684090 = b; returns obj
#include "decomp_d.h"
namespace fn_002d9000 {
PS2X_DECOMP(0x2D9000, AddCounts2D9000, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const uint32_t c4 = g.ld32(obj + 4) + 1, c8 = g.ld32(obj + 8) + a, c10 = g.ld32(obj + 0x10) + b,
                   c14 = g.ld32(obj + 0x14) + b * 11, c18 = g.ld32(obj + 0x18) + b * 10,
                   c1c = g.ld32(obj + 0x1C) + b * 10, c20 = g.ld32(obj + 0x20) + b * 25;
    g.st32(obj + 4, c4);
    g.st32(obj + 8, c8);
    g.st32(obj + 0x10, c10);
    g.st32(obj + 0x14, c14);
    g.st32(obj + 0x18, c18);
    g.st32(obj + 0x1C, c1c);
    g.st32(obj + 0x20, c20);
    g.st32(0x684090u, b);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_002d9000

// ===== 0x2D9088 InitTransformSet (was 002d9088_InitTransformSet.cpp) =====
// 0x2D9088 InitTransformSet(set): fills a new set: +0 = 1; +0x14 = 11 source records of 0x4C bytes (the game's
// alloc hook, *(0x730FC8 +0x108)(0x344, 0x30900)); +0x10 = 11 matrices of 0x60 bytes (0x2B4AD0(0x420, 0x10,
// 0x30900)), each set from its record (0x2B2CA0(record, matrix)) and then 0x2A8B38(matrix) with f12 = f13 = 1;
// +0xC = 0x2B49A8(11, 11); +0x18 = ten 0xB4-byte entries (alloc 0x708), each started with 0x309880; +0x1C = alloc
// 0x28 with +4 = 11 and +6 = 10 (halfwords); +0x28 and +0x24 = alloc 0x2C each; +0x2C, +0x20, +8 and +0xA cleared.
// Returns set. (Nothing is checked for failure, as in the game.)
// 0xA0-byte frame: ra +0, s7..s0 +0x10..+0x80, f20 +0x90.
#include "ps2x_decomp.h"
namespace fn_002d9088 {
PS2X_DECOMP(0x2D9088, InitTransformSet, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = reg(ctx, 4);
    Frame f(ctx, 0xA0);
    const uint32_t sp = f.at(0);
    uint64_t saved[16]; // s0-s7
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    const int slotOf[8] = {0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20, 0x10}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const float f20 = ctx->f[20];
    g.stf(sp + 0x90u, f20);
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg(ctx, 2); };
    constexpr uint32_t kHooks = 0x730FC8u; // +0x108 alloc
    // (inA2: the game calls through a2 this time, so a2 holds the hook at the call)
    const auto alloc = [&](uint32_t size, bool inA2 = false) {
        const uint32_t hook = g.ld32(kHooks + 0x108u);
        if (inA2)
            setReg(ctx, 6, hook);
        setReg(ctx, 4, size);
        setReg(ctx, 5, 0x30900u);
        return fn(hook);
    };
    ctx->f[20] = 1.0f;
    g.st32(set, 1);
    g.st32(set + 0x14u, alloc(0x344u));
    setReg(ctx, 4, 0x420u);
    setReg(ctx, 5, 0x10u);
    setReg(ctx, 6, 0x30900u);
    const uint32_t matrices = fn(0x2B4AD0u);
    const uint64_t matrices64 = reg64(ctx, 2); // (daddu: the whole register goes to a1)
    g.st32(set + 0x10u, matrices);
    for (uint32_t i = 0; i < 11; ++i)
    {
        setReg(ctx, 4, g.ld32(set + 0x14u) + i * 0x4Cu);
        if (i == 0)
            setReg64(ctx, 5, matrices64);
        else
            setReg(ctx, 5, g.ld32(set + 0x10u) + i * 0x60u);
        fn(0x2B2CA0u);
        setReg(ctx, 4, g.ld32(set + 0x10u) + i * 0x60u);
        ctx->f[12] = ctx->f[20];
        ctx->f[13] = ctx->f[20];
        fn(0x2A8B38u);
    }
    setReg(ctx, 4, 11);
    setReg(ctx, 5, 11);
    g.st32(set + 0xCu, fn(0x2B49A8u));
    const uint32_t entries = alloc(0x708u, true);
    const uint64_t entries64 = reg64(ctx, 2);
    g.st32(set + 0x18u, entries);
    for (uint32_t k = 0; k < 10; ++k)
    {
        if (k == 0)
            setReg64(ctx, 4, entries64);
        else
            setReg(ctx, 4, g.ld32(set + 0x18u) + k * 0xB4u);
        fn(0x309880u);
    }
    const uint32_t counts = alloc(0x28u);
    g.st16(set + 6u, 10);
    g.st16(set + 4u, 11);
    g.st32(set + 0x1Cu, counts);
    g.st32(set + 0x28u, alloc(0x2Cu, true));
    g.st32(set + 0x24u, alloc(0x2Cu));
    g.st32(set + 0x2Cu, 0);
    g.st32(set + 0x20u, 0);
    g.st16(set + 8u, 0);
    g.st16(set + 0xAu, 0);
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    ctx->f[20] = g.ldf(sp + 0x90u);
    setReg(ctx, 2, set);
    retVoid(ctx);
}
} // namespace fn_002d9088

// ===== 0x2D9390 ReadMeshBlockChecked2D9390 (was 002d9390_ReadMeshBlockChecked2D9390.cpp) =====
// 0x2D9390 ReadMeshBlockChecked2D9390 (stream, out): the same reader as ReadMeshBlock2D80F8 for a block set up by 0x2D9088(block) (the two leading u16s
// are read but not used), where each u16 pair read into +0x1C must also equal the pair at the same index of the table at
// 0x6AEF38; the tear-down on failure is 0x2D9658. Returns 1 with the block stored at out, else 0
#include "decomp_d.h"
namespace fn_002d9390 {
PS2X_DECOMP(0x2D9390, ReadMeshBlockChecked2D9390, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), out = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    // every reader answers 0 on failure (the game tests the whole 64-bit v0)
    auto read = [&](uint32_t fn, std::initializer_list<uint32_t> args) {
        jal(rdram, ctx, runtime, fn, args);
        return reg64(ctx, 2) != 0; };
    if (!read(0x30D130u, {frame.at(0), stream}) || !read(0x30D130u, {frame.at(0) | 2, stream}))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t block = jal(rdram, ctx, runtime, g.ld32(0x7310D0u), {0x30, 0x30900u});
    jal(rdram, ctx, runtime, 0x2D9088u, {block});
    if (block == 0)
    {
        ret(ctx, 0);
        return;
    }
    auto fail = [&]() {
        jal(rdram, ctx, runtime, 0x2D9658u, {block});
        if (g.ld32(block + 0) == 0)
            jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {block});
        ret(ctx, 0); };
    if (!read(0x30D130u, {block + 8, stream}) || !read(0x30D130u, {block + 0xA, stream}))
        return fail();
    for (uint32_t i = 0; i < g.ld16(block + 8); ++i)
        if (!read(0x30C0A8u, {g.ld32(block + 0x14) + i * 0x4C, stream}))
            return fail();
    for (uint32_t i = 0; i < g.ld16(block + 0xA); ++i)
        if (!read(0x30C888u, {g.ld32(block + 0x18) + i * 0xB4, stream}))
            return fail();
    for (uint32_t i = 0; i < g.ld16(block + 0xA); ++i)
    {
        if (!read(0x30D130u, {g.ld32(block + 0x1C) + i * 4, stream}))
        {
            setReg(ctx, 5, stream); // the game's delay slot sets a1 for the next read
            return fail();
        }
        if (!read(0x30D130u, {g.ld32(block + 0x1C) + i * 4 + 2, stream}))
            return fail();
        const uint32_t pair = g.ld32(block + 0x1C) + i * 4, expected = 0x6AEF38u + i * 4;
        if (g.ld16(pair + 0) != g.ld16(expected + 0) || g.ld16(pair + 2) != g.ld16(expected + 2))
            return fail();
    }
    jal(rdram, ctx, runtime, 0x2B4A18u, {g.ld32(block + 0xC)});
    if (!read(0x30CD58u, {block + 0xC, stream}))
        return fail();
    const uint32_t header = g.ld32(block + 0xC), count = g.ld16(block + 8);
    if (g.ld32(header + 0) != count || g.ld32(header + 4) != count)
        return fail();
    if (!read(0x30D090u, {block + 0x20, stream}))
    {
        setReg(ctx, 6, stream); // the game's delay slot sets a2 for the next read
        return fail();
    }
    if (!read(0x30D1D0u, {g.ld32(block + 0x24), g.ld16(block + 8), stream}))
        return fail();
    g.st32(out, block);
    ret(ctx, 1);
}
} // namespace fn_002d9390

// ===== 0x2D9610 DestroyUnlessOwned2D9658 (was 002d9610_DestroyUnlessOwned2D9658.cpp) =====
// 0x2D9610 DestroyUnlessOwned2D9658 (obj): calls 0x2D9658(obj), then frees obj through the free hook (0x7310D4) unless obj->+0x0 is
// still set (its other argument registers as the first call left them); returns 1
#include "decomp_d.h"
namespace fn_002d9610 {
PS2X_DECOMP(0x2D9610, DestroyUnlessOwned2D9658, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kHook3 = 0x7310DCu;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2D9658u, {obj});
    if (g.ld32(obj + 0x0) == 0)
        jal(rdram, ctx, runtime, g.ld32(kFreeHook), {obj});
    ret(ctx, 1);
}
} // namespace fn_002d9610

// ===== 0x2D9658 ReleaseModelDataB (was 002d9658_ReleaseModelDataB.cpp) =====
// 0x2D9658 ReleaseModelDataB (d): drops one reference (+0); at 0 it frees its d->+4 0x4C-byte meshes at +0x14 (0x2B2D68 each), the +0x10 array
// (0x2B4B40), the buffers +0x14, +0x18, +0x1C, +0x28, +0x24 with the free hook at 0x7310D4, +0xC with 0x2B4A18 and +0x2C
// (when set) with the hook; returns 1
#include "decomp_d.h"
namespace fn_002d9658 {
PS2X_DECOMP(0x2D9658, ReleaseModelDataB, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t d = arg(ctx, 0);
    const uint32_t refs = g.ld32(d) - 1;
    g.st32(d, refs);
    if (refs != 0)
    {
        ret(ctx, 1);
        return;
    }
    for (uint32_t i = 0; i < g.ld16(d + 4); ++i)
        jal(rdram, ctx, runtime, 0x2B2D68u, {g.ld32(d + 0x14) + i * 0x4C});
    jal(rdram, ctx, runtime, 0x2B4B40u, {g.ld32(d + 0x10)});
    const uint32_t hook = 0x730FC8u + 0x10C;
    for (uint32_t field : {0x14u, 0x18u, 0x1Cu, 0x28u, 0x24u})
        jal(rdram, ctx, runtime, g.ld32(hook), {g.ld32(d + field)});
    jal(rdram, ctx, runtime, 0x2B4A18u, {g.ld32(d + 0xC)});
    const uint32_t extra = g.ld32(d + 0x2C);
    if (extra != 0)
        jal(rdram, ctx, runtime, g.ld32(hook), {extra});
    ret(ctx, 1);
}
} // namespace fn_002d9658

// ===== 0x2D9738 LoadVersionedFile2D9390 (was 002d9738_LoadVersionedFile2D9390.cpp) =====
// 0x2D9738 LoadVersionedFile2D9390 (name): opens name with 0x249C28(name, 1, &info, &version) (a 0x40-byte stack frame); 0 unless that works and the
// version is 0x35000 ... 0x37002; then 0x30D060(&info, name, 1) and returns the value 0x2D9390(&info, &value) gives, or 0
#include "decomp_d.h"
namespace fn_002d9738 {
PS2X_DECOMP(0x2D9738, LoadVersionedFile2D9390, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t name = arg(ctx, 0), info = frame.at(0);
    jal(rdram, ctx, runtime, 0x249C28u, {name, 1u, frame.at(0x10), frame.at(0x14)});
    const uint32_t version = g.ld32(frame.at(0x14));
    if (reg64(ctx, 2) == 0 || !(version - 0x35000u < 0x2003u))
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x30D060u, {info, name, 1u});
    jal(rdram, ctx, runtime, 0x2D9390u, {info, frame.at(0x18)});
    const uint64_t ok = reg64(ctx, 2);
    const uint32_t value = g.ld32(frame.at(0x18));
    ret(ctx, ok != 0 ? value : 0u);
}
} // namespace fn_002d9738

// ===== 0x2D9800 CallChannelUpdate (was 002d9800_CallChannelUpdate.cpp) =====
// 0x2D9800 CallChannelUpdate(...): passes its arguments straight on to 0x2D8D40 and returns what that returns.
// 0x10-byte frame: ra +0. Reached only through a pointer; its funcs2 entry 0x2D97B0 starts with twenty dead
// instructions (epilogue pieces of the functions before).
#include "ps2x_decomp.h"
namespace fn_002d9800 {
PS2X_DECOMP(0x2D9800, CallChannelUpdate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    call(rdram, ctx, runtime, 0x2D8D40u);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_002d9800

// ===== 0x2D9820 Forward2D9820To2D8E20 (was 002d9820_Forward2D9820To2D8E20.cpp) =====
// 0x2D9820 Forward2D9820To2D8E20 (...): calls 0x2D8E20 with the same arguments and returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002d9820 {
PS2X_DECOMP(0x2D9820, Forward2D9820To2D8E20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2D8E20u)), retVoid(ctx));
}
} // namespace fn_002d9820

// ===== 0x2D9840 Forward2D9840To2D8BA0 (was 002d9840_Forward2D9840To2D8BA0.cpp) =====
// 0x2D9840 Forward2D9840To2D8BA0 (...): calls 0x2D8BA0 with the same arguments and returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002d9840 {
PS2X_DECOMP(0x2D9840, Forward2D9840To2D8BA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2D8BA0u)), retVoid(ctx));
}
} // namespace fn_002d9840

// ===== 0x2D9860 InstallHandler2D9880 (was 002d9860_InstallHandler2D9880.cpp) =====
// 0x2D9860 InstallHandler2D9880 (): stores 0x2D9880 (a handler) at 0x6840A8 and 1 at gp-0x74B4; returns 1
#include "decomp_d.h"
namespace fn_002d9860 {
PS2X_DECOMP(0x2D9860, InstallHandler2D9880, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x6840A8u, 0x2D9880u);
    g.st32(reg(ctx, 28) - 0x74B4, 1);
    ret(ctx, 1);
}
} // namespace fn_002d9860

// ===== 0x2D9880 Call2D8BA0AndRelease34 (was 002d9880_Call2D8BA0AndRelease34.cpp) =====
// 0x2D9880 Call2D8BA0AndRelease34 (obj): 0x2D8BA0(obj); then, if obj->+0x34 is set, 0x2267A0(obj->+0x34, obj->+0x10->+8, 0); returns obj
#include "decomp_d.h"
namespace fn_002d9880 {
PS2X_DECOMP(0x2D9880, Call2D8BA0AndRelease34, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2D8BA0u);
    const uint32_t p = g.ld32(obj + 0x34);
    setReg(ctx, 4, p);
    setReg(ctx, 6, 0);
    if (p != 0)
        jal(rdram, ctx, runtime, 0x2267A0u, {p, g.ld32(g.ld32(obj + 0x10) + 8), 0u});
    ret(ctx, obj);
}
} // namespace fn_002d9880

// ===== 0x2D98D0 InitChannelPool (was 002d98d0_InitChannelPool.cpp) =====
// 0x2D98D0 InitChannelPool(): empties the channel list at gp-0x7040 (next / prev both pointing at itself) and makes
// the pool 0x707BF8 of 0x18-byte entries (0x2E09C0(0x18, 0x40, 0x40, 0, pool, 0x4080B)). Only when that works is
// the system marked started (gp-0x74B0 = 1) and 1 returned; else 0.
// 0x10-byte frame: ra +0. Reached only through a pointer; its funcs2 entry 0x2D98C0 starts with four dead
// instructions of the functions before.
#include "ps2x_decomp.h"
namespace fn_002d98d0 {
PS2X_DECOMP(0x2D98D0, InitChannelPool, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const uint32_t gp = reg(ctx, 28), list = gp - 0x7040u;
    g.st32(gp - 0x703Cu, list);
    g.st32(list, list);
    setReg(ctx, 4, 0x18);
    setReg(ctx, 5, 0x40);
    setReg(ctx, 6, 0x40);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0x707BF8u);
    setReg(ctx, 9, 0x4080Bu);
    call(rdram, ctx, runtime, 0x2E09C0u);
    const bool made = reg64(ctx, 2) != 0;
    if (made)
        g.st32(gp - 0x74B0u, 1);
    setReg(ctx, 2, made ? 1u : 0u);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_002d98d0

// ===== 0x2D9930 FreeAllInRing7040 (was 002d9930_FreeAllInRing7040.cpp) =====
// 0x2D9930 FreeAllInRing7040 (): 0x2D9AD0(node - 8, 0) for every node of the ring at gp-0x7040 until it is empty, then
// 0x2E0B40(0x707BF8) and clears gp-0x74B0
#include "decomp_d.h"
namespace fn_002d9930 {
PS2X_DECOMP(0x2D9930, FreeAllInRing7040, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t head = gp - 0x7040;
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(head))
        jal(rdram, ctx, runtime, 0x2D9AD0u, {node - 8, 0u});
    jal(rdram, ctx, runtime, 0x2E0B40u, {0x707BF8u});
    g.st32(gp - 0x74B0, 0);
    retVoid(ctx);
}
} // namespace fn_002d9930

// ===== 0x2D9990 CreateSoundRef (was 002d9990_CreateSoundRef.cpp) =====
// 0x2D9990 CreateSoundRef (owner, sub, params): makes a reference with 0x2D9F48(params; a local {2, 0, ...} when none): +0 = owner, +4 and
// +0x14 cleared, flag 2 in +0x10; with a sub-object (given, or owner->+0->+0x4C->+0) +4 = 0x2DAB60(sub, owner->+0,
// params->+0xC, params->+0x10), and when that fails the reference is freed (0x2D9F98) and 0 returned; counts a use on the
// owner (its +0x20 table at the index in the low 28 bits of its type's +0x40, or +0x28) and puts the reference at the
// head of the list at gp-0x7040 (links +8 next, +0xC prev); returns it
#include "decomp_d.h"
namespace fn_002d9990 {
PS2X_DECOMP(0x2D9990, CreateSoundRef, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint64_t owner64 = reg64(ctx, 4);
    const uint32_t owner = static_cast<uint32_t>(owner64), head = 0x6BB070u - 0x7040u;
    uint64_t params64 = reg64(ctx, 6), sub64 = reg64(ctx, 5);
    if (params64 == 0)
    {
        const uint32_t local = frame.at(0);
        g.st32(local + 0x10, 0);
        g.st32(local, 2);
        g.st32(local + 0xC, 0);
        g.st32(local + 8, 0);
        g.st32(local + 4, 0);
        g.st32(local + 0x14, 0);
        params64 = local;
    }
    const uint32_t params = static_cast<uint32_t>(params64);
    setReg64(ctx, 4, params64);
    jal(rdram, ctx, runtime, 0x2D9F48u);
    const uint64_t ref64 = reg64(ctx, 2);
    const uint32_t ref = static_cast<uint32_t>(ref64);
    if (ref64 == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(ref, owner);
    g.st32(ref + 4, 0);
    g.st32(ref + 0x14, 0);
    g.st32(ref + 0x10, g.ld32(ref + 0x10) | 2);
    if (sub64 == 0)
        sub64 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(g.ld32(g.ld32(owner) + 0x4C)))));
    if (sub64 != 0)
    {
        setReg(ctx, 5, g.ld32(owner));
        setReg64(ctx, 4, sub64);
        setReg(ctx, 7, g.ld32(params + 0x10));
        setReg(ctx, 6, g.ld32(params + 0xC));
        jal(rdram, ctx, runtime, 0x2DAB60u);
        g.st32(ref + 4, static_cast<uint32_t>(reg64(ctx, 2)));
        if (reg64(ctx, 2) == 0)
        {
            setReg64(ctx, 4, ref64);
            jal(rdram, ctx, runtime, 0x2D9F98u);
            ret(ctx, 0);
            return;
        }
    }
    const uint32_t own = g.ld32(ref);
    const uint32_t table = g.ld32(own + 0x20);
    uint32_t counter;
    if (table != 0)
        counter = table + (g.ld32(g.ld32(own) + 0x40) & 0x0FFFFFFFu);
    else
        counter = own + 0x28;
    g.st32(counter, g.ld32(counter) + 1);
    g.st32(ref + 0xC, 0);
    g.st32(ref + 8, 0);
    const uint32_t first = g.ld32(head);
    g.st32(ref + 0xC, head);
    g.st32(ref + 8, first);
    g.st32(g.ld32(head) + 4, ref + 8);
    g.st32(head, ref + 8);
    setReg64(ctx, 2, ref64);
    retVoid(ctx);
}
} // namespace fn_002d9990

// ===== 0x2D9AD0 ReleaseSoundRef (was 002d9ad0_ReleaseSoundRef.cpp) =====
// 0x2D9AD0 ReleaseSoundRef (ref, out): clears a 16-byte local result (used when out is 0); a ref with uses left (+0x14) only counts down;
// otherwise notes ref->+4 in out+0xC when 0x2DB0E0(+4) gives 1, drops the owner's (ref->+0) use count (in the owner's
// +0x20 table at the index in the low 28 bits of its type's +0x40, or at +0x28) and on 0 detaches it with
// 0x2DA708(owner, out+0, out+4) unless flag 2; unlinks ref (+8 next, +0xC prev), hands it to 0x2E07A8(0x707BF8, ref)
// without flag 1, and sets out+8 = ref
#include "decomp_d.h"
namespace fn_002d9ad0 {
PS2X_DECOMP(0x2D9AD0, ReleaseSoundRef, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint64_t ref64 = reg64(ctx, 4);
    const uint32_t ref = static_cast<uint32_t>(ref64);
    uint32_t out = arg(ctx, 1);
    setReg(ctx, 4, frame.at(0));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x10);
    jal(rdram, ctx, runtime, 0x3124F4u);
    if (out == 0)
        out = frame.at(0);
    const uint32_t uses = g.ld32(ref + 0x14);
    if (uses != 0)
    {
        g.st32(ref + 0x14, uses - 1);
        ret(ctx, uses - 1);
        return;
    }
    const uint32_t sub = g.ld32(ref + 4);
    if (sub != 0)
    {
        setReg(ctx, 4, sub);
        jal(rdram, ctx, runtime, 0x2DB0E0u);
        if (reg64(ctx, 2) == 1)
            g.st32(out + 0xC, g.ld32(ref + 4));
    }
    const uint32_t owner = g.ld32(ref);
    const uint32_t table = g.ld32(owner + 0x20);
    setReg(ctx, 6, owner);
    setReg(ctx, 5, table);
    uint32_t counter;
    if (table != 0)
    {
        setReg(ctx, 4, g.ld32(owner));
        counter = table + (g.ld32(g.ld32(owner) + 0x40) & 0x0FFFFFFFu);
    }
    else
        counter = owner + 0x28;
    const uint32_t left = g.ld32(counter) - 1;
    g.st32(counter, left);
    if (left == 0 && (g.ld32(ref + 0x10) & 2) == 0)
    {
        setReg(ctx, 4, owner);
        setReg(ctx, 5, g.ld32(out));
        setReg(ctx, 6, g.ld32(out + 4));
        jal(rdram, ctx, runtime, 0x2DA708u);
    }
    g.st32(g.ld32(ref + 0xC), g.ld32(ref + 8));
    g.st32(g.ld32(ref + 8) + 4, g.ld32(ref + 0xC));
    if ((g.ld32(ref + 0x10) & 1) != 0)
        setReg(ctx, 2, 1);
    else
    {
        setReg(ctx, 4, 0x707BF8u);
        setReg64(ctx, 5, ref64);
        jal(rdram, ctx, runtime, 0x2E07A8u);
    }
    g.st32(out + 8, ref);
    retVoid(ctx);
}
} // namespace fn_002d9ad0
