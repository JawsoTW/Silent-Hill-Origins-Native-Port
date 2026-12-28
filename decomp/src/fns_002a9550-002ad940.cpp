// Hand-written game functions 0x2A9550 to 0x2AD940 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x2A9550 RaycastShape
//   0x2A9890 GetSupportPoint
//   0x2A9A38 TransformConvexFace
//   0x2A9C08 DestroyViaMethod04
//   0x2A9C38 CallMethod04
//   0x2A9C68 SetFloat4C_2A9C68
//   0x2A9C70 SetHalf5A
//   0x2A9C80 Copy64Unless2
//   0x2A9CC0 DrawWithTransform
//   0x2A9D58 SetTreeFloat54
//   0x2A9DE8 SetTreeFloat50
//   0x2A9E80 GetPointInWorld
//   0x2A9F80 CallMethod10
//   0x2A9FA8 CallWithLocalVector
//   0x2AA0A8 GetExtentInFrame
//   0x2AA1C8 InitTransform
//   0x2AA240 GetExtentAlong
//   0x2AA350 IntersectRayCylinder
//   0x2AA550 IntersectRayTorus
//   0x2AA760 NormalizeOrScale
//   0x2AA858 ClipAgainstPlane
//   0x2AA8E8 ClipSegmentToPlane
//   0x2AA9B8 IntersectRaySphere
//   0x2AAAE8 GetShapeSphere
//   0x2AAC40 GetBoxInertia
//   0x2AAD70 ShapeBounds
//   0x2AB048 CollectGridTriangles
//   0x2AB2A0 GatherShapeContacts
//   0x2AB560 ClearField40
//   0x2AB570 CreateWithTwoValues
//   0x2AB5D0 ConstructWithVtable6AE578
//   0x2AB630 ReturnThirdArg2AB630
//   0x2AB638 ReturnFalse2AB638
//   0x2AB640 ReturnFalse2AB640
//   0x2AB648 GetSphereExtent
//   0x2AB6D8 GetHalfDepthMinusRadius
//   0x2AB730 ReturnFalse2AB730
//   0x2AB738 AddTrianglePairRecord
//   0x2AB8C0 AddContactPoint
//   0x2ABA10 LoadAtGpOffset2ABA10
//   0x2ABA38 LoadAtGpOffset2ABA38
//   0x2ABA90 InitMeshSet
//   0x2ABB88 ClearChainAndFree
//   0x2ABC18 CallEntryIfBitSet
//   0x2ABC88 LayoutTables
//   0x2ABDF0 WorkSize2ABDF0
//   0x2ABF00 CreateWorld_2ABF00
//   0x2AC5E0 AddBodyToWorld
//   0x2AC838 RemoveFromSlotSet
//   0x2AC958 GatherPairsOfBody
//   0x2ACCB8 GatherBodyPairs
//   0x2ACEE0 SetItemFlag2ACEE0
//   0x2AD018 CreateFromDescription
//   0x2AD098 Call2B4B40Return1
//   0x2AD0B8 SetBit
//   0x2AD128 SetInSet
//   0x2AD1F8 SetItemBit
//   0x2AD2E0 IfBitSetCall2B7C48
//   0x2AD350 TryAddToSet
//   0x2AD448 RemoveFromSet
//   0x2AD508 PopFromList28
//   0x2AD538 AppendToList28
//   0x2AD560 PopFreeItem
//   0x2AD5A0 AppendToList38
//   0x2AD5C8 Call2B7CE8Id
//   0x2AD5E8 Call2B7D08Self
//   0x2AD618 GetField2C_2AD618
//   0x2AD620 GetField3C_2AD620
//   0x2AD628 CreateObject20
//   0x2AD690 InitMeshWork
//   0x2AD828 DestroyObject2AD828
//   0x2AD8A0 GetField4_2AD8A0
//   0x2AD8A8 GetField0
//   0x2AD8B0 TableAdd2AD8B0
//   0x2AD940 TableRemove2AD940

// ===== 0x2A9550 RaycastShape (was 002a9550_RaycastShape.cpp) =====
// 0x2A9550 RaycastShape (shape, xf, from, to, hit): casts the segment from-to at a shape through its type's ray function (type +0x28):
// unless the type (+0x5C, flag 2 at +0x40) or the shape (+0xC bit 0x20000) says it is already in world space, the frame
// is the shape itself or, with xf, xf combined with the shape by 0x24B670 into a stack matrix; the segment is taken into
// that frame (rows of 0x10, origin +0x30) and a hit's point (+4) and normal (+0x10) are taken back out. Returns the ray
// function's answer
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a9550 {
PS2X_DECOMP(0x2A9550, RaycastShape, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xF0);
    const uint32_t shape = arg(ctx, 0), hit = arg(ctx, 4);
    uint32_t xf = arg(ctx, 1), from = arg(ctx, 2), to = arg(ctx, 3);
    const uint32_t sp = frame.at(0);
    if ((g.ld32(g.ld32(shape + 0x5C) + 0x40) & 2) == 0 && (g.ld32(shape + 0xC) & 0x20000) == 0)
        xf = xf != 0 ? jal(rdram, ctx, runtime, 0x24B670u, {sp, shape, xf}) : shape;
    const auto dot3 = [&](float x, float y, float z, uint32_t a, uint32_t b, uint32_t c) {
        return add_s(add_s(mul_s(x, g.ldf(a)), mul_s(y, g.ldf(b))), mul_s(z, g.ldf(c)));
    };
    if (xf != 0)
    {
        // the segment in the frame: (p - origin) times the rows
        const uint32_t ends[2] = {from, to};
        for (int e = 0; e < 2; ++e)
        {
            const uint32_t local = sp + 0x40 + e * 0x10;
            const float dx = sub_s(g.ldf(ends[e]), g.ldf(xf + 0x30));
            const float dy = sub_s(g.ldf(ends[e] + 4), g.ldf(xf + 0x34));
            const float dz = sub_s(g.ldf(ends[e] + 8), g.ldf(xf + 0x38));
            g.stf(sp + 0x60 + e * 0x10, dx);
            g.stf(sp + 0x64 + e * 0x10, dy);
            g.stf(sp + 0x68 + e * 0x10, dz);
            for (uint32_t r = 0; r < 3; ++r)
                g.stf(local + r * 4, dot3(dx, dy, dz, xf + r * 0x10, xf + r * 0x10 + 4, xf + r * 0x10 + 8));
        }
        from = sp + 0x40;
        to = sp + 0x50;
    }
    const uint32_t answer = jal(rdram, ctx, runtime, g.ld32(g.ld32(shape + 0x5C) + 0x28), {shape, from, to, hit});
    if (answer == 0 || xf == 0)
    {
        ret(ctx, answer);
        return;
    }
    // the hit back out: the point by the columns plus the origin, the normal by the columns
    const float px = g.ldf(hit + 4), py = g.ldf(hit + 8), pz = g.ldf(hit + 0xC);
    float world[3];
    for (uint32_t c = 0; c < 3; ++c)
    {
        world[c] = dot3(px, py, pz, xf + c * 4, xf + 0x10 + c * 4, xf + 0x20 + c * 4);
        g.stf(sp + 0x80 + c * 4, world[c]);
    }
    for (uint32_t c = 0; c < 3; ++c)
        g.stf(hit + 4 + c * 4, add_s(world[c], g.ldf(xf + 0x30 + c * 4)));
    g.stu64(sp + 0x40, g.ldu64(hit + 0x10));
    g.st32(sp + 0x48, g.ld32(hit + 0x18));
    const float nx = g.ldf(sp + 0x40), ny = g.ldf(sp + 0x44), nz = g.ldf(sp + 0x48);
    for (uint32_t c = 0; c < 3; ++c)
        g.stf(hit + 0x10 + c * 4, dot3(nx, ny, nz, xf + c * 4, xf + 0x10 + c * 4, xf + 0x20 + c * 4));
    ctx->f[0] = g.ldf(xf + 0x28);
    ret(ctx, answer);
}
} // namespace fn_002a9550

// ===== 0x2A9890 GetSupportPoint (was 002a9890_GetSupportPoint.cpp) =====
// 0x2A9890 GetSupportPoint (shape, m, dir, out): the shape's support point along dir from its class (method +0x14 of the table at +0x5C:
// (shape, dir, out)); with a matrix m (4x4 rows, translation +0x30) dir is first turned into the shape's space (times m's
// rotation rows) and the point given back is moved out of it again (times the columns plus the translation). Returns the
// point (0 when the class gave none)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a9890 {
PS2X_DECOMP(0x2A9890, GetSupportPoint, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t sp = frame.at(0);
    const uint32_t shape = arg(ctx, 0), m = arg(ctx, 1);
    const bool hasM = reg64(ctx, 5) != 0;
    const uint32_t dir = arg(ctx, 2);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    if (hasM)
    {
        for (uint32_t row = 0; row < 3; ++row) // dir in the shape's space
        {
            const uint32_t r = m + 0x10 * row;
            st(sp + 4 * row, add_s(add_s(mul_s(ld(dir), ld(r)), mul_s(ld(dir + 4), ld(r + 4))), mul_s(ld(dir + 8), ld(r + 8))));
        }
    }
    const uint32_t method = g.ld32(g.ld32(shape + 0x5C) + 0x14);
    if (hasM)
        setReg(ctx, 5, sp);
    else
        setReg64(ctx, 5, reg64(ctx, 6)); // the caller's dir register as it is
    setReg64(ctx, 6, reg64(ctx, 7)); // out
    jal(rdram, ctx, runtime, method);
    const uint32_t point = static_cast<uint32_t>(reg64(ctx, 2));
    if (reg64(ctx, 2) != 0 && hasM)
    {
        const float px = ld(point), py = ld(point + 4), pz = ld(point + 8);
        float w[3];
        for (uint32_t col = 0; col < 3; ++col)
            w[col] = add_s(add_s(mul_s(px, ld(m + 4 * col)), mul_s(py, ld(m + 0x10 + 4 * col))), mul_s(pz, ld(m + 0x20 + 4 * col)));
        for (uint32_t col = 0; col < 3; ++col)
        {
            ctx->f[0] = add_s(w[col], ld(m + 0x30 + 4 * col));
            st(point + 4 * col, ctx->f[0]);
        }
    }
    retVoid(ctx);
}
} // namespace fn_002a9890

// ===== 0x2A9A38 TransformConvexFace (was 002a9a38_TransformConvexFace.cpp) =====
// 0x2A9A38 TransformConvexFace (face, m): moves a face by the 4x4 matrix m (rows of 16 bytes, translation +0x30): each of its +0x54 points (16 bytes
// each at +0x50) becomes point times m plus the translation, the plane normal (+0) is turned by m's rotation and the plane
// distance (+0xC) becomes normal . first point (or . the translation when there are no points). Returns face (f0 = distance)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a9a38 {
PS2X_DECOMP(0x2A9A38, TransformConvexFace, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t face64 = reg64(ctx, 4);
    const uint32_t face = static_cast<uint32_t>(face64), m = arg(ctx, 1);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    const auto row = [&](float x, float y, float z, uint32_t col) { // x * m[0][col] + y * m[1][col] + z * m[2][col]
        return add_s(add_s(mul_s(x, ld(m + col)), mul_s(y, ld(m + 0x10 + col))), mul_s(z, ld(m + 0x20 + col)));
    };
    const uint32_t count = g.ld16(face + 0x54);
    uint32_t point = g.ld32(face + 0x50);
    for (uint32_t i = 0; i < count; ++i, point += 0x10)
    {
        const float px = ld(point), py = ld(point + 4), pz = ld(point + 8);
        const float x = row(px, py, pz, 0), y = row(px, py, pz, 4), z = row(px, py, pz, 8);
        st(point, add_s(x, ld(m + 0x30)));
        st(point + 4, add_s(y, ld(m + 0x34)));
        st(point + 8, add_s(z, ld(m + 0x38)));
    }
    const float nx = ld(face), ny = ld(face + 4), nz = ld(face + 8);
    const float x = row(nx, ny, nz, 0);
    st(face, x);
    const float y = row(nx, ny, nz, 4);
    st(face + 4, y);
    const float z = row(nx, ny, nz, 8);
    st(face + 8, z);
    uint32_t on = m + 0x30; // a point on the plane: the first point, or the translation
    if (g.ld16(face + 0x54) != 0)
        on = g.ld32(face + 0x50);
    ctx->f[0] = add_s(add_s(mul_s(x, ld(on)), mul_s(y, ld(on + 4))), mul_s(z, ld(on + 8)));
    st(face + 0xC, ctx->f[0]);
    setReg64(ctx, 2, face64);
    retVoid(ctx);
}
} // namespace fn_002a9a38

// ===== 0x2A9C08 DestroyViaMethod04 (was 002a9c08_DestroyViaMethod04.cpp) =====
// 0x2A9C08 DestroyViaMethod04 (obj): calls CallMethod04(obj) (0x2A9C38), then FreeAlignedBlock(obj) (0x2B4B40); returns 1
#include "decomp_d.h"
namespace fn_002a9c08 {
PS2X_DECOMP(0x2A9C08, DestroyViaMethod04, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2A9C38u);
    jal(rdram, ctx, runtime, 0x2B4B40u, {obj});
    ret(ctx, 1);
}
} // namespace fn_002a9c08

// ===== 0x2A9C38 CallMethod04 (was 002a9c38_CallMethod04.cpp) =====
// 0x2A9C38 CallMethod04 (obj, ...): calls obj->+0x5C (method table) ->+4 with all the caller's arguments unchanged; returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002a9c38 {
PS2X_DECOMP(0x2A9C38, CallMethod04, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t methods = g.ld32(arg(ctx, 0) + 0x5C);
    (static_cast<void>(jal(rdram, ctx, runtime, g.ld32(methods + 4))), retVoid(ctx));
}
} // namespace fn_002a9c38

// ===== 0x2A9C68 SetFloat4C_2A9C68 (was 002a9c68_SetFloat4C_2A9C68.cpp) =====
// 0x2A9C68 SetFloat4C_2A9C68(obj, f12): the float at +0x4C of the object = the float argument (f12).
#include "ps2x_decomp.h"
namespace fn_002a9c68 {
PS2X_DECOMP(0x2A9C68, SetFloat4C_2A9C68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj + 0x4C, farg(ctx, 0));
    retVoid(ctx);
}
} // namespace fn_002a9c68

// ===== 0x2A9C70 SetHalf5A (was 002a9c70_SetHalf5A.cpp) =====
// 0x2A9C70 SetHalf5A (obj, v): the 16-bit obj->+0x5A = v (v0 left as it was)
#include "decomp_d.h"
namespace fn_002a9c70 {
PS2X_DECOMP(0x2A9C70, SetHalf5A, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st16(arg(ctx, 0) + 0x5A, static_cast<uint16_t>(arg(ctx, 1)));
    retVoid(ctx);
}
} // namespace fn_002a9c70

// ===== 0x2A9C80 Copy64Unless2 (was 002a9c80_Copy64Unless2.cpp) =====
// 0x2A9C80 Copy64Unless2 (dst, src): unless bit 2 of dst->+0x5C->+0x40 is set, copies 64 bytes as four quadwords (lq / sq,
// addresses rounded down to 16); then v0 / v1 hold the last two quadwords, else v0 = 2
#include "decomp_d.h"
namespace fn_002a9c80 {
PS2X_DECOMP(0x2A9C80, Copy64Unless2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t flag = g.ld32(g.ld32(dst + 0x5C) + 0x40) & 2u;
    if (flag != 0)
    {
        ret(ctx, flag);
        return;
    }
    for (uint32_t o = 0; o < 0x40; o += 0x10)
    {
        const uint32_t s = (src + o) & ~0xFu, d = (dst + o) & ~0xFu;
        const uint64_t lo = g.ld64(s), hi = g.ld64(s + 8);
        g.st64(d, lo);
        g.st64(d + 8, hi);
        const uint64_t q[2] = {lo, hi};
        std::memcpy(&ctx->r[o == 0x30 ? 3 : 2], q, 16);
    }
    retVoid(ctx);
}
} // namespace fn_002a9c80

// ===== 0x2A9CC0 DrawWithTransform (was 002a9cc0_DrawWithTransform.cpp) =====
// 0x2A9CC0 DrawWithTransform (obj, xf, a2, a3): obj's class (+0x5C) slot +0x10 is called as (obj, m, a2, a3); m is xf as given when the
// class flags (+0x40) have bit 1 or obj->+0xC has 0x20000, else obj itself when xf is 0, else 0x24B670(tmp, obj, xf) (a
// 0x40-byte matrix on the stack)
#include "decomp_d.h"
namespace fn_002a9cc0 {
PS2X_DECOMP(0x2A9CC0, DrawWithTransform, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), a2 = reg64(ctx, 6), a3 = reg64(ctx, 7);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame frame(ctx, 0x80);
    uint64_t m = reg64(ctx, 5);
    if ((g.ld32(g.ld32(obj + 0x5C) + 0x40) & 2) == 0 && (g.ld32(obj + 0xC) & 0x20000u) == 0)
    {
        if (m == 0)
            m = obj64;
        else
        {
            setReg(ctx, 4, frame.at(0));
            setReg64(ctx, 5, obj64);
            setReg64(ctx, 6, m);
            jal(rdram, ctx, runtime, 0x24B670u);
            m = reg64(ctx, 2);
        }
    }
    const uint32_t draw = g.ld32(g.ld32(obj + 0x5C) + 0x10);
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, m);
    setReg64(ctx, 6, a2);
    setReg64(ctx, 7, a3);
    jal(rdram, ctx, runtime, draw);
    retVoid(ctx);
}
} // namespace fn_002a9cc0

