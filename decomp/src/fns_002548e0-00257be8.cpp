// Hand-written game functions 0x2548E0 to 0x257BE8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x2548E0 ReturnA0_2548E0
//   0x2548E8 DestroyAtomicCallback
//   0x254918 AtomicStreamRead254918
//   0x254B80 UpdateKeyframe254B80
//   0x254CF0 AtomicGetWorldBoundingSphere254CF0
//   0x254E60 CloseWorldModule254E60
//   0x254F28 SetGpPair7A3C
//   0x254F40 OpenFreeListModule254F40
//   0x255028 CameraLightPlugin10Attach
//   0x255098 RpClumpGetNumAtomics
//   0x2550E0 RpClumpRender
//   0x255168 RpClumpForAllAtomics
//   0x2551E0 RpClumpForAllCameras
//   0x255260 RpClumpForAllLights
//   0x2552E0 NewObject2552E0
//   0x255408 SetAtomicGeometry
//   0x2554D0 RpAtomicDestroy
//   0x255558 AtomicClone255558
//   0x255658 RpClumpClone
//   0x255708 SetHandler28
//   0x255728 NewWorldSectorLists
//   0x2557E0 DestroyPluginObject2557E0
//   0x255888 LinkNode40
//   0x2558B8 UnlinkNode40
//   0x2558E0 LinkEntry10
//   0x255918 UnlinkEntry
//   0x255950 LinkEntry18
//   0x255988 UnlinkPluginLink
//   0x2559D0 Call254918WithEmptyPair
//   0x2559F8 StreamReadClump
//   0x255E78 RpAtomicRegisterPlugin
//   0x255EC0 RpClumpRegisterPlugin
//   0x255F08 RpAtomicRegisterPluginStream
//   0x255F40 RpAtomicSetStreamAlwaysCallBack
//   0x255F68 RpAtomicSetStreamRightsCallBack
//   0x255F90 Call24E248With5C11E0
//   0x255FC0 RpAtomicSetFrame
//   0x255FF8 DestroyWorldObject255FF8
//   0x256090 SetFB8IncFBC
//   0x2560B8 DecCount3FBC
//   0x2560E0 BoundingSphere2560E0
//   0x256250 GeometryAddMorphTargets256250
//   0x256498 Call256250With1
//   0x2564C0 SetShorts3
//   0x2564D8 RpGeometryTriangleSetMaterial
//   0x256560 GetShorts3
//   0x256598 RpGeometryForAllMaterials
//   0x256620 RpGeometryLock
//   0x256670 BuildGeometryMesh
//   0x256948 GeometryCreate256948
//   0x256C08 IncrementHalfE
//   0x256C20 RpGeometryDestroy
//   0x256C90 RpGeometryRegisterPlugin
//   0x256CD8 RpGeometryRegisterPluginStream
//   0x256D10 RpGeometryGetPluginOffset
//   0x256D38 StreamReadGeometry
//   0x2570C0 Call2577D0
//   0x2570E0 ReturnA0_2570E0
//   0x2570E8 SetFloat14AndLink
//   0x257128 SetRangeAllSame
//   0x257188 AcosOfNegZ
//   0x257550 RpLightSetConeAngle
//   0x2575C8 RpLightRegisterPlugin
//   0x257610 PrintTo5C1228
//   0x257658 StreamReadLight257658
//   0x2577D0 RpLightDestroy
//   0x257830 LightCreate257830
//   0x257918 DestroyCurrentSlot6B3FC0
//   0x2579B0 OpenFreeListModule2579B0
//   0x257A40 ReadGlobals6B3FD0
//   0x257AB8 WriteBounds257AB8
//   0x257B20 HasData08
//   0x257B48 SetGpPair7A24
//   0x257B58 CreateCurrentSlot6B3FC8
//   0x257BE8 ReleaseCurrentSlot6B3FC8

// ===== 0x2548E0 ReturnA0_2548E0 (was 002548e0_ReturnA0_2548E0.cpp) =====
// 0x2548E0 ReturnA0_2548E0(a0): returns a0 (the whole register). The instructions before it are dead.
#include "ps2x_decomp.h"
namespace fn_002548e0 {
PS2X_DECOMP(0x2548E0, ReturnA0_2548E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_002548e0

// ===== 0x2548E8 DestroyAtomicCallback (was 002548e8_DestroyAtomicCallback.cpp) =====
// 0x2548E8 DestroyAtomicCallback(x): a for-all callback: destroys the atomic (0x2554D0 RpAtomicDestroy). Returns x.
#include "ps2x_decomp.h"
namespace fn_002548e8 {
PS2X_DECOMP(0x2548E8, DestroyAtomicCallback, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x2554D0u);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002548e8

// ===== 0x254918 AtomicStreamRead254918 (was 00254918_AtomicStreamRead254918.cpp) =====
// 0x254918 AtomicStreamRead254918(stream, frames, geometries) (RenderWare atomic stream read): a struct chunk
// (0x249C28 type 1, version 0x35000..0x37002) of four words {frame index, geometry index, flags, unused} read into a
// zeroed quadword; a new atomic (0x2552E0) gets the flags byte at +2, its frame from the frame list {array +0,
// count +4} when that has any (0x255FC0), and its geometry from the geometry list the same way (0x255408(atomic,
// geometry, 0)) or else from a geometry chunk (type 0xF, 0x256D38) that it then holds alone (0x256C20 drops the
// read's reference). Extension data comes last (0x24DC20 with the atomic registry at 0x5C11E0, the words at
// 0x6B3FB0 / 0x6B3FB4 cleared first), then the rights callback (0x24DDB0) when gp-0x70C0 is set. Returns the atomic;
// failures report error 0x8000001A (or 0x80000004 for a bad version, {2, code}) and give 0, destroying the atomic
// (0x2554D0) only in the geometry chunk steps.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00254918 {
PS2X_DECOMP(0x254918, AtomicStreamRead254918, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    // the game's locals live in s0-s5 while its callees run (they save them on the stack); the caller's come back
    struct Restore
    {
        uint8_t *rdram;
        R5900Context *ctx;
        uint32_t base;
        ~Restore()
        {
            static const uint32_t kAt[6] = {0x90, 0x80, 0x70, 0x60, 0x50, 0x40};
            for (int i = 0; i < 6; ++i)
                std::memcpy(&ctx->r[16 + i], ps2x_decomp::mem(rdram, base + kAt[i]), 16);
        }
    } restoreSaved{rdram, ctx, frame.at(0)};
    auto keep = [&](int s, uint32_t v) { setReg(ctx, 16 + s, v); };
    const uint32_t stream = arg(ctx, 0), frames = arg(ctx, 1), geometries = arg(ctx, 2);
    const uint32_t error = frame.at(0), data = frame.at(0x10), length = frame.at(0x20), version = frame.at(0x24);
    constexpr uint32_t kRegistry = 0x5C11E0u;
    keep(2, stream);
    keep(3, frames);
    keep(4, version);
    keep(5, geometries);

    auto fail = [&](uint32_t code)
    {
        g.st32(error, 2);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {code}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    };
    auto goodVersion = [&] { return g.ld32(version) - 0x35000u < 0x2003u; };

    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 1, length, version}) == 0)
        return fail(0x8000001Au);
    keep(0, 0xFFFCB000u);
    if (!goodVersion())
        return fail(0x80000004u);
    g.st64(data, 0);
    g.st64(data + 8u, 0);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, data, g.ld32(length)}) != g.ld32(length))
        return fail(0x8000001Au);

    const uint32_t atomic = call(rdram, ctx, runtime, 0x2552E0u, {});
    keep(1, atomic);
    if (atomic == 0)
        return ret(ctx, 0);
    g.st8(atomic + 2u, g.ld8(data + 8u));
    if (g.ld32(frames + 4u) != 0)
        call(rdram, ctx, runtime, 0x255FC0u, {atomic, g.ld32(g.ld32(frames) + 4u * g.ld32(data))});
    if (g.ld32(geometries + 4u) != 0)
        call(rdram, ctx, runtime, 0x255408u, {atomic, g.ld32(g.ld32(geometries) + 4u * g.ld32(data + 4u)), 0});
    else
    {
        if (call(rdram, ctx, runtime, 0x249C28u, {stream, 0xF, 0, version}) == 0)
        {
            call(rdram, ctx, runtime, 0x2554D0u, {atomic});
            return fail(0x8000001Au);
        }
        if (!goodVersion())
        {
            call(rdram, ctx, runtime, 0x2554D0u, {atomic});
            return fail(0x80000004u);
        }
        const uint32_t geometry = call(rdram, ctx, runtime, 0x256D38u, {stream});
        keep(0, geometry);
        if (geometry == 0)
        {
            call(rdram, ctx, runtime, 0x2554D0u, {atomic});
            return fail(0x8000001Au);
        }
        call(rdram, ctx, runtime, 0x255408u, {atomic, geometry, 0});
        call(rdram, ctx, runtime, 0x256C20u, {geometry});
    }

    keep(0, kRegistry);
    g.st32(0x6B3FB0u, 0);
    g.st32(0x6B3FB4u, 0);
    if (call(rdram, ctx, runtime, 0x24DC20u, {kRegistry, stream, atomic}) == 0)
        return fail(0x8000001Au);
    const uint32_t rights = g.ld32(reg(ctx, 28) - 0x70C0u), rightsData = g.ld32(reg(ctx, 28) - 0x70BCu);
    setReg(ctx, 7, rightsData);
    if (rights != 0)
        call(rdram, ctx, runtime, 0x24DDB0u, {kRegistry, rights, atomic, rightsData});
    return ret(ctx, atomic);
}
} // namespace fn_00254918

// ===== 0x254B80 UpdateKeyframe254B80 (was 00254b80_UpdateKeyframe254B80.cpp) =====
// 0x254B80 UpdateKeyframe254B80(object): with an animation (+0x18; frame count +0x18, 28-byte frames +0x5C), puts
// the current pose (four floats from frame +4) into object+0x1C: frame A (+0x50) when A and B (+0x52) are the
// same valid frame, A + (B - A) * (+0x58 * +0x5C) when both are valid and differ, else frame 0. Then clears flag
// bit 1 of +0x4C and sets bit 0 of byte +3 (pose changed).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00254b80 {
namespace
{
uint32_t multLo(R5900Context* ctx, uint32_t a, uint32_t b) // mult: rd, lo and hi
{
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    return static_cast<uint32_t>(product);
}
} // namespace

PS2X_DECOMP(0x254B80, UpdateKeyframe254B80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0), anim = g.ld32(object + 0x18u), state = object + 0x4Cu;
    if (anim == 0)
        return retVoid(ctx);
    const int32_t a = static_cast<int16_t>(g.ld16(state + 4u)), b = static_cast<int16_t>(g.ld16(state + 6u));
    const int32_t count = static_cast<int32_t>(g.ld32(anim + 0x18u));
    const uint32_t frames = g.ld32(anim + 0x5Cu);
    auto copyFrame = [&](uint32_t frame) // ldl / ldr, sdl / sdr: 16 bytes, no alignment needed
    {
        uint8_t bytes[16];
        for (uint32_t i = 0; i < 16; ++i)
            bytes[i] = g.ld8(frame + 4u + i);
        for (uint32_t i = 0; i < 16; ++i)
            g.st8(object + 0x1Cu + i, bytes[i]);
    };
    if (a != b && a < count && b < count)
    {
        const uint32_t fb = frames + multLo(ctx, static_cast<uint32_t>(b), 0x1Cu);
        const uint32_t fa = frames + multLo(ctx, static_cast<uint32_t>(a), 0x1Cu);
        const float t = mul_s(g.ldf(state + 0xCu), g.ldf(state + 0x10u));
        const float a4 = g.ldf(fa + 0x10u);
        g.stf(object + 0x28u, add_s(mul_s(sub_s(g.ldf(fb + 0x10u), a4), t), a4));
        float dx = sub_s(g.ldf(fb + 4u), g.ldf(fa + 4u));
        g.stf(object + 0x1Cu, dx);
        float dy = sub_s(g.ldf(fb + 8u), g.ldf(fa + 8u));
        g.stf(object + 0x20u, dy);
        float dz = sub_s(g.ldf(fb + 0xCu), g.ldf(fa + 0xCu));
        dx = mul_s(dx, t);
        dz = mul_s(dz, t);
        g.stf(object + 0x1Cu, dx);
        dy = mul_s(dy, t);
        g.stf(object + 0x24u, dz);
        g.stf(object + 0x20u, dy);
        dx = add_s(dx, g.ldf(fa + 4u));
        g.stf(object + 0x1Cu, dx);
        dy = add_s(dy, g.ldf(fa + 8u));
        g.stf(object + 0x20u, dy);
        const float az = g.ldf(fa + 0xCu);
        dz = add_s(dz, az);
        g.stf(object + 0x24u, dz);
        ctx->f[0] = az;
        ctx->f[1] = dy;
        ctx->f[2] = dz;
        ctx->f[3] = dx;
        ctx->f[4] = t;
    }
    else if (a == b && a < count && b < count)
        copyFrame(frames + multLo(ctx, static_cast<uint32_t>(a), 0x1Cu));
    else
        copyFrame(frames);
    const uint32_t flags = g.ld32(state) & 0xFFFFFFFDu;
    g.st32(state, flags);
    g.st8(object + 3u, static_cast<uint8_t>(g.ld8(object + 3u) | 1u));
    return ret(ctx, flags);
}
} // namespace fn_00254b80

// ===== 0x254CF0 AtomicGetWorldBoundingSphere254CF0 (was 00254cf0_AtomicGetWorldBoundingSphere254CF0.cpp) =====
// 0x254CF0 AtomicGetWorldBoundingSphere254CF0(atomic) (RenderWare RpAtomicGetWorldBoundingSphere): brings an
// interpolated atomic (+0x4C bit 1) up to date first (0x254B80). When its frame (+4) is dirty (0x226140) or the
// sphere is (byte +3 bit 0), the world sphere (+0x2C centre, +0x38 radius) is made again from the local one (+0x1C,
// radius +0x28) through the frame's LTM (0x226528, 0x24EBA8 for the centre): the radius is scaled by the longest
// axis of a matrix not flagged orthonormal (+0xC & 3 == 3), and the dirty bit is cleared. Returns the world sphere.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include <cstring>
namespace fn_00254cf0 {
PS2X_DECOMP(0x254CF0, AtomicGetWorldBoundingSphere254CF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t atomic = arg(ctx, 0);
    const uint32_t rwFrame = g.ld32(atomic + 4u), sphere = atomic + 0x2Cu;

    if (g.ld32(atomic + 0x4Cu) & 2u)
        call(rdram, ctx, runtime, 0x254B80u, {atomic});
    if (call(rdram, ctx, runtime, 0x226140u, {rwFrame}) == 0 && (g.ld8(atomic + 3u) & 1u) == 0)
        return ret(ctx, sphere);

    const uint32_t ltm = call(rdram, ctx, runtime, 0x226528u, {rwFrame});
    call(rdram, ctx, runtime, 0x24EBA8u, {sphere, atomic + 0x1Cu, ltm});
    float radius;
    if ((g.ld32(ltm + 0xCu) & 3u) == 3u)
        radius = g.ldf(atomic + 0x28u);
    else
    {
        auto lengthSquared = [&](uint32_t v)
        {
            return add_s(add_s(mul_s(g.ldf(v), g.ldf(v)), mul_s(g.ldf(v + 4u), g.ldf(v + 4u))), mul_s(g.ldf(v + 8u), g.ldf(v + 8u)));
        };
        const float right = lengthSquared(ltm), up = lengthSquared(ltm + 0x10u), at = lengthSquared(ltm + 0x20u);
        // the game's comparisons, kept as they are (NaNs fall through the same way)
        float longest;
        if (le_s(at, up) ? le_s(up, right) : le_s(at, right))
            longest = right;
        else
            longest = le_s(at, up) ? up : at;
        radius = mul_s(g.ldf(atomic + 0x28u), sqrt_s(longest));
    }
    g.stf(atomic + 0x38u, radius);
    ctx->f[0] = radius;
    g.st8(atomic + 3u, static_cast<uint8_t>(g.ld8(atomic + 3u) & 0xFEu));
    return ret(ctx, sphere);
}
} // namespace fn_00254cf0

