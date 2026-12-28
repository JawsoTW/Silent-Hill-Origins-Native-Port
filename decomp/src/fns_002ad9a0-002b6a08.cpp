// Hand-written game functions 0x2AD9A0 to 0x2B6A08 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x2AD9A0 FindPairValue
//   0x2AD9C8 InitBodyRecord
//   0x2ADD58 SetJointInertia
//   0x2ADF58 PointVelocity
//   0x2AE030 CreateAndInit2AD9C8
//   0x2AE098 Call2AD538Self
//   0x2AE0D0 Return1_2AE0D0
//   0x2AE0E0 SetValueAndInverseC
//   0x2AE128 RefreshMeshNode
//   0x2AE1B8 SetValueAndInverse2C
//   0x2AE1F8 LayoutOffsets6
//   0x2AE2C0 SizeSolverWorkspace
//   0x2AE4B0 SizeSolverMemory
//   0x2AE720 InitWorld_2AE720
//   0x2AEEA8 BuildIslands_2AEEA8
//   0x2AF730 ActivateSetItem
//   0x2AF880 VisitCellEdges
//   0x2AFA18 GenerateSelfContacts
//   0x2AFCD0 SolveAndSleepBlocks_2AFCD0
//   0x2B0168 BuildBlockRows_2B0168
//   0x2B07F0 StepSolver_2B07F0
//   0x2B15A0 SolveIslandGroups
//   0x2B1820 PlaceOnLink
//   0x2B19A8 IsWorldLinkVisible
//   0x2B1B88 StepPhysicsWorld_2B1B88
//   0x2B2808 CheckIslandsAtRest
//   0x2B2A38 CreateObject424
//   0x2B2AA8 DestroyObject2B2AA8
//   0x2B2AF8 SetFloat
//   0x2B2B20 Call2D2BB0IfActive
//   0x2B2B68 UpdateWorldStep
//   0x2B2C20 SetPosition4C
//   0x2B2CA0 InitTransform
//   0x2B2D68 ForwardField0To2A9C38
//   0x2B2D88 SetupBoundSphere
//   0x2B2F18 InitTimer2B2F18
//   0x2B2F98 SetField1C_RetObj
//   0x2B2FA8 SetField20_RetObj
//   0x2B2FB8 SetSizeC
//   0x2B2FE8 SetRect30
//   0x2B3000 SetPair28
//   0x2B3020 RotateDiagonalInertia
//   0x2B3260 RotateColumns
//   0x2B3310 RotateRows
//   0x2B33C0 DiagonalizeSymmetric3_2B33C0
//   0x2B3678 TransformBox
//   0x2B3818 InverseTransformBox
//   0x2B39B8 PolynomialRoots_2B39B8
//   0x2B4030 ComputeMatrixAxes
//   0x2B4168 BoxUnion
//   0x2B41D8 BoxIntersect
//   0x2B4250 BoxesOverlap
//   0x2B42E0 BoxAroundSegment
//   0x2B4390 ExtendBox
//   0x2B4428 MergeSpheres
//   0x2B4588 GrowSphereToPoint
//   0x2B46A8 BoxToSphere
//   0x2B4740 InLimits2B4740
//   0x2B47D0 LargestAxis
//   0x2B4830 NormalizeOrUp
//   0x2B48B8 PerpendicularVector
//   0x2B49A8 CreateBitGrid
//   0x2B4A18 CallFreeHookReturn1
//   0x2B4A40 MemSet2B4A40
//   0x2B4AD0 AllocAligned
//   0x2B4B40 FreeAlignedBlock
//   0x2B4B68 RunSolverRows_2B4B68
//   0x2B51C8 AddJacobianTimesLambda
//   0x2B53E8 ApplySolverImpulses_2B53E8
//   0x2B5C08 GatherMatrixColumns
//   0x2B5D68 LayoutSolverRows_2B5D68
//   0x2B6468 BoxOutsideSegment
//   0x2B65A0 PickChildCell
//   0x2B6850 CreateCellGrid
//   0x2B6A08 FindGridPairs_2B6A08

// ===== 0x2AD9A0 FindPairValue (was 002ad9a0_FindPairValue.cpp) =====
// 0x2AD9A0 FindPairValue (_, key): looks key up in the (key, value) list whose head is at gp-0x7620; returns the value, or 0 for no
// list. Game bug kept: the loop never moves to the next entry, so a first entry with another key spins forever
#include "decomp_d.h"
namespace fn_002ad9a0 {
PS2X_DECOMP(0x2AD9A0, FindPairValue, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 1);
    const uint32_t entry = g.ld32(reg(ctx, 28) - 0x7620);
    uint32_t value = 0;
    while (entry != 0)
    {
        if (g.ld32(entry) == key)
        {
            value = g.ld32(entry + 4);
            break;
        }
    }
    setReg(ctx, 4, value); // a0 holds it too
    ret(ctx, value);
}
} // namespace fn_002ad9a0

// ===== 0x2AD9C8 InitBodyRecord (was 002ad9c8_InitBodyRecord.cpp) =====
// 0x2AD9C8 InitBodyRecord (rec, owner, desc, matrix): sets up body rec (+4 its index in the owner's solver, owner +0x10): from desc (or
// defaults: flags 0, mass and inertia 1.0, damping from 0x4080FC, zero vectors) it fills the flags table (+0x18), mass
// (0x2AE0E0), inertia (0x2AE1B8, or a full one by 0x2ADD58 when desc+0x48 bit 1), dampings (+0x14/+0x18), the axis (+0x50)
// and rec+8; the solver matrix (+0) and quaternion (+0x10) come from matrix (0x293348) or are reset to identity; then
// 0x24BCD0 places it, rec+0x1C = 0x408100's value / the mass entry (+0x20 table +0xC) and both velocity tables (+0x30, +8)
// are zeroed. Returns rec
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002ad9c8 {
PS2X_DECOMP(0x2AD9C8, InitBodyRecord, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t rec = arg(ctx, 0), owner = arg(ctx, 1), desc = arg(ctx, 2), matrix = arg(ctx, 3);
    const uint32_t zero = frame.at(0);
    g.stf(zero, 0.0f);
    g.st32(rec, owner);
    g.stf(zero + 8, 0.0f);
    g.stf(zero + 4, 0.0f);
    const auto solver = [&]() { return g.ld32(g.ld32(rec) + 0x10); };
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t a = g.ldu64(from);
        const uint32_t b = g.ld32(from + 8);
        g.stu64(to, a);
        g.st32(to + 8, b);
    };
    if (desc != 0)
    {
        const uint32_t flagsTable = g.ld32(g.ld32(owner + 0x10) + 0x18);
        g.st32(flagsTable + g.ld32(rec + 4) * 4, g.ld32(desc + 0x48));
        ctx->f[12] = g.ldf(desc + 0x10);
        jal(rdram, ctx, runtime, 0x2AE0E0u, {rec, flagsTable});
        if (g.ld32(desc + 0x48) & 2)
            jal(rdram, ctx, runtime, 0x2ADD58u, {rec, desc + 0x14});
        else
        {
            ctx->f[12] = g.ldf(desc + 0x30);
            jal(rdram, ctx, runtime, 0x2AE1B8u, {rec});
        }
        const float damping = g.ldf(desc + 0x34);
        const uint32_t ownerNow = g.ld32(rec);
        g.stf(rec + 0x14, damping);
        const uint32_t s = g.ld32(ownerNow + 0x10);
        const uint32_t axisAt = g.ld32(s + 0x50) + g.ld32(rec + 4) * 16;
        g.stf(rec + 0x18, g.ldf(desc + 0x38));
        copy12(axisAt, desc + 0x3C);
        copy12(rec + 8, desc + 4);
    }
    else
    {
        const uint32_t flagsTable = g.ld32(g.ld32(owner + 0x10) + 0x18);
        g.st32(flagsTable + g.ld32(rec + 4) * 4, 0);
        ctx->f[12] = 1.0f;
        jal(rdram, ctx, runtime, 0x2AE0E0u, {rec, flagsTable});
        ctx->f[12] = 1.0f;
        jal(rdram, ctx, runtime, 0x2AE1B8u, {rec});
        const uint32_t s = solver(), index = g.ld32(rec + 4);
        const float damping = g.ldf((0x6BB070u - 0x7F04u));
        const uint32_t axisAt = g.ld32(s + 0x50) + index * 16;
        g.stf(rec + 0x18, damping);
        g.stf(rec + 0x14, damping);
        copy12(axisAt, zero);
        copy12(rec + 8, zero);
    }
    if (matrix != 0)
    {
        const uint32_t m = g.ld32(solver()) + g.ld32(rec + 4) * 64;
        for (uint32_t o = 0; o < 0x40; o += 0x10)
        {
            const uint64_t lo = g.ldu64((matrix + o) & ~15u), hi = g.ldu64(((matrix + o) & ~15u) + 8);
            g.stu64((m + o) & ~15u, lo);
            g.stu64(((m + o) & ~15u) + 8, hi);
        }
        const uint32_t s = solver(), index = g.ld32(rec + 4);
        jal(rdram, ctx, runtime, 0x293348u, {g.ld32(s + 0x10) + index * 16, g.ld32(s) + index * 64, s, index * 64});
    }
    else
    {
        const uint32_t s = solver();
        const uint32_t m = g.ld32(s) + g.ld32(rec + 4) * 64;
        const uint32_t flags = g.ld32(m + 0xC) | 0x20003;
        g.stf(m + 0x28, 1.0f);
        g.stf(m + 0x14, 1.0f);
        g.st32(m + 0xC, flags);
        g.stf(m + 0, 1.0f);
        for (uint32_t at : {0x10u, 8u, 4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u, 0x30u})
            g.stf(m + at, 0.0f);
        const uint32_t q = g.ld32(s + 0x10) + g.ld32(rec + 4) * 16;
        g.stf(q + 0xC, 1.0f);
        g.stf(q + 8, 0.0f);
        g.stf(q + 0, 0.0f);
        g.stf(q + 4, 0.0f);
    }
    jal(rdram, ctx, runtime, 0x24BCD0u, {g.ld32(solver()) + g.ld32(rec + 4) * 64, rec + 8, 1});
    const uint32_t index = g.ld32(rec + 4), s = solver();
    const uint32_t massTable = g.ld32(s + 0x20), velTable = g.ld32(s + 0x30);
    ctx->f[0] = g.ldf(massTable + index * 0x30 + 0xC);
    g.stf(rec + 0x1C, div_s(g.ldf((0x6BB070u - 0x7F00u)), ctx->f[0]));
    copy12(velTable + index * 32, zero);
    const auto at = [&](uint32_t table, uint32_t extra) { return g.ld32(g.ld32(g.ld32(rec) + 0x10) + table) + g.ld32(rec + 4) * 32 + extra; };
    copy12(at(0x30, 0x10), zero);
    copy12(at(8, 0), zero);
    copy12(at(8, 0x10), zero);
    ret(ctx, rec);
}
} // namespace fn_002ad9c8

// ===== 0x2ADD58 SetJointInertia (was 002add58_SetJointInertia.cpp) =====
// 0x2ADD58 SetJointInertia (joint, src): unless a component of src's diagonal (+0, +4, +8) is 0 (returns 0): builds the 3x3 matrix of src's
// rotation (+0xC, 16 bytes; 0x2B3020 (out, values)) and the one of the inverse square roots of the diagonal and its rotation,
// and copies their rows (12 bytes at +0 / +0x10 / +0x20) into entry joint +4 (48 bytes each) of the joint owner's tables at
// +0x20 and +0x28 ([joint +0] +0x10). Returns joint
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002add58 {
PS2X_DECOMP(0x2ADD58, SetJointInertia, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t sp = frame.at(0);
    const uint64_t joint64 = reg64(ctx, 4);
    const uint32_t joint = static_cast<uint32_t>(joint64), src = arg(ctx, 1);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    if (eq_s(ld(src), 0.0f) || eq_s(ld(src + 4), 0.0f) || eq_s(ld(src + 8), 0.0f))
    {
        ctx->f[0] = 0.0f;
        ret(ctx, 0);
        return;
    }
    const float one = 1.0f;
    for (uint32_t i = 0; i < 12; i += 4)
        st(sp + 0x60 + i, rsqrt_s(one, ld(src + i)));
    g.stu64(sp + 0x6C, g.ldu64(src + 0xC));
    g.stu64(sp + 0x74, g.ldu64(src + 0x14));
    jal(rdram, ctx, runtime, 0x2B3020u, {sp, src});
    jal(rdram, ctx, runtime, 0x2B3020u, {sp + 0x30, sp + 0x60});
    const auto row = [&](uint32_t table, uint32_t at, uint32_t from) {
        const uint32_t to = g.ld32(g.ld32(g.ld32(joint) + 0x10) + table) + g.ld32(joint + 4) * 0x30 + at;
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };
    for (uint32_t r = 0; r < 3; ++r)
        row(0x20, r * 0x10, sp + r * 0xC);
    for (uint32_t r = 0; r < 3; ++r)
        row(0x28, r * 0x10, sp + 0x30 + r * 0xC);
    setReg64(ctx, 2, joint64);
    retVoid(ctx);
}
} // namespace fn_002add58

// ===== 0x2ADF58 PointVelocity (was 002adf58_PointVelocity.cpp) =====
// 0x2ADF58 PointVelocity (body, point, out): velocity of a point on a rigid body: part = body->+4, model = body->+0->+0x10;
// c = point - center (model->+0 + part*64 + 0x30, kept in the stack frame), state = model->+8 + part*32 holding
// linear velocity v (+0) and spin w (+0x10). out = v + w x c (out stored field by field). Returns out, f0 = out.z
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002adf58 {
PS2X_DECOMP(0x2ADF58, PointVelocity, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t body = arg(ctx, 0), point = arg(ctx, 1), out = arg(ctx, 2);
    const uint32_t model = g.ld32(g.ld32(body) + 0x10);
    const uint32_t part = g.ld32(body + 4);
    const uint32_t center = (part << 6) + g.ld32(model) + 0x30;
    const Frame frame(ctx, 0x20);
    const float cx = sub_s(g.ldf(point), g.ldf(center));
    g.stf(frame.at(0x10), cx);
    const float cy = sub_s(g.ldf(point + 4), g.ldf(center + 4));
    g.stf(frame.at(0x14), cy);
    const float cz = sub_s(g.ldf(point + 8), g.ldf(center + 8));
    g.stf(frame.at(0x18), cz);
    const uint32_t state = (part << 5) + g.ld32(model + 8);
    const uint32_t spin = state + 0x10;
    const float rx = sub_s(mul_s(g.ldf(spin + 4), cz), mul_s(g.ldf(spin + 8), cy));
    g.stf(frame.at(0x0), rx);
    const float ry = sub_s(mul_s(g.ldf(spin + 8), cx), mul_s(g.ldf(spin), cz));
    g.stf(frame.at(0x4), ry);
    const float rz = sub_s(mul_s(g.ldf(spin), cy), mul_s(g.ldf(spin + 4), cx));
    g.stf(frame.at(0x8), rz);
    g.stf(out, add_s(g.ldf(state), rx));
    g.stf(out + 4, add_s(g.ldf(state + 4), ry));
    ctx->f[0] = add_s(g.ldf(state + 8), rz);
    g.stf(out + 8, ctx->f[0]);
    ret(ctx, out);
}
} // namespace fn_002adf58

// ===== 0x2AE030 CreateAndInit2AD9C8 (was 002ae030_CreateAndInit2AD9C8.cpp) =====
// 0x2AE030 CreateAndInit2AD9C8 (a, b, c): p = 0x2AD508(a, b, c); when it worked, 0x2AD9C8(p, a, b, c); returns p
#include "decomp_d.h"
namespace fn_002ae030 {
PS2X_DECOMP(0x2AE030, CreateAndInit2AD9C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2);
    const uint32_t p = jal(rdram, ctx, runtime, 0x2AD508u);
    const uint64_t p64 = reg64(ctx, 2);
    if (p64 != 0)
        jal(rdram, ctx, runtime, 0x2AD9C8u, {p, a, b, c});
    setReg64(ctx, 2, p64);
    retVoid(ctx);
}
} // namespace fn_002ae030

// ===== 0x2AE098 Call2AD538Self (was 002ae098_Call2AD538Self.cpp) =====
// 0x2AE098 Call2AD538Self (obj): 0x2AE0D0() (returns 1, result unused), then 0x2AD538(obj->+0, obj); returns 1
#include "decomp_d.h"
namespace fn_002ae098 {
PS2X_DECOMP(0x2AE098, Call2AD538Self, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2AE0D0u);
    jal(rdram, ctx, runtime, 0x2AD538u, {g.ld32(obj), obj});
    ret(ctx, 1);
}
} // namespace fn_002ae098

// ===== 0x2AE0D0 Return1_2AE0D0 (was 002ae0d0_Return1_2AE0D0.cpp) =====
// 0x2AE0D0 Return1_2AE0D0 (): returns 1
#include "decomp_d.h"
namespace fn_002ae0d0 {
PS2X_DECOMP(0x2AE0D0, Return1_2AE0D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 1);
}
} // namespace fn_002ae0d0