// ===== 0x2A9D58 SetTreeFloat54 (was 002a9d58_SetTreeFloat54.cpp) =====
// 0x2A9D58 SetTreeFloat54 (node, f12): for a group node (node->+0x5C points at 8): itself on each of its children (node->+0x40:
// {array +0, count +4}, 0x60 bytes each, the count read again each time); then node->+0x54 = f12. Returns what the
// game's v0 holds: the node's +0x5C when it isn't a group, else 0
#include "decomp_d.h"
namespace fn_002a9d58 {
PS2X_DECOMP(0x2A9D58, SetTreeFloat54, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    const float v = ctx->f[12];
    const uint32_t type = g.ld32(node + 0x5C);
    uint32_t r = type;
    if (g.ld16(type) == 8)
    {
        r = 0;
        for (uint32_t i = 0, off = 0; i < g.ld32(g.ld32(node + 0x40) + 4); ++i, off += 0x60)
        {
            ctx->f[12] = v;
            jal(rdram, ctx, runtime, 0x2A9D58u, {g.ld32(g.ld32(node + 0x40)) + off});
        }
    }
    g.stf(node + 0x54, v);
    ret(ctx, r);
}
} // namespace fn_002a9d58

// ===== 0x2A9DE8 SetTreeFloat50 (was 002a9de8_SetTreeFloat50.cpp) =====
// 0x2A9DE8 SetTreeFloat50 (node, f12): for a group node (node->+0x5C points at 8): itself on each of its children (node->+0x40:
// {array +0, count +4}, 0x60 bytes each, the count read again each time); then node->+0x50 = f12. Returns what the
// game's v0 holds: the node's +0x5C when it isn't a group, else 0
#include "decomp_d.h"
namespace fn_002a9de8 {
PS2X_DECOMP(0x2A9DE8, SetTreeFloat50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    const float v = ctx->f[12];
    const uint32_t type = g.ld32(node + 0x5C);
    uint32_t r = type;
    if (g.ld16(type) == 8)
    {
        r = 0;
        for (uint32_t i = 0, off = 0; i < g.ld32(g.ld32(node + 0x40) + 4); ++i, off += 0x60)
        {
            ctx->f[12] = v;
            jal(rdram, ctx, runtime, 0x2A9DE8u, {g.ld32(g.ld32(node + 0x40)) + off});
        }
    }
    g.stf(node + 0x50, v);
    ret(ctx, r);
}
} // namespace fn_002a9de8

// ===== 0x2A9E80 GetPointInWorld (was 002a9e80_GetPointInWorld.cpp) =====
// 0x2A9E80 GetPointInWorld (obj, m, which): p = obj's class (+0x5C) +8 slot (obj, which) (0 gives 0); with a matrix m, p is moved into its space
// in place: p = (p.x * row0 + p.y * row1 + p.z * row2) + m->+0x30..; returns p
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a9e80 {
PS2X_DECOMP(0x2A9E80, GetPointInWorld, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t m64 = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0), m = static_cast<uint32_t>(m64);
    Frame frame(ctx, 0x30);
    const uint32_t tmp = frame.at(0);
    setReg64(ctx, 5, reg64(ctx, 6));
    jal(rdram, ctx, runtime, g.ld32(g.ld32(obj + 0x5C) + 8));
    const uint64_t p64 = reg64(ctx, 2);
    if (p64 == 0 || m64 == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t p = static_cast<uint32_t>(p64);
    const float x = add_s(add_s(mul_s(g.ldf(p), g.ldf(m)), mul_s(g.ldf(p + 4), g.ldf(m + 0x10))), mul_s(g.ldf(p + 8), g.ldf(m + 0x20)));
    g.stf(tmp, x);
    const float y = add_s(add_s(mul_s(g.ldf(p), g.ldf(m + 4)), mul_s(g.ldf(p + 4), g.ldf(m + 0x14))), mul_s(g.ldf(p + 8), g.ldf(m + 0x24)));
    g.stf(tmp + 4, y);
    const float z = add_s(add_s(mul_s(g.ldf(p), g.ldf(m + 8)), mul_s(g.ldf(p + 4), g.ldf(m + 0x18))), mul_s(g.ldf(p + 8), g.ldf(m + 0x28)));
    g.stf(tmp + 8, z);
    g.stf(p, add_s(x, g.ldf(m + 0x30)));
    const float m34 = g.ldf(m + 0x34);
    g.stf(p + 4, add_s(g.ldf(tmp + 4), m34));
    const float m38 = g.ldf(m + 0x38);
    ctx->f[0] = add_s(g.ldf(tmp + 8), m38);
    g.stf(p + 8, ctx->f[0]);
    retVoid(ctx);
}
} // namespace fn_002a9e80

// ===== 0x2A9F80 CallMethod10 (was 002a9f80_CallMethod10.cpp) =====
// 0x2A9F80 CallMethod10 (obj, ...): calls obj->+0x5C (method table) ->+0x10 with all the caller's arguments unchanged; returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002a9f80 {
PS2X_DECOMP(0x2A9F80, CallMethod10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t methods = g.ld32(arg(ctx, 0) + 0x5C);
    (static_cast<void>(jal(rdram, ctx, runtime, g.ld32(methods + 0x10))), retVoid(ctx));
}
} // namespace fn_002a9f80

// ===== 0x2A9FA8 CallWithLocalVector (was 002a9fa8_CallWithLocalVector.cpp) =====
// 0x2A9FA8 CallWithLocalVector (obj, m, a, v, t0): calls obj's class (+0x5C) +0x18 slot (obj, a, v', t0), where v' is v rotated by m's 3x3 part
// (a local vector) or v itself without m; when it gives a result and there is an m, 0x2A9A38(result, m); returns the result
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a9fa8 {
PS2X_DECOMP(0x2A9FA8, CallWithLocalVector, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t m64 = reg64(ctx, 5), t0 = reg64(ctx, 8);
    const uint32_t obj = arg(ctx, 0), m = static_cast<uint32_t>(m64);
    Frame frame(ctx, 0x40);
    const uint32_t local = frame.at(0);
    setReg64(ctx, 5, reg64(ctx, 6));
    setReg64(ctx, 6, reg64(ctx, 7));
    if (m64 != 0)
    {
        const uint32_t v = arg(ctx, 2);
        g.stf(local, add_s(add_s(mul_s(g.ldf(v), g.ldf(m)), mul_s(g.ldf(v + 4), g.ldf(m + 4))), mul_s(g.ldf(v + 8), g.ldf(m + 8))));
        g.stf(local + 4, add_s(add_s(mul_s(g.ldf(v), g.ldf(m + 0x10)), mul_s(g.ldf(v + 4), g.ldf(m + 0x14))), mul_s(g.ldf(v + 8), g.ldf(m + 0x18))));
        g.stf(local + 8, add_s(add_s(mul_s(g.ldf(v), g.ldf(m + 0x20)), mul_s(g.ldf(v + 4), g.ldf(m + 0x24))), mul_s(g.ldf(v + 8), g.ldf(m + 0x28))));
        setReg(ctx, 6, local);
    }
    setReg64(ctx, 7, t0);
    jal(rdram, ctx, runtime, g.ld32(g.ld32(obj + 0x5C) + 0x18));
    const uint64_t r = reg64(ctx, 2);
    if (r != 0 && m64 != 0)
    {
        setReg64(ctx, 4, r);
        setReg64(ctx, 5, m64);
        jal(rdram, ctx, runtime, 0x2A9A38u);
    }
    setReg64(ctx, 2, r);
    retVoid(ctx);
}
} // namespace fn_002a9fa8

// ===== 0x2AA0A8 GetExtentInFrame (was 002aa0a8_GetExtentInFrame.cpp) =====
// 0x2AA0A8 GetExtentInFrame (obj, frame, dir, &a, &b): with a frame (3 rows + position at +0x30), dir is turned into the frame's space
// and the shape's own +0x20 class call (obj->+0x5C) gives the extent along it, then both results are moved by
// dot(dir, position); without one the call gets dir as it is; returns f0 = b
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002aa0a8 {
PS2X_DECOMP(0x2AA0A8, GetExtentInFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint64_t obj64 = reg64(ctx, 4), out1 = reg64(ctx, 7), out2 = reg64(ctx, 8);
    const uint32_t obj = static_cast<uint32_t>(obj64), m = arg(ctx, 1), dir = arg(ctx, 2);
    float offset = 0.0f;
    uint32_t local = dir;
    if (m != 0)
    {
        const float x = g.ldf(dir), y = g.ldf(dir + 4), z = g.ldf(dir + 8);
        offset = add_s(add_s(mul_s(x, g.ldf(m + 0x30)), mul_s(y, g.ldf(m + 0x34))), mul_s(z, g.ldf(m + 0x38)));
        local = frame.at(0);
        g.stf(local, add_s(add_s(mul_s(x, g.ldf(m)), mul_s(y, g.ldf(m + 4))), mul_s(z, g.ldf(m + 8))));
        g.stf(local + 4, add_s(add_s(mul_s(g.ldf(dir), g.ldf(m + 0x10)), mul_s(g.ldf(dir + 4), g.ldf(m + 0x14))),
                               mul_s(g.ldf(dir + 8), g.ldf(m + 0x18))));
        g.stf(local + 8, add_s(add_s(mul_s(g.ldf(dir), g.ldf(m + 0x20)), mul_s(g.ldf(dir + 4), g.ldf(m + 0x24))),
                               mul_s(g.ldf(dir + 8), g.ldf(m + 0x28))));
        setReg(ctx, 6, local);
    }
    setReg64(ctx, 4, obj64);
    setReg(ctx, 5, local);
    setReg64(ctx, 6, out1);
    setReg64(ctx, 7, out2);
    jal(rdram, ctx, runtime, g.ld32(g.ld32(obj + 0x5C) + 0x20));
    const uint32_t a = static_cast<uint32_t>(out1), b = static_cast<uint32_t>(out2);
    g.stf(a, add_s(g.ldf(a), offset));
    ctx->f[0] = add_s(g.ldf(b), offset);
    g.stf(b, ctx->f[0]);
    retVoid(ctx);
}
} // namespace fn_002aa0a8

// ===== 0x2AA1C8 InitTransform (was 002aa1c8_InitTransform.cpp) =====
// 0x2AA1C8 InitTransform (xf, owner): a 3x4 matrix at +0 set to identity (1.0 at +0 +0x14 +0x28), everything else 0 (the float
// at gp-0x7F44), +0x50 / +0x54 = that float, counters +0x58 / +0x5A = 0, flags +0xC |= 0x20003, owner at +0x5C. The
// zeros come from re-reading +0x4C right after clearing it, as the game does (f0 = that float, v0 = 0x20003)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002aa1c8 {
PS2X_DECOMP(0x2AA1C8, InitTransform, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t xf = arg(ctx, 0);
    const float base = g.ldf(reg(ctx, 28) - 0x7F44u), one = fbits(0x3F800000u);
    g.st32(xf + 0x4C, 0);
    g.stf(xf + 0x50, base);
    g.stf(xf + 0x54, base);
    g.st16(xf + 0x5A, 0);
    g.st16(xf + 0x58, 0);
    const uint32_t flags = g.ld32(xf + 0xC) | 0x20003u;
    const float zero = g.ldf(xf + 0x4C);
    g.stf(xf + 0x00, one);
    g.stf(xf + 0x30, zero);
    g.st32(xf + 0x0C, flags);
    g.stf(xf + 0x28, one);
    g.stf(xf + 0x14, one);
    for (uint32_t off : {0x10u, 0x08u, 0x04u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
        g.stf(xf + off, zero);
    ctx->f[0] = zero;
    g.st32(xf + 0x5C, arg(ctx, 1));
    ret(ctx, 0x20003u); // v0 is left holding the flag bits
}
} // namespace fn_002aa1c8

// ===== 0x2AA240 GetExtentAlong (was 002aa240_GetExtentAlong.cpp) =====
// 0x2AA240 GetExtentAlong (obj, dir, &max, &min): the support point obj's class (+0x5C) +0x14 slot (obj, dir, &p) gives in dir and in -dir;
// max = p . dir for the first and min = p . dir for the second; 1 when both were found, else 0
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002aa240 {
PS2X_DECOMP(0x2AA240, GetExtentAlong, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64), dir = arg(ctx, 1), maxOut = arg(ctx, 3), minOut = arg(ctx, 2);
    Frame frame(ctx, 0x70);
    const uint32_t p = frame.at(0), back = frame.at(0x10);
    for (int side = 0; side < 2; ++side)
    {
        if (side == 1)
        {
            const float nx = neg_s(g.ldf(dir)), ny = neg_s(g.ldf(dir + 4)), nz = neg_s(g.ldf(dir + 8));
            g.stf(back, nx);
            g.stf(back + 4, ny);
            g.stf(back + 8, nz);
            setReg64(ctx, 4, obj64);
            setReg(ctx, 5, back);
        }
        setReg(ctx, 6, p);
        jal(rdram, ctx, runtime, g.ld32(g.ld32(obj + 0x5C) + 0x14));
        ctx->f[0] = g.ldf(p);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        ctx->f[0] = add_s(add_s(mul_s(g.ldf(p), g.ldf(dir)), mul_s(g.ldf(p + 4), g.ldf(dir + 4))), mul_s(g.ldf(p + 8), g.ldf(dir + 8)));
        g.stf(side == 0 ? maxOut : minOut, ctx->f[0]);
    }
    ret(ctx, 1);
}
} // namespace fn_002aa240

// ===== 0x2AA350 IntersectRayCylinder (was 002aa350_IntersectRayCylinder.cpp) =====
// 0x2AA350 IntersectRayCylinder (out, base, dir, origin, axis (t0), fromInside (t1), anyway (t2), radius f12): the ray origin + t * dir against the
// infinite cylinder of that radius round the unit axis through base. Without out: 1 when the origin is inside. Inside (and
// not anyway): out = (0, 1), 1. Otherwise with b = the ray's closing speed and a its squared speed across the axis: out +4 = a;
// -1 when moving away (not fromInside); 0 when it misses or the hit is out of reach; else out +0 = b -/+ sqrt(b^2 - a * c)
// (c = the origin's squared distance outside the radius) and 1
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002aa350 {
PS2X_DECOMP(0x2AA350, IntersectRayCylinder, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), base = arg(ctx, 1), dir = arg(ctx, 2), origin = arg(ctx, 3), axis = arg(ctx, 4);
    const bool fromInside = reg64(ctx, 9) != 0, anyway = reg64(ctx, 10) != 0;
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    const float radius = ctx->f[12];
    const float wx = sub_s(ld(origin), ld(base)), wy = sub_s(ld(origin + 4), ld(base + 4)), wz = sub_s(ld(origin + 8), ld(base + 8));
    const float ax = ld(axis), ay = ld(axis + 4), az = ld(axis + 8);
    const float along = add_s(add_s(mul_s(wx, ax), mul_s(wy, ay)), mul_s(wz, az));
    const float ww = add_s(add_s(mul_s(wx, wx), mul_s(wy, wy)), mul_s(wz, wz));
    ctx->f[0] = mul_s(along, along);
    const float c = sub_s(sub_s(ww, ctx->f[0]), mul_s(radius, radius)); // squared distance outside the radius
    const bool inside = lt_s(c, 0.0f);
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, inside ? 1 : 0);
        return;
    }
    if (inside && !anyway)
    {
        st(out, 0.0f);
        ctx->f[0] = 1.0f;
        st(out + 4, 1.0f);
        ret(ctx, 1);
        return;
    }
    const float dx = ld(dir), dy = ld(dir + 4), dz = ld(dir + 8);
    const float dAlong = add_s(add_s(mul_s(dx, ld(axis)), mul_s(dy, ld(axis + 4))), mul_s(dz, ld(axis + 8)));
    const float wd = add_s(add_s(mul_s(wx, dx), mul_s(wy, dy)), mul_s(wz, dz));
    const float b = sub_s(wd, mul_s(dAlong, along));
    if (!fromInside && le_s(b, 0.0f))
    {
        ctx->f[0] = 0.0f;
        ret(ctx, 0xFFFFFFFFu); // moving away
        return;
    }
    const float a = sub_s(add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz)), mul_s(dAlong, dAlong));
    const float disc = sub_s(mul_s(b, b), mul_s(a, c));
    st(out + 4, a);
    ctx->f[0] = a;
    if (lt_s(disc, 0.0f))
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = sub_s(b, a);
    if (!fromInside)
    {
        if (le_s(0.0f, ctx->f[0]))
        {
            ctx->f[0] = mul_s(ctx->f[0], ctx->f[0]);
            if (le_s(disc, ctx->f[0]))
            {
                ret(ctx, 0);
                return;
            }
        }
    }
    else
    {
        if (le_s(0.0f, ctx->f[0]))
        {
            ret(ctx, 0);
            return;
        }
        ctx->f[0] = mul_s(ctx->f[0], ctx->f[0]);
        if (le_s(ctx->f[0], disc))
        {
            ret(ctx, 0);
            return;
        }
    }
    ctx->f[0] = mul_s(fromInside ? -1.0f : 1.0f, sqrt_s(disc));
    ctx->f[0] = sub_s(b, ctx->f[0]);
    st(out, ctx->f[0]);
    ret(ctx, 1);
}
} // namespace fn_002aa350