// ===== 0x254E60 CloseWorldModule254E60 (was 00254e60_CloseWorldModule254E60.cpp) =====
// 0x254E60 CloseWorldModule254E60(x): for the two free lists in the engine-globals block at the offset in 0x6B3FA8:
// walks +4 with 0x24C840(list, 0x254300, 0) and +0 with 0x24C840(list, 0x254320, 0), destroys +0 then +4
// (0x24C418), decrements the counter at 0x6B3FAC and clears both words. Returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00254e60 {
PS2X_DECOMP(0x254E60, CloseWorldModule254E60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t x = reg64(ctx, 4);
    auto block = [&]() { return g.ld32(0x6B3FA8u) + rw_engine::kGlobals; };
    setReg(ctx, 2, block());
    call(rdram, ctx, runtime, 0x24C840u, {g.ld32(block() + 4), 0x254300u, 0});
    setReg(ctx, 3, block());
    call(rdram, ctx, runtime, 0x24C840u, {g.ld32(block()), 0x254320u, 0});
    setReg(ctx, 3, block());
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(block())});
    setReg(ctx, 3, block());
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(block() + 4)});
    const uint32_t count = g.ld32(0x6B3FACu) - 1;
    const uint32_t b = block();
    g.st32(0x6B3FACu, count);
    g.st32(b + 4, 0);
    g.st32(b, 0);
    setReg(ctx, 4, count);
    setReg(ctx, 3, b);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00254e60

// ===== 0x254F28 SetGpPair7A3C (was 00254f28_SetGpPair7A3C.cpp) =====
// 0x254F28 SetGpPair7A3C(a, b): stores a at gp-0x7A3C and b at gp-0x7A38. v0 is left as it came in.
#include "ps2x_decomp.h"
namespace fn_00254f28 {
PS2X_DECOMP(0x254F28, SetGpPair7A3C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(reg(ctx, 28) - 0x7A3Cu, reg(ctx, 4));
    g.st32(reg(ctx, 28) - 0x7A38u, reg(ctx, 5));
    retVoid(ctx);
}
} // namespace fn_00254f28

// ===== 0x254F40 OpenFreeListModule254F40 (was 00254f40_OpenFreeListModule254F40.cpp) =====
// 0x254F40 OpenFreeListModule254F40(instance, offset): a module open callback: keeps offset at 0x6B3FA8 and makes
// the module's two free lists (RwFreeListCreateAndPreallocateSpace 0x24C338(the size at 0x5C11E0, the words at
// gp-0x7A3C, 0x10, gp-0x7A38, 0x704298, 0x40010), then (0x5C11F8, gp-0x7A34, 0x10, gp-0x7A30, 0x7042C0, 0x40014))
// into the module's words +0 / +4 at 0x730FC8 + offset. Without the first it returns 0; without the second the
// first is destroyed again (0x24C418) and cleared and it returns 0; with both the open count at 0x6B3FAC grows and
// instance (all of a0) is returned.
// 0x30-byte frame: ra +0, s1 +0x10, s0 +0x20. Reached only through a pointer; its funcs2 entry 0x254F38 starts with
// two dead instructions of the function before.
#include "ps2x_decomp.h"
namespace fn_00254f40 {
PS2X_DECOMP(0x254F40, OpenFreeListModule254F40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t instance = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    constexpr uint32_t kModules = 0x730FC8u;
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    g.st32(0x6B3FA8u, reg(ctx, 5));
    uint64_t saved[4]; // s0, s1
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x10u, saved[2]);
    g.st64(sp + 0x18u, saved[3]);
    g.st64(sp + 0x20u, saved[0]);
    g.st64(sp + 0x28u, saved[1]);
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 17, instance);
    const auto create = [&](uint32_t sizeAt, uint32_t words, uint32_t name, uint32_t flags) {
        setReg(ctx, 4, g.ld32(sizeAt));
        setReg(ctx, 5, g.ld32(gp - words));
        setReg(ctx, 6, 0x10);
        setReg(ctx, 7, g.ld32(gp - words + 4u));
        setReg(ctx, 8, name);
        setReg(ctx, 9, flags);
        call(rdram, ctx, runtime, 0x24C338u);
        return reg(ctx, 2);
    };
    uint64_t result = 0;
    const uint32_t first = create(0x5C11E0u, 0x7A3Cu, 0x704298u, 0x40010u);
    setReg(ctx, 16, kModules);
    g.st32(g.ld32(0x6B3FA8u) + kModules, first);
    if (first != 0)
    {
        const uint32_t second = create(0x5C11F8u, 0x7A34u, 0x7042C0u, 0x40014u);
        const uint32_t module = g.ld32(0x6B3FA8u) + kModules;
        g.st32(module + 4u, second);
        if (second != 0)
        {
            g.st32(0x6B3FACu, g.ld32(0x6B3FACu) + 1u);
            result = instance;
        }
        else
        {
            setReg(ctx, 4, g.ld32(module));
            call(rdram, ctx, runtime, 0x24C418u);
            g.st32(g.ld32(0x6B3FA8u) + kModules, 0);
        }
    }
    setReg64(ctx, 2, result);
    saved[0] = g.ld64(sp + 0x20u);
    saved[1] = g.ld64(sp + 0x28u);
    saved[2] = g.ld64(sp + 0x10u);
    saved[3] = g.ld64(sp + 0x18u);
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_00254f40

// ===== 0x255028 CameraLightPlugin10Attach (was 00255028_CameraLightPlugin10Attach.cpp) =====
// 0x255028 CameraLightPlugin10Attach() (RenderWare plugin attach): registers a 12-byte plugin, id 0x10, on cameras
// (0x2251C0 RwCameraRegisterPlugin with constructor 0x254800, destructor 0x254820, no copy) and on lights (0x2575C8
// RpLightRegisterPlugin with 0x254828, 0x254848, no copy), keeping the offsets at gp-0x7A48 and gp-0x7A44. Returns 1
// when both worked; 0 when the first failed (the second is not tried), else whether the second offset is >= 0.
#include "ps2x_decomp.h"
namespace fn_00255028 {
PS2X_DECOMP(0x255028, CameraLightPlugin10Attach, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2251C0u, {0xC, 0x10, 0x254800u, 0x254820u, 0});
    const int64_t cameraOffset = static_cast<int64_t>(reg64(ctx, 2));
    g.st32(reg(ctx, 28) - 0x7A48u, static_cast<uint32_t>(cameraOffset));
    if (cameraOffset < 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x2575C8u, {0xC, 0x10, 0x254828u, 0x254848u, 0});
    const int64_t lightOffset = static_cast<int64_t>(reg64(ctx, 2));
    g.st32(reg(ctx, 28) - 0x7A44u, static_cast<uint32_t>(lightOffset));
    setReg(ctx, 3, lightOffset < 0 ? 1 : 0);
    ret(ctx, lightOffset < 0 ? 0 : 1);
}
} // namespace fn_00255028

// ===== 0x255098 RpClumpGetNumAtomics (was 00255098_RpClumpGetNumAtomics.cpp) =====
// 0x255098 RpClumpGetNumAtomics(clump) (RenderWare): counts the clump's atomics (0x255168 RpClumpForAllAtomics with
// the counting callback 0x254448 and a counter on the stack starting at 0) and returns the count.
#include "ps2x_decomp.h"
namespace fn_00255098 {
PS2X_DECOMP(0x255098, RpClumpGetNumAtomics, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t counter = stackFrame.at(0);
    g.st32(counter, 0);
    setReg(ctx, 5, 0x254448u);
    setReg(ctx, 6, counter);
    call(rdram, ctx, runtime, 0x255168u);
    return ret(ctx, g.ld32(counter));
}
} // namespace fn_00255098

// ===== 0x2550E0 RpClumpRender (was 002550e0_RpClumpRender.cpp) =====
// 0x2550E0 RpClumpRender(clump) (RenderWare): for each atomic on the clump's list (head clump+8, link at
// atomic+0x40) whose flags (+2) have rpATOMICRENDER (4), brings its frame's matrix up to date (0x226528
// RwFrameGetLTM on atomic+4) and calls its render callback (+0x48) with the atomic. Returns clump, or NULL if any
// render callback returned NULL (it still renders the rest).
#include "ps2x_decomp.h"
namespace fn_002550e0 {
PS2X_DECOMP(0x2550E0, RpClumpRender, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t clump = reg64(ctx, 4);
    uint64_t result = clump;
    const uint32_t head = static_cast<uint32_t>(clump) + 8u;
    for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link))
    {
        const uint32_t atomic = link - 0x40u;
        if ((g.ld8(atomic + 2u) & 4u) == 0)
            continue;
        call(rdram, ctx, runtime, 0x226528u, {g.ld32(atomic + 4u)});
        const uint32_t render = g.ld32(atomic + 0x48u);
        setReg(ctx, 4, atomic);
        call(rdram, ctx, runtime, render);
        if (reg64(ctx, 2) == 0)
            result = 0;
    }
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002550e0

// ===== 0x255168 RpClumpForAllAtomics (was 00255168_RpClumpForAllAtomics.cpp) =====
// 0x255168 RpClumpForAllAtomics(clump, callBack, data) (RenderWare): calls callBack(atomic, data) for each atomic
// on the clump's list (head at clump+8; an atomic's link is at atomic+0x40, next read before each call), stopping
// when it returns NULL. Returns clump.
#include "ps2x_decomp.h"
namespace fn_00255168 {
PS2X_DECOMP(0x255168, RpClumpForAllAtomics, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint64_t clump = reg64(ctx, 4), callBack = reg64(ctx, 5), data = reg64(ctx, 6);
    const uint32_t head = static_cast<uint32_t>(clump) + 8u;
    uint32_t link = g.ld32(head);
    while (link != head)
    {
        const uint32_t next = g.ld32(link);
        setReg(ctx, 4, link - 0x40u);
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
        if (reg64(ctx, 2) == 0)
            break;
        link = next;
    }
    setReg64(ctx, 2, clump);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00255168

// ===== 0x2551E0 RpClumpForAllCameras (was 002551e0_RpClumpForAllCameras.cpp) =====
// 0x2551E0 RpClumpForAllCameras(clump, callBack, data) (RenderWare): calls callBack(camera, data) for each camera on
// the clump's camera list (head at clump+0x18; a camera's link sits at the camera plugin offset (gp-0x7A48) + 4 into
// it, next read before each call), stopping when it returns NULL. Returns clump.
#include "ps2x_decomp.h"
namespace fn_002551e0 {
PS2X_DECOMP(0x2551E0, RpClumpForAllCameras, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint64_t clump = reg64(ctx, 4), callBack = reg64(ctx, 5), data = reg64(ctx, 6);
    const uint32_t head = static_cast<uint32_t>(clump) + 0x18u;
    uint32_t link = g.ld32(head);
    while (link != head)
    {
        const uint32_t next = g.ld32(link);
        const uint32_t linkOffset = g.ld32(reg(ctx, 28) - 0x7A48u) + 4u;
        setReg(ctx, 4, link - linkOffset);
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
        if (reg64(ctx, 2) == 0)
            break;
        link = next;
    }
    setReg64(ctx, 2, clump);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002551e0

// ===== 0x255260 RpClumpForAllLights (was 00255260_RpClumpForAllLights.cpp) =====
// 0x255260 RpClumpForAllLights(clump, callBack, data) (RenderWare): calls callBack(light, data) for each light on
// the clump's light list (head at clump+0x10; a light's link sits at the light plugin offset (gp-0x7A44) + 4 into
// it, next read before each call), stopping when it returns NULL. Returns clump.
#include "ps2x_decomp.h"
namespace fn_00255260 {
PS2X_DECOMP(0x255260, RpClumpForAllLights, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint64_t clump = reg64(ctx, 4), callBack = reg64(ctx, 5), data = reg64(ctx, 6);
    const uint32_t head = static_cast<uint32_t>(clump) + 0x10u;
    uint32_t link = g.ld32(head);
    while (link != head)
    {
        const uint32_t next = g.ld32(link);
        const uint32_t linkOffset = g.ld32(reg(ctx, 28) - 0x7A44u) + 4u;
        setReg(ctx, 4, link - linkOffset);
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
        if (reg64(ctx, 2) == 0)
            break;
        link = next;
    }
    setReg64(ctx, 2, clump);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00255260

// ===== 0x2552E0 NewObject2552E0 (was 002552e0_NewObject2552E0.cpp) =====
// 0x2552E0 NewObject2552E0() (RenderWare object create, registry 0x5C11E0): takes a 0x70-byte object from the free
// list at engine globals (0x730FC8) + *0x6B3FA8 (RwFreeListAlloc, hint 0x30014; NULL = return NULL), sets up its
// header {type 1, subtype 0, flags 5, private 1}, clears its parent (0x255FC0(object, 0)) and fields, puts the
// callbacks 0x254470 (+0x10) and 0x2544B8 (+0x48), two 1.0 scales (+0x54 / +0x58), mode 3 (+0x4C), flags 0x101
// (+0x62), an empty list at +0x64, then runs the registry's constructors (0x24E560(0x5C11E0, object)). Returns it.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include "upper_fpu.h"
namespace fn_002552e0 {
PS2X_DECOMP(0x2552E0, NewObject2552E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame
    const uint32_t list = g.ld32(g.ld32(0x6B3FA8u) + rw_engine::kGlobals);
    const uint32_t object = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {list, 0x30014u});
    setReg(ctx, 3, 1);
    if (object == 0)
        return ret(ctx, 0);
    g.st8(object + 1u, 0);
    g.st8(object, 1);
    g.st32(object + 4u, 0);
    g.st32(object + 0x10u, 0x254470u);
    g.st32(object + 0x14u, 0);
    g.st8(object + 2u, 5);
    g.st8(object + 3u, 1);
    setReg(ctx, 2, 5);
    call(rdram, ctx, runtime, 0x255FC0u, {object, 0u});
    for (const uint32_t off : {0x18u, 0x28u, 0x1Cu, 0x20u, 0x24u, 0x38u, 0x2Cu, 0x30u, 0x34u})
        g.st32(object + off, 0);
    g.st32(object + 0x48u, 0x2544B8u);
    ctx->f[0] = fbits(0x3F800000u);
    g.st16(object + 0x50u, 0);
    g.st16(object + 0x52u, 0);
    for (const uint32_t off : {0x5Cu, 0x44u, 0x40u, 0x3Cu, 0x6Cu})
        g.st32(object + off, 0);
    g.stf(object + 0x58u, ctx->f[0]);
    g.st32(object + 0x4Cu, 3);
    g.st16(object + 0x62u, 0x101);
    g.st32(object + 0x68u, object + 0x64u);
    g.stf(object + 0x54u, ctx->f[0]);
    g.st32(object + 0x64u, object + 0x64u);
    setReg(ctx, 2, 0x101);
    setReg(ctx, 3, object + 0x64u);
    call(rdram, ctx, runtime, 0x24E560u, {0x5C11E0u, object, 3u});
    return ret(ctx, object);
}
} // namespace fn_002552e0

// ===== 0x255408 SetAtomicGeometry (was 00255408_SetAtomicGeometry.cpp) =====
// 0x255408 SetAtomicGeometry(atomic, geometry, flags): nothing when it is already the atomic's geometry (+0x18).
// Otherwise adds a reference to the new one (0x256C08), releases the old one (0x256C20) and stores the new one. Unless
// flags bit 0 is set: copies the new geometry's bounding sphere (16 bytes at +4 of its morph target, +0x5C) to atomic
// +0x1C, and when the atomic has a frame (+4) and 0x25E558(atomic) agrees, marks the frame dirty (0x2264B8). Returns
// atomic.
#include "ps2x_decomp.h"
namespace fn_00255408 {
PS2X_DECOMP(0x255408, SetAtomicGeometry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint64_t atomicv = reg64(ctx, 4);
    const uint32_t atomic = static_cast<uint32_t>(atomicv), geometry = arg(ctx, 1), flags = arg(ctx, 2);
    if (geometry == g.ld32(atomic + 0x18))
    {
        setReg64(ctx, 2, atomicv);
        ctx->pc = reg(ctx, 31);
        return;
    }
    if (geometry != 0)
        call(rdram, ctx, runtime, 0x256C08u, {geometry});
    const uint32_t old = g.ld32(atomic + 0x18);
    if (old != 0)
        call(rdram, ctx, runtime, 0x256C20u, {old});
    g.st32(atomic + 0x18, geometry);
    if ((flags & 1) == 0)
    {
        if (geometry != 0)
        {
            const uint32_t morph = g.ld32(geometry + 0x5C);
            uint64_t a = 0, b = 0;
            for (uint32_t i = 0; i < 8; ++i)
            {
                a |= static_cast<uint64_t>(g.ld8(morph + 4 + i)) << (i * 8);
                b |= static_cast<uint64_t>(g.ld8(morph + 0xC + i)) << (i * 8);
            }
            for (uint32_t i = 0; i < 8; ++i)
            {
                g.st8(atomic + 0x1C + i, static_cast<uint8_t>(a >> (i * 8)));
                g.st8(atomic + 0x24 + i, static_cast<uint8_t>(b >> (i * 8)));
            }
            setReg64(ctx, 3, a);
            setReg64(ctx, 4, b);
        }
        const uint32_t frame = g.ld32(atomic + 4);
        if (frame != 0)
        {
            call(rdram, ctx, runtime, 0x25E558u, {atomic});
            if (reg64(ctx, 2) != 0)
                call(rdram, ctx, runtime, 0x2264B8u, {frame});
        }
    }
    setReg64(ctx, 2, atomicv);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00255408

// ===== 0x2554D0 RpAtomicDestroy (was 002554d0_RpAtomicDestroy.cpp) =====
// 0x2554D0 RpAtomicDestroy(atomic) (RenderWare): tears down the atomic's plugin data (0x24E5F8
// RwPluginRegistryDeInitObject on the atomic registry 0x5C11E0), destroys its geometry (+0x14) if it has one
// (0x24CD58), detaches it from its frame (0x255408(atomic, NULL, NULL)), runs 0x22B618(atomic), then gives it back
// to the atomic free list (RwEngineInstance + the offset in 0x6B3FA8) through memoryFuncs freeListFree. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002554d0 {
PS2X_DECOMP(0x2554D0, RpAtomicDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kAtomicRegistry = 0x5C11E0u, kFreeListOffset = 0x6B3FA8u;
    const uint64_t atomic = reg64(ctx, 4);
    const uint32_t a = static_cast<uint32_t>(atomic);
    setReg64(ctx, 5, atomic);
    call(rdram, ctx, runtime, 0x24E5F8u, {kAtomicRegistry});
    const uint32_t geometry = g.ld32(a + 0x14u);
    setReg64(ctx, 6, 0);
    if (geometry != 0)
    {
        call(rdram, ctx, runtime, 0x24CD58u, {geometry});
        setReg64(ctx, 6, 0);
    }
    setReg64(ctx, 4, atomic);
    setReg64(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x255408u);
    setReg64(ctx, 4, atomic);
    call(rdram, ctx, runtime, 0x22B618u);
    const uint32_t freeList = g.ld32(rw_engine::kGlobals + g.ld32(kFreeListOffset));
    setReg64(ctx, 5, atomic);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {freeList});
    return ret(ctx, 1);
}
} // namespace fn_002554d0

// ===== 0x255558 AtomicClone255558 (was 00255558_AtomicClone255558.cpp) =====
// 0x255558 AtomicClone(atomic) (RenderWare RpAtomicClone): new atomic from 0x2552E0 (NULL = return NULL), copies
// the object header bytes, clears +4, detaches the frame (0x255FC0(clone, 0)), shares the geometry
// (0x255408(clone, atomic+0x18, 0)), copies the bounding sphere (+0x1C..+0x2B), +0x48, +0x6C, +0x4C..+0x5C, sets
// +0x62 to 0x101 and copies the plugin data (0x24E658(0x5C11E0, clone, atomic)). Returns the clone.
#include "ps2x_decomp.h"
namespace fn_00255558 {
PS2X_DECOMP(0x255558, AtomicClone255558, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t atomic = arg(ctx, 0);
    const uint32_t clone = call(rdram, ctx, runtime, 0x2552E0u);
    if (clone == 0)
        return ret(ctx, 0);
    const auto copyBytes = [&](uint32_t offset, uint32_t n) {
        uint8_t bytes[16];
        for (uint32_t i = 0; i < n; ++i)
            bytes[i] = g.ld8(atomic + offset + i);
        for (uint32_t i = 0; i < n; ++i)
            g.st8(clone + offset + i, bytes[i]);
    };
    g.st8(clone, g.ld8(atomic));
    g.st8(clone + 1u, g.ld8(atomic + 1u));
    g.st8(clone + 2u, g.ld8(atomic + 2u));
    const uint32_t b3 = g.ld8(atomic + 3u);
    g.st32(clone + 4u, 0);
    g.st8(clone + 3u, static_cast<uint8_t>(b3));
    g.st8(clone + 2u, g.ld8(atomic + 2u));
    setReg(ctx, 6, b3);
    call(rdram, ctx, runtime, 0x255FC0u, {clone, 0});
    call(rdram, ctx, runtime, 0x255408u, {clone, g.ld32(atomic + 0x18u), 0});
    copyBytes(0x1Cu, 16);
    g.st32(clone + 0x48u, g.ld32(atomic + 0x48u));
    g.st32(clone + 0x6Cu, g.ld32(atomic + 0x6Cu));
    uint8_t sphere[16];
    for (uint32_t i = 0; i < 16; ++i)
        sphere[i] = g.ld8(atomic + 0x4Cu + i);
    const uint32_t w5c = g.ld32(atomic + 0x5Cu);
    for (uint32_t i = 0; i < 16; ++i)
        g.st8(clone + 0x4Cu + i, sphere[i]);
    g.st32(clone + 0x5Cu, w5c);
    g.st16(clone + 0x62u, 0x101);
    call(rdram, ctx, runtime, 0x24E658u, {0x5C11E0u, clone, atomic, 0x101});
    return ret(ctx, clone);
}
} // namespace fn_00255558

// ===== 0x255658 RpClumpClone (was 00255658_RpClumpClone.cpp) =====
// 0x255658 RpClumpClone(clump) (RenderWare): makes a new clump (0x255728), gives it a copy of the clump's frame
// hierarchy (+4, 0x2260A8), clones every atomic onto it (0x255168 RpClumpForAllAtomics with the callback 0x254520
// and a record {clump, new clump, ok = 1} on the stack), brings the copied frames up to date (0x2260F0 on the old
// clump's frame), and if all went well copies the callback (+0x28) and the plugin data (0x24E658 on the clump
// registry 0x5C11F8) and returns the new clump. On a failure the new clump is destroyed (0x2557E0) and NULL returned.
#include "ps2x_decomp.h"
namespace fn_00255658 {
PS2X_DECOMP(0x255658, RpClumpClone, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kClumpRegistry = 0x5C11F8u;
    const uint32_t record = stackFrame.at(0), oldClump = record, newClump = record + 4u, ok = record + 8u;
    g.st32(oldClump, arg(ctx, 0));
    call(rdram, ctx, runtime, 0x255728u);
    g.st32(newClump, reg(ctx, 2));
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x2260A8u, {g.ld32(g.ld32(oldClump) + 4u)});
    g.st32(g.ld32(newClump) + 4u, reg(ctx, 2));
    if (g.ld32(g.ld32(newClump) + 4u) == 0)
    {
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(newClump)});
        return ret(ctx, 0);
    }
    g.st32(ok, 1);
    call(rdram, ctx, runtime, 0x255168u, {g.ld32(oldClump), 0x254520u, record});
    call(rdram, ctx, runtime, 0x2260F0u, {g.ld32(g.ld32(oldClump) + 4u)});
    if (g.ld32(ok) == 0)
    {
        call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(newClump)});
        return ret(ctx, 0);
    }
    const uint32_t clump = g.ld32(oldClump);
    g.st32(g.ld32(newClump) + 0x28u, g.ld32(clump + 0x28u));
    call(rdram, ctx, runtime, 0x24E658u, {kClumpRegistry, g.ld32(newClump), g.ld32(oldClump)});
    return ret(ctx, g.ld32(newClump));
}
} // namespace fn_00255658