// ===== 0x2AE0E0 SetValueAndInverseC (was 002ae0e0_SetValueAndInverseC.cpp) =====
// 0x2AE0E0 SetValueAndInverseC (ref, value f12): ref = {model, index}; in the model's part (model->+0x10) the 0x30-byte entry
// `index` of the table at +0x20 gets value at +0xC, and the same entry of the table at +0x28 gets 1 / sqrt(value)
// (rsqrt.s). Returns ref, f0 = the inverse
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002ae0e0 {
PS2X_DECOMP(0x2AE0E0, SetValueAndInverseC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ref = arg(ctx, 0);
    const float value = farg(ctx, 0);
    const uint32_t part = g.ld32(g.ld32(ref) + 0x10);
    const uint32_t entry = g.ld32(ref + 4) * 0x30u;
    g.stf(entry + g.ld32(part + 0x20) + 0xC, value);
    const float inverse = rsqrt_s(fbits(0x3F800000u), value);
    ctx->f[0] = inverse;
    g.stf(entry + g.ld32(part + 0x28) + 0xC, inverse);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_002ae0e0

// ===== 0x2AE128 RefreshMeshNode (was 002ae128_RefreshMeshNode.cpp) =====
// 0x2AE128 RefreshMeshNode (n): with the mesh m = n->+0->+0x10 and i = n->+4: 0x24BE90(&m->+0[i] (64-byte matrices), a1, 0),
// 0x24BCD0(&m->+0[i], n + 8, 1), then 0x293348(&m->+0x10[i] (16-byte entries), &m->+0[i], m, i * 64); returns n
#include "decomp_d.h"
namespace fn_002ae128 {
PS2X_DECOMP(0x2AE128, RefreshMeshNode, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t n64 = reg64(ctx, 4);
    const uint32_t n = static_cast<uint32_t>(n64);
    uint32_t m = g.ld32(g.ld32(n) + 0x10);
    setReg(ctx, 6, 0);
    jal(rdram, ctx, runtime, 0x24BE90u, {g.ld32(m) + (g.ld32(n + 4) << 6)});
    m = g.ld32(g.ld32(n) + 0x10);
    jal(rdram, ctx, runtime, 0x24BCD0u, {g.ld32(m) + (g.ld32(n + 4) << 6), n + 8, 1u});
    m = g.ld32(g.ld32(n) + 0x10);
    const uint32_t i = g.ld32(n + 4);
    jal(rdram, ctx, runtime, 0x293348u, {g.ld32(m + 0x10) + (i << 4), g.ld32(m) + (i << 6), m, i << 6});
    setReg64(ctx, 2, n64);
    retVoid(ctx);
}
} // namespace fn_002ae128

// ===== 0x2AE1B8 SetValueAndInverse2C (was 002ae1b8_SetValueAndInverse2C.cpp) =====
// 0x2AE1B8 SetValueAndInverse2C (ref, value f12): ref = {model, index}; in the model's part (model->+0x10) the 0x30-byte entry
// `index` of the table at +0x20 gets value at +0x2C, and the same entry of the table at +0x28 gets 1 / sqrt(value)
// (rsqrt.s). Returns ref, f0 = the inverse
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002ae1b8 {
PS2X_DECOMP(0x2AE1B8, SetValueAndInverse2C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ref = arg(ctx, 0);
    const float value = farg(ctx, 0);
    const uint32_t part = g.ld32(g.ld32(ref) + 0x10);
    const uint32_t entry = g.ld32(ref + 4) * 0x30u;
    g.stf(entry + g.ld32(part + 0x20) + 0x2C, value);
    const float inverse = rsqrt_s(fbits(0x3F800000u), value);
    ctx->f[0] = inverse;
    g.stf(entry + g.ld32(part + 0x28) + 0x2C, inverse);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_002ae1b8

// ===== 0x2AE1F8 LayoutOffsets6 (was 002ae1f8_LayoutOffsets6.cpp) =====
// 0x2AE1F8 LayoutOffsets6(heap, out, desc): with n = desc->+0x3C + 1, lays out six parts one after another from
// heap->+8 (each start rounded up to 16): out+0x10 = start, +0x14 after n words, +0x18 after n 12-byte, +0x1C
// after n 16-byte, +0x20 after n 32-byte records, +0x24 after n words; heap->+8 = the end after desc->+8 halfwords.
// Returns out->+0x14.
#include "ps2x_decomp.h"
namespace fn_002ae1f8 {
PS2X_DECOMP(0x2AE1F8, LayoutOffsets6, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t heap = arg(ctx, 0), out = arg(ctx, 1), desc = arg(ctx, 2);
    auto up16 = [](uint32_t v) { return (v + 0xF) & ~0xFu; };
    const uint32_t start = up16(g.ld32(heap + 8));
    const uint32_t n = g.ld32(desc + 0x3C) + 1;
    const uint32_t h = g.ld32(desc + 8);
    const uint32_t p1 = up16(up16(start + (n << 2))); // rounded twice, as the original
    g.st32(out + 0x10, start);
    g.st32(out + 0x14, p1);
    const uint32_t p2 = up16(up16(n * 0xCu + p1));
    g.st32(out + 0x18, p2);
    const uint32_t p3 = up16(up16(p2 + (n << 4)));
    g.st32(out + 0x1C, p3);
    const uint32_t p4 = up16(up16(p3 + (n << 5)));
    g.st32(out + 0x20, p4);
    const uint32_t p5 = up16(up16(p4 + (n << 2)));
    g.st32(out + 0x24, p5);
    g.st32(heap + 8, up16(p5 + (h << 1)));
    ret(ctx, p1);
}
} // namespace fn_002ae1f8

// ===== 0x2AE2C0 SizeSolverWorkspace (was 002ae2c0_SizeSolverWorkspace.cpp) =====
// 0x2AE2C0 SizeSolverWorkspace (solver): works out the solver's work-space sizes and returns the largest one a step needs. Flag bit 1: +0x60 =
// 0x2C4938's size. +0x50 = 0x2C5130, +0x64 = 0x2C0328, +0x5C = the body arrays for +0x3C + 1 bodies (4, 12, 16, 32 and
// 4 bytes each, plus 2 per +8 constraint, each 16-byte aligned); bits 8 / 2 / 4 say which of those are needed together.
// +0x44 = 0x2C0748, +0x48 = 0x2C0368, +0x54 / +0x58 = arrays for +0x20 contacts (20 and 64 bytes each); bits 0x10 / 0x20
// / 0x40 likewise
#include "decomp_d.h"
namespace fn_002ae2c0 {
PS2X_DECOMP(0x2AE2C0, SizeSolverWorkspace, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(s64);
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    uint64_t need = 0;
    const auto atLeast = [&](uint32_t v) { if (need < sx(v)) need = sx(v); };
    if (g.ld32(s) & 1)
    {
        jal(rdram, ctx, runtime, 0x2C4938u);
        g.st32(s + 0x60, static_cast<uint32_t>(reg64(ctx, 2)));
        if (need < reg64(ctx, 2))
            need = reg64(ctx, 2);
    }
    setReg64(ctx, 4, s64);
    g.st32(s + 0x50, jal(rdram, ctx, runtime, 0x2C5130u));
    setReg64(ctx, 4, s64);
    const uint32_t solve = jal(rdram, ctx, runtime, 0x2C0328u);
    const auto align = [](uint32_t v) { return (v + 15) & ~15u; };
    const uint32_t bodies = g.ld32(s + 0x3C) + 1;
    const uint32_t words = align(bodies * 4);
    const uint32_t arrays = words + align(bodies * 12) + align(bodies * 16) + align(bodies * 32) + words + align(g.ld32(s + 8) * 2);
    uint32_t flags = g.ld32(s);
    g.st32(s + 0x64, solve);
    g.st32(s + 0x5C, arrays);
    if (flags & 8)
    {
        uint32_t total = g.ld32(s + 0x50);
        if (flags & 2)
            total += solve;
        if (flags & 4)
            total += arrays;
        atLeast(total);
    }
    else if (flags & 2)
        atLeast(flags & 4 ? arrays + solve : solve);
    else if (flags & 4)
        atLeast(arrays);
    setReg64(ctx, 4, s64);
    g.st32(s + 0x44, jal(rdram, ctx, runtime, 0x2C0748u));
    setReg64(ctx, 4, s64);
    const uint32_t contactSolve = jal(rdram, ctx, runtime, 0x2C0368u);
    const uint32_t contacts = g.ld32(s + 0x20);
    flags = g.ld32(s);
    const uint32_t lists = contacts * 16 + align(contacts * 4), records = align(contacts * 64);
    g.st32(s + 0x48, contactSolve);
    g.st32(s + 0x58, records);
    g.st32(s + 0x54, lists);
    if (flags & 0x10)
    {
        uint32_t total = g.ld32(s + 0x44) + contactSolve;
        if (flags & 0x20)
            total += lists;
        if (flags & 0x40)
            total += records;
        atLeast(total);
    }
    else if (flags & 0x20)
        atLeast(flags & 0x40 ? records + lists : lists);
    else if (flags & 0x40)
        atLeast(records);
    setReg64(ctx, 2, need);
    retVoid(ctx);
}
} // namespace fn_002ae2c0

// ===== 0x2AE4B0 SizeSolverMemory (was 002ae4b0_SizeSolverMemory.cpp) =====
// 0x2AE4B0 SizeSolverMemory (solver): adds up the bytes the physics solver needs: the workspace (0x2AE2C0) plus every array, each rounded up to
// 16 and stored in its own size field (+0x40 bodies*4, +0x6C joints*0x14, +0x68, +0x4C, +0x70, +0x78, +0x5C, +0x58 from
// the counts at +8/+0xC/+0x10/+0x1C/+0x20/+0x3C) and the parts sized by their own functions (+0x64, +0x74, +0x50, +0x60,
// +0x44/+0x48). Flags at +0 bits 1/2/3/4/5/6 skip parts. Returns the total
#include "decomp_d.h"
namespace fn_002ae4b0 {
PS2X_DECOMP(0x2AE4B0, SizeSolverMemory, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t s = arg(ctx, 0);
    const auto align16 = [](uint32_t n) { return (n + 15) & 0xFFFFFFF0u; };
    uint32_t total = jal(rdram, ctx, runtime, 0x2AE2C0u);
    const uint32_t bodies = align16(g.ld32(s + 0x10) * 4), joints = align16(g.ld32(s + 0x1C) * 0x14);
    const uint32_t flags0 = g.ld32(s);
    g.st32(s + 0x40, bodies);
    total += bodies + joints;
    g.st32(s + 0x6C, joints);
    if ((flags0 & 2) == 0)
    {
        const uint32_t n = jal(rdram, ctx, runtime, 0x2C0328u, {s, 0});
        g.st32(s + 0x64, n);
        total += n;
    }
    const uint32_t nBodies = g.ld32(s + 0x10), nC = g.ld32(s + 0xC), nShapes = g.ld32(s + 0x20);
    const uint32_t bodyArrays = align16(nBodies * 4) + align16(nC * 4) + align16(nBodies * 0x28);
    const uint32_t shapeRecords = align16(nShapes * 0xE0);
    const uint32_t flags1 = g.ld32(s);
    total += bodyArrays;
    g.st32(s + 0x68, bodyArrays);
    total += shapeRecords;
    g.st32(s + 0x4C, shapeRecords);
    if ((flags1 & 0x20) == 0)
    {
        const uint32_t n = align16(nShapes * 16) + align16(nShapes * 4);
        g.st32(s + 0x54, n);
        total += n;
    }
    const uint32_t cWords = align16(g.ld32(s + 0xC) * 4);
    total += cWords;
    g.st32(s + 0x70, cWords);
    setReg(ctx, 5, shapeRecords); // a1 / a2 still hold these
    setReg(ctx, 6, nShapes);
    uint32_t n = jal(rdram, ctx, runtime, 0x2D5570u, {g.ld32(s + 0x20)});
    const uint32_t flags2 = g.ld32(s);
    total += n;
    g.st32(s + 0x74, n);
    if ((flags2 & 8) == 0)
    {
        n = jal(rdram, ctx, runtime, 0x2C5130u, {s});
        g.st32(s + 0x50, n);
        total += n;
    }
    const uint32_t links = align16(g.ld32(s + 0x20) * 0x14);
    const uint32_t flags3 = g.ld32(s);
    total += links;
    g.st32(s + 0x78, links);
    if ((flags3 & 4) == 0)
    {
        const uint32_t m = g.ld32(s + 0x3C) + 1, n8 = g.ld32(s + 8);
        const uint32_t words = align16(m * 4), quads = align16(m * 16);
        const uint32_t v = words + align16(m * 12) + quads + align16(m * 32) + words + align16(n8 * 2);
        setReg(ctx, 5, quads);
        setReg(ctx, 6, words);
        g.st32(s + 0x5C, v);
        total += v;
    }
    if ((g.ld32(s) & 1) == 0)
    {
        n = jal(rdram, ctx, runtime, 0x2C4938u, {s});
        g.st32(s + 0x60, n);
        total += n;
    }
    if ((g.ld32(s) & 0x10) == 0)
    {
        g.st32(s + 0x44, jal(rdram, ctx, runtime, 0x2C0748u, {s}));
        n = jal(rdram, ctx, runtime, 0x2C0368u, {s});
        const uint32_t a = g.ld32(s + 0x44);
        g.st32(s + 0x48, n);
        total += a + n;
    }
    if ((g.ld32(s) & 0x40) == 0)
    {
        const uint32_t v = align16(g.ld32(s + 0x20) * 64);
        g.st32(s + 0x58, v);
        total += v;
    }
    ret(ctx, total);
}
} // namespace fn_002ae4b0

// ===== 0x2AE720 InitWorld_2AE720 (was 002ae720_InitWorld_2AE720.cpp) =====
// 0x2AE720 InitWorld_2AE720(world, owner, desc, f12 scale): sets up a physics world in place. desc +0 holds flags;
// its counts size the tables. Two arenas live in the world: +0x40C the "scratch" one (base +0x40C, top +0x414) and
// +0x418 the main one (base +0x418, top +0x420), each with memory from AllocAligned_2B4AD0(size, 16, 0x30900) sized
// by SizeScratch_2AE2C0 / SizeTotal_2AE4B0. Most tables come from the main arena; a flag picks the scratch arena for
// one table and starts it over from its base:
//   flag 8    the broadphase (2C49B0) and, with flag 2 or 4, the tables after them keep using it,
//   flag 2    the 0x14-byte contacts unless flag 8,  flag 4  the 0x28-byte bodies' solver data unless 2 or 8,
//   flag 1    the islands (2C48B0),  flag 0x20  the joints' lists,  flag 0x10  the solver (2C0880) unless 0x20,
//   flag 0x40 the 0x40-byte joint rows unless 0x10 or 0x20.
// Every table is 16-aligned and cleared (MemSet_2B4A40). Constants come from gp -0x7EFC .. -0x7EE8 (+0xC is
// scale * [gp-0x7EFC], +0x14 2 * scale). It ends with three function pointers (+0x404, +0xF4, +0xF8) and returns
// the world. Register writes before each call are kept as the game does them (the kit's fakes hash them).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_002ae720 {
PS2X_DECOMP(0x2AE720, InitWorld_2AE720, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    enum { V0 = 2, V1 = 3, A0 = 4, A1 = 5, A2 = 6, A3 = 7, T0 = 8, T1 = 9, T2 = 10, T3 = 11 };
    const auto R = [&](int r, uint32_t v) { setReg(ctx, r, v); };
    const auto rr = [&](int r) { return reg(ctx, r); };
    const uint32_t world = arg(ctx, 0), owner = arg(ctx, 1), desc = arg(ctx, 2);
    const float scale = ctx->f[12];
    const Frame frame(ctx, 0x90);
    const uint32_t scratch = world + 0x40Cu, mainArena = world + 0x418u;
    const auto d = [&](uint32_t off) { return g.ld32(desc + off); };
    const auto align16 = [](uint32_t x) { return (x + 0xFu) & 0xFFFFFFF0u; };
    const auto mult = [&](uint32_t a, uint32_t b) { // mult: lo / hi, the low word returned
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto memset0 = [&](uint32_t at, uint32_t bytes) { // MemSet_2B4A40(at, 0, bytes)
        R(A0, at);
        R(A1, 0u);
        R(A2, bytes);
        call(rdram, ctx, runtime, 0x2B4A40u, {});
    };
    const auto restartScratch = [&] { // the scratch arena starts over from its base
        R(V0, g.ld32(scratch));
        g.st32(scratch + 8u, g.ld32(scratch));
    };

    // the two arenas
    R(V0, d(0));
    g.st32(world + 0x6Cu, d(0));
    call(rdram, ctx, runtime, 0x2AE2C0u, {desc}); // SizeScratch
    const uint32_t scratchSize = rr(V0);
    g.st32(world + 0x410u, scratchSize);
    call(rdram, ctx, runtime, 0x2B4AD0u, {scratchSize, 0x10u, 0x30900u}); // AllocAligned
    g.st32(world + 0x414u, rr(V0));
    g.st32(world + 0x40Cu, rr(V0));
    call(rdram, ctx, runtime, 0x2AE4B0u, {desc}); // SizeTotal
    const uint32_t mainSize = rr(V0) - g.ld32(world + 0x410u);
    g.st32(world + 0x41Cu, mainSize);
    call(rdram, ctx, runtime, 0x2B4AD0u, {mainSize, 0x10u, 0x30900u});
    g.st32(world + 0x420u, rr(V0));
    g.st32(world + 0x418u, rr(V0));
    call(rdram, ctx, runtime, 0x2C0EB0u, {});
    const uint32_t clock = rr(V0);

    // the settings
    // PS2RECOMP-QUIRK: mul.s / add.s go through the PS2 float helpers
    const float scaled = mul_s(scale, g.ldf(rr(28) - 0x7EFCu));
    const float twice = add_s(scale, scale);
    const float k6 = g.ldf(rr(28) - 0x7EF8u), k5 = g.ldf(rr(28) - 0x7EF4u), k2 = g.ldf(rr(28) - 0x7EF0u);
    const float k3 = g.ldf(rr(28) - 0x7EECu), k4 = g.ldf(rr(28) - 0x7EE8u);
    ctx->f[0] = 0.0f;
    ctx->f[1] = scaled;
    ctx->f[2] = k2;
    ctx->f[3] = k3;
    ctx->f[4] = k4;
    ctx->f[5] = k5;
    ctx->f[6] = k6;
    g.st32(world + 4u, 100u);
    g.st32(world + 0x20u, d(0x3C));
    g.st32(world + 8u, 300u);
    g.st32(world + 0x48u, 0xA0u);
    g.st32(world + 0x44u, 0xA0u);
    g.stf(world + 0x50u, 0.0f);
    g.stf(world + 0x54u, 0.0f);
    g.st32(world + 0x70u, owner);
    g.st32(world + 0x58u, clock);
    g.stf(world + 0x4Cu, 0.0f);
    g.stf(world + 0xCu, scaled);
    g.stf(world + 0x10u, k2);
    g.stf(world + 0x18u, k3);
    g.stf(world + 0x24u, k6);
    g.stf(world + 0x28u, k4);
    g.stf(world + 0x60u, k5);
    g.st32(world + 0x68u, 1u);
    g.stf(world + 0x1Cu, k6);
    g.stf(world + 0x5Cu, k5);
    g.stf(world + 0x14u, twice);

    // per-body words (+0x74), the 0x14-byte records (+0x80, count +0x88), the pair words (+0xB4, count +0xBC)
    uint32_t at = align16(g.ld32(mainArena + 8u));
    R(V1, at);
    g.st32(mainArena + 8u, at);
    g.st32(world + 0x74u, at);
    R(A3, world + 0x4Cu);
    R(T0, 1u);
    memset0(at, d(0x10) << 2);
    g.st32(world + 0x78u, 0u);
    g.st32(world + 0x7Cu, d(0x10));
    at = align16(align16(g.ld32(mainArena + 8u) + (d(0x10) << 2)));
    R(V1, d(0x10));
    g.st32(mainArena + 8u, at);
    g.st32(world + 0x80u, at);
    memset0(at, mult(d(0x1C), 0x14u));
    {
        const uint32_t n = d(0x1C);
        R(V1, n);
        const uint32_t bytes = mult(n, 0x14u);
        g.st32(world + 0x88u, n);
        g.st32(world + 0x84u, 0u);
        at = align16(align16(g.ld32(mainArena + 8u) + bytes));
        g.st32(mainArena + 8u, at);
        g.st32(world + 0xB4u, at);
        memset0(at, d(0xC) << 2);
    }
    {
        const uint32_t n = d(0xC);
        g.st32(world + 0xBCu, n);
        g.st32(world + 0xB8u, 0u);
        R(V1, n << 2);
        at = align16(g.ld32(mainArena + 8u) + (n << 2));
        R(V0, at);
        g.st32(mainArena + 8u, at);
        call(rdram, ctx, runtime, 0x2D4F20u, {mainArena, d(0x20)}); // the shape table
        g.st32(world + 0xC0u, rr(V0));
    }

    // the broadphase
    uint32_t arena = mainArena;
    R(V1, d(0) & 8u);
    if (d(0) & 8u)
    {
        arena = scratch;
        restartScratch();
    }
    call(rdram, ctx, runtime, 0x2C49B0u, {arena, world + 0x37Cu, world, desc});

    // the contacts (0x14 bytes each)
    arena = mainArena;
    {
        const uint32_t n = d(0x20);
        g.st32(world + 0x3E8u, n);
        const uint32_t list = align16(g.ld32(mainArena + 8u));
        R(V1, list);
        const uint32_t flags = d(0);
        R(A1, flags);
        R(A0, flags & 2u);
        g.st32(world + 0x3E0u, list);
        const uint32_t bytes = mult(d(0x20), 0x14u);
        R(A2, bytes);
        g.st32(world + 0x3E4u, 0u);
        R(V0, align16(bytes + list));
        g.st32(mainArena + 8u, align16(bytes + list));
        if (flags & 2u)
        {
            R(V0, flags & 8u);
            arena = scratch;
            if (!(flags & 8u))
                restartScratch();
        }
    }

    // the bodies' solver data: +0xD8 (0x40 bytes), +0xDC (0x28 bytes each but the last), +0xE0 count, then (main
    // arena) +0xCC / +0xD0 word tables and +0xD4 the 0x28-byte records
    {
        const uint32_t base = align16(g.ld32(arena + 8u));
        R(A2, base);
        const uint32_t rows = mult(d(0x10) - 1u, 0x28u);
        R(A0, rows);
        const uint32_t count = d(8);
        R(A3, count);
        g.st32(world + 0xD8u, base);
        g.st32(world + 0xE0u, count);
        const uint32_t second = align16(align16(align16((base + 0x3Fu) & 0xFFFFFFF0u) + rows)); // after the 0x40-byte block
        R(V0, second);
        const uint32_t end = align16(second + (count << 4));
        R(V1, end);
        g.st32(world + 0xDCu, second);
        g.st32(arena + 8u, end);
    }
    arena = mainArena;
    at = align16(g.ld32(mainArena + 8u));
    g.st32(mainArena + 8u, at);
    g.st32(world + 0xCCu, at);
    memset0(at, d(0x10) << 2);
    R(V1, d(0x10) << 2);
    at = align16(align16(g.ld32(mainArena + 8u) + (d(0x10) << 2)));
    g.st32(mainArena + 8u, at);
    g.st32(world + 0xD0u, at);
    memset0(at, d(0xC) << 2);
    R(V1, d(0xC) << 2);
    at = align16(align16(g.ld32(mainArena + 8u) + (d(0xC) << 2)));
    g.st32(mainArena + 8u, at);
    g.st32(world + 0xD4u, at);
    memset0(at, mult(d(0x10), 0x28u));
    {
        const uint32_t n = d(0x10);
        R(V1, n);
        const uint32_t bytes = mult(n, 0x28u);
        const uint32_t flags = d(0);
        R(A1, flags);
        R(A0, flags & 4u);
        g.st32(world + 0xC4u, n);
        g.st32(world + 0xC8u, 0u);
        R(V0, align16(g.ld32(mainArena + 8u) + bytes));
        g.st32(mainArena + 8u, align16(g.ld32(mainArena + 8u) + bytes));
        if (flags & 4u)
        {
            R(V0, flags & 0xAu);
            arena = scratch;
            if (!(flags & 0xAu))
                restartScratch();
        }
    }
    call(rdram, ctx, runtime, 0x2AE1F8u, {arena, world + 0x1Cu, desc});

    // the islands
    R(V0, d(0) & 1u);
    if (d(0) & 1u)
    {
        arena = scratch;
        restartScratch();
    }
    else
        arena = mainArena;
    R(A2, d(8));
    R(A3, d(0xC));
    R(T0, d(0x14));
    call(rdram, ctx, runtime, 0x2C48B0u, {arena, world + 0xE4u});

    // the joints: +0x8C (0xE0 bytes each), then the lists +0x9C / +0xA8 (words, 16 bytes each)
    arena = mainArena;
    at = align16(g.ld32(mainArena + 8u));
    g.st32(mainArena + 8u, at);
    g.st32(world + 0x8Cu, at);
    memset0(at, mult(d(0x20), 0xE0u));
    {
        const uint32_t n = d(0x20);
        const uint32_t bytes = mult(n, 0xE0u);
        g.st32(world + 0x94u, n);
        R(V1, d(0) & 0x20u);
        g.st32(world + 0x90u, 0u);
        R(V0, align16(g.ld32(mainArena + 8u) + bytes));
        g.st32(mainArena + 8u, align16(g.ld32(mainArena + 8u) + bytes));
        if (d(0) & 0x20u)
        {
            restartScratch();
            arena = scratch;
        }
    }
    at = align16(g.ld32(arena + 8u));
    g.st32(arena + 8u, at);
    g.st32(world + 0x9Cu, at);
    memset0(at, d(0x20) << 2);
    {
        const uint32_t n = d(0x20);
        R(V1, n << 2);
        g.st32(world + 0xA4u, n);
        g.st32(world + 0xA0u, 0u);
        at = align16(align16(g.ld32(arena + 8u) + (n << 2)));
        g.st32(arena + 8u, at);
        g.st32(world + 0xA8u, at);
        memset0(at, d(0x20) << 4);
    }
    {
        const uint32_t n = d(0x20);
        const uint32_t flags = d(0);
        R(A0, n << 4);
        R(A2, flags);
        R(V1, n << 2);
        R(A1, flags & 0x10u);
        const uint32_t end = align16(g.ld32(arena + 8u) + (n << 4));
        R(V0, end);
        g.st32(world + 0xB0u, n << 2);
        g.st32(world + 0xACu, 0u);
        g.st32(arena + 8u, end);
        if (!(flags & 0x10u))
            arena = mainArena;
        else
        {
            R(V0, flags & 0x20u);
            arena = scratch;
            if (!(flags & 0x20u))
                restartScratch();
        }
    }

    // the solver
    R(V0, d(0x20));
    R(T0, d(0x28) << 2);
    R(T2, d(0x20) + d(0x18));
    R(T1, d(0x14));
    R(T3, d(0x10));
    call(rdram, ctx, runtime, 0x2C0880u, {arena, world + 0xFCu, world + 0x168u, world + 0x400u});
    R(T0, d(0x28) << 2);
    R(T1, d(0x14));
    R(T2, d(0x10));
    call(rdram, ctx, runtime, 0x2C0430u, {arena, world + 0x364u, world + 0x2C4u, world + 0x3FCu});

    // the 0x40-byte joint rows (+0x98), one for each joint (+0xB0 of each)
    {
        const uint32_t flags = d(0);
        R(V1, flags);
        R(V0, flags & 0x30u);
        if (!(flags & 0x40u))
            arena = mainArena;
        else
        {
            arena = scratch;
            if (!(flags & 0x30u))
                restartScratch();
        }
    }
    at = align16(g.ld32(arena + 8u));
    g.st32(arena + 8u, at);
    g.st32(world + 0x98u, at);
    memset0(at, d(0x20) << 6);
    {
        const uint32_t n = d(0x20);
        R(A0, n);
        R(T0, 0u);
        R(V1, n << 6);
        R(V0, align16(g.ld32(arena + 8u) + (n << 6)));
        g.st32(arena + 8u, align16(g.ld32(arena + 8u) + (n << 6)));
        if (n != 0u)
        {
            // the compiler's four-times unrolled loop, with its registers: joint i's +0xB0 = rows + 0x40 * i
            const uint32_t joints = g.ld32(world + 0x8Cu);
            R(A1, joints);
            R(T2, n);
            R(A0, n & 3u);
            R(A3, 0u);
            uint32_t done = 0, off = 0, slot = joints + 0xB0u;
            R(V1, slot);
            const auto one = [&] {
                ++done;
                const uint32_t v = g.ld32(world + 0x98u) + off;
                R(V0, v);
                g.st32(slot, v);
                off += 0x40u;
                slot += 0xE0u;
            };
            int start; // where the unrolled loop is entered
            if (static_cast<int32_t>(n) <= 0)
                start = 2;
            else if ((n & 3u) == 0u)
                start = 3;
            else if ((n & 3u) < 2u)
                start = 2;
            else if ((n & 3u) < 3u)
                start = 1;
            else
                start = 0;
            bool more = true;
            if (start == 0)
            {
                g.st32(joints + 0xB0u, g.ld32(world + 0x98u));
                slot = joints + 0x190u;
                off = 0x40u;
                done = 1;
            }
            if (start <= 1)
                one();
            if (start <= 2)
            {
                one();
                more = done < n;
                R(T1, more ? 1u : 0u);
            }
            if (more)
            {
                uint32_t row = slot;
                do
                {
                    const uint32_t rows = g.ld32(world + 0x98u);
                    R(V1, off + 0x40u);
                    R(A0, off + 0x80u);
                    R(A1, off + 0xC0u);
                    done += 4u;
                    g.st32(row, rows + off);
                    more = done < n;
                    R(T1, more ? 1u : 0u);
                    g.st32(row + 0xE0u, g.ld32(world + 0x98u) + off + 0x40u);
                    R(V1, g.ld32(world + 0x98u) + off + 0x80u);
                    g.st32(row + 0x1C0u, g.ld32(world + 0x98u) + off + 0x80u);
                    R(V0, g.ld32(world + 0x98u) + off + 0xC0u);
                    g.st32(row + 0x2A0u, g.ld32(world + 0x98u) + off + 0xC0u);
                    off += 0x100u;
                    row += 0x380u;
                } while (more);
                R(A2, row);
            }
            R(A3, off);
            R(T0, done);
        }
    }

    // the callbacks
    g.st32(world + 0x44u, d(0x2C));
    R(V1, 0x2B4B68u);
    R(A0, 0x2A6338u);
    R(A1, 0x2A59A8u);
    R(A2, d(0x28));
    g.st32(world + 0x404u, 0x2B4B68u);
    g.st32(world + 0xF4u, 0x2A6338u);
    g.st32(world + 0x48u, d(0x28));
    g.st32(world + 0xF8u, 0x2A59A8u);
    g.st32(world + 0x64u, 0u);
    ret(ctx, world);
}
} // namespace fn_002ae720

// ===== 0x2AEEA8 BuildIslands_2AEEA8 (was 002aeea8_BuildIslands_2AEEA8.cpp) =====
// 0x2AEEA8 BuildIslands_2AEEA8(world): the step's island pass. space = [[world +0x70] +0]; its bodies are at +0x50
// (word table by index), with bit sets +0x5C (awake), +0x60 (moved), +0x70 and +0x74 (visited), and an island
// stack of halfword indices at +0x78 (count +0x7C, +0x80 its size). A body has flags at +8, its index (halfword)
// at +0x20 and its group at +0x24 (group bit sets +0x60 and +0x64, by body index).
//  1. clears +0x2C of each listed contact's object (world +0x3E0, 0x14 bytes each, count +0x3E4) and empties the
//     world's lists (+0x3E4, +0x90, +0x78, +0x84, +0xB8, space +0x7C) and the space's +0x70 / +0x74 sets;
//  2. for each awake body not visited yet: a body whose group has it in +0x64 but not in +0x60 wakes the group
//     (WakeGroup_2AD0B8); otherwise a body of a group holding it in +0x60 is listed (world +0x74, count +0x78), it
//     is pushed on the island stack, marked visited and added (AddToIsland_2AF880);
//  3. for each stacked body: CollectContacts_2AC958 appends contacts (world +0x80, 0x14 bytes, count +0x84, room
//     +0x88); contacts whose bodies are both outside their groups' +0x64 sets are swap-removed; then
//     CollectJoints_2C4B30 appends joints (world +0x8C, 0xE0 bytes, count +0x90, room +0x94), and each joint
//     body (+0xB4 / +0xBC) in its group's +0x64 set goes to AddJointBody_2AF730;
//  4. each body in +0x60 but not awake and with flag 2 goes to Sleep_2AD448;
//  5. the listed bodies (+0x74) and the list at +0xB4 (two bodies at +0x50 / +0x58 of each) not in their groups'
//     +0x60 sets are swap-removed.
// The fakes in the kit hash every argument register, so the register writes are kept as the game does them,
// including the four-times unrolled loops.
#include "ps2x_decomp.h"
namespace fn_002aeea8 {
PS2X_DECOMP(0x2AEEA8, BuildIslands_2AEEA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    enum { A0 = 4, A1 = 5, A2 = 6, A3 = 7, T0 = 8, T1 = 9, T2 = 10, T3 = 11 };
    const auto R = [&](int r, uint32_t v) { setReg(ctx, r, v); };
    const uint32_t world = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const auto mult = [&](uint32_t a, uint32_t b) { // mult: lo / hi, the low word returned
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    // is the body in its group's bit set at `field`? (a0 = the bit, a1 = the set, as the game leaves them)
    const auto inGroupSet = [&](uint32_t body, uint32_t group, uint32_t field) {
        const uint32_t id = g.ld16(body + 0x20u);
        const uint32_t set = g.ld32(group + field);
        R(A1, set);
        R(A0, 1u << (id & 0x1Fu));
        return (g.ld32(set + ((id >> 5) << 2)) & (1u << (id & 0x1Fu))) != 0u;
    };

    g.st32(0x683034u, 0u);
    const uint32_t space = g.ld32(g.ld32(world + 0x70u));

    // 1. the contacts' objects (+0x2C cleared), four at a time
    {
        const uint32_t n = g.ld32(world + 0x3E4u);
        if (n != 0u)
        {
            uint32_t off = 0, done = 0;
            R(A0, 0u);
            const auto one = [&] {
                const uint32_t obj = g.ld32(g.ld32(world + 0x3E0u) + off);
                if (obj != 0u)
                    g.st32(obj + 0x2Cu, 0u);
                off += 0x14u;
                ++done;
                R(A0, off);
            };
            int start;
            if (static_cast<int32_t>(n) <= 0)
                start = 2;
            else if ((n & 3u) == 0u)
                start = 3;
            else if ((n & 3u) < 2u)
                start = 2;
            else if ((n & 3u) < 3u)
                start = 1;
            else
                start = 0;
            bool more = true;
            if (start <= 0)
                one();
            if (start <= 1)
                one();
            if (start <= 2)
            {
                one();
                more = done < n;
            }
            while (more)
            {
                for (uint32_t k = 0; k < 4u; ++k)
                {
                    const uint32_t obj = g.ld32(g.ld32(world + 0x3E0u) + off + 0x14u * k);
                    if (obj != 0u)
                        g.st32(obj + 0x2Cu, 0u);
                }
                done += 4u;
                more = done < n;
                off += 0x50u;
                R(A0, off);
            }
        }
    }
    g.st32(world + 0x3E4u, 0u);
    g.st32(world + 0x90u, 0u);
    g.st32(world + 0x78u, 0u);
    g.st32(world + 0x84u, 0u);
    g.st32(world + 0xB8u, 0u);
    g.st32(space + 0x7Cu, 0u);
    if (g.ld32(space + 4u) != 0u)
    {
        uint32_t visited = g.ld32(space + 0x74u), other = g.ld32(space + 0x70u);
        uint32_t i = 0;
        do
        {
            g.st32(visited, 0u);
            ++i;
            g.st32(other, 0u);
            visited += 4u;
            R(A0, visited);
            other += 4u;
        } while (i < g.ld32(space + 4u));
    }

    // 2. the awake bodies not yet visited
    for (uint32_t word = 0; word < g.ld32(space + 4u); ++word)
    {
        if (g.ld32(g.ld32(space + 0x5Cu) + (word << 2)) == 0u)
            continue;
        uint32_t index = word << 5, mask = 1u;
        for (uint32_t bit = 0; bit < 0x20u; ++bit, ++index, mask <<= 1)
        {
            const uint32_t id = index & 0xFFFFu;
            R(T0, id);
            if ((g.ld32(g.ld32(space + 0x5Cu) + (word << 2)) & mask) == 0u)
                continue;
            const uint32_t idBit = 1u << (id & 0x1Fu);
            R(A0, idBit);
            R(A2, 1u);
            if (g.ld32(g.ld32(space + 0x74u) + ((id >> 5) << 2)) & idBit)
                continue; // visited
            const uint32_t bodies = g.ld32(space + 0x50u);
            R(T2, id << 2);
            R(T1, bodies);
            const uint32_t body = g.ld32(bodies + (id << 2));
            R(A1, body);
            const uint32_t group = g.ld32(body + 0x24u);
            R(A3, group);
            if (group != 0u)
            {
                const uint32_t own = g.ld16(body + 0x20u);
                const uint32_t ownBit = 1u << (own & 0x1Fu);
                R(A0, (own >> 5) << 2);
                R(A2, ownBit);
                if ((g.ld32(g.ld32(group + 0x64u) + ((own >> 5) << 2)) & ownBit) != 0u &&
                    (g.ld32(g.ld32(group + 0x60u) + ((own >> 5) << 2)) & ownBit) == 0u)
                {
                    R(A0, group);
                    R(A2, 0u);
                    call(rdram, ctx, runtime, 0x2AD0B8u, {}); // WakeGroup(group, body, 0)
                    continue;
                }
                const uint32_t again = g.ld32(bodies + (id << 2)); // the table as read before
                R(A2, again);
                const uint32_t group2 = g.ld32(again + 0x24u);
                if (group2 != 0u && inGroupSet(again, group2, 0x60u))
                {
                    const uint32_t n = g.ld32(world + 0x78u);
                    g.st32(g.ld32(world + 0x74u) + (n << 2), again);
                    g.st32(world + 0x78u, n + 1u);
                }
            }
            // push it on the island stack, mark it visited and add it
            const uint32_t depth = g.ld32(space + 0x7Cu);
            g.st16(g.ld32(space + 0x78u) + (depth << 1), static_cast<uint16_t>(id));
            const uint32_t at = ((id >> 5) << 2) + g.ld32(space + 0x74u);
            R(A3, at);
            g.st32(space + 0x7Cu, depth + 1u);
            const uint32_t slot = (id << 2) + g.ld32(space + 0x50u);
            R(A2, slot);
            const uint32_t set = g.ld32(at) | (1u << (id & 0x1Fu));
            R(A0, world);
            R(A1, g.ld32(slot));
            g.st32(at, set);
            call(rdram, ctx, runtime, 0x2AF880u, {}); // AddToIsland(world, body)
        }
    }

    // 3. the stacked bodies' contacts and joints
    for (uint32_t s = 0; s < g.ld32(space + 0x7Cu); ++s)
    {
        const uint32_t first = g.ld32(world + 0x84u);
        const uint32_t firstJoint = g.ld32(world + 0x90u);
        R(A0, space);
        R(T2, mult(first, 0x14u));
        R(A2, g.ld32(world + 0x80u) + first * 0x14u);
        R(A1, g.ld16(g.ld32(space + 0x78u) + (s << 1)));
        R(T0, g.ld32(space + 0x80u));
        R(A3, g.ld32(world + 0x88u) - first);
        R(T1, g.ld32(space + 0x70u));
        call(rdram, ctx, runtime, 0x2AC958u, {}); // CollectContacts(space, index, at, room, ...)
        uint32_t count = g.ld32(world + 0x84u) + reg(ctx, 2);
        g.st32(world + 0x84u, count);
        uint32_t c = first;
        if (c < count)
        {
            uint32_t off = mult(c, 0x14u);
            R(T1, off);
            R(T3, 0x14u);
            R(T2, 1u);
            uint32_t contacts = g.ld32(world + 0x80u);
            R(T0, contacts);
            for (;;)
            {
                const uint32_t entry = off + contacts;
                R(A3, entry);
                const uint32_t bodyA = g.ld32(entry), bodyB = g.ld32(entry + 8u);
                R(A2, bodyB);
                const uint32_t groupA = g.ld32(bodyA + 0x24u);
                bool keep = groupA != 0u && inGroupSet(bodyA, groupA, 0x64u);
                if (!keep)
                {
                    const uint32_t groupB = g.ld32(bodyB + 0x24u);
                    keep = groupB != 0u && inGroupSet(bodyB, groupB, 0x64u);
                }
                if (keep)
                {
                    off += 0x14u;
                    R(T1, off);
                    ++c;
                }
                else
                {
                    // swap-remove: the last contact moves here
                    const uint32_t last = g.ld32(world + 0x84u) - 1u;
                    const uint32_t from = mult(last, 0x14u) + contacts;
                    R(A0, from - contacts);
                    g.st32(world + 0x84u, last);
                    const uint64_t w0 = g.ldu64(from), w1 = g.ldu64(from + 8u);
                    setReg64(ctx, A1, w0);
                    setReg64(ctx, A2, w1);
                    const uint32_t w2 = g.ld32(from + 0x10u);
                    g.stu64(entry, w0);
                    g.stu64(entry + 8u, w1);
                    g.st32(entry + 0x10u, w2);
                }
                if (!(c < g.ld32(world + 0x84u)))
                    break;
                contacts = g.ld32(world + 0x80u);
                R(T0, contacts);
            }
        }
        {
            const uint32_t joints = g.ld32(world + 0x90u);
            R(T0, g.ld32(world + 0x94u) - firstJoint);
            mult(first, 0x14u);
            const uint32_t jointAt = g.ld32(world + 0x8Cu) + mult(joints, 0xE0u);
            R(A0, world);
            R(A1, g.ld32(world + 0x80u) + first * 0x14u);
            R(A2, g.ld32(world + 0x84u) - first);
            R(A3, jointAt);
            call(rdram, ctx, runtime, 0x2C4B30u, {}); // CollectJoints(world, contacts, count, at, room)
        }
        const uint32_t jointCount = g.ld32(world + 0x90u) + reg(ctx, 2);
        g.st32(world + 0x90u, jointCount);
        uint32_t j = firstJoint;
        if (j < jointCount)
        {
            uint32_t off = mult(j, 0xE0u);
            do
            {
                const uint32_t joint = g.ld32(world + 0x8Cu) + off;
                for (uint32_t side = 0xB4u; side <= 0xBCu; side += 8u)
                {
                    const uint32_t body = g.ld32(joint + side);
                    R(A2, body);
                    const uint32_t group = g.ld32(body + 0x24u);
                    if (group == 0u)
                        continue;
                    const bool in = inGroupSet(body, group, 0x64u);
                    R(A1, body);
                    if (in)
                    {
                        R(A0, world);
                        call(rdram, ctx, runtime, 0x2AF730u, {}); // AddJointBody(world, body)
                    }
                }
                ++j;
                off += 0xE0u;
            } while (j < g.ld32(world + 0x90u));
        }
    }

    // 4. bodies that moved but are not awake: those with flag 2 go to sleep
    for (uint32_t word = 0; word < g.ld32(space + 4u); ++word)
    {
        const uint32_t awakeAt = g.ld32(space + 0x5Cu) + (word << 2);
        R(A0, awakeAt);
        const uint32_t moved = g.ld32(g.ld32(space + 0x60u) + (word << 2));
        R(A1, moved);
        const uint32_t bits = moved & ~g.ld32(awakeAt);
        if (bits == 0u)
            continue;
        uint32_t mask = 1u;
        for (uint32_t bit = 0; bit < 0x20u; ++bit, mask <<= 1)
        {
            if ((bits & mask) == 0u)
                continue;
            const uint32_t id = ((word << 5) + bit) & 0xFFFFu;
            const uint32_t body = g.ld32(g.ld32(space + 0x50u) + (id << 2));
            R(A1, body);
            if (g.ld32(body + 8u) & 2u)
            {
                R(A0, space);
                call(rdram, ctx, runtime, 0x2AD448u, {}); // Sleep(space, body)
            }
        }
    }

    // 5. drop listed bodies whose groups do not hold them in +0x60 (swap-remove)
    if (g.ld32(world + 0x78u) != 0u)
    {
        const uint32_t list = g.ld32(world + 0x74u);
        R(A3, list);
        R(T0, 1u);
        uint32_t at = list, i = 0;
        R(A2, at);
        do
        {
            const uint32_t body = g.ld32(at);
            const uint32_t group = g.ld32(body + 0x24u);
            if (group != 0u && inGroupSet(body, group, 0x60u))
            {
                at += 4u;
                R(A2, at);
                ++i;
            }
            else
            {
                const uint32_t last = g.ld32(world + 0x78u) - 1u;
                g.st32(world + 0x78u, last);
                g.st32(at, g.ld32(list + (last << 2)));
            }
        } while (i < g.ld32(world + 0x78u));
    }
    if (g.ld32(world + 0xB8u) != 0u)
    {
        const uint32_t list = g.ld32(world + 0xB4u);
        R(T0, list);
        R(T1, 1u);
        uint32_t at = list, i = 0;
        R(A3, at);
        do
        {
            const uint32_t item = g.ld32(at);
            R(A2, item);
            bool keep = false;
            for (uint32_t side = 0x50u; side <= 0x58u && !keep; side += 8u)
            {
                const uint32_t body = g.ld32(item + side);
                const uint32_t group = g.ld32(body + 0x24u);
                keep = group != 0u && inGroupSet(body, group, 0x60u);
            }
            if (keep)
            {
                at += 4u;
                R(A3, at);
                ++i;
            }
            else
            {
                const uint32_t last = g.ld32(world + 0xB8u) - 1u;
                g.st32(world + 0xB8u, last);
                g.st32(at, g.ld32(list + (last << 2)));
            }
        } while (i < g.ld32(world + 0xB8u));
    }
    ret(ctx, world);
}
} // namespace fn_002aeea8

// ===== 0x2AF730 ActivateSetItem (was 002af730_ActivateSetItem.cpp) =====
// 0x2AF730 ActivateSetItem (world, item): when the world's active list (+0x74, count +0x78) is under the group's limit (item->+0x24 group,
// +0x44) and the item's slot bit is not yet in the group's +0x74 mask: makes sure it is set up (already in the +0x60
// mask, or 0x2AD350(group, item) succeeds; else 0x2AD0B8(group, item, 0) and 0), 0x2AD0B8(group, item, 1), appends it to
// the world's list and its slot to the group's +0x78 list (count +0x7C), sets its bit and runs 0x2AF880(world, item);
// returns 1 (else 0)
#include "decomp_d.h"
namespace fn_002af730 {
PS2X_DECOMP(0x2AF730, ActivateSetItem, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t world64 = reg64(ctx, 4), item64 = reg64(ctx, 5);
    const uint32_t world = static_cast<uint32_t>(world64), item = static_cast<uint32_t>(item64);
    const uint32_t group = g.ld32(item + 0x24);
    setReg(ctx, 5, 1);
    if (!(g.ld32(world + 0x78) < g.ld32(group + 0x44)))
    {
        ret(ctx, 0);
        return;
    }
    uint32_t slot = g.ld16(item + 0x20);
    uint32_t word = (slot >> 5) * 4, bit = 1u << (slot & 31);
    setReg(ctx, 5, bit);
    setReg(ctx, 4, word);
    if ((g.ld32(g.ld32(group + 0x74) + word) & bit) != 0)
    {
        ret(ctx, 0);
        return;
    }
    bool ready = group != 0 && (g.ld32(g.ld32(group + 0x60) + word) & bit) != 0;
    if (!ready)
    {
        setReg(ctx, 4, group);
        setReg64(ctx, 5, item64);
        jal(rdram, ctx, runtime, 0x2AD350u);
        if (reg64(ctx, 2) == 0)
        {
            setReg(ctx, 4, g.ld32(item + 0x24));
            setReg64(ctx, 5, item64);
            setReg(ctx, 6, 0);
            jal(rdram, ctx, runtime, 0x2AD0B8u);
            ret(ctx, 0);
            return;
        }
    }
    setReg(ctx, 4, g.ld32(item + 0x24));
    setReg64(ctx, 5, item64);
    setReg(ctx, 6, 1);
    jal(rdram, ctx, runtime, 0x2AD0B8u);
    const uint32_t n = g.ld32(world + 0x78);
    g.st32(g.ld32(world + 0x74) + n * 4, item);
    g.st32(world + 0x78, n + 1);
    const uint32_t m = g.ld32(group + 0x7C), list = g.ld32(group + 0x78);
    const uint32_t mySlot = g.ld16(item + 0x20);
    g.st16(list + m * 2, static_cast<uint16_t>(mySlot));
    g.st32(group + 0x7C, m + 1);
    const uint32_t mask = g.ld32(group + 0x74);
    slot = g.ld16(item + 0x20);
    word = (slot >> 5) * 4;
    bit = 1u << (slot & 31);
    g.st32(mask + word, g.ld32(mask + word) | bit);
    setReg64(ctx, 4, world64);
    setReg64(ctx, 5, item64);
    setReg(ctx, 6, mask);
    setReg(ctx, 7, mySlot);
    setReg(ctx, 8, bit);
    jal(rdram, ctx, runtime, 0x2AF880u);
    ret(ctx, 1);
}
} // namespace fn_002af730

// ===== 0x2AF880 VisitCellEdges (was 002af880_VisitCellEdges.cpp) =====
// 0x2AF880 VisitCellEdges (vis, cell): walks the edge links of cell (list [world +0x20] at the cell's +0x20 index, world = cell +0x24; link
// +0 edge, +4 next). The cell on an edge's other side (+0x50 / +0x58 unless their +0x54 / +0x5C is 0xFFFF; when neither side
// is cell the last one found stays, at first the caller's s1) is visited with 0x2AF730(vis, other) after the edge is added
// to vis's list (+0xB4 words, +0xB8 count, +0xBC room) when it is open (bit index in its world's +0x64 mask), there is room,
// the visit budget +0x78 < +0x7C allows and the bit is not yet set in this world's +0x74 mask; a closed or missing other
// side only adds the edge when there is room
#include "decomp_d.h"
namespace fn_002af880 {
PS2X_DECOMP(0x2AF880, VisitCellEdges, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t vis = arg(ctx, 0), cell = arg(ctx, 1);
    const uint32_t world = g.ld32(cell + 0x24);
    const uint32_t lists = g.ld32(world + 0x20);
    if (lists == 0)
    {
        retVoid(ctx);
        return;
    }
    uint64_t other = reg64(ctx, 17); // the game keeps the other side in s1, which starts as the caller's
    // v0 is left as the last value the game's code put there (it returns nothing)
    const auto setV0 = [&](uint32_t v) { setReg64(ctx, 2, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v)))); };
    const auto add = [&](uint32_t edge) {
        const uint32_t count = g.ld32(vis + 0xB8);
        const bool room = count < g.ld32(vis + 0xBC);
        setV0(room);
        if (room)
        {
            const uint32_t list = g.ld32(vis + 0xB4);
            setV0(list);
            g.st32(list + count * 4, edge);
            g.st32(vis + 0xB8, count + 1);
        }
    };
    uint32_t link = g.ld32(lists + g.ld16(cell + 0x20) * 4);
    setV0(lists + g.ld16(cell + 0x20) * 4);
    for (; link != 0; link = g.ld32(link + 4))
    {
        const uint32_t edge = g.ld32(link);
        const uint32_t sideA = g.ld16(edge + 0x54) != 0xFFFF ? g.ld32(edge + 0x50) : 0;
        const uint32_t sideB = g.ld16(edge + 0x5C) != 0xFFFF ? g.ld32(edge + 0x58) : 0;
        setV0(sideB ^ cell);
        if (sideA == cell)
            other = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(sideB)));
        else if (sideB == cell)
            other = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(sideA)));
        const uint32_t o = static_cast<uint32_t>(other);
        const uint32_t oWorld = other != 0 ? g.ld32(o + 0x24) : 0;
        if (oWorld == 0)
        {
            add(edge);
            continue;
        }
        const uint32_t index = g.ld16(o + 0x20), word = (index >> 5) * 4, bit = 1u << (index & 31);
        if ((g.ld32(g.ld32(oWorld + 0x64) + word) & bit) == 0)
        {
            add(edge);
            continue;
        }
        const uint32_t count = g.ld32(vis + 0xB8);
        if (count >= g.ld32(vis + 0xBC) || g.ld32(vis + 0x78) >= g.ld32(vis + 0x7C))
        {
            setV0(0);
            continue;
        }
        const uint32_t seen = g.ld32(g.ld32(world + 0x74) + word) & bit;
        if (seen != 0)
        {
            setV0(g.ld32(world + 0x74) + word);
            continue;
        }
        g.st32(g.ld32(vis + 0xB4) + count * 4, edge);
        g.st32(vis + 0xB8, count + 1);
        setReg(ctx, 6, count + 1);
        setReg(ctx, 7, edge);
        jal(rdram, ctx, runtime, 0x2AF730u, {vis, o});
    }
    retVoid(ctx);
}
} // namespace fn_002af880