// ===== 0x2AA550 IntersectRayTorus (was 002aa550_IntersectRayTorus.cpp) =====
// 0x2AA550 IntersectRayTorus (out, centre, dir, origin, axis (t0), R f12, r f13): the ray origin + t * dir against the torus of tube radius r
// round a circle of radius R about the unit axis through centre. The quartic's constant term says whether the origin is
// inside: without out, 1 when inside; inside: out = (0, 1), 1. Otherwise the quartic's five coefficients go on the stack and
// 0x2B39B8 (roots, 4, coefficients) finds the first root in [0, 1] (f12 / f13): out = (root, 1) and 1, or 0
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002aa550 {
PS2X_DECOMP(0x2AA550, IntersectRayTorus, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t sp = frame.at(0);
    const uint32_t out = arg(ctx, 0), centre = arg(ctx, 1), dir = arg(ctx, 2), origin = arg(ctx, 3), axis = arg(ctx, 4);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    const float wx = sub_s(ld(origin), ld(centre)), wy = sub_s(ld(origin + 4), ld(centre + 4)), wz = sub_s(ld(origin + 8), ld(centre + 8));
    st(sp + 8, wz);
    st(sp, wx);
    st(sp + 4, wy);
    const float ax = ld(axis), ay = ld(axis + 4), az = ld(axis + 8);
    const float four = 4.0f;
    const float R2 = mul_s(ctx->f[12], ctx->f[12]), r2 = mul_s(ctx->f[13], ctx->f[13]);
    const float along = add_s(add_s(mul_s(wx, ax), mul_s(wy, ay)), mul_s(wz, az));
    const float ww = add_s(add_s(mul_s(wx, wx), mul_s(wy, wy)), mul_s(wz, wz));
    const float sum = add_s(R2, r2), sum2 = add_s(sum, sum), diff = sub_s(R2, r2);
    // constant term: ww^2 - 2 (R^2 + r^2) ww + 4 R^2 along^2 + (R^2 - r^2)^2
    const float e = add_s(add_s(sub_s(mul_s(ww, ww), mul_s(sum2, ww)), mul_s(mul_s(R2, mul_s(along, four)), along)), mul_s(diff, diff));
    st(sp + 0x10, e);
    const bool inside = lt_s(e, 0.0f);
    ctx->f[0] = e;
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, inside ? 1 : 0);
        return;
    }
    if (inside)
    {
        st(out, 0.0f);
        ctx->f[0] = 1.0f;
        st(out + 4, 1.0f);
        ret(ctx, 1);
        return;
    }
    const float dx = ld(dir), dy = ld(dir + 4), dz = ld(dir + 8);
    const float wd = add_s(add_s(mul_s(dx, wx), mul_s(dy, wy)), mul_s(dz, wz));
    const float dd = add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz));
    const float dAlong = add_s(add_s(mul_s(dx, ax), mul_s(dy, ay)), mul_s(dz, az));
    const float minus4 = -4.0f;
    const float t2 = add_s(sub_s(add_s(add_s(mul_s(dd, ww), mul_s(add_s(wd, wd), wd)), add_s(mul_s(dd, ww), mul_s(add_s(wd, wd), wd))),
                                 mul_s(sum2, dd)),
                           mul_s(mul_s(R2, mul_s(dAlong, four)), dAlong));
    const float t1 = mul_s(add_s(mul_s(wd, sub_s(ww, sum)), mul_s(mul_s(add_s(R2, R2), dAlong), along)), minus4);
    const float t3 = mul_s(dd, mul_s(wd, minus4));
    st(sp + 0x1C, t3);
    st(sp + 0x14, t1);
    st(sp + 0x18, t2);
    st(sp + 0x20, mul_s(dd, dd));
    ctx->f[12] = 0.0f; // roots between 0
    ctx->f[13] = 1.0f; // and 1
    jal(rdram, ctx, runtime, 0x2B39B8u, {sp + 0x60, 4, sp + 0x10});
    ctx->f[0] = ld(sp + 0x60);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    st(out + 4, 1.0f);
    st(out, ctx->f[0]);
    ret(ctx, 1);
}
} // namespace fn_002aa550

// ===== 0x2AA760 NormalizeOrScale (was 002aa760_NormalizeOrScale.cpp) =====
// 0x2AA760 NormalizeOrScale (out, v, fallback, f12): when |v|^2 is above the epsilon at gp-0x7F40, out = v / |v| and returns |v|; else out =
// fallback * f12 normalized (0x2B4830(out, out)), or with f12 = 0 out = 0x2B48B8's default normalized; returns 0 then
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002aa760 {
PS2X_DECOMP(0x2AA760, NormalizeOrScale, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t out64 = reg64(ctx, 4), v64 = reg64(ctx, 5);
    const uint32_t out = static_cast<uint32_t>(out64), v = static_cast<uint32_t>(v64), fallback = arg(ctx, 2);
    const float eps = g.ldf(0x6BB070u - 0x7F40u);
    const float x = g.ldf(v);
    const float len2 = add_s(add_s(mul_s(x, x), mul_s(g.ldf(v + 4), g.ldf(v + 4))), mul_s(g.ldf(v + 8), g.ldf(v + 8)));
    if (lt_s(eps, len2))
    {
        const float inv = rsqrt_s(1.0f, len2);
        g.stf(out, mul_s(x, inv));
        g.stf(out + 4, mul_s(g.ldf(v + 4), inv));
        g.stf(out + 8, mul_s(g.ldf(v + 8), inv));
        ctx->f[0] = mul_s(inv, len2);
        setReg64(ctx, 2, v64);
        retVoid(ctx);
        return;
    }
    const float scale = farg(ctx, 0);
    setReg(ctx, 5, fallback);
    if (eq_s(scale, 0.0f))
    {
        setReg64(ctx, 4, out64);
        jal(rdram, ctx, runtime, 0x2B48B8u);
    }
    else
    {
        g.stf(out, mul_s(g.ldf(fallback), scale));
        g.stf(out + 4, mul_s(g.ldf(fallback + 4), scale));
        g.stf(out + 8, mul_s(g.ldf(fallback + 8), scale));
    }
    setReg64(ctx, 4, out64);
    setReg64(ctx, 5, out64);
    jal(rdram, ctx, runtime, 0x2B4830u);
    ctx->f[0] = 0.0f;
    retVoid(ctx);
}
} // namespace fn_002aa760

// ===== 0x2AA858 ClipAgainstPlane (was 002aa858_ClipAgainstPlane.cpp) =====
// 0x2AA858 ClipAgainstPlane (out, near, far, i, scale f12, dist f13): t = near[i] * scale - dist. t < 0: returns 1 (with out: out =
// {0, 1.0}). Else with out: out = {t, u = -far[i] * scale}; returns 1 when u >= t, -1 when u < t and u < 0, else
// 0. Without out: 1 when t < 0, else 0
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002aa858 {
PS2X_DECOMP(0x2AA858, ClipAgainstPlane, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), i4 = arg(ctx, 3) << 2;
    const float scale = farg(ctx, 0), dist = farg(ctx, 1);
    const float zero = fbits(0);
    const float scaled = mul_s(g.ldf(i4 + arg(ctx, 1)), scale);
    const float t = sub_s(scaled, dist);
    const bool behind = lt_s(t, zero);
    if (reg64(ctx, 4) == 0)
    {
        ctx->f[0] = scaled;
        ret(ctx, behind ? 1u : 0u);
        return;
    }
    if (behind)
    {
        g.stf(out, zero);
        ctx->f[0] = fbits(0x3F800000u);
        g.stf(out + 4, ctx->f[0]);
        ret(ctx, 1);
        return;
    }
    g.stf(out, t);
    const float u = mul_s(neg_s(g.ldf(i4 + arg(ctx, 2))), scale);
    g.stf(out + 4, u);
    if (!lt_s(u, t))
    {
        ctx->f[0] = u;
        ret(ctx, 1);
        return;
    }
    ctx->f[0] = u;
    ret(ctx, lt_s(u, zero) ? 0xFFFFFFFFu : 0u);
}
} // namespace fn_002aa858

// ===== 0x2AA8E8 ClipSegmentToPlane (was 002aa8e8_ClipSegmentToPlane.cpp) =====
// 0x2AA8E8 ClipSegmentToPlane (out, p, q, normal, d f12): side = dot(p, normal) - d. Returns 1 if p is on or behind the plane
// (side <= 0), else 0, when out is 0 (f0 = dot(p, normal)). With out: behind -> out = {0, 1.0}, returns 1 (f0 = 1.0);
// in front -> out = {side, e = -dot(q, normal)}, returns 1 if !(e < side), 0 if !(e < 0), else -1 (f0 = e)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002aa8e8 {
PS2X_DECOMP(0x2AA8E8, ClipSegmentToPlane, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), p = arg(ctx, 1), q = arg(ctx, 2), normal = arg(ctx, 3);
    const float zero = fbits(0u);
    const float dotP = add_s(add_s(mul_s(g.ldf(p), g.ldf(normal)), mul_s(g.ldf(p + 4), g.ldf(normal + 4))), mul_s(g.ldf(p + 8), g.ldf(normal + 8)));
    const float side = sub_s(dotP, farg(ctx, 0));
    const bool behind = le_s(side, zero);
    ctx->f[0] = dotP;
    if (out == 0)
    {
        ret(ctx, behind ? 1u : 0u);
        return;
    }
    if (behind)
    {
        g.stf(out, zero);
        ctx->f[0] = fbits(0x3F800000u);
        g.stf(out + 4, ctx->f[0]);
        ret(ctx, 1);
        return;
    }
    g.stf(out, side);
    const float e = neg_s(add_s(add_s(mul_s(g.ldf(q), g.ldf(normal)), mul_s(g.ldf(q + 4), g.ldf(normal + 4))), mul_s(g.ldf(q + 8), g.ldf(normal + 8))));
    g.stf(out + 4, e);
    ctx->f[0] = e;
    if (!lt_s(e, side))
        ret(ctx, 1);
    else if (!lt_s(e, zero))
        ret(ctx, 0);
    else
        ret(ctx, static_cast<uint32_t>(-1));
}
} // namespace fn_002aa8e8

// ===== 0x2AA9B8 IntersectRaySphere (was 002aa9b8_IntersectRaySphere.cpp) =====
// 0x2AA9B8 IntersectRaySphere (out, center, dir, origin; f12 = radius): 1 when origin is inside the sphere (out = (0, 1) when given); with out:
// -1 when the ray points away (dot(origin - center, dir) <= 0), else out+4 = |dir|^2 and, when the discriminant b^2 - a*c
// allows (and b - a is not over 0 or the discriminant is not under (b - a)^2), out+0 = b - sqrt(disc) and 1; otherwise 0
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002aa9b8 {
PS2X_DECOMP(0x2AA9B8, IntersectRaySphere, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), center = arg(ctx, 1), dir = arg(ctx, 2), origin = arg(ctx, 3);
    const float dz = sub_s(g.ldf(origin + 8), g.ldf(center + 8));
    const float dx = sub_s(g.ldf(origin), g.ldf(center));
    const float dy = sub_s(g.ldf(origin + 4), g.ldf(center + 4));
    const float r2 = mul_s(ctx->f[12], ctx->f[12]);
    ctx->f[12] = r2;
    ctx->f[0] = add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz));
    const float c = sub_s(ctx->f[0], r2);
    const bool inside = lt_s(c, 0.0f);
    if (out == 0)
    {
        ret(ctx, inside ? 1 : 0);
        return;
    }
    if (inside)
    {
        ctx->f[0] = fbits(0x3F800000u);
        g.stf(out, 0.0f);
        g.stf(out + 4, ctx->f[0]);
        ret(ctx, 1);
        return;
    }
    const float ux = g.ldf(dir), uy = g.ldf(dir + 4), uz = g.ldf(dir + 8);
    ctx->f[0] = add_s(mul_s(dx, ux), mul_s(dy, uy));
    const float b = add_s(ctx->f[0], mul_s(dz, uz));
    if (le_s(b, 0.0f))
    {
        ret(ctx, -1);
        return;
    }
    const float a = add_s(add_s(mul_s(ux, ux), mul_s(uy, uy)), mul_s(uz, uz));
    const float disc = sub_s(mul_s(b, b), mul_s(a, c));
    ctx->f[0] = a;
    g.stf(out + 4, a);
    if (lt_s(disc, 0.0f))
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = sub_s(b, a);
    if (lt_s(0.0f, ctx->f[0]))
    {
        ctx->f[0] = mul_s(ctx->f[0], ctx->f[0]);
        if (lt_s(disc, ctx->f[0]))
        {
            ret(ctx, 0);
            return;
        }
    }
    ctx->f[0] = sub_s(b, sqrt_s(disc));
    g.stf(out, ctx->f[0]);
    ret(ctx, 1);
}
} // namespace fn_002aa9b8

// ===== 0x2AAAE8 GetShapeSphere (was 002aaae8_GetShapeSphere.cpp) =====
// 0x2AAAE8 GetShapeSphere (shape, out): the bounding sphere of the shape's geometry (+0x40) by its kind (+0x44): kinds 0 and 1 build it
// from the box at +0x50 / +0x48 (0x2B46A8(out, box)), kind 2 copies +0x1C (after 0x254B80 refreshes it when flag 2 of
// +0x4C is set), kind 3 copies the one at (+0x5C) + 4, kind 4 is a point (radius from 0x6B3A34) at the origin; the
// shape's margin (+0x4C) is added to the radius (not for kind 4); returns out, or 0 for other kinds
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002aaae8 {
PS2X_DECOMP(0x2AAAE8, GetShapeSphere, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t shape = arg(ctx, 0), out = arg(ctx, 1);
    const uint64_t out64 = reg64(ctx, 5);
    const uint32_t kind = g.ld32(shape + 0x44);
    uint32_t src;
    if (kind < 2)
    {
        const uint32_t box = g.ld32(shape + 0x40) + (kind == 1 ? 0x48 : 0x50);
        if (box == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t tmp = frame.at(0);
        const uint64_t hi = g.ldu64(box + 0xC);
        const uint32_t hz = g.ld32(box + 0x14);
        g.stu64(tmp + 0x10, hi);
        g.st32(tmp + 0x18, hz);
        const uint64_t lo = g.ldu64(box);
        const uint32_t lz = g.ld32(box + 8);
        g.stu64(tmp, lo);
        g.st32(tmp + 8, lz);
        setReg64(ctx, 4, out64);
        setReg(ctx, 5, tmp);
        setReg64(ctx, 7, lo);
        setReg(ctx, 8, lz);
        jal(rdram, ctx, runtime, 0x2B46A8u);
    }
    else
    {
        if (kind == 2)
        {
            const uint32_t geo = g.ld32(shape + 0x40);
            setReg(ctx, 4, geo);
            if ((g.ld32(geo + 0x4C) & 2) != 0)
                jal(rdram, ctx, runtime, 0x254B80u);
            src = g.ld32(shape + 0x40) + 0x1C;
        }
        else if (kind == 3)
            src = g.ld32(g.ld32(shape + 0x40) + 0x5C) + 4;
        else if (kind == 4)
        {
            const float r = g.ldf(0x6B3A34u);
            ctx->f[0] = 0.0f;
            g.stf(out, 0.0f);
            g.stf(out + 0xC, r);
            g.stf(out + 8, 0.0f);
            g.stf(out + 4, 0.0f);
            setReg64(ctx, 2, out64);
            retVoid(ctx);
            return;
        }
        else
            src = 0;
        if (src == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint64_t a = g.ldu64(src), b = g.ldu64(src + 8);
        g.stu64(out, a);
        g.stu64(out + 8, b);
    }
    ctx->f[0] = add_s(g.ldf(out + 0xC), g.ldf(shape + 0x4C));
    g.stf(out + 0xC, ctx->f[0]);
    setReg64(ctx, 2, out64);
    retVoid(ctx);
}
} // namespace fn_002aaae8

// ===== 0x2AAC40 GetBoxInertia (was 002aac40_GetBoxInertia.cpp) =====
// 0x2AAC40 GetBoxInertia (shape, out, center): the shape's box from 0x2A9F80(shape, 0, 1, &box); its size grown by the margin
// (times gp-0x7F3C, plus shape->+0x4C) gives the box inertia terms (sums of squared sides times gp-0x7F38) in out+0,
// +4, +8 (out+0xC..+0x14 cleared, +0x18 = 1), center = the box's middle; returns f0 = 8 * the product of the grown
// sides (0 when there is no box)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002aac40 {
PS2X_DECOMP(0x2AAC40, GetBoxInertia, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t shape = arg(ctx, 0), out = arg(ctx, 1), center = arg(ctx, 2);
    const uint32_t box = frame.at(0);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 1);
    setReg(ctx, 7, box);
    jal(rdram, ctx, runtime, 0x2A9F80u);
    if (reg64(ctx, 2) == 0)
    {
        ctx->f[0] = 0.0f;
        retVoid(ctx);
        return;
    }
    const float lx = g.ldf(box + 0x10), ly = g.ldf(box + 0x14), lz = g.ldf(box + 0x18);
    const float ex = sub_s(g.ldf(box), lx), ey = sub_s(g.ldf(box + 4), ly), ez = sub_s(g.ldf(box + 8), lz);
    const float k = g.ldf(0x6BB070u - 0x7F3Cu), margin = g.ldf(shape + 0x4C);
    const float a = add_s(mul_s(ex, k), margin), b = add_s(mul_s(ey, k), margin), c = add_s(mul_s(ez, k), margin);
    g.st32(out + 0xC, 0);
    g.stf(out + 0x18, fbits(0x3F800000u));
    g.st32(out + 0x10, 0);
    g.st32(out + 0x14, 0);
    const float half = fbits(0x3F000000u), scale = g.ldf(0x6BB070u - 0x7F38u);
    const float a2 = mul_s(a, a), b2 = mul_s(b, b), c2 = mul_s(c, c);
    g.stf(out + 8, mul_s(add_s(a2, b2), scale));
    g.stf(out, mul_s(add_s(b2, c2), scale));
    g.stf(out + 4, mul_s(add_s(c2, a2), scale));
    g.stf(center, add_s(lx, mul_s(ex, half)));
    g.stf(center + 4, add_s(ly, mul_s(ey, half)));
    g.stf(center + 8, add_s(lz, mul_s(ez, half)));
    ctx->f[0] = mul_s(mul_s(a, mul_s(b, fbits(0x41000000u))), c);
    retVoid(ctx);
}
} // namespace fn_002aac40