// ===== 0x255708 SetHandler28 (was 00255708_SetHandler28.cpp) =====
// 0x255708 SetHandler28(obj, fn): obj+0x28 = fn, or the default 0x2548E0 when fn is 0; returns obj.
#include "ps2x_decomp.h"
namespace fn_00255708 {
PS2X_DECOMP(0x255708, SetHandler28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x28, reg64(ctx, 5) != 0 ? arg(ctx, 1) : 0x2548E0u);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00255708

// ===== 0x255728 NewWorldSectorLists (was 00255728_NewWorldSectorLists.cpp) =====
// 0x255728 NewWorldSectorLists(): allocates a 0x28-byte object from the free list at +4 of the engine-globals
// block at the offset in 0x6B3FA8 (RwFreeList alloc hook, hint 0x30010). Sets type byte 2, clears the other header
// bytes and +4 / +0x20 / +0x24, makes the three list heads at +8, +0x10 and +0x18 empty, calls 0x255708(object, 0,
// object + 0x10, object + 0x18) and 0x24E560(0x5C11F8, object). Returns it, or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00255728 {
PS2X_DECOMP(0x255728, NewWorldSectorLists, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint32_t slot = g.ld32(0x6B3FA8u) + rw_engine::kGlobals;
    setReg(ctx, 3, slot);
    const uint32_t fn = g.ld32(rw_engine::kFreeListAlloc);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {g.ld32(slot + 4), 0x30010});
    const uint64_t objv = reg64(ctx, 2);
    const uint32_t obj = static_cast<uint32_t>(objv);
    setReg(ctx, 3, obj + 8);
    if (objv == 0)
        return ret(ctx, 0);
    g.st8(obj + 1, 0);
    g.st8(obj + 2, 0);
    g.st8(obj + 3, 0);
    g.st32(obj + 4, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x20, 0);
    g.st32(obj + 0xC, obj + 8);
    g.st32(obj + 0x14, obj + 0x10);
    g.st32(obj + 0x1C, obj + 0x18);
    g.st32(obj + 8, obj + 8);
    g.st32(obj + 0x10, obj + 0x10);
    g.st32(obj + 0x18, obj + 0x18);
    g.st8(obj, 2);
    setReg(ctx, 2, 2);
    call(rdram, ctx, runtime, 0x255708u, {obj, 0, obj + 0x10, obj + 0x18});
    call(rdram, ctx, runtime, 0x24E560u, {0x5C11F8u, obj});
    setReg64(ctx, 2, objv);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00255728

// ===== 0x2557E0 DestroyPluginObject2557E0 (was 002557e0_DestroyPluginObject2557E0.cpp) =====
// 0x2557E0 DestroyPluginObject2557E0(object): unlinks the object from the list at 0x5C11F8 (0x24E5F8), runs its
// three plugin destructor passes (0x255168 / 0x255260 / 0x2551E0, callbacks 0x2548E8 / 0x254850 / 0x254890), frees
// its +4 block (0x226498) when there is one and gives the object back to its free list (module offset at 0x6B3FA8,
// read as gp-0x70C8 when there was no block; +4). Always 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002557e0 {
PS2X_DECOMP(0x2557E0, DestroyPluginObject2557E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    const uint32_t object = arg(ctx, 0);
    const uint64_t object64 = reg64(ctx, 4); // the game passes its whole register copy on
    setReg(ctx, 4, 0x5C11F8u);
    setReg64(ctx, 5, object64);
    call(rdram, ctx, runtime, 0x24E5F8u, {});
    const uint32_t passes[][2] = {{0x255168u, 0x2548E8u}, {0x255260u, 0x254850u}, {0x2551E0u, 0x254890u}};
    for (const auto& pass : passes)
    {
        setReg64(ctx, 4, object64);
        setReg(ctx, 5, pass[1]);
        setReg(ctx, 6, 0);
        call(rdram, ctx, runtime, pass[0], {});
    }
    // the module offset: the same word, read through gp (gp-0x70C8, in the branch's delay slot) when there is no
    // block, by its address 0x6B3FA8 after freeing one
    const uint32_t block = g.ld32(object + 4u);
    uint32_t offset = g.ld32(reg(ctx, 28) - 0x70C8u);
    if (block != 0)
    {
        call(rdram, ctx, runtime, 0x226498u, {block});
        offset = g.ld32(0x6B3FA8u);
    }
    const uint32_t module = rw_engine::kGlobals + offset;
    setReg(ctx, 3, module);
    setReg(ctx, 4, g.ld32(module + 4u));
    setReg64(ctx, 5, object64);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {});
    return ret(ctx, 1);
}
} // namespace fn_002557e0