// ===== 0x2AFA18 GenerateSelfContacts (was 002afa18_GenerateSelfContacts.cpp) =====
// 0x2AFA18 GenerateSelfContacts (world): for each island (world+0xD4, 0x28 bytes, world+0xC8 of them) without bit 0 of +0x18: every body of it
// (+0 list, +0xC count) with two or more parts and bit 4 of +8 gets a self pair (0x14 bytes at world+0x80, used +0x84
// of +0x88: body, 0x8000, body, 0x8000, body+0x1C); the new pairs go to 0x2C4B30 with the free contact records (world+0x8C,
// 0xE0 bytes, used +0x90 of +0x94), and the contacts it makes are pushed on the island's contact chain (+4, linked at
// contact+0xDC). Returns world
#include "decomp_d.h"
namespace fn_002afa18 {
PS2X_DECOMP(0x2AFA18, GenerateSelfContacts, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t w = arg(ctx, 0);
    for (uint32_t i = 0; i < g.ld32(w + 0xC8); ++i)
    {
        const uint32_t island = g.ld32(w + 0xD4) + i * 0x28;
        if (g.ld32(island + 0x18) & 1)
            continue;
        const uint32_t start = g.ld32(w + 0x84);
        for (uint32_t j = 0; j < g.ld32(island + 0xC); ++j)
        {
            const uint32_t body = g.ld32(g.ld32(island) + j * 4);
            if (g.ld16(body + 0xC) < 2 || (g.ld32(body + 8) & 0x10) == 0)
                continue;
            const uint32_t n = g.ld32(w + 0x84);
            if (!(n < g.ld32(w + 0x88)))
                continue;
            const uint32_t pair = g.ld32(w + 0x80) + n * 0x14;
            g.st32(w + 0x84, n + 1);
            g.st32(pair, body);
            g.st32(pair + 8, body);
            g.st16(pair + 4, 0x8000);
            const uint32_t material = g.ld32(body + 0x1C);
            g.st16(pair + 0xC, 0x8000);
            g.st32(pair + 0x10, material);
        }
        const uint32_t pairs = g.ld32(w + 0x84) - start;
        const uint32_t used = g.ld32(w + 0x90);
        const uint32_t made = jal(rdram, ctx, runtime, 0x2C4B30u,
            {w, g.ld32(w + 0x80) + start * 0x14, pairs, g.ld32(w + 0x8C) + used * 0xE0, g.ld32(w + 0x94) - used});
        if (made == 0)
            continue;
        uint32_t off = g.ld32(w + 0x90) * 0xE0;
        for (uint32_t k = 0; k < made; ++k, off += 0xE0)
        {
            g.st32(g.ld32(w + 0x8C) + off + 0xDC, g.ld32(island + 4));
            g.st32(island + 4, g.ld32(w + 0x8C) + off);
        }
        g.st32(w + 0x90, g.ld32(w + 0x90) + made);
    }
    ret(ctx, w);
}
} // namespace fn_002afa18

// ===== 0x2AFCD0 SolveAndSleepBlocks_2AFCD0 (was 002afcd0_SolveAndSleepBlocks_2AFCD0.cpp) =====
// 0x2AFCD0 SolveAndSleepBlocks_2AFCD0(world): starts the row list (world +0xD8: count 0, +0 from world +0x7C)
// and runs BuildAndSolve_2C01C0 (world +0xC4, the list, +0xDC, +0xE0, +0x74, +0x78, +0xB4, +0xB8; stack +0x8C,
// +0x90). Then each block (world +0xD4, +0xC8 of them, 0x28 each) is woken (+0x18 bit 0 cleared) and put back to
// sleep (bit 0 set) unless one of its bodies (+0 / +0xC), one end of its contacts (+4, chained through +0xDC; ends
// +0xB4 / +0xBC, ids +0xB8 / +0xC0, 0xFFFF none) or of its joints (+8 / +0x10; ends +0x50 / +0x58, ids +0x54 /
// +0x5C) is a live body: its owner (+0x24) has its bit (u16 +0x20) set in the mask at owner +0x5C. Returns world.
#include "ps2x_decomp.h"
namespace fn_002afcd0 {
PS2X_DECOMP(0x2AFCD0, SolveAndSleepBlocks_2AFCD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t world = arg(ctx, 0);
    const uint64_t world64 = reg64(ctx, 4);
    const Frame frame(ctx, 0x40);
    auto at = [&](uint32_t o) { return frame.at(o); };
    auto setLoHi = [&](uint64_t v) {
        ctx->lo = sext(static_cast<uint32_t>(v));
        ctx->hi = sext(static_cast<uint32_t>(v >> 32));
    };
    auto mult = [&](uint32_t a, uint32_t b) {
        setLoHi(static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b)));
        return static_cast<uint32_t>(ctx->lo);
    };
    const uint32_t list = g.ld32(world + 0xD8);
    g.st32(list + 4, 0);
    g.st32(list, g.ld32(world + 0x7C));
    g.st32(at(0), g.ld32(world + 0x8C));
    g.st32(at(8), g.ld32(world + 0x90));
    auto w = [&](uint32_t o) { return g.ld32(world + o); };
    call(rdram, ctx, runtime, 0x2C01C0u, {world + 0xC4, list, w(0xDC), w(0xE0), w(0x74), w(0x78), w(0xB4), w(0xB8)});
    // a body is live when its owner's mask (+0x5C) has its bit (u16 +0x20)
    auto live = [&](uint32_t body) {
        const uint32_t owner = g.ld32(body + 0x24);
        if (owner == 0)
            return false;
        const uint32_t id = g.ld16(body + 0x20);
        return (g.ld32(g.ld32(owner + 0x5C) + 4 * (id >> 5)) & (1u << (id & 0x1F))) != 0;
    };
    // an end (body at +o, its id at +o + 4) that is there and live
    auto liveEnd = [&](uint32_t obj, uint32_t o) { return g.ld16(obj + o + 4) != 0xFFFF && live(g.ld32(obj + o)); };
    if (g.ld32(world + 0xC8) != 0)
    {
        const uint32_t blocks = g.ld32(world + 0xD4);
        mult(0, 0x28);
        for (uint32_t i = 0; i < g.ld32(world + 0xC8);)
        {
            const uint32_t block = blocks + 0x28 * i;
            g.st32(block + 0x18, g.ld32(block + 0x18) & 0xFFFFFFFEu);
            bool awake = false;
            if (g.ld32(block + 0xC) != 0)
            {
                mult(i, 0x28);
                const uint32_t bodies = g.ld32(block);
                for (uint32_t k = 0; k < g.ld32(block + 0xC) && !awake; ++k)
                    awake = live(g.ld32(bodies + 4 * k));
            }
            if (!awake)
            {
                mult(i, 0x28);
                for (uint32_t c = g.ld32(block + 4); c != 0 && !awake; c = g.ld32(c + 0xDC))
                {
                    const bool second = g.ld16(c + 0xC0) != 0xFFFF; // (read first, as the game does)
                    awake = liveEnd(c, 0xB4) || (second && live(g.ld32(c + 0xBC)));
                }
            }
            if (!awake)
            {
                mult(i, 0x28);
                if (g.ld32(block + 0x10) != 0)
                {
                    mult(i, 0x28);
                    for (uint32_t k = 0; k < g.ld32(block + 0x10) && !awake; ++k)
                    {
                        const uint32_t joint = g.ld32(g.ld32(block + 8) + 4 * k);
                        const bool second = g.ld16(joint + 0x5C) != 0xFFFF;
                        awake = liveEnd(joint, 0x50) || (second && live(g.ld32(joint + 0x58)));
                    }
                }
                if (!awake)
                {
                    mult(i, 0x28);
                    g.st32(block + 0x18, g.ld32(block + 0x18) | 1);
                }
            }
            ++i;
            mult(i, 0x28);
        }
    }
    setReg64(ctx, 2, world64);
    retVoid(ctx);
}
} // namespace fn_002afcd0

// ===== 0x2B0168 BuildBlockRows_2B0168 (was 002b0168_BuildBlockRows_2B0168.cpp) =====
// 0x2B0168 BuildBlockRows_2B0168(solver, jointRows, contactRows, bodyIds, forces, bodies, inertia, velocities,
// stack: flags, blocks, gravity; f12 jointStep, f13 contactStep): the lists (+0 array, +4 count) bodyIds and
// contactRows start empty; forces .. velocities and flags point at the array pointers (32-byte force and velocity
// entries, 0x30-byte bodies: +0xC inverse mass, +0 a 3x3 inverse inertia, rows 16 bytes apart, +0x2C a scalar one;
// 64-byte world inertia matrices; flag words). For each block (0x28 bytes, blocks +0x10, count +4) without bit 1
// or 2 in +0x18: each part of each of its bodies (+0 / +0xC; parts +0x10, 12 bytes each, count +0xC) takes the
// next body id (part +0x20), its body index (+4) is listed, and its force gets gravity times the inverse mass plus
// the velocity times -(inverse mass * part +0x14); the torque gets -(part +0x18) times the angular velocity
// carried through I inv(body) I (flag bit 2: I the world matrix) or times the scalar. Then a stream entry (+0x14,
// PushStreamEntry_2BDDF8), the rows of the block's joints (+8 / +0x10) and of each body's own (+0x18 / +0x14),
// each listed at +0xC (BuildJointRows_2BA738, rate 0, step jointStep), those of each contact with points (+4 list
// by +0xDC, +0xAC points: solver +0x108 listed in contactRows, +0xB0 in jointRows; BuildContactRows_2B9620 with
// contactStep), and AdvanceStream_2BDE50. v0 = 0x28 (0 without blocks), as the game leaves it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002b0168 {
PS2X_DECOMP(0x2B0168, BuildBlockRows_2B0168, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t solver = arg(ctx, 0), jointRows = arg(ctx, 1), contactRows = arg(ctx, 2), bodyIds = arg(ctx, 3);
    const float jointStep = farg(ctx, 0), contactStep = farg(ctx, 1);
    const Frame frame(ctx, 0xF0);
    auto at = [&](uint32_t o) { return frame.at(o); };
    g.st32(at(0x20), contactRows);
    g.st32(bodyIds + 4, 0);
    g.st32(g.ld32(at(0x20)) + 4, 0);
    g.st32(at(0x24), reg(ctx, 8));
    g.st32(at(0x28), reg(ctx, 9));
    g.st32(at(0x2C), reg(ctx, 10));
    g.st32(at(0x30), reg(ctx, 11));
    const uint32_t blocks = g.ld32(at(0xF8)), gravity = g.ld32(at(0x100));
    auto push = [&](uint32_t list, uint32_t v) {
        const uint32_t n = g.ld32(list + 4);
        g.st32(g.ld32(list) + 4 * n, v);
        g.st32(list + 4, n + 1);
        return n + 1;
    };
    auto jointRowsOf = [&](uint32_t joint) {
        const uint32_t n = push(jointRows, joint + 0xC);
        ctx->f[12] = 0.0f;
        ctx->f[13] = jointStep;
        call(rdram, ctx, runtime, 0x2BA738u, {solver, joint, g.ld32(jointRows), n});
    };
    if (g.ld32(blocks + 4) != 0)
    {
        uint32_t b = 0;
        do
        {
            const uint32_t block = g.ld32(blocks + 0x10) + 0x28 * b;
            g.st32(at(0x34), ++b);
            if (g.ld32(block + 0x18) & 3)
                continue;
            for (uint32_t i = 0; i < g.ld32(block + 0xC); ++i)
            {
                const uint32_t body = g.ld32(g.ld32(block) + 4 * i);
                for (uint32_t k = 0; k < g.ld16(body + 0xC); ++k)
                {
                    const uint32_t part = g.ld32(g.ld32(body + 0x10) + 0xC * k + 4);
                    g.st16(part + 0x20, g.ld16(bodyIds + 4));
                    const uint32_t idx = g.ld32(part + 4);
                    const uint32_t force = g.ld32(g.ld32(at(0x24))) + 32 * idx;
                    push(bodyIds, idx);
                    const uint32_t vel = g.ld32(g.ld32(at(0x30))) + 32 * idx;
                    const uint32_t prm = g.ld32(g.ld32(at(0x28))) + 0x30 * idx;
                    // the force: gravity / inverse mass, then the velocity damped by part +0x14
                    float fx = g.ldf(force), fy = g.ldf(force + 4), fz = g.ldf(force + 8);
                    fx = FPU_ADD_S(fx, FPU_MUL_S(g.ldf(gravity), g.ldf(prm + 0xC)));
                    g.stf(force, fx);
                    fy = FPU_ADD_S(fy, FPU_MUL_S(g.ldf(gravity + 4), g.ldf(prm + 0xC)));
                    g.stf(force + 4, fy);
                    fz = FPU_ADD_S(fz, FPU_MUL_S(g.ldf(gravity + 8), g.ldf(prm + 0xC)));
                    g.stf(force + 8, fz);
                    fx = FPU_ADD_S(fx, FPU_MUL_S(g.ldf(vel), FPU_MUL_S(FPU_NEG_S(g.ldf(prm + 0xC)), g.ldf(part + 0x14))));
                    g.stf(force, fx);
                    fy = FPU_ADD_S(fy, FPU_MUL_S(g.ldf(vel + 4), FPU_MUL_S(FPU_NEG_S(g.ldf(prm + 0xC)), g.ldf(part + 0x14))));
                    g.stf(force + 4, fy);
                    fz = FPU_ADD_S(fz, FPU_MUL_S(g.ldf(vel + 8), FPU_MUL_S(FPU_NEG_S(g.ldf(prm + 0xC)), g.ldf(part + 0x14))));
                    g.stf(force + 8, fz);
                    if (g.ld32(g.ld32(g.ld32(at(0xF0))) + 4 * idx) & 2)
                    {
                        // I inv(body) I w, I the world inertia matrix (rows 16 bytes apart), kept on the stack
                        const uint32_t m = g.ld32(g.ld32(at(0x2C))) + 64 * idx;
                        auto rowTimesW = [&](uint32_t row) {
                            return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(vel + 0x10), g.ldf(row)), FPU_MUL_S(g.ldf(vel + 0x14), g.ldf(row + 4))),
                                             FPU_MUL_S(g.ldf(vel + 0x18), g.ldf(row + 8)));
                        };
                        const float l0 = rowTimesW(m);
                        g.stf(at(0), l0);
                        const float l1 = rowTimesW(m + 0x10);
                        g.stf(at(4), l1);
                        const float l2 = rowTimesW(m + 0x20);
                        g.stf(at(8), l2);
                        float t0 = FPU_MUL_S(g.ldf(prm), l0);
                        g.stf(at(0x10), t0);
                        float t1 = FPU_MUL_S(g.ldf(prm + 4), l0);
                        g.stf(at(0x14), t1);
                        float t2 = FPU_MUL_S(g.ldf(prm + 8), l0);
                        g.stf(at(0x18), t2);
                        const float ls[2] = {l1, l2};
                        for (uint32_t r = 1; r < 3; ++r)
                        {
                            t0 = FPU_ADD_S(t0, FPU_MUL_S(g.ldf(prm + 0x10 * r), ls[r - 1]));
                            g.stf(at(0x10), t0);
                            t1 = FPU_ADD_S(t1, FPU_MUL_S(g.ldf(prm + 0x10 * r + 4), ls[r - 1]));
                            g.stf(at(0x14), t1);
                            t2 = FPU_ADD_S(t2, FPU_MUL_S(g.ldf(prm + 0x10 * r + 8), ls[r - 1]));
                            g.stf(at(0x18), t2);
                        }
                        auto colTimesT = [&](uint32_t col) {
                            return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(t0, g.ldf(m + col)), FPU_MUL_S(t1, g.ldf(m + 0x10 + col))),
                                             FPU_MUL_S(t2, g.ldf(m + 0x20 + col)));
                        };
                        const float u0 = colTimesT(0);
                        g.stf(at(0), u0);
                        g.stf(at(4), colTimesT(4));
                        g.stf(at(8), colTimesT(8));
                        float tx = g.ldf(force + 0x10);
                        const float ty = g.ldf(force + 0x14), tz = g.ldf(force + 0x18);
                        tx = FPU_ADD_S(tx, FPU_MUL_S(u0, FPU_NEG_S(g.ldf(part + 0x18))));
                        g.stf(force + 0x10, tx);
                        g.stf(force + 0x14, FPU_ADD_S(ty, FPU_MUL_S(g.ldf(at(4)), FPU_NEG_S(g.ldf(part + 0x18)))));
                        g.stf(force + 0x18, FPU_ADD_S(tz, FPU_MUL_S(g.ldf(at(8)), FPU_NEG_S(g.ldf(part + 0x18)))));
                    }
                    else
                    {
                        // the scalar inverse inertia
                        const float tx = g.ldf(force + 0x10), ty = g.ldf(force + 0x14), tz = g.ldf(force + 0x18);
                        g.stf(force + 0x10, FPU_ADD_S(tx, FPU_MUL_S(g.ldf(vel + 0x10), FPU_MUL_S(FPU_NEG_S(g.ldf(prm + 0x2C)), g.ldf(part + 0x18)))));
                        g.stf(force + 0x14, FPU_ADD_S(ty, FPU_MUL_S(g.ldf(vel + 0x14), FPU_MUL_S(FPU_NEG_S(g.ldf(prm + 0x2C)), g.ldf(part + 0x18)))));
                        g.stf(force + 0x18, FPU_ADD_S(tz, FPU_MUL_S(g.ldf(vel + 0x18), FPU_MUL_S(FPU_NEG_S(g.ldf(prm + 0x2C)), g.ldf(part + 0x18)))));
                    }
                }
            }
            call(rdram, ctx, runtime, 0x2BDDF8u, {solver, g.ld32(block + 0x14)});
            for (uint32_t j = 0; j < g.ld32(block + 0x10); ++j)
                jointRowsOf(g.ld32(g.ld32(block + 8) + 4 * j));
            for (uint32_t i = 0; i < g.ld32(block + 0xC); ++i)
            {
                const uint32_t body = g.ld32(g.ld32(block) + 4 * i);
                for (uint32_t j = 0; j < g.ld16(body + 0x14); ++j)
                    jointRowsOf(g.ld32(g.ld32(body + 0x18) + 4 * j));
            }
            for (uint32_t c = g.ld32(block + 4); c != 0; c = g.ld32(c + 0xDC))
            {
                if (g.ld32(c + 0xAC) == 0)
                    continue;
                push(g.ld32(at(0x20)), g.ld32(solver + 0x108));
                push(jointRows, g.ld32(c + 0xB0));
                ctx->f[12] = contactStep;
                call(rdram, ctx, runtime, 0x2B9620u, {solver, c, g.ld32(jointRows), g.ld32(c + 0xB0)});
            }
            call(rdram, ctx, runtime, 0x2BDE50u, {solver});
        } while (b != g.ld32(blocks + 4));
        ret(ctx, 0x28); // (the loop's delay slot)
        return;
    }
    ret(ctx, 0);
}
} // namespace fn_002b0168