// ===== 0x2AAD70 ShapeBounds (was 002aad70_ShapeBounds.cpp) =====
// 0x2AAD70 ShapeBounds (shape, matrix, -, out): the bounds (out+0 max, out+0x10 min) of a collision shape grown by its margin (+0x4C),
// by kind (+0x44): 0/1 the box stored in the owner (+0x40) at +0x50 / +0x48, moved by matrix through 0x2B3678 when given;
// 2 and 3 a sphere (the owner's own at +0x1C, after 0x254B80 when its +0x4C has flag 2; or the one behind owner+0x5C at
// +4) whose centre goes through matrix; 4 a cube of +-gp-0x7F34. Returns out, or 0 for other kinds
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002aad70 {
PS2X_DECOMP(0x2AAD70, ShapeBounds, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t shape = arg(ctx, 0), matrix = arg(ctx, 1), out = arg(ctx, 3);
    const uint32_t kind = g.ld32(shape + 0x44);
    const auto margin = [&]() { return g.ldf(shape + 0x4C); };
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t xy = g.ldu64(from);
        const uint32_t z = g.ld32(from + 8);
        g.stu64(to, xy);
        g.st32(to + 8, z);
    };
    if (kind < 2)
    {
        const uint32_t box = g.ld32(shape + 0x40) + (kind == 1 ? 0x48 : 0x50);
        if (box == 0)
        {
            ret(ctx, 0);
            return;
        }
        copy12(out + 0x10, box + 0xC);
        copy12(out, box);
        for (int i = 0; i < 3; ++i)
            g.stf(out + 0x10 + i * 4, sub_s(g.ldf(out + 0x10 + i * 4), margin()));
        for (int i = 0; i < 3; ++i)
        {
            ctx->f[0] = margin();
            g.stf(out + i * 4, add_s(g.ldf(out + i * 4), ctx->f[0]));
        }
        if (matrix != 0)
            jal(rdram, ctx, runtime, 0x2B3678u, {out, out, matrix});
        ret(ctx, out);
        return;
    }
    uint32_t sphere = 0;
    if (kind == 2)
    {
        const uint32_t owner = g.ld32(shape + 0x40);
        if (g.ld32(owner + 0x4C) & 2)
            jal(rdram, ctx, runtime, 0x254B80u, {owner});
        sphere = g.ld32(shape + 0x40) + 0x1C;
    }
    else if (kind == 3)
        sphere = g.ld32(g.ld32(shape + 0x40) + 0x5C) + 4;
    else if (kind == 4)
    {
        const float r = g.ldf(0x6BB070u - 0x7F34u);
        ctx->f[0] = neg_s(r);
        g.stf(out + 8, r); g.stf(out, r); g.stf(out + 4, r);
        g.stf(out + 0x18, ctx->f[0]); g.stf(out + 0x10, ctx->f[0]); g.stf(out + 0x14, ctx->f[0]);
        ret(ctx, out);
        return;
    }
    if (sphere == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t sp = frame.at(0);
    if (matrix != 0)
    {
        float c[3];
        for (int i = 0; i < 3; ++i)
        {
            c[i] = add_s(add_s(mul_s(g.ldf(sphere), g.ldf(matrix + i * 4)), mul_s(g.ldf(sphere + 4), g.ldf(matrix + 0x10 + i * 4))),
                         mul_s(g.ldf(sphere + 8), g.ldf(matrix + 0x20 + i * 4)));
            g.stf(sp + 0x20 + i * 4, c[i]);
        }
        const float x = add_s(c[0], g.ldf(matrix + 0x30)), z = add_s(c[2], g.ldf(matrix + 0x38)), y = add_s(c[1], g.ldf(matrix + 0x34));
        g.stf(sp, x); g.stf(sp + 8, z); g.stf(sp + 4, y);
    }
    else
        copy12(sp, sphere);
    const float r = add_s(g.ldf(sphere + 0xC), margin());
    g.stf(sp + 0x10, r); g.stf(sp + 0x14, r); g.stf(sp + 0x18, r);
    const float x = g.ldf(sp), y = g.ldf(sp + 4), z = g.ldf(sp + 8);
    g.stf(out, add_s(x, r));
    g.stf(out + 4, add_s(y, r));
    g.stf(out + 8, add_s(z, r));
    g.stf(out + 0x10, sub_s(x, r));
    ctx->f[0] = sub_s(z, r);
    g.stf(out + 0x18, ctx->f[0]);
    g.stf(out + 0x14, sub_s(y, r));
    ret(ctx, out);
}
} // namespace fn_002aad70

// ===== 0x2AB048 CollectGridTriangles (was 002ab048_CollectGridTriangles.cpp) =====
// 0x2AB048 CollectGridTriangles (owner, box, pool): adds the triangles of owner's grid (the object at owner + the offset at gp-0x7828;
// none -> nothing) that overlap box (min +0, max +0x10) to the contact pool, as 0x4C-byte records like 0x2AB738's:
// 0x3094E0 starts a cell walk on a stack iterator, 0x3092F8 hands out runs (first, count) of triangle slots, each
// mapped through the grid's u16 remap table (+0x24) when there is one; triangles are 8 bytes of u16 corner indices
// (owner+4) into 12-byte vertices (owner+8). Stops when the pool is full. Returns owner
#include "decomp_d.h"
namespace fn_002ab048 {
PS2X_DECOMP(0x2AB048, CollectGridTriangles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x200);
    const uint32_t owner = arg(ctx, 0), box = arg(ctx, 1), pool = arg(ctx, 2);
    const uint32_t grid = g.ld32(owner + g.ld32(0x6BB070u - 0x7828u));
    const uint32_t tris = g.ld32(owner + 4), verts = g.ld32(owner + 8);
    if (grid == 0)
    {
        ret(ctx, owner);
        return;
    }
    const uint32_t remap = g.ld32(grid + 0x24);
    const uint32_t sp = frame.at(0), walk = sp + 0x20, end = sp + 0x5C;
    const uint32_t runFirst = sp + 0x170, runCount = sp + 0x172;
    {
        const uint64_t hi = g.ldu64(box + 0x10);
        const uint32_t hiZ = g.ld32(box + 0x18);
        g.stu64(sp + 0xC, hi);
        g.st32(sp + 0x14, hiZ);
        const uint64_t lo = g.ldu64(box);
        const uint32_t loZ = g.ld32(box + 8);
        g.stu64(sp, lo);
        g.st32(sp + 8, loZ);
        setReg64(ctx, 9, lo);
        setReg(ctx, 10, loZ);
        jal(rdram, ctx, runtime, 0x3094E0u, {walk, grid, sp, sp});
    }
    const auto room = [&]() { return g.ld32(pool + 4) < g.ld32(pool + 8); };
    while (end < g.ld32(sp + 0x164) && room())
    {
        jal(rdram, ctx, runtime, 0x3092F8u, {walk, runFirst, runCount, sp + 0x174});
        for (uint32_t slot = g.ld16(runFirst); static_cast<int32_t>(slot) < static_cast<int32_t>(g.ld16(runFirst) + g.ld16(runCount)) && room(); slot = (slot + 1) & 0xFFFF)
        {
            const uint32_t id = remap != 0 ? g.ld16(remap + slot * 2) : slot;
            const uint32_t n = g.ld32(pool + 4);
            const uint32_t tri = tris + id * 8;
            const uint32_t rec = g.ld32(pool) + n * 0x4C;
            g.st32(pool + 4, n + 1);
            for (uint32_t k = 0; k < 3; ++k)
            {
                const uint32_t v = verts + g.ld16(tri + k * 2) * 12;
                const uint64_t xy = g.ldu64(v);
                const uint32_t z = g.ld32(v + 8);
                g.stu64(rec + k * 0x10, xy);
                g.st32(rec + k * 0x10 + 8, z);
            }
            g.st32(rec + 0x40, owner);
            const uint32_t materials = g.ld32(pool + 0x10);
            g.st32(rec + 0x44, id);
            g.st32(rec + 0x48, materials != 0 ? (g.ld32(g.ld32(materials) + ((id >> 3) & 0xFFFF) * 4) >> ((id & 7) * 4)) & 0xF : 0xF);
        }
    }
    ret(ctx, owner);
}
} // namespace fn_002ab048

// ===== 0x2AB2A0 GatherShapeContacts (was 002ab2a0_GatherShapeContacts.cpp) =====
// 0x2AB2A0 GatherShapeContacts (shape, matrix, box, -, result): clears result +4/+0xC, grows box (max +0, min +0x10, read as 16-byte rows)
// by shape's margin (+0x4C) and gathers the owner's (+0x40) triangles there by kind (+0x44): 0 a mesh walk 0x27CC20 with
// 0x2AB738 per triangle; 1 a grid (0x2ABA10 materials, 0x2AB048) and result+0xC |= 2; 2 an AABB query 0x27C858 (0x2B46A8
// box, 0x2ABA38 materials) and 3 the same in the matrix's local space (0x27CD40), both with callback 0x2AB8C0 and
// result+0xC |= 1; other kinds nothing. Returns shape
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002ab2a0 {
PS2X_DECOMP(0x2AB2A0, GatherShapeContacts, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t shape = arg(ctx, 0), matrix = arg(ctx, 1), box = arg(ctx, 2), result = arg(ctx, 4);
    g.st32(result + 4, 0);
    g.st32(result + 0xC, 0);
    const float m = g.ldf(shape + 0x4C);
    const uint32_t sp = frame.at(0), hi = sp + 0x20, lo = sp + 0x30;
    {
        const uint32_t row = box & ~0xFu; // lq
        const uint64_t a = g.ld64(row + 0x10), b = g.ld64(row + 0x18), c = g.ld64(row), d = g.ld64(row + 8);
        g.st64(lo, a); g.st64(lo + 8, b);
        g.st64(hi, c); g.st64(hi + 8, d);
    }
    const uint32_t kind = g.ld32(shape + 0x44);
    for (int i = 0; i < 3; ++i)
        g.stf(lo + i * 4, sub_s(g.ldf(lo + i * 4), m));
    for (int i = 0; i < 3; ++i)
        g.stf(hi + i * 4, add_s(g.ldf(hi + i * 4), m));
    ctx->f[0] = g.ldf(hi + 8);
    setReg(ctx, 7, kind);
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t xy = g.ldu64(from);
        const uint32_t z = g.ld32(from + 8);
        g.stu64(to, xy);
        g.st32(to + 8, z);
        return xy;
    };
    switch (kind)
    {
    case 0:
    {
        g.st32(sp + 0x18, 4);
        copy12(sp + 0xC, lo);
        const uint64_t first = copy12(sp, hi);
        setReg64(ctx, 9, first);
        jal(rdram, ctx, runtime, 0x27CC20u, {g.ld32(shape + 0x40), sp, 0x2AB738u, result});
        break;
    }
    case 1:
        jal(rdram, ctx, runtime, 0x2ABA10u, {g.ld32(shape + 0x40)});
        g.st32(result + 0x10, static_cast<uint32_t>(reg64(ctx, 2)));
        jal(rdram, ctx, runtime, 0x2AB048u, {g.ld32(shape + 0x40), hi, result});
        g.st32(result + 0xC, g.ld32(result + 0xC) | 2);
        break;
    case 2:
        g.st32(sp + 0x18, 3);
        jal(rdram, ctx, runtime, 0x2B46A8u, {sp, hi});
        jal(rdram, ctx, runtime, 0x2ABA38u, {g.ld32(g.ld32(shape + 0x40) + 0x18)});
        g.st32(result + 0x10, static_cast<uint32_t>(reg64(ctx, 2)));
        jal(rdram, ctx, runtime, 0x27C858u, {g.ld32(shape + 0x40), sp, 0x2AB8C0u, result});
        g.st32(result + 0xC, g.ld32(result + 0xC) | 1);
        break;
    case 3:
    {
        // both corners into the matrix's local space: (corner - origin) through the rotation rows
        g.st32(sp + 0x18, 4);
        const auto local = [&](uint32_t corner, uint32_t diff, uint32_t to) {
            float d[3];
            for (int i = 0; i < 3; ++i)
            {
                d[i] = sub_s(g.ldf(corner + i * 4), g.ldf(matrix + 0x30 + i * 4));
                g.stf(diff + i * 4, d[i]);
            }
            float r[3];
            for (int i = 0; i < 3; ++i)
                r[i] = add_s(add_s(mul_s(d[0], g.ldf(matrix + i * 0x10)), mul_s(d[1], g.ldf(matrix + i * 0x10 + 4))), mul_s(d[2], g.ldf(matrix + i * 0x10 + 8)));
            g.stf(to + 8, r[2]); g.stf(to, r[0]); g.stf(to + 4, r[1]);
        };
        local(hi, sp + 0x40, sp);
        local(lo, sp + 0x50, sp + 0xC);
        jal(rdram, ctx, runtime, 0x2ABA38u, {g.ld32(shape + 0x40)});
        g.st32(result + 0x10, static_cast<uint32_t>(reg64(ctx, 2)));
        jal(rdram, ctx, runtime, 0x27CD40u, {g.ld32(shape + 0x40), sp, 0x2AB8C0u, result});
        g.st32(result + 0xC, g.ld32(result + 0xC) | 1);
        break;
    }
    default:
        break;
    }
    ret(ctx, shape);
}
} // namespace fn_002ab2a0

// ===== 0x2AB560 ClearField40 (was 002ab560_ClearField40.cpp) =====
// 0x2AB560 ClearField40 (obj): obj->+0x40 = 0; returns 1
#include "decomp_d.h"
namespace fn_002ab560 {
PS2X_DECOMP(0x2AB560, ClearField40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x40, 0);
    ret(ctx, 1);
}
} // namespace fn_002ab560

// ===== 0x2AB570 CreateWithTwoValues (was 002ab570_CreateWithTwoValues.cpp) =====
// 0x2AB570 CreateWithTwoValues (a, b): p = 0x2B4AD0(0x60, 0x10, 0x30900) (new), then 0x2AB5D0(p, a, b); returns p
#include "decomp_d.h"
namespace fn_002ab570 {
PS2X_DECOMP(0x2AB570, CreateWithTwoValues, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const uint32_t p = jal(rdram, ctx, runtime, 0x2B4AD0u, {0x60u, 0x10u, 0x30900u});
    jal(rdram, ctx, runtime, 0x2AB5D0u, {p, a, b});
    ret(ctx, p);
}
} // namespace fn_002ab570

// ===== 0x2AB5D0 ConstructWithVtable6AE578 (was 002ab5d0_ConstructWithVtable6AE578.cpp) =====
// 0x2AB5D0 ConstructWithVtable6AE578 (obj, a, b): base constructor 0x2AA1C8(obj, 0x6AE578), then obj->+0x40 = a, +0x44 = b and +0x48 =
// 0x2AB2A0 (a callback); returns obj
#include "decomp_d.h"
namespace fn_002ab5d0 {
PS2X_DECOMP(0x2AB5D0, ConstructWithVtable6AE578, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    jal(rdram, ctx, runtime, 0x2AA1C8u, {obj, 0x6AE578u});
    g.st32(obj + 0x40, a);
    g.st32(obj + 0x44, b);
    g.st32(obj + 0x48, 0x2AB2A0u);
    ret(ctx, obj);
}
} // namespace fn_002ab5d0

// ===== 0x2AB630 ReturnThirdArg2AB630 (was 002ab630_ReturnThirdArg2AB630.cpp) =====
// 0x2AB630 ReturnThirdArg2AB630 (a, b, c): returns c (a pass-through handler)
#include "decomp_d.h"
namespace fn_002ab630 {
PS2X_DECOMP(0x2AB630, ReturnThirdArg2AB630, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, arg(ctx, 2));
}
} // namespace fn_002ab630