// ===== 0x255888 LinkNode40 (was 00255888_LinkNode40.cpp) =====
// 0x255888 LinkNode40(obj, p): puts node (p, links at +0x40/+0x44) at the front of obj's list at +8, node+0x3C = obj;
// returns obj.
#include "ps2x_decomp.h"
namespace fn_00255888 {
PS2X_DECOMP(0x255888, LinkNode40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 8);
    g.st32(p + 0x44, obj + 8);
    g.st32(p + 0x40, t1);
    const uint32_t t2 = g.ld32(obj + 8);
    g.st32(t2 + 4, p + 0x40);
    g.st32(obj + 8, p + 0x40);
    g.st32(p + 0x3C, obj);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00255888

// ===== 0x2558B8 UnlinkNode40 (was 002558b8_UnlinkNode40.cpp) =====
// 0x2558B8 UnlinkNode40(obj): takes node (+0x40 next, +0x44 the link pointing at it) out of its list, node+0x3C = 0.
#include "ps2x_decomp.h"
namespace fn_002558b8 {
PS2X_DECOMP(0x2558B8, UnlinkNode40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 0x40);
    const uint32_t t2 = g.ld32(obj + 0x44);
    g.st32(t2, t1);
    const uint32_t t3 = g.ld32(obj + 0x40);
    const uint32_t t4 = g.ld32(obj + 0x44);
    g.st32(t3 + 4, t4);
    g.st32(obj + 0x3C, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns a0 (argument 0, the whole register)
    retVoid(ctx);
}
} // namespace fn_002558b8

// ===== 0x2558E0 LinkEntry10 (was 002558e0_LinkEntry10.cpp) =====
// 0x2558E0 LinkEntry10(obj, value): puts the entry (index + the base at gp-0x7A44) at the front of obj's list at
// +0x10; entry+0 = obj; returns obj.
#include "ps2x_decomp.h"
namespace fn_002558e0 {
PS2X_DECOMP(0x2558E0, LinkEntry10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = g.ld32(gp - 0x7A44);
    const uint32_t t2 = g.ld32(obj + 0x10);
    g.st32(value + t1 + 4, t2);
    g.st32(value + t1 + 8, obj + 0x10);
    const uint32_t t3 = g.ld32(obj + 0x10);
    g.st32(t3 + 4, value + t1 + 4);
    g.st32(obj + 0x10, value + t1 + 4);
    g.st32(value + t1, obj);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_002558e0

// ===== 0x255918 UnlinkEntry (was 00255918_UnlinkEntry.cpp) =====
// 0x255918 UnlinkEntry(value): takes the entry (index + the base at gp-0x7A44) out of its list and zeroes its 3
// words; returns a0.
#include "ps2x_decomp.h"
namespace fn_00255918 {
PS2X_DECOMP(0x255918, UnlinkEntry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t value = arg(ctx, 1);
    const uint32_t t1 = value + g.ld32(gp - 0x7A44);
    const uint32_t t2 = g.ld32(t1 + 4);
    const uint32_t t3 = g.ld32(t1 + 8);
    g.st32(t3, t2);
    const uint32_t t4 = g.ld32(t1 + 4);
    const uint32_t t5 = g.ld32(t1 + 8);
    g.st32(t4 + 4, t5);
    g.st32(t1, 0);
    g.st32(t1 + 8, 0);
    g.st32(t1 + 4, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns a0 (argument 0, the whole register)
    retVoid(ctx);
}
} // namespace fn_00255918

// ===== 0x255950 LinkEntry18 (was 00255950_LinkEntry18.cpp) =====
// 0x255950 LinkEntry18(obj, value): puts the entry (index + the base at gp-0x7A48) at the front of obj's list at
// +0x18; entry+0 = obj; returns obj.
#include "ps2x_decomp.h"
namespace fn_00255950 {
PS2X_DECOMP(0x255950, LinkEntry18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = g.ld32(gp - 0x7A48);
    const uint32_t t2 = g.ld32(obj + 0x18);
    g.st32(value + t1 + 4, t2);
    g.st32(value + t1 + 8, obj + 0x18);
    const uint32_t t3 = g.ld32(obj + 0x18);
    g.st32(t3 + 4, value + t1 + 4);
    g.st32(obj + 0x18, value + t1 + 4);
    g.st32(value + t1, obj);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00255950

// ===== 0x255988 UnlinkPluginLink (was 00255988_UnlinkPluginLink.cpp) =====
// 0x255988 UnlinkPluginLink(owner, obj): takes obj's plugin link {owner, next, prev} (at obj + the plugin offset in
// the global at gp - 0x7A48) out of its list (prev->next = next, next->prev = prev) and clears it; returns owner.
#include "ps2x_decomp.h"
namespace fn_00255988 {
PS2X_DECOMP(0x255988, UnlinkPluginLink, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    const uint32_t link = arg(ctx, 1) + g.ld32(reg(ctx, 28) - 0x7A48u);
    const uint32_t next = g.ld32(link + 4u), prev = g.ld32(link + 8u);
    g.st32(prev, next);
    const uint32_t next2 = g.ld32(link + 4u), prev2 = g.ld32(link + 8u);
    g.st32(next2 + 4u, prev2);
    g.st32(link, 0);
    g.st32(link + 8u, 0);
    g.st32(link + 4u, 0);
    setReg(ctx, 5, link);
    setReg(ctx, 4, prev);
    setReg(ctx, 6, next2);
    setReg(ctx, 3, prev2);
    return ret(ctx, owner);
}
} // namespace fn_00255988

// ===== 0x2559D0 Call254918WithEmptyPair (was 002559d0_Call254918WithEmptyPair.cpp) =====
// 0x2559D0 Call254918WithEmptyPair(a): 0x254918(a, &first, &second), first and second two 16-byte stack records
// (only their second words are cleared first). Returns what that returns.
#include "ps2x_decomp.h"
namespace fn_002559d0 {
PS2X_DECOMP(0x2559D0, Call254918WithEmptyPair, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t first = stackFrame.at(0), second = stackFrame.at(0x10);
    g.st32(first + 4, 0);
    g.st32(second + 4, 0);
    setReg(ctx, 5, first);
    setReg(ctx, 6, second);
    call(rdram, ctx, runtime, 0x254918u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002559d0

// ===== 0x2559F8 StreamReadClump (was 002559f8_StreamReadClump.cpp) =====
// 0x2559F8 StreamReadClump(stream): reads a clump (chunk 0x10 header via 0x249C28(stream, 1), version 0x35000..
// 0x37002, then 0xC bytes {atomics, lights, cameras} at sp+0x10): the clump from 0x255728(), its frame list (chunk
// 0xE, 0x222EF0(stream, list at sp+0); the clump's frame +4 = the list's first frame), the geometry list (chunk 0x1A,
// 0x254650(stream, list at sp+0x20)), then the atomics (chunk 0x14, 0x254918(stream, frames, geometries), added with
// 0x255888), the lights (chunk 1 + 4-byte frame index, chunk 0x12, 0x257658(stream)) and the cameras (chunk 1 +
// frame index, chunk 5, 0x303250(stream)), each light / camera put on its frame (0x22B5A8) and added (0x2558E0 /
// 0x255950). Last the plugin data 0x24DC20(0x5C11F8, stream, clump). Returns the clump, or 0: a bad version
// reports 0x80000004, any other failure 0x8000001A (the lists freed with 0x2545C0 / 0x222EA0 and the clump with
// 0x2557E0 when they exist); a missing first chunk reports 0x8000001A from the record at sp+0 instead.
// 0xE0-byte frame: the frame list +0, the counts +0x10, the geometry list +0x20, the error record +0x30, the chunk
// size / version +0x40 / +0x44, +0x48, the frame indices +0x4C / +0x50, ra +0x60, s6..s0 +0x70..+0xD0.
#include "ps2x_decomp.h"
namespace fn_002559f8 {
PS2X_DECOMP(0x2559F8, StreamReadClump, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    Frame f(ctx, 0xE0);
    const uint32_t sp = f.at(0);
    uint64_t s[14]; // s0-s6
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 7; ++i)
    {
        g.st64(f.at(0xD0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xD8u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x60u), ra);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto chunk = [&](uint32_t type, uint32_t size, uint32_t version) { // 0x249C28(stream, type, size, version)
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, type);
        setReg(ctx, 6, size);
        setReg(ctx, 7, version);
        return fn(0x249C28u) != 0;
    };
    const auto one = [&](uint32_t target, uint64_t a0) { setReg64(ctx, 4, a0); return fn(target); };
    // the error report from the record at sp+0x30 ({2, code})
    const auto report = [&](uint32_t code) {
        setReg(ctx, 4, code);
        fn(0x24A120u);
        g.st32(sp + 0x34u, reg(ctx, 2));
        setReg(ctx, 4, sp + 0x30u);
        fn(0x24A068u);
        finish(0);
    };
    const auto fail = [&](uint32_t code) {
        g.st32(sp + 0x30u, 2);
        report(code);
    };
    if (!chunk(1, sp + 0x40u, sp + 0x44u))
    {
        g.st32(sp, 2);
        setReg(ctx, 4, 0x8000001Au);
        fn(0x24A120u);
        setReg(ctx, 4, sp);
        g.st32(sp + 4u, reg(ctx, 2));
        fn(0x24A068u);
        return finish(0);
    }
    if (g.ld32(sp + 0x44u) - 0x35000u >= 0x2003u)
        return fail(0x80000004u);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, sp + 0x10u);
    setReg(ctx, 6, 0xC);
    if (fn(0x24D518u) != 0xC)
        return fail(0x8000001Au);
    const uint64_t clump64 = fn(0x255728u);
    const uint32_t clump = static_cast<uint32_t>(clump64);
    if (clump64 == 0)
        return finish(0);
    const auto dropClump = [&](uint32_t code) {
        one(0x2557E0u, clump64);
        fail(code);
    };
    // the frame list
    if (!chunk(0xE, 0, sp + 0x48u))
        return dropClump(0x8000001Au);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, sp);
    if (fn(0x222EF0u) == 0)
        return dropClump(0x8000001Au);
    const uint32_t frames = g.ld32(sp);
    const uint32_t firstFrame = g.ld32(frames);
    g.st32(clump + 4u, firstFrame);
    if (!chunk(0x1A, 0, sp + 0x48u))
    {
        setReg(ctx, 5, sp + 0x20u); // (a delay slot)
        one(0x222EA0u, sp);
        return dropClump(0x8000001Au);
    }
    // the geometry list
    const uint32_t geometries = sp + 0x20u;
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, geometries);
    if (fn(0x254650u) == 0)
    {
        one(0x222EA0u, sp);
        return dropClump(0x8000001Au);
    }
    const auto dropAll = [&]() {
        one(0x2545C0u, geometries);
        one(0x222EA0u, sp);
        dropClump(0x8000001Au);
    };
    // the atomics
    for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(sp + 0x10u)); ++k)
    {
        if (!chunk(0x14, 0, sp + 0x44u))
        {
            setReg(ctx, 5, sp); // (a delay slot)
            return dropAll();
        }
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, sp);
        setReg(ctx, 6, geometries);
        const uint64_t atomic = fn(0x254918u);
        if (atomic == 0)
        {
            setReg64(ctx, 5, 0);
            return dropAll();
        }
        setReg64(ctx, 4, clump64);
        setReg64(ctx, 5, atomic);
        fn(0x255888u);
    }
    // the lights, then the cameras: chunk 1 with the frame index, then the object's chunk
    const auto objects = [&](uint32_t countAt, uint32_t indexAt, uint32_t type, uint32_t read, uint32_t add) {
        for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(countAt)); ++k)
        {
            bool ok = false; // s0
            if (chunk(1, 0, 0))
            {
                setReg64(ctx, 4, stream);
                setReg(ctx, 5, indexAt);
                setReg(ctx, 6, 4);
                ok = fn(0x249EF8u) != 0;
            }
            setReg(ctx, 5, type); // (a delay slot: still there when the lists are freed)
            uint64_t object = 0;
            if (ok && chunk(type, 0, 0))
                object = one(read, stream);
            if (object == 0)
            {
                dropAll();
                return false;
            }
            setReg64(ctx, 4, object);
            setReg(ctx, 5, g.ld32(g.ld32(sp) + g.ld32(indexAt) * 4u));
            fn(0x22B5A8u);
            setReg64(ctx, 4, clump64);
            setReg64(ctx, 5, object);
            fn(add);
        }
        return true;
    };
    if (!objects(sp + 0x14u, sp + 0x4Cu, 0x12, 0x257658u, 0x2558E0u))
        return;
    if (!objects(sp + 0x18u, sp + 0x50u, 5, 0x303250u, 0x255950u))
        return;
    one(0x2545C0u, geometries);
    one(0x222EA0u, sp);
    setReg(ctx, 4, 0x5C11F8u);
    setReg64(ctx, 5, stream);
    setReg64(ctx, 6, clump64);
    if (fn(0x24DC20u) != 0)
        return finish(clump64);
    dropClump(0x8000001Au);
}
} // namespace fn_002559f8

// ===== 0x255E78 RpAtomicRegisterPlugin (was 00255e78_RpAtomicRegisterPlugin.cpp) =====
// 0x255E78 RpAtomicRegisterPlugin(size, pluginID, constructCB, destructCB, copyCB) (RenderWare): adds a plugin to the
// atomic plugin registry (0x5C11E0) with 0x24E278 _rwPluginRegistryAddPlugin(registry, size, pluginID,
// constructCB, destructCB, copyCB). Returns the plugin's offset in the atomic (or -1).
#include "ps2x_decomp.h"
namespace fn_00255e78 {
PS2X_DECOMP(0x255E78, RpAtomicRegisterPlugin, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    // the five arguments move up one register to make room for the registry
    const uint64_t size = reg64(ctx, 4), pluginId = reg64(ctx, 5), construct = reg64(ctx, 6), destruct = reg64(ctx, 7),
                   copy = reg64(ctx, 8);
    setReg64(ctx, 4, 0x5C11E0u);
    setReg64(ctx, 5, size);
    setReg64(ctx, 6, pluginId);
    setReg64(ctx, 7, construct);
    setReg64(ctx, 8, destruct);
    setReg64(ctx, 9, copy);
    call(rdram, ctx, runtime, 0x24E278u);
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_00255e78

// ===== 0x255EC0 RpClumpRegisterPlugin (was 00255ec0_RpClumpRegisterPlugin.cpp) =====
// 0x255EC0 RpClumpRegisterPlugin(size, pluginID, constructCB, destructCB, copyCB) (RenderWare): adds a plugin to the
// clump plugin registry (0x5C11F8) with 0x24E278 _rwPluginRegistryAddPlugin(registry, size, pluginID,
// constructCB, destructCB, copyCB). Returns the plugin's offset in the clump (or -1).
#include "ps2x_decomp.h"
namespace fn_00255ec0 {
PS2X_DECOMP(0x255EC0, RpClumpRegisterPlugin, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    // the five arguments move up one register to make room for the registry
    const uint64_t size = reg64(ctx, 4), pluginId = reg64(ctx, 5), construct = reg64(ctx, 6), destruct = reg64(ctx, 7),
                   copy = reg64(ctx, 8);
    setReg64(ctx, 4, 0x5C11F8u);
    setReg64(ctx, 5, size);
    setReg64(ctx, 6, pluginId);
    setReg64(ctx, 7, construct);
    setReg64(ctx, 8, destruct);
    setReg64(ctx, 9, copy);
    call(rdram, ctx, runtime, 0x24E278u);
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_00255ec0

// ===== 0x255F08 RpAtomicRegisterPluginStream (was 00255f08_RpAtomicRegisterPluginStream.cpp) =====
// 0x255F08 RpAtomicRegisterPluginStream(id, a, b, c): 0x24DB70 _rwPluginRegistryAddPluginStream(0x5C11E0, id, a, b, c).
// (RenderWare: the atomic plugin registry is at 0x5C11E0.)
#include "ps2x_decomp.h"
namespace fn_00255f08 {
PS2X_DECOMP(0x255F08, RpAtomicRegisterPluginStream, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x24DB70u, {0x5C11E0u, arg(ctx, 0), arg(ctx, 1), arg(ctx, 2), arg(ctx, 3)});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_00255f08

// ===== 0x255F40 RpAtomicSetStreamAlwaysCallBack (was 00255f40_RpAtomicSetStreamAlwaysCallBack.cpp) =====
// 0x255F40 RpAtomicSetStreamAlwaysCallBack(id, value): 0x24DBB0 _rwPluginRegistryAddPlgnStrmlwysCB(0x5C11E0, id,
// value). (RenderWare: the atomic plugin registry is at 0x5C11E0.)
#include "ps2x_decomp.h"
namespace fn_00255f40 {
PS2X_DECOMP(0x255F40, RpAtomicSetStreamAlwaysCallBack, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x24DBB0u, {0x5C11E0u, arg(ctx, 0), arg(ctx, 1)});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_00255f40

// ===== 0x255F68 RpAtomicSetStreamRightsCallBack (was 00255f68_RpAtomicSetStreamRightsCallBack.cpp) =====
// 0x255F68 RpAtomicSetStreamRightsCallBack(id, value): 0x24DBE8 _rwPluginRegistryAddPlgnStrmRightsCB(0x5C11E0, id,
// value). (RenderWare: the atomic plugin registry is at 0x5C11E0.)
#include "ps2x_decomp.h"
namespace fn_00255f68 {
PS2X_DECOMP(0x255F68, RpAtomicSetStreamRightsCallBack, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x24DBE8u, {0x5C11E0u, arg(ctx, 0), arg(ctx, 1)});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_00255f68

// ===== 0x255F90 Call24E248With5C11E0 (was 00255f90_Call24E248With5C11E0.cpp) =====
// 0x255F90 Call24E248With5C11E0(a): returns 0x24E248(0x5C11E0, a) (0x5C11E0 is one of the engine's plugin
// registries).
#include "ps2x_decomp.h"
namespace fn_00255f90 {
PS2X_DECOMP(0x255F90, Call24E248With5C11E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x24E248u, {0x5C11E0u, arg(ctx, 0)});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00255f90

// ===== 0x255FC0 RpAtomicSetFrame (was 00255fc0_RpAtomicSetFrame.cpp) =====
// 0x255FC0 RpAtomicSetFrame(atomic, frame) (RenderWare): 0x22B5A8 _rwObjectHasFrameSetFrame(atomic, frame), then
// marks the atomic's world bounding sphere out of date (private flag bit 0, byte at +3). Returns atomic.
#include "ps2x_decomp.h"
namespace fn_00255fc0 {
PS2X_DECOMP(0x255FC0, RpAtomicSetFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const uint64_t atomic = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x22B5A8u);
    const uint32_t privateFlags = static_cast<uint32_t>(atomic) + 3;
    g.st8(privateFlags, static_cast<uint8_t>(g.ld8(privateFlags) | 1));
    setReg64(ctx, 2, atomic);
    retVoid(ctx);
}
} // namespace fn_00255fc0

// ===== 0x255FF8 DestroyWorldObject255FF8 (was 00255ff8_DestroyWorldObject255FF8.cpp) =====
// 0x255FF8 DestroyWorldObject255FF8(obj): holds a reference (+0xE) while it calls 0x256620(obj, 0xFFF) and
// 0x24E5F8(0x5C1210, obj), frees the block at +0x5C (engine free hook 0x7310D4) and clears it, and calls
// 0x2580C8(obj + 0x20); then drops the reference and frees obj itself. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00255ff8 {
PS2X_DECOMP(0x255FF8, DestroyWorldObject255FF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint32_t obj = arg(ctx, 0);
    const uint32_t refs = g.ld16(obj + 0xE) + 1;
    setReg(ctx, 2, refs);
    g.st16(obj + 0xE, static_cast<uint16_t>(refs));
    call(rdram, ctx, runtime, 0x256620u, {obj, 0xFFF});
    call(rdram, ctx, runtime, 0x24E5F8u, {0x5C1210u, obj});
    const uint32_t block = g.ld32(obj + 0x5C);
    setReg(ctx, 2, rw_engine::kGlobals);
    if (block != 0)
    {
        const uint32_t fn = g.ld32(rw_engine::kFree);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {block});
        g.st32(obj + 0x5C, 0);
    }
    call(rdram, ctx, runtime, 0x2580C8u, {obj + 0x20});
    const uint32_t left = g.ld16(obj + 0xE) - 1;
    setReg(ctx, 3, left);
    g.st16(obj + 0xE, static_cast<uint16_t>(left));
    const uint32_t fn = g.ld32(rw_engine::kFree);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {obj, rw_engine::kGlobals});
    ret(ctx, 1);
}
} // namespace fn_00255ff8

// ===== 0x256090 SetFB8IncFBC (was 00256090_SetFB8IncFBC.cpp) =====
// 0x256090 SetFB8IncFBC(a0, v): 0x6B3FB8 = v and 0x6B3FBC += 1; returns a0.
#include "ps2x_decomp.h"
namespace fn_00256090 {
PS2X_DECOMP(0x256090, SetFB8IncFBC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = g.ld32(0x6B3FBCu);
    g.st32(0x6B3FB8u, arg(ctx, 1));
    setReg(ctx, 3, n + 1u);
    g.st32(0x6B3FBCu, n + 1u);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_00256090

// ===== 0x2560B8 DecCount3FBC (was 002560b8_DecCount3FBC.cpp) =====
// 0x2560B8 DecCount3FBC(a0): 0x6B3FBC -= 1; returns a0.
#include "ps2x_decomp.h"
namespace fn_002560b8 {
PS2X_DECOMP(0x2560B8, DecCount3FBC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = g.ld32(0x6B3FBCu) - 1u;
    setReg(ctx, 3, n);
    g.st32(0x6B3FBCu, n);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns a0 (the whole register)
    retVoid(ctx);
}
} // namespace fn_002560b8

// ===== 0x2560E0 BoundingSphere2560E0 (was 002560e0_BoundingSphere2560E0.cpp) =====
// 0x2560E0 BoundingSphere2560E0(morphTarget, sphere): the sphere round a morph target's vertices (+0x14; count
// from its geometry, +0 -> +0x14): centre = middle of their bounding box (0x222D28), radius = the farthest one's
// distance times 1.001 (0x3F8020C5), written to sphere (16 bytes, any alignment). Gives the morph target.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_002560e0 {
PS2X_DECOMP(0x2560E0, BoundingSphere2560E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    const float savedF20 = ctx->f[20];
    // the game's own frame holds what its prologue saved (the bounding-box call gets a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[16], 16);
    g.stf(frame.at(0x80), savedF20);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    const uint32_t target = arg(ctx, 0), sphere = arg(ctx, 1);
    const uint32_t box = frame.at(0x10), centre = frame.at(0), offset = frame.at(0x30);
    ctx->f[20] = 0.0f;
    uint32_t count = g.ld32(g.ld32(target) + 0x14u);
    call(rdram, ctx, runtime, 0x222D28u, {box, g.ld32(target + 0x14u), count});
    const float half = fbits(0x3F000000u);
    const float z = mul_s(add_s(g.ldf(box + 0x14u), g.ldf(box + 8u)), half);
    const float x = mul_s(add_s(g.ldf(box + 0xCu), g.ldf(box)), half);
    const float y = mul_s(add_s(g.ldf(box + 0x10u), g.ldf(box + 4u)), half);
    g.stf(centre + 8u, z);
    g.stf(centre, x);
    g.stf(centre + 4u, y);
    float farthest = 0.0f;
    for (uint32_t v = g.ld32(target + 0x14u); count != 0; --count, v += 12u)
    {
        const float dx = sub_s(g.ldf(v), x);
        g.stf(offset, dx);
        const float dy = sub_s(g.ldf(v + 4u), y);
        g.stf(offset + 4u, dy);
        const float dz = sub_s(g.ldf(v + 8u), z);
        g.stf(offset + 8u, dz);
        const float d2 = add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz));
        if (lt_s(farthest, d2))
            farthest = d2;
    }
    if (lt_s(0.0f, farthest))
        farthest = sqrt_s(farthest);
    const float radius = mul_s(farthest, fbits(0x3F8020C5u));
    g.stf(centre + 0xCu, radius);
    for (uint32_t i = 0; i < 16; ++i) // ldl / ldr, sdl / sdr
        g.st8(sphere + i, g.ld8(centre + i));
    ctx->f[0] = radius;
    ctx->f[20] = savedF20;
    return ret(ctx, target);
}
} // namespace fn_002560e0

// ===== 0x256250 GeometryAddMorphTargets256250 (was 00256250_GeometryAddMorphTargets256250.cpp) =====
// 0x256250 GeometryAddMorphTargets256250(geometry, count): adds count morph targets (0x1C bytes each: {geometry,
// bounding sphere, vertices, normals}) to the geometry {+0x8 flags, +0x14 vertex count, +0x18 morph target count,
// +0x5C morph targets}. Each target owns 12 bytes per vertex of positions, and as much again for normals (flag 0x10),
// kept after the target array; a native geometry (flag 0x1000000) has none. The block is grown with the engine's
// realloc (the old per-target data moved up byte by byte, from the end) or made with malloc; on failure error
// 0x80000013 and -1. All targets get their vertex/normal pointers again, the new ones their geometry and a zero
// bounding sphere. Returns the index of the first new target (the old count).
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_00256250 {
PS2X_DECOMP(0x256250, GeometryAddMorphTargets256250, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t geometry = arg(ctx, 0), count = arg(ctx, 1);
    constexpr uint32_t kNative = 0x1000000u, kNormals = 0x10u, kTargetSize = 0x1Cu, kHint = 0x3000Fu;

    uint32_t targetSize = kTargetSize;
    const uint32_t flags = g.ld32(geometry + 8u);
    if (!(flags & kNative))
    {
        const uint32_t vertexBytes = g.ld32(geometry + 0x14u) * 12u;
        targetSize = vertexBytes + kTargetSize;
        if (flags & kNormals)
            targetSize += vertexBytes;
    }
    const uint32_t total = targetSize * (g.ld32(geometry + 0x18u) + count);

    uint32_t block;
    const uint32_t old = g.ld32(geometry + 0x5Cu);
    if (old != 0)
        block = call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0x110u), {old, total, kHint});
    else
        block = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {total, kHint});
    if (block == 0)
    {
        const uint32_t error = frame.at(0);
        g.st32(error, 2);
        setReg64(ctx, 7, 0); // a3 still holds the NULL block
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, total}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0xFFFFFFFFu);
    }
    if (old != 0)
    {
        // move the old targets' vertex data up past the new target structs, last byte first
        const uint32_t oldCount = g.ld32(geometry + 0x18u);
        uint32_t bytes = targetSize * oldCount - oldCount * kTargetSize;
        uint32_t from = block + targetSize * oldCount - 1u;
        uint32_t to = from + count * kTargetSize;
        while (bytes-- != 0)
            g.st8(to--, g.ld8(from--));
    }

    g.st32(geometry + 0x5Cu, block);
    const uint32_t newCount = g.ld32(geometry + 0x18u) + count;
    g.st32(geometry + 0x18u, newCount);
    uint32_t data = block + newCount * kTargetSize; // the LO accumulator in the game
    for (int32_t i = 0; i == 0 ? static_cast<int32_t>(newCount) > 0 : i < static_cast<int32_t>(g.ld32(geometry + 0x18u)); ++i)
    {
        const uint32_t target = g.ld32(geometry + 0x5Cu) + static_cast<uint32_t>(i) * kTargetSize;
        g.st32(target + 0x14u, 0);
        g.st32(target + 0x18u, 0);
        if ((g.ld32(geometry + 8u) & kNative) || g.ld32(geometry + 0x14u) == 0)
            continue;
        g.st32(target + 0x14u, data);
        const uint32_t vertexBytes = g.ld32(geometry + 0x14u) * 12u;
        const bool normals = (g.ld32(geometry + 8u) & kNormals) != 0;
        data += vertexBytes;
        if (normals)
        {
            g.st32(target + 0x18u, data);
            data += g.ld32(geometry + 0x14u) * 12u;
        }
    }
    for (int32_t i = static_cast<int32_t>(g.ld32(geometry + 0x18u) - count); i < static_cast<int32_t>(g.ld32(geometry + 0x18u)); ++i)
    {
        const uint32_t target = g.ld32(geometry + 0x5Cu) + static_cast<uint32_t>(i) * kTargetSize;
        g.st32(target, geometry);
        g.st32(target + 4u, 0);
        g.st32(target + 8u, 0);
        g.st32(target + 0xCu, 0);
        g.st32(target + 0x10u, 0);
    }
    return ret(ctx, g.ld32(geometry + 0x18u) - count);
}
} // namespace fn_00256250