// ===== 0x2B07F0 StepSolver_2B07F0 (was 002b07f0_StepSolver_2B07F0.cpp) =====
// 0x2B07F0 StepSolver_2B07F0(bodies, joints, solver, rows, mixer, constraints, out, blocks, dt f12; stack:
// params, solve, passes, iterate): one solver step. Counts the rows of the blocks (blocks +0x10, +4 of them, 0x28
// each) not flagged 3 (+0x18), resets the solver (Reset2C0F18_2C0F18) and builds the block rows
// (BuildBlockRows_2B0168), sets the solver's limits from params (+0x144 = 200, +0x158 bit 2 of +0x68, +0x124 dt,
// +0x14C, +0x134 = 0) and updates the bodies (UpdateRigidBodies_2B8978). With rows: InitMixer_2C0EB8, adds params
// +0x64 to each of the solver's +0x68 quads at +0x64, scales the rows (ScaleSolverRows_2C1060, 1 / dt), lays them
// out (LayoutSolverRows_2B5D68), calls solve, fills the +0x2C quads (+0x88 = +0x28 x the mixer's +0x88; +0x70,
// +0x7C cleared), calls iterate twice (gp -0x704C = 0 then 1; params +4 / +0x5C then +8 / +0x60 to +0x138 /
// +0x140) with, between them, the joints' rows copied out of the rows' matrix; applies the impulses
// (ApplySolverImpulses_2B53E8) and the vertex pairs (TransformVertexPairs_2B8220). Then always
// IntegrateBodiesPacked_2BE8C8 (dt 1), AddScaledVelocities_2BEC98, for each contact body (bodies +0x54) moving
// into its normal (dot < -2^-126) pushes its velocity out along NormalizeOrUp_2B4830 of it, and clears the listed
// bodies' two vectors (bodies +0x30). v0, f0 and the FPU condition as the game leaves them.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002b07f0 {
PS2X_DECOMP(0x2B07F0, StepSolver_2B07F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp0 = reg(ctx, 29);
    const uint64_t bodies64 = reg64(ctx, 4), solver64 = reg64(ctx, 6);
    const uint32_t bodies = arg(ctx, 0), solver = arg(ctx, 2), blocks = arg(ctx, 7), gp = reg(ctx, 28);
    const float dt = ctx->f[12];
    const uint32_t params = g.ld32(sp0), solve = g.ld32(sp0 + 8);
    const uint32_t passes = g.ld32(sp0 + 0xC), iterate = g.ld32(sp0 + 0x10);
    const Frame frame(ctx, 0x190);
    auto at = [&](uint32_t o) { return frame.at(o); };
    auto local = [&](uint32_t o) { return g.ld32(at(o)); };
    g.st32(at(0x60), arg(ctx, 1));
    g.st32(at(0x64), arg(ctx, 3));
    g.st32(at(0x68), arg(ctx, 4));
    g.st32(at(0x6C), arg(ctx, 5));
    g.st32(at(0x70), arg(ctx, 6));
    auto setLoHi = [&](uint64_t v) {
        ctx->lo = sext(static_cast<uint32_t>(v));
        ctx->hi = sext(static_cast<uint32_t>(v >> 32));
    };
    auto mult = [&](uint32_t a, uint32_t b) {
        setLoHi(static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b)));
        return static_cast<uint32_t>(ctx->lo);
    };
    // the rows of the blocks not flagged 3
    uint32_t rowCount = 0;
    for (uint32_t i = 0; i != g.ld32(blocks + 4); ++i)
    {
        const uint32_t block = g.ld32(blocks + 0x10) + 0x28 * i;
        if (!(g.ld32(block + 0x18) & 3))
            rowCount += g.ld32(block + 0x14);
    }
    call(rdram, ctx, runtime, 0x2C0F18u, {solver, local(0x64)});
    g.st32(at(0x90), local(0x64) + 0x3C);
    g.st32(at(0x0), bodies + 0x18);
    g.st32(at(0x10), params + 0x4C);
    g.st32(at(0x8), blocks);
    ctx->f[12] = g.ldf(params);
    ctx->f[13] = dt;
    call(rdram, ctx, runtime, 0x2B0168u,
         {solver, local(0x64) + 0x3C, local(0x60), bodies + 0x58, bodies + 0x30, bodies + 0x20, bodies, bodies + 8});
    g.st32(at(0x8C), solver + 0x118);
    g.st32(at(0x80), solver + 0x10C);
    g.stf(solver + 0x144, 200.0f);
    g.stf(solver + 0x124, g.ldf(params));
    g.st32(solver + 0x158, static_cast<uint32_t>(static_cast<int32_t>(g.ld32(params + 0x68)) >> 2) & 1);
    g.st32(solver + 0x14C, g.ld32(params + 0x58));
    g.st32(at(0x84), local(0x64) + 0x30);
    g.st32(solver + 0x134, 0);
    // the body set passes its parts by value (64-bit words at +0x00.. +0x57)
    auto part64 = [&](uint32_t o) { return g.ldu64(bodies + o); };
    setReg64(ctx, 4, part64(0x30));
    setReg(ctx, 5, solver + 0x118);
    setReg(ctx, 6, solver + 0x10C);
    setReg64(ctx, 7, part64(0x20));
    setReg64(ctx, 8, part64(0x28));
    setReg64(ctx, 9, part64(0x0));
    setReg64(ctx, 10, part64(0x8));
    setReg64(ctx, 11, part64(0x18));
    ctx->f[12] = g.ldf(params);
    call(rdram, ctx, runtime, 0x2B8978u);
    if (rowCount != 0)
    {
        g.st32(at(0x88), solver + 0x34);
        g.st32(at(0x94), solver + 0x40);
        call(rdram, ctx, runtime, 0x2C0EB8u,
             {local(0x6C), local(0x68), g.ld32(solver + 0x108), g.ld32(solver + 0xF4), solver + 0x34});
        g.st32(at(0xA0), solver + 0x4C);
        g.st32(at(0xA8), solver + 0x58);
        const uint32_t quads = g.ld32(solver + 0x68);
        g.st32(solver + 8, g.ld32(solver + 0xF4));
        g.st32(at(0x98), solver + 0x124);
        g.st32(at(0xBC), local(0x68) + 0x94);
        g.st32(at(0x78), local(0x64) + 0x18);
        g.st32(at(0xB8), local(0x68) + 0x88);
        g.st32(at(0xA4), local(0x64) + 0x54);
        g.st32(at(0xB0), solver + 0x70);
        g.st32(at(0x74), local(0x64) + 0xC);
        g.st32(at(0x7C), local(0x64) + 0x24);
        g.st32(at(0xAC), local(0x64) + 0x60);
        g.st32(at(0xB4), solver + 0x7C);
        g.st32(at(0x9C), local(0x64) + 0x48);
        g.st32(at(0xC0), solver + 0xAC);
        // params +0x64 added to every float of the solver's +0x68 quads
        const uint32_t quadsAt = g.ld32(solver + 0x64);
        for (uint32_t i = 0; i != quads; ++i)
            for (uint32_t e = quadsAt + 0x10 * i; e < quadsAt + 0x10 * i + 0x10; e += 4)
                g.stf(e, FPU_ADD_S(g.ldf(e), g.ldf(params + 0x64)));
        g.st32(solver + 0x128, 0);
        g.st32(at(0x0), local(0x8C));
        ctx->f[12] = FPU_DIV_S(1.0f, g.ldf(solver + 0x124));
        call(rdram, ctx, runtime, 0x2C1060u, {solver, local(0x88), local(0x94), local(0xA0), local(0xA8), solver + 0x64,
                                              solver + 0x1C, solver + 0x28});
        call(rdram, ctx, runtime, 0x2B5D68u, {local(0x68), solver, solver + 0xDC, solver + 0xE8});
        setReg(ctx, 2, solve);
        ctx->f[12] = g.ldf(solver + 0x124);
        call(rdram, ctx, runtime, solve,
             {local(0xBC), local(0x68), solver + 0x10, solver + 0x1C, solver + 0x28, local(0x8C), local(0x80)});
        // +0x88 = +0x28 x the mixer's +0x88, per float; +0x70 and +0x7C cleared
        {
            const uint32_t n = g.ld32(solver + 0x2C), clearB = g.ld32(solver + 0x7C), clearA = g.ld32(solver + 0x70);
            const uint32_t a = g.ld32(solver + 0x28), b = g.ld32(solver + 0x88), to = g.ld32(local(0x68) + 0x88);
            for (uint32_t o = 0; o != 0x10 * n; o += 0x10)
            {
                for (uint32_t k = 0; k < 0x10; k += 4)
                    g.stf(to + o + k, FPU_MUL_S(g.ldf(b + o + k), g.ldf(a + o + k)));
                for (uint32_t k = 0; k < 0x10; k += 4)
                    g.st32(clearA + o + k, 0);
                for (uint32_t k = 0; k < 0x10; k += 4)
                    g.st32(clearB + o + k, 0);
            }
        }
        // the first iterate pass
        // (a0 a1 a2 t2 t3, and the stack's +0 / +8 words)
        auto iteratePass = [&](uint32_t a0, uint32_t a1, uint32_t a2, uint32_t t2, uint32_t t3,
                               uint32_t w0, uint32_t w8) {
            g.st32(at(0x20), passes);
            g.st32(at(0x0), w0);
            g.st32(at(0x8), w8);
            g.st32(at(0x18), local(0x98));
            g.st32(at(0x10), solver);
            setReg(ctx, 2, local(0x98));
            setReg(ctx, 3, iterate);
            call(rdram, ctx, runtime, iterate, {a0, a1, a2, local(0x6C), local(0x68), local(0x8C), t2, t3});
        };
        g.st32(solver + 0x138, g.ld32(params + 4));
        g.stf(solver + 0x140, g.ldf(params + 0x5C));
        g.st32(gp - 0x704C, 0);
        iteratePass(local(0x64), local(0x78), local(0xA4), local(0x88), local(0x94), local(0xB8), local(0xB0));
        // the joints' rows out of the rows' matrix: column (index / 4) of the 3 x 4 blocks, per joint
        {
            const uint32_t from = local(0x60), rowsAt = local(0x64);
            const uint64_t head = g.ldu64(rowsAt + 0x18);
            const uint32_t tail = g.ld32(rowsAt + 0x20);
            g.stu64(at(0x30), head);
            g.st32(at(0x38), tail);
            const uint32_t n = g.ld32(from + 4);
            if (n != 0)
            {
                const uint32_t to = g.ld32(local(0x70)), list = g.ld32(from), matrix = local(0x30);
                for (uint32_t i = 0; i != n; ++i)
                {
                    const uint32_t src = ((g.ld32(list + 4 * i) >> 2) << 4) + matrix;
                    for (uint32_t k = 0; k < 4; ++k)
                        g.st32(to + 0x10 * i + 4 * k, g.ld32(src + 0xC * k));
                }
            }
        }
        g.st32(local(0x70) + 4, g.ld32(local(0x60) + 4));
        g.st32(solver + 0x138, g.ld32(params + 8));
        g.stf(solver + 0x140, g.ldf(params + 0x60));
        g.st32(gp - 0x704C, 1);
        setReg(ctx, 12, 1); // t4
        iteratePass(local(0x74), local(0x7C), local(0xAC), local(0xA0), local(0xA8), local(0xBC), local(0xB4));
        g.st32(at(0x0), local(0x64));
        setReg64(ctx, 4, part64(0x48));
        setReg(ctx, 5, local(0x84));
        setReg(ctx, 6, local(0x90));
        setReg(ctx, 7, local(0x9C));
        setReg64(ctx, 8, part64(0x30));
        setReg64(ctx, 9, solver64);
        setReg(ctx, 10, local(0xC0));
        setReg(ctx, 11, local(0x74));
        call(rdram, ctx, runtime, 0x2B53E8u);
        setReg64(ctx, 4, part64(0x40));
        setReg(ctx, 5, local(0x84));
        setReg64(ctx, 6, part64(0x48));
        setReg(ctx, 7, local(0x8C));
        call(rdram, ctx, runtime, 0x2B8220u);
    }
    setReg64(ctx, 4, part64(0x0));
    setReg64(ctx, 5, part64(0x10));
    setReg(ctx, 6, local(0x84));
    setReg64(ctx, 7, part64(0x50));
    setReg64(ctx, 8, part64(0x18));
    ctx->f[12] = 1.0f;
    call(rdram, ctx, runtime, 0x2BE8C8u);
    setReg64(ctx, 4, part64(0x8));
    setReg64(ctx, 5, part64(0x40));
    ctx->f[12] = g.ldf(params);
    call(rdram, ctx, runtime, 0x2BEC98u);
    // contact bodies moving into their normal get pushed back out along it
    if (g.ld32(g.ld32(bodies + 0x54) + 4) != 0)
    {
        const float below = asFloat(0x80800000u), tiny = asFloat(0x00800000u);
        for (uint32_t i = 0; i < g.ld32(g.ld32(bodies + 0x54) + 4); ++i)
        {
            const uint32_t id = g.ld32(g.ld32(g.ld32(bodies + 0x54)) + 4 * i);
            const uint32_t normal = g.ld32(local(0x64) + 0x30) + 0x20 * i, v = (id << 5) + g.ld32(bodies + 0x30);
            const float xy = FPU_ADD_S(FPU_MUL_S(g.ldf(v), g.ldf(normal)), FPU_MUL_S(g.ldf(v + 4), g.ldf(normal + 4)));
            ctx->f[0] = FPU_MUL_S(g.ldf(v + 8), g.ldf(normal + 8));
            const float dot = FPU_ADD_S(xy, ctx->f[0]);
            if (setCC(ctx, FPU_C_LE_S(below, dot)))
                continue;
            call(rdram, ctx, runtime, 0x2B4830u, {at(0x40), v});
            const uint32_t vel = (id << 5) + g.ld32(bodies + 8);
            const uint32_t rec = mult(id, 0x30) + g.ld32(bodies + 0x20);
            const float ux = g.ldf(at(0x40)), uy = g.ldf(at(0x44)), uz = g.ldf(at(0x48));
            const float uvXY = FPU_ADD_S(FPU_MUL_S(ux, g.ldf(vel)), FPU_MUL_S(uy, g.ldf(vel + 4)));
            const float d = FPU_ADD_S(uvXY, FPU_MUL_S(uz, g.ldf(vel + 8)));
            const float q = FPU_ADD_S(FPU_DIV_S(FPU_ADD_S(dot, dot), g.ldf(rec + 0xC)), FPU_MUL_S(d, d));
            float push;
            if (setCC(ctx, FPU_C_LE_S(q, tiny)))
                push = FPU_SUB_S(0.0f, d);
            else
            {
                push = FPU_SQRT_S(q);
                if (setCC(ctx, FPU_C_LT_S(d, 0.0f)))
                    push = FPU_NEG_S(push);
                push = FPU_SUB_S(push, d);
            }
            const float vx = g.ldf(vel), vy = g.ldf(vel + 4), vz = g.ldf(vel + 8);
            g.stf(vel, FPU_ADD_S(vx, FPU_MUL_S(g.ldf(at(0x40)), push)));
            g.stf(vel + 4, FPU_ADD_S(vy, FPU_MUL_S(g.ldf(at(0x44)), push)));
            ctx->f[0] = FPU_MUL_S(g.ldf(at(0x48)), push);
            g.stf(vel + 8, FPU_ADD_S(vz, ctx->f[0]));
        }
    }
    // clear the listed bodies' two vectors
    g.stu64(at(0x50), part64(0x30));
    const uint32_t list = local(0x54), vectors = local(0x50);
    uint32_t v0 = g.ld32(list + 4);
    if (v0 != 0)
    {
        uint32_t i = 0;
        do
        {
            v0 = (g.ld32(g.ld32(list) + 4 * i) << 5) + vectors;
            for (const uint32_t o : {0x8u, 0x4u, 0x0u, 0x14u, 0x18u, 0x10u})
                g.st32(v0 + o, 0);
        } while (++i != g.ld32(list + 4));
    }
    ret(ctx, v0);
}
} // namespace fn_002b07f0

// ===== 0x2B15A0 SolveIslandGroups (was 002b15a0_SolveIslandGroups.cpp) =====
// 0x2B15A0 SolveIslandGroups (world): runs the solver (0x2B07F0) over the island groups at world+0xC4 (+4 count, +0x10 records of 0x28 with the
// row count at +0x1C), taking as many groups at a time as fit in world+0x48 rows. The solver's array pointers (solver at
// world+0x70 -> +0 -> +0x10, twelve 8-byte slots from +0) are copied to a stack table whose second words point at a
// rows-left record (+0x58 table + +0x5C used, +0x60 - used); +0x5C grows by what each run used. Returns world, or 0 when
// a group alone does not fit
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b15a0 {
PS2X_DECOMP(0x2B15A0, SolveIslandGroups, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x140);
    const uint32_t world = arg(ctx, 0), groups = world + 0xC4;
    const uint32_t sp = frame.at(0), table = sp + 0x20, rowsLeft = sp + 0x78, info = sp + 0x90;
    const uint32_t solver = g.ld32(g.ld32(g.ld32(world + 0x70)) + 0x10);
    g.st32(solver + 0x5C, 0);
    // the slot order the game copies in (the 0x38 slot is not used)
    static const uint32_t kSlots[] = {0x00, 0x08, 0x10, 0x40, 0x50, 0x18, 0x20, 0x28, 0x30, 0x48};
    for (uint32_t slot : kSlots)
    {
        g.stu64(table + slot, g.ldu64(solver + slot));
        g.st32(table + slot + 4, rowsLeft);
    }
    if (g.ld32(groups + 4) == 0)
    {
        ret(ctx, world);
        return;
    }
    uint32_t first = 0;
    do
    {
        const uint32_t count = g.ld32(groups + 4);
        uint32_t rows = 0, taken = 0;
        if (first != count)
        {
            const uint32_t records = g.ld32(groups + 0x10), limit = g.ld32(world + 0x48);
            uint32_t at = records + first * 0x28 + 0x1C;
            if (!(limit < g.ld32(at)))
            {
                rows = g.ld32(at);
                taken = 1;
                for (uint32_t i = first + 1; i != count; ++i)
                {
                    at += 0x28;
                    const uint32_t next = g.ld32(at);
                    if (limit < rows + next)
                        break;
                    rows += next;
                    ++taken;
                }
            }
        }
        if (taken == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(info + 4, taken);
        g.st32(info, g.ld32(groups));
        const uint32_t body = g.ld32(g.ld32(world + 0x70));
        const uint32_t used = g.ld32(solver + 0x5C);
        const uint32_t rowAt = g.ld32(solver + 0x58) + used * 4, left = g.ld32(solver + 0x60) - used;
        g.st32(sp, world);
        const uint32_t start = first * 0x28;
        first += taken;
        const uint32_t step = g.ld32(world + 0x404);
        g.stu64(sp + 8, g.ldu64(world + 0xF4));
        g.st32(sp + 0x10, step);
        g.st32(sp + 0x18, world + 0x408);
        g.st32(rowsLeft, rowAt);
        g.st32(info + 0x10, g.ld32(groups + 0x10) + start);
        ctx->f[12] = fbits(g.ld32(body + 0xC));
        g.st32(rowsLeft + 8, left);
        jal(rdram, ctx, runtime, 0x2B07F0u, {table, world + 0x9C, world + 0x168, world + 0xFC, world + 0x2C4, world + 0x364, world + 0xA8, info});
        g.st32(solver + 0x5C, g.ld32(solver + 0x5C) + g.ld32(rowsLeft + 4));
    } while (first != g.ld32(groups + 4));
    ret(ctx, world);
}
} // namespace fn_002b15a0

// ===== 0x2B1820 PlaceOnLink (was 002b1820_PlaceOnLink.cpp) =====
// 0x2B1820 PlaceOnLink (world, index, point): entry index of world's 12-byte link table ([world+0x10]: object, joint ref, matrix). Gets
// the object's point (0x2A9218 (object, 0, point)), moves it by the entry's matrix (4x3, translation +0x30), adds its distance
// to the joint ([ref] +0x10's node table, node [ref+4], 64 bytes each, position +0x30) to point +0xC and then puts point on
// the joint. Returns point (0 when the object gave none)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b1820 {
PS2X_DECOMP(0x2B1820, PlaceOnLink, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = frame.at(0);
    const uint32_t world = arg(ctx, 0), index = arg(ctx, 1), point = arg(ctx, 2);
    const auto entry = [&] { return g.ld32(world + 0x10) + index * 12; };
    const uint32_t ref = g.ld32(entry() + 4), object = g.ld32(entry());
    const uint32_t owner = g.ld32(ref);
    const uint32_t nodes = g.ld32(owner + 0x10);
    const uint32_t joint = g.ld32(nodes) + (g.ld32(ref + 4) << 6);
    setReg(ctx, 7, owner);           // a3 and t0: what the game leaves there
    setReg(ctx, 8, nodes);
    if (jal(rdram, ctx, runtime, 0x2A9218u, {object, 0, point}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t matrix = g.ld32(entry() + 8);
    const auto m = [&](uint32_t i) { return fbits(g.ld32(matrix + i * 4)); };
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    const float px = ld(point), py = ld(point + 4), pz = ld(point + 8);
    const float x = add_s(add_s(mul_s(px, m(0)), mul_s(py, m(4))), mul_s(pz, m(8)));
    st(sp, x);
    const float y = add_s(add_s(mul_s(px, m(1)), mul_s(py, m(5))), mul_s(pz, m(9)));
    st(sp + 4, y);
    const float z = add_s(add_s(mul_s(px, m(2)), mul_s(py, m(6))), mul_s(pz, m(10)));
    st(sp + 8, z);
    const float wx = add_s(x, m(12)), wy = add_s(y, m(13)), wz = add_s(z, m(14));
    st(point, wx);
    st(point + 4, wy);
    st(point + 8, wz);
    const float dx = sub_s(ld(joint + 0x30), wx), dy = sub_s(ld(joint + 0x34), wy), dz = sub_s(ld(joint + 0x38), wz);
    const float distance = sqrt_s(add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz)));
    const float total = add_s(ld(point + 0xC), distance);
    st(point + 0xC, total);
    for (uint32_t i = 0; i < 12; i += 4)
        g.st32(point + i, g.ld32(joint + 0x30 + i));
    ctx->f[0] = distance;
    ctx->f[1] = total;
    ret(ctx, point);
}
} // namespace fn_002b1820

// ===== 0x2B19A8 IsWorldLinkVisible (was 002b19a8_IsWorldLinkVisible.cpp) =====
// 0x2B19A8 IsWorldLinkVisible (cam, world): 1 when world's flags (+8) have bit 4; 0 unless they have bit 8. Otherwise over its +0xC link entries
// (12 bytes at +0x10: object, joint ref): for each object with a point (0x2A9218 (object, 0, &point); point +0xC radius)
// the reach r = |joint position| + |joint +0x10| * (|ref +8| + radius) (the scale is 0 for a lone type-2 object whose |ref +8|
// is under half the radius) times cam +0; returns 1 for the first one where both half of (object method +0x24's answer +
// 2 * its +0x4C) and radius * cam +0x1C are below that reach, else 0
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b19a8 {
PS2X_DECOMP(0x2B19A8, IsWorldLinkVisible, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xD0);
    const uint32_t sp = frame.at(0);
    const uint32_t cam = arg(ctx, 0), world = arg(ctx, 1);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const uint32_t flags = g.ld32(world + 8);
    if (flags & 4)
    {
        ret(ctx, 1);
        return;
    }
    if ((flags & 8) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t count = g.ld16(world + 0xC);
    const float half = fbits(0x3F000000u);
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t entry = g.ld32(world + 0x10) + i * 12;
        const uint32_t obj = g.ld32(entry), ref = g.ld32(entry + 4);
        jal(rdram, ctx, runtime, 0x2A9218u, {obj, 0, sp}); // the object's point (radius at +0xC)
        if (reg64(ctx, 2) == 0)
            continue;
        const auto joint = [&]() { return g.ld32(g.ld32(g.ld32(ref) + 0x10) + 8) + g.ld32(ref + 4) * 32; };
        jal(rdram, ctx, runtime, 0x24EAA0u, {joint()});
        const float place = ctx->f[0];
        jal(rdram, ctx, runtime, 0x24EAA0u, {joint() + 0x10});
        const float scale = ctx->f[0];
        jal(rdram, ctx, runtime, 0x24EAA0u, {ref + 8});
        const float offset = ctx->f[0];
        float f0;
        if (count == 1 && g.ld16(g.ld32(obj + 0x5C)) == 2 && lt_s(offset, mul_s(ld(sp + 0xC), half)))
            f0 = mul_s(scale, 0.0f);
        else
            f0 = mul_s(scale, add_s(offset, ld(sp + 0xC)));
        const uint32_t method = g.ld32(g.ld32(obj + 0x5C) + 0x24);
        const float reach = mul_s(ld(cam), add_s(place, f0));
        setReg(ctx, 4, obj);
        jal(rdram, ctx, runtime, method);
        const float size = ld(obj + 0x4C), far = mul_s(ld(sp + 0xC), ld(cam + 0x1C));
        ctx->f[0] = add_s(ctx->f[0], add_s(size, size));
        if (lt_s(mul_s(ctx->f[0], half), reach) && lt_s(far, reach))
        {
            ret(ctx, 1);
            return;
        }
    }
    ret(ctx, 0);
}
} // namespace fn_002b19a8