// ===== 0x2AB638 ReturnFalse2AB638 (was 002ab638_ReturnFalse2AB638.cpp) =====
// 0x2AB638 ReturnFalse2AB638 (): an empty handler: returns 0
#include "decomp_d.h"
namespace fn_002ab638 {
PS2X_DECOMP(0x2AB638, ReturnFalse2AB638, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
} // namespace fn_002ab638

// ===== 0x2AB640 ReturnFalse2AB640 (was 002ab640_ReturnFalse2AB640.cpp) =====
// 0x2AB640 ReturnFalse2AB640 (): an empty handler: returns 0
#include "decomp_d.h"
namespace fn_002ab640 {
PS2X_DECOMP(0x2AB640, ReturnFalse2AB640, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
} // namespace fn_002ab640

// ===== 0x2AB648 GetSphereExtent (was 002ab648_GetSphereExtent.cpp) =====
// 0x2AB648 GetSphereExtent (obj, dir, &min, &max): s = the sphere 0x2AAAE8(obj, &s) gives (in a 0x50-byte stack frame); d = dir . s.xyz;
// max = d + s.w, min = d - s.w; returns 1, f0 = min
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002ab648 {
PS2X_DECOMP(0x2AB648, GetSphereExtent, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t dir = arg(ctx, 1), pMin = arg(ctx, 2), pMax = arg(ctx, 3), s = frame.at(0);
    jal(rdram, ctx, runtime, 0x2AAAE8u, {arg(ctx, 0), s});
    const float d = add_s(add_s(mul_s(g.ldf(dir), g.ldf(s)), mul_s(g.ldf(dir + 4), g.ldf(s + 4))),
                          mul_s(g.ldf(dir + 8), g.ldf(s + 8)));
    const float r = g.ldf(s + 0xC);
    g.stf(pMin, d);
    g.stf(pMax, add_s(d, r));
    ctx->f[0] = sub_s(g.ldf(pMin), r);
    g.stf(pMin, ctx->f[0]);
    ret(ctx, 1);
}
} // namespace fn_002ab648

// ===== 0x2AB6D8 GetHalfDepthMinusRadius (was 002ab6d8_GetHalfDepthMinusRadius.cpp) =====
// 0x2AB6D8 GetHalfDepthMinusRadius (obj): 0x2AAAE8(obj, &v) with v at the bottom of a 0x30-byte stack frame; when obj->+0x4C (r) < v.w,
// v.w -= r; returns f0 = v.w * 0.5
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002ab6d8 {
PS2X_DECOMP(0x2AB6D8, GetHalfDepthMinusRadius, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t obj = arg(ctx, 0), v = frame.at(0);
    jal(rdram, ctx, runtime, 0x2AAAE8u, {obj, v});
    const float r = g.ldf(obj + 0x4C), w = g.ldf(v + 0xC);
    if (lt_s(r, w))
        g.stf(v + 0xC, sub_s(w, r));
    ctx->f[0] = mul_s(g.ldf(v + 0xC), 0.5f);
    retVoid(ctx);
}
} // namespace fn_002ab6d8

// ===== 0x2AB730 ReturnFalse2AB730 (was 002ab730_ReturnFalse2AB730.cpp) =====
// 0x2AB730 ReturnFalse2AB730 (): an empty handler: returns 0
#include "decomp_d.h"
namespace fn_002ab730 {
PS2X_DECOMP(0x2AB730, ReturnFalse2AB730, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
} // namespace fn_002ab730

// ===== 0x2AB738 AddTrianglePairRecord (was 002ab738_AddTrianglePairRecord.cpp) =====
// 0x2AB738 AddTrianglePairRecord (-, mesh, tri, pool): adds tri to the pool of 0x4C-byte contact triangles (+0 array, +4 count, +8 capacity,
// +0x10 material table): full pool -> 0; a normal (tri+0) whose squared length is below gp-0x7F30 or above gp-0x7F2C is
// skipped (returns tri). Otherwise the record gets the three corners (pointers at tri+0x1C/+0x20/+0x24), the normal,
// mesh and the triangle id (tri+0x18), and its 4-bit material from the table (0x2ABA10(mesh) refreshes it when there is a
// mesh), 0xF without a table. Returns tri
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002ab738 {
PS2X_DECOMP(0x2AB738, AddTrianglePairRecord, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t mesh = arg(ctx, 1), tri = arg(ctx, 2), pool = arg(ctx, 3);
    const uint32_t count = g.ld32(pool + 4);
    if (!(count < g.ld32(pool + 8)))
    {
        ret(ctx, 0);
        return;
    }
    const float len2 = add_s(add_s(mul_s(g.ldf(tri), g.ldf(tri)), mul_s(g.ldf(tri + 4), g.ldf(tri + 4))), mul_s(g.ldf(tri + 8), g.ldf(tri + 8)));
    ctx->f[0] = mul_s(g.ldf(tri + 8), g.ldf(tri + 8)); // f0 is left holding z*z, or the upper limit once it is loaded
    if (lt_s(len2, g.ldf(0x6BB070u - 0x7F30u)))
    {
        ret(ctx, tri);
        return;
    }
    ctx->f[0] = g.ldf(0x6BB070u - 0x7F2Cu);
    if (lt_s(ctx->f[0], len2))
    {
        ret(ctx, tri);
        return;
    }
    const uint32_t rec = g.ld32(pool) + count * 0x4C;
    g.st32(pool + 4, count + 1);
    if (mesh != 0)
    {
        setReg(ctx, 6, count);
        jal(rdram, ctx, runtime, 0x2ABA10u, {mesh});
        g.st32(pool + 0x10, static_cast<uint32_t>(reg64(ctx, 2)));
    }
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t xy = g.ldu64(from);
        const uint32_t z = g.ld32(from + 8);
        g.stu64(to, xy);
        g.st32(to + 8, z);
    };
    copy12(rec, g.ld32(tri + 0x1C));
    copy12(rec + 0x10, g.ld32(tri + 0x20));
    copy12(rec + 0x20, g.ld32(tri + 0x24));
    copy12(rec + 0x30, tri);
    g.st32(rec + 0x40, mesh);
    const uint32_t id = g.ld32(tri + 0x18);
    const uint32_t materials = g.ld32(pool + 0x10);
    g.st32(rec + 0x44, id);
    g.st32(rec + 0x48, materials != 0 ? (g.ld32(g.ld32(materials) + (id >> 3) * 4) >> ((id & 7) * 4)) & 0xF : 0xF);
    ret(ctx, tri);
}
} // namespace fn_002ab738

// ===== 0x2AB8C0 AddContactPoint (was 002ab8c0_AddContactPoint.cpp) =====
// 0x2AB8C0 AddContactPoint (-, c, list): when list has room (+4 count, +8 capacity) and c's normal (+0) has a squared length inside
// [gp-0x7F28, gp-0x7F24], appends a 0x4C-byte record to list->+0: the three points c->+0x1C, +0x20, +0x24 (at +0, +0x10,
// +0x20), the normal (+0x30), +0x40 = 0, c->+0x18 (+0x44) and its 4-bit material from the list's +0x10 table (0xF without
// one, +0x48); returns c (0 when full)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002ab8c0 {
PS2X_DECOMP(0x2AB8C0, AddContactPoint, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t c64 = reg64(ctx, 5);
    const uint32_t c = static_cast<uint32_t>(c64), list = arg(ctx, 2);
    const uint32_t count = g.ld32(list + 4);
    if (!(count < g.ld32(list + 8)))
    {
        ret(ctx, 0);
        return;
    }
    const float n2 = add_s(add_s(mul_s(g.ldf(c), g.ldf(c)), mul_s(g.ldf(c + 4), g.ldf(c + 4))), mul_s(g.ldf(c + 8), g.ldf(c + 8)));
    ctx->f[0] = g.ldf(c + 8);
    ctx->f[0] = mul_s(ctx->f[0], ctx->f[0]);
    if (!lt_s(n2, g.ldf(0x6BB070u - 0x7F28u)))
    {
        ctx->f[0] = g.ldf(0x6BB070u - 0x7F24u);
        if (!lt_s(ctx->f[0], n2))
        {
            g.st32(list + 4, count + 1);
            const uint32_t e = g.ld32(list) + count * 0x4C;
            for (uint32_t i = 0; i < 3; i++)
            {
                const uint32_t from = g.ld32(c + 0x1C + i * 4);
                const uint64_t xy = g.ldu64(from);
                const uint32_t z = g.ld32(from + 8);
                g.stu64(e + i * 0x10, xy);
                g.st32(e + i * 0x10 + 8, z);
            }
            const uint64_t xy = g.ldu64(c);
            const uint32_t z = g.ld32(c + 8);
            g.stu64(e + 0x30, xy);
            g.st32(e + 0x38, z);
            g.st32(e + 0x40, 0);
            const uint32_t id = g.ld32(c + 0x18), table = g.ld32(list + 0x10);
            g.st32(e + 0x44, id);
            uint32_t material = 0xF;
            if (table != 0)
                material = (g.ld32(g.ld32(table) + (id >> 3) * 4) >> ((id & 7) * 4)) & 0xF;
            g.st32(e + 0x48, material);
        }
    }
    setReg64(ctx, 2, c64);
    retVoid(ctx);
}
} // namespace fn_002ab8c0

// ===== 0x2ABA10 LoadAtGpOffset2ABA10 (was 002aba10_LoadAtGpOffset2ABA10.cpp) =====
// 0x2ABA10 LoadAtGpOffset2ABA10 (base): the word at base + (the offset at gp-0x7630), or 0 when that offset is -1
#include "decomp_d.h"
namespace fn_002aba10 {
PS2X_DECOMP(0x2ABA10, LoadAtGpOffset2ABA10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t off = g.ld32(reg(ctx, 28) - 0x7630u);
    if (off == 0xFFFFFFFFu)
    {
        ret(ctx, 0);
        return;
    }
    ret(ctx, g.ld32(arg(ctx, 0) + off));
}
} // namespace fn_002aba10

// ===== 0x2ABA38 LoadAtGpOffset2ABA38 (was 002aba38_LoadAtGpOffset2ABA38.cpp) =====
// 0x2ABA38 LoadAtGpOffset2ABA38 (base): the word at base + (the offset at gp-0x762C), or 0 when that offset is -1
#include "decomp_d.h"
namespace fn_002aba38 {
PS2X_DECOMP(0x2ABA38, LoadAtGpOffset2ABA38, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t off = g.ld32(reg(ctx, 28) - 0x762Cu);
    if (off == 0xFFFFFFFFu)
    {
        ret(ctx, 0);
        return;
    }
    ret(ctx, g.ld32(arg(ctx, 0) + off));
}
} // namespace fn_002aba38

// ===== 0x2ABA90 InitMeshSet (was 002aba90_InitMeshSet.cpp) =====
// 0x2ABA90 InitMeshSet (set, n, m): clears its fields, then allocates (with the hook at 0x7310D0, flags 0x30900) n 12-byte entries at
// +0x10 (count +0xE, all cleared) and m words at +0x18 (count +0x16; none when m is 0); +0x20 = 0xFFFF; returns set
#include "decomp_d.h"
namespace fn_002aba90 {
PS2X_DECOMP(0x2ABA90, InitMeshSet, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t set64 = reg64(ctx, 4);
    const uint32_t set = static_cast<uint32_t>(set64);
    const uint32_t n = arg(ctx, 1) & 0xFFFF, m = arg(ctx, 2) & 0xFFFF;
    const uint32_t alloc = 0x730FC8u + 0x108;
    g.st32(set + 4, 0);
    const uint32_t allocFn = g.ld32(alloc);
    g.st32(set + 0x24, 0);
    g.st32(set + 8, 0);
    g.st32(set + 0x2C, 0);
    g.st16(set + 0xE, static_cast<uint16_t>(n));
    g.st16(set + 0x20, 0xFFFF);
    setReg(ctx, 7, 0xFFFF);
    const uint32_t entries = jal(rdram, ctx, runtime, allocFn, {n * 12, 0x30900u});
    g.st32(set + 0x10, entries);
    g.st16(set + 0xC, 0);
    g.st32(set + 0x1C, 0);
    if (n != 0)
    {
        for (uint32_t i = 0; i < n; ++i)
        {
            const uint32_t e = i * 12 + entries;
            g.st32(e, 0);
            g.st32(e + 4, 0);
            g.st32(e + 8, 0);
        }
        setReg(ctx, 6, entries);
    }
    g.st16(set + 0x16, static_cast<uint16_t>(m));
    g.st16(set + 0x14, 0);
    g.st32(set + 0x28, 0);
    if (m != 0)
        g.st32(set + 0x18, jal(rdram, ctx, runtime, g.ld32(alloc), {m << 2, 0x30900u}));
    else
        g.st32(set + 0x18, 0);
    setReg64(ctx, 2, set64);
    retVoid(ctx);
}
} // namespace fn_002aba90

// ===== 0x2ABB88 ClearChainAndFree (was 002abb88_ClearChainAndFree.cpp) =====
// 0x2ABB88 ClearChainAndFree (obj): clears the first word of every node on the chain at obj->+0x2C (next at +0x10), then clears
// obj->+0x2C, frees obj->+0x10 and, if set, obj->+0x18 (free hook 0x7310D4, read before each call); returns 1
#include "decomp_d.h"
namespace fn_002abb88 {
PS2X_DECOMP(0x2ABB88, ClearChainAndFree, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t node = g.ld32(obj + 0x2C); node != 0; node = g.ld32(node + 0x10))
        g.st32(node, 0);
    const uint32_t first = g.ld32(obj + 0x10);
    g.st32(obj + 0x2C, 0);
    jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {first});
    const uint32_t second = g.ld32(obj + 0x18);
    if (second != 0)
        jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {second});
    ret(ctx, 1);
}
} // namespace fn_002abb88

// ===== 0x2ABC18 CallEntryIfBitSet (was 002abc18_CallEntryIfBitSet.cpp) =====
// 0x2ABC18 CallEntryIfBitSet (obj, index): nothing when obj->+0x24 is 0; 12 when the bit numbered by the halfword obj->+0x20 is clear in the
// bit array obj->+0x24->+0x60; else 0x2AE128(entry->+4, entry->+8, obj, index) for the 12-byte entry index of obj->+0x10
#include "decomp_d.h"
namespace fn_002abc18 {
PS2X_DECOMP(0x2ABC18, CallEntryIfBitSet, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), index = arg(ctx, 1) & 0xFFFFu;
    const uint32_t owner = g.ld32(obj + 0x24);
    if (owner == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t bit = g.ld16(obj + 0x20);
    const uint32_t words = g.ld32(owner + 0x60);
    if ((g.ld32(words + (bit >> 5) * 4) & (1u << (bit & 31))) == 0)
    {
        ret(ctx, 12);
        return;
    }
    const uint32_t entry = g.ld32(obj + 0x10) + index * 12;
    jal(rdram, ctx, runtime, 0x2AE128u, {g.ld32(entry + 4), g.ld32(entry + 8), obj, index});
    retVoid(ctx);
}
} // namespace fn_002abc18

// ===== 0x2ABC88 LayoutTables (was 002abc88_LayoutTables.cpp) =====
// 0x2ABC88 LayoutTables(heap, n): sets up a table header for n entries at heap->+8 (rounded up to 16) and its arrays
// after it (each start rounded up to 16): +0 after the header (+0x73 rounded down, then up), then n*64, n*32, n*16,
// n*32 bytes (+8, +0x10, +0x40, +0x50 ...), the counts at +0x38/+0x3C/+0x60 = n, the list heads (+4, +0xC, +0x14,
// +0x1C, +0x24, +0x2C, +0x34, +0x44, +0x4C, +0x54) = header + 0x58, +0x5C = 0; heap->+8 = the end. Returns the
// header. Stores in the original's order.
#include "ps2x_decomp.h"
namespace fn_002abc88 {
PS2X_DECOMP(0x2ABC88, LayoutTables, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t heap = arg(ctx, 0), n = arg(ctx, 1);
    auto up16 = [](uint32_t v) { return (v + 0xF) & ~0xFu; };
    const uint32_t h = up16(g.ld32(heap + 8));
    const uint32_t n64 = n << 6, n32 = n << 5, n30 = n * 0x30u, n4 = n << 2, n16 = n << 4;
    const uint32_t p0 = up16((h + 0x73) & ~0xFu); // (0x73 masked, then rounded up)
    const uint32_t head = h + 0x58;
    g.st32(h + 0x60, n);
    g.st32(h + 0x38, n);
    g.st32(h + 0x3C, n);
    const uint32_t p1 = up16(up16(p0 + n64));
    g.st32(h + 0x1C, head);
    const uint32_t p2 = up16(up16(p1 + n32));
    g.st32(h + 0, p0);
    g.st32(h + 4, head);
    g.st32(h + 8, p1);
    g.st32(h + 0xC, head);
    g.st32(h + 0x14, head);
    const uint32_t p3 = up16(up16(p2 + n16));
    g.st32(h + 0x10, p2);
    g.st32(h + 0x44, head);
    g.st32(h + 0x54, head);
    g.st32(h + 0x34, head);
    g.st32(h + 0x4C, head);
    const uint32_t p4 = up16(up16(p3 + n32));
    g.st32(h + 0x40, p3);
    g.st32(h + 0x24, head);
    g.st32(h + 0x2C, head);
    g.st32(h + 0x5C, 0);
    const uint32_t p5 = up16(up16(p4 + n16));
    g.st32(h + 0x50, p4);
    const uint32_t p6 = up16(up16(p5 + n32));
    g.st32(h + 0x30, p5);
    const uint32_t p7 = up16(up16(p6 + n32));
    g.st32(h + 0x48, p6);
    const uint32_t p8 = up16(up16(p7 + n30));
    g.st32(h + 0x20, p7);
    const uint32_t p9 = up16(p8 + n30);
    g.st32(h + 0x28, p8);
    const uint32_t p10 = p9 + n4;
    g.st32(h + 0x18, p9);
    g.st32(h + 0x58, p10);
    g.st32(heap + 8, p10 + n4);
    ret(ctx, h);
}
} // namespace fn_002abc88

// ===== 0x2ABDF0 WorkSize2ABDF0 (was 002abdf0_WorkSize2ABDF0.cpp) =====
// 0x2ABDF0 WorkSize2ABDF0 (desc): the bytes a set-up from desc needs: n = desc->+0x14, m = desc->+8: n * 0x184 + 0x90 +
// 0x2B81F0(m, desc->+0x1C) + 0xC020 + ((m + 31) >> 5) * 0x1C + n * 0x2C + n * 4, + desc->+0x18 * 0xA0 when set,
// + ((k + 31) >> 5) * 4 + k * 16 for k = desc->+0xC when set, + m * 10 (the game's own sum order kept: 32-bit)
#include "decomp_d.h"
namespace fn_002abdf0 {
PS2X_DECOMP(0x2ABDF0, WorkSize2ABDF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 0);
    const uint32_t n = g.ld32(desc + 0x14);
    const uint32_t a2 = n << 5, t0 = n << 4, a3 = n * 0x30, v1 = n << 2;
    const uint32_t head = (n << 6) + 0x70 + a2 + t0 + a2 + t0 + a2 + a2 + a3 + a3 + v1 + v1 + 0x90;
    uint32_t s = head + jal(rdram, ctx, runtime, 0x2B81F0u, {g.ld32(desc + 8), g.ld32(desc + 0x1C)});
    const uint32_t m = g.ld32(desc + 8), n2 = g.ld32(desc + 0x14);
    s += 0xC020;
    s += ((m + 0x1F) >> 5) * 0x1C;
    s += n2 * 0x2C;
    s += n2 << 2;
    if (const uint32_t k = g.ld32(desc + 0x18))
        s = k * 0x9C + s + (k << 2);
    if (const uint32_t k = g.ld32(desc + 0xC))
    {
        s += ((k + 0x1F) >> 5) << 2;
        s += k << 4;
    }
    s += m << 2;
    s += m << 2;
    s += m << 1;
    ret(ctx, s + (m << 1));
}
} // namespace fn_002abdf0