// ===== 0x256498 Call256250With1 (was 00256498_Call256250With1.cpp) =====
// 0x256498 Call256250With1(a): returns 0x256250(a, 1).
#include "ps2x_decomp.h"
namespace fn_00256498 {
PS2X_DECOMP(0x256498, Call256250With1, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x256250u, {arg(ctx, 0), 1u});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00256498

// ===== 0x2564C0 SetShorts3 (was 002564c0_SetShorts3.cpp) =====
// 0x2564C0 SetShorts3(r, p, x, y, z): p's three 16-bit values = x, y, z (z first); returns r.
#include "ps2x_decomp.h"
namespace fn_002564c0 {
PS2X_DECOMP(0x2564C0, SetShorts3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 1);
    g.st16(p + 4, static_cast<uint16_t>(arg(ctx, 4)));
    g.st16(p + 0, static_cast<uint16_t>(arg(ctx, 2)));
    g.st16(p + 2, static_cast<uint16_t>(arg(ctx, 3)));
    setReg64(ctx, 2, reg64(ctx, 4)); // v0 = r
    retVoid(ctx);
}
} // namespace fn_002564c0

// ===== 0x2564D8 RpGeometryTriangleSetMaterial (was 002564d8_RpGeometryTriangleSetMaterial.cpp) =====
// 0x2564D8 RpGeometryTriangleSetMaterial(geometry, triangle, material) (RenderWare): sets the triangle's material
// index (+6). NULL material gives 0xFFFF. Otherwise the index is the material's place in the geometry's material
// list (+0x20; 0x258380 find), or, if it is not there yet, where 0x258280 appends it; if both fail (negative)
// returns NULL and leaves the triangle alone. Returns geometry.
#include "ps2x_decomp.h"
namespace fn_002564d8 {
PS2X_DECOMP(0x2564D8, RpGeometryTriangleSetMaterial, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t geometry = reg64(ctx, 4), material = reg64(ctx, 6);
    const uint32_t triangle = arg(ctx, 1);
    if (material == 0)
    {
        g.st16(triangle + 6u, 0xFFFFu);
        setReg64(ctx, 2, geometry);
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t matList = static_cast<uint32_t>(geometry) + 0x20u;
    setReg64(ctx, 5, material);
    call(rdram, ctx, runtime, 0x258380u, {matList});
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
    {
        setReg64(ctx, 5, material);
        call(rdram, ctx, runtime, 0x258280u, {matList});
        if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
            return ret(ctx, 0);
    }
    g.st16(triangle + 6u, static_cast<uint16_t>(reg64(ctx, 2)));
    setReg64(ctx, 2, geometry);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002564d8

// ===== 0x256560 GetShorts3 (was 00256560_GetShorts3.cpp) =====
// 0x256560 GetShorts3(r, p, x, y, z): *x, *y, *z = p's three 16-bit values (each skipped when its pointer is 0);
// returns r (see SetShorts3).
#include "ps2x_decomp.h"
namespace fn_00256560 {
PS2X_DECOMP(0x256560, GetShorts3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 1);
    if (reg64(ctx, 6) != 0)
        g.st16(arg(ctx, 2), g.ld16(p));
    if (reg64(ctx, 7) != 0)
        g.st16(arg(ctx, 3), g.ld16(p + 2));
    if (reg64(ctx, 8) != 0)
        g.st16(arg(ctx, 4), g.ld16(p + 4));
    setReg64(ctx, 2, reg64(ctx, 4)); // returns r (the whole register)
    retVoid(ctx);
}
} // namespace fn_00256560

// ===== 0x256598 RpGeometryForAllMaterials (was 00256598_RpGeometryForAllMaterials.cpp) =====
// 0x256598 RpGeometryForAllMaterials(geometry, callBack, data) (RenderWare): calls callBack(material, data) for each
// material on the geometry's list (array +0x20, count +0x24) in order, stopping when it returns NULL (the count is
// read once, the array pointer again for each material). Returns geometry.
#include "ps2x_decomp.h"
namespace fn_00256598 {
PS2X_DECOMP(0x256598, RpGeometryForAllMaterials, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint64_t object = reg64(ctx, 4), callBack = reg64(ctx, 5), data = reg64(ctx, 6);
    const uint32_t entries = static_cast<uint32_t>(object) + 0x20u;
    const int32_t count = static_cast<int32_t>(g.ld32(static_cast<uint32_t>(object) + 0x24u));
    for (int32_t i = 0; i < count; ++i)
    {
        setReg(ctx, 4, g.ld32(g.ld32(entries) + 4u * static_cast<uint32_t>(i)));
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
        if (reg64(ctx, 2) == 0)
            break;
    }
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00256598

// ===== 0x256620 RpGeometryLock (was 00256620_RpGeometryLock.cpp) =====
// 0x256620 RpGeometryLock(geometry, lockMode) (RenderWare): geometry->lockedSinceLastInst (16 bits at +0xC) |=
// lockMode. Locking the polygons (bit 0) also throws away the geometry's mesh: 0x258990 _rpMeshHeaderDestroy(
// geometry->mesh at +0x54) and mesh = NULL, when there is one. Returns geometry (whole register).
#include "ps2x_decomp.h"
namespace fn_00256620 {
PS2X_DECOMP(0x256620, RpGeometryLock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t geometry64 = reg64(ctx, 4);
    const uint32_t geometry = static_cast<uint32_t>(geometry64), lockMode = arg(ctx, 1);
    g.st16(geometry + 0xC, static_cast<uint16_t>(g.ld16(geometry + 0xC) | lockMode));
    if (lockMode & 1) // rpGEOMETRYLOCKPOLYGONS
        if (const uint32_t mesh = g.ld32(geometry + 0x54); mesh != 0)
        {
            call(rdram, ctx, runtime, 0x258990u, {mesh});
            g.st32(geometry + 0x54, 0);
        }
    setReg64(ctx, 2, geometry64);
    retVoid(ctx);
}
} // namespace fn_00256620

// ===== 0x256670 BuildGeometryMesh (was 00256670_BuildGeometryMesh.cpp) =====
// 0x256670 BuildGeometryMesh(geom): makes the geometry's mesh once (geom+0x54 set: geom). mesh = 0x258838(triangle
// count +0x10) (none: 0). With materials (+0x24 > 0), three scratch arrays of that many words come from the engine's
// malloc (0x730FC8+0x108) (tags 0x10006, 0x10503, 0x10503) and collect the distinct textures, rasters (texture+0) and
// material +8 words met; each triangle (+0x2C, 8 bytes: u16 a, b, c, material) is added with 0x2589E0(mesh,
// material = 0x2581A0(geom+0x20, its index), a, b, c, index, its texture's slot, its raster's slot; the +8 word's slot
// on the stack). The arrays are freed (+0x10C). 0x25B698(mesh, geom+8 & 1) finishes it: stored at geom+0x54 and geom
// returned, or the mesh is destroyed (0x258930) and 0 returned.
// 0xC0-byte frame: the 5th argument at +0, distinct-texture count +0x10, mesh +0x14, ra +0x20, fp +0x30, s7..s0
// +0x40..+0xB0.
#include "ps2x_decomp.h"
namespace fn_00256670 {
PS2X_DECOMP(0x256670, BuildGeometryMesh, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint64_t geom64 = reg64(ctx, 4);
    const uint32_t geom = static_cast<uint32_t>(geom64);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    uint64_t s[18]; // s0-s7, then fp
    std::memcpy(s, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(s + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xB0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xB8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x30u), s[16]);
    g.st64(f.at(0x38u), s[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x20u), ra);
    const auto finish = [&](uint64_t v0) {
        std::memcpy(&ctx->r[16], s, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], s + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, v0);
        retVoid(ctx);
    };
    setReg64(ctx, 19, geom64);
    setReg(ctx, 23, 0);
    setReg(ctx, 30, 0);
    g.st32(sp + 0x10u, 0);
    if (g.ld32(geom + 0x54u) != 0)
    {
        finish(geom64);
        return;
    }
    call(rdram, ctx, runtime, 0x258838u, {g.ld32(geom + 0x10u)});
    g.st32(sp + 0x14u, reg(ctx, 2));
    if (reg64(ctx, 2) == 0)
    {
        finish(0);
        return;
    }
    const int32_t materials = static_cast<int32_t>(g.ld32(geom + 0x24u));
    if (materials > 0)
    {
        const uint32_t bytes = static_cast<uint32_t>(materials) << 2;
        const auto alloc = [&](uint32_t tag) {
            call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {bytes, tag});
            return reg64(ctx, 2);
        };
        setReg(ctx, 18, 0);
        const uint64_t textures = alloc(0x10006u), rasters = alloc(0x10503u), words = alloc(0x10503u);
        const uint32_t tex = static_cast<uint32_t>(textures), ras = static_cast<uint32_t>(rasters),
                       wrd = static_cast<uint32_t>(words);
        uint32_t nRasters = 0, nWords = 0; // fp, s7 (16-bit counts; the texture count lives at sp+0x10)
        // the slot of v in a list of n (n when it is not there yet: then it is added)
        const auto slotOf = [&](uint32_t list, uint32_t n, uint32_t v) {
            uint32_t k = 0;
            if (n != 0 && g.ld32(list) != v)
            {
                do
                    k = (k + 1u) & 0xFFFFu;
                while (k < n && g.ld32(list + (k << 2)) != v);
            }
            return k;
        };
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(geom + 0x10u)); ++i)
        {
            const uint32_t tri = g.ld32(geom + 0x2Cu) + static_cast<uint32_t>(i) * 8u;
            setReg(ctx, 18, static_cast<uint32_t>(i) + 1u);
            setReg(ctx, 16, tri);
            call(rdram, ctx, runtime, 0x2581A0u, {geom + 0x20u, g.ld16(tri + 6u)});
            const uint64_t material = reg64(ctx, 2);
            const uint32_t mat = static_cast<uint32_t>(material);
            const uint32_t texture = g.ld32(mat);
            const uint32_t nTextures = g.ld32(sp + 0x10u);
            const uint32_t texSlot = slotOf(tex, nTextures, texture);
            if (texSlot == nTextures)
            {
                g.st32(sp + 0x10u, (texSlot + 1u) & 0xFFFFu);
                g.st32(tex + (texSlot << 2), texture);
            }
            const uint32_t raster = texture != 0 ? g.ld32(texture) : 0u;
            const uint32_t rasSlot = slotOf(ras, nRasters, raster);
            if (rasSlot == nRasters)
            {
                nRasters = (rasSlot + 1u) & 0xFFFFu;
                g.st32(ras + (rasSlot << 2), raster);
            }
            const uint32_t word = g.ld32(mat + 8u);
            const uint32_t wordSlot = slotOf(wrd, nWords, word);
            if (wordSlot == nWords)
            {
                nWords = (wordSlot + 1u) & 0xFFFFu;
                g.st32(wrd + (wordSlot << 2), word);
            }
            setReg(ctx, 30, nRasters);
            setReg(ctx, 23, nWords);
            setReg(ctx, 17, raster);
            g.st32(sp, wordSlot);
            setReg64(ctx, 5, material);
            setReg(ctx, 6, g.ld16(tri));
            setReg(ctx, 7, g.ld16(tri + 2u));
            setReg(ctx, 8, g.ld16(tri + 4u));
            setReg(ctx, 9, g.ld16(tri + 6u));
            setReg(ctx, 10, texSlot);
            setReg(ctx, 11, rasSlot);
            setReg(ctx, 4, g.ld32(sp + 0x14u));
            call(rdram, ctx, runtime, 0x2589E0u);
        }
        for (const uint64_t list : {textures, rasters, words})
        {
            setReg64(ctx, 4, list);
            call(rdram, ctx, runtime, g.ld32(kEngine + 0x10Cu));
        }
    }
    call(rdram, ctx, runtime, 0x25B698u, {g.ld32(sp + 0x14u), g.ld32(geom + 8u) & 1u});
    const uint64_t done = reg64(ctx, 2);
    if (done != 0)
    {
        g.st32(geom + 0x54u, static_cast<uint32_t>(done));
        finish(geom64);
        return;
    }
    call(rdram, ctx, runtime, 0x258930u, {g.ld32(sp + 0x14u)});
    finish(0);
}
} // namespace fn_00256670