// ===== 0x2B1B88 StepPhysicsWorld_2B1B88 (was 002b1b88_StepPhysicsWorld_2B1B88.cpp) =====
// 0x2B1B88 StepPhysicsWorld_2B1B88(world): one physics step. world: +0 dt, +0x20 the last row index, +0x2C the
// object list it builds, +0x30 position rows (12 bytes), +0x34 orientation rows (16), +0x38 box rows (32), +0x3C
// dt rows (4), +0x40 the u16 first row per group, +0x70 -> -> the body set (+0x10 its integrate block, +0x44 the
// group count), +0x74 / +0x78 the object list and count, +0xC8 / +0xD4 islands (0x28 bytes: +0 objects, +0xC
// count, +0x18 flags). Clears the group rows; for each island not flagged 3, gives each visible object
// (IsWorldLinkVisible_2B19A8) whose parts (+0xC u16) still fit before +0x20 its rows from 1 on (by its group,
// +0x20 u16); keeps the objects with rows; copies each part body's position (record +0x30) and orientation into
// the rows with dt; IntegrateBodies_2BE530; calls each awake island object's +0x20 and +0x1C methods (flag 1 =
// asleep); then for each kept object places each part (PlaceOnLink_2B1820), boxes it (BoxAroundSegment_2B42E0),
// writes its record (rotation from the orientation: 2 / |q|^2, flag 3 at +0xC, the position at +0x30) and
// orientation, joins the boxes (BoxUnion_2B4168), calls its +0x20 method and SetItemBit_2AD1F8 (+0x24, the object,
// the box); then GatherBodyPairs_2ACCB8 (count to world +0x84), CollidePairList_2CB858, BeginAndRunEffect_2D2E08,
// and for each kept object IntegrateBodyOrientation_2BE220 per part (with the object's first dt row for all of
// them) and its +0x20 / +0x1C methods. v0 = world. The argument registers the callees see (a3 and t2 too) are left
// as the game leaves them.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002b1b88 {
PS2X_DECOMP(0x2B1B88, StepPhysicsWorld_2B1B88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t world = arg(ctx, 0);
    const uint64_t world64 = reg64(ctx, 4);
    const Frame frame(ctx, 0x160);
    auto at = [&](uint32_t o) { return frame.at(o); };
    auto setLoHi = [&](uint64_t v) {
        ctx->lo = sext(static_cast<uint32_t>(v));
        ctx->hi = sext(static_cast<uint32_t>(v >> 32));
    };
    auto mult = [&](uint32_t a, uint32_t b) {
        setLoHi(static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b)));
        return static_cast<uint32_t>(ctx->lo);
    };
    auto madd = [&](uint32_t a, uint32_t b) { // after an mtlo of the row base
        const uint64_t hiLo = static_cast<uint64_t>(static_cast<uint32_t>(ctx->hi)) << 32;
        const uint64_t acc = hiLo | static_cast<uint32_t>(ctx->lo);
        setLoHi(acc + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b)));
        return static_cast<uint32_t>(ctx->lo);
    };
    auto method = [&](uint32_t obj, uint32_t slot) { // obj->vtable[slot](obj)
        const uint32_t vtable = g.ld32(obj), fn = g.ld32(vtable + slot);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {obj});
    };
    auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t a = g.ldu64(from);
        const uint32_t b = g.ld32(from + 8);
        g.stu64(to, a);
        g.st32(to + 8, b);
    };
    auto copy16 = [&](uint32_t to, uint32_t from) {
        const uint64_t a = g.ldu64(from), b = g.ldu64(from + 8);
        g.stu64(to, a);
        g.stu64(to + 8, b);
    };
    auto island = [&](uint32_t i) { return g.ld32(world + 0xD4) + 0x28 * i; };
    auto partBody = [&](uint32_t obj, uint32_t k) { return g.ld32(g.ld32(obj + 0x10) + 0xC * k + 4); };
    // a body's record tables: +0 the 64-byte records, +0x10 the 16-byte ones
    auto bodyRecords = [&](uint32_t body) { return g.ld32(g.ld32(body) + 0x10); };
    const uint32_t marks = g.ld32(world + 0x40);
    g.st32(at(0x8C), marks);
    for (const uint32_t o : {0x7Cu, 0x80u, 0x84u, 0x88u, 0x70u})
        g.st32(at(o), 0);
    g.st32(at(0x74), 1); // the next free row
    const uint32_t groups = g.ld32(g.ld32(g.ld32(world + 0x70)) + 0x44);
    call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(at(0x8C)), 0, groups * 2});
    setReg(ctx, 7, g.ld32(world + 0x74)); // a3, which the visibility test sees
    g.st32(at(0x78), g.ld32(world + 0x74));
    // rows for the visible objects of each island not flagged 3
    for (uint32_t i = 0; i < g.ld32(world + 0xC8); ++i)
    {
        setReg(ctx, 10, 0x28); // t2
        const uint32_t e = mult(i, 0x28) + g.ld32(world + 0xD4);
        if (g.ld32(e + 0x18) & 3)
            continue;
        g.st32(at(0x78), g.ld32(e));
        if (g.ld32(e + 0xC) == 0)
            continue;
        mult(i, 0x28);
        uint32_t list = g.ld32(e);
        for (uint32_t k = 0; k < g.ld32(island(i) + 0xC); ++k, list += 4)
        {
            if (call(rdram, ctx, runtime, 0x2B19A8u, {world, g.ld32(list)}) != 0)
            {
                const uint32_t obj = g.ld32(list), next = g.ld32(at(0x74)), parts = g.ld16(obj + 0xC);
                if (!(g.ld32(world + 0x20) < parts + next - 1))
                {
                    g.st32(at(0x70), g.ld32(at(0x70)) + 1);
                    g.st16(g.ld32(at(0x8C)) + 2 * g.ld16(obj + 0x20), static_cast<uint16_t>(next));
                    g.st32(at(0x74), parts + next);
                }
            }
            g.st32(at(0x78), g.ld32(at(0x78)) + 4);
        }
    }
    if (g.ld32(world + 0xC8) != 0)
        setReg(ctx, 10, 0x28);
    if (g.ld32(at(0x70)) != 0)
    {
        for (const uint32_t o : {0x2Cu, 0x30u, 0x34u, 0x38u, 0x3Cu})
            g.st32(at(0x78 + o - 0x2C), g.ld32(world + o));
        // keep the objects that got rows (a count with the top bit set would run on: the game's loop is unrolled by 4)
        const uint32_t count = g.ld32(world + 0x78), from = g.ld32(world + 0x74);
        uint32_t out = g.ld32(at(0x78));
        for (uint32_t i = 0; i < count; ++i)
        {
            const uint32_t obj = g.ld32(from + 4 * i);
            if (g.ld16(g.ld32(at(0x8C)) + 2 * g.ld16(obj + 0x20)) != 0)
            {
                g.st32(out, obj);
                out += 4;
            }
        }
        // each kept object's part bodies into its rows: position, orientation, dt
        for (uint32_t j = 0; j < g.ld32(at(0x70));)
        {
            const uint32_t slotAt = 4 * j + g.ld32(at(0x78));
            g.st32(at(0x98), ++j);
            const uint32_t obj0 = g.ld32(slotAt);
            const uint32_t parts = g.ld16(obj0 + 0xC), row = g.ld16(g.ld32(at(0x8C)) + 2 * g.ld16(obj0 + 0x20));
            if (parts == 0)
                continue;
            ctx->lo = sext(g.ld32(at(0x7C)));
            const uint32_t pos = madd(row, 0xC), dt = 4 * row + g.ld32(at(0x88)), turn = 16 * row + g.ld32(at(0x80));
            for (uint32_t k = 0; k < parts; ++k)
            {
                const uint32_t body = partBody(g.ld32(slotAt), k);
                copy12(pos + 0xC * k, g.ld32(bodyRecords(body)) + (g.ld32(body + 4) << 6) + 0x30);
                copy16(turn + 0x10 * k, g.ld32(bodyRecords(body) + 0x10) + (g.ld32(body + 4) << 4));
                g.stf(dt + 4 * k, g.ldf(world));
            }
        }
    }
    // integrate the bodies
    {
        const uint32_t block = g.ld32(g.ld32(g.ld32(world + 0x70)) + 0x10);
        setReg64(ctx, 8, g.ldu64(block + 0x18));
        setReg64(ctx, 4, g.ldu64(block + 0x0));
        setReg64(ctx, 5, g.ldu64(block + 0x10));
        setReg64(ctx, 6, g.ldu64(block + 0x8));
        setReg64(ctx, 7, g.ldu64(block + 0x50));
        ctx->f[12] = g.ldf(world);
        call(rdram, ctx, runtime, 0x2BE530u);
    }
    // the awake islands' objects: their +0x20 and +0x1C methods
    if (g.ld32(world + 0xC8) != 0)
    {
        mult(0, 0x28);
        for (uint32_t i = 0; i < g.ld32(world + 0xC8);)
        {
            const uint32_t e = static_cast<uint32_t>(ctx->lo) + g.ld32(world + 0xD4);
            g.st32(at(0x98), i + 1);
            if (!(g.ld32(e + 0x18) & 1) && g.ld32(e + 0xC) != 0)
            {
                mult(i, 0x28);
                for (uint32_t k = 0; k < g.ld32(island(i) + 0xC); ++k)
                {
                    const uint32_t obj = g.ld32(g.ld32(island(i)) + 4 * k);
                    method(obj, 0x20);
                    method(obj, 0x1C);
                }
            }
            i = g.ld32(at(0x98));
            if (i < g.ld32(world + 0xC8))
                mult(i, 0x28);
        }
    }
    if (g.ld32(at(0x70)) == 0)
    {
        setReg64(ctx, 2, world64);
        retVoid(ctx);
        return;
    }
    // place each kept object's parts: box them, write their records, join the boxes (at sp +0)
    for (uint32_t j = 0; j < g.ld32(at(0x70));)
    {
        g.st32(at(0x9C), 4 * j);
        const uint32_t slotAt = 4 * j + g.ld32(at(0x78));
        g.st32(at(0x98), ++j);
        const uint32_t obj0 = g.ld32(slotAt);
        const uint32_t parts = g.ld16(obj0 + 0xC), row = g.ld16(g.ld32(at(0x8C)) + 2 * g.ld16(obj0 + 0x20));
        if (parts != 0)
        {
            ctx->lo = sext(g.ld32(at(0x7C)));
            g.st32(at(0x90), slotAt);
            uint32_t pos = madd(row, 0xC);
            uint32_t box = 32 * row + g.ld32(at(0x84));
            g.st32(at(0x94), at(0x20));
            g.st32(at(0xA0), 0);
            uint32_t turn = 16 * row + g.ld32(at(0x80));
            uint32_t placed = 0;
            for (uint32_t k = 0; k < parts; ++k, box += 0x20, pos += 0xC, turn += 0x10)
            {
                if (call(rdram, ctx, runtime, 0x2B1820u, {g.ld32(g.ld32(at(0x90))), k, g.ld32(at(0x94))}) != 0)
                {
                    ctx->f[12] = g.ldf(at(0x2C));
                    call(rdram, ctx, runtime, 0x2B42E0u, {box, pos, g.ld32(at(0x94))});
                    setReg(ctx, 10, g.ld32(at(0xA0)));
                    const uint32_t body = g.ld32(g.ld32(g.ld32(g.ld32(at(0x90))) + 0x10) + g.ld32(at(0xA0)) + 4);
                    // the rotation: s = 2 / |q|^2, then the products the game keeps at sp +0x30..+0x68
                    const float x = g.ldf(turn), y = g.ldf(turn + 4), z = g.ldf(turn + 8), w = g.ldf(turn + 0xC);
                    const float xyz2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
                    const float len2 = FPU_ADD_S(FPU_MUL_S(w, w), xyz2);
                    const float s = FPU_DIV_S(2.0f, len2);
                    const float xs = FPU_MUL_S(x, s), ys = FPU_MUL_S(y, s), zs = FPU_MUL_S(z, s);
                    g.stf(at(0x30), xs);
                    g.stf(at(0x34), ys);
                    g.stf(at(0x38), zs);
                    g.stf(at(0x40), FPU_MUL_S(xs, w));
                    g.stf(at(0x44), FPU_MUL_S(ys, w));
                    g.stf(at(0x48), FPU_MUL_S(zs, w));
                    const uint32_t records = g.ld32(bodyRecords(body));
                    const uint32_t rec = (g.ld32(body + 4) << 6) + records;
                    g.stf(at(0x50), FPU_MUL_S(x, xs));
                    g.stf(at(0x54), FPU_MUL_S(y, ys));
                    g.stf(at(0x58), FPU_MUL_S(z, zs));
                    const float yyzz = FPU_ADD_S(g.ldf(at(0x54)), g.ldf(at(0x58)));
                    g.stf(at(0x60), FPU_MUL_S(y, zs));
                    g.stf(at(0x64), FPU_MUL_S(z, xs));
                    g.stf(at(0x68), FPU_MUL_S(x, ys));
                    auto sp = [&](uint32_t o) { return g.ldf(at(o)); };
                    g.stf(rec + 0x0, FPU_SUB_S(1.0f, yyzz));
                    g.stf(rec + 0x4, FPU_ADD_S(sp(0x68), sp(0x48)));
                    g.stf(rec + 0x8, FPU_SUB_S(sp(0x64), sp(0x44)));
                    g.stf(rec + 0x10, FPU_SUB_S(sp(0x68), sp(0x48)));
                    g.stf(rec + 0x14, FPU_SUB_S(1.0f, FPU_ADD_S(sp(0x58), sp(0x50))));
                    g.stf(rec + 0x18, FPU_ADD_S(sp(0x60), sp(0x40)));
                    g.stf(rec + 0x20, FPU_ADD_S(sp(0x64), sp(0x44)));
                    g.st32(rec + 0xC, 3);
                    g.stf(rec + 0x24, FPU_SUB_S(sp(0x60), sp(0x40)));
                    g.st32(rec + 0x30, 0);
                    g.st32(rec + 0x34, 0);
                    g.st32(rec + 0x38, 0);
                    g.stf(rec + 0x28, FPU_SUB_S(1.0f, FPU_ADD_S(sp(0x50), sp(0x54))));
                    ++placed;
                    setReg(ctx, 5, 1); // a1, as the game leaves it when no join follows
                    copy12((g.ld32(body + 4) << 6) + records + 0x30, pos);
                    const uint64_t q0 = g.ldu64(turn), q1 = g.ldu64(turn + 8);
                    setReg64(ctx, 10, q0); // t2 / t4 keep the orientation's halves
                    setReg64(ctx, 12, q1);
                    const uint32_t to = g.ld32(bodyRecords(body) + 0x10) + (g.ld32(body + 4) << 4);
                    g.stu64(to, q0);
                    g.stu64(to + 8, q1);
                    if (placed == 1)
                        for (uint32_t o = 0; o < 0x20; o += 8)
                            g.st64(at(o), g.ld64((box & ~0xFu) + (o & 0x10) + (o & 8)));
                    else
                        call(rdram, ctx, runtime, 0x2B4168u, {at(0), at(0), box});
                }
                g.st32(at(0xA0), g.ld32(at(0xA0)) + 0xC);
                setReg(ctx, 6, g.ld32(at(0xA0))); // a2
            }
        }
        else
            setReg(ctx, 5, g.ld32(at(0x8C))); // a1 still holds the group rows
        const uint32_t slot = g.ld32(at(0x9C)) + g.ld32(at(0x78));
        setReg(ctx, 7, g.ld32(at(0x9C)));
        setReg(ctx, 10, g.ld32(at(0x78)));
        method(g.ld32(slot), 0x20);
        const uint32_t obj = g.ld32(slot);
        call(rdram, ctx, runtime, 0x2AD1F8u, {g.ld32(obj + 0x24), obj, at(0)});
    }
    // pairs, contacts, effects
    {
        const uint32_t bodies = g.ld32(g.ld32(world + 0x70));
        const uint32_t kept = g.ld32(at(0x78)), keptCount = g.ld32(at(0x70));
        const uint32_t pairs = call(rdram, ctx, runtime, 0x2ACCB8u,
                                    {bodies, kept, keptCount, g.ld32(world + 0x80), g.ld32(world + 0x88), 0xF});
        g.st32(world + 0x84, pairs);
        auto rows = [&](uint32_t o) { return g.ld32(at(o)); };
        const uint32_t list = g.ld32(world + 0x80);
        call(rdram, ctx, runtime, 0x2CB858u, {world, list, pairs, rows(0x8C), rows(0x84), rows(0x88), rows(0x74)});
        call(rdram, ctx, runtime, 0x2D2E08u,
             {world, rows(0x78), rows(0x70), rows(0x8C), rows(0x84), rows(0x88), rows(0x74)});
    }
    // turn each kept object's part bodies (all with the object's first dt row), then its +0x20 / +0x1C methods
    for (uint32_t j = 0; j < g.ld32(at(0x70));)
    {
        g.st32(at(0x9C), 4 * j);
        const uint32_t slotAt = 4 * j + g.ld32(at(0x78));
        g.st32(at(0x98), ++j);
        const uint32_t obj0 = g.ld32(slotAt);
        const uint32_t parts = g.ld16(obj0 + 0xC), row = g.ld16(g.ld32(at(0x8C)) + 2 * g.ld16(obj0 + 0x20));
        const uint32_t dt = 4 * row + g.ld32(at(0x88));
        for (uint32_t k = 0; k < parts; ++k)
        {
            const uint32_t body = partBody(g.ld32(slotAt), k);
            ctx->f[12] = g.ldf(dt);
            call(rdram, ctx, runtime, 0x2BE220u, {g.ld32(g.ld32(g.ld32(world + 0x70)) + 0x10), g.ld32(body + 4)});
        }
        const uint32_t slot = g.ld32(at(0x9C)) + g.ld32(at(0x78));
        if (parts == 0)
            setReg(ctx, 5, obj0); // a1 still holds the object
        setReg(ctx, 7, g.ld32(at(0x9C)));
        setReg(ctx, 10, g.ld32(at(0x78)));
        method(g.ld32(slot), 0x20);
        method(g.ld32(slot), 0x1C);
    }
    setReg64(ctx, 2, world64);
    retVoid(ctx);
}
} // namespace fn_002b1b88

// ===== 0x2B2808 CheckIslandsAtRest (was 002b2808_CheckIslandsAtRest.cpp) =====
// 0x2B2808 CheckIslandsAtRest (world): for each island (world+0xD4, 0x28 bytes, world+0xC8 of them) without flags 3 at +0x18, tells 0x2AD0B8
// (body+0x24, body, moving) for each of its bodies (+0 list, +0xC count) whether it is moving: a body with bit 0 of +8 is at
// rest when every part (+0x10 list of 0xC, count at +0xC halfword) has its two velocity vectors (part's shape +8 and +0x40
// tables, 32-byte rows) within the squared limits world+0xC/+0x10 and +0x14/+0x18. Returns world
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b2808 {
PS2X_DECOMP(0x2B2808, CheckIslandsAtRest, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t world = arg(ctx, 0);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto lenSq = [&](uint32_t v) { return add_s(add_s(mul_s(ld(v), ld(v)), mul_s(ld(v + 4), ld(v + 4))), mul_s(ld(v + 8), ld(v + 8))); };
    const float limitA = mul_s(ld(world + 0xC), ld(world + 0xC)), limitD = mul_s(ld(world + 0x18), ld(world + 0x18));
    const float limitB = mul_s(ld(world + 0x10), ld(world + 0x10)), limitC = mul_s(ld(world + 0x14), ld(world + 0x14));
    ctx->f[0] = ld(world + 0x14);
    for (uint32_t i = 0; i < g.ld32(world + 0xC8); ++i)
    {
        const uint32_t island = g.ld32(world + 0xD4) + i * 0x28;
        if (g.ld32(island + 0x18) & 3)
            continue;
        for (uint32_t j = 0; j < g.ld32(island + 0xC); ++j)
        {
            const uint32_t body = g.ld32(g.ld32(island) + j * 4);
            uint32_t still = g.ld32(body + 8) & 1;
            const uint32_t parts = g.ld16(body + 0xC);
            if (still != 0 && parts != 0)
            {
                uint32_t part = g.ld32(body + 0x10) + 4;
                for (uint32_t n = 0; n < parts; ++n, part += 0xC)
                {
                    const uint32_t ref = g.ld32(part);
                    const uint32_t row = g.ld32(ref + 4) * 32, shape = g.ld32(g.ld32(ref) + 0x10);
                    const uint32_t a = row + g.ld32(shape + 8), b = row + g.ld32(shape + 0x40);
                    if (lt_s(limitA, lenSq(a)) || lt_s(limitB, lenSq(a + 0x10)) || lt_s(limitC, lenSq(b)) || lt_s(limitD, lenSq(b + 0x10)))
                    {
                        still = 0;
                        break;
                    }
                }
            }
            jal(rdram, ctx, runtime, 0x2AD0B8u, {g.ld32(body + 0x24), body, still ^ 1});
        }
    }
    ret(ctx, world);
}
} // namespace fn_002b2808

// ===== 0x2B2A38 CreateObject424 (was 002b2a38_CreateObject424.cpp) =====
// 0x2B2A38 CreateObject424 (a, b, x f12): allocates 0x424 bytes (alloc hook 0x7310D0, tag 0x30900) and returns
// 0x2AE720(object, a, b, x), unchecked as in the game
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002b2a38 {
PS2X_DECOMP(0x2B2A38, CreateObject424, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kAllocTagged = 0x7310DCu;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const float x = farg(ctx, 0);
    const uint32_t obj = jal(rdram, ctx, runtime, g.ld32(kAllocHook), {0x424u, 0x30900u});
    ctx->f[12] = x;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2AE720u, {obj, a, b})), retVoid(ctx));
}
} // namespace fn_002b2a38

// ===== 0x2B2AA8 DestroyObject2B2AA8 (was 002b2aa8_DestroyObject2B2AA8.cpp) =====
// 0x2B2AA8 DestroyObject2B2AA8 (obj): 0x2C5180(obj + 0x37C), 0x2B4B40(obj->+0x40C), 0x2B4B40(obj->+0x418), then the free hook
// (0x7310D4)(obj); returns 1
#include "decomp_d.h"
namespace fn_002b2aa8 {
PS2X_DECOMP(0x2B2AA8, DestroyObject2B2AA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kHook3 = 0x7310DCu;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2C5180u, {obj + 0x37C});
    jal(rdram, ctx, runtime, 0x2B4B40u, {g.ld32(obj + 0x40C)});
    jal(rdram, ctx, runtime, 0x2B4B40u, {g.ld32(obj + 0x418)});
    jal(rdram, ctx, runtime, g.ld32(kFreeHook), {obj});
    ret(ctx, 1);
}
} // namespace fn_002b2aa8

// ===== 0x2B2AF8 SetFloat (was 002b2af8_SetFloat.cpp) =====
// 0x2B2AF8 SetFloat (p, f12): *p = f12; returns p
#include "decomp_d.h"
namespace fn_002b2af8 {
PS2X_DECOMP(0x2B2AF8, SetFloat, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    g.stf(p, farg(ctx, 0));
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_002b2af8

// ===== 0x2B2B20 Call2D2BB0IfActive (was 002b2b20_Call2D2BB0IfActive.cpp) =====
// 0x2B2B20 Call2D2BB0IfActive (obj): calls 0x2D2BB0(obj) when obj->+0x70->+0xC is set; returns obj
#include "decomp_d.h"
namespace fn_002b2b20 {
PS2X_DECOMP(0x2B2B20, Call2D2BB0IfActive, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(g.ld32(obj + 0x70) + 0xC) != 0)
        jal(rdram, ctx, runtime, 0x2D2BB0u);
    ret(ctx, obj);
}
} // namespace fn_002b2b20

// ===== 0x2B2B68 UpdateWorldStep (was 002b2b68_UpdateWorldStep.cpp) =====
// 0x2B2B68 UpdateWorldStep (obj, time f12): stores the time in obj +0, runs the steps 0x2C2198 (obj), 0x2D5388 ([obj+0xC0], obj+0xC4),
// 0x2B15A0 (obj), 0x2D50D8 ([obj+0xC0], obj+0xC4), 0x2B1B88 (obj), 0x2B2808 (obj); then, if a DMA is still running on channel 8
// (bit 8 of 0x1000D000), clears its status bit (D_STAT 0x1000E020 = 0x100) and waits on the COP0 condition; returns obj
#include "decomp_d.h"
namespace fn_002b2b68 {
PS2X_DECOMP(0x2B2B68, UpdateWorldStep, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t time;
    std::memcpy(&time, &ctx->f[12], 4);
    g.st32(obj, time);
    jal(rdram, ctx, runtime, 0x2C2198u, {obj});
    jal(rdram, ctx, runtime, 0x2D5388u, {g.ld32(obj + 0xC0), obj + 0xC4});
    jal(rdram, ctx, runtime, 0x2B15A0u, {obj});
    jal(rdram, ctx, runtime, 0x2D50D8u, {g.ld32(obj + 0xC0), obj + 0xC4});
    jal(rdram, ctx, runtime, 0x2B1B88u, {obj});
    jal(rdram, ctx, runtime, 0x2B2808u, {obj});
    if ((g.ld32(0x1000D000u) & 0x100) != 0)
    {
        g.st32(0x1000E020u, 0x100);
        // sync; sync.p; then the game spins on "bc0f" until the DMA ends (the COP0 condition line).
        // PS2RECOMP-QUIRK: PS2Recomp never takes bc0f (the condition always reads true), so there is no wait here.
    }
    ret(ctx, obj);
}
} // namespace fn_002b2b68

// ===== 0x2B2C20 SetPosition4C (was 002b2c20_SetPosition4C.cpp) =====
// 0x2B2C20 SetPosition4C (obj, v): copies the 12-byte vector v (8 unaligned bytes + a word) to obj + 0x4C; returns obj
#include "decomp_d.h"
namespace fn_002b2c20 {
PS2X_DECOMP(0x2B2C20, SetPosition4C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 1);
    const uint64_t xy = g.ldu64(v);
    const uint32_t z = g.ld32(v + 8);
    g.stu64(obj + 0x4C, xy);
    g.st32(obj + 0x54, z);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_002b2c20

// ===== 0x2B2CA0 InitTransform (was 002b2ca0_InitTransform.cpp) =====
// 0x2B2CA0 InitTransform(t, owner): t+0 = owner; position (+4..+0xC) = 0; +0x10 = 1.0; scale (+0x14..+0x1C) = 1.0;
// rotation (+0x20..+0x28) = 0, +0x2C = +0x30 = 1.0; +0x34 = +0x38 = the default at gp-0x7EE4; flags +0x48 = 0.
// Returns t (f0 is left 0.0).
#include "ps2x_decomp.h"
namespace fn_002b2ca0 {
PS2X_DECOMP(0x2B2CA0, InitTransform, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = arg(ctx, 0), one = 0x3F800000u;
    g.st32(t, arg(ctx, 1));
    const uint32_t def = g.ld32(reg(ctx, 28) - 0x7EE4u); // read after t+0 is written, as the original
    g.st32(t + 0x04, 0);
    g.st32(t + 0x08, 0);
    g.st32(t + 0x0C, 0);
    g.st32(t + 0x38, def);
    g.st32(t + 0x30, one);
    g.st32(t + 0x34, def);
    g.st32(t + 0x10, one);
    g.st32(t + 0x14, one);
    g.st32(t + 0x18, one);
    g.st32(t + 0x1C, one);
    g.st32(t + 0x20, 0);
    g.st32(t + 0x24, 0);
    g.st32(t + 0x28, 0);
    g.st32(t + 0x2C, one);
    g.st32(t + 0x48, 0);
    // (the original builds the values in a 0x30-byte stack frame first; that dead stack is not kept)
    ctx->f[0] = 0.0f;
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_002b2ca0

// ===== 0x2B2D68 ForwardField0To2A9C38 (was 002b2d68_ForwardField0To2A9C38.cpp) =====
// 0x2B2D68 ForwardField0To2A9C38 (obj, ...): returns 0x2A9C38(obj->+0x0, the other arguments unchanged)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002b2d68 {
PS2X_DECOMP(0x2B2D68, ForwardField0To2A9C38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2A9C38u, {g.ld32(arg(ctx, 0) + 0x0)})), retVoid(ctx));
}
} // namespace fn_002b2d68

// ===== 0x2B2D88 SetupBoundSphere (was 002b2d88_SetupBoundSphere.cpp) =====
// 0x2B2D88 SetupBoundSphere (obj, keepAxes, size f12): measures [obj] with 0x2A9380 (into a 0x20-byte box and a centre on the stack; f0 its
// extent e). A negative size means -size * e. obj +0x10 = size, +4 = the centre; with keepAxes the box's axes (scaled by size
// when it is above FLT_MIN) go to +0x14 / +0x20 and flag 2 of +0x48 is set; else +0x30 = size * the largest of the box's three
// extents (when size > FLT_MIN) and flag 2 is cleared. Returns size / e (f0), or [0x6B3A58] when e is below FLT_MIN
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b2d88 {
PS2X_DECOMP(0x2B2D88, SetupBoundSphere, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = frame.at(0);
    const uint32_t obj = arg(ctx, 0), keepAxes = arg(ctx, 1);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    float size = ctx->f[12];
    jal(rdram, ctx, runtime, 0x2A9380u, {g.ld32(obj), sp, sp + 0x20});
    const float extent = ctx->f[0];
    if (lt_s(size, 0.0f))
        size = mul_s(neg_s(size), extent);
    st(obj + 0x10, size);
    for (uint32_t i = 0; i < 12; i += 4)
        g.st32(obj + 4 + i, g.ld32(sp + 0x20 + i));
    uint64_t v0 = g.ldu64(sp + 0x20); // v0 is left as the last word the copies went through
    const float kMin = fbits(0x00800000u); // FLT_MIN
    if (keepAxes != 0)
    {
        if (lt_s(kMin, size))
            for (uint32_t i = 0; i < 12; i += 4)
                st(sp + i, mul_s(ld(sp + i), size));
        for (uint32_t i = 0; i < 12; i += 4)
            g.st32(obj + 0x14 + i, g.ld32(sp + i));
        for (uint32_t i = 0; i < 16; i += 4)
            g.st32(obj + 0x20 + i, g.ld32(sp + 0xC + i));
        g.st32(obj + 0x48, g.ld32(obj + 0x48) | 2);
        v0 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(obj + 0x48))));
    }
    else if (lt_s(kMin, size))
    {
        const float ex = ld(sp), ey = ld(sp + 4), ez = ld(sp + 8);
        const float largest = lt_s(ex, ey) ? max_s(ez, ey) : max_s(ex, ez);
        st(obj + 0x30, mul_s(largest, size));
        g.st32(obj + 0x48, g.ld32(obj + 0x48) & 0xFFFFFFFDu);
        v0 = 0xFFFFFFFFFFFFFFFDull;
    }
    if (le_s(kMin, extent))
        ctx->f[0] = div_s(size, extent);
    else
    {
        ctx->f[0] = ld(0x6B3A58u);
        v0 = 0x6B0000u;
    }
    setReg64(ctx, 2, v0);
    retVoid(ctx);
}
} // namespace fn_002b2d88

// ===== 0x2B2F18 InitTimer2B2F18 (was 002b2f18_InitTimer2B2F18.cpp) =====
// 0x2B2F18 InitTimer2B2F18 (obj): fills obj with its defaults (+4 = 3, +0x10 +0x14 +0x18 +8 +0xC = 0, +0x20 = 100, +0x24 = 10,
// +0x1C = 100, +0 = -1), 0x2B2FE8(obj, 100, 1000, 1000, 40, 10), then +0x2C = +0x28 = 160; returns obj
#include "decomp_d.h"
namespace fn_002b2f18 {
PS2X_DECOMP(0x2B2F18, InitTimer2B2F18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 4, 3);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x20, 100);
    g.st32(obj + 0x24, 10);
    g.st32(obj + 0x1C, 100);
    g.st32(obj, 0xFFFFFFFFu);
    jal(rdram, ctx, runtime, 0x2B2FE8u, {obj, 100u, 1000u, 1000u, 40u, 10u});
    g.st32(obj + 0x2C, 0xA0);
    g.st32(obj + 0x28, 0xA0);
    ret(ctx, obj);
}
} // namespace fn_002b2f18