// ===== 0x2ABF00 CreateWorld_2ABF00 (was 002abf00_CreateWorld_2ABF00.cpp) =====
// 0x2ABF00 CreateWorld_2ABF00(arena, desc, gridArg, user, f12 scale): carves a collision world out of the arena
// (its bump pointer at arena +8) and returns it. desc: +8 body count, +0xC pair count, +0x10 a value kept at
// world +0x48, +0x14 / +0x18 counts of 0x2C- and 0x9C-byte objects, +0x1C a list size.
// The world (16-aligned, 0x93 bytes rounded up to 16): +0 the cell grid (CreateCellGrid_2B6850), +4 bit-set words
// ((bodies + 31) / 32), +8 user, +0xC scale, +0x10 LayoutTables_2ABC88(arena, desc +0x14), +0x54
// BuildIndexList_2B80A0(arena, bodies, desc +0x1C); five bit sets (+0x58, +0x5C, +0x64, +0x60, +0x68, cleared),
// two more (+0x70, +0x74); the 0x2C-byte objects (+0x24, cleared, +4 of each its index) with a stack of free
// pointers (+0x28, last object first; +0x2C / +0x30 the count); the same for the 0x9C-byte ones (+0x34 / +0x38,
// count +0x3C / +0x40; all 0 when there are none); for pairs: a bit set (+0x6C, cleared) and a linked free list of
// 2 * pairs - 1 eight-byte nodes (+0x18, next at +4, the last one's 0; +0x1C its head), +0x20 a body table
// (cleared), +0x14 the pair count (0 tables when there are none); +0x44 bodies, +0x48 desc +0x10, +0x4C 0, +0x50
// a cleared body table, +0x78 / +0x80 two more (halfword) tables.
// The compiler unrolled the fill loops four times; they are written the same way so that the registers they leave
// for the next call (the kit hashes those) come out the same.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_002abf00 {
PS2X_DECOMP(0x2ABF00, CreateWorld_2ABF00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    enum { V0 = 2, V1 = 3, A0 = 4, A1 = 5, A2 = 6, A3 = 7, T0 = 8, T1 = 9, T2 = 10 };
    const auto R = [&](int r, uint32_t v) { setReg(ctx, r, v); };
    const auto rr = [&](int r) { return reg(ctx, r); };
    const uint32_t arena = arg(ctx, 0), desc = arg(ctx, 1), gridArg = arg(ctx, 2), user = arg(ctx, 3);
    const float scale = ctx->f[12];
    const Frame frame(ctx, 0x60);
    const auto top = [&] { return g.ld32(arena + 8u); };
    const auto setTop = [&](uint32_t v) { g.st32(arena + 8u, v); };
    const auto memset0 = [&](uint32_t at, uint32_t bytes) { // MemSet2B4A40(at, 0, bytes)
        R(A0, at);
        R(A1, 0u);
        R(A2, bytes);
        call(rdram, ctx, runtime, 0x2B4A40u, {});
    };
    const auto mult = [&](uint32_t a, uint32_t b) { // mult: lo / hi, the low word returned
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };

    // the world header
    R(A0, 0xFFFFFFF0u);
    const uint32_t world = (top() + 0xFu) & 0xFFFFFFF0u;
    const uint32_t words = (g.ld32(desc + 8u) + 0x1Fu) >> 5;
    R(V1, words);
    g.st32(world + 4u, words);
    g.st32(world + 8u, user);
    g.stf(world + 0xCu, scale);
    R(V0, (world + 0x93u) & 0xFFFFFFF0u);
    setTop((world + 0x93u) & 0xFFFFFFF0u);
    call(rdram, ctx, runtime, 0x2ABC88u, {arena, g.ld32(desc + 0x14u)}); // LayoutTables
    g.st32(world + 0x10u, rr(V0));
    call(rdram, ctx, runtime, 0x2B80A0u, {arena, g.ld32(desc + 8u), g.ld32(desc + 0x1Cu)}); // BuildIndexList
    const uint32_t list = rr(V0);
    g.st32(world + 0x54u, list);
    // PS2RECOMP-QUIRK: mul.s goes through the PS2 float helper
    ctx->f[12] = mul_s(scale, g.ldf(rr(28) - 0x7F08u));
    call(rdram, ctx, runtime, 0x2B6850u, {arena, list, g.ld32(desc + 8u), gridArg}); // CreateCellGrid
    const uint32_t grid = rr(V0);

    // five bit sets, each cleared
    const uint32_t sets = top();
    R(V1, sets);
    g.st32(world, grid);
    g.st32(world + 0x58u, sets);
    memset0(sets, g.ld32(world + 4u) << 2);
    static const uint32_t setFields[4] = {0x5Cu, 0x64u, 0x60u, 0x68u};
    for (uint32_t field : setFields)
    {
        const uint32_t bytes = g.ld32(world + 4u) << 2;
        const uint32_t at = top() + bytes;
        R(V0, at);
        setTop(at);
        g.st32(world + field, at);
        memset0(at, bytes);
    }
    {
        // and once more word by word
        const uint32_t n = g.ld32(world + 4u);
        R(A0, n);
        R(A3, 0u);
        R(V1, n << 2);
        R(V0, top() + (n << 2));
        setTop(top() + (n << 2));
        if (n != 0u)
        {
            uint32_t p0 = g.ld32(world + 0x58u), p1 = g.ld32(world + 0x5Cu), p2 = g.ld32(world + 0x64u);
            uint32_t p3 = g.ld32(world + 0x60u), p4 = g.ld32(world + 0x68u);
            uint32_t i = 0;
            do
            {
                g.st32(p0, 0u);
                ++i;
                g.st32(p1, 0u);
                p0 += 4u;
                g.st32(p2, 0u);
                p1 += 4u;
                g.st32(p3, 0u);
                p2 += 4u;
                g.st32(p4, 0u);
                p3 += 4u;
                R(V0, i < g.ld32(world + 4u) ? 1u : 0u);
                p4 += 4u;
            } while (i < g.ld32(world + 4u));
            R(T0, p0);
            R(A2, p1);
            R(A1, p2);
            R(A0, p3);
            R(V1, p4);
            R(A3, i);
        }
    }

    // a stack of pointers to `count` objects of `size` bytes at [world + objects], last object first, written at
    // `table` (the compiler's four-times unrolled loop, with its registers)
    const auto fillFreeStack = [&](uint32_t objects, uint32_t size, uint32_t count, uint32_t table, uint32_t totalSize) {
        R(T2, count);
        R(T0, totalSize);
        R(A0, count & 3u);
        uint32_t made = 0, off = 0, out = table;
        uint32_t v = 0;
        const auto entry = [&](uint32_t extra) { return g.ld32(world + objects) + totalSize - off - size - extra; };
        int start; // where the unrolled loop is entered
        if (static_cast<int32_t>(count) <= 0)
            start = 3;
        else if ((count & 3u) == 0u)
            start = 5;
        else if ((count & 3u) < 2u)
            start = 4;
        else if ((count & 3u) < 3u)
            start = 2;
        else
            start = 1;
        if (start == 1)
        {
            out = table + 4u;
            off = size;
            made = 1;
            g.st32(table, g.ld32(world + objects) + totalSize - size);
        }
        if (start <= 2)
        {
            ++made;
            v = entry(0);
            off += size;
            g.st32(out, v);
            out += 4u;
        }
        if (start <= 4)
        {
            ++made;
            v = entry(0);
            off += size;
            g.st32(out, v);
            out += 4u;
            if (!(made < count))
            {
                R(V0, v);
                R(T1, 0u);
                R(A1, out);
                R(A2, off);
                R(A3, made);
                return;
            }
        }
        for (;;)
        {
            const uint32_t at = out;
            R(A0, at);
            made += 4u;
            const bool more = made < count;
            R(V1, entry(0));
            g.st32(at, entry(0));
            g.st32(at + 4u, entry(size));
            g.st32(at + 8u, entry(2u * size));
            const uint32_t last = entry(3u * size);
            R(V1, entry(2u * size));
            R(V0, last);
            off += 4u * size;
            g.st32(at + 12u, last);
            out = at + 16u;
            if (!more)
            {
                R(A0, out);
                R(T1, 0u);
                R(A1, out);
                R(A2, off);
                R(A3, made);
                return;
            }
        }
    };

    // the 0x2C-byte objects, cleared, with their free stack and indices
    const uint32_t count1 = g.ld32(desc + 0x14u);
    {
        const uint32_t n = g.ld32(world + 4u);
        R(A1, 0u);
        const uint32_t set6 = top(), set7 = set6 + (n << 2), objects = set7 + (n << 2);
        R(V1, set7);
        g.st32(world + 0x70u, set6);
        g.st32(world + 0x74u, set7);
        setTop(objects);
        const uint32_t bytes = mult(count1, 0x2Cu);
        R(V0, objects);
        g.st32(world + 0x24u, objects);
        R(A0, objects);
        R(A2, bytes);
        call(rdram, ctx, runtime, 0x2B4A40u, {});
    }
    {
        const uint32_t n = g.ld32(desc + 0x14u);
        R(A0, n);
        R(A3, 0u);
        const uint32_t total = mult(n, 0x2Cu);
        R(A1, total);
        const uint32_t table = top() + total;
        R(V1, table);
        R(V0, table + (n << 2));
        g.st32(world + 0x28u, table);
        setTop(table + (n << 2));
        if (n != 0u)
            fillFreeStack(0x24u, 0x2Cu, n, table, total);
    }
    g.st32(world + 0x2Cu, g.ld32(desc + 0x14u));
    g.st32(world + 0x30u, g.ld32(desc + 0x14u));
    R(A3, 0u);
    if (g.ld32(desc + 0x14u) != 0u)
    {
        uint32_t at = g.ld32(world + 0x24u) + 4u, i = 0;
        do
        {
            g.st32(at, i);
            ++i;
            R(V0, i < g.ld32(desc + 0x14u) ? 1u : 0u);
            at += 0x2Cu;
        } while (i < g.ld32(desc + 0x14u));
        R(V1, at);
        R(A3, i);
    }

    // the 0x9C-byte objects, the same way
    const uint32_t count2 = g.ld32(desc + 0x18u);
    R(A2, count2);
    if (count2 != 0u)
    {
        const uint32_t objects = top();
        const uint32_t bytes = mult(count2, 0x9Cu);
        R(V0, objects);
        g.st32(world + 0x34u, objects);
        memset0(objects, bytes);
        const uint32_t n = g.ld32(desc + 0x18u);
        R(A0, n);
        R(A3, 0u);
        const uint32_t total = mult(n, 0x9Cu);
        R(A1, total);
        const uint32_t table = top() + total;
        R(V1, table);
        R(V0, table + (n << 2));
        g.st32(world + 0x38u, table);
        setTop(table + (n << 2));
        if (n != 0u)
            fillFreeStack(0x34u, 0x9Cu, n, table, total);
        R(V0, g.ld32(desc + 0x18u));
        g.st32(world + 0x3Cu, g.ld32(desc + 0x18u));
        R(V1, g.ld32(desc + 0x18u));
        g.st32(world + 0x40u, g.ld32(desc + 0x18u));
    }
    else
    {
        g.st32(world + 0x40u, 0u);
        g.st32(world + 0x3Cu, 0u);
        g.st32(world + 0x34u, 0u);
        g.st32(world + 0x38u, 0u);
    }

    // pairs: a bit set and a linked free list of 2 * pairs - 1 nodes
    const uint32_t pairs = g.ld32(desc + 0xCu);
    R(V0, pairs);
    g.st32(world + 0x14u, pairs);
    if (pairs != 0u)
    {
        const uint32_t bits = top();
        const uint32_t pairWords = (g.ld32(desc + 0xCu) + 0x1Fu) >> 5;
        R(A1, 0u);
        R(V1, bits);
        R(V0, g.ld32(desc + 0xCu) + 0x1Fu);
        R(A3, pairWords);
        g.st32(world + 0x6Cu, bits);
        R(A0, bits);
        R(A2, pairWords << 2);
        call(rdram, ctx, runtime, 0x2B4A40u, {});
        const uint32_t nodes = top() + (pairWords << 2);
        R(A0, nodes);
        R(A3, 0u);
        const uint32_t n = g.ld32(desc + 0xCu);
        g.st32(world + 0x18u, nodes);
        R(V1, nodes + (n << 4));
        const uint32_t links = (n << 1) - 1u;
        R(V0, links);
        setTop(nodes + (n << 4));
        uint32_t linked = 0;
        if (links != 0u)
        {
            // the unrolled loop: node i's next (+4) = node i + 1
            R(T2, links);
            R(T0, 0u);
            R(V1, links & 3u);
            uint32_t off = 0;
            int start;
            if (static_cast<int32_t>(links) <= 0)
                start = 3;
            else if ((links & 3u) == 0u)
                start = 5;
            else if ((links & 3u) < 2u)
                start = 4;
            else if ((links & 3u) < 3u)
                start = 2;
            else
                start = 1;
            const auto link1 = [&] {
                const uint32_t node = off + g.ld32(world + 0x18u);
                R(V0, node);
                R(V1, node + 8u);
                off += 8u;
                R(T0, off);
                g.st32(node + 4u, node + 8u);
            };
            bool done = false;
            if (start == 1)
            {
                R(V0, nodes + 8u);
                off = 8u;
                R(T0, off);
                g.st32(nodes + 4u, nodes + 8u);
                linked = 1;
            }
            if (start <= 2)
            {
                ++linked;
                link1();
            }
            if (start <= 4)
            {
                ++linked;
                R(T1, linked < links ? 1u : 0u);
                link1();
                done = !(linked < links);
            }
            while (!done)
            {
                R(A0, off + 8u);
                R(A1, off + 0x10u);
                R(A2, off + 0x18u);
                const uint32_t node = off + g.ld32(world + 0x18u);
                linked += 4u;
                off += 0x20u;
                R(T0, off);
                g.st32(node + 4u, node + 8u);
                R(T1, linked < links ? 1u : 0u);
                for (uint32_t k = 1; k < 4u; ++k)
                {
                    const uint32_t base = g.ld32(world + 0x18u);
                    const uint32_t nk = node - g.ld32(world + 0x18u) + 8u * k + base;
                    R(V0, base);
                    R(A0 + static_cast<int>(k) - 1, nk);
                    R(V1, nk + 8u);
                    g.st32(nk + 4u, nk + 8u);
                }
                done = !(linked < links);
            }
        }
        R(A3, linked);
        const uint32_t head = g.ld32(world + 0x18u);
        R(V1, head);
        g.st32((linked << 3) + head + 4u, 0u); // the last node ends the list
        const uint32_t bodies = top();
        g.st32(world + 0x20u, bodies);
        R(V0, head);
        g.st32(world + 0x1Cu, head);
        memset0(bodies, g.ld32(desc + 8u) << 2);
        R(V0, g.ld32(desc + 8u) << 2);
        R(V1, top() + (g.ld32(desc + 8u) << 2));
        setTop(top() + (g.ld32(desc + 8u) << 2));
    }
    else
    {
        g.st32(world + 0x6Cu, 0u);
        g.st32(world + 0x20u, 0u);
        g.st32(world + 0x18u, 0u);
    }

    // the body tables
    const uint32_t table = top();
    g.st32(world + 0x44u, g.ld32(desc + 8u));
    g.st32(world + 0x50u, table);
    g.st32(world + 0x4Cu, 0u);
    g.st32(world + 0x48u, g.ld32(desc + 0x10u));
    memset0(table, g.ld32(desc + 8u) << 2);
    const uint32_t bodies = g.ld32(desc + 8u);
    const uint32_t a = top() + (bodies << 2);
    const uint32_t b = a + (bodies << 1);
    R(A1, bodies << 2);
    R(A0, a);
    R(A2, b);
    R(V1, b + (bodies << 1));
    g.st32(world + 0x78u, a);
    g.st32(world + 0x80u, b);
    setTop(b + (bodies << 1));
    ret(ctx, world);
}
} // namespace fn_002abf00

// ===== 0x2AC5E0 AddBodyToWorld (was 002ac5e0_AddBodyToWorld.cpp) =====
// 0x2AC5E0 AddBodyToWorld (world, body, id, flags): files body under id, or under the first free id when id is -1 (first clear bit of the
// world+0x58 used words, world+4 of them, below world+0x44; returns 0 when none): marks it used, clears its +0x5C/+0x64/
// +0x60 bits, sets body+0x20 id / +0x24 world and world+0x50[id] = body, asks the body's bounds function (body type +0x18)
// into a stack box and files a returned grid object (0x2B7160) with world+0x68 bit set (cleared when none), then 0x2AD0B8
// (flags & 1), 0x2AD128 (flags & 2), clears the +0x60 bit again and calls 0x2AD350 when flags & 4. Returns world
#include "decomp_d.h"
namespace fn_002ac5e0 {
PS2X_DECOMP(0x2AC5E0, AddBodyToWorld, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t world = arg(ctx, 0), body = arg(ctx, 1), flags = arg(ctx, 3);
    uint64_t id = reg64(ctx, 6);
    if (id == ~0ull)
    {
        const uint32_t words = g.ld32(world + 4);
        uint32_t i = 0;
        while (i < words && g.ld32(g.ld32(world + 0x58) + i * 4) == 0xFFFFFFFFu)
            ++i;
        if (i == words)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t used = g.ld32(g.ld32(world + 0x58) + i * 4);
        const uint32_t limit = g.ld32(world + 0x44);
        id = i * 32;
        if (used & 1)
            for (uint32_t bit = 1;;)
            {
                bit <<= 1;
                ++id;
                if ((used & bit) == 0)
                    break;
            }
        if (!(static_cast<uint32_t>(id) < limit))
        {
            ret(ctx, 0);
            return;
        }
    }
    const uint32_t n = static_cast<uint32_t>(id), word = n >> 5, wordOff = word * 4;
    const uint32_t bit = 1u << (n & 31), clear = ~bit;
    const uint32_t usedAt = g.ld32(world + 0x58) + wordOff;
    const uint32_t used = g.ld32(usedAt);
    const uint32_t restAt = g.ld32(world + 0x5C) + wordOff;
    g.st32(usedAt, used | bit);
    const uint32_t type = g.ld32(body);
    const uint32_t rest = g.ld32(restAt);
    const uint32_t kindAt = g.ld32(world + 0x64) + wordOff, wakeAt = g.ld32(world + 0x60) + wordOff;
    g.st32(restAt, rest & clear);
    const uint32_t bounds = g.ld32(type + 0x18);
    const uint32_t kind = g.ld32(kindAt);
    const uint32_t bodyAt = n * 4 + g.ld32(world + 0x50);
    g.st16(body + 0x20, n);
    g.st32(kindAt, kind & clear);
    g.st32(body + 0x24, world);
    const uint32_t wake = g.ld32(wakeAt);
    g.st32(bodyAt, body);
    g.st32(wakeAt, wake & clear);
    const uint32_t object = jal(rdram, ctx, runtime, bounds, {body, frame.at(0), bodyAt, wakeAt, kindAt}); // a2/a3/t0 still hold the addresses
    if (object != 0)
    {
        jal(rdram, ctx, runtime, 0x2B7160u, {g.ld32(world), n & 0xFFFF, object});
        const uint32_t gridAt = g.ld32(world + 0x68) + wordOff;
        g.st32(gridAt, g.ld32(gridAt) | bit);
    }
    else
    {
        const uint32_t gridAt = g.ld32(world + 0x68) + wordOff;
        g.st32(gridAt, g.ld32(gridAt) & clear);
    }
    jal(rdram, ctx, runtime, 0x2AD0B8u, {world, body, flags & 1});
    jal(rdram, ctx, runtime, 0x2AD128u, {world, body, flags & 2});
    const uint32_t wakeAt2 = g.ld32(world + 0x60) + word * 4;
    g.st32(wakeAt2, g.ld32(wakeAt2) & ~(1u << (n & 31)));
    if (flags & 4)
        jal(rdram, ctx, runtime, 0x2AD350u, {world, body, 4}); // a2 still holds flags & 4
    ret(ctx, world);
}
} // namespace fn_002ac5e0