// ===== 0x256948 GeometryCreate256948 (was 00256948_GeometryCreate256948.cpp) =====
// 0x256948 GeometryCreate256948(numVertices, numTriangles, format) (RenderWare's RpGeometryCreate): vertices over
// 0xFFFF report error 2 / 6 (0x24A120, 0x24A068) and return NULL (negative counts return NULL quietly). The number
// of texture coordinate sets comes from format bits 16-23, else 2 for flag 0x80, else flag 4's bit; the flags
// byte keeps bit 4 (one set) or 0x80 (more) to match. One block is allocated (0x730FC8 +0x108, hint 0x3000F) of
// the plugin size at 0x5C1210 plus, unless the format says native (0x1000000), room for the prelit colours
// (4 bytes per vertex with flag 8), the texture coordinates (8 per vertex per set) and the triangles (8 each).
// After the extension init (0x258158 at +0x20; failure returns NULL, leaking the block) the header is filled:
// type 8, ref count 1 (+0xE), counts +0x10 / +0x14, sets +0x1C, format +8, coordinate pointers +0x34.., colours
// +0x30, triangles +0x2C with each triangle's material (+6) 0xFFFF. 0x256498 then builds the morph target; if it
// fails, the extensions are torn down (0x2580C8) and the block freed (0x730FC8 +0x10C), else the plugin
// constructors run (0x24E560 with 0x5C1210) and the geometry is returned.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00256948 {
PS2X_DECOMP(0x256948, GeometryCreate256948, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xB0);
    static const uint32_t kAt[8] = {0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30}; // s0-s7
    for (int i = 0; i < 8; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 8; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        std::memcpy(&ctx->r[30], &rdram[frame.at(0x20)], 16);
        ret(ctx, v0);
    };
    const uint32_t sp = frame.at(0);
    const int64_t vertices64 = static_cast<int64_t>(reg64(ctx, 4));
    const int64_t triangles64 = static_cast<int64_t>(reg64(ctx, 5));
    const uint32_t vertices = static_cast<uint32_t>(vertices64), triangles = static_cast<uint32_t>(triangles64);
    const uint32_t format = reg(ctx, 6);

    if (static_cast<uint64_t>(vertices64) > 0xFFFFu || triangles64 < 0)
    {
        if (vertices64 >= 0 && vertices64 > 0xFFFF) // too many vertices: error 2 (6)
        {
            g.st32(sp, 2);
            g.st32(sp + 4u, call(rdram, ctx, runtime, 0x24A120u, {6u}));
            call(rdram, ctx, runtime, 0x24A068u, {sp});
        }
        return finish(0);
    }

    const uint32_t plugins = 0x5C1210u; // the geometry plugin registry; its +0 is the plugin-extended size
    uint32_t size = g.ld32(plugins);
    uint32_t sets;
    if ((format & 0xFF0000u) != 0)
        sets = (format & 0xFF0000u) >> 16;
    else if (format & 0x80u)
        sets = 2;
    else
        sets = (format >> 2) & 1u;
    uint32_t flags = (format & 0xFFu) & 0xFF7Bu;
    if (sets == 1)
        flags |= 4u;
    else if (sets >= 2)
        flags |= 0x80u;
    const bool native = (format & 0x1000000u) != 0;
    if (!native)
    {
        if (flags & 8u)
            size += vertices << 2;
        if (sets != 0)
            size += vertices * (sets << 3);
        size += triangles << 3;
    }
    const uint32_t geometry = call(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x108u), {size, 0x3000Fu});
    if (geometry == 0)
        return finish(0);
    const uint32_t extensions = geometry + 0x20u;
    if (call(rdram, ctx, runtime, 0x258158u, {extensions}) == 0)
        return finish(0);
    g.st32(geometry + 0x5Cu, 0);
    g.st32(geometry + 0x18u, 0);
    g.st8(geometry + 0u, 8);
    g.st8(geometry + 1u, 0);
    g.st8(geometry + 2u, 0);
    g.st8(geometry + 3u, 0);
    g.st32(geometry + 4u, 0);
    g.st32(geometry + 0x58u, 0);
    g.st16(geometry + 0xCu, 0);
    g.st32(geometry + 0x54u, 0);
    g.st32(geometry + 0x1Cu, sets);
    g.st16(geometry + 0xEu, 1);
    uint32_t coords = geometry + 0x34u;
    call(rdram, ctx, runtime, 0x3124F4u, {coords, 0u, 0x20u});
    g.st32(geometry + 0x30u, 0);
    g.st32(geometry + 8u, flags | (format & 0xF000000u));
    g.st32(geometry + 0x2Cu, 0);
    g.st32(geometry + 0x10u, triangles);
    g.st32(geometry + 0x14u, vertices);
    if (!native) // the arrays follow the plugin data in the same block
    {
        uint32_t at = geometry + g.ld32(plugins);
        if ((flags & 8u) && vertices != 0)
        {
            g.st32(geometry + 0x30u, at);
            at += vertices << 2;
        }
        if (sets != 0 && vertices != 0)
            for (uint32_t i = 0; i < sets; ++i)
            {
                g.st32(coords, at);
                at += vertices << 3;
                coords += 4u;
            }
        if (triangles != 0)
        {
            g.st32(geometry + 0x2Cu, at);
            if (triangles64 > 0)
                setReg(ctx, 6, 0xFFFFu); // the game keeps the 0xFFFF in a2 (seen by the next call)
            for (int64_t i = 0; i < triangles64; ++i) // slt on the whole register
                g.st16(static_cast<uint32_t>(i) * 8u + g.ld32(geometry + 0x2Cu) + 6u, 0xFFFFu);
        }
    }
    if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x256498u, {geometry})) < 0)
    {
        call(rdram, ctx, runtime, 0x2580C8u, {extensions});
        call(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x10Cu), {geometry});
        return finish(0);
    }
    call(rdram, ctx, runtime, 0x24E560u, {plugins, geometry});
    finish(geometry);
}
} // namespace fn_00256948

// ===== 0x256C08 IncrementHalfE (was 00256c08_IncrementHalfE.cpp) =====
// 0x256C08 IncrementHalfE(obj): the 16-bit count at obj+0xE += 1; returns obj.
#include "ps2x_decomp.h"
namespace fn_00256c08 {
PS2X_DECOMP(0x256C08, IncrementHalfE, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld16(obj + 0xE) + 1;
    g.st16(obj + 0xE, static_cast<uint16_t>(t1));
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00256c08

// ===== 0x256C20 RpGeometryDestroy (was 00256c20_RpGeometryDestroy.cpp) =====
// 0x256C20 RpGeometryDestroy(geometry) (RenderWare): while other references are left (refCount at +0xE, a signed
// halfword, above 1) just drops one and returns 1. On the last one: destroys the geometry's +0x58 object when set
// (0x24CD58), drops the count and frees the geometry (0x255FF8), returning what that returns.
#include "ps2x_decomp.h"
namespace fn_00256c20 {
PS2X_DECOMP(0x256C20, RpGeometryDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t geometry = arg(ctx, 0);
    const int32_t left = static_cast<int16_t>(g.ld16(geometry + 0xEu)) - 1;
    if (left > 0)
    {
        g.st16(geometry + 0xEu, static_cast<uint16_t>(g.ld16(geometry + 0xEu) - 1u));
        setReg(ctx, 4, 1);
        return ret(ctx, 1);
    }
    const uint32_t extra = g.ld32(geometry + 0x58u);
    setReg(ctx, 4, extra);
    if (extra != 0)
        call(rdram, ctx, runtime, 0x24CD58u);
    g.st16(geometry + 0xEu, static_cast<uint16_t>(g.ld16(geometry + 0xEu) - 1u));
    call(rdram, ctx, runtime, 0x255FF8u, {geometry});
    setReg64(ctx, 4, reg64(ctx, 2));
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_00256c20

// ===== 0x256C90 RpGeometryRegisterPlugin (was 00256c90_RpGeometryRegisterPlugin.cpp) =====
// 0x256C90 RpGeometryRegisterPlugin(size, pluginID, constructCB, destructCB, copyCB) (RenderWare): adds a plugin to the
// geometry plugin registry (0x5C1210) with 0x24E278 _rwPluginRegistryAddPlugin(registry, size, pluginID,
// constructCB, destructCB, copyCB). Returns the plugin's offset in the geometry (or -1).
#include "ps2x_decomp.h"
namespace fn_00256c90 {
PS2X_DECOMP(0x256C90, RpGeometryRegisterPlugin, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    // the five arguments move up one register to make room for the registry
    const uint64_t size = reg64(ctx, 4), pluginId = reg64(ctx, 5), construct = reg64(ctx, 6), destruct = reg64(ctx, 7),
                   copy = reg64(ctx, 8);
    setReg64(ctx, 4, 0x5C1210u);
    setReg64(ctx, 5, size);
    setReg64(ctx, 6, pluginId);
    setReg64(ctx, 7, construct);
    setReg64(ctx, 8, destruct);
    setReg64(ctx, 9, copy);
    call(rdram, ctx, runtime, 0x24E278u);
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_00256c90

// ===== 0x256CD8 RpGeometryRegisterPluginStream (was 00256cd8_RpGeometryRegisterPluginStream.cpp) =====
// 0x256CD8 RpGeometryRegisterPluginStream(id, a, b, c): 0x24DB70 _rwPluginRegistryAddPluginStream(0x5C1210, id, a, b,
// c). (RenderWare: the geometry plugin registry is at 0x5C1210.)
#include "ps2x_decomp.h"
namespace fn_00256cd8 {
PS2X_DECOMP(0x256CD8, RpGeometryRegisterPluginStream, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x24DB70u, {0x5C1210u, arg(ctx, 0), arg(ctx, 1), arg(ctx, 2), arg(ctx, 3)});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_00256cd8

// ===== 0x256D10 RpGeometryGetPluginOffset (was 00256d10_RpGeometryGetPluginOffset.cpp) =====
// 0x256D10 RpGeometryGetPluginOffset(id): 0x24E248 _rwPluginRegistryGetPluginOffset(0x5C1210, id). (RenderWare: the
// geometry plugin registry is at 0x5C1210.)
#include "ps2x_decomp.h"
namespace fn_00256d10 {
PS2X_DECOMP(0x256D10, RpGeometryGetPluginOffset, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x24E248u, {0x5C1210u, arg(ctx, 0)});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_00256d10

// ===== 0x256D38 StreamReadGeometry (was 00256d38_StreamReadGeometry.cpp) =====
// 0x256D38 StreamReadGeometry(stream): reads a geometry (chunk 1, version 0x35000..0x37002): a 0x10-byte header
// {flags, triangles, vertices, morph targets}; the geometry from 0x256948(vertices, triangles, flags); more morph
// targets with 0x256250(geo, n-1). Unless flags +8 of the geometry has 0x1000000 (native data): the prelit colours
// (4 bytes a vertex, to +0x30, when header bit 3), the texture coordinate sets (+0x1C of them, 8 bytes a vertex, to
// +0x34.. via 0x249EA8), the triangles (8 bytes each to +0x2C, then each halfword pair swapped). Then each morph
// target (+0x18 of them, 0x1C apart from +0x5C): 0x18 bytes {bounding sphere 16 bytes (to +4), has vertices,
// has normals}, the vertices (12 bytes each) to +0x14 and the normals (12 bytes each) to +0x18; when the target has
// both they come as one 0x18-byte-a-vertex read to +0x14. Then the extension chunk 8: 0x2583C0(stream, geo+0x20),
// the plugin data 0x24DC20(0x5C1210, stream, geo) and 0x256670(geo). Returns the geometry, or 0 (a bad version
// reports error 0x80000004; a failure after the geometry exists destroys it with 0x256C20, except a missing chunk 8).
// 0xE0-byte frame: header +0, error record +0x10, target data +0x20, version +0x40, ra +0x50, s7..s0 +0x60..+0xD0.
#include "ps2x_decomp.h"
namespace fn_00256d38 {
PS2X_DECOMP(0x256D38, StreamReadGeometry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint64_t stream = reg64(ctx, 4);
    Frame f(ctx, 0xE0);
    const uint32_t sp = f.at(0);
    uint64_t s[16]; // s0-s7
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xD0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xD8u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x50u), ra);
    const uint32_t version = sp + 0x40u;
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto versionOk = [&]() {
        const bool good = g.ld32(version) - 0x35000u < 0x2003u;
        setReg(ctx, 3, good ? 1u : 0u);
        return good;
    };
    const auto report = [&]() {
        g.st32(sp + 0x10u, 2);
        setReg(ctx, 4, 0x80000004u);
        call(rdram, ctx, runtime, 0x24A120u);
        g.st32(sp + 0x14u, reg(ctx, 2));
        setReg(ctx, 4, sp + 0x10u);
        call(rdram, ctx, runtime, 0x24A068u);
    };
    const auto read = [&](uint32_t to, uint32_t size) { // 0x24D518(stream, to, size) == size
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, to);
        setReg(ctx, 6, size);
        call(rdram, ctx, runtime, 0x24D518u);
        return reg64(ctx, 2) == sx(size);
    };
    const auto readAll = [&](uint32_t to, uint32_t size) { // 0x249EA8(stream, to, size) != 0
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, to);
        setReg(ctx, 6, size);
        call(rdram, ctx, runtime, 0x249EA8u);
        return reg64(ctx, 2) != 0;
    };
    setReg(ctx, 5, 1);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, version);
    call(rdram, ctx, runtime, 0x249C28u);
    if (reg64(ctx, 2) == 0)
    {
        setReg(ctx, 3, g.ld32(version));
        return finish(0);
    }
    if (!versionOk())
    {
        report();
        return finish(0);
    }
    if (!read(sp, 0x10))
    {
        setReg(ctx, 3, 0x10);
        return finish(0);
    }
    setReg(ctx, 4, g.ld32(sp + 8u));
    setReg(ctx, 5, g.ld32(sp + 4u));
    setReg(ctx, 6, g.ld32(sp));
    call(rdram, ctx, runtime, 0x256948u);
    const uint64_t geo64 = reg64(ctx, 2);
    const uint32_t geo = static_cast<uint32_t>(geo64);
    const uint32_t targets = g.ld32(sp + 0xCu);
    setReg(ctx, 5, targets);
    if (geo64 == 0)
        return finish(0);
    const auto fail = [&]() {
        setReg64(ctx, 4, geo64);
        call(rdram, ctx, runtime, 0x256C20u);
        finish(0);
    };
    if (static_cast<int32_t>(targets) >= 2)
    {
        setReg64(ctx, 4, geo64);
        setReg(ctx, 5, targets - 1u);
        call(rdram, ctx, runtime, 0x256250u);
        if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
            return fail();
    }
    if ((g.ld32(geo + 8u) & 0x1000000u) == 0)
    {
        if (const uint32_t vertices = g.ld32(geo + 0x14u))
        {
            // prelit colours
            if ((g.ld32(sp) & 8u) != 0 && !read(g.ld32(geo + 0x30u), vertices << 2))
                return fail();
            // texture coordinate sets
            if (static_cast<int32_t>(g.ld32(geo + 0x1Cu)) > 0)
            {
                const uint32_t size = g.ld32(geo + 0x14u) << 3;
                for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(geo + 0x1Cu)); ++k)
                    if (!readAll(g.ld32(geo + 0x34u + static_cast<uint32_t>(k) * 4u), size))
                        return fail();
            }
            // triangles, each halfword pair swapped
            if (const uint32_t tris = g.ld32(geo + 0x10u))
            {
                uint32_t t = g.ld32(geo + 0x2Cu);
                if (!read(t, tris << 3))
                    return fail();
                for (uint32_t k = tris; k != 0; --k, t += 8u)
                {
                    const uint16_t h0 = g.ld16(t), h1 = g.ld16(t + 2u), h2 = g.ld16(t + 4u), h3 = g.ld16(t + 6u);
                    g.st16(t, h1);
                    g.st16(t + 2u, h0);
                    g.st16(t + 4u, h3);
                    g.st16(t + 6u, h2);
                }
            }
        }
    }
    // the morph targets
    for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(geo + 0x18u)); ++k)
    {
        const uint32_t mt = g.ld32(geo + 0x5Cu) + static_cast<uint32_t>(k) * 0x1Cu;
        if (!read(sp + 0x20u, 0x18))
            return fail();
        for (uint32_t b = 0; b < 16; ++b)
            g.st8(mt + 4u + b, g.ld8(sp + 0x20u + b));
        const uint32_t hasVerts = g.ld32(sp + 0x30u), hasNormals = g.ld32(sp + 0x34u);
        if (hasVerts != 0 && hasNormals != 0)
        {
            if (!readAll(g.ld32(mt + 0x14u), g.ld32(geo + 0x14u) * 0x18u))
                return fail();
            continue;
        }
        if (hasVerts != 0 && !readAll(g.ld32(mt + 0x14u), g.ld32(geo + 0x14u) * 0xCu))
            return fail();
        if (hasNormals != 0 && !readAll(g.ld32(mt + 0x18u), g.ld32(geo + 0x14u) * 0xCu))
            return fail();
    }
    // the extension chunk
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, 8);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, version);
    call(rdram, ctx, runtime, 0x249C28u);
    if (reg64(ctx, 2) == 0)
    {
        setReg(ctx, 3, g.ld32(version));
        return finish(0);
    }
    if (!versionOk())
    {
        setReg64(ctx, 4, geo64);
        call(rdram, ctx, runtime, 0x256C20u);
        report();
        return finish(0);
    }
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, geo + 0x20u);
    call(rdram, ctx, runtime, 0x2583C0u);
    if (reg64(ctx, 2) == 0)
        return fail();
    setReg(ctx, 4, 0x5C1210u);
    setReg64(ctx, 5, stream);
    setReg64(ctx, 6, geo64);
    call(rdram, ctx, runtime, 0x24DC20u);
    if (reg64(ctx, 2) == 0)
        return fail();
    setReg64(ctx, 4, geo64);
    call(rdram, ctx, runtime, 0x256670u);
    if (reg64(ctx, 2) != 0)
        return finish(geo64);
    fail();
}
} // namespace fn_00256d38