// ===== 0x2B2F98 SetField1C_RetObj (was 002b2f98_SetField1C_RetObj.cpp) =====
// 0x2B2F98 SetField1C_RetObj(obj, value): obj+0x1C = value; returns obj.
#include "ps2x_decomp.h"
namespace fn_002b2f98 {
PS2X_DECOMP(0x2B2F98, SetField1C_RetObj, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x1C, value);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_002b2f98

// ===== 0x2B2FA8 SetField20_RetObj (was 002b2fa8_SetField20_RetObj.cpp) =====
// 0x2B2FA8 SetField20_RetObj(obj, value): obj+0x20 = value; returns obj.
#include "ps2x_decomp.h"
namespace fn_002b2fa8 {
PS2X_DECOMP(0x2B2FA8, SetField20_RetObj, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x20, value);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_002b2fa8

// ===== 0x2B2FB8 SetSizeC (was 002b2fb8_SetSizeC.cpp) =====
// 0x2B2FB8 SetSizeC(obj, size): obj+0xC = size, and the total at obj+0x18 has the old size taken off and the new one
// added; returns obj.
#include "ps2x_decomp.h"
namespace fn_002b2fb8 {
PS2X_DECOMP(0x2B2FB8, SetSizeC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), size = arg(ctx, 1);
    const uint32_t old = g.ld32(obj + 0xC);
    if (old != 0)
        g.st32(obj + 0x18, g.ld32(obj + 0x18) - old);
    const uint32_t total = g.ld32(obj + 0x18);
    g.st32(obj + 0xC, size);
    g.st32(obj + 0x18, total + size);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_002b2fb8

// ===== 0x2B2FE8 SetRect30 (was 002b2fe8_SetRect30.cpp) =====
// 0x2B2FE8 SetRect30(obj, a, b, c, d): obj+0x34 = a, +0x30 = b, +0x38 = c, +0x3C = d; returns obj.
#include "ps2x_decomp.h"
namespace fn_002b2fe8 {
PS2X_DECOMP(0x2B2FE8, SetRect30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1), value2 = arg(ctx, 2), value3 = arg(ctx, 3);
    const uint32_t value4 = arg(ctx, 4);
    g.st32(obj + 0x34, value);
    g.st32(obj + 0x30, value2);
    g.st32(obj + 0x38, value3);
    g.st32(obj + 0x3C, value4);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_002b2fe8

// ===== 0x2B3000 SetPair28 (was 002b3000_SetPair28.cpp) =====
// 0x2B3000 SetPair28 (obj, v): obj->+0x2C = obj->+0x28 = v; returns obj
#include "decomp_d.h"
namespace fn_002b3000 {
PS2X_DECOMP(0x2B3000, SetPair28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 1);
    g.st32(obj + 0x2C, v);
    g.st32(obj + 0x28, v);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_002b3000

// ===== 0x2B3020 RotateDiagonalInertia (was 002b3020_RotateDiagonalInertia.cpp) =====
// 0x2B3020 RotateDiagonalInertia (out, src): src is a diagonal inertia (+0, +4, +8) and a quaternion (+0xC..+0x18, xyz negated); out (3x3, rows of 0x10)
// = R diag R^T with R the quaternion's rotation matrix. src is re-read between stores like the game. Leaves v0 = 3 and f0 =
// src+0
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b3020 {
PS2X_DECOMP(0x2B3020, RotateDiagonalInertia, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), src = arg(ctx, 1);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    const float w = ld(src + 0x18), x = neg_s(ld(src + 0xC)), y = neg_s(ld(src + 0x10)), z = neg_s(ld(src + 0x14));
    const float xx = mul_s(x, x), yy = mul_s(y, y), zz = mul_s(z, z);
    const float wz = mul_s(w, z), yz = mul_s(y, z), wx = mul_s(w, x), zx = mul_s(z, x), wy = mul_s(w, y), xy = mul_s(x, y);
    const auto twice = [](float v) { return add_s(v, v); };
    const float r00 = sub_s(1.0f, twice(add_s(yy, zz))), r01 = twice(add_s(xy, wz)), r02 = twice(sub_s(zx, wy));
    const float r10 = twice(sub_s(xy, wz)), r11 = sub_s(1.0f, twice(add_s(xx, zz))), r12 = twice(add_s(yz, wx));
    const float r20 = twice(add_s(zx, wy)), r21 = twice(sub_s(yz, wx)), r22 = sub_s(1.0f, twice(add_s(xx, yy)));
    // one entry: (a * d0 + b * d1) + c * d2 with the diagonal re-read
    const auto entry = [&](float a, float b, float c) { return add_s(add_s(mul_s(a, ld(src)), mul_s(b, ld(src + 4))), mul_s(c, ld(src + 8))); };
    st(out + 0, entry(mul_s(r00, r00), mul_s(r01, r01), mul_s(r02, r02)));
    const float m01 = entry(mul_s(r00, r10), mul_s(r01, r11), mul_s(r02, r12));
    st(out + 4, m01);
    const float m02 = entry(mul_s(r00, r20), mul_s(r01, r21), mul_s(r02, r22));
    st(out + 8, m02);
    st(out + 0x10, entry(mul_s(r10, r10), mul_s(r11, r11), mul_s(r12, r12)));
    const float m12 = entry(mul_s(r10, r20), mul_s(r11, r21), mul_s(r12, r22));
    st(out + 0x14, m12);
    ctx->f[0] = ld(src);
    const float m22a = mul_s(mul_s(r20, r20), ctx->f[0]), m22b = mul_s(mul_s(r21, r21), ld(src + 4)), m22c = mul_s(mul_s(r22, r22), ld(src + 8));
    st(out + 0x1C, m12);
    st(out + 0xC, m01);
    st(out + 0x18, m02);
    st(out + 0x20, add_s(add_s(m22a, m22b), m22c));
    ret(ctx, 3);
}
} // namespace fn_002b3020

// ===== 0x2B3260 RotateColumns (was 002b3260_RotateColumns.cpp) =====
// 0x2B3260 RotateColumns (m, i, j, c f12, s f13): Givens rotation of columns i and j of a 3x3 float matrix (rows 12 bytes apart):
// for each row, a' = c*a - s*b and b' = s*a + c*b (all read before any store). The new values are also left in a
// 0x20-byte stack frame, as the game does; f0 = the last b'
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b3260 {
PS2X_DECOMP(0x2B3260, RotateColumns, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const uint32_t ci = m + (arg(ctx, 1) << 2), cj = m + (arg(ctx, 2) << 2);
    const float c = farg(ctx, 0), s = farg(ctx, 1);
    float a[3], b[3];
    for (int r = 0; r < 3; ++r)
    {
        a[r] = g.ldf(ci + r * 0xC);
        b[r] = g.ldf(cj + r * 0xC);
    }
    float na[3], nb[3];
    for (int r = 0; r < 3; ++r)
    {
        na[r] = sub_s(mul_s(c, a[r]), mul_s(s, b[r]));
        nb[r] = add_s(mul_s(s, a[r]), mul_s(c, b[r]));
    }
    for (int r = 0; r < 3; ++r)
        g.stf(ci + r * 0xC, na[r]);
    for (int r = 0; r < 3; ++r)
        g.stf(cj + r * 0xC, nb[r]);
    const Frame frame(ctx, 0x20);
    for (int r = 0; r < 3; ++r)
    {
        g.stf(frame.at(r * 4), na[r]);
        g.stf(frame.at(0x10 + r * 4), nb[r]);
    }
    ctx->f[0] = nb[2];
    retVoid(ctx);
}
} // namespace fn_002b3260

// ===== 0x2B3310 RotateRows (was 002b3310_RotateRows.cpp) =====
// 0x2B3310 RotateRows (m, i, j, c f12, s f13): the same rotation on rows i and j (12 bytes each): a' = c*a - s*b, b' = s*a +
// c*b per field, copies in a 0x20-byte stack frame; f0 = the last b', v0 = 0xC
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b3310 {
PS2X_DECOMP(0x2B3310, RotateRows, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const uint32_t ri = arg(ctx, 1) * 0xCu + m, rj = arg(ctx, 2) * 0xCu + m;
    const float c = farg(ctx, 0), s = farg(ctx, 1);
    float na[3], nb[3];
    for (int k = 0; k < 3; ++k)
    {
        const float a = g.ldf(ri + k * 4), b = g.ldf(rj + k * 4);
        na[k] = sub_s(mul_s(c, a), mul_s(s, b));
        nb[k] = add_s(mul_s(s, a), mul_s(c, b));
    }
    const Frame frame(ctx, 0x20);
    for (int k = 0; k < 3; ++k)
    {
        g.stf(frame.at(k * 4), na[k]);
        g.stf(frame.at(0x10 + k * 4), nb[k]);
    }
    g.stf(ri + 8, na[2]);
    g.stf(ri, na[0]);
    g.stf(ri + 4, na[1]);
    g.stf(rj + 8, nb[2]);
    g.stf(rj, nb[0]);
    g.stf(rj + 4, nb[1]);
    ctx->f[0] = nb[2];
    ret(ctx, 0xC); // v0 keeps the row size it was loaded with
}
} // namespace fn_002b3310

// ===== 0x2B33C0 DiagonalizeSymmetric3_2B33C0 (was 002b33c0_DiagonalizeSymmetric3_2B33C0.cpp) =====
// 0x2B33C0 DiagonalizeSymmetric3_2B33C0(a, v, sweeps, tolerance f12): Jacobi eigenvalue sweeps on the symmetric
// 3x3 float matrix a (rows 12 bytes apart): v (rows 16 bytes apart) starts as the identity; while the squared
// lower off-diagonal terms (a10, a20, a21) add up to more than tolerance^2 times the smallest squared diagonal
// term (of a00, a11, a22: a22 against the smaller of the other two) and sweeps are left, each pair p > q is
// rotated away: theta = (aqq - app) / 2 / apq, t = 1 / (theta + sqrt(theta^2 + 1)) (theta > 0) or -1 /
// (sqrt(theta^2 + 1) - theta), c = 1 / sqrt(t^2 + 1), s = c t (c = 1, s = 0 when apq is 0), applied to v's
// columns, a's columns and a's rows (RotateColumns_2B3260, RotateRows_2B3310). Returns the sweeps left (0 when
// they ran out); f0 is the last threshold.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002b33c0 {
PS2X_DECOMP(0x2B33C0, DiagonalizeSymmetric3_2B33C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), v = arg(ctx, 1);
    uint32_t left = arg(ctx, 2);
    const float tolerance = farg(ctx, 0);
    const Frame frame(ctx, 0xE0);
    auto at = [&](uint32_t o) { return frame.at(o); };
    const float tol2 = FPU_MUL_S(tolerance, tolerance);
    g.stf(v + 0x4, 0.0f);
    g.stf(v + 0x0, 1.0f);
    g.stf(v + 0x20, 1.0f);
    g.stf(v + 0x10, 1.0f);
    for (const uint32_t o : {0x1Cu, 0x18u, 0xCu, 0x14u, 0x8u})
        g.stf(v + o, 0.0f);
    auto el = [&](uint32_t row, uint32_t col) { return a + 0xC * row + 4 * col; };
    for (;;)
    {
        // the squared off-diagonal sum against tolerance^2 times the smallest squared diagonal term
        const float a10 = g.ldf(el(1, 0)), a20 = g.ldf(el(2, 0)), a00 = g.ldf(el(0, 0)), a11 = g.ldf(el(1, 1));
        const float a21 = g.ldf(el(2, 1));
        const float off = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(a10, a10), FPU_MUL_S(a20, a20)), FPU_MUL_S(a21, a21));
        const float d0 = FPU_MUL_S(a00, a00), d1 = FPU_MUL_S(a11, a11);
        const float a22 = g.ldf(el(2, 2));
        const float smallest = setCC(ctx, FPU_C_LT_S(d0, d1)) ? FPU_MIN_S(FPU_MUL_S(a22, a22), d0)
                                                            : FPU_MIN_S(FPU_MUL_S(a22, a22), d1);
        const float threshold = FPU_MUL_S(tol2, smallest);
        ctx->f[0] = threshold;
        if (!setCC(ctx, FPU_C_LT_S(threshold, off)) || left == 0)
            break;
        g.st32(at(0xC), --left);
        for (uint32_t p = 1; p < 3; ++p)
        {
            g.st32(at(8), p + 1);
            for (uint32_t q = 0; q < p; ++q)
            {
                const float apq = g.ldf(el(p, q));
                g.stf(at(4), 1.0f);
                g.st32(at(0), 0);
                if (!setCC(ctx, FPU_C_EQ_S(apq, 0.0f)))
                {
                    const float theta = FPU_DIV_S(FPU_MUL_S(FPU_SUB_S(g.ldf(el(q, q)), g.ldf(el(p, p))), 0.5f), apq);
                    const float root = FPU_SQRT_S(FPU_ADD_S(FPU_MUL_S(theta, theta), 1.0f));
                    const float t = setCC(ctx, FPU_C_LT_S(g.ldf(at(0)), theta)) ? FPU_DIV_S(1.0f, FPU_ADD_S(theta, root))
                                                                                : FPU_DIV_S(-1.0f, FPU_SUB_S(root, theta));
                    const float c = FPU_DIV_S(1.0f, FPU_SQRT_S(FPU_ADD_S(FPU_MUL_S(t, t), 1.0f)));
                    g.stf(at(4), c);
                    g.stf(at(0), FPU_MUL_S(c, t));
                }
                for (const uint32_t m : {v, a})
                {
                    ctx->f[12] = g.ldf(at(4));
                    ctx->f[13] = g.ldf(at(0));
                    call(rdram, ctx, runtime, 0x2B3260u, {m, p, q});
                }
                ctx->f[12] = g.ldf(at(4));
                ctx->f[13] = g.ldf(at(0));
                call(rdram, ctx, runtime, 0x2B3310u, {a, p, q});
            }
        }
    }
    ret(ctx, left);
}
} // namespace fn_002b33c0

// ===== 0x2B3678 TransformBox (was 002b3678_TransformBox.cpp) =====
// 0x2B3678 TransformBox (out, box, m): the box (+0 high corner, +0x10 low corner) moved by the 4x4 matrix m (rows of 16 bytes,
// translation +0x30) as a new axis-aligned box: centre times m plus the translation, half size spread over the absolute
// matrix entries; out +0 = centre + half, +0x10 = centre - half (f0 is left as the low x)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b3678 {
PS2X_DECOMP(0x2B3678, TransformBox, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), box = arg(ctx, 1), m = arg(ctx, 2);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    const float half = fbits(0x3F000000u);
    float h[3], c[3];
    for (int i = 0; i < 3; ++i)
    {
        const float hi = ld(box + 4 * i), lo = ld(box + 0x10 + 4 * i);
        h[i] = mul_s(sub_s(hi, lo), half);
        c[i] = mul_s(add_s(hi, lo), half);
    }
    float e[3], p[3];
    for (int j = 0; j < 3; ++j) // column j of m
    {
        const auto at = [&](int row) { return ld(m + 0x10 * row + 4 * j); };
        e[j] = add_s(add_s(mul_s(h[0], abs_s(at(0))), mul_s(h[1], abs_s(at(1)))), mul_s(h[2], abs_s(at(2))));
        p[j] = add_s(add_s(add_s(mul_s(c[0], at(0)), mul_s(c[1], at(1))), mul_s(c[2], at(2))), at(3));
    }
    for (int j = 0; j < 3; ++j)
        st(out + 0x10 + 4 * j, sub_s(p[j], e[j]));
    for (int j = 0; j < 3; ++j)
        st(out + 4 * j, add_s(p[j], e[j]));
    ctx->f[0] = sub_s(p[0], e[0]);
    retVoid(ctx);
}
} // namespace fn_002b3678

// ===== 0x2B3818 InverseTransformBox (was 002b3818_InverseTransformBox.cpp) =====
// 0x2B3818 InverseTransformBox (out, box, m): like 0x2B3678 but back through m (rotation transposed): the centre less the translation (+0x30)
// times the rows of m, half size spread over the absolute rows; out +0 = centre + half, +0x10 = centre - half (f0 the low x)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b3818 {
PS2X_DECOMP(0x2B3818, InverseTransformBox, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), box = arg(ctx, 1), m = arg(ctx, 2);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    const float half = fbits(0x3F000000u);
    float h[3], d[3];
    for (int i = 0; i < 3; ++i)
    {
        const float hi = ld(box + 4 * i), lo = ld(box + 0x10 + 4 * i);
        h[i] = mul_s(sub_s(hi, lo), half);
        d[i] = sub_s(mul_s(add_s(hi, lo), half), ld(m + 0x30 + 4 * i));
    }
    float e[3], p[3];
    for (int j = 0; j < 3; ++j) // row j of m
    {
        const auto at = [&](int col) { return ld(m + 0x10 * j + 4 * col); };
        e[j] = add_s(add_s(mul_s(h[0], abs_s(at(0))), mul_s(h[1], abs_s(at(1)))), mul_s(h[2], abs_s(at(2))));
        p[j] = add_s(add_s(mul_s(d[0], at(0)), mul_s(d[1], at(1))), mul_s(d[2], at(2)));
    }
    for (int j = 0; j < 3; ++j)
        st(out + 0x10 + 4 * j, sub_s(p[j], e[j]));
    for (int j = 0; j < 3; ++j)
        st(out + 4 * j, add_s(p[j], e[j]));
    ctx->f[0] = sub_s(p[0], e[0]);
    retVoid(ctx);
}
} // namespace fn_002b3818

// ===== 0x2B39B8 PolynomialRoots_2B39B8 (was 002b39b8_PolynomialRoots_2B39B8.cpp) =====
// 0x2B39B8 PolynomialRoots_2B39B8(roots, degree, coeffs, lo f12, hi f13): the real roots of the polynomial
// coeffs[0] + coeffs[1] x + ... in [lo, hi], in increasing order, into roots; returns how many. Leading zero
// coefficients are dropped first (none left: 0). The derivatives are written after coeffs (degree + 1 floats each,
// down to the linear one), whose root (-c0 / c1) is kept when inside [lo, hi]. Each higher one in turn is then
// solved between lo, the roots found for its derivative and hi: a root found exactly is kept; a sign change is
// refined from the midpoint by up to 23 steps of Newton's method, or bisection when the Newton step would leave
// the bracket, until the step's square is below x^2 times a small constant (gp -0x7ED8 inside, gp -0x7ED4 for the
// last interval). The roots array is reused in place for each degree.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002b39b8 {
PS2X_DECOMP(0x2B39B8, PolynomialRoots_2B39B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t roots = arg(ctx, 0);
    int32_t n = static_cast<int32_t>(arg(ctx, 1));
    uint32_t poly = arg(ctx, 2);
    const float lo = farg(ctx, 0), hi = farg(ctx, 1);
    float f0 = ctx->f[0]; // f0 as the game leaves it (the kit compares it)
    auto el = [&](uint32_t arr, int32_t k) { return arr + 4 * static_cast<uint32_t>(k); };
    auto finish = [&](int32_t count) {
        ctx->f[0] = f0;
        ret(ctx, static_cast<uint32_t>(count));
    };
    // leading zero coefficients
    if (n == 0)
    {
        finish(0);
        return;
    }
    f0 = g.ldf(el(poly, n));
    while (setCC(ctx, FPU_C_EQ_S(f0, 0.0f)))
    {
        if (--n == 0)
        {
            finish(0);
            return;
        }
        f0 = g.ldf(el(poly, n));
    }
    // the derivatives, each after the one before (n + 1 floats apart)
    const uint32_t stride = 4 * static_cast<uint32_t>(n) + 4;
    if (n - 1 > 0)
    {
        uint32_t prev = poly;
        for (int32_t j = 1; j <= n - 1; ++j)
        {
            poly += stride;
            for (int32_t k = 1; k <= n - j + 1; ++k)
            {
                f0 = FPU_CVT_S_W(k);
                g.stf(el(poly, k - 1), FPU_MUL_S(g.ldf(el(prev, k)), f0));
            }
            prev = poly;
        }
    }
    // the linear one's root
    f0 = FPU_DIV_S(FPU_NEG_S(g.ldf(poly)), g.ldf(poly + 4));
    int32_t count = 0;
    if (setCC(ctx, FPU_C_LE_S(lo, f0)) && setCC(ctx, FPU_C_LE_S(f0, hi)))
    {
        g.stf(roots, f0);
        count = 1;
    }
    if (n < 2)
    {
        finish(count);
        return;
    }
    for (int32_t d = 2; d <= n; ++d)
    {
        const uint32_t deriv = poly;
        poly = deriv - stride;
        auto horner = [&](uint32_t arr, int32_t deg, float x) {
            float p = g.ldf(el(arr, deg));
            for (int32_t k = deg - 1; k >= 0; --k)
            {
                f0 = FPU_MUL_S(p, x);
                p = FPU_ADD_S(f0, g.ldf(el(arr, k)));
            }
            return p;
        };
        // the root in [a, b] where p changes sign (pa pb = product < 0)
        auto refine = [&](float a, float b, float pa, float pb, float product, int32_t epsAt) {
            f0 = FPU_ADD_S(a, b);
            const bool backward = setCC(ctx, FPU_C_LT_S(b, a));
            float x = FPU_MUL_S(f0, 0.5f);
            if (backward || setCC(ctx, FPU_C_LE_S(0.0f, product)))
                return x;
            const float eps = g.ldf(reg(ctx, 28) + static_cast<uint32_t>(epsAt));
            for (int32_t left = 23;;)
            {
                const float px = horner(poly, d, x);
                f0 = FPU_MUL_S(px, pa);
                if (setCC(ctx, FPU_C_LT_S(f0, 0.0f)))
                {
                    b = x;
                    pb = px;
                }
                else
                {
                    f0 = FPU_MUL_S(px, pb);
                    if (!setCC(ctx, FPU_C_LT_S(f0, 0.0f)))
                        return x;
                    a = x;
                    pa = px;
                }
                const float dx = FPU_SUB_S(x, a);
                const float slope = horner(deriv, d - 1, x);
                const bool up = setCC(ctx, FPU_C_LT_S(0.0f, slope));
                f0 = FPU_SUB_S(FPU_MUL_S(dx, slope), px);
                // Newton's step when it stays inside [a, b], else bisection
                bool newton = false;
                bool second;
                if (setCC(ctx, FPU_C_LT_S(0.0f, f0)))
                    second = up;
                else
                    second = !up;
                if (second)
                {
                    f0 = FPU_SUB_S(b, x);
                    f0 = FPU_ADD_S(FPU_MUL_S(f0, slope), px);
                    newton = setCC(ctx, FPU_C_LT_S(0.0f, f0)) ? up : !up;
                }
                if (newton)
                    f0 = FPU_SUB_S(x, FPU_DIV_S(px, slope));
                else
                    f0 = FPU_MUL_S(FPU_ADD_S(a, b), 0.5f);
                const float step = FPU_SUB_S(f0, x);
                x = f0;
                f0 = FPU_MUL_S(x, x);
                const float step2 = FPU_MUL_S(step, step);
                f0 = FPU_MUL_S(f0, eps);
                if (setCC(ctx, FPU_C_LT_S(step2, f0)) || --left == 0)
                    return x;
            }
        };
        int32_t found = 0;
        float left = lo, pLeft = horner(poly, d, lo);
        for (int32_t i = 0; i < count; ++i)
        {
            const float x = g.ldf(el(roots, i));
            const float px = horner(poly, d, x);
            if (setCC(ctx, FPU_C_EQ_S(px, 0.0f)))
                g.stf(el(roots, found++), x);
            else
            {
                const float product = FPU_MUL_S(pLeft, px);
                if (setCC(ctx, FPU_C_LT_S(product, 0.0f)))
                    g.stf(el(roots, found++), refine(left, x, pLeft, px, product, -0x7ED8));
            }
            left = x;
            pLeft = px;
        }
        const float pHi = horner(poly, d, hi);
        const float product = FPU_MUL_S(pLeft, pHi);
        if (setCC(ctx, FPU_C_LT_S(product, 0.0f)))
            g.stf(el(roots, found++), refine(left, hi, pLeft, pHi, product, -0x7ED4));
        count = found;
    }
    finish(count);
}
} // namespace fn_002b39b8

// ===== 0x2B4030 ComputeMatrixAxes (was 002b4030_ComputeMatrixAxes.cpp) =====
// 0x2B4030 ComputeMatrixAxes (out, m): copies the 3x3 matrix m and diagonalises it with 0x2B33C0(copy, axes = identity, 25 rounds;
// f12 = the tolerance at gp-0x7ED0); on success the transposed axes go to 0x293348(out + 0xC, axes^T) and the
// diagonal (copy +0, +0x10, +0x20) to out; returns 1, or 0 when it did not settle
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b4030 {
PS2X_DECOMP(0x2B4030, ComputeMatrixAxes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t out = arg(ctx, 0), m = arg(ctx, 1);
    const uint32_t copy = frame.at(0), axes = frame.at(0x30), t = frame.at(0x60);
    for (uint32_t i = 0; i < 0x20; i += 8)
        g.stu64(copy + i, g.ldu64(m + i));
    g.st32(copy + 0x20, g.ld32(m + 0x20));
    const float one = fbits(0x3F800000u);
    g.stf(axes + 0x20, one);
    g.stf(axes, one);
    g.st32(axes + 4, 0);
    g.st32(axes + 8, 0);
    g.st32(axes + 0xC, 0);
    g.stf(axes + 0x10, one);
    g.st32(axes + 0x14, 0);
    g.st32(axes + 0x18, 0);
    g.st32(axes + 0x1C, 0);
    setReg(ctx, 4, copy);
    ctx->f[12] = g.ldf(0x6BB070u - 0x7ED0u);
    setReg(ctx, 5, axes);
    setReg(ctx, 6, 25);
    jal(rdram, ctx, runtime, 0x2B33C0u);
    ctx->f[0] = g.ldf(axes + 0x18);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const float a1 = g.ldf(axes + 4), a2 = g.ldf(axes + 0x10), a0 = g.ldf(axes), a3 = g.ldf(axes + 0xC);
    const float a7 = g.ldf(axes + 0x1C), a8 = g.ldf(axes + 8), a5 = g.ldf(axes + 0x14), a9 = g.ldf(axes + 0x20);
    g.stf(t + 8, ctx->f[0]);
    g.stf(t + 0x10, a1);
    g.stf(t + 0x14, a2);
    g.stf(t, a0);
    g.stf(t + 4, a3);
    g.stf(t + 0x18, a7);
    g.stf(t + 0x20, a8);
    g.stf(t + 0x24, a5);
    g.stf(t + 0x28, a9);
    setReg(ctx, 4, out + 0xC);
    setReg(ctx, 5, t);
    jal(rdram, ctx, runtime, 0x293348u);
    const float x = g.ldf(copy), y = g.ldf(copy + 0x10);
    ctx->f[0] = g.ldf(copy + 0x20);
    g.stf(out, x);
    g.stf(out + 8, ctx->f[0]);
    g.stf(out + 4, y);
    ret(ctx, 1);
}
} // namespace fn_002b4030

// ===== 0x2B4168 BoxUnion (was 002b4168_BoxUnion.cpp) =====
// 0x2B4168 BoxUnion (out, a, b): the box around boxes a and b: min corner (+0x10) = min.s of theirs, max corner (+0) = max.s
// of theirs, a's value first, one field at a time as the game does (out may be a or b). f0 = the new max z,
// v0 = a + 0x10
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b4168 {
PS2X_DECOMP(0x2B4168, BoxUnion, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(out + 0x10 + i, min_s(g.ldf(a + 0x10 + i), g.ldf(b + 0x10 + i)));
    float m = 0;
    for (uint32_t i = 0; i < 0xC; i += 4)
    {
        m = max_s(g.ldf(a + i), g.ldf(b + i));
        g.stf(out + i, m);
    }
    ctx->f[0] = m;
    ret(ctx, a + 0x10); // v0 is left pointing at a's min corner
}
} // namespace fn_002b4168

// ===== 0x2B41D8 BoxIntersect (was 002b41d8_BoxIntersect.cpp) =====
// 0x2B41D8 BoxIntersect (out, a, b): the overlap of boxes a and b: min corner (+0x10) = max.s of theirs, max corner (+0) = min.s
// of theirs, a's value first, one field at a time (out may be a or b). f0 = the new max z, v0 = a + 0x10
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b41d8 {
PS2X_DECOMP(0x2B41D8, BoxIntersect, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(out + 0x10 + i, max_s(g.ldf(a + 0x10 + i), g.ldf(b + 0x10 + i)));
    float m = 0;
    for (uint32_t i = 0; i < 0xC; i += 4)
    {
        m = min_s(g.ldf(a + i), g.ldf(b + i));
        g.stf(out + i, m);
    }
    ctx->f[0] = m;
    ret(ctx, a + 0x10);
}
} // namespace fn_002b41d8

// ===== 0x2B4250 BoxesOverlap (was 002b4250_BoxesOverlap.cpp) =====
// 0x2B4250 BoxesOverlap (a, b): 1 when boxes a and b (max corner +0, min corner +0x10) overlap on all three axes (c.le.s, edges
// touching count), or when a and b are the same box; else 0. f0 = the last field read
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b4250 {
PS2X_DECOMP(0x2B4250, BoxesOverlap, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    if (reg64(ctx, 4) == reg64(ctx, 5))
    {
        ret(ctx, 1);
        return;
    }
    for (uint32_t axis = 0; axis < 0xC; axis += 4)
    {
        ctx->f[0] = g.ldf(b + axis);
        if (!le_s(g.ldf(a + 0x10 + axis), ctx->f[0]))
        {
            ret(ctx, 0);
            return;
        }
        ctx->f[0] = g.ldf(a + axis);
        if (!le_s(g.ldf(b + 0x10 + axis), ctx->f[0]))
        {
            ret(ctx, 0);
            return;
        }
    }
    ret(ctx, 1);
}
} // namespace fn_002b4250

// ===== 0x2B42E0 BoxAroundSegment (was 002b42e0_BoxAroundSegment.cpp) =====
// 0x2B42E0 BoxAroundSegment (box, p, q, r f12): the box around points p and q grown by r: per axis min (+0x10) = the smaller - r and
// max (+0) = the other one (read again after the min is stored) + r. f0 = the max z
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b42e0 {
PS2X_DECOMP(0x2B42E0, BoxAroundSegment, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0), p = arg(ctx, 1), q = arg(ctx, 2);
    const float r = farg(ctx, 0);
    for (uint32_t axis = 0; axis < 0xC; axis += 4)
    {
        const float a = g.ldf(p + axis), b = g.ldf(q + axis);
        const bool pFirst = lt_s(a, b);
        g.stf(box + 0x10 + axis, sub_s(pFirst ? a : b, r));
        ctx->f[0] = add_s(g.ldf((pFirst ? q : p) + axis), r);
        g.stf(box + axis, ctx->f[0]);
    }
    retVoid(ctx);
}
} // namespace fn_002b42e0

// ===== 0x2B4390 ExtendBox (was 002b4390_ExtendBox.cpp) =====
// 0x2B4390 ExtendBox (box, p): grows box (max corner +0, min corner +0x10) to take in point p: per axis, below the min sets
// the min, else above the max sets the max. f0 = the last corner value read (min z, or max z when p.z isn't below
// the min)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b4390 {
PS2X_DECOMP(0x2B4390, ExtendBox, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0), p = arg(ctx, 1);
    for (uint32_t axis = 0; axis < 0xC; axis += 4)
    {
        const float v = g.ldf(p + axis);
        const float lo = g.ldf(box + 0x10 + axis);
        ctx->f[0] = lo;
        if (lt_s(v, lo))
        {
            g.stf(box + 0x10 + axis, v);
            continue;
        }
        const float hi = g.ldf(box + axis);
        ctx->f[0] = hi;
        if (lt_s(hi, v))
            g.stf(box + axis, v);
    }
    retVoid(ctx);
}
} // namespace fn_002b4390

// ===== 0x2B4428 MergeSpheres (was 002b4428_MergeSpheres.cpp) =====
// 0x2B4428 MergeSpheres (out, a, b): the smallest sphere holding spheres a and b (center +0, radius +0xC; center distance from
// 0x24EAA0): b when it already holds a, a when it holds b, else the sphere spanning both
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b4428 {
PS2X_DECOMP(0x2B4428, MergeSpheres, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t out = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const uint32_t d = frame.at(0);
    const float ax = g.ldf(a), bx = g.ldf(b), ay = g.ldf(a + 4);
    const float dx = sub_s(ax, bx);
    const float by = g.ldf(b + 4), az = g.ldf(a + 8), bz = g.ldf(b + 8);
    const float dy = sub_s(ay, by);
    g.stf(d, dx);
    const float dz = sub_s(az, bz);
    g.stf(d + 4, dy);
    g.stf(d + 8, dz);
    setReg(ctx, 4, d);
    jal(rdram, ctx, runtime, 0x24EAA0u);
    const float len = ctx->f[0];
    const float ar = g.ldf(a + 0xC), br = g.ldf(b + 0xC);
    uint32_t copy = 0;
    bool holds = true; // one sphere already holds the other: copy it
    ctx->f[0] = add_s(ar, len);
    if (le_s(ctx->f[0], br))
        copy = b;
    else
    {
        ctx->f[0] = add_s(br, len);
        if (le_s(ctx->f[0], ar))
            copy = a;
        else
            holds = false;
    }
    if (holds)
    {
        const uint64_t lo = g.ldu64(copy), hi = g.ldu64(copy + 8);
        g.stu64(out, lo);
        g.stu64(out + 8, hi);
        setReg64(ctx, 2, lo);
        retVoid(ctx);
        return;
    }
    const float k = div_s(add_s(sub_s(ar, br), len), add_s(len, len));
    const float ex = mul_s(g.ldf(d), k);
    const float cx = g.ldf(b);
    const float ey = mul_s(g.ldf(d + 4), k), ez = mul_s(g.ldf(d + 8), k);
    g.stf(out, add_s(cx, ex));
    g.stf(out + 4, add_s(g.ldf(b + 4), ey));
    g.stf(out + 8, add_s(g.ldf(b + 8), ez));
    const float r1 = g.ldf(a + 0xC), r2 = g.ldf(b + 0xC);
    ctx->f[0] = mul_s(add_s(add_s(r1, r2), len), fbits(0x3F000000u));
    g.stf(out + 0xC, ctx->f[0]);
    retVoid(ctx);
}
} // namespace fn_002b4428

// ===== 0x2B4588 GrowSphereToPoint (was 002b4588_GrowSphereToPoint.cpp) =====
// 0x2B4588 GrowSphereToPoint (out, sphere, point): when point lies outside sphere (center +0, radius +0xC; distance from 0x24EAA0), out
// becomes the smallest sphere holding both (center moved toward point by (d - r) / 2d of the offset, radius (d + r) / 2);
// otherwise out = sphere
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b4588 {
PS2X_DECOMP(0x2B4588, GrowSphereToPoint, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t out = arg(ctx, 0), sphere = arg(ctx, 1), point = arg(ctx, 2);
    const uint64_t out64 = reg64(ctx, 4), sphere64 = reg64(ctx, 5);
    const uint32_t d = frame.at(0);
    const float px = g.ldf(point), pz = g.ldf(point + 8), py = g.ldf(point + 4);
    g.stf(d, sub_s(px, g.ldf(sphere)));
    g.stf(d + 4, sub_s(py, g.ldf(sphere + 4)));
    g.stf(d + 8, sub_s(pz, g.ldf(sphere + 8)));
    setReg(ctx, 4, d);
    jal(rdram, ctx, runtime, 0x24EAA0u);
    const float len = ctx->f[0];
    ctx->f[0] = g.ldf(sphere + 0xC);
    if (lt_s(ctx->f[0], len))
    {
        const float twice = add_s(len, len);
        const float dx = g.ldf(d), dy = g.ldf(d + 4), dz = g.ldf(d + 8);
        float c = g.ldf(sphere);
        g.stf(out, add_s(c, mul_s(dx, div_s(sub_s(len, ctx->f[0]), twice))));
        float r = g.ldf(sphere + 0xC);
        c = g.ldf(sphere + 4);
        g.stf(out + 4, add_s(c, mul_s(dy, div_s(sub_s(len, r), twice))));
        r = g.ldf(sphere + 0xC);
        c = g.ldf(sphere + 8);
        g.stf(out + 8, add_s(c, mul_s(dz, div_s(sub_s(len, r), twice))));
        r = g.ldf(sphere + 0xC);
        ctx->f[0] = mul_s(add_s(len, r), fbits(0x3F000000u));
        g.stf(out + 0xC, ctx->f[0]);
    }
    else if (out64 != sphere64)
    {
        const uint64_t lo = g.ldu64(sphere), hi = g.ldu64(sphere + 8);
        g.stu64(out, lo);
        g.stu64(out + 8, hi);
        setReg64(ctx, 2, lo);
    }
    retVoid(ctx);
}
} // namespace fn_002b4588