// ===== 0x2AC838 RemoveFromSlotSet (was 002ac838_RemoveFromSlotSet.cpp) =====
// 0x2AC838 RemoveFromSlotSet (set, item): item's slot (+0x20): when its bit is set in the +0x60 mask the item is first handed to
// 0x2AD448(item->+0x24, item); the bit is cleared in the +0x58, +0x5C and +0x64 masks, and when set in +0x68 it goes
// through 0x2B7338(set->+0, slot) and is cleared there too; the item forgets its slot (+0x24 = 0, +0x20 = 0xFFFF) and the
// set's +0x50 table entry is cleared; returns set
#include "decomp_d.h"
namespace fn_002ac838 {
PS2X_DECOMP(0x2AC838, RemoveFromSlotSet, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t set64 = reg64(ctx, 4), item64 = reg64(ctx, 5);
    const uint32_t set = static_cast<uint32_t>(set64), item = static_cast<uint32_t>(item64);
    const uint32_t slot = g.ld16(item + 0x20);
    const uint32_t word = (slot >> 5) * 4, bit = 1u << (slot & 31), keep = ~bit;
    setReg(ctx, 5, 1);
    setReg(ctx, 4, slot & 31);
    if ((g.ld32(g.ld32(set + 0x60) + word) & bit) != 0)
    {
        setReg(ctx, 4, g.ld32(item + 0x24));
        setReg64(ctx, 5, item64);
        jal(rdram, ctx, runtime, 0x2AD448u);
    }
    const uint32_t m58 = g.ld32(set + 0x58) + word, m5c = g.ld32(set + 0x5C) + word, m64 = g.ld32(set + 0x64) + word;
    const uint32_t m68 = g.ld32(set + 0x68) + word;
    g.st32(m58, g.ld32(m58) & keep);
    g.st32(m5c, g.ld32(m5c) & keep);
    g.st32(m64, g.ld32(m64) & keep);
    setReg(ctx, 4, m5c);
    setReg(ctx, 5, m68);
    setReg(ctx, 6, m64);
    if ((g.ld32(m68) & bit) != 0)
    {
        setReg(ctx, 4, g.ld32(set));
        setReg(ctx, 5, slot);
        jal(rdram, ctx, runtime, 0x2B7338u);
        const uint32_t again = g.ld32(set + 0x68) + word;
        g.st32(again, g.ld32(again) & keep);
    }
    const uint32_t entry = g.ld32(set + 0x50) + slot * 4;
    g.st32(item + 0x24, 0);
    g.st16(item + 0x20, 0xFFFF);
    g.st32(entry, 0);
    setReg64(ctx, 2, set64);
    retVoid(ctx);
}
} // namespace fn_002ac838

// ===== 0x2AC958 GatherPairsOfBody (was 002ac958_GatherPairsOfBody.cpp) =====
// 0x2AC958 GatherPairsOfBody (world, id, out, max, ids, seen): for body id (world+0x50[id]) when it sits in a world (+0x24) that has it awake
// (+0x64 or +0x5C bit of its own number +0x20): marks id seen, asks 0x2B7EA0 for the ids linked to it (world+0x54 ring,
// sorted when world+8 bit 0) and writes up to max 0x14-byte pairs (+0 body, +8 other body, +4/+0xC 0x8000, +0x10 0).
// Returns the pair count (0 when the body is not awake)
#include "decomp_d.h"
namespace fn_002ac958 {
PS2X_DECOMP(0x2AC958, GatherPairsOfBody, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t w = arg(ctx, 0), id = arg(ctx, 1), out = arg(ctx, 2), max = arg(ctx, 3), ids = arg(ctx, 4), seen = arg(ctx, 5);
    const uint32_t body = g.ld32(g.ld32(w + 0x50) + id * 4);
    const uint32_t home = g.ld32(body + 0x24);
    if (home == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t own = g.ld16(body + 0x20), wordOff = (own >> 5) * 4, bit = 1u << (own & 31);
    if ((g.ld32(g.ld32(home + 0x64) + wordOff) & bit) == 0 && (g.ld32(g.ld32(home + 0x5C) + wordOff) & bit) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t seenAt = seen + (id >> 5) * 4;
    g.st32(seenAt, g.ld32(seenAt) | 1u << (id & 31));
    const uint32_t linked = jal(rdram, ctx, runtime, 0x2B7EA0u, {g.ld32(w + 0x54), id & 0xFFFF, ids, seen, g.ld32(w + 8) & 1});
    uint32_t pairs = 0;
    for (uint32_t k = 0; k < linked; ++k)
    {
        const uint32_t other = g.ld16(ids + k * 2);
        if (!(pairs < max))
            continue;
        const uint32_t pair = out + pairs * 0x14, table = g.ld32(w + 0x50);
        g.st16(pair + 4, 0x8000);
        g.st16(pair + 0xC, 0x8000);
        const uint32_t a = g.ld32(table + id * 4);
        ++pairs;
        g.st32(pair + 0x10, 0);
        g.st32(pair, a);
        g.st32(pair + 8, g.ld32(g.ld32(w + 0x50) + other * 4));
    }
    ret(ctx, pairs);
}
} // namespace fn_002ac958

// ===== 0x2ACCB8 GatherBodyPairs (was 002accb8_GatherBodyPairs.cpp) =====
// 0x2ACCB8 GatherBodyPairs (world, bodies, count, out, max, mask): for each body (its id at +0x20) asks 0x2B7EA0 for the ids linked to it
// (world+0x54 ring, ids into world+0x80, seen bits world+0x70, sorted when world+8 bit 0), marks the body seen, and writes a
// 0x14-byte pair (+0 world+0x50[id], +8 world+0x50[other], +4/+0xC 0x8000, +0x10 0) for every linked id not yet seen whose
// kind passes mask (mask 15 takes all; else bit 1 or 2 from world+0x64, times 4 unless world+0x5C has it). The seen bits
// (world+4 words) are cleared first. Stops at max pairs; returns the pair count (0 when mask is 0)
#include "decomp_d.h"
namespace fn_002accb8 {
PS2X_DECOMP(0x2ACCB8, GatherBodyPairs, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t world = arg(ctx, 0), bodies = arg(ctx, 1), count = arg(ctx, 2), out = arg(ctx, 3);
    const uint32_t max = arg(ctx, 4), mask = arg(ctx, 5);
    if (mask == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(world + 4) != 0)
    {
        uint32_t word = g.ld32(world + 0x70);
        for (uint32_t i = 0;;)
        {
            g.st32(word, 0);
            ++i;
            if (i >= g.ld32(world + 4))
                break;
            word += 4;
        }
    }
    uint32_t pairs = 0;
    for (uint32_t b = 0; b < count; ++b)
    {
        const uint32_t id = g.ld16(g.ld32(bodies + b * 4) + 0x20);
        const uint32_t linked = jal(rdram, ctx, runtime, 0x2B7EA0u,
            {g.ld32(world + 0x54), id, g.ld32(world + 0x80), g.ld32(world + 0x70), g.ld32(world + 8) & 1});
        const uint32_t idWord = g.ld32(world + 0x70) + (id >> 5) * 4;
        g.st32(idWord, g.ld32(idWord) | (1u << (id & 31)));
        uint32_t pair = out + pairs * 0x14;
        for (uint32_t n = 0; n < linked; ++n)
        {
            const uint32_t other = g.ld16(g.ld32(world + 0x80) + n * 2);
            const uint32_t wordOff = (other >> 5) * 4, bit = 1u << (other & 31);
            if (g.ld32(g.ld32(world + 0x70) + wordOff) & bit)
                continue;
            if (mask != 15)
            {
                const uint32_t kind = (g.ld32(g.ld32(world + 0x64) + wordOff) & bit) != 0 ? 1 : 2;
                const bool resting = (g.ld32(g.ld32(world + 0x5C) + wordOff) & bit) != 0;
                if ((mask & (resting ? kind : kind << 2)) == 0)
                    continue;
            }
            const uint32_t table = g.ld32(world + 0x50);
            g.st16(pair + 4, 0x8000);
            g.st16(pair + 0xC, 0x8000);
            const uint32_t a = g.ld32(table + id * 4);
            g.st32(pair + 0x10, 0);
            g.st32(pair + 0, a);
            g.st32(pair + 8, g.ld32(g.ld32(world + 0x50) + other * 4));
            if (++pairs == max)
            {
                ret(ctx, pairs);
                return;
            }
            pair += 0x14;
        }
    }
    ret(ctx, pairs);
}
} // namespace fn_002accb8

// ===== 0x2ACEE0 SetItemFlag2ACEE0 (was 002acee0_SetItemFlag2ACEE0.cpp) =====
// 0x2ACEE0 SetItemFlag2ACEE0 (obj, item, on): id = item's 16-bit +0x20, its bit in the bitmap at obj->+0x68; 0x2B7CC8(obj->+0, id,
// on & 0xFFFF); bit set: 0x2B7C48(obj->+0, id, a 0x70-byte stack buffer); bit (still) set: 0x2B7338(obj->+0, id).
// If the bit was set at first: 0x2B7160(obj->+0, id, the buffer) and the bit is set again, else it is cleared.
// Returns obj
#include "decomp_d.h"
namespace fn_002acee0 {
PS2X_DECOMP(0x2ACEE0, SetItemFlag2ACEE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    setReg64(ctx, 6, reg64(ctx, 6) & 0xFFFFu);
    const Frame frame(ctx, 0x70);
    const uint32_t sp = frame.at(0);
    auto word = [&]() { return g.ld32(obj + 0x68) + ((g.ld16(item + 0x20) >> 5) << 2); };
    auto mask = [&]() { return 1u << (g.ld16(item + 0x20) & 0x1Fu); };
    jal(rdram, ctx, runtime, 0x2B7CC8u, {g.ld32(obj), g.ld16(item + 0x20)});
    uint32_t buf = 0;
    const bool was = (g.ld32(word()) & mask()) != 0;
    setReg64(ctx, 6, sp);
    if (was)
    {
        jal(rdram, ctx, runtime, 0x2B7C48u, {g.ld32(obj), g.ld16(item + 0x20)});
        buf = sp;
    }
    if ((g.ld32(word()) & mask()) != 0)
        jal(rdram, ctx, runtime, 0x2B7338u, {g.ld32(obj), g.ld16(item + 0x20)});
    setReg64(ctx, 6, buf);
    if (buf != 0)
    {
        jal(rdram, ctx, runtime, 0x2B7160u, {g.ld32(obj), g.ld16(item + 0x20)});
        const uint32_t w = word(), m = mask();
        g.st32(w, g.ld32(w) | m);
    }
    else
    {
        const uint32_t w = word(), m = mask();
        g.st32(w, g.ld32(w) & ~m);
    }
    ret(ctx, obj);
}
} // namespace fn_002acee0

// ===== 0x2AD018 CreateFromDescription (was 002ad018_CreateFromDescription.cpp) =====
// 0x2AD018 CreateFromDescription (a, b, c, f12): n = 0x2ABDF0(a, b, c) (the size), p = 0x2B4AD0(n, 0x10, 0x30900) (new); with {p, n, p} at the
// bottom of a 0x60-byte stack frame returns 0x2ABF00(&that, a, b, c, f12)
#include "decomp_d.h"
namespace fn_002ad018 {
PS2X_DECOMP(0x2AD018, CreateFromDescription, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2);
    const float scale = farg(ctx, 0);
    const uint32_t size = jal(rdram, ctx, runtime, 0x2ABDF0u);
    g.st32(frame.at(4), size);
    const uint32_t p = jal(rdram, ctx, runtime, 0x2B4AD0u, {size, 0x10u, 0x30900u});
    g.st32(frame.at(8), p);
    g.st32(frame.at(0), p);
    ctx->f[12] = scale;
    jal(rdram, ctx, runtime, 0x2ABF00u, {frame.at(0), a, b, c});
    retVoid(ctx);
}
} // namespace fn_002ad018

// ===== 0x2AD098 Call2B4B40Return1 (was 002ad098_Call2B4B40Return1.cpp) =====
// 0x2AD098 Call2B4B40Return1 (...): calls 0x2B4B40 with the same arguments; returns 1
#include "decomp_d.h"
namespace fn_002ad098 {
PS2X_DECOMP(0x2AD098, Call2B4B40Return1, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x2B4B40u);
    ret(ctx, 1);
}
} // namespace fn_002ad098

// ===== 0x2AD0B8 SetBit (was 002ad0b8_SetBit.cpp) =====
// 0x2AD0B8 SetBit(obj, item, on): sets (on != 0) or clears bit number item->+0x20 (16-bit) in the bit array at
// obj->+0x5C. Returns obj.
#include "ps2x_decomp.h"
namespace fn_002ad0b8 {
PS2X_DECOMP(0x2AD0B8, SetBit, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const uint32_t idx = g.ld16(item + 0x20);
    const uint32_t word = g.ld32(obj + 0x5C) + (idx >> 5) * 4;
    const uint32_t bit = 1u << (idx & 31);
    const uint32_t v = g.ld32(word);
    g.st32(word, arg(ctx, 2) ? v | bit : v & ~bit);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_002ad0b8

// ===== 0x2AD128 SetInSet (was 002ad128_SetInSet.cpp) =====
// 0x2AD128 SetInSet (set, obj, on): on sets obj's bit (+0x20) in set's second bitmap (+0x64); off first removes obj with RemoveFromSet
// (0x2AD448) when it is in the first bitmap (+0x60), then clears the bit in +0x64; returns set
#include "decomp_d.h"
namespace fn_002ad128 {
PS2X_DECOMP(0x2AD128, SetInSet, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t set64 = reg64(ctx, 4), obj64 = reg64(ctx, 5);
    const uint32_t set = static_cast<uint32_t>(set64), obj = static_cast<uint32_t>(obj64);
    if (reg64(ctx, 6) != 0)
    {
        const uint32_t bit = g.ld16(obj + 0x20);
        const uint32_t word = g.ld32(set + 0x64) + (bit >> 5) * 4;
        g.st32(word, g.ld32(word) | (1u << (bit & 31)));
        setReg64(ctx, 2, set64);
        retVoid(ctx);
        return;
    }
    const uint32_t bit = g.ld16(obj + 0x20);
    if ((g.ld32(g.ld32(set + 0x60) + (bit >> 5) * 4) & (1u << (bit & 31))) != 0)
    {
        setReg64(ctx, 4, set64);
        setReg64(ctx, 5, obj64);
        jal(rdram, ctx, runtime, 0x2AD448u);
    }
    const uint32_t b = g.ld16(obj + 0x20);
    const uint32_t word = g.ld32(set + 0x64) + (b >> 5) * 4;
    g.st32(word, g.ld32(word) & ~(1u << (b & 31)));
    setReg64(ctx, 2, set64);
    retVoid(ctx);
}
} // namespace fn_002ad128

// ===== 0x2AD1F8 SetItemBit (was 002ad1f8_SetItemBit.cpp) =====
// 0x2AD1F8 SetItemBit (obj, item, on): with item's bit (item->+0x20, 16-bit, in the bit array obj->+0x68) set: 0x2B7338(obj->+0,
// id) first. on: 0x2B7160(obj->+0, id, on) and the bit set; else the bit cleared. Returns obj
#include "decomp_d.h"
namespace fn_002ad1f8 {
PS2X_DECOMP(0x2AD1F8, SetItemBit, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1), on = arg(ctx, 2);
    const bool onAll = reg64(ctx, 6) != 0;
    auto word = [&]() { const uint32_t id = g.ld16(item + 0x20); return (id >> 5) * 4 + g.ld32(obj + 0x68); };
    auto bit = [&]() { return 1u << (g.ld16(item + 0x20) & 31); };
    if ((g.ld32(word()) & bit()) != 0)
        jal(rdram, ctx, runtime, 0x2B7338u, {g.ld32(obj), g.ld16(item + 0x20)});
    if (onAll)
    {
        jal(rdram, ctx, runtime, 0x2B7160u, {g.ld32(obj), g.ld16(item + 0x20), on});
        const uint32_t w = word();
        g.st32(w, g.ld32(w) | bit());
    }
    else
    {
        const uint32_t w = word();
        g.st32(w, g.ld32(w) & ~bit());
    }
    ret(ctx, obj);
}
} // namespace fn_002ad1f8

// ===== 0x2AD2E0 IfBitSetCall2B7C48 (was 002ad2e0_IfBitSetCall2B7C48.cpp) =====
// 0x2AD2E0 IfBitSetCall2B7C48 (obj, item, r): if bit item->+0x20 (16-bit) is set in the bit array obj->+0x68:
// 0x2B7C48(obj->+0, that number) and returns r; else 0
#include "decomp_d.h"
namespace fn_002ad2e0 {
PS2X_DECOMP(0x2AD2E0, IfBitSetCall2B7C48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1), r = arg(ctx, 2);
    const uint32_t id = g.ld16(item + 0x20);
    if ((g.ld32((id >> 5) * 4 + g.ld32(obj + 0x68)) & (1u << (id & 31))) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2B7C48u, {g.ld32(obj), g.ld16(item + 0x20)});
    ret(ctx, r);
}
} // namespace fn_002ad2e0