// ===== 0x2570C0 Call2577D0 (was 002570c0_Call2577D0.cpp) =====
// 0x2570C0 Call2577D0(...): calls 0x2577D0 with the arguments as they are and returns what it returns. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"
namespace fn_002570c0 {
PS2X_DECOMP(0x2570C0, Call2577D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x2577D0u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_002570c0

// ===== 0x2570E0 ReturnA0_2570E0 (was 002570e0_ReturnA0_2570E0.cpp) =====
// 0x2570E0 ReturnA0_2570E0(a0): returns a0 (the whole register). The instructions before it are dead.
#include "ps2x_decomp.h"
namespace fn_002570e0 {
PS2X_DECOMP(0x2570E0, ReturnA0_2570E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_002570e0

// ===== 0x2570E8 SetFloat14AndLink (was 002570e8_SetFloat14AndLink.cpp) =====
// 0x2570E8 SetFloat14AndLink(obj, f12): obj+0x14 = f12. Then, if the camera has a frame (+4), 0x2264B8
// RwFrameUpdateObjects(frame). Returns obj.
#include "ps2x_decomp.h"
namespace fn_002570e8 {
PS2X_DECOMP(0x2570E8, SetFloat14AndLink, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj + 0x14, farg(ctx, 0));
    if (const uint32_t owner = g.ld32(obj + 4); owner != 0)
        call(rdram, ctx, runtime, 0x2264B8u, {owner});
    ret(ctx, obj);
}
} // namespace fn_002570e8

// ===== 0x257128 SetRangeAllSame (was 00257128_SetRangeAllSame.cpp) =====
// 0x257128 SetRangeAllSame(obj, src): copies the 16 bytes at src (any alignment) to obj+0x18, then u8 obj+3 = 1 if
// the floats at +0x18, +0x1C and +0x20 are all equal, else 0. Returns obj; f0 = the last float compared.
#include "upper_fpu.h"
namespace fn_00257128 {
PS2X_DECOMP(0x257128, SetRangeAllSame, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), src = arg(ctx, 1);
    uint8_t buf[16];
    for (uint32_t i = 0; i < 16; ++i)
        buf[i] = g.ld8(src + i);
    for (uint32_t i = 0; i < 16; ++i)
        g.st8(obj + 0x18 + i, buf[i]);
    const float a = g.ldf(obj + 0x18);
    float b = g.ldf(obj + 0x1C);
    bool same = false;
    if (eq_s(a, b))
    {
        b = g.ldf(obj + 0x20);
        same = eq_s(a, b);
    }
    ctx->f[0] = b;
    g.st8(obj + 3, same ? 1 : 0);
    ret(ctx, obj);
}
} // namespace fn_00257128

// ===== 0x257188 AcosOfNegZ (was 00257188_AcosOfNegZ.cpp) =====
// 0x257188 AcosOfNegZ(v): acosf(-v[0xA]) (the float at +0x28), the single-precision fdlibm acos inlined: |x| >= 1
// gives 0 or pi (no NaN for |x| > 1), |x| < 2^-57 gives pi/2, |x| < 0.5 uses the rational approximation around 0,
// x <= -0.5 and x >= 0.5 the half-angle forms with sqrt. A leaf; the registers it works in (v0, v1, a0, at, f0-f13)
// are left as the original leaves them.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_00257188 {
PS2X_DECOMP(0x257188, AcosOfNegZ, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    float *const F = ctx->f;
    // the constants (fdlibm's names)
    const float pS0 = fbits(0x3E2AAAABu), pS1 = fbits(0xBEA6B090u), pS2 = fbits(0x3E4E0AA8u), pS3 = fbits(0xBD241146u),
                pS4 = fbits(0x3A4F7F04u), pS5 = fbits(0x3811EF08u), qS1 = fbits(0xC019D139u), qS2 = fbits(0x4001572Du),
                qS3 = fbits(0xBF303361u), qS4 = fbits(0x3D9DC62Eu), pio2_lo = fbits(0x33A22168u),
                pio2_hi = fbits(0x3FC90FDAu), one = fbits(0x3F800000u), half = fbits(0x3F000000u);
    F[0] = g.ldf(reg(ctx, 4) + 0x28u);
    F[13] = neg_s(F[0]);
    const float x = F[13];
    const uint64_t hx = sx(std::bit_cast<uint32_t>(x));
    setReg64(ctx, 4, hx);
    const uint64_t ix = hx & 0x7FFFFFFFu;
    setReg64(ctx, 3, ix);
    const auto done = [&](uint64_t v0, uint32_t at) {
        setReg64(ctx, 2, v0);
        setReg(ctx, 1, at);
        F[0] = F[13];
        retVoid(ctx);
    };
    if (static_cast<int64_t>(ix) > 0x3F7FFFFF)
    {
        // |x| >= 1: pi for x <= -1, else 0
        F[13] = fbits(0x40490FDBu);
        F[0] = F[13];
        if (static_cast<int64_t>(hx) <= 0)
            return done(1, 0x40490FDBu);
        F[13] = fbits(0);
        return done(1, 0x40490FDBu);
    }
    if (static_cast<int64_t>(ix) <= 0x3EFFFFFF)
    {
        // |x| < 0.5
        if (!(static_cast<int64_t>(ix) > 0x23000000))
        {
            F[13] = fbits(0x3FC90FDBu); // pi/2
            return done(0, 0x3FC90FDBu);
        }
        const float z = mul_s(x, x);
        F[12] = z;
        F[3] = pS4, F[6] = pS3, F[2] = qS3, F[7] = pS2, F[4] = qS2, F[9] = pS1, F[8] = pS0, F[5] = one;
        float p = mul_s(z, pS5), q = mul_s(z, qS4);
        p = add_s(p, pS4);
        q = add_s(q, qS3);
        p = mul_s(z, p);
        q = mul_s(z, q);
        p = add_s(p, pS3);
        q = add_s(q, qS2);
        p = mul_s(z, p);
        q = mul_s(z, q);
        p = add_s(p, pS2);
        q = add_s(q, qS1);
        p = mul_s(z, p);
        q = mul_s(z, q);
        p = add_s(p, pS1);
        q = add_s(q, one);
        p = mul_s(z, p);
        p = add_s(p, pS0);
        p = mul_s(z, p);
        F[1] = q;
        F[10] = pio2_hi;
        F[3] = qS1;
        F[0] = mul_s(x, div_s(p, q));
        F[2] = sub_s(x, sub_s(pio2_lo, F[0]));
        F[13] = sub_s(pio2_hi, F[2]);
        return done(1, 0x3FC90FDAu);
    }
    if (static_cast<int64_t>(hx) < 0)
    {
        // x <= -0.5: pi - 2 (s + (r s - pio2_lo)), s = sqrt((1 + x) / 2)
        F[10] = one;
        const float z = mul_s(add_s(x, one), half);
        F[12] = z;
        F[4] = pS4, F[6] = pS3, F[2] = qS3, F[7] = pS2, F[3] = qS2, F[8] = pS1, F[5] = qS1, F[9] = pS0;
        float p = mul_s(z, pS5), q = mul_s(z, qS4);
        p = add_s(p, pS4);
        q = add_s(q, qS3);
        p = mul_s(z, p);
        q = mul_s(z, q);
        p = add_s(p, pS3);
        q = add_s(q, qS2);
        p = mul_s(z, p);
        q = mul_s(z, q);
        p = add_s(p, pS2);
        q = add_s(q, qS1);
        p = mul_s(z, p);
        q = mul_s(z, q);
        p = add_s(p, pS1);
        q = add_s(q, one);
        p = mul_s(z, p);
        p = add_s(p, pS0);
        p = mul_s(z, p);
        const float s = sqrt_s(z);
        F[13] = s;
        const float r = div_s(p, q);
        F[2] = pio2_lo;
        F[3] = fbits(0x40490FDAu);
        F[1] = mul_s(r, s);
        F[0] = sub_s(F[1], pio2_lo);
        F[0] = add_s(s, F[0]);
        F[0] = add_s(F[0], F[0]);
        F[13] = sub_s(F[3], F[0]);
        return done(0x23000000u, 0x40490FDAu);
    }
    // x >= 0.5: 2 (df + (r s + c)), s = sqrt((1 - x) / 2), df = s with the low 12 bits cleared
    F[11] = one;
    const float z = mul_s(sub_s(one, x), half);
    F[12] = z;
    const float s = sqrt_s(z);
    F[13] = s;
    const uint64_t sbits = sx(std::bit_cast<uint32_t>(s));
    const uint64_t dbits = sbits & 0xFFFFFFFFFFFFF000ull;
    setReg64(ctx, 3, dbits);
    const float df = fbits(static_cast<uint32_t>(dbits));
    F[2] = df;
    float p = mul_s(z, pS5);
    F[3] = add_s(s, df);
    float c = sub_s(z, mul_s(df, df));
    p = add_s(p, pS4);
    float q = mul_s(z, qS4);
    c = div_s(c, F[3]);
    F[5] = c;
    p = mul_s(z, p);
    F[3] = qS1;
    q = add_s(q, qS3);
    p = add_s(p, pS3);
    q = mul_s(z, q);
    p = mul_s(z, p);
    q = add_s(q, qS2);
    p = add_s(p, pS2);
    q = mul_s(z, q);
    p = mul_s(z, p);
    q = add_s(q, qS1);
    p = add_s(p, pS1);
    q = mul_s(z, q);
    p = mul_s(z, p);
    q = add_s(q, one);
    p = add_s(p, pS0);
    p = mul_s(z, p);
    F[1] = q;
    F[4] = qS2, F[6] = qS3, F[7] = pS2, F[8] = pS0, F[9] = pS1, F[10] = pS3;
    F[0] = add_s(mul_s(div_s(p, q), s), c);
    F[2] = add_s(df, F[0]);
    F[13] = add_s(F[2], F[2]);
    done(0xFFFFFFFFFFFFF000ull, 0x3E2AAAABu);
}
} // namespace fn_00257188

// ===== 0x257550 RpLightSetConeAngle (was 00257550_RpLightSetConeAngle.cpp) =====
// 0x257550 RpLightSetConeAngle(light, angle in f12) (RenderWare): angles below 0 or above pi (0x40490FDB) return
// NULL. Otherwise the light's cone value (+0x28) becomes -cos(angle), worked out in double precision as the game
// does (0x1F8150 float to double, 0x26BE20 cos, 0x1F7E60 double to float); returns light.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00257550 {
PS2X_DECOMP(0x257550, RpLightSetConeAngle, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t light = reg64(ctx, 4);
    const float angle = ctx->f[12];
    ctx->f[0] = 0.0f;
    if (lt_s(angle, 0.0f))
        return ret(ctx, 0);
    const float pi = fbits(0x40490FDBu);
    ctx->f[0] = pi;
    setReg(ctx, 1, 0x40490FDBu);
    if (lt_s(pi, angle))
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x1F8150u);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x26BE20u);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1F7E60u);
    ctx->f[0] = neg_s(ctx->f[0]);
    g.stf(static_cast<uint32_t>(light) + 0x28u, ctx->f[0]);
    setReg64(ctx, 2, light);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00257550