// ===== 0x2B46A8 BoxToSphere (was 002b46a8_BoxToSphere.cpp) =====
// 0x2B46A8 BoxToSphere (sphere, box): center = (min + max) * 0.5 (the x and y sums stored first, then all three halved),
// radius (+0xC) = |max - min| * 0.5 (sqrt.s). f0 = the radius
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b46a8 {
PS2X_DECOMP(0x2B46A8, BoxToSphere, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sphere = arg(ctx, 0), box = arg(ctx, 1);
    const float half = fbits(0x3F000000u);
    const float sx = add_s(g.ldf(box + 0x10), g.ldf(box));
    g.stf(sphere, sx);
    const float sy = add_s(g.ldf(box + 0x14), g.ldf(box + 4));
    g.stf(sphere + 4, sy);
    const float sz = add_s(g.ldf(box + 0x18), g.ldf(box + 8));
    g.stf(sphere, mul_s(sx, half));
    g.stf(sphere + 4, mul_s(sy, half));
    g.stf(sphere + 8, mul_s(sz, half));
    const float dx = sub_s(g.ldf(box + 0x10), g.ldf(box));
    const float dy = sub_s(g.ldf(box + 0x14), g.ldf(box + 4));
    const float dz = sub_s(g.ldf(box + 0x18), g.ldf(box + 8));
    const float len2 = add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz));
    const float radius = mul_s(sqrt_s(len2), half);
    ctx->f[0] = radius;
    g.stf(sphere + 0xC, radius);
    retVoid(ctx);
}
} // namespace fn_002b46a8

// ===== 0x2B4740 InLimits2B4740 (was 002b4740_InLimits2B4740.cpp) =====
// 0x2B4740 InLimits2B4740 (obj): 0 for no obj; else with lim = 0x24B4B8(sp buffer {x, y}) (both gp-0x7ECC when it returns 0):
// 1 when obj's low 4 bits are 0 and neither x < 0x24B220(obj) nor y < 0x24B188(obj) (floats in f0), else 0
#include "decomp_d.h"
namespace fn_002b4740 {
PS2X_DECOMP(0x2B4740, InLimits2B4740, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (obj == 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0x40);
    const uint32_t sp = frame.at(0);
    if (jal(rdram, ctx, runtime, 0x24B4B8u, {sp}) == 0)
    {
        const float lim = g.ldf(reg(ctx, 28) - 0x7ECC);
        ctx->f[0] = lim;
        g.stf(sp, lim);
        g.stf(sp + 4, lim);
    }
    uint32_t r = (obj & 0xFu) == 0 ? 1u : 0u;
    for (uint32_t k = 0; k < 2; ++k)
    {
        jal(rdram, ctx, runtime, k == 0 ? 0x24B220u : 0x24B188u, {obj});
        ctx->f[1] = g.ldf(sp + k * 4);
        const bool lt = ctx->f[1] < ctx->f[0];
        ctx->fcr31 = lt ? (ctx->fcr31 | 0x800000u) : (ctx->fcr31 & ~0x800000u);
        if (lt)
            r = 0;
    }
    ret(ctx, r);
}
} // namespace fn_002b4740

// ===== 0x2B47D0 LargestAxis (was 002b47d0_LargestAxis.cpp) =====
// 0x2B47D0 LargestAxis (v): which of |x|, |y|, |z| is largest: 0 = x (|y| < |x| and |x| > |z|), 1 = y (|z| < |y|), else 2
// (ties go to the later axis); f0 = |z|
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b47d0 {
PS2X_DECOMP(0x2B47D0, LargestAxis, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0);
    const float ax = abs_s(g.ldf(v)), ay = abs_s(g.ldf(v + 4)), az = abs_s(g.ldf(v + 8));
    ctx->f[0] = az;
    uint32_t axis;
    if (lt_s(ay, ax))
        axis = le_s(ax, az) ? 2 : 0;
    else
        axis = lt_s(az, ay) ? 1 : 2;
    ret(ctx, axis);
}
} // namespace fn_002b47d0

// ===== 0x2B4830 NormalizeOrUp (was 002b4830_NormalizeOrUp.cpp) =====
// 0x2B4830 NormalizeOrUp (out, v): out = v / |v| (times rsqrt.s of x*x + y*y + z*z) when that is above the smallest normal float,
// else (0, 0, 1). f0 = |v| (len2 * rsqrt), or len2 when too short
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b4830 {
PS2X_DECOMP(0x2B4830, NormalizeOrUp, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), v = arg(ctx, 1);
    const float x = g.ldf(v);
    const float len2 = add_s(add_s(mul_s(x, x), mul_s(g.ldf(v + 4), g.ldf(v + 4))), mul_s(g.ldf(v + 8), g.ldf(v + 8)));
    if (!lt_s(fbits(0x00800000u), len2))
    {
        g.st32(out, 0);
        g.stf(out + 8, fbits(0x3F800000u));
        g.st32(out + 4, 0);
        ctx->f[0] = len2;
        retVoid(ctx);
        return;
    }
    const float inv = rsqrt_s(fbits(0x3F800000u), len2);
    g.stf(out, mul_s(x, inv));
    g.stf(out + 4, mul_s(g.ldf(v + 4), inv));
    g.stf(out + 8, mul_s(g.ldf(v + 8), inv));
    ctx->f[0] = mul_s(len2, inv);
    retVoid(ctx);
}
} // namespace fn_002b4830

// ===== 0x2B48B8 PerpendicularVector (was 002b48b8_PerpendicularVector.cpp) =====
// 0x2B48B8 PerpendicularVector (out, v): out = |v| per field first; then picks the smallest field k (ties as the game's compare
// order and its packed table 0x21312300 decide), j = (1 << k) & 3, m = (1 << j) & 3, and sets out[k] = 0,
// out[j] = v[m], out[m] = -v[j] (a vector perpendicular to v). v0 = &v[m], f0 = -v[j]
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b48b8 {
PS2X_DECOMP(0x2B48B8, PerpendicularVector, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), v = arg(ctx, 1);
    const float ax = abs_s(g.ldf(v));
    g.stf(out, ax);
    const float ay = abs_s(g.ldf(v + 4));
    g.stf(out + 4, ay);
    const float az = abs_s(g.ldf(v + 8));
    g.stf(out + 8, az);
    uint32_t shift = lt_s(ay, ax) ? 0x10u : 0u;
    if (lt_s(az, ax))
        shift |= 8;
    if (lt_s(az, ay))
        shift |= 4;
    const uint32_t k = (0x21312300u >> shift) & 3;
    const uint32_t j = (1u << k) & 3;
    const uint32_t m = (1u << j) & 3;
    g.stf(out + k * 4, fbits(0u));
    g.stf(out + j * 4, g.ldf(v + m * 4));
    ctx->f[0] = neg_s(g.ldf(v + j * 4));
    g.stf(out + m * 4, ctx->f[0]);
    ret(ctx, v + m * 4);
}
} // namespace fn_002b48b8

// ===== 0x2B49A8 CreateBitGrid (was 002b49a8_CreateBitGrid.cpp) =====
// 0x2B49A8 CreateBitGrid (width, height): words = (width * height + 31) / 32; allocates words + 3 words (hook 0x7310DC:
// count, 4 bytes each, tag 0x30900) and fills the header {width, height, words}; returns it (not checked for 0)
#include "decomp_d.h"
namespace fn_002b49a8 {
PS2X_DECOMP(0x2B49A8, CreateBitGrid, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kAllocTagged = 0x7310DCu;
    const uint32_t width = arg(ctx, 0), height = arg(ctx, 1);
    const uint32_t words = (width * height + 0x1F) >> 5;
    const uint32_t grid = jal(rdram, ctx, runtime, g.ld32(kAllocTagged), {words + 3, 4u, 0x30900u});
    g.st32(grid + 0, width);
    g.st32(grid + 4, height);
    g.st32(grid + 8, words);
    ret(ctx, grid);
}
} // namespace fn_002b49a8

// ===== 0x2B4A18 CallFreeHookReturn1 (was 002b4a18_CallFreeHookReturn1.cpp) =====
// 0x2B4A18 CallFreeHookReturn1 (...): calls the hook at 0x7310D4 with the caller's arguments; returns 1
#include "decomp_d.h"
namespace fn_002b4a18 {
PS2X_DECOMP(0x2B4A18, CallFreeHookReturn1, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kHook3 = 0x7310DCu;
    jal(rdram, ctx, runtime, g.ld32(kFreeHook));
    ret(ctx, 1);
}
} // namespace fn_002b4a18

// ===== 0x2B4A40 MemSet2B4A40 (was 002b4a40_MemSet2B4A40.cpp) =====
// 0x2B4A40 MemSet2B4A40 (dst, c, n): memset with the byte c, n & 3 bytes first, then 4 at a time; n is 64-bit (0: nothing, v0
// left as it was; negative: it would write on forever, as in the game). v0 = dst + n from 4 bytes up, else 1 for 1 or 2 bytes and 0 for 3
// (the compare results that picked the start)
#include "decomp_d.h"
namespace fn_002b4a40 {
PS2X_DECOMP(0x2B4A40, MemSet2B4A40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0);
    const uint8_t c = static_cast<uint8_t>(arg(ctx, 1));
    const uint64_t n = reg64(ctx, 6);
    if (n == 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t p = dst;
    uint64_t t = 0;
    if (static_cast<int64_t>(n) <= 0)
    {
        g.st8(p, c);
        t = 1;
        if (t >= n)
        {
            retVoid(ctx);
            return;
        }
        ++p;
    }
    else if ((n & 3) != 0)
    {
        const uint32_t pre = static_cast<uint32_t>(n & 3);
        for (uint32_t i = 0; i < pre; ++i)
            g.st8(p + i, c);
        t = pre;
        if (t >= n)
        {
            ret(ctx, pre < 3 ? 1u : 0u); // what the slti tests that picked the start left there
            return;
        }
        p += pre;
    }
    do
    {
        g.st8(p, c);
        g.st8(p + 1, c);
        g.st8(p + 2, c);
        g.st8(p + 3, c);
        t += 4;
        p += 4;
    } while (t < n);
    ret(ctx, p);
}
} // namespace fn_002b4a40

// ===== 0x2B4AD0 AllocAligned (was 002b4ad0_AllocAligned.cpp) =====
// 0x2B4AD0 AllocAligned (size, align, tag): raw = alloc hook (0x7310D0)(size + align, tag); 0 if that failed. Else
// pad = (align - raw % align) & 0xFF, or align & 0xFF when that is 0 (align 0: break 7); returns raw + pad with pad in
// the byte just before it (for the matching free)
#include "decomp_d.h"
namespace fn_002b4ad0 {
PS2X_DECOMP(0x2B4AD0, AllocAligned, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kAllocTagged = 0x7310DCu;
    const uint32_t align = arg(ctx, 1);
    const uint32_t raw = jal(rdram, ctx, runtime, g.ld32(kAllocHook), {arg(ctx, 0) + align, arg(ctx, 2)});
    if (raw == 0)
    {
        ret(ctx, 0);
        return;
    }
    divuLo(ctx, raw, align);
    if (align == 0)
        divZeroBreak(rdram, ctx, runtime);
    uint32_t pad = (align - static_cast<uint32_t>(ctx->hi)) & 0xFF;
    if (pad == 0)
        pad = align & 0xFF;
    const uint32_t aligned = raw + pad;
    g.st8(aligned - 1, static_cast<uint8_t>(pad));
    ret(ctx, aligned);
}
} // namespace fn_002b4ad0

// ===== 0x2B4B40 FreeAlignedBlock (was 002b4b40_FreeAlignedBlock.cpp) =====
// 0x2B4B40 FreeAlignedBlock (p): frees an AllocAligned block: the free hook (0x7310D4) with p - (the pad byte at p - 1); the hook
// also sees a1 = its own address, as the game leaves it
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002b4b40 {
PS2X_DECOMP(0x2B4B40, FreeAlignedBlock, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    const uint32_t hook = g.ld32(0x7310D4u);
    (static_cast<void>(jal(rdram, ctx, runtime, hook, {p - g.ld8(p - 1), hook})), retVoid(ctx));
}
} // namespace fn_002b4b40

// ===== 0x2B4B68 RunSolverRows_2B4B68 (was 002b4b68_RunSolverRows_2B4B68.cpp) =====
// 0x2B4B68 RunSolverRows_2B4B68(pointA, pointB, out, pair, rows, v0, v1, v2; stack: v3, v4, solver, shape, fn):
// builds fn's parameter block on the stack: the 0x88-byte rows block at sp +0 (and again at +0x160), the 12-byte
// vectors v0-v4 at +0x90.. +0xD0, shape's 0x38 bytes at +0xE0, the points at +0x120 / +0x12C, pair's two vectors
// at +0x140 / +0x14C, copies of v1-v4 and solver +0x64 at +0x1E8.. +0x218, shape's +4, 1 / +0, +0x1C, +0x20 at
// +0x254.. +0x260. The solver's +0xFC rows share shape +0x14 (each at most 3, the rest kept back; with weights at
// solver +0x108 the rest is shared by them over solver +0x104). For each row: the share by shape +0x10 (0: as
// above, 1: shape +0x18, else as left) at +0x264, the row's index (solver +0xDC, / 4) into the block's index
// words, its +0xE8 and the rows block's +0x4C entries; fn(sp +0x120, sp +0x140, sp +0x160, +0xE8 entry); then the
// block's pointers move on by the row (+0x60 per +0x4C entry, and so on), pointA +4 and pointB +4 by the index,
// solver +0x104 down by the row's +0xD0 weight, the answer (sp +0x138) to out's list and off the rest. Returns the
// row count (also to out +4). The argument registers fn sees are left as the game leaves them.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: with no rows the game divides by 0 and runs break 7, which PS2Recomp lets pass; the EE traps
// (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002b4b68 {
PS2X_DECOMP(0x2B4B68, RunSolverRows_2B4B68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp0 = reg(ctx, 29);
    const uint32_t pointA = arg(ctx, 0), pointB = arg(ctx, 1), outAt = arg(ctx, 2), pair = arg(ctx, 3);
    const uint32_t rows = arg(ctx, 4);
    const uint32_t v0At = arg(ctx, 5), v1At = arg(ctx, 6), v2At = arg(ctx, 7);
    const uint32_t v3At = g.ld32(sp0), v4At = g.ld32(sp0 + 8), solver = g.ld32(sp0 + 0x10), shape = g.ld32(sp0 + 0x18);
    const uint32_t fn = g.ld32(sp0 + 0x20);
    uint64_t t9High;
    std::memcpy(&t9High, reinterpret_cast<const uint8_t *>(&ctx->r[25]) + 8, 8);
    const Frame frame(ctx, 0x330);
    auto at = [&](uint32_t o) { return frame.at(o); };
    auto local = [&](uint32_t o) { return g.ld32(at(o)); };
    auto setLoHi = [&](uint64_t v) {
        ctx->lo = sext(static_cast<uint32_t>(v));
        ctx->hi = sext(static_cast<uint32_t>(v >> 32));
    };
    auto mult = [&](uint32_t a, uint32_t b) {
        setLoHi(static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b)));
        return static_cast<uint32_t>(ctx->lo);
    };
    auto divu = [&](uint32_t a, uint32_t b) { // b != 0
        ctx->lo = sext(a / b);
        ctx->hi = sext(a % b);
        return a / b;
    };
    auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t lo = g.ldu64(from);
        const uint32_t hi = g.ld32(from + 8);
        g.stu64(to, lo);
        g.st32(to + 8, hi);
    };
    // 32 bytes at a time (ld / sd when aligned, else ldl / ldr), 4 blocks, then 8 bytes
    auto copy88 = [&](uint32_t to, uint32_t from) {
        const bool aligned = (from & 7) == 0;
        for (uint32_t o = 0; o != 0x80; o += 0x20)
        {
            uint64_t w[4];
            for (uint32_t k = 0; k < 4; ++k)
                w[k] = aligned ? g.ld64(from + o + 8 * k) : g.ldu64(from + o + 8 * k);
            for (uint32_t k = 0; k < 4; ++k)
                g.st64(to + o + 8 * k, w[k]);
        }
        g.stu64(to + 0x80, g.ldu64(from + 0x80));
    };
    g.st32(at(0x270), outAt);
    copy88(at(0), rows);
    g.st32(at(0x274), at(0x160));
    copy12(at(0x90), v0At);
    copy12(at(0xA0), v1At);
    copy12(at(0xB0), v2At);
    copy12(at(0xC0), v3At);
    copy12(at(0xD0), v4At);
    uint32_t weightLeft = g.ld32(solver + 0x104);
    for (uint32_t o = 0; o < 0x20; o += 8) // shape's 0x38 bytes: 4 words, then 3
        g.stu64(at(0xE0) + o, g.ldu64(shape + o));
    for (uint32_t o = 0x20; o < 0x38; o += 8)
        g.stu64(at(0xE0) + o, g.ldu64(shape + o));
    copy88(at(0x160), at(0));
    copy12(at(0x1E8), at(0xA0));
    const uint32_t count = g.ld32(solver + 0xFC);
    copy12(at(0x1F4), at(0xB0));
    copy12(at(0x200), solver + 0x64);
    copy12(at(0x20C), at(0xC0));
    g.stf(at(0x254), g.ldf(at(0xE4)));
    ctx->f[2] = FPU_DIV_S(1.0f, g.ldf(at(0xE0)));
    g.stf(at(0x258), ctx->f[2]);
    ctx->f[0] = g.ldf(at(0xFC));
    g.stf(at(0x25C), ctx->f[0]);
    ctx->f[1] = g.ldf(at(0x100));
    g.stf(at(0x260), ctx->f[1]);
    copy12(at(0x218), at(0xD0));
    copy12(at(0x140), pair);
    copy12(at(0x14C), pair + 0xC);
    copy12(at(0x120), pointA);
    copy12(at(0x12C), pointB);
    // t2 / t3 as the first call sees them
    setReg64(ctx, 10, g.ldu64(solver + 0x64));
    setReg64(ctx, 11, g.ldu64(pair));
    // each row's share of shape +0x14: at most 3, the rest kept back
    // PS2RECOMP-QUIRK: with no rows, the divu by 0 and the break 7 that PS2Recomp lets pass
    const uint32_t total = g.ld32(at(0xF4)), each = count != 0 ? total / count : 0xFFFFFFFFu;
    const uint32_t per = each < 3 ? each : 3;
    uint32_t rest = total - mult(per, count);
    if (count != 0)
    {
        uint32_t i = 0;
        do
        {
            const uint32_t o = 4 * i;
            const uint32_t mode = local(0xF0);
            if (mode == 0)
            {
                const uint32_t weights = g.ld32(solver + 0x108);
                rest += per;
                if (weights == 0)
                    g.st32(at(0x264), 0);
                else if (weightLeft == 0)
                    g.st32(at(0x264), rest);
                else
                {
                    const uint32_t w = mult(rest - per, g.ld32(g.ld32(solver + 0xD0) + o));
                    g.st32(at(0x264), per + divu(w, weightLeft));
                }
            }
            else if (mode == 1)
                g.st32(at(0x264), local(0xF8));
            ++i;
            const uint32_t indexAt = g.ld32(solver + 0xDC) + o, extraAt = g.ld32(solver + 0xE8) + o;
            const uint32_t entryAt = local(0x1AC) + o;
            auto index = [&]() { return g.ld32(indexAt) >> 2; };
            for (const uint32_t w : {0x1ECu, 0x1F8u, 0x204u, 0x210u, 0x21Cu})
                g.st32(at(w), index());
            g.st32(at(0x1DC), g.ld32(extraAt));
            g.st32(at(0x1E0), g.ld32(entryAt));
            g.st32(at(0x1E4), index());
            g.st32(at(0x180), g.ld32(entryAt));
            const uint32_t extra = g.ld32(extraAt);
            g.st32(at(0x168), extra);
            for (const uint32_t w : {0x144u, 0x150u, 0x124u, 0x130u})
                g.st32(at(w), index());
            g.st32(at(0x268), local(0x114));
            g.st64(at(0x280), sext(i));
            g.st64(at(0x288), t9High);
            setReg(ctx, 2, local(0x114));
            setReg(ctx, 3, index());
            call(rdram, ctx, runtime, fn, {at(0x120), at(0x140), local(0x274), extra, fn, extraAt});
            // move the block on by the row
            const uint32_t x = g.ld32(g.ld32(solver + 0xDC) + o) >> 2;
            const uint32_t pointA4 = g.ld32(pointA + 4);
            const uint32_t y = g.ld32(local(0x1AC) + o), weight = g.ld32(g.ld32(solver + 0xD0) + o);
            const uint32_t w = g.ld32(g.ld32(solver + 0xE8) + o);
            const uint32_t rowBytes = mult(y, 0x60);
            g.st32(pointA + 4, pointA4 + x);
            weightLeft -= weight;
            const uint32_t step = g.ld32(g.ld32(solver + 0xDC) + o) >> 2;
            auto add = [&](uint32_t off, uint32_t by) { return std::pair<uint32_t, uint32_t>{off, local(off) + by}; };
            const std::pair<uint32_t, uint32_t> moved[] = {
                add(0x1C4, x << 3), add(0x164, w << 2), add(0x218, x << 4), add(0x160, rowBytes), add(0x17C, y << 2),
                add(0x1D0, x << 3), add(0x1E8, x << 4), add(0x1F4, x << 4), add(0x200, x << 4), add(0x20C, x << 4),
                add(0x120, x << 4)};
            const uint32_t pointB4 = g.ld32(pointB + 4);
            for (const auto &[off, value] : moved)
                g.st32(at(off), value);
            const uint32_t answer = local(0x138);
            g.st32(pointB + 4, pointB4 + step);
            rest -= answer;
            if (!(static_cast<int32_t>(rest) > -1))
                rest = 0;
            setReg(ctx, 11, 0xFFFFFFFFu); // t3
            setReg(ctx, 10, local(0x270)); // t2
            g.st32(g.ld32(local(0x270)) + o, answer);
        } while (i != g.ld32(solver + 0xFC));
    }
    const uint32_t rowCount = g.ld32(solver + 0xFC);
    g.st32(local(0x270) + 4, rowCount);
    ret(ctx, rowCount);
}
} // namespace fn_002b4b68

// ===== 0x2B51C8 AddJacobianTimesLambda (was 002b51c8_AddJacobianTimesLambda.cpp) =====
// 0x2B51C8 AddJacobianTimesLambda (out, J, lambda, k): adds the four Jacobian rows of entry k times the four lambdas to entry k's two vectors:
// out[k] (32 bytes) +0..+8 += sum_r J[k] (rows of 0x40 bytes) +r*0x40 +0..+8 * lambda[r], and likewise +0x10..+0x18 (f0 is left
// as the last product)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b51c8 {
PS2X_DECOMP(0x2B51C8, AddJacobianTimesLambda, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t k = arg(ctx, 3) * 32;
    const uint32_t out = arg(ctx, 0) + k, J = arg(ctx, 1) + k, lambda = arg(ctx, 2);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    for (uint32_t half = 0; half < 0x20; half += 0x10)
        for (uint32_t c = 0; c < 12; c += 4)
        {
            float sum = ld(out + half + c);
            for (uint32_t r = 0; r < 4; ++r)
            {
                ctx->f[0] = mul_s(ld(J + r * 0x40 + half + c), ld(lambda + r * 4));
                sum = add_s(sum, ctx->f[0]);
            }
            st(out + half + c, sum);
        }
    setReg(ctx, 2, out + 0x10); // v0 is left as the second vector's address
    retVoid(ctx);
}
} // namespace fn_002b51c8

// ===== 0x2B53E8 ApplySolverImpulses_2B53E8 (was 002b53e8_ApplySolverImpulses_2B53E8.cpp) =====
// 0x2B53E8 ApplySolverImpulses_2B53E8(velocities, outList, blockPtrs, blockList, {sources, ids} in t0, rows t1,
// pairs t2, lambdasA t3, stack: lambdasB): the solver's last step. The four list descriptors (rows: +0 array, +4
// bytes; the others +0 array, +4 count) are copied to the stack, as is the {sources, ids} pair (t0, 64 bits). For
// each pair (pairs: two body slots, -1 none) the block at blockPtrs[k] and the 0x40-byte one blockList[k] are
// cleared (their two vectors, +0xC / +0x1C / +0x2C / +0x3C kept) and both lists get the pair count; each row group
// (0x100 bytes: +0xC / +0x2C -1 when its body A / B is missing, +0x1C / +0x3C the pair slot) adds its Jacobian
// times lambdasA / lambdasB into those blocks (AddJacobianTimesLambda_2B51C8, 0 for A, 1 for B). Each listed body
// id's velocity (32 bytes) is set from its source (+0xC / +0x1C cleared) and the out entries are cleared (their
// count = the id count). Then each pair's body A velocity gets blockPtrs[k]'s first 32 bytes and out[A] the
// block's, body B the second 32 bytes. v0 / f0 as the game leaves them.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002b53e8 {
PS2X_DECOMP(0x2B53E8, ApplySolverImpulses_2B53E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t velWord = reg64(ctx, 4), srcWord = reg64(ctx, 8);
    const uint32_t outList = arg(ctx, 1), blockPtrs = arg(ctx, 2), blockList = arg(ctx, 3);
    const uint32_t rowsAt = reg(ctx, 9), pairsAt = reg(ctx, 10), lambdasAAt = reg(ctx, 11);
    const Frame frame(ctx, 0x1B0);
    auto at = [&](uint32_t o) { return frame.at(o); };
    auto copy = [&](uint32_t to, uint32_t from, uint32_t bytes) {
        for (uint32_t o = 0; o < bytes; o += 8)
            g.stu64(to + o, g.ldu64(from + o));
    };
    // the descriptors on the stack
    g.st64(at(0), velWord);
    g.st32(at(0xF0), outList);
    g.st64(at(0x10), srcWord);
    g.st32(at(0xF8), at(0x30));
    copy(at(0x20), rowsAt, 0x10);
    g.st32(at(0xF4), blockPtrs);
    g.stu64(at(0x30), g.ldu64(pairsAt));
    g.st32(at(0x38), g.ld32(pairsAt + 8));
    g.stu64(at(0x40), g.ldu64(lambdasAAt));
    g.st32(at(0x48), g.ld32(lambdasAAt + 8));
    g.st32(at(0xFC), at(0x40));
    const uint32_t lambdasBAt = g.ld32(at(0x1B0));
    g.stu64(at(0x50), g.ldu64(lambdasBAt));
    g.st32(at(0x58), g.ld32(lambdasBAt + 8));
    g.st32(at(0x100), at(0x50));
    const uint32_t idsAt = g.ld32(at(0x14));
    g.stu64(at(0x60), g.ldu64(idsAt));
    g.st32(at(0x68), g.ld32(idsAt + 8));
    // clear the blocks (two vectors each, the fourth words kept)
    const uint32_t pairCount = g.ld32(g.ld32(at(0xF8)) + 4);
    for (uint32_t k = 0; k < pairCount; ++k)
    {
        const uint32_t a = g.ld32(g.ld32(blockPtrs) + 4 * k), b = g.ld32(blockList) + 0x40 * k;
        for (const uint32_t o : {0x38u, 0x0u, 0x4u, 0x8u, 0x10u, 0x14u, 0x18u, 0x20u, 0x24u, 0x28u, 0x30u, 0x34u})
            g.st32(a + o, 0);
        for (const uint32_t o : {0x0u, 0x4u, 0x8u, 0x10u, 0x14u, 0x18u, 0x20u, 0x24u, 0x28u, 0x30u, 0x34u, 0x38u})
            g.st32(b + o, 0);
    }
    {
        const uint32_t count = g.ld32(g.ld32(at(0xF8)) + 4);
        g.st32(g.ld32(at(0xF4)) + 4, count);
        g.st32(blockList + 4, count);
    }
    // J^T lambda into the blocks
    if (const uint32_t groups = g.ld32(at(0x24)) >> 2; groups != 0)
    {
        g.st32(at(0x104), groups);
        for (uint32_t s = 0; s != g.ld32(at(0x104)); ++s)
        {
            const uint32_t row = g.ld32(at(0x20)) + 0x100 * s;
            const uint32_t slotA = g.ld32(row + 0x1C), hasB = g.ld32(row + 0x2C), slotB = g.ld32(row + 0x3C);
            if (g.ld32(row + 0xC) != 0xFFFFFFFFu)
            {
                call(rdram, ctx, runtime, 0x2B51C8u, {g.ld32(g.ld32(g.ld32(at(0xF4))) + 4 * slotA), row, g.ld32(g.ld32(at(0xFC))) + 0x10 * s, 0});
                call(rdram, ctx, runtime, 0x2B51C8u, {g.ld32(blockList) + 0x40 * slotA, g.ld32(at(0x20)) + 0x100 * s, g.ld32(g.ld32(at(0x100))) + 0x10 * s, 0});
            }
            if (hasB != 0xFFFFFFFFu)
            {
                const uint32_t rowB = g.ld32(at(0x20)) + 0x100 * s;
                call(rdram, ctx, runtime, 0x2B51C8u, {g.ld32(g.ld32(g.ld32(at(0xF4))) + 4 * slotB), rowB, g.ld32(g.ld32(at(0xFC))) + 0x10 * s, 1});
                call(rdram, ctx, runtime, 0x2B51C8u, {g.ld32(blockList) + 0x40 * slotB, rowB, g.ld32(g.ld32(at(0x100))) + 0x10 * s, 1});
            }
        }
    }
    // each listed body's velocity from its source; the out entries cleared
    const uint32_t idCount = g.ld32(at(0x64));
    if (idCount != 0)
    {
        uint32_t out = g.ld32(g.ld32(at(0xF0)));
        const uint32_t vel = g.ld32(at(0)), src = g.ld32(at(0x10)), ids = g.ld32(at(0x60));
        for (uint32_t k = 0; k != g.ld32(at(0x64)); ++k, out += 0x20)
        {
            const uint32_t id = g.ld32(ids + 4 * k), from = src + 32 * id, to = vel + 32 * id;
            g.st32(to + 0x1C, 0);
            g.st32(to, g.ld32(from));
            g.st32(to + 0xC, 0);
            g.st32(to + 4, g.ld32(from + 4));
            g.st32(out + 0xC, 0);
            g.st32(out + 0x1C, 0);
            for (const uint32_t o : {0x8u, 0x10u, 0x14u, 0x18u})
                g.st32(to + o, g.ld32(from + o));
            ctx->f[0] = g.ldf(from + 0x18);
            for (const uint32_t o : {0x0u, 0x4u, 0x8u, 0x10u, 0x14u, 0x18u})
                g.st32(out + o, 0);
        }
    }
    g.st32(g.ld32(at(0xF0)) + 4, g.ld32(at(0x64)));
    // each pair's blocks into its bodies' velocities and out entries (through stack copies, as the game has it)
    uint64_t v0 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(at(0x64)))));
    const uint32_t pairsTotal = g.ld32(g.ld32(at(0xF8)) + 4);
    for (uint32_t s = 0; s < pairsTotal; ++s)
    {
        const uint32_t pair = g.ld32(g.ld32(at(0xF8))) + 8 * s;
        v0 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(pair)));
        const uint32_t bodies[2] = {g.ld32(pair), g.ld32(pair + 4)};
        for (uint32_t side = 0; side < 2; ++side)
        {
            if (bodies[side] == 0xFFFFFFFFu)
                continue;
            const uint32_t half = 0x20 * side, copyAt = at(0x70 + 0x40 * side);
            copy(copyAt, g.ld32(g.ld32(g.ld32(at(0xF4))) + 4 * s) + half, 0x20);
            const uint32_t block = g.ld32(blockList) + 0x40 * s + half;
            const uint32_t vel = g.ld32(at(0)) + 32 * g.ld32(g.ld32(at(0x60)) + 4 * bodies[side]);
            const uint32_t out = 32 * bodies[side] + g.ld32(g.ld32(at(0xF0)));
            v0 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(vel)));
            for (const uint32_t o : {0x0u, 0x4u, 0x8u, 0x10u, 0x14u, 0x18u})
                g.stf(vel + o, FPU_ADD_S(g.ldf(vel + o), g.ldf(copyAt + o)));
            copy(copyAt + 0x20, block, 0x20);
            if (side == 0)
                v0 = g.ldu64(block + 0x10);
            for (const uint32_t o : {0x0u, 0x4u, 0x8u, 0x10u, 0x14u, 0x18u})
                g.stf(out + o, FPU_ADD_S(g.ldf(out + o), g.ldf(copyAt + 0x20 + o)));
            ctx->f[0] = g.ldf(copyAt + 0x38);
        }
    }
    setReg64(ctx, 2, v0);
    retVoid(ctx);
}
} // namespace fn_002b53e8