// ===== 0x2AD350 TryAddToSet (was 002ad350_TryAddToSet.cpp) =====
// 0x2AD350 TryAddToSet (set, obj): obj when it is already in its owner's bitmap (+0x24 -> +0x60, bit +0x20); else, when the set has
// room (+0x4C below +0x48) and obj's vtable +0x10 slot accepts, sets the bit in set->+0x60, counts it, clears the warning flag
// gp-0x7624 and returns obj; else sets that flag and returns 0
#include "decomp_d.h"
namespace fn_002ad350 {
PS2X_DECOMP(0x2AD350, TryAddToSet, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 5);
    const uint32_t set = arg(ctx, 0), obj = static_cast<uint32_t>(obj64);
    const uint32_t owner = g.ld32(obj + 0x24);
    if (owner != 0)
    {
        const uint32_t bit = g.ld16(obj + 0x20);
        if ((g.ld32(g.ld32(owner + 0x60) + (bit >> 5) * 4) & (1u << (bit & 31))) != 0)
        {
            setReg64(ctx, 2, obj64);
            retVoid(ctx);
            return;
        }
        setReg(ctx, 5, g.ld32(owner + 0x60)); // left in a1 by the bit test
    }
    if (!(g.ld32(set + 0x4C) < g.ld32(set + 0x48)))
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, obj64);
    jal(rdram, ctx, runtime, g.ld32(g.ld32(obj) + 0x10));
    if (reg64(ctx, 2) == 0)
    {
        if (g.ld32(0x6BB070u - 0x7624u) == 0)
            g.st32(0x6BB070u - 0x7624u, 1);
        ret(ctx, 0);
        return;
    }
    const uint32_t bit = g.ld16(obj + 0x20);
    const uint32_t word = g.ld32(set + 0x60) + (bit >> 5) * 4;
    g.st32(word, g.ld32(word) | (1u << (bit & 31)));
    g.st32(0x6BB070u - 0x7624u, 0);
    g.st32(set + 0x4C, g.ld32(set + 0x4C) + 1);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
} // namespace fn_002ad350

// ===== 0x2AD448 RemoveFromSet (was 002ad448_RemoveFromSet.cpp) =====
// 0x2AD448 RemoveFromSet (set, obj): when obj has an owner (+0x24) whose bitmap (+0x60) has obj's bit (+0x20), calls obj's vtable +0x14
// slot, clears the bit in set's bitmap and drops set's count (+0x4C); returns obj
#include "decomp_d.h"
namespace fn_002ad448 {
PS2X_DECOMP(0x2AD448, RemoveFromSet, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 5);
    const uint32_t set = arg(ctx, 0), obj = static_cast<uint32_t>(obj64);
    const uint32_t owner = g.ld32(obj + 0x24);
    if (owner == 0)
    {
        setReg64(ctx, 2, obj64);
        retVoid(ctx);
        return;
    }
    const uint32_t bit = g.ld16(obj + 0x20);
    if ((g.ld32(g.ld32(owner + 0x60) + (bit >> 5) * 4) & (1u << (bit & 31))) == 0)
    {
        setReg64(ctx, 2, obj64);
        retVoid(ctx);
        return;
    }
    setReg64(ctx, 4, obj64);
    setReg(ctx, 5, g.ld32(owner + 0x60)); // still in a1 from the bit test
    jal(rdram, ctx, runtime, g.ld32(g.ld32(obj) + 0x14));
    const uint32_t b = g.ld16(obj + 0x20);
    const uint32_t word = g.ld32(set + 0x60) + (b >> 5) * 4;
    g.st32(word, g.ld32(word) & ~(1u << (b & 31)));
    g.st32(set + 0x4C, g.ld32(set + 0x4C) - 1);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
} // namespace fn_002ad448

// ===== 0x2AD508 PopFromList28 (was 002ad508_PopFromList28.cpp) =====
// 0x2AD508 PopFromList28(obj): takes the last word off the array at obj+0x28 (count at +0x2C) and returns it; 0 when
// empty (see AppendToList28).
#include "ps2x_decomp.h"
namespace fn_002ad508 {
PS2X_DECOMP(0x2AD508, PopFromList28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld32(obj + 0x2C);
    if (n == 0)
        return ret(ctx, 0);
    const uint32_t arr = g.ld32(obj + 0x28);
    g.st32(obj + 0x2C, n - 1);
    ret(ctx, g.ld32(arr + ((n - 1) << 2)));
}
} // namespace fn_002ad508

// ===== 0x2AD538 AppendToList28 (was 002ad538_AppendToList28.cpp) =====
// 0x2AD538 AppendToList28(obj, value): adds value to the array at obj+0x28 (count at +0x2C); returns obj.
#include "ps2x_decomp.h"
namespace fn_002ad538 {
PS2X_DECOMP(0x2AD538, AppendToList28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 0x2C);
    const uint32_t t2 = g.ld32(obj + 0x28);
    g.st32(t2 + (t1 << 2), value);
    g.st32(obj + 0x2C, t1 + 1);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_002ad538

// ===== 0x2AD560 PopFreeItem (was 002ad560_PopFreeItem.cpp) =====
// 0x2AD560 PopFreeItem(owner): takes the last item of owner's free stack (pointers at owner->+0x38, count +0x3C),
// marks it as owner's (+0 = owner, 16-bit +4 = 0xFFFF) and returns it; 0 if the stack is empty.
#include "ps2x_decomp.h"
namespace fn_002ad560 {
PS2X_DECOMP(0x2AD560, PopFreeItem, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    const uint32_t count = g.ld32(owner + 0x3C);
    if (count == 0)
        return ret(ctx, 0);
    const uint32_t n = count - 1;
    const uint32_t stack = g.ld32(owner + 0x38);
    g.st32(owner + 0x3C, n);
    const uint32_t item = g.ld32(stack + n * 4);
    g.st32(item, owner);
    g.st16(item + 4, 0xFFFF);
    ret(ctx, item);
}
} // namespace fn_002ad560

// ===== 0x2AD5A0 AppendToList38 (was 002ad5a0_AppendToList38.cpp) =====
// 0x2AD5A0 AppendToList38(obj, value): adds value to the array at obj+0x38 (count at +0x3C); returns obj.
#include "ps2x_decomp.h"
namespace fn_002ad5a0 {
PS2X_DECOMP(0x2AD5A0, AppendToList38, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 0x3C);
    const uint32_t t2 = g.ld32(obj + 0x38);
    g.st32(t2 + (t1 << 2), value);
    g.st32(obj + 0x3C, t1 + 1);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_002ad5a0

// ===== 0x2AD5C8 Call2B7CE8Id (was 002ad5c8_Call2B7CE8Id.cpp) =====
// 0x2AD5C8 Call2B7CE8Id (obj, item): returns 0x2B7CE8(obj->+0, item->+0x20 (16-bit))
#include "decomp_d.h"
namespace fn_002ad5c8 {
PS2X_DECOMP(0x2AD5C8, Call2B7CE8Id, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const uint32_t first = g.ld32(obj), id = g.ld16(item + 0x20);
    jal(rdram, ctx, runtime, 0x2B7CE8u, {first, id});
    retVoid(ctx);
}
} // namespace fn_002ad5c8

// ===== 0x2AD5E8 Call2B7D08Self (was 002ad5e8_Call2B7D08Self.cpp) =====
// 0x2AD5E8 Call2B7D08Self (obj): 0x2B7D08(obj->+0); returns obj
#include "decomp_d.h"
namespace fn_002ad5e8 {
PS2X_DECOMP(0x2AD5E8, Call2B7D08Self, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2B7D08u, {g.ld32(obj)});
    ret(ctx, obj);
}
} // namespace fn_002ad5e8

// ===== 0x2AD618 GetField2C_2AD618 (was 002ad618_GetField2C_2AD618.cpp) =====
// 0x2AD618 GetField2C_2AD618(obj): the word at +0x2C of the object.
#include "ps2x_decomp.h"
namespace fn_002ad618 {
PS2X_DECOMP(0x2AD618, GetField2C_2AD618, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x2C));
}
} // namespace fn_002ad618

// ===== 0x2AD620 GetField3C_2AD620 (was 002ad620_GetField3C_2AD620.cpp) =====
// 0x2AD620 GetField3C_2AD620(obj): the word at +0x3C of the object.
#include "ps2x_decomp.h"
namespace fn_002ad620 {
PS2X_DECOMP(0x2AD620, GetField3C_2AD620, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x3C));
}
} // namespace fn_002ad620

// ===== 0x2AD628 CreateObject20 (was 002ad628_CreateObject20.cpp) =====
// 0x2AD628 CreateObject20 (a, b, x f12): allocates 0x20 bytes (alloc hook 0x7310D0, tag 0x30900) and returns
// 0x2AD690(object, a, b, x), unchecked as in the game
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002ad628 {
PS2X_DECOMP(0x2AD628, CreateObject20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const float x = farg(ctx, 0);
    const uint32_t obj = jal(rdram, ctx, runtime, g.ld32(0x7310D0u), {0x20u, 0x30900u});
    ctx->f[12] = x;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2AD690u, {obj, a, b})), retVoid(ctx));
}
} // namespace fn_002ad628

// ===== 0x2AD690 InitMeshWork (was 002ad690_InitMeshWork.cpp) =====
// 0x2AD690 InitMeshWork (out, src, arg, scale f12): sets up a work record for src: +0 = 0x2AD018(src, arg, 0), +4 = 0x2B2A38(out, src,
// scale), +0x10 = src's +0x24 count n with two n-word buffers from the alloc hook at 0x7310D0 (flags 0x30900) at +8 and +0x14
// (+0xC = 0), +0x18 = src's +4 count m with m 8-byte entries from the hook at 0x7310DC (align 8) at +0x1C, all cleared; returns out
#include "decomp_d.h"
namespace fn_002ad690 {
PS2X_DECOMP(0x2AD690, InitMeshWork, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t out64 = reg64(ctx, 4);
    const uint32_t out = static_cast<uint32_t>(out64), src = arg(ctx, 1), extra = arg(ctx, 2);
    const float scale = ctx->f[12];
    g.st32(out, jal(rdram, ctx, runtime, 0x2AD018u, {src, extra, 0}));
    ctx->f[12] = scale;
    const uint32_t props = jal(rdram, ctx, runtime, 0x2B2A38u, {out, src});
    const uint32_t hooks = 0x730FC8u;
    const uint32_t n = g.ld32(src + 0x24);
    g.st32(out + 0xC, 0);
    g.st32(out + 0x10, n);
    g.st32(out + 4, props);
    g.st32(out + 8, jal(rdram, ctx, runtime, g.ld32(hooks + 0x108), {n << 2, 0x30900u}));
    setReg(ctx, 6, g.ld32(hooks + 0x108)); // the game calls through a2 here
    const uint32_t second = jal(rdram, ctx, runtime, g.ld32(hooks + 0x108), {n << 2, 0x30900u});
    const uint32_t m = g.ld32(src + 4);
    g.st32(out + 0x18, m);
    g.st32(out + 0x14, second);
    setReg(ctx, 7, g.ld32(hooks + 0x114)); // and through a3 here
    const uint32_t entries = jal(rdram, ctx, runtime, g.ld32(hooks + 0x114), {m, 8, 0x30900u});
    const uint32_t count = g.ld32(src + 4);
    g.st32(out + 0x1C, entries);
    if (count != 0)
    {
        // the game's loop is unrolled by four: the count's remainder first (one entry when the count is negative), then groups of four
        uint32_t i = 0;
        const uint32_t first = static_cast<int32_t>(count) <= 0 ? 1u : (count & 3);
        for (; i < first; ++i)
        {
            g.st32(entries + i * 8, 0);
            g.st32(entries + i * 8 + 4, 0);
        }
        for (; i < count; i += 4)
            for (uint32_t k = 0; k < 4; ++k)
            {
                g.st32(entries + (i + k) * 8, 0);
                g.st32(entries + (i + k) * 8 + 4, 0);
            }
    }
    setReg64(ctx, 2, out64);
    retVoid(ctx);
}
} // namespace fn_002ad690

// ===== 0x2AD828 DestroyObject2AD828 (was 002ad828_DestroyObject2AD828.cpp) =====
// 0x2AD828 DestroyObject2AD828 (obj): 0x2B2AA8(obj->+4), 0x2AD098(obj->+0), then frees (free hook 0x7310D4, read again before
// each call) obj->+8, obj->+0x14, obj->+0x1C (clearing obj->+0x10 just before that one) and obj itself; returns 1
#include "decomp_d.h"
namespace fn_002ad828 {
PS2X_DECOMP(0x2AD828, DestroyObject2AD828, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kAllocTagged = 0x7310DCu;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2B2AA8u, {g.ld32(obj + 4)});
    jal(rdram, ctx, runtime, 0x2AD098u, {g.ld32(obj)});
    jal(rdram, ctx, runtime, g.ld32(kFreeHook), {g.ld32(obj + 8)});
    jal(rdram, ctx, runtime, g.ld32(kFreeHook), {g.ld32(obj + 0x14)});
    const uint32_t freeFn = g.ld32(kFreeHook), last = g.ld32(obj + 0x1C);
    g.st32(obj + 0x10, 0);
    jal(rdram, ctx, runtime, freeFn, {last});
    jal(rdram, ctx, runtime, g.ld32(kFreeHook), {obj});
    ret(ctx, 1);
}
} // namespace fn_002ad828

// ===== 0x2AD8A0 GetField4_2AD8A0 (was 002ad8a0_GetField4_2AD8A0.cpp) =====
// 0x2AD8A0 GetField4_2AD8A0(obj): the word at +4 of the object.
#include "ps2x_decomp.h"
namespace fn_002ad8a0 {
PS2X_DECOMP(0x2AD8A0, GetField4_2AD8A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 4));
}
} // namespace fn_002ad8a0

// ===== 0x2AD8A8 GetField0 (was 002ad8a8_GetField0.cpp) =====
// 0x2AD8A8 GetField0(obj): the word at +0x0.
#include "ps2x_decomp.h"
namespace fn_002ad8a8 {
PS2X_DECOMP(0x2AD8A8, GetField0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x0));
}
} // namespace fn_002ad8a8

// ===== 0x2AD8B0 TableAdd2AD8B0 (was 002ad8b0_TableAdd2AD8B0.cpp) =====
// 0x2AD8B0 TableAdd2AD8B0 (tab, key, val): i = the first free (0) key slot among the tab->+0xC used ones (keys at tab->+8),
// or that count; full (i == the capacity tab->+0x10): returns 0. i == count grows the count; then keys[i] = key,
// vals[i] (tab->+0x14) = val; returns tab
#include "decomp_d.h"
namespace fn_002ad8b0 {
PS2X_DECOMP(0x2AD8B0, TableAdd2AD8B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tab = arg(ctx, 0), key = arg(ctx, 1), val = arg(ctx, 2);
    const uint32_t n = g.ld32(tab + 0xC);
    uint32_t i = 0;
    if (n != 0)
    {
        uint32_t p = g.ld32(tab + 8);
        while (g.ld32(p) != 0)
        {
            ++i;
            if (i >= n)
                break;
            p += 4;
        }
    }
    if (i == g.ld32(tab + 0x10))
    {
        ret(ctx, 0);
        return;
    }
    if (i == g.ld32(tab + 0xC))
        g.st32(tab + 0xC, i + 1);
    g.st32((i << 2) + g.ld32(tab + 8), key);
    g.st32((i << 2) + g.ld32(tab + 0x14), val);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_002ad8b0

// ===== 0x2AD940 TableRemove2AD940 (was 002ad940_TableRemove2AD940.cpp) =====
// 0x2AD940 TableRemove2AD940 (tab, key): clears the first key slot (tab->+8, tab->+0xC used) equal to key (all 64 bits of the
// register against the sign-extended word); when it was the last used one the count drops to its index. 1 when
// found, else 0
#include "decomp_d.h"
namespace fn_002ad940 {
PS2X_DECOMP(0x2AD940, TableRemove2AD940, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tab = arg(ctx, 0);
    const uint64_t key = reg64(ctx, 5);
    uint32_t n = g.ld32(tab + 0xC);
    if (n == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t p = g.ld32(tab + 8);
    for (uint32_t i = 0;; ++i, p += 4)
    {
        if (sext(g.ld32(p)) == key)
        {
            g.st32(p, 0);
            if (i + 1 == n)
                g.st32(tab + 0xC, i);
            ret(ctx, 1);
            return;
        }
        n = g.ld32(tab + 0xC);
        if (i + 1 >= n)
            break;
    }
    ret(ctx, 0);
}
} // namespace fn_002ad940