// ===== 0x2575C8 RpLightRegisterPlugin (was 002575c8_RpLightRegisterPlugin.cpp) =====
// 0x2575C8 RpLightRegisterPlugin(size, pluginID, constructCB, destructCB, copyCB) (RenderWare): adds a plugin to the
// light plugin registry (0x5C1228) with 0x24E278 _rwPluginRegistryAddPlugin(registry, size, pluginID,
// constructCB, destructCB, copyCB). Returns the plugin's offset in the light (or -1).
#include "ps2x_decomp.h"
namespace fn_002575c8 {
PS2X_DECOMP(0x2575C8, RpLightRegisterPlugin, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    // the five arguments move up one register to make room for the registry
    const uint64_t size = reg64(ctx, 4), pluginId = reg64(ctx, 5), construct = reg64(ctx, 6), destruct = reg64(ctx, 7),
                   copy = reg64(ctx, 8);
    setReg64(ctx, 4, 0x5C1228u);
    setReg64(ctx, 5, size);
    setReg64(ctx, 6, pluginId);
    setReg64(ctx, 7, construct);
    setReg64(ctx, 8, destruct);
    setReg64(ctx, 9, copy);
    call(rdram, ctx, runtime, 0x24E278u);
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_002575c8

// ===== 0x257610 PrintTo5C1228 (was 00257610_PrintTo5C1228.cpp) =====
// 0x257610 PrintTo5C1228(a, b, c, d): 0x24DB70(0x5C1228, a, b, c) (a / b / c moved up one register; d stays in t0).
#include "ps2x_decomp.h"
namespace fn_00257610 {
PS2X_DECOMP(0x257610, PrintTo5C1228, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5), c = reg64(ctx, 6), d = reg64(ctx, 7);
    setReg64(ctx, 3, b);
    setReg64(ctx, 9, c);
    setReg64(ctx, 8, d);
    setReg(ctx, 2, 0x5C0000u);
    setReg64(ctx, 5, a);
    setReg64(ctx, 6, b);
    setReg64(ctx, 7, c);
    setReg(ctx, 4, 0x5C1228u);
    call(rdram, ctx, runtime, 0x24DB70u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00257610

// ===== 0x257658 StreamReadLight257658 (was 00257658_StreamReadLight257658.cpp) =====
// 0x257658 StreamReadLight257658(stream): finds chunk 1 (0x249C28) and, for versions 0x35000 ... 0x37002,
// reads its 0x18-byte body (zeroed first, 0x3124F4 / 0x24D518): radius, r, g, b, a cone value, a type byte at
// +0x16 and flags at +0x14. 0x257830(type) makes the light; it gets the radius and colour (+0x14 ... +0x20),
// the cone value (+0x28) as read for versions above 0x302FF, else -sqrt(1 / (1 + v * v)), +3 = 1 when r == g == b,
// and +2 = the flags. 0x24DC20(0x5C1228, stream, light) then reads its plugins. Returns the light, or 0 when the
// chunk is missing, short, the light is not made or the plugins fail; a bad version reports error 0x80000004.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00257658 {
PS2X_DECOMP(0x257658, StreamReadLight257658, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0);
    const uint32_t body = frame.at(0), length = frame.at(0x30), version = frame.at(0x34);

    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 1u, length, version}) == 0)
        return ret(ctx, 0);
    if (g.ld32(version) - 0x35000u >= 0x2003u)
    {
        const uint32_t error = frame.at(0x20);
        g.st32(error, 2);
        setReg64(ctx, 5, 0);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000004u}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    setReg(ctx, 2, 0xFFFCB000u);
    setReg(ctx, 3, 1);
    call(rdram, ctx, runtime, 0x3124F4u, {body, 0u, 0x18u});
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, body, g.ld32(length)}) != g.ld32(length))
        return ret(ctx, 0);
    const uint32_t light = call(rdram, ctx, runtime, 0x257830u, {g.ld8(body + 0x16u)});
    if (light == 0)
        return ret(ctx, 0);
    for (uint32_t o = 0; o < 0x10u; o += 4)
        g.st32(light + 0x14u + o, g.ld32(body + o));
    if (g.ld32(version) > 0x302FFu)
        g.st32(light + 0x28u, g.ld32(body + 0x10u));
    else
    {
        const float v = g.ldf(body + 0x10u);
        g.stf(light + 0x28u, neg_s(sqrt_s(div_s(1.0f, add_s(mul_s(v, v), 1.0f)))));
    }
    const float r = g.ldf(light + 0x18u);
    float last = g.ldf(light + 0x1Cu);
    bool grey = false;
    if (eq_s(r, last))
    {
        last = g.ldf(light + 0x20u);
        grey = eq_s(r, last);
    }
    g.st8(light + 3u, grey ? 1 : 0);
    g.st8(light + 2u, g.ld8(body + 0x14u));
    ctx->f[0] = last;
    ctx->f[1] = r;
    setReg(ctx, 2, g.ld8(body + 0x14u));
    setReg(ctx, 3, 0x302FFu < g.ld32(version) ? 1 : 0);
    const uint32_t ok = call(rdram, ctx, runtime, 0x24DC20u, {0x5C1228u, stream, light});
    return ret(ctx, ok ? light : 0);
}
} // namespace fn_00257658

// ===== 0x2577D0 RpLightDestroy (was 002577d0_RpLightDestroy.cpp) =====
// 0x2577D0 RpLightDestroy(light) (RenderWare): runs the light plugins' destructors (0x24E5F8 with the light plugin
// registry 0x5C1228), releases its frame (0x22B618), and gives it back to the light free list (in the light module's
// globals, offset at 0x6B3FC0) with RwFreeListFree. Returns 1 (TRUE).
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002577d0 {
PS2X_DECOMP(0x2577D0, RpLightDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t light = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x24E5F8u, {0x5C1228u, light});
    call(rdram, ctx, runtime, 0x22B618u, {light});
    const uint32_t moduleGlobals = g.ld32(0x6B3FC0u) + rw_engine::kGlobals;
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 2, freeListFree);
    call(rdram, ctx, runtime, freeListFree, {g.ld32(moduleGlobals), light, moduleGlobals});
    ret(ctx, 1);
}
} // namespace fn_002577d0

// ===== 0x257830 LightCreate257830 (was 00257830_LightCreate257830.cpp) =====
// 0x257830 LightCreate(type) (RenderWare RpLightCreate): takes a light from the free list at the engine globals
// offset *0x6B3FC0 (RwFreeListAlloc, hint 0x30012). Object type 3 with subtype = type, sync callback 0x2570E0,
// colour (1,1,1,1) at +0x18, radius and cone 0, two empty lists at +0x2C/+0x34, +0x3C = engine frame counter
// (+0xA halfword) - 1; then announces it (0x24E560(0x5C1228, light, ...)). Returns the light, or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00257830 {
PS2X_DECOMP(0x257830, LightCreate257830, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t type = arg(ctx, 0);
    const uint32_t freeList = g.ld32(g.ld32(0x6B3FC0u) + rw_engine::kGlobals);
    const uint32_t light = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc),
                                {freeList, 0x30012u});
    if (light == 0)
        return ret(ctx, 0);
    ctx->f[0] = 1.0f;
    const uint32_t list = light + 0x2Cu;
    g.st8(light + 2u, 0);
    g.st8(light + 1u, static_cast<uint8_t>(type));
    g.st32(light + 0x10u, 0x2570E0u);
    g.stf(light + 0x24u, 1.0f);
    g.st8(light + 3u, 1);
    g.st32(light + 0x30u, list);
    g.st8(light, 3);
    g.st32(light + 4u, 0);
    g.st32(light + 0x14u, 0);
    g.st32(light + 0x28u, 0);
    g.stf(light + 0x18u, 1.0f);
    g.stf(light + 0x1Cu, 1.0f);
    g.stf(light + 0x20u, 1.0f);
    g.st32(light + 0x2Cu, list);
    g.st32(light + 0x38u, 0);
    g.st32(light + 0x34u, 0);
    const uint32_t frame = g.ld16(rw_engine::kGlobals + 0xAu) - 1u;
    g.st8(light + 2u, 3);
    g.st16(light + 0x3Cu, static_cast<uint16_t>(frame));
    setReg(ctx, 2, frame);
    call(rdram, ctx, runtime, 0x24E560u, {0x5C1228u, light, list, 3});
    return ret(ctx, light);
}
} // namespace fn_00257830

// ===== 0x257918 DestroyCurrentSlot6B3FC0 (was 00257918_DestroyCurrentSlot6B3FC0.cpp) =====
// 0x257918 DestroyCurrentSlot6B3FC0(x): for the object in the engine-globals word at the offset in 0x6B3FC0: calls
// 0x24C840(object, 0x2570C0 callback, 0) on it, frees it (0x24C418), decrements the counter at 0x6B3FC4 and clears
// the word. Returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00257918 {
PS2X_DECOMP(0x257918, DestroyCurrentSlot6B3FC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t x = reg64(ctx, 4);
    setReg(ctx, 2, g.ld32(0x6B3FC0u) + rw_engine::kGlobals);
    call(rdram, ctx, runtime, 0x24C840u, {g.ld32(g.ld32(0x6B3FC0u) + rw_engine::kGlobals), 0x2570C0u, 0});
    setReg(ctx, 3, g.ld32(0x6B3FC0u) + rw_engine::kGlobals);
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(g.ld32(0x6B3FC0u) + rw_engine::kGlobals)});
    const uint32_t count = g.ld32(0x6B3FC4u) - 1;
    const uint32_t slot = g.ld32(0x6B3FC0u) + rw_engine::kGlobals;
    g.st32(0x6B3FC4u, count);
    g.st32(slot, 0);
    setReg(ctx, 4, count);
    setReg(ctx, 3, slot);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00257918

// ===== 0x2579B0 OpenFreeListModule2579B0 (was 002579b0_OpenFreeListModule2579B0.cpp) =====
// 0x2579B0 OpenFreeListModule2579B0(instance, offset): a module open callback: keeps offset at 0x6B3FC0 and makes the
// module's free list (RwFreeListCreateAndPreallocateSpace 0x24C338(the size at 0x5C1228, the words at gp-0x7A2C,
// 0x10, gp-0x7A28, 0x7042E8, 0x40012)) into the module's word at 0x730FC8 + offset. Without one it returns 0; with
// it the open count at 0x6B3FC4 grows and instance (all of a0) is returned.
// 0x20-byte frame: ra +0, s0 +0x10. Reached only through a pointer; its funcs2 entry 0x2579A8 starts with two dead
// instructions of the function before.
#include "ps2x_decomp.h"
namespace fn_002579b0 {
PS2X_DECOMP(0x2579B0, OpenFreeListModule2579B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t instance = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    g.st32(0x6B3FC0u, reg(ctx, 5));
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x10u, s0[0]);
    g.st64(sp + 0x18u, s0[1]);
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 16, instance);
    setReg(ctx, 4, g.ld32(0x5C1228u));
    setReg(ctx, 5, g.ld32(gp - 0x7A2Cu));
    setReg(ctx, 6, 0x10);
    setReg(ctx, 7, g.ld32(gp - 0x7A28u));
    setReg(ctx, 8, 0x7042E8u);
    setReg(ctx, 9, 0x40012u);
    call(rdram, ctx, runtime, 0x24C338u);
    const uint32_t list = reg(ctx, 2);
    g.st32(g.ld32(0x6B3FC0u) + 0x730FC8u, list);
    if (list == 0)
        setReg(ctx, 2, 0);
    else
    {
        g.st32(0x6B3FC4u, g.ld32(0x6B3FC4u) + 1u);
        setReg64(ctx, 2, instance);
    }
    s0[0] = g.ld64(sp + 0x10u);
    s0[1] = g.ld64(sp + 0x18u);
    std::memcpy(&ctx->r[16], s0, sizeof s0);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_002579b0

// ===== 0x257A40 ReadGlobals6B3FD0 (was 00257a40_ReadGlobals6B3FD0.cpp) =====
// 0x257A40 ReadGlobals6B3FD0(stream, size): reads one word from the stream into 0x6B3FD0 (0x249EF8 read(stream, buffer, 4)); when size
// is 8, also reads a second word into 0x6B3FD4. Returns stream, or NULL if a read failed.
#include "ps2x_decomp.h"
namespace fn_00257a40 {
PS2X_DECOMP(0x257A40, ReadGlobals6B3FD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x30);
    const uint64_t stream = reg64(ctx, 4), size = reg64(ctx, 5);
    if (call(rdram, ctx, runtime, 0x249EF8u, {static_cast<uint32_t>(stream), 0x6B3FD0u, 4}) == 0)
        return ret(ctx, 0);
    if (size != 8)
    {
        setReg64(ctx, 2, stream);
        ctx->pc = reg(ctx, 31);
        return;
    }
    if (call(rdram, ctx, runtime, 0x249EF8u, {static_cast<uint32_t>(stream), 0x6B3FD4u, 4}) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 2, stream);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00257a40

// ===== 0x257AB8 WriteBounds257AB8 (was 00257ab8_WriteBounds257AB8.cpp) =====
// 0x257AB8 WriteBounds257AB8(stream, unused, obj): writes the two 4-byte words at +0x2C and +0x30 of the object at obj+0x8
// with 0x249E08(stream, word, 4); returns stream when both worked, else NULL.
#include "ps2x_decomp.h"
namespace fn_00257ab8 {
PS2X_DECOMP(0x257AB8, WriteBounds257AB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), obj = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x249E08u, {stream, g.ld32(obj + 0x8u) + 0x2Cu, 4});
    const bool first = reg64(ctx, 2) != 0;
    setReg(ctx, 4, stream);
    if (!first)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x249E08u, {stream, g.ld32(obj + 0x8u) + 0x30u, 4});
    return ret(ctx, reg64(ctx, 2) != 0 ? stream : 0u);
}
} // namespace fn_00257ab8

// ===== 0x257B20 HasData08 (was 00257b20_HasData08.cpp) =====
// 0x257B20 HasData08(obj): 8 when obj+0x8 is set and its +0x2C is not 0, else 0.
#include "ps2x_decomp.h"
namespace fn_00257b20 {
PS2X_DECOMP(0x257B20, HasData08, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0x8u);
    setReg(ctx, 2, p);
    if (p == 0)
        return ret(ctx, 0);
    const uint32_t v = g.ld32(p + 0x2Cu);
    setReg(ctx, 3, v);
    ret(ctx, v != 0 ? 8u : 0u);
}
} // namespace fn_00257b20

// ===== 0x257B48 SetGpPair7A24 (was 00257b48_SetGpPair7A24.cpp) =====
// 0x257B48 SetGpPair7A24(a, b): stores a at gp-0x7A24 and b at gp-0x7A20. v0 is left as it came in.
#include "ps2x_decomp.h"
namespace fn_00257b48 {
PS2X_DECOMP(0x257B48, SetGpPair7A24, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(reg(ctx, 28) - 0x7A24u, reg(ctx, 4));
    g.st32(reg(ctx, 28) - 0x7A20u, reg(ctx, 5));
    retVoid(ctx);
}
} // namespace fn_00257b48

// ===== 0x257B58 CreateCurrentSlot6B3FC8 (was 00257b58_CreateCurrentSlot6B3FC8.cpp) =====
// 0x257B58 CreateCurrentSlot6B3FC8(x, offset): stores offset at 0x6B3FC8, creates a free list with 0x24C338(the word
// at 0x5C1240, gp-0x7A24, 4, gp-0x7A20, 0x704310, 0x40007) into the engine-globals word at that offset and, if it
// worked, counts it at 0x6B3FCC. Returns x, or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00257b58 {
PS2X_DECOMP(0x257B58, CreateCurrentSlot6B3FC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t x = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    g.st32(0x6B3FC8u, arg(ctx, 1));
    setReg(ctx, 2, 0x5C0000);
    const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                               {g.ld32(0x5C1240u), g.ld32(gp - 0x7A24u), 4, g.ld32(gp - 0x7A20u), 0x704310u, 0x40007u});
    const uint64_t ok = reg64(ctx, 2);
    const uint32_t slot = g.ld32(0x6B3FC8u) + rw_engine::kGlobals;
    setReg(ctx, 4, slot);
    setReg(ctx, 3, rw_engine::kGlobals);
    g.st32(slot, list);
    if (ok == 0)
        return ret(ctx, 0);
    const uint32_t count = g.ld32(0x6B3FCCu) + 1;
    g.st32(0x6B3FCCu, count);
    setReg(ctx, 3, count);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00257b58

// ===== 0x257BE8 ReleaseCurrentSlot6B3FC8 (was 00257be8_ReleaseCurrentSlot6B3FC8.cpp) =====
// 0x257BE8 ReleaseCurrentSlot6B3FC8(x): if the engine-globals word at the offset in 0x6B3FC8 is set, frees it
// (0x24C418) and clears it; then decrements the counter at 0x6B3FCC. Returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00257be8 {
PS2X_DECOMP(0x257BE8, ReleaseCurrentSlot6B3FC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t x = reg64(ctx, 4);
    const uint32_t slot = g.ld32(0x6B3FC8u) + rw_engine::kGlobals;
    const uint32_t obj = g.ld32(slot);
    if (obj != 0)
    {
        call(rdram, ctx, runtime, 0x24C418u, {obj});
        g.st32(g.ld32(0x6B3FC8u) + rw_engine::kGlobals, 0);
    }
    g.st32(0x6B3FCCu, g.ld32(0x6B3FCCu) - 1);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00257be8