// ===== 0x2B5C08 GatherMatrixColumns (was 002b5c08_GatherMatrixColumns.cpp) =====
// 0x2B5C08 GatherMatrixColumns (out, base, index): copies 24 floats from the 32-byte-strided table at base + index*32 into out, transposed:
// out[row*4 + k] = table[k*16 + column] for the columns 0, 1, 2, 4, 5, 6 (skipping 3) and k 0-3 (rows 0x40 bytes apart). Returns the
// table address (f0 is left with the last float copied but one)
#include "decomp_d.h"
namespace fn_002b5c08 {
PS2X_DECOMP(0x2B5C08, GatherMatrixColumns, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0);
    const uint32_t table = arg(ctx, 1) + (arg(ctx, 2) << 5);
    uint32_t last = 0, beforeLast = 0;
    const uint32_t columns[6] = {0, 1, 2, 4, 5, 6};
    for (uint32_t row = 0; row < 6; ++row)
        for (uint32_t k = 0; k < 4; ++k)
        {
            const uint32_t v = g.ld32(table + k * 0x40 + columns[row] * 4);
            g.st32(out + (row * 4 + k) * 4, v);
            beforeLast = last;
            last = v;
        }
    // the game copies through f0 and f1 alternately: f0 ends with out[22], f1 with out[23]
    std::memcpy(&ctx->f[0], &beforeLast, 4);
    std::memcpy(&ctx->f[1], &last, 4);
    ret(ctx, table);
}
} // namespace fn_002b5c08

// ===== 0x2B5D68 LayoutSolverRows_2B5D68 (was 002b5d68_LayoutSolverRows_2B5D68.cpp) =====
// 0x2B5D68 LayoutSolverRows_2B5D68(solver, rows, groups, blocks): sets up the solver's sparse rows. The three
// descriptors (rows: +0 array of 0x100-byte row groups, +4 bytes, +8 the body count; groups / blocks: +0 an array,
// +4 count) are copied to the stack, blocks also to solver +0x58. Per body (solver +0x40 used counts, +4 another
// count, both cleared then counted from the groups' bodies A / B at +0xC / +0x2C, -1 none; +8 / +0x44 = the body
// count) and per block (blocks +0: bodies in it) the bodies' first row (+0x34, running over all of them) and first
// row inside the block (+0x10) are set; +0x80 is the total, +0x84 / +0x68 / +0x74 the group count, +0x38 / +0x14 /
// +0x7C the body count, +0x2C the total. Then for each group of each block (groups +0: bytes per block's list) the
// body pair goes to +0x64, and each side's row slot (first row + used, counted up) gets the group's Jacobian
// columns (GatherMatrixColumns_2B5C08 into solver +0 at 0x60 a slot, side 0 / 1), its slot minus the block's first
// slot at +0x70, the group index at +0x28 and its index in the block at +0x1C; +0x4C counts each block's rows,
// +0x20 all of them and +0x50 the blocks. v0 as the game leaves it.
#include "ps2x_decomp.h"
namespace fn_002b5d68 {
PS2X_DECOMP(0x2B5D68, LayoutSolverRows_2B5D68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t solver = arg(ctx, 0), rowsAt = arg(ctx, 1), groupsAt = arg(ctx, 2), blocksAt = arg(ctx, 3);
    const Frame frame(ctx, 0x130);
    auto at = [&](uint32_t o) { return frame.at(o); };
    auto inc = [&](uint32_t a) { g.st32(a, g.ld32(a) + 1); };
    // the descriptors on the stack (rows 16 bytes, the others 12), blocks also at solver +0x58
    g.stu64(at(0), g.ldu64(rowsAt));
    g.stu64(at(8), g.ldu64(rowsAt + 8));
    g.stu64(at(0x10), g.ldu64(groupsAt));
    g.st32(at(0x18), g.ld32(groupsAt + 8));
    g.stu64(at(0x20), g.ldu64(blocksAt));
    g.st32(at(0x28), g.ld32(blocksAt + 8));
    g.st32(at(0x30), at(0x10));
    g.stu64(solver + 0x58, g.ldu64(at(0x20)));
    g.st32(solver + 0x60, g.ld32(at(0x28)));
    // the bodies' counts, from the row groups
    {
        const uint32_t n = g.ld32(at(8)), other = g.ld32(solver + 4), used = g.ld32(solver + 0x40);
        for (uint32_t k = 0; k < n; ++k)
        {
            g.st32(used + 4 * k, 0);
            g.st32(other + 4 * k, 0);
        }
    }
    g.st32(solver + 8, g.ld32(at(8)));
    g.st32(solver + 0x44, g.ld32(at(8)));
    {
        const uint32_t groups = g.ld32(at(4)) >> 2, rows = g.ld32(at(0));
        for (uint32_t i = 0; i < groups; ++i)
        {
            const uint32_t a = g.ld32(rows + 0x100 * i + 0xC), b = g.ld32(rows + 0x100 * i + 0x2C);
            for (const uint32_t body : {a, b})
                if (body != 0xFFFFFFFFu)
                {
                    inc(g.ld32(solver + 0x40) + 4 * body);
                    inc(g.ld32(solver + 4) + 4 * body);
                }
        }
    }
    // each block's bodies: their first row overall (+0x34) and inside the block (+0x10)
    uint32_t total = 0;
    if (const uint32_t blockCount = g.ld32(at(0x24)); blockCount != 0)
    {
        const uint32_t list = g.ld32(at(0x20));
        uint32_t e = 0;
        for (uint32_t j = 0; j != blockCount;)
        {
            g.st32(at(0x38), ++j);
            const uint32_t counts = list + 4 * (j - 1);
            if (g.ld32(counts) == 0)
                continue;
            const uint32_t first = g.ld32(solver + 0x34), inside = g.ld32(solver + 0x10), used = g.ld32(solver + 0x40);
            uint32_t local = 0, k = 0;
            do
            {
                g.st32(first + 4 * e, total);
                g.st32(inside + 4 * e, local);
                const uint32_t v = g.ld32(used + 4 * e);
                local += v;
                total += v;
                ++e;
            } while (++k != g.ld32(counts));
        }
    }
    g.st32(solver + 0x80, total);
    g.st32(solver + 0x84, g.ld32(at(4)) >> 2);
    {
        const uint32_t n = g.ld32(at(8));
        g.st32(solver + 0x38, n);
        g.st32(solver + 0x14, n);
        g.st32(solver + 0x7C, n);
        const uint32_t used = g.ld32(solver + 0x40);
        for (uint32_t k = 0; k < n; ++k)
            g.st32(used + 4 * k, 0);
    }
    const uint32_t groupCount = g.ld32(solver + 0x84);
    uint32_t v0 = g.ld32(solver + 0x80);
    const uint32_t blockTotal = g.ld32(g.ld32(at(0x30)) + 4);
    g.st32(solver + 0x2C, v0);
    g.st32(solver + 0x68, groupCount);
    g.st32(solver + 0x74, groupCount);
    // the t1-t5 the game keeps on the stack around GatherMatrixColumns (their upper 64 bits as they came in)
    auto keep = [&](uint32_t o, uint64_t low, int r) {
        uint64_t high;
        std::memcpy(&high, reinterpret_cast<const uint8_t *>(&ctx->r[r]) + 8, 8);
        g.st64(at(o), low);
        g.st64(at(o + 8), high);
    };
    auto wide = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    if (blockTotal != 0)
    {
        g.st32(at(0x34), blockTotal);
        uint32_t group = 0, sum = 0;
        for (uint32_t j = 0;;)
        {
            const uint32_t block = j;
            g.st32(g.ld32(solver + 0x4C) + 4 * block, 0);
            g.st32(at(0x38), ++j);
            uint32_t local = 0;
            if (g.ld32(g.ld32(g.ld32(at(0x30))) + 4 * block) >> 2 != 0)
            {
                uint32_t s = 0;
                do
                {
                    const uint32_t row = g.ld32(at(0)) + 0x100 * group;
                    const uint32_t ends[2] = {g.ld32(row + 0xC), g.ld32(row + 0x2C)};
                    const uint32_t pairAt = g.ld32(solver + 0x64) + 8 * group;
                    g.st32(pairAt, ends[0]);
                    g.st32(pairAt + 4, ends[1]);
                    for (uint32_t side = 0; side < 2; ++side)
                    {
                        const uint32_t body = ends[side];
                        if (body == 0xFFFFFFFFu)
                            continue;
                        const uint32_t slot = g.ld32(g.ld32(solver + 0x34) + 4 * body) + g.ld32(g.ld32(solver + 0x40) + 4 * body);
                        keep(0x40, wide(group), 9);
                        keep(0x50, wide(sum), 10);
                        keep(0x60, wide(8 * group), 11);
                        keep(0x70, wide(0x100 * group), 12);
                        keep(0x80, reg64(ctx, 29), 13);
                        call(rdram, ctx, runtime, 0x2B5C08u, {g.ld32(solver) + 0x60 * slot, side == 0 ? row : g.ld32(at(0)) + 0x100 * group, side});
                        g.st32(g.ld32(solver + 0x70) + 8 * group + 4 * side, slot - sum);
                        inc(g.ld32(solver + 0x40) + 4 * body);
                        g.st32(g.ld32(solver + 0x28) + 4 * slot, group);
                        g.st32(g.ld32(solver + 0x1C) + 4 * slot, local);
                        inc(g.ld32(solver + 0x4C) + 4 * block);
                        inc(solver + 0x20);
                    }
                    ++group;
                    ++local;
                } while (++s != g.ld32(g.ld32(g.ld32(at(0x30))) + 4 * block) >> 2);
            }
            inc(solver + 0x50);
            v0 = g.ld32(g.ld32(solver + 0x4C) + 4 * block);
            sum += v0;
            if (j == g.ld32(at(0x34)))
                break;
        }
    }
    ret(ctx, v0);
}
} // namespace fn_002b5d68

// ===== 0x2B6468 BoxOutsideSegment (was 002b6468_BoxOutsideSegment.cpp) =====
// 0x2B6468 BoxOutsideSegment (box, seg): blends the segment's two ends (+0 and +0x10) with the weights at gp-0x7EC4 / gp-0x7EC0 both ways;
// returns 1 when on every axis one blended point lies beyond the box (below its min +0 or above its max +0x10)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b6468 {
PS2X_DECOMP(0x2B6468, BoxOutsideSegment, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0), seg = arg(ctx, 1);
    const float k1 = g.ldf(0x6BB070u - 0x7EC4u), k2 = g.ldf(0x6BB070u - 0x7EC0u);
    const float ax = g.ldf(seg), ay = g.ldf(seg + 4), az = g.ldf(seg + 8);
    const float bx = g.ldf(seg + 0x10), by = g.ldf(seg + 0x14), bz = g.ldf(seg + 0x18);
    const float hx = add_s(mul_s(bx, k1), mul_s(ax, k2)), hy = add_s(mul_s(by, k1), mul_s(ay, k2)), hz = add_s(mul_s(bz, k1), mul_s(az, k2));
    const float lx = add_s(mul_s(ax, k1), mul_s(bx, k2)), ly = add_s(mul_s(ay, k1), mul_s(by, k2)), lz = add_s(mul_s(az, k1), mul_s(bz, k2));
    uint32_t below = lt_s(g.ldf(box), lx) ? 1 : 0;
    if (lt_s(g.ldf(box + 4), ly))
        below += 2;
    uint32_t above = lt_s(hx, g.ldf(box + 0x10)) ? 1 : 0;
    if (lt_s(hy, g.ldf(box + 0x14)))
        above += 2;
    if (lt_s(hz, g.ldf(box + 0x18)))
        above += 4;
    ctx->f[0] = g.ldf(box + 8);
    if (lt_s(ctx->f[0], lz))
        below += 4;
    ret(ctx, (above | below) == 7 ? 1 : 0);
}
} // namespace fn_002b6468

// ===== 0x2B65A0 PickChildCell (was 002b65a0_PickChildCell.cpp) =====
// 0x2B65A0 PickChildCell (out, box, cell): cell is a min (+0) / max (+0x10) box; with the split weights at 0x408144 / 0x408148 it makes the
// inner bounds P = k1*max + k2*min and Q = k1*min + k2*max, and per axis notes whether box reaches above P and below Q.
// Unless every axis has one of the two, returns 0xFFFF; else picks a child (axes with both take a bit of rand, 0x316030),
// writes its box to out (per axis max or P, min or Q, as products by 0/1) and returns the child's axis bits
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b65a0 {
PS2X_DECOMP(0x2B65A0, PickChildCell, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t out = arg(ctx, 0), box = arg(ctx, 1), cell = arg(ctx, 2);
    const uint32_t random = jal(rdram, ctx, runtime, 0x316030u);
    const float k1 = g.ldf((0x6BB070u - 0x7EBCu)), k2 = g.ldf((0x6BB070u - 0x7EB8u));
    float P[3], Q[3], hi[3], lo[3];
    for (int i = 0; i < 3; ++i)
    {
        hi[i] = g.ldf(cell + 0x10 + i * 4);
        lo[i] = g.ldf(cell + i * 4);
    }
    for (int i = 0; i < 3; ++i)
        P[i] = add_s(mul_s(hi[i], k1), mul_s(lo[i], k2));
    for (int i = 0; i < 3; ++i)
        Q[i] = add_s(mul_s(lo[i], k1), mul_s(hi[i], k2));
    for (int i = 0; i < 3; ++i)
    {
        g.stf(frame.at(0x10 + i * 4), P[i]);
        g.stf(frame.at(i * 4), Q[i]);
    }
    uint32_t above = 0, below = 0;
    for (int i = 0; i < 3; ++i)
    {
        if (lt_s(P[i], g.ldf(box + 0x10 + i * 4)))
            above |= 1u << i;
        if (lt_s(g.ldf(box + i * 4), Q[i]))
            below |= 1u << i;
    }
    const uint32_t either = above | below, both = above & below;
    ctx->f[0] = Q[2];
    if (either != 7)
    {
        ret(ctx, 0xFFFF);
        return;
    }
    const uint32_t pick = (above & ~both) | (both & random);
    const uint32_t rest = either - pick;
    // the upper corner: max where the bit is clear, P where it is set
    for (int i = 0; i < 3; ++i)
    {
        const int32_t bit = (pick >> i) & 1;
        g.stf(out + 0x10 + i * 4, add_s(mul_s(g.ldf(cell + 0x10 + i * 4), cvtsw(1 - bit)), mul_s(P[i], cvtsw(bit))));
    }
    // the lower corner: min where the other bit is clear, Q where it is set
    for (int i = 0; i < 3; ++i)
    {
        const int32_t bit = (rest >> i) & 1;
        ctx->f[0] = add_s(mul_s(g.ldf(cell + i * 4), cvtsw(1 - bit)), mul_s(Q[i], cvtsw(bit)));
        g.stf(out + i * 4, ctx->f[0]);
    }
    ret(ctx, pick);
}
} // namespace fn_002b65a0

// ===== 0x2B6850 CreateCellGrid (was 002b6850_CreateCellGrid.cpp) =====
// 0x2B6850 CreateCellGrid (pool, owner, n, bounds, scale f12): takes 0xC020 bytes from the bump pool (+8) and lays out a grid workspace in
// it: the bounds (two 12-byte corners) at +0x7FE0 / +0x7FF0, owner at +0xC010, n at +0x801C, a free list of 0x197 20-byte
// nodes at +0x9830 (each holding the next index, from 2; the last 0x3FF), a free list of 0x3FE 4-byte slots at +0x8820 (next
// index from 1; the last 0x3FF), a sentinel at +0x9818-+0x982F, n cleared halfwords at +0xB810, +0xC00E = 1, scale at +0xC014
// and +0xC018 = 0. Returns the workspace
#include "decomp_d.h"
namespace fn_002b6850 {
PS2X_DECOMP(0x2B6850, CreateCellGrid, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), owner = arg(ctx, 1), n = arg(ctx, 2), bounds = arg(ctx, 3);
    const uint32_t b = g.ld32(pool + 8);
    g.st32(pool + 8, b + 0xC020);
    g.stu64(b + 0x7FF0, g.ldu64(bounds + 0x10));
    g.st32(b + 0x7FF8, g.ld32(bounds + 0x18));
    g.stu64(b + 0x7FE0, g.ldu64(bounds));
    g.st32(b + 0x7FE8, g.ld32(bounds + 8));
    g.st32(b + 0xC010, owner);
    g.st32(b + 0x801C, n);
    uint32_t index = 2;
    for (uint32_t node = b + 0x9830;; node += 0x14) // 20-byte nodes, each naming the next
    {
        g.st32(node, index);
        if (index++ >= 0x198)
            break;
    }
    g.st16(b + 0xC00E, 1);
    g.st32(b + 0x8000 + 0x198 * 0x14 + 0x181C, 0x3FF); // the last node ends the list
    index = 1;
    for (uint32_t slot = b + 0x8820;; slot += 4) // 4-byte slots, each naming the next
    {
        g.st16(slot, static_cast<uint16_t>(index));
        if (index++ >= 0x3FE)
            break;
    }
    g.st16(b + 0x8000 + 0x3FE * 4 + 0x820, 0x3FF);
    g.st32(b + 0x981C, 0x3FF);
    g.st16(b + 0x981A, 0);
    for (uint32_t at : {0x9820u, 0x982Eu, 0x9822u, 0x9824u, 0x9826u, 0x9828u, 0x982Au, 0x982Cu})
        g.st16(b + at, 0x83FF);
    if (n != 0)
    {
        // the game's loop is unrolled by four: the remainder first (one when n is negative), then groups of four
        const uint32_t first = static_cast<int32_t>(n) <= 0 ? 1u : (n & 3);
        uint32_t i = 0;
        for (; i < first; ++i)
            g.st16(b + 0xB810 + i * 2, 0);
        for (; i < n; i += 4)
            for (uint32_t k = 0; k < 4; ++k)
                g.st16(b + 0xB810 + (i + k) * 2, 0);
    }
    uint32_t scale;
    std::memcpy(&scale, &ctx->f[12], 4);
    g.st32(b + 0xC014, scale);
    g.st32(b + 0xC018, 0);
    ret(ctx, b);
}
} // namespace fn_002b6850

// ===== 0x2B6A08 FindGridPairs_2B6A08 (was 002b6a08_FindGridPairs_2B6A08.cpp) =====
// 0x2B6A08 FindGridPairs_2B6A08(grid, box, id): links object id to every object in the grid's octree whose box
// overlaps box (boxes: max xyz at +0, min xyz at +0x10). Walks the tree from node 0 with the root box (grid
// +0x7FE0) on a stack queue of 32-byte boxes (sp +0) and u16 nodes (sp +0x2800). For each node it scans the node's
// own object list (the word at grid +0x981C + 0x14 * node, low 10 bits; slots at +0x881E, next at +0x8820, 0x3FF
// ends), then splits the node's box at c1 = min * w1 + max * w0 and c2 = max * w1 + min * w0 (w1 gp -0x7EB4, w0 gp
// -0x7EB0), keeps the octants the box reaches (octant bit 0 set = the upper x half, 1 = y, 2 = z) and for each
// child halfword (+0x9820 + 0x14 * node + 2 * i): bit 15 set = an object list to scan, else a child node pushed
// with its octant's box. Each object tested counts gp -0x7610; an overlapping one not marked in the pair bit table
// (grid +0xC018: bit table[id] * stride + table[other], u16 table at +0xB810) counts gp -0x760C and goes to
// LinkPair_2B7D28 (grid +0xC010 word, id, other). The t registers the game keeps on the stack around each call are
// written there as well, and f0, the FPU condition, lo and hi are left as the game leaves them. v0 = 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002b6a08 {
PS2X_DECOMP(0x2B6A08, FindGridPairs_2B6A08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t grid = arg(ctx, 0), box = arg(ctx, 1), id = arg(ctx, 2) & 0xFFFF;
    const uint32_t base = grid + 0x8000, gp = reg(ctx, 28);
    const uint64_t grid64 = reg64(ctx, 4); // t0 is a copy of the whole a0
    // the upper 64 bits of the t registers saved below (nothing here changes them)
    uint64_t up[26];
    for (int n = 8; n < 26; ++n)
        std::memcpy(&up[n], reinterpret_cast<const uint8_t *>(&ctx->r[n]) + 8, 8);
    const Frame frame(ctx, 0x2C30);
    auto at = [&](uint32_t o) { return frame.at(o); };
    auto sq = [&](uint32_t o, uint64_t low, int n) { g.st64(at(o), low); g.st64(at(o) + 8, up[n]); };
    auto copy16 = [&](uint32_t to, uint32_t from) { g.st64(to, g.ld64(from)); g.st64(to + 8, g.ld64(from + 8)); };
    auto bump = [&](uint32_t a, int32_t by) { g.st32(a, g.ld32(a) + static_cast<uint32_t>(by)); };
    // mult rd / madd rd: the EE's 3-operand forms, which also set lo and hi
    auto setLoHi = [&](uint64_t v) {
        ctx->lo = sext(static_cast<uint32_t>(v));
        ctx->hi = sext(static_cast<uint32_t>(v >> 32));
    };
    auto mult = [&](uint32_t a, uint32_t b) {
        setLoHi(static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b)));
        return static_cast<uint32_t>(ctx->lo);
    };
    auto madd = [&](uint32_t a, uint32_t b) {
        const uint64_t hiLo = static_cast<uint64_t>(static_cast<uint32_t>(ctx->hi)) << 32;
        const uint64_t acc = hiLo | static_cast<uint32_t>(ctx->lo);
        setLoHi(acc + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b)));
        return static_cast<uint32_t>(ctx->lo);
    };
    const float w1 = g.ldf(gp - 0x7EB4), w0 = g.ldf(gp - 0x7EB0);
    g.st32(at(0x2AC8), grid + 0x981C);
    copy16(at(0), grid + 0x7FE0);
    copy16(at(0x10), grid + 0x7FF0);
    g.st32(at(0x2ACC), id * 2);
    g.st32(at(0x2AC0), 1); // boxes queued
    g.st32(at(0x2AD8), at(0x2800));
    g.st16(at(0x2800), 0);
    g.st32(at(0x2ADC), at(0x10));
    g.st32(at(0x2AE0), 2);    // node stack offset (just past the top)
    g.st32(at(0x2AE4), 0x20); // box queue offset
    uint32_t boxTop = at(0x20), nodeTop = at(0x2802);
    // scan an object list; f0 is the last value the overlap test loaded, and stays as the call leaves it
    auto scan = [&](uint32_t head, auto &&save) {
        auto le = [&](float a, float b) { return setCC(ctx, FPU_C_LE_S(a, b)); };
        for (uint32_t k = head; k != 0x3FF; k = g.ld16(base + 0x820 + 4 * k))
        {
            const uint32_t other = g.ld16(base + 0x81E + 4 * k) & 0x3FF;
            bump(gp - 0x7610, 1);
            const uint32_t ob = grid + 32 * other;
            ctx->f[0] = g.ldf(ob + 0x10);
            if (!le(ctx->f[0], g.ldf(box + 0x0)))
                continue;
            ctx->f[0] = g.ldf(ob + 0x0);
            if (!le(g.ldf(box + 0x10), ctx->f[0]))
                continue;
            ctx->f[0] = g.ldf(box + 0x4);
            if (!le(g.ldf(ob + 0x14), ctx->f[0]))
                continue;
            ctx->f[0] = g.ldf(ob + 0x4);
            if (!le(g.ldf(box + 0x14), ctx->f[0]))
                continue;
            ctx->f[0] = g.ldf(box + 0x8);
            if (!le(g.ldf(ob + 0x18), ctx->f[0]))
                continue;
            ctx->f[0] = g.ldf(box + 0x18);
            if (!le(ctx->f[0], g.ldf(ob + 0x8)))
                continue;
            const uint32_t table = g.ld32(base + 0x4018);
            if (table != 0)
            {
                const uint32_t bit = mult(g.ld16(base + 0x3810 + g.ld32(at(0x2ACC))), g.ld32(table + 4)) +
                                     g.ld16(base + 0x3810 + 2 * other);
                if (g.ld32(table + 0xC + 4 * (bit >> 5)) & (1u << (bit & 0x1F)))
                    continue; // already a pair
            }
            bump(gp - 0x760C, 1);
            save();
            call(rdram, ctx, runtime, 0x2B7D28u, {g.ld32(base + 0x4010), id, other, table});
        }
    };
    do
    {
        // pop a node and its box
        boxTop -= 0x20;
        nodeTop -= 2;
        bump(at(0x2AE0), -2);
        bump(at(0x2AE4), -0x20);
        copy16(at(0x2AA0), boxTop);        // max
        bump(at(0x2AC0), -1);
        copy16(at(0x2AB0), boxTop + 0x10); // min
        ctx->lo = sext(g.ld32(at(0x2AC8)));
        const uint32_t node = g.ld16(nodeTop);
        const uint32_t word = madd(node, 0x14); // grid + 0x981C + 0x14 * node
        g.st32(at(0x2AC4), node);
        if (const uint32_t head = g.ld16(word) & 0x3FF; head != 0x3FF)
            scan(head, [&] {
                sq(0x2AF0, grid64, 8);
                sq(0x2B20, sext(boxTop), 11);
                sq(0x2B30, sext(nodeTop), 12);
                sq(0x2B60, id, 15);
            });
        // the split points and the octants the box reaches
        float mx[3], mn[3], c1[3], c2[3];
        for (int k = 0; k < 3; ++k)
        {
            mx[k] = g.ldf(at(0x2AA0) + 4 * k);
            mn[k] = g.ldf(at(0x2AB0) + 4 * k);
            c1[k] = FPU_ADD_S(FPU_MUL_S(mn[k], w1), FPU_MUL_S(mx[k], w0));
            g.stf(at(0x2A90) + 4 * k, c1[k]);
        }
        for (int k = 0; k < 3; ++k)
        {
            c2[k] = FPU_ADD_S(FPU_MUL_S(mx[k], w1), FPU_MUL_S(mn[k], w0));
            g.stf(at(0x2A80) + 4 * k, c2[k]);
        }
        uint32_t octants = 0xFF;
        static const uint32_t kHigh[3] = {0x55, 0x33, 0x0F}, kLow[3] = {0xAA, 0xCC, 0xF0}; // per axis
        for (int k = 0; k < 3; ++k)
        {
            ctx->f[0] = g.ldf(box + 0x10 + 4 * k);
            if (setCC(ctx, FPU_C_LT_S(c2[k], ctx->f[0])))
                octants &= kLow[k]; // the box is above the split: upper halves only
            ctx->f[0] = g.ldf(box + 4 * k);
            if (setCC(ctx, FPU_C_LT_S(ctx->f[0], c1[k])))
                octants &= kHigh[k]; // below it: lower halves only
        }
        g.st32(at(0x2AD0), base);
        g.st32(at(0x2AD4), id * 2);
        uint32_t pushNode = g.ld32(at(0x2AE0)) + g.ld32(at(0x2AD8));
        uint32_t pushBox = g.ld32(at(0x2ADC)) + g.ld32(at(0x2AE4)); // the min half of the next queue entry
        for (uint32_t i = 0; i < 8; ++i)
        {
            if (!(octants >> i & 1))
                continue;
            const uint32_t childAt = g.ld32(at(0x2AD0)) + 0x1820 + 2 * i + mult(g.ld32(at(0x2AC4)), 0x14);
            const uint32_t child = g.ld16(childAt);
            if (child & 0x8000)
            {
                if (const uint32_t head = child & 0x3FF; head != 0x3FF)
                    scan(head, [&] {
                        sq(0x2AF0, grid64, 8);
                        sq(0x2B00, sext(base + 0x81E), 9);
                        sq(0x2B10, sext(pushNode), 10);
                        sq(0x2B20, sext(boxTop), 11);
                        sq(0x2B30, sext(nodeTop), 12);
                        sq(0x2B40, 0x3FF, 13);
                        sq(0x2B50, 1, 14);
                        sq(0x2B60, id, 15);
                        sq(0x2B70, i + 1, 25);
                    });
                continue;
            }
            // a child node: its octant's box (bit set = the upper part, from the split point)
            auto w = [](uint32_t b) { return FPU_CVT_S_W(b); };
            const uint32_t j = 7 - i;
            for (int k = 0; k < 3; ++k)
            {
                const uint32_t b = i >> k & 1;
                const float low = FPU_MUL_S(g.ldf(at(0x2AB0) + 4 * k), w(1 - b));
                g.stf(pushBox + 4 * k, FPU_ADD_S(low, FPU_MUL_S(g.ldf(at(0x2A90) + 4 * k), w(b))));
            }
            g.st16(pushNode, child);
            pushNode += 2;
            nodeTop += 2;
            boxTop += 0x20;
            bump(at(0x2AE0), 2);
            bump(at(0x2AE4), 0x20);
            bump(at(0x2AC0), 1);
            for (int k = 0; k < 3; ++k)
            {
                const uint32_t b = j >> k & 1;
                const float high = FPU_MUL_S(g.ldf(at(0x2A80) + 4 * k), w(b));
                g.stf(pushBox - 0x10 + 4 * k, FPU_ADD_S(FPU_MUL_S(g.ldf(at(0x2AA0) + 4 * k), w(1 - b)), high));
                if (k == 2)
                    ctx->f[0] = high;
            }
            pushBox += 0x20;
        }
    } while (static_cast<int32_t>(g.ld32(at(0x2AC0))) > 0);
    ret(ctx, 0);
}
} // namespace fn_002b6a08
