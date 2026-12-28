// Hand-written game functions 0x276EC0 to 0x280D88 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x276EC0 WorldForAllSectorsInSphere
//   0x277170 WorldForAllAtomicsOnLine
//   0x2776B8 WorldForAllAtomicsInBox
//   0x277978 WorldForAllAtomicsInSphere
//   0x277D58 CollisionWorldForAllLineIntersections
//   0x2787D0 CollisionWorldForAllLineHits
//   0x278F88 CollisionWorldForAllSphereHits
//   0x279968 GeometryForAllLineIntersections
//   0x279DF8 GeometryForAllLineHits
//   0x27A030 CollisionGeometryForAllLineIntersections
//   0x27AB90 CollisionGeometryForAllLineHits
//   0x27B1F0 CollisionGeometryForAllSphereHits
//   0x27BB90 GeometryForAllLineIntersectionsMorphed
//   0x27C1E0 GeometryForAllSphereHits
//   0x27C500 WorldForAllSectorIntersections
//   0x27C858 CollisionTestShape
//   0x27CAE0 DispatchByKind27CAE0
//   0x27CC20 DispatchByKind27CC20
//   0x27CD40 DispatchByKind27CD40
//   0x27CE68 StreamWriteSplineHeader27CE68
//   0x27D008 CollisionDataStreamReadOld
//   0x27D2B8 CollisionTreeStreamRead
//   0x27D6B0 RwFreeWrapper27D6B0
//   0x27D6D8 RecordSize
//   0x27D720 RecordListsStreamRead
//   0x27DB08 FreeEntryTable
//   0x27DBF0 MorphGeometryStreamRead
//   0x27DF50 PluginArray40StreamWrite
//   0x27E180 GeometryPlugin122Attach
//   0x27E1F0 CreateVertexArrays27E1F0
//   0x27E2E8 DestroyPluginEntryArray
//   0x27E380 ClearPluginEntry
//   0x27E428 GetPluginObjectFirstWord
//   0x27E460 ClearPluginWord7810
//   0x27E478 ReleasePlugin7810
//   0x27E4D0 ReturnSelf_27E4D0
//   0x27E4D8 VertexArraysStreamSize27E4D8
//   0x27E608 MorphApplyDeltaTargets
//   0x27EBF0 SetMorphTargetSource
//   0x27EE88 AddMorphTime
//   0x27F038 AtomicPlugin122Attach
//   0x27F0A8 SetHandler48
//   0x27F0D0 TakePendingAndUpdate
//   0x27F108 GetOrCreatePluginArray
//   0x27F1C0 SetPluginPair
//   0x27F1F0 ClearPluginWords7804
//   0x27F210 FreePluginBuffers7804
//   0x27F280 CopyPluginArray27F280
//   0x27F3A0 Check27E428Then27F0A8
//   0x27F3E0 TakePendingAndUpdateWith1
//   0x27F400 RegisterAndStart122
//   0x27F458 AddRef77F4
//   0x27F498 ReleaseRef77F4
//   0x27F4D8 Return1_27F4D8
//   0x27F4E0 Return1_27F4E0
//   0x27F4E8 SetupAtomicPipelines
//   0x27F548 SetField08ReturnSelf
//   0x27F558 MatFXMaterialReleaseEffects
//   0x27F640 MatFXMaterialCopy
//   0x27F8D8 MatFXMaterialStreamWrite
//   0x27FB70 MatFXMaterialStreamRead
//   0x280040 SamplingRecordStreamSize
//   0x280150 CreateMaskedTexture
//   0x2805C0 AttachPlugins2805C0
//   0x2806F0 SetTextureFilterMode
//   0x280858 MatFXSetBumpMapTexture
//   0x280AB8 EnsurePipelineSelected
//   0x280B18 InitPluginFlag77E0
//   0x280B80 GetPluginField80
//   0x280BA0 SetState1SlotWord0
//   0x280BF0 SetState1SlotNegFloatC
//   0x280C48 FindState1Slot
//   0x280C90 GetState1SlotNegFloatC
//   0x280CE0 SetType2ChannelTexture
//   0x280D88 SetState2SlotWord0

// ===== 0x276EC0 WorldForAllSectorsInSphere (was 00276ec0_WorldForAllSectorsInSphere.cpp) =====
// 0x276EC0 WorldForAllSectorsInSphere(world, sphere, context, callback, data): calls callback(context, sector,
// data) for every world sector whose box comes within the sphere {centre +0, radius +0xC}. The sphere's box (max
// = centre + r at +0x20, min = centre - r at +0x2C on the stack) is pushed down the sector tree from world[0x1C]
// with a stack of up to 64 sectors (+0x38 on, top pointer kept in memory at +0x13C): a plane node {type +0 (0 /
// 4 / 8: the axis offset, negative for a leaf sector), left +8, right +0xC, right value +0x10, left value +0x14}
// goes left when the box max lies below the left value, right when the box min lies above the right value, else
// both (left pushed on top). A leaf's distance from the centre to its box (+0x54 low corner, +0x48 high corner) is
// compared, squared, with r squared; a callback returning 0 stops. Returns 0.
// PS2RECOMP-QUIRK: box and distance in add.s / sub.s / mul.s / c.lt.s / c.le.s (f0-f6 as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00276ec0 {
PS2X_DECOMP(0x276EC0, WorldForAllSectorsInSphere, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x1A0);
    const uint32_t world = arg(ctx, 0), sphere = arg(ctx, 1), context = arg(ctx, 2), callback = arg(ctx, 3);
    const uint32_t data = arg(ctx, 4);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x190, 16}, {0x180, 17}, {0x170, 18}, {0x160, 19}, {0x150, 20}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x140, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x140, 31, false);
        return ret(ctx, value);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6];
    setReg(ctx, 16, sphere);
    setReg(ctx, 17, data);
    setReg(ctx, 18, callback);
    setReg(ctx, 19, context);

    // the sphere's box
    const uint32_t box = stackFrame.at(0), max = stackFrame.at(0x20), min = stackFrame.at(0x2C);
    for (uint32_t b = 0; b < 0xCu; ++b)
        g.st8(box + b, g.ld8(sphere + b));
    for (uint32_t b = 0; b < 0xCu; ++b)
        g.st8(box + 0xCu + b, g.ld8(box + b));
    f0 = ldf(sphere + 0xCu);
    f3 = sub_s(ldf(box + 0xCu), f0);
    f5 = sub_s(ldf(box + 0x10u), f0);
    f6 = sub_s(ldf(box + 0x14u), f0);
    f4 = add_s(ldf(box), f0);
    f2 = add_s(ldf(box + 4u), f0);
    f1 = add_s(ldf(box + 8u), f0);
    stf(box + 0xCu, f3);
    stf(box + 0x10u, f5);
    stf(box + 0x14u, f6);
    stf(box, f4);
    stf(box + 4u, f2);
    stf(box + 8u, f1);
    for (uint32_t b = 0; b < 0x18u; ++b)
        g.st8(max + b, g.ld8(box + b));

    const uint32_t bottom = stackFrame.at(0x38), topAt = stackFrame.at(0x13C);
    setReg(ctx, 20, bottom);
    g.st32(topAt, bottom + 4u);
    g.st32(bottom, g.ld32(world + 0x1Cu));
    bool planeSeen = false; // a3 holds the box max once a plane node has been looked at
    uint32_t top = bottom + 4u;
    for (;;)
    {
        top -= 4u; // pop
        g.st32(topAt, top);
        while (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(topAt)))) >= 0)
        {
            planeSeen = true;
            const uint32_t slot = g.ld32(topAt), node = g.ld32(slot), axis = g.ld32(node);
            f1 = ldf(node + 0x14u);
            f0 = ldf(max + axis);
            if (lt_s(f0, f1))
            {
                g.st32(slot, g.ld32(node + 8u));
                continue;
            }
            f1 = ldf(node + 0x10u);
            f0 = ldf(min + axis);
            g.st32(slot, g.ld32(node + 0xCu));
            if (le_s(f0, f1))
            {
                const uint32_t left = g.ld32(node + 8u);
                g.st32(topAt, slot + 4u);
                g.st32(slot + 4u, left);
            }
        }
        const uint32_t sector = g.ld32(g.ld32(topAt));
        // the centre's distance to the sector's box, squared
        auto axisDistance = [&](uint32_t c, uint32_t low, uint32_t high, float &scratch) {
            const float centre = ldf(sphere + c);
            f0 = ldf(sector + low);
            if (lt_s(centre, f0))
                return sub_s(f0, centre);
            scratch = ldf(sector + high);
            f0 = 0.0f;
            if (lt_s(scratch, centre))
                f0 = sub_s(centre, scratch);
            return f0;
        };
        f2 = ldf(sphere);
        f0 = axisDistance(0, 0x54u, 0x48u, f1);
        f4 = mul_s(f0, f0);
        f3 = ldf(sphere + 4u);
        f0 = axisDistance(4, 0x58u, 0x4Cu, f2);
        f2 = ldf(sphere + 8u);
        f0 = mul_s(f0, f0);
        f1 = ldf(sector + 0x5Cu);
        f3 = add_s(f4, f0);
        if (lt_s(f2, f1))
            f0 = sub_s(f1, f2);
        else
        {
            f1 = ldf(sector + 0x50u);
            f0 = 0.0f;
            if (lt_s(f1, f2))
                f0 = sub_s(f2, f1);
        }
        f1 = mul_s(f0, f0);
        f0 = ldf(sphere + 0xCu);
        f1 = add_s(f3, f1);
        f0 = mul_s(f0, f0);
        if (le_s(f1, f0))
        {
            if (planeSeen)
                setReg(ctx, 7, max);
            if (call(rdram, ctx, runtime, callback, {context, sector, data}) == 0)
                return finish(0);
        }
        top = g.ld32(topAt);
        if (!(bottom < top))
            return finish(0);
    }
}
} // namespace fn_00276ec0

// ===== 0x277170 WorldForAllAtomicsOnLine (was 00277170_WorldForAllAtomicsOnLine.cpp) =====
// 0x277170 WorldForAllAtomicsOnLine(world, line, callback, data): calls callback(line, sector, atomic, data) once for
// every atomic whose bounding sphere (0x254CF0) the line {start +0, end +0xC} passes through, with f12 = the line
// parameter of the point nearest the centre. The sectors come from the same walk as 0x276B70 (a stack of {node, from,
// to} entries from +0x40, top pointer kept in memory at +0x34C; start / direction / reciprocal / tolerance at +0x10 /
// +0x1C / +0x28 / +0x34, the tolerance scale at gp-0x7FEC); the direction d = end - start is also at +0, |d|^2 in f20.
// A sector's atomics are a ring of links {next +0, atomic +8} from sector + 0x38 (current / head kept at +0x350 /
// +0x354); an atomic is skipped when it is 0, already marked with this search's number (counter at
// RwEngineInstance(gp-0x7834) + 0x730FC8, bumped on entry; mark at the plugin offset gp-0x7830) or its collision flag
// (byte +2 bit 0) is clear. With c = centre - start (+0x360) and k = c . d, the line hits when r^2 |d|^2 - |c |d|^2 - d
// k|^2 . c (the perpendicular part, +0x370) is 0 or more and, for k below 0, k^2 is within it, for k above |d|^2,
// (k - |d|^2)^2 is. A callback returning 0 stops. Returns 0.
// PS2RECOMP-QUIRK: sub.s / mul.s / add.s / div.s / abs.s / max.s / neg.s / c.lt.s / c.le.s / c.eq.s as in the game
// (f0-f12, f20).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00277170 {
PS2X_DECOMP(0x277170, WorldForAllAtomicsOnLine, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x410);
    const uint32_t world = arg(ctx, 0), line = arg(ctx, 1), callback = arg(ctx, 2), data = arg(ctx, 3);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x3E0, 17}, {0x3B0, 20}, {0x3A0, 21}, {0x3F0, 16},
                                                             {0x3D0, 18}, {0x3C0, 19}, {0x390, 22}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x380, 31, false);
    stf(stackFrame.at(0x400), ctx->f[20]);
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x380, 31, false);
        ctx->f[20] = ldf(stackFrame.at(0x400));
        return ret(ctx, 0);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7], &f8 = ctx->f[8], &f9 = ctx->f[9], &f10 = ctx->f[10];
    float &f20 = ctx->f[20];
    setReg(ctx, 17, line);
    setReg(ctx, 20, data);
    setReg(ctx, 21, callback);

    const uint32_t delta = stackFrame.at(0), start = stackFrame.at(0x10), direction = stackFrame.at(0x1C);
    const uint32_t inverse = stackFrame.at(0x28), tolerance = stackFrame.at(0x34);
    f5 = sub_s(ldf(line + 0xCu), f0 = ldf(line));
    f3 = sub_s(ldf(line + 0x10u), f2 = ldf(line + 4u));
    f1 = sub_s(ldf(line + 0x14u), f0 = ldf(line + 8u));
    stf(delta, f5);
    stf(delta + 4u, f3);
    stf(delta + 8u, f1);
    f0 = mul_s(f5, f5);
    f2 = mul_s(f3, f3);
    f4 = mul_s(f1, f1);
    // this search's number
    const uint32_t counter = g.ld32(reg(ctx, 28) - 0x7834u) + 0x730FC8u;
    const uint32_t search = g.ld32(counter) + 1u;
    f0 = add_s(f0, f2);
    setReg(ctx, 19, search);
    g.st32(counter, search);
    f20 = add_s(f0, f4);
    for (uint32_t b = 0; b < 0xCu; ++b)
        g.st8(start + b, g.ld8(line + b));
    stf(direction, f5);
    stf(direction + 4u, f3);
    stf(direction + 8u, f1);
    f0 = 0.0f;
    if (!eq_s(f5, f0))
        f0 = div_s(1.0f, f5);
    f1 = ldf(direction + 4u);
    f2 = 0.0f;
    stf(inverse, f0);
    f0 = eq_s(f1, f2) ? f2 : div_s(1.0f, f1);
    f1 = ldf(direction + 8u);
    stf(inverse + 4u, f0);
    f6 = eq_s(f1, f2) ? f2 : div_s(1.0f, f1);
    f0 = abs_s(ldf(line + 0xCu));
    f3 = abs_s(ldf(line));
    f5 = abs_s(ldf(line + 0x10u));
    f2 = abs_s(ldf(line + 4u));
    f4 = abs_s(ldf(line + 0x14u));
    f1 = abs_s(ldf(line + 8u));
    stf(inverse + 8u, f6);
    f3 = max_s(f3, f0);
    f2 = max_s(f2, f5);
    f1 = max_s(f1, f4);
    f0 = ldf(reg(ctx, 28) - 0x7FECu);
    f1 = mul_s(f1, f0);
    f3 = mul_s(f3, f0);
    f2 = mul_s(f2, f0);
    stf(tolerance + 8u, f1);
    stf(tolerance, f3);
    stf(tolerance + 4u, f2);

    const uint32_t bottom = stackFrame.at(0x40), topAt = stackFrame.at(0x34C);
    const uint32_t currentAt = stackFrame.at(0x350), headAt = stackFrame.at(0x354);
    const uint32_t centre = stackFrame.at(0x360), perpendicular = stackFrame.at(0x370);
    g.st32(bottom, g.ld32(world + 0x1Cu));
    f0 = 1.0f;
    stf(bottom + 8u, f0);
    g.st32(bottom + 4u, 0);
    setReg(ctx, 22, bottom);
    g.st32(topAt, bottom + 0xCu);
    while (bottom < g.ld32(topAt))
    {
        g.st32(topAt, g.ld32(topAt) - 0xCu); // pop
        if (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(topAt)))) >= 0)
        {
            f7 = 0.0f;
            setReg(ctx, 11, direction); // t3 / t2 / t1 / t0: the per-axis tables, left for the callback
            setReg(ctx, 10, start);
            setReg(ctx, 9, tolerance);
            setReg(ctx, 8, inverse);
            do
            {
                const uint32_t entry = g.ld32(topAt), node = g.ld32(entry), axis = g.ld32(node);
                f0 = ldf(direction + axis);
                f3 = mul_s(ldf(entry + 8u), f0);
                f5 = ldf(start + axis);
                f4 = mul_s(ldf(entry + 4u), f0);
                f2 = ldf(tolerance + axis);
                const bool forward = lt_s(f7, f0);
                f1 = sub_s(ldf(node + 0x14u), f2); // left value - tolerance
                f0 = ldf(node + 0x10u);
                f3 = add_s(f5, f3);                 // the piece's end on this axis
                f2 = add_s(f0, f2);                 // right value + tolerance
                f5 = add_s(f5, f4);                 // the piece's start
                const uint32_t left = g.ld32(node + 8u), right = g.ld32(node + 0xCu);
                const uint32_t pushed = entry + 0xCu;
                if (forward)
                {
                    if (lt_s(f3, f1))
                        g.st32(entry, left);
                    else if (lt_s(f2, f5))
                        g.st32(entry, right);
                    else
                    {
                        f0 = ldf(entry + 4u);
                        f6 = ldf(inverse + axis);
                        const bool cut = lt_s(f2, f3);
                        f4 = ldf(entry + 8u);
                        g.st32(pushed, left);
                        stf(pushed + 4u, f0);
                        g.st32(topAt, pushed);
                        stf(pushed + 8u, f4);
                        if (cut)
                        {
                            f0 = add_s(f4, mul_s(f6, sub_s(f2, f3)));
                            stf(pushed + 8u, f0);
                        }
                        g.st32(entry, right);
                        if (lt_s(f5, f1))
                        {
                            f0 = mul_s(f6, sub_s(f1, f5));
                            f1 = add_s(ldf(entry + 4u), f0);
                            stf(entry + 4u, f1);
                        }
                    }
                }
                else
                {
                    if (lt_s(f2, f3))
                        g.st32(entry, right);
                    else if (lt_s(f5, f1))
                        g.st32(entry, left);
                    else
                    {
                        f0 = ldf(entry + 4u);
                        f6 = ldf(inverse + axis);
                        const bool cut = lt_s(f3, f1);
                        f4 = ldf(entry + 8u);
                        g.st32(pushed, right);
                        stf(pushed + 4u, f0);
                        g.st32(topAt, pushed);
                        stf(pushed + 8u, f4);
                        if (cut)
                        {
                            f0 = add_s(f4, mul_s(f6, sub_s(f1, f3)));
                            stf(pushed + 8u, f0);
                        }
                        g.st32(entry, left);
                        if (lt_s(f2, f5))
                        {
                            f0 = mul_s(f6, sub_s(f2, f5));
                            f1 = add_s(ldf(entry + 4u), f0);
                            stf(entry + 4u, f1);
                        }
                    }
                }
            } while (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(topAt)))) >= 0);
        }
        const uint32_t sector = g.ld32(g.ld32(topAt));
        setReg(ctx, 18, sector);
        g.st32(headAt, sector + 0x38u);
        g.st32(currentAt, g.ld32(sector + 0x38u));
        if (g.ld32(currentAt) == g.ld32(headAt))
            continue;
        do
        {
            const uint32_t link = g.ld32(currentAt);
            const uint32_t atomic = g.ld32(link + 8u);
            g.st32(currentAt, g.ld32(link));
            setReg(ctx, 16, atomic);
            if (atomic == 0)
                continue;
            const uint32_t mark = atomic + g.ld32(reg(ctx, 28) - 0x7830u);
            if (g.ld32(mark) == search || (g.ld8(atomic + 2u) & 1u) == 0)
                continue;
            g.st32(mark, search);
            const uint32_t sphere = call(rdram, ctx, runtime, 0x254CF0u, {atomic});
            f9 = sub_s(ldf(sphere), f0 = ldf(line));
            f1 = ldf(line + 4u);
            f2 = ldf(line + 8u);
            stf(centre, f9);
            f6 = sub_s(ldf(sphere + 4u), f1);
            stf(centre + 4u, f6);
            f5 = sub_s(ldf(sphere + 8u), f2);
            stf(centre + 8u, f5);
            f7 = ldf(delta);
            f8 = ldf(delta + 4u);
            f0 = mul_s(f9, f7);
            f4 = ldf(delta + 8u);
            f1 = mul_s(f6, f8);
            f2 = mul_s(f5, f4);
            f0 = add_s(f0, f1);
            f10 = add_s(f0, f2); // k = c . d
            f1 = mul_s(f9, f20);
            f2 = mul_s(f6, f20);
            f3 = mul_s(f5, f20);
            f0 = neg_s(f10);
            f4 = mul_s(f4, f0);
            f7 = mul_s(f7, f0);
            f8 = mul_s(f8, f0);
            f3 = add_s(f3, f4);
            f1 = add_s(f1, f7);
            f2 = add_s(f2, f8);
            stf(perpendicular + 8u, f3);
            stf(perpendicular, f1);
            stf(perpendicular + 4u, f2);
            f1 = mul_s(f1, f9);
            f4 = 0.0f;
            f2 = mul_s(f2, f6);
            f0 = ldf(sphere + 0xCu);
            f3 = mul_s(f3, f5);
            f0 = mul_s(f0, f0);
            f1 = add_s(f1, f2);
            f0 = mul_s(f0, f20);
            f1 = add_s(f1, f3);
            f1 = sub_s(f0, f1);
            ctx->f[12] = f10;
            bool hit = false;
            if (le_s(f4, f1))
            {
                if (lt_s(f10, f4))
                {
                    f0 = mul_s(f10, f10);
                    hit = le_s(f0, f1);
                }
                else if (lt_s(f20, f10))
                {
                    f0 = sub_s(f10, f20);
                    f0 = mul_s(f0, f0);
                    hit = le_s(f0, f1);
                }
                else
                    hit = true;
            }
            if (!hit)
                continue;
            ctx->f[12] = div_s(ctx->f[12], f20);
            if (call(rdram, ctx, runtime, callback, {line, sector, atomic, data}) == 0)
                return finish();
        } while (g.ld32(currentAt) != g.ld32(headAt));
    }
    return finish();
}
} // namespace fn_00277170

// ===== 0x2776B8 WorldForAllAtomicsInBox (was 002776b8_WorldForAllAtomicsInBox.cpp) =====
// 0x2776B8 WorldForAllAtomicsInBox(world, box, callback, data): calls callback(box, sector, atomic, data) (f12 = 0)
// once for every atomic, in the world sectors the box {max +0, min +0xC} reaches, whose bounding sphere
// (0x254CF0, {centre +0, radius +0xC}) comes within the box. The box is copied to the stack and pushed down the
// sector tree from world[0x1C] with a stack of sectors (+0x18 on, top pointer kept in memory at +0x11C): a plane
// node {axis offset +0 (negative for a leaf sector), left +8, right +0xC, right value +0x10, left value +0x14} goes
// left when the box max lies below the left value, right when the box min lies above the right value, else both.
// A sector's atomics are a ring of links {next +0, atomic +8} from sector + 0x38 (current / head kept at +0x120 /
// +0x124); an atomic is skipped when it is 0, its collision flag (byte +2 bit 0) is clear, or its mark (at the
// plugin offset gp-0x7830) already holds this search's number (a counter at RwEngineInstance(gp-0x7834) + 0x730FC8,
// bumped on entry). A callback returning 0 stops. Returns 0.
// PS2RECOMP-QUIRK: the box distance in sub.s / mul.s / add.s / c.lt.s / c.le.s (f0-f4 as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_002776b8 {
PS2X_DECOMP(0x2776B8, WorldForAllAtomicsInBox, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x1B0);
    const uint32_t world = arg(ctx, 0), box = arg(ctx, 1), callback = arg(ctx, 2), data = arg(ctx, 3);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x190, 17}, {0x170, 19}, {0x160, 20}, {0x150, 21},
                                                             {0x1A0, 16}, {0x180, 18}, {0x140, 22}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x130, 31, false);
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x130, 31, false);
        return ret(ctx, 0);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4];

    // this search's number
    const uint32_t counter = g.ld32(reg(ctx, 28) - 0x7834u) + 0x730FC8u;
    const uint32_t search = g.ld32(counter) + 1u;
    g.st32(counter, search);
    setReg(ctx, 17, box);
    setReg(ctx, 19, search);
    setReg(ctx, 20, data);
    setReg(ctx, 21, callback);

    const uint32_t copy = stackFrame.at(0), bottom = stackFrame.at(0x18), topAt = stackFrame.at(0x11C);
    const uint32_t currentAt = stackFrame.at(0x120), headAt = stackFrame.at(0x124);
    for (uint32_t b = 0; b < 0x18u; ++b)
        g.st8(copy + b, g.ld8(box + b));
    g.st32(topAt, bottom + 4u);
    setReg(ctx, 22, bottom);
    g.st32(bottom, g.ld32(world + 0x1Cu));
    while (bottom < g.ld32(topAt))
    {
        g.st32(topAt, g.ld32(topAt) - 4u); // pop
        while (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(topAt)))) >= 0)
        {
            const uint32_t slot = g.ld32(topAt), node = g.ld32(slot), axis = g.ld32(node);
            f1 = ldf(node + 0x14u);
            f0 = ldf(copy + axis);
            if (lt_s(f0, f1))
            {
                g.st32(slot, g.ld32(node + 8u));
                continue;
            }
            f0 = ldf(copy + axis + 0xCu);
            f1 = ldf(node + 0x10u);
            g.st32(slot, g.ld32(node + 0xCu));
            if (le_s(f0, f1))
            {
                g.st32(topAt, slot + 4u);
                g.st32(slot + 4u, g.ld32(node + 8u));
            }
        }
        const uint32_t sector = g.ld32(g.ld32(topAt));
        setReg(ctx, 18, sector);
        g.st32(headAt, sector + 0x38u);
        g.st32(currentAt, g.ld32(sector + 0x38u));
        if (g.ld32(currentAt) == g.ld32(headAt))
            continue;
        do
        {
            const uint32_t link = g.ld32(currentAt);
            const uint32_t atomic = g.ld32(link + 8u);
            g.st32(currentAt, g.ld32(link));
            setReg(ctx, 16, atomic);
            if (atomic == 0)
                continue;
            const uint32_t mark = atomic + g.ld32(reg(ctx, 28) - 0x7830u);
            if (g.ld32(mark) == search || (g.ld8(atomic + 2u) & 1u) == 0)
                continue;
            g.st32(mark, search);
            const uint32_t sphere = call(rdram, ctx, runtime, 0x254CF0u, {atomic});
            // the centre's distance to the box, squared
            f1 = ldf(sphere);
            f0 = ldf(box + 0xCu);
            if (lt_s(f1, f0))
                f0 = sub_s(f0, f1);
            else
            {
                f2 = ldf(box);
                f0 = 0.0f;
                if (lt_s(f2, f1))
                    f0 = sub_s(f1, f2);
            }
            f4 = mul_s(f0, f0);
            f2 = ldf(sphere + 4u);
            f0 = ldf(box + 0x10u);
            if (lt_s(f2, f0))
                f0 = sub_s(f0, f2);
            else
            {
                f3 = ldf(box + 4u);
                f0 = 0.0f;
                if (lt_s(f3, f2))
                    f0 = sub_s(f2, f3);
            }
            f2 = ldf(sphere + 8u);
            f0 = mul_s(f0, f0);
            f1 = ldf(box + 0x14u);
            f3 = add_s(f4, f0);
            if (lt_s(f2, f1))
                f0 = sub_s(f1, f2);
            else
            {
                f1 = ldf(box + 8u);
                f0 = 0.0f;
                if (lt_s(f1, f2))
                    f0 = sub_s(f2, f1);
            }
            f1 = mul_s(f0, f0);
            f0 = ldf(sphere + 0xCu);
            f0 = mul_s(f0, f0);
            f1 = add_s(f3, f1);
            if (!le_s(f1, f0))
                continue;
            ctx->f[12] = 0.0f;
            if (call(rdram, ctx, runtime, callback, {box, sector, atomic, data}) == 0)
                return finish();
        } while (g.ld32(currentAt) != g.ld32(headAt));
    }
    return finish();
}
} // namespace fn_002776b8

// ===== 0x277978 WorldForAllAtomicsInSphere (was 00277978_WorldForAllAtomicsInSphere.cpp) =====
// 0x277978 WorldForAllAtomicsInSphere(world, sphere, object, callback, data): calls callback(object, sector, atomic,
// data) with f12 = sqrt(distance squared / (r + atomic r) squared) once for every atomic whose bounding sphere
// (0x254CF0) touches the sphere {centre +0, radius +0xC}, in the world sectors whose box {high +0x48, low +0x54} the
// sphere reaches. When object is an atomic (object[0x18] == 5), object[0] (the atomic itself) is skipped. The sphere's
// box (max +0, min +0xC, copied to +0x20) is pushed down the sector tree from world[0x1C] with a stack of sectors (+0x38
// on, top pointer kept in memory at +0x13C) as in 0x2776B8; a sector's atomics are a ring of links {next +0, atomic +8}
// from sector + 0x38 (current / head kept at +0x140 / +0x144); an atomic is skipped when it is 0, the object's atomic,
// already marked with this search's number (counter at RwEngineInstance(gp-0x7834) + 0x730FC8, bumped on entry; mark
// at the plugin offset gp-0x7830), or its collision flag (byte +2 bit 0) is clear. A callback returning 0 stops.
// Returns 0.
// PS2RECOMP-QUIRK: add.s / sub.s / mul.s / div.s / sqrt.s / c.lt.s / c.le.s as in the game (f0-f6, f12).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00277978 {
PS2X_DECOMP(0x277978, WorldForAllAtomicsInSphere, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x200);
    const uint32_t world = arg(ctx, 0), sphere = arg(ctx, 1), object = arg(ctx, 2), callback = arg(ctx, 3);
    const uint32_t data = arg(ctx, 4);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x1B0, 20}, {0x1E0, 17}, {0x1A0, 21}, {0x190, 22},
                                                             {0x1F0, 16}, {0x1D0, 18}, {0x1C0, 19}, {0x180, 23},
                                                             {0x170, 30}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x160, 31, false);
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x160, 31, false);
        return ret(ctx, 0);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6];
    setReg(ctx, 20, object);
    setReg(ctx, 17, sphere);
    setReg(ctx, 22, callback);
    setReg(ctx, 21, data);

    // the sphere's box
    const uint32_t box = stackFrame.at(0), max = stackFrame.at(0x20), min = stackFrame.at(0x2C);
    for (uint32_t b = 0; b < 0xCu; ++b)
        g.st8(box + b, g.ld8(sphere + b));
    for (uint32_t b = 0; b < 0xCu; ++b)
        g.st8(box + 0xCu + b, g.ld8(box + b));
    f0 = ldf(sphere + 0xCu);
    f3 = sub_s(ldf(box + 0xCu), f0);
    f5 = sub_s(ldf(box + 0x10u), f0);
    f6 = sub_s(ldf(box + 0x14u), f0);
    f4 = add_s(ldf(box), f0);
    f2 = add_s(ldf(box + 4u), f0);
    f1 = add_s(ldf(box + 8u), f0);
    stf(box + 0xCu, f3);
    stf(box + 0x10u, f5);
    stf(box + 0x14u, f6);
    stf(box, f4);
    stf(box + 4u, f2);
    stf(box + 8u, f1);
    const uint32_t skip = g.ld32(object + 0x18u) == 5u ? g.ld32(object) : 0u;
    setReg(ctx, 23, skip);
    // this search's number
    const uint32_t counter = g.ld32(reg(ctx, 28) - 0x7834u) + 0x730FC8u;
    const uint32_t search = g.ld32(counter) + 1u;
    setReg(ctx, 19, search);
    g.st32(counter, search);
    for (uint32_t b = 0; b < 0x18u; ++b)
        g.st8(max + b, g.ld8(box + b));

    const uint32_t bottom = stackFrame.at(0x38), topAt = stackFrame.at(0x13C);
    const uint32_t currentAt = stackFrame.at(0x140), headAt = stackFrame.at(0x144), offset = stackFrame.at(0x150);
    g.st32(topAt, bottom + 4u);
    setReg(ctx, 30, bottom);
    g.st32(bottom, g.ld32(world + 0x1Cu));
    while (bottom < g.ld32(topAt))
    {
        g.st32(topAt, g.ld32(topAt) - 4u); // pop
        while (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(topAt)))) >= 0)
        {
            const uint32_t slot = g.ld32(topAt), node = g.ld32(slot), axis = g.ld32(node);
            f1 = ldf(node + 0x14u);
            f0 = ldf(max + axis);
            if (lt_s(f0, f1))
            {
                g.st32(slot, g.ld32(node + 8u));
                continue;
            }
            f1 = ldf(node + 0x10u);
            f0 = ldf(min + axis);
            g.st32(slot, g.ld32(node + 0xCu));
            if (le_s(f0, f1))
            {
                g.st32(topAt, slot + 4u);
                g.st32(slot + 4u, g.ld32(node + 8u));
            }
        }
        const uint32_t sector = g.ld32(g.ld32(topAt));
        setReg(ctx, 18, sector);
        // the centre's distance to the sector's box, squared
        f2 = ldf(sphere);
        f0 = ldf(sector + 0x54u);
        if (lt_s(f2, f0))
            f0 = sub_s(f0, f2);
        else
        {
            f1 = ldf(sector + 0x48u);
            f0 = 0.0f;
            if (lt_s(f1, f2))
                f0 = sub_s(f2, f1);
        }
        f4 = mul_s(f0, f0);
        f3 = ldf(sphere + 4u);
        f0 = ldf(sector + 0x58u);
        if (lt_s(f3, f0))
            f0 = sub_s(f0, f3);
        else
        {
            f2 = ldf(sector + 0x4Cu);
            f0 = 0.0f;
            if (lt_s(f2, f3))
                f0 = sub_s(f3, f2);
        }
        f2 = ldf(sphere + 8u);
        f0 = mul_s(f0, f0);
        f1 = ldf(sector + 0x5Cu);
        f3 = add_s(f4, f0);
        if (lt_s(f2, f1))
            f0 = sub_s(f1, f2);
        else
        {
            f1 = ldf(sector + 0x50u);
            f0 = 0.0f;
            if (lt_s(f1, f2))
                f0 = sub_s(f2, f1);
        }
        f1 = mul_s(f0, f0);
        f0 = ldf(sphere + 0xCu);
        f1 = add_s(f3, f1);
        f0 = mul_s(f0, f0);
        if (!le_s(f1, f0))
            continue;
        g.st32(headAt, sector + 0x38u);
        g.st32(currentAt, g.ld32(sector + 0x38u));
        if (g.ld32(currentAt) == g.ld32(headAt))
            continue;
        do
        {
            const uint32_t link = g.ld32(currentAt);
            const uint32_t atomic = g.ld32(link + 8u);
            g.st32(currentAt, g.ld32(link));
            setReg(ctx, 16, atomic);
            if (atomic == 0 || atomic == skip)
                continue;
            const uint32_t mark = atomic + g.ld32(reg(ctx, 28) - 0x7830u);
            if (g.ld32(mark) == search || (g.ld8(atomic + 2u) & 1u) == 0)
                continue;
            g.st32(mark, search);
            const uint32_t bound = call(rdram, ctx, runtime, 0x254CF0u, {atomic});
            f1 = sub_s(ldf(sphere), ldf(bound));
            f2 = ldf(sphere + 4u);
            f3 = ldf(sphere + 8u);
            stf(offset, f1);
            f2 = sub_s(f2, ldf(bound + 4u));
            stf(offset + 4u, f2);
            f3 = sub_s(f3, ldf(bound + 8u));
            stf(offset + 8u, f3);
            f1 = mul_s(f1, f1);
            f2 = mul_s(f2, f2);
            f4 = ldf(bound + 0xCu);
            f0 = ldf(sphere + 0xCu);
            f3 = mul_s(f3, f3);
            f1 = add_s(f1, f2);
            f0 = add_s(f0, f4);
            f1 = add_s(f1, f3);
            f0 = mul_s(f0, f0);
            if (!le_s(f1, f0))
                continue;
            ctx->f[12] = sqrt_s(div_s(f1, f0));
            if (call(rdram, ctx, runtime, callback, {object, sector, atomic, data}) == 0)
                return finish();
        } while (g.ld32(currentAt) != g.ld32(headAt));
    }
    return finish();
}
} // namespace fn_00277978

// ===== 0x277D58 CollisionWorldForAllLineIntersections (was 00277d58_CollisionWorldForAllLineIntersections.cpp) =====
// 0x277D58 CollisionWorldForAllLineIntersections(world, line, callback, data): the line {start +0, end +0xC} against
// the triangles of every world sector it passes through. The world's plane tree is walked exactly as in 0x276B70
// (start +0, direction +0xC, inverse direction +0x18, epsilons +0x24 from gp-0x7FE8; {node, tmin, tmax} entries from
// +0x30, the top at +0x33C). A sector with collision data (plugin offset gp-0x7828) has its collision tree walked
// over the piece of the line inside the sector, exactly as in 0x27A030 (copies of the four vectors at +0x344..+0x368,
// {branch, tmin, tmax} entries from +0x37C, the top at +0x508), its triangles (sector[4], vertices sector[8], through
// the remap) intersected the Moller-Trumbore way (determinant above gp-0x7FE4, bounds widened by gp-0x7FE0); a hit
// fills a record (+0x520: unit normal, v0 +0xC, triangle index +0x18, vertex pointers +0x1C..+0x24) and calls
// callback(line, sector, record, data) with f12 = t / det; a callback returning 0 stops. Returns 0.
// PS2RECOMP-QUIRK: c.eq.s / c.lt.s / c.le.s, abs.s / max.s / neg.s, sub.s / mul.s / add.s / sqrt.s / div.s as in the
// game (f0-f12, f20-f23).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00277d58 {
PS2X_DECOMP(0x277D58, CollisionWorldForAllLineIntersections, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x6C0);
    const uint32_t world = arg(ctx, 0), line = arg(ctx, 1), callback = arg(ctx, 2), data = arg(ctx, 3);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    auto copyBytes = [&](uint32_t to, uint32_t from, uint32_t size) { // ldl / ldr + lw
        for (uint32_t b = 0; b < size; ++b)
            g.st8(to + b, g.ld8(from + b));
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x680, 17}, {0x690, 16}, {0x670, 18}, {0x660, 19},
                                                             {0x650, 20}, {0x640, 21}, {0x630, 22}, {0x620, 23},
                                                             {0x610, 30}};
    setReg(ctx, 15, callback); // t7
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x600, 31, false);
    stf(stackFrame.at(0x6B8), ctx->f[23]);
    stf(stackFrame.at(0x6B0), ctx->f[22]);
    stf(stackFrame.at(0x6A8), ctx->f[21]);
    stf(stackFrame.at(0x6A0), ctx->f[20]);
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x600, 31, false);
        ctx->f[23] = ldf(stackFrame.at(0x6B8));
        ctx->f[22] = ldf(stackFrame.at(0x6B0));
        ctx->f[21] = ldf(stackFrame.at(0x6A8));
        ctx->f[20] = ldf(stackFrame.at(0x6A0));
        return ret(ctx, 0);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7], &f8 = ctx->f[8], &f9 = ctx->f[9], &f10 = ctx->f[10], &f11 = ctx->f[11];
    setReg(ctx, 17, line);
    setReg(ctx, 25, data); // t9

    // start (+0), direction (+0xC), inverse direction (+0x18, 0 for a 0 component), epsilons (+0x24)
    const uint32_t start = stackFrame.at(0), direction = stackFrame.at(0xC), inverse = stackFrame.at(0x18);
    const uint32_t epsilon = stackFrame.at(0x24);
    copyBytes(start, line, 0xCu);
    f4 = sub_s(ldf(line + 0xCu), ldf(line));
    f1 = sub_s(ldf(line + 0x10u), ldf(line + 4u));
    stf(direction, f4);
    f0 = sub_s(ldf(line + 0x14u), ldf(line + 8u));
    stf(direction + 4u, f1);
    stf(direction + 8u, f0);
    f0 = 0.0f;
    if (!eq_s(f4, f0))
        f0 = div_s(1.0f, f4);
    f1 = ldf(direction + 4u);
    f2 = 0.0f;
    stf(inverse, f0);
    f0 = eq_s(f1, f2) ? f2 : div_s(1.0f, f1);
    f1 = ldf(direction + 8u);
    f2 = 0.0f;
    stf(inverse + 4u, f0);
    f6 = eq_s(f1, f2) ? f2 : div_s(1.0f, f1);
    f0 = abs_s(ldf(line + 0xCu));
    f3 = abs_s(ldf(line));
    f5 = abs_s(ldf(line + 0x10u));
    f2 = abs_s(ldf(line + 4u));
    f4 = abs_s(ldf(line + 0x14u));
    f3 = max_s(f3, f0);
    f1 = abs_s(ldf(line + 8u));
    stf(inverse + 8u, f6);
    f2 = max_s(f2, f5);
    f1 = max_s(f1, f4);
    f0 = ldf(reg(ctx, 28) - 0x7FE8u);
    f1 = mul_s(f1, f0);
    f3 = mul_s(f3, f0);
    f2 = mul_s(f2, f0);
    stf(epsilon + 8u, f1);
    stf(epsilon, f3);
    stf(epsilon + 4u, f2);

    // the plane tree: {node, tmin, tmax} entries from +0x30, the root over [0, 1]
    const uint32_t planes = stackFrame.at(0x30), planeTopAt = stackFrame.at(0x33C);
    g.st32(planes, g.ld32(world + 0x1Cu));
    f0 = 1.0f;
    stf(planes + 8u, f0);
    g.st32(planes + 4u, 0);
    g.st32(planeTopAt, planes + 0xCu);
    const uint32_t bottomAt = stackFrame.at(0x5C0), root = stackFrame.at(0x374), bottom = stackFrame.at(0x37C);
    const uint32_t topAt = stackFrame.at(0x508), rangeAt = stackFrame.at(0x510);
    setReg(ctx, 8, bottom);   // t0
    setReg(ctx, 14, root);    // t6
    g.st32(bottomAt, bottom);
    setReg(ctx, 23, stackFrame.at(0x388));
    const uint32_t copyStart = stackFrame.at(0x344), copyDelta = stackFrame.at(0x350);
    const uint32_t copyInverse = stackFrame.at(0x35C), copyEpsilon = stackFrame.at(0x368);
    const uint32_t record = stackFrame.at(0x520), edge1 = stackFrame.at(0x550), edge2 = stackFrame.at(0x560);
    const uint32_t toStart = stackFrame.at(0x570), pVector = stackFrame.at(0x580), qVector = stackFrame.at(0x590);
    const uint32_t normalEdge1 = stackFrame.at(0x5A0), normalEdge2 = stackFrame.at(0x5B0);
    do
    {
        g.st32(planeTopAt, g.ld32(planeTopAt) - 0xCu); // pop
        if (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(planeTopAt)))) >= 0)
        {
            f7 = 0.0f;
            do
            {
                const uint32_t entry = g.ld32(planeTopAt), node = g.ld32(entry), axis = g.ld32(node);
                const uint32_t onAxis = stackFrame.at(0) + axis; // start / direction / inverse / epsilon + axis
                f0 = ldf(onAxis + 0xCu);
                f2 = mul_s(ldf(entry + 8u), f0);
                f5 = ldf(onAxis);
                f4 = mul_s(ldf(entry + 4u), f0);
                f3 = ldf(onAxis + 0x24u);
                const bool forward = lt_s(f7, f0);
                f1 = sub_s(ldf(node + 0x14u), f3); // left value - tolerance
                f0 = ldf(node + 0x10u);
                f2 = add_s(f5, f2);                 // the piece's end on this axis
                f3 = add_s(f0, f3);                 // right value + tolerance
                f5 = add_s(f5, f4);                 // the piece's start
                const uint32_t left = g.ld32(node + 8u), right = g.ld32(node + 0xCu);
                const uint32_t pushed = entry + 0xCu;
                if (forward)
                {
                    if (lt_s(f2, f1))
                        g.st32(entry, left);
                    else if (lt_s(f3, f5))
                        g.st32(entry, right);
                    else
                    {
                        f0 = ldf(entry + 4u);
                        const bool cut = lt_s(f3, f2);
                        f6 = ldf(onAxis + 0x18u);
                        f4 = ldf(entry + 8u);
                        g.st32(pushed, left);
                        stf(pushed + 4u, f0);
                        g.st32(planeTopAt, pushed);
                        stf(pushed + 8u, f4);
                        if (cut)
                        {
                            f0 = add_s(f4, mul_s(f6, sub_s(f3, f2)));
                            stf(pushed + 8u, f0);
                        }
                        g.st32(entry, right);
                        if (lt_s(f5, f1))
                        {
                            f0 = mul_s(f6, sub_s(f1, f5));
                            f1 = add_s(ldf(entry + 4u), f0);
                            stf(entry + 4u, f1);
                        }
                    }
                }
                else
                {
                    if (lt_s(f3, f2))
                        g.st32(entry, right);
                    else if (lt_s(f5, f1))
                        g.st32(entry, left);
                    else
                    {
                        f0 = ldf(entry + 4u);
                        const bool cut = lt_s(f2, f1);
                        f6 = ldf(onAxis + 0x18u);
                        f4 = ldf(entry + 8u);
                        g.st32(pushed, right);
                        stf(pushed + 4u, f0);
                        g.st32(planeTopAt, pushed);
                        stf(pushed + 8u, f4);
                        if (cut)
                        {
                            f0 = add_s(f4, mul_s(f6, sub_s(f1, f2)));
                            stf(pushed + 8u, f0);
                        }
                        g.st32(entry, left);
                        if (lt_s(f3, f5))
                        {
                            f0 = mul_s(f6, sub_s(f3, f5));
                            f1 = add_s(ldf(entry + 4u), f0);
                            stf(entry + 4u, f1);
                        }
                    }
                }
            } while (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(planeTopAt)))) >= 0);
        }

        // a sector: its collision tree over the piece of the line in it
        const uint32_t sector = g.ld32(g.ld32(planeTopAt));
        setReg(ctx, 20, sector);
        const uint32_t collision = g.ld32(sector + g.ld32(reg(ctx, 28) - 0x7828u));
        setReg(ctx, 18, collision);
        setReg(ctx, 9, 0xFF); // t1
        if (collision == 0)
            continue;
        const uint32_t triangles = g.ld32(sector + 4u), vertices = g.ld32(sector + 8u);
        setReg(ctx, 22, triangles);
        setReg(ctx, 19, vertices);
        g.st32(stackFrame.at(0x340), collision);
        g.st16(root + 2u, 0);
        g.st8(root + 1u, 0xFF);
        if (g.ld16(collision + 0x1Eu) == 0)
            g.st8(root + 1u, g.ld8(collision + 0x1Cu));
        copyBytes(copyStart, start, 0xCu);
        copyBytes(copyDelta, direction, 0xCu);
        copyBytes(copyInverse, inverse, 0xCu);
        copyBytes(copyEpsilon, epsilon, 0xCu);
        // t0 / t1 keep the last copy's doubleword (ldl / ldr) and word (lw, sign-extended)
        setReg64(ctx, 8, static_cast<uint64_t>(g.ld32(epsilon + 4u)) << 32 | g.ld32(epsilon));
        setReg64(ctx, 9, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(epsilon + 8u)))));
        g.st32(bottom, root);
        const uint32_t piece = g.ld32(planeTopAt);
        g.st32(topAt, stackFrame.at(0x388));
        f0 = ldf(piece + 4u);
        stf(bottom + 4u, f0);
        f1 = ldf(piece + 8u);
        stf(bottom + 8u, f1);
        setReg(ctx, 30, bottom);
        do
        {
            uint32_t entry = g.ld32(topAt) - 0xCu; // pop
            g.st32(topAt, entry);
            if (g.ld8(g.ld32(entry) + 1u) == 0xFFu)
            {
                const uint32_t nodes = g.ld32(g.ld32(stackFrame.at(0x340)) + 0x20u);
                setReg(ctx, 11, copyDelta);   // t3
                ctx->f[7] = 0.0f;
                setReg(ctx, 10, copyStart);   // t2
                setReg(ctx, 12, nodes);       // t4
                setReg(ctx, 9, copyEpsilon);  // t1
                setReg(ctx, 8, copyInverse);  // t0
                setReg(ctx, 13, 0xFF);        // t5
                do
                {
                    entry = g.ld32(topAt);
                    const uint32_t node = nodes + 16u * g.ld16(g.ld32(entry) + 2u);
                    const uint32_t axis = g.ld8(node) & 0xCu;
                    f0 = ldf(copyDelta + axis);
                    f3 = ldf(entry + 8u);
                    f4 = ldf(entry + 4u);
                    const bool forward = lt_s(f7, f0);
                    f3 = mul_s(f3, f0);
                    f5 = ldf(copyStart + axis);
                    f4 = mul_s(f4, f0);
                    f2 = ldf(copyEpsilon + axis);
                    f1 = ldf(node + 0xCu);
                    f0 = ldf(node + 4u);
                    f3 = add_s(f5, f3);          // the position at tmax
                    f1 = sub_s(f1, f2);          // the plane at +0xC, less the epsilon
                    f2 = add_s(f0, f2);          // the plane at +4, plus the epsilon
                    f5 = add_s(f5, f4);          // the position at tmin
                    const uint32_t pushed = entry + 0xCu;
                    if (forward)
                    {
                        if (lt_s(f3, f1))
                            g.st32(entry, node);                  // the first branch only
                        else if (lt_s(f2, f5))
                            g.st32(entry, node + 8u);             // the second branch only
                        else
                        {
                            // both: the first branch pushed on top up to the +4 plane, the second from the +0xC plane
                            f0 = ldf(entry + 4u);
                            const bool cut = lt_s(f2, f3);
                            f6 = ldf(copyInverse + axis);
                            f4 = ldf(entry + 8u);
                            g.st32(pushed, node);
                            stf(pushed + 4u, f0);
                            g.st32(topAt, pushed);
                            stf(pushed + 8u, f4);
                            if (cut)
                            {
                                f0 = sub_s(f2, f3);
                                f0 = mul_s(f6, f0);
                                f0 = add_s(f4, f0);
                                stf(pushed + 8u, f0);
                            }
                            g.st32(entry, node + 8u);
                            if (lt_s(f5, f1))
                            {
                                f0 = sub_s(f1, f5);
                                f1 = ldf(entry + 4u);
                                f0 = mul_s(f6, f0);
                                f1 = add_s(f1, f0);
                                stf(entry + 4u, f1);
                            }
                        }
                    }
                    else
                    {
                        if (lt_s(f2, f3))
                            g.st32(entry, node + 8u);             // the second branch only
                        else if (lt_s(f5, f1))
                            g.st32(entry, node);                  // the first branch only
                        else
                        {
                            // both: the second branch pushed on top up to the +0xC plane, the first from the +4 plane
                            f0 = ldf(entry + 4u);
                            f6 = ldf(copyInverse + axis);
                            const bool cut = lt_s(f3, f1);
                            f4 = ldf(entry + 8u);
                            g.st32(pushed, node + 8u);
                            stf(pushed + 4u, f0);
                            g.st32(topAt, pushed);
                            stf(pushed + 8u, f4);
                            if (cut)
                            {
                                f0 = sub_s(f1, f3);
                                f0 = mul_s(f6, f0);
                                f0 = add_s(f4, f0);
                                stf(pushed + 8u, f0);
                            }
                            g.st32(entry, node);
                            if (lt_s(f2, f5))
                            {
                                f0 = sub_s(f2, f5);
                                f1 = ldf(entry + 4u);
                                f0 = mul_s(f6, f0);
                                f1 = add_s(f1, f0);
                                stf(entry + 4u, f1);
                            }
                        }
                    }
                } while (g.ld8(g.ld32(g.ld32(topAt)) + 1u) == 0xFFu);
            }

            // a leaf: its triangles
            const uint32_t leaf = g.ld32(g.ld32(topAt));
            g.st16(rangeAt, g.ld16(leaf + 2u));
            g.st16(rangeAt + 2u, g.ld8(leaf + 1u));
            uint32_t index = g.ld16(rangeAt);
            auto inRange = [&]() {
                return static_cast<int32_t>(index) < static_cast<int32_t>(g.ld16(rangeAt) + g.ld16(rangeAt + 2u));
            };
            if (inRange())
            {
                ctx->f[23] = ldf(reg(ctx, 28) - 0x7FE4u);
                setReg(ctx, 21, 0xC);
                ctx->f[22] = ldf(reg(ctx, 28) - 0x7FE0u);
                ctx->f[21] = 0.0f;
                ctx->f[20] = 1.0f;
            }
            for (; inRange(); index = (index + 1u) & 0xFFFFu)
            {
                setReg(ctx, 16, index);
                const uint32_t remap = g.ld32(collision + 0x24u);
                const uint32_t triangleIndex = remap != 0 ? g.ld16(remap + index * 2u) : index;
                setReg(ctx, 7, triangleIndex); // a3
                const uint32_t triangle = triangles + triangleIndex * 8u;
                const uint32_t p2 = g.ld16(triangle + 4u) * 0xCu + vertices;
                const uint32_t p0 = g.ld16(triangle) * 0xCu + vertices;
                const uint32_t p1 = g.ld16(triangle + 2u) * 0xCu + vertices;
                // the edges, P = direction x edge2 and the determinant
                f7 = sub_s(ldf(p1), f0 = ldf(p0));
                stf(edge1, f7);
                f10 = sub_s(ldf(p1 + 4u), f0 = ldf(p0 + 4u));
                stf(edge1 + 4u, f10);
                f8 = sub_s(ldf(p1 + 8u), f0 = ldf(p0 + 8u));
                stf(edge1 + 8u, f8);
                f4 = sub_s(ldf(p2), f0 = ldf(p0));
                stf(edge2, f4);
                f6 = sub_s(ldf(p2 + 4u), f0 = ldf(p0 + 4u));
                stf(edge2 + 4u, f6);
                f1 = sub_s(ldf(p2 + 8u), f0 = ldf(p0 + 8u));
                stf(edge2 + 8u, f1);
                f5 = ldf(direction + 4u);
                f2 = ldf(direction + 8u);
                f9 = mul_s(f5, f4);
                f0 = ldf(direction);
                f5 = mul_s(f5, f1);
                f4 = mul_s(f2, f4);
                f3 = mul_s(f0, f6);
                f2 = mul_s(f2, f6);
                f0 = mul_s(f0, f1);
                f6 = sub_s(f3, f9);
                f5 = sub_s(f5, f2);
                f4 = sub_s(f4, f0);
                stf(pVector + 8u, f6);
                stf(pVector, f5);
                stf(pVector + 4u, f4);
                f7 = mul_s(f7, f5);
                f10 = mul_s(f10, f4);
                f8 = mul_s(f8, f6);
                f7 = add_s(f7, f10);
                f10 = add_s(f7, f8); // the determinant
                if (!lt_s(ctx->f[23], f10))
                    continue;
                f0 = neg_s(f10);
                f9 = mul_s(f0, ctx->f[22]); // the lower bound
                f11 = sub_s(f10, f9);       // the upper bound
                // u from T = start - v0
                f2 = sub_s(ldf(start), f0 = ldf(p0));
                f3 = ldf(start + 4u);
                f1 = ldf(start + 8u);
                stf(toStart, f2);
                f3 = sub_s(f3, f0 = ldf(p0 + 4u));
                stf(toStart + 4u, f3);
                f1 = sub_s(f1, f0 = ldf(p0 + 8u));
                stf(toStart + 8u, f1);
                f2 = mul_s(f2, f5);
                f3 = mul_s(f3, f4);
                f1 = mul_s(f1, f6);
                f2 = add_s(f2, f3);
                f8 = add_s(f2, f1); // u
                const bool uInside = le_s(f9, f8) && le_s(f8, f11);
                f3 = ldf(toStart + 8u);
                if (!uInside)
                    continue;
                // v from Q = T x edge1
                f4 = ldf(edge1 + 4u);
                f2 = ldf(toStart + 4u);
                f7 = ldf(edge1 + 8u);
                f5 = mul_s(f3, f4);
                f0 = ldf(toStart);
                f1 = ldf(edge1);
                f6 = mul_s(f2, f7);
                f4 = mul_s(f0, f4);
                f2 = mul_s(f2, f1);
                f3 = mul_s(f3, f1);
                f0 = mul_s(f0, f7);
                f6 = sub_s(f6, f5);
                f4 = sub_s(f4, f2);
                f3 = sub_s(f3, f0);
                stf(qVector, f6);
                stf(qVector + 8u, f4);
                stf(qVector + 4u, f3);
                f2 = mul_s(ldf(direction), f6);
                f1 = mul_s(ldf(direction + 4u), f3);
                f0 = mul_s(ldf(direction + 8u), f4);
                f2 = add_s(f2, f1);
                f0 = add_s(f2, f0); // v
                bool vInside = false;
                if (le_s(f9, f0))
                {
                    f0 = add_s(f8, f0); // u + v
                    vInside = le_s(f0, f11);
                }
                f0 = ldf(qVector);
                if (!vInside)
                    continue;
                // t from edge2 . Q
                f3 = ldf(edge2);
                f2 = ldf(edge2 + 4u);
                f4 = ldf(qVector + 4u);
                f3 = mul_s(f3, f0);
                f1 = ldf(edge2 + 8u);
                f2 = mul_s(f2, f4);
                f0 = ldf(qVector + 8u);
                f1 = mul_s(f1, f0);
                f3 = add_s(f3, f2);
                f3 = add_s(f3, f1);
                ctx->f[12] = f3;
                if (!(le_s(f9, f3) && le_s(f3, f11)))
                    continue;
                ctx->f[12] = div_s(ctx->f[12], f10);

                // the hit record
                for (uint32_t b = 0; b < 0xCu; ++b) // ldl / ldr + lw
                    g.st8(record + 0xCu + b, g.ld8(p0 + b));
                setReg(ctx, 8, g.ld32(p0 + 8u)); // t0
                g.st32(record + 0x18u, triangleIndex);
                g.st32(record + 0x1Cu, p0);
                g.st32(record + 0x20u, p1);
                g.st32(record + 0x24u, p2);
                f7 = sub_s(ldf(p1), f0 = ldf(p0));
                stf(normalEdge1, f7);
                f6 = sub_s(ldf(p1 + 4u), f0 = ldf(p0 + 4u));
                stf(normalEdge1 + 4u, f6);
                f5 = sub_s(ldf(p1 + 8u), f0 = ldf(p0 + 8u));
                stf(normalEdge1 + 8u, f5);
                f2 = sub_s(ldf(p2), f0 = ldf(p0));
                stf(normalEdge2, f2);
                f4 = sub_s(ldf(p2 + 4u), f0 = ldf(p0 + 4u));
                stf(normalEdge2 + 4u, f4);
                f1 = sub_s(ldf(p2 + 8u), f0 = ldf(p0 + 8u));
                stf(normalEdge2 + 8u, f1);
                f0 = mul_s(f6, f1);
                f6 = mul_s(f6, f2);
                f3 = mul_s(f7, f4);
                f2 = mul_s(f5, f2);
                f7 = mul_s(f7, f1);
                f5 = mul_s(f5, f4);
                f3 = sub_s(f3, f6);
                f2 = sub_s(f2, f7);
                f0 = sub_s(f0, f5);
                stf(record + 8u, f3);
                stf(record + 4u, f2);
                stf(record, f0);
                f0 = mul_s(f0, f0);
                f2 = mul_s(f2, f2);
                f3 = mul_s(f3, f3);
                f0 = add_s(add_s(f0, f2), f3);
                f0 = sqrt_s(f0);
                f4 = f0;
                if (lt_s(ctx->f[21], f0))
                    f4 = div_s(ctx->f[20], f0);
                f0 = mul_s(ldf(record), f4);
                f1 = mul_s(ldf(record + 4u), f4);
                f2 = mul_s(ldf(record + 8u), f4);
                stf(record, f0);
                stf(record + 4u, f1);
                stf(record + 8u, f2);
                saveRegister(0x5D0, 14, true); // t6
                saveRegister(0x5E0, 15, true); // t7
                saveRegister(0x5F0, 25, true); // t9
                const uint32_t keep = call(rdram, ctx, runtime, callback, {line, sector, record, data});
                loadRegister(0x5D0, 14, true);
                loadRegister(0x5E0, 15, true);
                loadRegister(0x5F0, 25, true);
                if (keep == 0)
                    return finish();
            }
        } while (bottom < g.ld32(topAt));
    } while (planes < g.ld32(planeTopAt));
    return finish();
}
} // namespace fn_00277d58

// ===== 0x2787D0 CollisionWorldForAllLineHits (was 002787d0_CollisionWorldForAllLineHits.cpp) =====
// 0x2787D0 CollisionWorldForAllLineHits(world, line, callback, data): the line {start +0, end +0xC} against every
// world sector it reaches. The world's plane tree (world[0x1C]; a plane {axis offset +0 (negative for a sector),
// left +8, right +0xC, right value +0x10, left value +0x14}) is walked with a stack of node pointers (+0x18 on the
// stack, the current one's address at +0x11C) on a copy of the line (+0): left only when the start is below the left
// value, else right, and left as well when the end is not above the right value. A sector with collision data (at
// the plugin offset gp-0x7828) has its collision tree walked exactly as in 0x27AB90 (box test, clip flags, stack of
// {branch, flags} at +0x15C with the current entry at +0x264, pointers to the two line copies at +0x2E8..+0x2F4),
// its triangles (sector[4], vertices sector[8], through the remap) tested with 0x2917A8(line, v0, v1, v2) unless the
// flags are 0, and a hit fills a record (+0x280: unit normal, v0 +0xC, triangle index +0x18, vertex pointers
// +0x1C..+0x24) for callback(line, sector, record, data) with f12 = 0; a callback returning 0 stops. Returns 0.
// PS2RECOMP-QUIRK: c.lt.s / c.le.s on the planes and boxes, sub.s / mul.s / add.s / sqrt.s / div.s for the normal
// (f0-f7, f20 = 1, f21 = 0 as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_002787d0 {
PS2X_DECOMP(0x2787D0, CollisionWorldForAllLineHits, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x400);
    const uint32_t world = arg(ctx, 0), line = arg(ctx, 1);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    auto copyBytes = [&](uint32_t to, uint32_t from, uint32_t size) { // ldl / ldr / sdl / sdr
        for (uint32_t b = 0; b < size; ++b)
            g.st8(to + b, g.ld8(from + b));
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x380, 22}, {0x3E0, 16}, {0x3D0, 17}, {0x3C0, 18},
                                                             {0x3B0, 19}, {0x3A0, 20}, {0x390, 21}, {0x370, 23},
                                                             {0x360, 30}};
    constexpr int kTemporaries[] = {9, 10, 11, 12, 13}; // t1-t5, kept at +0x300..+0x340 around calls
    auto saveTemporaries = [&]() {
        for (int i = 0; i < 5; ++i)
            saveRegister(0x300u + 0x10u * i, kTemporaries[i], true);
    };
    auto loadTemporaries = [&]() {
        for (int i = 0; i < 5; ++i)
            loadRegister(0x300u + 0x10u * i, kTemporaries[i], true);
    };
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x350, 31, false);
    stf(stackFrame.at(0x3F8), ctx->f[21]);
    stf(stackFrame.at(0x3F0), ctx->f[20]);
    const uint32_t callbackAt = stackFrame.at(0x2D0), dataAt = stackFrame.at(0x2D4);
    g.st32(callbackAt, arg(ctx, 2));
    g.st32(dataAt, arg(ctx, 3));
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x350, 31, false);
        ctx->f[21] = ldf(stackFrame.at(0x3F8));
        ctx->f[20] = ldf(stackFrame.at(0x3F0));
        return ret(ctx, 0);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7];
    setReg(ctx, 22, line);
    setReg(ctx, 13, line); // t5
    const uint32_t lineCopy = stackFrame.at(0);
    copyBytes(lineCopy, line, 0x18u);

    // the plane tree: a stack of node pointers from +0x18
    const uint32_t planes = stackFrame.at(0x18), planeTopAt = stackFrame.at(0x11C);
    g.st32(planeTopAt, stackFrame.at(0x1C));
    g.st32(planes, g.ld32(world + 0x1Cu));
    const uint32_t rootPointerAt = stackFrame.at(0x2DC), firstEntryAt = stackFrame.at(0x2E0);
    const uint32_t bottomPointerAt = stackFrame.at(0x2E4);
    g.st32(rootPointerAt, stackFrame.at(0x154));
    g.st32(firstEntryAt, stackFrame.at(0x164));
    g.st32(bottomPointerAt, stackFrame.at(0x15C));
    const uint32_t root = stackFrame.at(0x154), bottom = stackFrame.at(0x15C), topAt = stackFrame.at(0x264);
    const uint32_t trianglesAt = stackFrame.at(0x2D8), rangeAt = stackFrame.at(0x270);
    const uint32_t record = stackFrame.at(0x280), edge1 = stackFrame.at(0x2B0), edge2 = stackFrame.at(0x2C0);
    const uint32_t startCopyAt = stackFrame.at(0x2E8), endCopyAt = stackFrame.at(0x2EC);
    const uint32_t start2CopyAt = stackFrame.at(0x2F0), end2CopyAt = stackFrame.at(0x2F4);
    do
    {
        const uint32_t current = g.ld32(planeTopAt) - 4u; // pop
        g.st32(planeTopAt, current);
        while (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(planeTopAt)))) >= 0)
        {
            const uint32_t at = g.ld32(planeTopAt), plane = g.ld32(at);
            const uint32_t onAxis = lineCopy + g.ld32(plane);
            f1 = ldf(plane + 0x14u);
            f0 = ldf(onAxis);
            if (lt_s(f0, f1))
            {
                g.st32(at, g.ld32(plane + 8u)); // left only
                continue;
            }
            f0 = ldf(onAxis + 0xCu);
            f1 = ldf(plane + 0x10u);
            g.st32(at, g.ld32(plane + 0xCu)); // right
            if (le_s(f0, f1))
            {
                g.st32(planeTopAt, at + 4u); // and left on top
                g.st32(at + 4u, g.ld32(plane + 8u));
            }
        }

        // a sector
        const uint32_t sector = g.ld32(g.ld32(planeTopAt));
        setReg(ctx, 12, sector); // t4
        const uint32_t data = g.ld32(sector + g.ld32(reg(ctx, 28) - 0x7828u));
        setReg(ctx, 21, data);
        if (data == 0)
            continue;
        g.st32(trianglesAt, g.ld32(sector + 4u));
        const uint32_t vertices = g.ld32(sector + 8u);
        setReg(ctx, 11, vertices); // t3

        // is the line inside the box (start above +0x10, end below +4)?
        bool inside = true;
        for (uint32_t k = 0; k < 3u && inside; ++k)
        {
            f1 = ldf(data + 0x10u + 4u * k);
            f0 = ldf(line + 4u * k);
            inside = le_s(f1, f0);
        }
        for (uint32_t k = 0; k < 3u && inside; ++k)
        {
            f1 = ldf(data + 4u + 4u * k);
            f0 = ldf(line + 0xCu + 4u * k);
            inside = le_s(f0, f1);
        }
        setReg(ctx, 10, bottom); // t2
        if (inside)
        {
            g.st16(root + 2u, 0);
            g.st8(root + 1u, 0xFF);
            g.st32(stackFrame.at(0x120), data);
            if (g.ld16(data + 0x1Eu) == 0)
                g.st8(root + 1u, g.ld8(data + 0x1Cu));
            copyBytes(stackFrame.at(0x124), line, 0x18u);
            copyBytes(stackFrame.at(0x13C), line, 0x18u);
            // the faces the line crosses
            uint32_t flags = 1;
            f1 = ldf(line + 0xCu);
            f0 = ldf(data + 0x10u);
            g.st32(bottom, g.ld32(rootPointerAt));
            if (!lt_s(f0, f1))
                flags = 0;
            f1 = ldf(data + 0x14u);
            f0 = ldf(line + 0x10u);
            if (lt_s(f1, f0))
                flags |= 4;
            f1 = ldf(data + 0x18u);
            f0 = ldf(line + 0x14u);
            if (lt_s(f1, f0))
                flags |= 0x10;
            f1 = ldf(data + 4u);
            f0 = ldf(line);
            if (lt_s(f0, f1))
                flags |= 2;
            f1 = ldf(data + 8u);
            f0 = ldf(line + 4u);
            if (lt_s(f0, f1))
                flags |= 8;
            f1 = ldf(data + 0xCu);
            f0 = ldf(line + 8u);
            if (lt_s(f0, f1))
                flags |= 0x20;
            g.st32(bottom + 4u, flags);
            g.st32(topAt, g.ld32(firstEntryAt));
        }
        else
        {
            g.st32(topAt, g.ld32(bottomPointerAt));
        }
        if (!(bottom < g.ld32(topAt)))
            continue;

        // the sector's collision tree
        g.st32(startCopyAt, stackFrame.at(0x124));
        setReg(ctx, 9, 0xFF); // t1
        g.st32(endCopyAt, stackFrame.at(0x130));
        g.st32(start2CopyAt, stackFrame.at(0x13C));
        g.st32(end2CopyAt, stackFrame.at(0x148));
        do
        {
            uint32_t entry = g.ld32(topAt) - 8u; // pop
            g.st32(topAt, entry);
            uint32_t branch = g.ld32(entry);
            while (g.ld8(branch + 1u) == 0xFFu)
            {
                entry = g.ld32(topAt);
                const uint32_t nodes = g.ld32(g.ld32(stackFrame.at(0x120)) + 0x20u);
                if (g.ld32(entry + 4u) == 0)
                {
                    // no faces to clip: the subtree's whole triangle range, from its leftmost to its rightmost leaf
                    setReg(ctx, 8, g.ld32(stackFrame.at(0x120))); // t0
                    const uint32_t node = nodes + 16u * g.ld16(branch + 2u);
                    uint32_t left = node;
                    while (g.ld8(left + 1u) == 0xFFu)
                        left = nodes + 16u * g.ld16(left + 2u);
                    const uint32_t first = g.ld16(left + 2u);
                    uint32_t right = node + 8u;
                    while (g.ld8(right + 1u) == 0xFFu)
                        right = nodes + 16u * g.ld16(right + 2u) + 8u;
                    g.st16(rangeAt, first);
                    g.st16(rangeAt + 2u, g.ld16(right + 2u) + g.ld8(right + 1u) - first);
                    setReg(ctx, 23, 0);
                    goto leaf;
                }
                {
                    const uint32_t node = nodes + 16u * g.ld16(branch + 2u);
                    const uint32_t axis = g.ld8(node) & 0xCu;
                    f1 = ldf(g.ld32(startCopyAt) + axis);
                    f0 = ldf(node + 0xCu);
                    if (lt_s(f1, f0))
                    {
                        g.st32(entry, node); // the first branch only
                    }
                    else
                    {
                        f1 = ldf(node + 4u);
                        g.st32(entry, node + 8u);
                        f0 = ldf(g.ld32(endCopyAt) + axis);
                        if (le_s(f0, f1))
                        {
                            // both: the first branch pushed on top
                            const uint32_t pushed = entry + 8u;
                            g.st32(pushed, node);
                            f0 = ldf(g.ld32(start2CopyAt) + axis);
                            const uint32_t oldFlags = g.ld32(entry + 4u);
                            g.st32(topAt, pushed);
                            g.st32(pushed + 4u, oldFlags);
                            if (le_s(f1, f0))
                                g.st32(pushed + 4u, oldFlags & ~(2u << (axis >> 1)));
                            f1 = ldf(node + 0xCu);
                            f0 = ldf(g.ld32(end2CopyAt) + axis);
                            if (le_s(f0, f1))
                                g.st32(entry + 4u, g.ld32(entry + 4u) & ~(1u << (axis >> 1)));
                        }
                    }
                }
                branch = g.ld32(g.ld32(topAt));
            }
            setReg(ctx, 23, g.ld32(g.ld32(topAt) + 4u));
            g.st16(rangeAt, g.ld16(branch + 2u));
            g.st16(rangeAt + 2u, g.ld8(branch + 1u));
        leaf:
            uint32_t index = g.ld16(rangeAt);
            auto inRange = [&]() {
                return static_cast<int32_t>(index) < static_cast<int32_t>(g.ld16(rangeAt) + g.ld16(rangeAt + 2u));
            };
            if (inRange())
            {
                ctx->f[21] = 0.0f;
                setReg(ctx, 30, 0xC); // the vertex size
                ctx->f[20] = 1.0f;
            }
            for (; inRange(); index = (index + 1u) & 0xFFFFu)
            {
                setReg(ctx, 20, index);
                const uint32_t remap = g.ld32(data + 0x24u);
                const uint32_t triangleIndex = remap != 0 ? g.ld16(remap + index * 2u) : index;
                setReg(ctx, 19, triangleIndex);
                const uint32_t triangle = g.ld32(trianglesAt) + triangleIndex * 8u;
                const uint32_t p2 = g.ld16(triangle + 4u) * 0xCu + vertices;
                const uint32_t p0 = g.ld16(triangle) * 0xCu + vertices;
                const uint32_t p1 = g.ld16(triangle + 2u) * 0xCu + vertices;
                setReg(ctx, 18, p2);
                setReg(ctx, 16, p0);
                setReg(ctx, 17, p1);
                if (reg(ctx, 23) != 0)
                {
                    saveTemporaries();
                    const uint32_t hit = call(rdram, ctx, runtime, 0x2917A8u, {line, p0, p1, p2});
                    loadTemporaries();
                    if (hit == 0)
                        continue;
                }
                copyBytes(record + 0xCu, p0, 0xCu);
                g.st32(record + 0x18u, triangleIndex);
                g.st32(record + 0x1Cu, p0);
                g.st32(record + 0x20u, p1);
                g.st32(record + 0x24u, p2);
                f7 = sub_s(ldf(p1), f0 = ldf(p0));
                stf(edge1, f7);
                f6 = sub_s(ldf(p1 + 4u), f0 = ldf(p0 + 4u));
                stf(edge1 + 4u, f6);
                f5 = sub_s(ldf(p1 + 8u), f0 = ldf(p0 + 8u));
                stf(edge1 + 8u, f5);
                f2 = sub_s(ldf(p2), f0 = ldf(p0));
                stf(edge2, f2);
                f4 = sub_s(ldf(p2 + 4u), f0 = ldf(p0 + 4u));
                stf(edge2 + 4u, f4);
                f1 = sub_s(ldf(p2 + 8u), f0 = ldf(p0 + 8u));
                stf(edge2 + 8u, f1);
                f0 = mul_s(f6, f1);
                f6 = mul_s(f6, f2);
                f3 = mul_s(f7, f4);
                f2 = mul_s(f5, f2);
                f7 = mul_s(f7, f1);
                f5 = mul_s(f5, f4);
                f3 = sub_s(f3, f6);
                f2 = sub_s(f2, f7);
                f0 = sub_s(f0, f5);
                stf(record + 8u, f3);
                stf(record + 4u, f2);
                stf(record, f0);
                f0 = mul_s(f0, f0);
                f2 = mul_s(f2, f2);
                f3 = mul_s(f3, f3);
                f0 = add_s(add_s(f0, f2), f3);
                f0 = sqrt_s(f0);
                f7 = f0;
                if (lt_s(ctx->f[21], f0))
                    f7 = div_s(ctx->f[20], f0);
                f0 = mul_s(ldf(record), f7);
                f1 = mul_s(ldf(record + 4u), f7);
                f2 = mul_s(ldf(record + 8u), f7);
                stf(record, f0);
                stf(record + 4u, f1);
                stf(record + 8u, f2);
                ctx->f[12] = 0.0f;
                saveTemporaries();
                const uint32_t keep = call(rdram, ctx, runtime, g.ld32(callbackAt),
                                           {line, sector, record, g.ld32(dataAt)});
                loadTemporaries();
                if (keep == 0)
                    return finish();
            }
        } while (bottom < g.ld32(topAt));
    } while (planes < g.ld32(planeTopAt));
    return finish();
}
} // namespace fn_002787d0

// ===== 0x278F88 CollisionWorldForAllSphereHits (was 00278f88_CollisionWorldForAllSphereHits.cpp) =====
// 0x278F88 CollisionWorldForAllSphereHits(world, sphere, context, callback, data): the sphere {centre +0, radius
// +0xC} against every world sector it reaches. Two boxes go on the stack as in 0x27B1F0: the sphere's (+0: centre +
// radius, +0xC: centre - radius) and one grown by the constant at gp-0x7FDC (+0x20 / +0x2C); a copy of the first
// (+0x40) is what the world's plane tree is walked with (as in 0x2787D0: node pointer stack at +0x58, current at
// +0x15C). A sector whose collision data (plugin offset gp-0x7828) the sphere touches has its collision tree walked
// as in 0x27B1F0 (copies of both boxes at +0x164 / +0x17C, entries at +0x19C, current at +0x2A4, box pointers at
// +0x340..+0x34C); a leaf triangle (sector[4] triangles, sector[8] vertices, through the remap) is tested with
// 0x290FA8(sphere, v0, v1, v2, record, &distance) unless the flags are 0, when the record gets the unit normal and the
// distance is the centre's height above the plane. A hit fills the record (+0x2C0: v0 +0xC, triangle index +0x18,
// vertex pointers +0x1C..+0x24) and calls callback(context, sector, record, data) with f12 = distance / radius; a
// callback returning 0 stops. Returns 0.
// PS2RECOMP-QUIRK: c.lt.s / c.le.s on the planes and boxes, sub.s / mul.s / add.s / sqrt.s / div.s as in the game
// (f0-f7, f12, f20-f22).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00278f88 {
PS2X_DECOMP(0x278F88, CollisionWorldForAllSphereHits, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x450);
    const uint32_t world = arg(ctx, 0), sphere = arg(ctx, 1);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    auto copyBytes = [&](uint32_t to, uint32_t from, uint32_t size) { // ldl / ldr / sdl / sdr
        for (uint32_t b = 0; b < size; ++b)
            g.st8(to + b, g.ld8(from + b));
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x3B0, 23}, {0x420, 16}, {0x410, 17}, {0x400, 18},
                                                             {0x3F0, 19}, {0x3E0, 20}, {0x3D0, 21}, {0x3C0, 22},
                                                             {0x3A0, 30}};
    auto saveTemporaries = [&]() { // t2-t5 at +0x350..+0x380 around calls
        for (int i = 0; i < 4; ++i)
            saveRegister(0x350u + 0x10u * i, 10 + i, true);
    };
    auto loadTemporaries = [&]() {
        for (int i = 0; i < 4; ++i)
            loadRegister(0x350u + 0x10u * i, 10 + i, true);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7];
    f0 = 1.0f;
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x390, 31, false);
    stf(stackFrame.at(0x440), ctx->f[22]);
    stf(stackFrame.at(0x438), ctx->f[21]);
    stf(stackFrame.at(0x430), ctx->f[20]);
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x390, 31, false);
        ctx->f[22] = ldf(stackFrame.at(0x440));
        ctx->f[21] = ldf(stackFrame.at(0x438));
        ctx->f[20] = ldf(stackFrame.at(0x430));
        return ret(ctx, 0);
    };
    setReg(ctx, 23, sphere);
    const uint32_t contextAt = stackFrame.at(0x324), callbackAt = stackFrame.at(0x328), dataAt = stackFrame.at(0x32C);
    f7 = ldf(reg(ctx, 28) - 0x7FDCu);
    f4 = ldf(sphere + 0xCu);
    g.st32(contextAt, arg(ctx, 2));
    ctx->f[22] = div_s(f0, f4);
    g.st32(callbackAt, arg(ctx, 3));
    f7 = mul_s(f4, f7);
    g.st32(dataAt, arg(ctx, 4));

    // the sphere's box (+0 high corner, +0xC low corner) and the grown one at +0x20
    auto box = [&](uint32_t at, float r) {
        copyBytes(at, sphere, 0xCu);
        copyBytes(at + 0xCu, at, 0xCu);
        for (uint32_t k = 0; k < 3u; ++k)
        {
            stf(at + 0xCu + 4u * k, sub_s(ldf(at + 0xCu + 4u * k), r));
            stf(at + 4u * k, add_s(ldf(at + 4u * k), r));
        }
        f0 = ldf(at + 8u);
    };
    box(stackFrame.at(0), f4);
    box(stackFrame.at(0x20), f7);
    const uint32_t walkBox = stackFrame.at(0x40);
    copyBytes(walkBox, stackFrame.at(0), 0x18u);

    // the plane tree: a stack of node pointers from +0x58
    const uint32_t planes = stackFrame.at(0x58), planeTopAt = stackFrame.at(0x15C);
    g.st32(planeTopAt, stackFrame.at(0x5C));
    g.st32(planes, g.ld32(world + 0x1Cu));
    const uint32_t rootPointerAt = stackFrame.at(0x334), firstEntryAt = stackFrame.at(0x338);
    const uint32_t bottomPointerAt = stackFrame.at(0x33C);
    g.st32(rootPointerAt, stackFrame.at(0x194));
    g.st32(firstEntryAt, stackFrame.at(0x1A4));
    g.st32(bottomPointerAt, stackFrame.at(0x19C));
    const uint32_t root = stackFrame.at(0x194), bottom = stackFrame.at(0x19C), topAt = stackFrame.at(0x2A4);
    const uint32_t trianglesAt = stackFrame.at(0x330), rangeAt = stackFrame.at(0x2B0);
    const uint32_t record = stackFrame.at(0x2C0), edge1 = stackFrame.at(0x300), edge2 = stackFrame.at(0x310);
    const uint32_t centreToV0 = stackFrame.at(0x2F0), distanceAt = stackFrame.at(0x320);
    const uint32_t lowStartAt = stackFrame.at(0x340), lowEndAt = stackFrame.at(0x344);
    const uint32_t grownStartAt = stackFrame.at(0x348), grownEndAt = stackFrame.at(0x34C);
    do
    {
        const uint32_t current = g.ld32(planeTopAt) - 4u; // pop
        g.st32(planeTopAt, current);
        while (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(planeTopAt)))) >= 0)
        {
            const uint32_t at = g.ld32(planeTopAt), plane = g.ld32(at);
            const uint32_t axis = g.ld32(plane);
            f1 = ldf(plane + 0x14u);
            f0 = ldf(walkBox + axis);
            if (lt_s(f0, f1))
            {
                g.st32(at, g.ld32(plane + 8u)); // left only
                continue;
            }
            f1 = ldf(plane + 0x10u);
            f0 = ldf(walkBox + 0xCu + axis);
            g.st32(at, g.ld32(plane + 0xCu)); // right
            if (le_s(f0, f1))
            {
                g.st32(planeTopAt, at + 4u); // and left on top
                g.st32(at + 4u, g.ld32(plane + 8u));
            }
        }

        // a sector
        const uint32_t sector = g.ld32(g.ld32(planeTopAt));
        setReg(ctx, 13, sector); // t5
        const uint32_t data = g.ld32(sector + g.ld32(reg(ctx, 28) - 0x7828u));
        setReg(ctx, 19, data);
        if (data == 0)
            continue;
        // does the sphere touch the data's box (f6 / f5 / f3 keep its low corner)?
        auto gap = [&](uint32_t k, float &lowCorner) { // the centre's distance outside the box on axis k (f1)
            f0 = ldf(data + 0x10u + 4u * k);
            f2 = ldf(sphere + 4u * k);
            lowCorner = f0;
            if (lt_s(f2, f0))
                return f1 = sub_s(lowCorner, f2);
            f0 = ldf(data + 4u + 4u * k);
            f1 = 0.0f;
            if (lt_s(f0, f2))
                f1 = sub_s(f2, f0);
            return f1;
        };
        gap(0, f6);
        f4 = mul_s(f1, f1);
        gap(1, f5);
        f1 = mul_s(f1, f1);
        f4 = add_s(f4, f1);
        gap(2, f3);
        f1 = mul_s(f1, f1);
        f0 = ldf(sphere + 0xCu);
        f0 = mul_s(f0, f0);
        f1 = add_s(f4, f1);
        if (!le_s(f1, f0))
            continue;
        g.st32(trianglesAt, g.ld32(sector + 4u));
        const uint32_t vertices = g.ld32(sector + 8u);
        setReg(ctx, 12, vertices); // t4

        // is the sphere's box inside the data's box?
        f0 = ldf(stackFrame.at(0));
        bool inside = le_s(f6, f0);
        if (inside)
        {
            f0 = ldf(stackFrame.at(4));
            inside = le_s(f5, f0);
            f0 = ldf(stackFrame.at(8));
        }
        if (inside)
        {
            inside = le_s(f3, f0);
            f0 = ldf(stackFrame.at(0xC));
        }
        for (uint32_t k = 0; k < 3u && inside; ++k)
        {
            f1 = ldf(data + 4u + 4u * k);
            inside = le_s(f0, f1);
            if (k < 2u)
                f0 = ldf(stackFrame.at(0x10u + 4u * k));
        }
        setReg(ctx, 11, bottom); // t3
        if (inside)
        {
            g.st16(root + 2u, 0);
            g.st8(root + 1u, 0xFF);
            g.st32(stackFrame.at(0x160), data);
            if (g.ld16(data + 0x1Eu) == 0)
                g.st8(root + 1u, g.ld8(data + 0x1Cu));
            copyBytes(stackFrame.at(0x164), stackFrame.at(0), 0x18u);
            setReg64(ctx, 9, g.ld64(stackFrame.at(0x10))); // t1: the copy's last doubleword
            copyBytes(stackFrame.at(0x17C), stackFrame.at(0x20), 0x18u);
            // the data box faces the grown box crosses
            uint32_t flags = 0;
            f0 = ldf(stackFrame.at(0x2C));
            g.st32(bottom, g.ld32(rootPointerAt));
            f1 = ldf(data + 0x10u);
            if (lt_s(f1, f0))
                flags = 1;
            f1 = ldf(data + 0x14u);
            f0 = ldf(stackFrame.at(0x30));
            if (lt_s(f1, f0))
                flags |= 4;
            f1 = ldf(data + 0x18u);
            f0 = ldf(stackFrame.at(0x34));
            if (lt_s(f1, f0))
                flags |= 0x10;
            f1 = ldf(data + 4u);
            f0 = ldf(stackFrame.at(0x20));
            if (lt_s(f0, f1))
                flags |= 2;
            f1 = ldf(data + 8u);
            f0 = ldf(stackFrame.at(0x24));
            if (lt_s(f0, f1))
                flags |= 8;
            f1 = ldf(data + 0xCu);
            f0 = ldf(stackFrame.at(0x28));
            if (lt_s(f0, f1))
                flags |= 0x20;
            setReg(ctx, 8, g.ld32(firstEntryAt)); // t0
            g.st32(bottom + 4u, flags);
            g.st32(topAt, g.ld32(firstEntryAt));
        }
        else
        {
            setReg(ctx, 9, g.ld32(bottomPointerAt)); // t1
            g.st32(topAt, g.ld32(bottomPointerAt));
        }
        if (!(bottom < g.ld32(topAt)))
            continue;

        // the sector's collision tree
        g.st32(lowStartAt, stackFrame.at(0x164));
        setReg(ctx, 30, 0xFF);
        g.st32(lowEndAt, stackFrame.at(0x170));
        g.st32(grownStartAt, stackFrame.at(0x17C));
        g.st32(grownEndAt, stackFrame.at(0x188));
        do
        {
            uint32_t entry = g.ld32(topAt) - 8u; // pop
            g.st32(topAt, entry);
            uint32_t branch = g.ld32(entry);
            while (g.ld8(branch + 1u) == 0xFFu)
            {
                entry = g.ld32(topAt);
                const uint32_t nodes = g.ld32(g.ld32(stackFrame.at(0x160)) + 0x20u);
                if (g.ld32(entry + 4u) == 0)
                {
                    // no faces to clip: the subtree's whole triangle range, from its leftmost to its rightmost leaf
                    setReg(ctx, 8, g.ld32(stackFrame.at(0x160))); // t0
                    const uint32_t node = nodes + 16u * g.ld16(branch + 2u);
                    uint32_t left = node;
                    while (g.ld8(left + 1u) == 0xFFu)
                        left = nodes + 16u * g.ld16(left + 2u);
                    const uint32_t first = g.ld16(left + 2u);
                    uint32_t right = node + 8u;
                    while (g.ld8(right + 1u) == 0xFFu)
                        right = nodes + 16u * g.ld16(right + 2u) + 8u;
                    g.st16(rangeAt, first);
                    g.st16(rangeAt + 2u, g.ld16(right + 2u) + g.ld8(right + 1u) - first);
                    setReg(ctx, 22, 0);
                    goto leaf;
                }
                {
                    const uint32_t node = nodes + 16u * g.ld16(branch + 2u);
                    const uint32_t axis = g.ld8(node) & 0xCu;
                    setReg(ctx, 8, g.ld32(lowStartAt)); // t0
                    f1 = ldf(g.ld32(lowStartAt) + axis);
                    f0 = ldf(node + 0xCu);
                    setReg(ctx, 9, g.ld32(lowEndAt)); // t1
                    if (lt_s(f1, f0))
                    {
                        g.st32(entry, node); // the first branch only
                    }
                    else
                    {
                        f1 = ldf(node + 4u);
                        g.st32(entry, node + 8u);
                        f0 = ldf(g.ld32(lowEndAt) + axis);
                        if (le_s(f0, f1))
                        {
                            // both: the first branch pushed on top
                            const uint32_t pushed = entry + 8u;
                            g.st32(pushed, node);
                            f0 = ldf(g.ld32(grownStartAt) + axis);
                            const uint32_t oldFlags = g.ld32(entry + 4u);
                            g.st32(topAt, pushed);
                            g.st32(pushed + 4u, oldFlags);
                            if (le_s(f1, f0))
                                g.st32(pushed + 4u, oldFlags & ~(2u << (axis >> 1)));
                            setReg(ctx, 8, g.ld32(grownEndAt)); // t0
                            f1 = ldf(node + 0xCu);
                            f0 = ldf(g.ld32(grownEndAt) + axis);
                            if (le_s(f0, f1))
                            {
                                setReg(ctx, 9, 1); // t1
                                g.st32(entry + 4u, g.ld32(entry + 4u) & ~(1u << (axis >> 1)));
                            }
                        }
                    }
                }
                branch = g.ld32(g.ld32(topAt));
            }
            setReg(ctx, 22, g.ld32(g.ld32(topAt) + 4u));
            g.st16(rangeAt, g.ld16(branch + 2u));
            g.st16(rangeAt + 2u, g.ld8(branch + 1u));
        leaf:
            uint32_t index = g.ld16(rangeAt);
            auto inRange = [&]() {
                return static_cast<int32_t>(index) < static_cast<int32_t>(g.ld16(rangeAt) + g.ld16(rangeAt + 2u));
            };
            if (inRange())
            {
                ctx->f[21] = 0.0f;
                setReg(ctx, 10, 0xC); // t2: the vertex size
                ctx->f[20] = 1.0f;
            }
            for (; inRange(); index = (index + 1u) & 0xFFFFu)
            {
                setReg(ctx, 20, index);
                const uint32_t remap = g.ld32(data + 0x24u);
                const uint32_t triangleIndex = remap != 0 ? g.ld16(remap + index * 2u) : index;
                setReg(ctx, 21, triangleIndex);
                const uint32_t triangle = g.ld32(trianglesAt) + triangleIndex * 8u;
                const uint32_t p2 = g.ld16(triangle + 4u) * 0xCu + vertices;
                const uint32_t p0 = g.ld16(triangle) * 0xCu + vertices;
                const uint32_t p1 = g.ld16(triangle + 2u) * 0xCu + vertices;
                setReg(ctx, 18, p2);
                setReg(ctx, 16, p0);
                setReg(ctx, 17, p1);
                if (reg(ctx, 22) != 0)
                {
                    saveTemporaries();
                    const uint32_t hit = call(rdram, ctx, runtime, 0x290FA8u, {sphere, p0, p1, p2, record, distanceAt});
                    loadTemporaries();
                    if (hit == 0)
                        continue;
                }
                else
                {
                    // no test: the plane's unit normal, and the centre's height above it
                    f7 = sub_s(ldf(p1), f0 = ldf(p0));
                    stf(edge1, f7);
                    f6 = sub_s(ldf(p1 + 4u), f0 = ldf(p0 + 4u));
                    stf(edge1 + 4u, f6);
                    f5 = sub_s(ldf(p1 + 8u), f0 = ldf(p0 + 8u));
                    stf(edge1 + 8u, f5);
                    f2 = sub_s(ldf(p2), f0 = ldf(p0));
                    stf(edge2, f2);
                    f4 = sub_s(ldf(p2 + 4u), f0 = ldf(p0 + 4u));
                    stf(edge2 + 4u, f4);
                    f1 = sub_s(ldf(p2 + 8u), f0 = ldf(p0 + 8u));
                    stf(edge2 + 8u, f1);
                    f0 = mul_s(f6, f1);
                    f6 = mul_s(f6, f2);
                    f3 = mul_s(f7, f4);
                    f2 = mul_s(f5, f2);
                    f7 = mul_s(f7, f1);
                    f5 = mul_s(f5, f4);
                    f3 = sub_s(f3, f6);
                    f2 = sub_s(f2, f7);
                    f0 = sub_s(f0, f5);
                    stf(record + 8u, f3);
                    stf(record + 4u, f2);
                    stf(record, f0);
                    f0 = mul_s(f0, f0);
                    f2 = mul_s(f2, f2);
                    f3 = mul_s(f3, f3);
                    f0 = add_s(add_s(f0, f2), f3);
                    f0 = sqrt_s(f0);
                    if (lt_s(ctx->f[21], f0))
                        f0 = div_s(ctx->f[20], f0);
                    f4 = mul_s(ldf(record), f0);
                    f5 = mul_s(ldf(record + 4u), f0);
                    f6 = mul_s(ldf(record + 8u), f0);
                    stf(record, f4);
                    stf(record + 4u, f5);
                    stf(record + 8u, f6);
                    f1 = sub_s(ldf(sphere), f0 = ldf(p0));
                    stf(centreToV0, f1);
                    f3 = sub_s(ldf(sphere + 4u), f0 = ldf(p0 + 4u));
                    stf(centreToV0 + 4u, f3);
                    f2 = sub_s(ldf(sphere + 8u), f0 = ldf(p0 + 8u));
                    stf(centreToV0 + 8u, f2);
                    f1 = mul_s(f1, f4);
                    f3 = mul_s(f3, f5);
                    f2 = mul_s(f2, f6);
                    f1 = add_s(add_s(f1, f3), f2);
                    stf(distanceAt, f1);
                }
                f0 = mul_s(ldf(distanceAt), ctx->f[22]);
                stf(distanceAt, f0);
                copyBytes(record + 0xCu, p0, 0xCu);
                setReg(ctx, 8, g.ld32(p0 + 8u)); // t0
                ctx->f[12] = ldf(distanceAt);
                saveTemporaries();
                g.st32(record + 0x18u, triangleIndex);
                g.st32(record + 0x1Cu, p0);
                g.st32(record + 0x20u, p1);
                g.st32(record + 0x24u, p2);
                const uint32_t keep = call(rdram, ctx, runtime, g.ld32(callbackAt),
                                           {g.ld32(contextAt), sector, record, g.ld32(dataAt)});
                loadTemporaries();
                if (keep == 0)
                    return finish();
            }
        } while (bottom < g.ld32(topAt));
    } while (planes < g.ld32(planeTopAt));
    return finish();
}
} // namespace fn_00278f88

// ===== 0x279968 GeometryForAllLineIntersections (was 00279968_GeometryForAllLineIntersections.cpp) =====
// 0x279968 GeometryForAllLineIntersections(geometry, line, context, callback, data): for each of the geometry's
// triangles (geometry[0x10] of them, 8 bytes at geometry[0x2C]: three u16 vertex indices into the first morph target's
// 12-byte vertices, (geometry[0x5C])[0x14]) that the line {start +0, end +0xC} crosses, calls callback(context, record,
// data) with f12 = the line parameter of the hit. The test is the usual edge / cross-product one, inline: direction d
// = end - start (+0 on the stack), edges e1 = v1 - v0 (+0x40) and e2 = v2 - v0 (+0x50), p = d x e2 (+0x70), det = e1 .
// p must be above the constant at gp-0x7FD8; with low = -det * (the constant at gp-0x7FD4) and high = det - low, s =
// start - v0 (+0x60) and q = s x e1 (+0x80): u = s . p in [low, high], v = d . q with v >= low and u + v <= high, t =
// e2 . q in [low, high]; f12 = t / det. The record (+0x10) gets the unit normal (e1 x e2 of the edges again, +0x90 /
// +0xA0, normalised when its length is above 0), v0 (+0xC), the triangle index (+0x18) and the vertex pointers (+0x1C /
// +0x20 / +0x24); the callback also sees a3 = v0's z bits. A callback returning 0 stops. Returns geometry[0x2C] when
// there are no triangles, else 0.
// PS2RECOMP-QUIRK: sub.s / mul.s / add.s / neg.s / div.s / sqrt.s / c.lt.s / c.le.s as in the game (f0-f12, f20-f23).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00279968 {
PS2X_DECOMP(0x279968, GeometryForAllLineIntersections, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x170);
    const uint32_t geometry = arg(ctx, 0), line = arg(ctx, 1), context = arg(ctx, 2), callback = arg(ctx, 3);
    const uint32_t data = arg(ctx, 4);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x140, 16}, {0x100, 20}, {0xE0, 22}, {0xD0, 23},
                                                             {0xC0, 30}, {0x130, 17}, {0x120, 18}, {0x110, 19},
                                                             {0xF0, 21}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0xB0, 31, false);
    for (int n = 23; n >= 20; --n)
        stf(stackFrame.at(0x150u + 8u * (n - 20)), ctx->f[n]);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0xB0, 31, false);
        for (int n = 23; n >= 20; --n)
            ctx->f[n] = ldf(stackFrame.at(0x150u + 8u * (n - 20)));
        return ret(ctx, value);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7], &f8 = ctx->f[8], &f9 = ctx->f[9], &f10 = ctx->f[10], &f11 = ctx->f[11];
    float &f12 = ctx->f[12];
    setReg(ctx, 16, line);
    setReg(ctx, 20, geometry);
    setReg(ctx, 22, callback);
    setReg(ctx, 23, data);
    setReg(ctx, 30, context);

    const uint32_t direction = stackFrame.at(0), record = stackFrame.at(0x10), edge1 = stackFrame.at(0x40);
    const uint32_t edge2 = stackFrame.at(0x50), fromV0 = stackFrame.at(0x60), p = stackFrame.at(0x70);
    const uint32_t q = stackFrame.at(0x80), normalEdge1 = stackFrame.at(0x90), normalEdge2 = stackFrame.at(0xA0);
    f3 = ldf(line);
    f1 = sub_s(ldf(line + 0xCu), f3);
    f4 = ldf(line + 4u);
    f3 = ldf(line + 8u);
    f2 = sub_s(ldf(line + 0x10u), f4);
    stf(direction, f1);
    f0 = sub_s(ldf(line + 0x14u), f3);
    stf(direction + 4u, f2);
    stf(direction + 8u, f0);
    const uint32_t vertices = g.ld32(g.ld32(geometry + 0x5Cu) + 0x14u);
    setReg(ctx, 19, vertices);
    setReg(ctx, 18, 0);
    const int32_t count = static_cast<int32_t>(g.ld32(geometry + 0x10u));
    uint32_t triangle = g.ld32(geometry + 0x2Cu);
    if (count <= 0)
        return finish(triangle);
    ctx->f[23] = ldf(reg(ctx, 28) - 0x7FD8u);
    ctx->f[22] = ldf(reg(ctx, 28) - 0x7FD4u);
    setReg(ctx, 21, 0xC);
    ctx->f[21] = 0.0f;
    ctx->f[20] = 1.0f;
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(geometry + 0x10u)); ++i, triangle += 8u)
    {
        setReg(ctx, 18, i);
        setReg(ctx, 17, triangle);
        const uint32_t p0 = g.ld16(triangle) * 0xCu + vertices, p1 = g.ld16(triangle + 2u) * 0xCu + vertices;
        const uint32_t p2 = g.ld16(triangle + 4u) * 0xCu + vertices;
        f8 = sub_s(ldf(p1), f0 = ldf(p0));
        stf(edge1, f8);
        f10 = sub_s(ldf(p1 + 4u), f0 = ldf(p0 + 4u));
        stf(edge1 + 4u, f10);
        f9 = sub_s(ldf(p1 + 8u), f0 = ldf(p0 + 8u));
        stf(edge1 + 8u, f9);
        f4 = sub_s(ldf(p2), f0 = ldf(p0));
        stf(edge2, f4);
        f6 = sub_s(ldf(p2 + 4u), f0 = ldf(p0 + 4u));
        stf(edge2 + 4u, f6);
        f1 = sub_s(ldf(p2 + 8u), f0 = ldf(p0 + 8u));
        stf(edge2 + 8u, f1);
        // p = d x e2, det = e1 . p
        f5 = ldf(direction + 4u);
        f2 = ldf(direction + 8u);
        f7 = mul_s(f5, f4);
        f0 = ldf(direction);
        f5 = mul_s(f5, f1);
        f4 = mul_s(f2, f4);
        f3 = mul_s(f0, f6);
        f2 = mul_s(f2, f6);
        f0 = mul_s(f0, f1);
        f6 = sub_s(f3, f7);
        f5 = sub_s(f5, f2);
        f4 = sub_s(f4, f0);
        stf(p + 8u, f6);
        stf(p, f5);
        stf(p + 4u, f4);
        f8 = mul_s(f8, f5);
        f10 = mul_s(f10, f4);
        f9 = mul_s(f9, f6);
        f8 = add_s(f8, f10);
        f8 = add_s(f8, f9);
        if (!lt_s(ctx->f[23], f8))
            continue;
        f0 = neg_s(f8);
        f10 = mul_s(f0, ctx->f[22]); // low
        f11 = sub_s(f8, f10);        // high
        // u = s . p
        f2 = sub_s(ldf(line), f0 = ldf(p0));
        f3 = ldf(line + 4u);
        f1 = ldf(line + 8u);
        stf(fromV0, f2);
        f3 = sub_s(f3, f0 = ldf(p0 + 4u));
        stf(fromV0 + 4u, f3);
        f1 = sub_s(f1, f0 = ldf(p0 + 8u));
        stf(fromV0 + 8u, f1);
        f2 = mul_s(f2, f5);
        f3 = mul_s(f3, f4);
        f1 = mul_s(f1, f6);
        f2 = add_s(f2, f3);
        f9 = add_s(f2, f1);
        const bool uIn = le_s(f10, f9) && le_s(f9, f11);
        f3 = ldf(fromV0 + 8u);
        if (!uIn)
            continue;
        // q = s x e1, v = d . q
        f4 = ldf(edge1 + 4u);
        f2 = ldf(fromV0 + 4u);
        f7 = ldf(edge1 + 8u);
        f5 = mul_s(f3, f4);
        f0 = ldf(fromV0);
        f1 = ldf(edge1);
        f6 = mul_s(f2, f7);
        f4 = mul_s(f0, f4);
        f2 = mul_s(f2, f1);
        f3 = mul_s(f3, f1);
        f0 = mul_s(f0, f7);
        f6 = sub_s(f6, f5);
        f4 = sub_s(f4, f2);
        f3 = sub_s(f3, f0);
        stf(q, f6);
        stf(q + 8u, f4);
        stf(q + 4u, f3);
        f0 = ldf(direction);
        f2 = ldf(direction + 4u);
        f0 = mul_s(f0, f6);
        f1 = ldf(direction + 8u);
        f2 = mul_s(f2, f3);
        f1 = mul_s(f1, f4);
        f0 = add_s(f0, f2);
        f0 = add_s(f0, f1);
        bool vIn = false;
        if (le_s(f10, f0))
        {
            f0 = add_s(f9, f0);
            vIn = le_s(f0, f11);
        }
        f0 = ldf(q);
        if (!vIn)
            continue;
        // t = e2 . q
        f2 = ldf(edge2);
        f3 = ldf(edge2 + 4u);
        f4 = ldf(q + 4u);
        f2 = mul_s(f2, f0);
        f1 = ldf(edge2 + 8u);
        f3 = mul_s(f3, f4);
        f0 = ldf(q + 8u);
        f1 = mul_s(f1, f0);
        f2 = add_s(f2, f3);
        f2 = add_s(f2, f1);
        const bool low = le_s(f10, f2);
        f12 = f2;
        if (!(low && le_s(f2, f11)))
            continue;
        f12 = div_s(f12, f8);

        // the record
        for (uint32_t b = 0; b < 0xCu; ++b) // ldl / ldr + lw
            g.st8(record + 0xCu + b, g.ld8(p0 + b));
        g.st32(record + 0x18u, i);
        g.st32(record + 0x1Cu, p0);
        g.st32(record + 0x20u, p1);
        g.st32(record + 0x24u, p2);
        f7 = sub_s(ldf(p1), f0 = ldf(p0));
        stf(normalEdge1, f7);
        f6 = sub_s(ldf(p1 + 4u), f0 = ldf(p0 + 4u));
        stf(normalEdge1 + 4u, f6);
        f5 = sub_s(ldf(p1 + 8u), f0 = ldf(p0 + 8u));
        stf(normalEdge1 + 8u, f5);
        f2 = sub_s(ldf(p2), f0 = ldf(p0));
        stf(normalEdge2, f2);
        f4 = sub_s(ldf(p2 + 4u), f0 = ldf(p0 + 4u));
        stf(normalEdge2 + 4u, f4);
        f1 = sub_s(ldf(p2 + 8u), f0 = ldf(p0 + 8u));
        stf(normalEdge2 + 8u, f1);
        f0 = mul_s(f6, f1);
        f6 = mul_s(f6, f2);
        f3 = mul_s(f7, f4);
        f2 = mul_s(f5, f2);
        f7 = mul_s(f7, f1);
        f5 = mul_s(f5, f4);
        f3 = sub_s(f3, f6);
        f2 = sub_s(f2, f7);
        f0 = sub_s(f0, f5);
        stf(record + 8u, f3);
        stf(record + 4u, f2);
        stf(record, f0);
        f0 = mul_s(f0, f0);
        f2 = mul_s(f2, f2);
        f3 = mul_s(f3, f3);
        f0 = add_s(f0, f2);
        f0 = add_s(f0, f3);
        f0 = sqrt_s(f0);
        f4 = f0;
        if (lt_s(ctx->f[21], f0))
            f4 = div_s(ctx->f[20], f0);
        f0 = mul_s(ldf(record), f4);
        f1 = mul_s(ldf(record + 4u), f4);
        f2 = mul_s(ldf(record + 8u), f4);
        stf(record, f0);
        stf(record + 4u, f1);
        stf(record + 8u, f2);
        setReg(ctx, 7, g.ld32(p0 + 8u)); // lw a3 from the vertex copy
        if (call(rdram, ctx, runtime, callback, {context, record, data}) == 0)
            return finish(0);
    }
    return finish(0);
}
} // namespace fn_00279968

// ===== 0x279DF8 GeometryForAllLineHits (was 00279df8_GeometryForAllLineHits.cpp) =====
// 0x279DF8 GeometryForAllLineHits(geometry, line, callback, data): for each of the geometry's triangles
// (geometry[0x10] of them, 8 bytes at geometry[0x2C]: three u16 vertex indices into the first morph target's
// 12-byte vertices, (geometry[0x5C])[0x14]) that 0x2917A8(line, v0, v1, v2) says the line hits, fills a record on
// the stack {normal +0 (the edges' cross product (v1 - v0) x (v2 - v0), normalised when its length is above 0),
// v0 +0xC, triangle index +0x18, the vertex pointers +0x1C / +0x20 / +0x24, the edges +0x30 / +0x40} and calls
// callback(line, record, data) with f12 = 0; a callback returning 0 stops. Returns the triangle count when it is 0
// or less, else 0.
// PS2RECOMP-QUIRK: the normal uses sub.s / mul.s / add.s / sqrt.s / div.s (f0-f7, f12, f20 = 1, f21 = 0 as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00279df8 {
PS2X_DECOMP(0x279DF8, GeometryForAllLineHits, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x110); // the record at +0, callback / data at +0x50 / +0x54
    const uint32_t geometry = arg(ctx, 0), line = arg(ctx, 1);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    // the game's prologue saves (sq / sd / swc1 into its frame) and epilogue loads: callees can see them
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0xB0, 20}, {0x90, 22}, {0x80, 23}, {0xF0, 16}, {0xE0, 17},
                                                             {0xD0, 18}, {0xC0, 19}, {0xA0, 21}, {0x70, 30}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x60, 31, false);
    stf(stackFrame.at(0x108), ctx->f[21]);
    stf(stackFrame.at(0x100), ctx->f[20]);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x60, 31, false);
        ctx->f[21] = ldf(stackFrame.at(0x108));
        ctx->f[20] = ldf(stackFrame.at(0x100));
        return ret(ctx, value);
    };
    const uint32_t record = stackFrame.at(0);
    g.st32(stackFrame.at(0x50), arg(ctx, 2));
    g.st32(stackFrame.at(0x54), arg(ctx, 3));
    setReg(ctx, 20, 0);
    setReg(ctx, 22, geometry);
    setReg(ctx, 23, line);

    const uint32_t vertices = g.ld32(g.ld32(geometry + 0x5Cu) + 0x14u);
    setReg(ctx, 21, vertices);
    const int32_t count = static_cast<int32_t>(g.ld32(geometry + 0x10u));
    if (count <= 0)
        return finish(static_cast<uint32_t>(count));
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7];
    ctx->f[21] = 0.0f;
    ctx->f[20] = 1.0f;
    setReg(ctx, 30, 0xC);
    uint32_t triangle = g.ld32(geometry + 0x2Cu);
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(geometry + 0x10u)); ++i, triangle += 8u)
    {
        setReg(ctx, 20, i);
        setReg(ctx, 19, triangle);
        const uint32_t p0 = g.ld16(triangle) * 0xCu + vertices, p1 = g.ld16(triangle + 2u) * 0xCu + vertices;
        const uint32_t p2 = g.ld16(triangle + 4u) * 0xCu + vertices;
        setReg(ctx, 16, p0);
        setReg(ctx, 17, p1);
        setReg(ctx, 18, p2);
        if (call(rdram, ctx, runtime, 0x2917A8u, {line, p0, p1, p2}) == 0)
            continue;
        for (uint32_t b = 0; b < 0xCu; ++b) // ldl / ldr + lw
            g.st8(record + 0xCu + b, g.ld8(p0 + b));
        g.st32(record + 0x18u, i);
        g.st32(record + 0x1Cu, p0);
        g.st32(record + 0x20u, p1);
        g.st32(record + 0x24u, p2);
        f7 = sub_s(ldf(p1), ldf(p0));
        stf(record + 0x30u, f7);
        f6 = sub_s(ldf(p1 + 4u), ldf(p0 + 4u));
        stf(record + 0x34u, f6);
        f5 = sub_s(ldf(p1 + 8u), ldf(p0 + 8u));
        stf(record + 0x38u, f5);
        f2 = sub_s(ldf(p2), ldf(p0));
        stf(record + 0x40u, f2);
        f4 = sub_s(ldf(p2 + 4u), ldf(p0 + 4u));
        stf(record + 0x44u, f4);
        f1 = sub_s(ldf(p2 + 8u), ldf(p0 + 8u));
        stf(record + 0x48u, f1);
        f0 = mul_s(f6, f1);
        f6 = mul_s(f6, f2);
        f3 = mul_s(f7, f4);
        f2 = mul_s(f5, f2);
        f7 = mul_s(f7, f1);
        f5 = mul_s(f5, f4);
        f3 = sub_s(f3, f6);
        f2 = sub_s(f2, f7);
        f0 = sub_s(f0, f5);
        stf(record + 8u, f3);
        stf(record + 4u, f2);
        stf(record + 0u, f0);
        f0 = mul_s(f0, f0);
        f2 = mul_s(f2, f2);
        f3 = mul_s(f3, f3);
        f0 = add_s(f0, f2);
        f0 = add_s(f0, f3);
        f0 = sqrt_s(f0);
        f7 = f0;
        if (lt_s(ctx->f[21], f0))
            f7 = div_s(ctx->f[20], f0);
        f0 = ldf(record);
        f1 = ldf(record + 4u);
        f2 = ldf(record + 8u);
        f0 = mul_s(f0, f7);
        f1 = mul_s(f1, f7);
        f2 = mul_s(f2, f7);
        stf(record, f0);
        stf(record + 4u, f1);
        stf(record + 8u, f2);
        ctx->f[12] = 0.0f;
        if (call(rdram, ctx, runtime, g.ld32(stackFrame.at(0x50)), {line, record, g.ld32(stackFrame.at(0x54))}) == 0)
            return finish(0);
    }
    return finish(0);
}
} // namespace fn_00279df8

// ===== 0x27A030 CollisionGeometryForAllLineIntersections (was 0027a030_CollisionGeometryForAllLineIntersections.cpp) =====
// 0x27A030 CollisionGeometryForAllLineIntersections(geometry, line, context, callback, data): the line {start +0,
// end +0xC} against a geometry's triangles through its collision tree (the collision data at the plugin offset
// gp-0x782C, laid out as for 0x27AB90; without one it is 0x279968(geometry, line, context, callback, data)). The line
// is clipped to the data's box grown by an epsilon per axis (gp-0x7FD0 times the larger |start| / |end| on that axis)
// as a parameter range [tmin, tmax] within [0, 1]; a stack of {branch, tmin, tmax} entries (12 bytes, +0x4C on the
// stack, the top at +0x1D8) then splits the range at each node (its two planes +4 / +0xC, grown by the epsilon, on
// axis byte & 0xC) into the branches it reaches. Each triangle of a leaf (vertices of the first morph target, 12
// bytes, through the remap) is intersected the Moller-Trumbore way: determinant above gp-0x7FCC, u, v, u + v and t
// within [-det * k, det + det * k] (k = gp-0x7FC8); a hit fills a record (+0x260: unit normal, v0 +0xC, triangle
// index +0x18, vertex pointers +0x1C..+0x24) and calls callback(context, record, data) with f12 = t / det; a callback
// returning 0 stops. Returns 0 if the line misses the box or a callback stops it, else the stack bottom less 0xC.
// PS2RECOMP-QUIRK: c.eq.s / c.lt.s / c.le.s, abs.s / max.s / neg.s, sub.s / mul.s / add.s / sqrt.s / div.s as in the
// game (f0-f12, f20-f23).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0027a030 {
PS2X_DECOMP(0x27A030, CollisionGeometryForAllLineIntersections, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x380);
    const uint32_t geometry = arg(ctx, 0), line = arg(ctx, 1);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x350, 16}, {0x2F0, 22}, {0x2E0, 23}, {0x2D0, 30},
                                                             {0x340, 17}, {0x320, 19}, {0x310, 20}, {0x300, 21},
                                                             {0x330, 18}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x2C0, 31, false);
    stf(stackFrame.at(0x378), ctx->f[23]);
    stf(stackFrame.at(0x370), ctx->f[22]);
    stf(stackFrame.at(0x368), ctx->f[21]);
    stf(stackFrame.at(0x360), ctx->f[20]);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x2C0, 31, false);
        ctx->f[23] = ldf(stackFrame.at(0x378));
        ctx->f[22] = ldf(stackFrame.at(0x370));
        ctx->f[21] = ldf(stackFrame.at(0x368));
        ctx->f[20] = ldf(stackFrame.at(0x360));
        return ret(ctx, value);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7], &f8 = ctx->f[8], &f9 = ctx->f[9], &f10 = ctx->f[10], &f11 = ctx->f[11];
    const uint32_t context = arg(ctx, 2), callback = arg(ctx, 3), data = arg(ctx, 4);
    setReg(ctx, 16, line);
    setReg(ctx, 22, context);
    setReg(ctx, 23, callback);
    setReg(ctx, 30, data);

    const uint32_t collision = g.ld32(geometry + g.ld32(reg(ctx, 28) - 0x782Cu));
    setReg(ctx, 18, collision);
    if (collision == 0)
        return finish(call(rdram, ctx, runtime, 0x279968u, {geometry, line, context, callback, data}));

    // the line's direction (+0), its start (+0x14) and direction again (+0x20), the inverse direction (+0x2C, 0 for
    // a 0 component) and the epsilons (+0x38)
    const uint32_t direction = stackFrame.at(0), start = stackFrame.at(0x14), delta = stackFrame.at(0x20);
    const uint32_t inverse = stackFrame.at(0x2C), epsilon = stackFrame.at(0x38);
    for (uint32_t k = 0; k < 3u; ++k)
        stf(direction + 4u * k, sub_s(ldf(line + 0xCu + 4u * k), ldf(line + 4u * k)));
    f0 = sub_s(ldf(line + 0x14u), ldf(line + 8u));
    const uint32_t vertices = g.ld32(g.ld32(geometry + 0x5Cu) + 0x14u);
    setReg(ctx, 21, vertices);
    const uint32_t trianglesAt = stackFrame.at(0x2B0);
    g.st32(trianglesAt, g.ld32(geometry + 0x2Cu));
    g.st32(stackFrame.at(0x10), collision);
    const uint32_t root = stackFrame.at(0x44);
    g.st8(root + 1u, 0xFF);
    g.st16(root + 2u, 0);
    if (g.ld16(collision + 0x1Eu) == 0)
        g.st8(root + 1u, g.ld8(collision + 0x1Cu));
    for (uint32_t b = 0; b < 0xCu; ++b) // ldl / ldr + lw
        g.st8(start + b, g.ld8(line + b));
    f4 = sub_s(ldf(line + 0xCu), ldf(line));
    f2 = sub_s(ldf(line + 0x10u), ldf(line + 4u));
    stf(delta, f4);
    f0 = sub_s(ldf(line + 0x14u), ldf(line + 8u));
    stf(delta + 4u, f2);
    stf(delta + 8u, f0);
    f0 = 0.0f;
    if (!eq_s(f4, f0))
        f0 = div_s(1.0f, f4);
    f1 = ldf(delta + 4u);
    f2 = 0.0f;
    stf(inverse, f0);
    f0 = eq_s(f1, f2) ? f2 : div_s(1.0f, f1);
    f1 = ldf(delta + 8u);
    f2 = 0.0f;
    stf(inverse + 4u, f0);
    f6 = eq_s(f1, f2) ? f2 : div_s(1.0f, f1);
    f0 = abs_s(ldf(line + 0xCu));
    f3 = abs_s(ldf(line));
    f5 = abs_s(ldf(line + 0x10u));
    f4 = abs_s(ldf(line + 4u));
    f1 = abs_s(ldf(line + 0x14u));
    f3 = max_s(f3, f0);
    f2 = abs_s(ldf(line + 8u));
    stf(inverse + 8u, f6);
    f4 = max_s(f4, f5);
    f2 = max_s(f2, f1);
    f0 = ldf(reg(ctx, 28) - 0x7FD0u);
    f2 = mul_s(f2, f0);
    f3 = mul_s(f3, f0);
    f4 = mul_s(f4, f0);
    stf(epsilon + 8u, f2);
    stf(epsilon, f3);
    stf(epsilon + 4u, f4);

    // the first entry: the root over [0, 1]
    const uint32_t bottom = stackFrame.at(0x4C), topAt = stackFrame.at(0x1D8);
    const uint32_t tMinAt = bottom + 4u, tMaxAt = bottom + 8u;
    f6 = 1.0f;
    g.st32(tMinAt, 0);
    stf(tMaxAt, f6);
    g.st32(bottom, root);
    g.st32(topAt, stackFrame.at(0x58));
    // the data's box grown by the epsilons: low corner +0x1EC, high corner +0x1E0
    const uint32_t low = stackFrame.at(0x1EC), high = stackFrame.at(0x1E0);
    f5 = sub_s(ldf(collision + 0x10u), f3);
    stf(low, f5);
    f0 = sub_s(ldf(collision + 0x14u), f4);
    stf(low + 4u, f0);
    f1 = sub_s(ldf(collision + 0x18u), f2);
    stf(low + 8u, f1);
    f3 = add_s(ldf(collision + 4u), f3);
    stf(high, f3);
    f0 = add_s(ldf(collision + 8u), f4);
    stf(high + 4u, f0);
    f1 = add_s(ldf(collision + 0xCu), f2);
    stf(high + 8u, f1);

    // clip [tmin, tmax] to the box, axis by axis
    bool hits;
    f2 = ldf(inverse);
    f4 = ldf(tMinAt);
    f0 = ldf(start);
    if (eq_s(f2, f4))
    {
        hits = le_s(f5, f0) && le_s(f0, f3);
    }
    else
    {
        f1 = sub_s(f3, f0);
        f0 = sub_s(f5, f0);
        f1 = mul_s(f2, f1);
        f2 = mul_s(f2, f0);
        f0 = f2;
        if (lt_s(f1, f2))
        {
            f2 = f1; // the near one
            f1 = f0; // the far one
        }
        hits = le_s(f4, f1) && le_s(f2, f6);
        if (hits)
        {
            f0 = f2;
            if (le_s(f2, f4))
                f0 = f4;
            f3 = ldf(tMaxAt);
            f2 = f1;
            stf(tMinAt, f0);
            if (le_s(f3, f1))
                f2 = f3;
            stf(tMaxAt, f2);
        }
    }
    for (uint32_t k = 1; k < 3u && hits; ++k)
    {
        f3 = ldf(inverse + 4u * k);
        f0 = 0.0f;
        f1 = ldf(start + 4u * k);
        if (eq_s(f3, f0))
        {
            f0 = ldf(low + 4u * k);
            hits = false;
            if (le_s(f0, f1))
            {
                f0 = ldf(high + 4u * k);
                hits = le_s(f1, f0);
            }
            continue;
        }
        f0 = f1;
        f1 = sub_s(ldf(low + 4u * k), f0);
        f2 = sub_s(ldf(high + 4u * k), f0);
        f1 = mul_s(f3, f1);
        f3 = mul_s(f3, f2);
        f0 = f1;
        if (lt_s(f3, f1))
        {
            f1 = f3; // the near one
            f3 = f0; // the far one
        }
        f0 = ldf(tMinAt);
        f4 = f0;
        hits = false;
        if (le_s(f0, f3))
        {
            f0 = ldf(tMaxAt);
            hits = le_s(f1, f0);
        }
        if (!hits)
            break;
        f0 = f1;
        if (le_s(f1, f4))
            f0 = f4;
        f2 = ldf(tMaxAt);
        f1 = f3;
        stf(tMinAt, f0);
        if (le_s(f2, f3))
            f1 = f2;
        stf(tMaxAt, f1);
    }
    setReg(ctx, 19, bottom);
    if (!hits)
        g.st32(topAt, bottom);

    const uint32_t rangeAt = stackFrame.at(0x200), record = stackFrame.at(0x260);
    const uint32_t edge1 = stackFrame.at(0x210), edge2 = stackFrame.at(0x220), toStart = stackFrame.at(0x230);
    const uint32_t pVector = stackFrame.at(0x240), qVector = stackFrame.at(0x250);
    const uint32_t normalEdge1 = stackFrame.at(0x290), normalEdge2 = stackFrame.at(0x2A0);
    if (!(bottom < g.ld32(topAt)))
        return finish(0);
    do
    {
        uint32_t entry = g.ld32(topAt) - 0xCu; // pop
        g.st32(topAt, entry);
        setReg(ctx, 8, 0xFF);
        if (g.ld8(g.ld32(entry) + 1u) == 0xFFu)
        {
            const uint32_t nodes = g.ld32(g.ld32(stackFrame.at(0x10)) + 0x20u);
            setReg(ctx, 11, delta);   // t3
            ctx->f[7] = 0.0f;
            setReg(ctx, 10, start);   // t2
            setReg(ctx, 12, nodes);   // t4
            setReg(ctx, 9, epsilon);  // t1
            setReg(ctx, 8, inverse);  // t0
            setReg(ctx, 13, 0xFF);    // t5
            do
            {
                entry = g.ld32(topAt);
                const uint32_t node = nodes + 16u * g.ld16(g.ld32(entry) + 2u);
                const uint32_t axis = g.ld8(node) & 0xCu;
                f0 = ldf(delta + axis);
                f3 = ldf(entry + 8u);
                f4 = ldf(entry + 4u);
                const bool forward = lt_s(f7, f0);
                f3 = mul_s(f3, f0);
                f5 = ldf(start + axis);
                f4 = mul_s(f4, f0);
                f2 = ldf(epsilon + axis);
                f1 = ldf(node + 0xCu);
                f0 = ldf(node + 4u);
                f3 = add_s(f5, f3);          // the position at tmax
                f1 = sub_s(f1, f2);          // the plane at +0xC, less the epsilon
                f2 = add_s(f0, f2);          // the plane at +4, plus the epsilon
                f5 = add_s(f5, f4);          // the position at tmin
                const uint32_t pushed = entry + 0xCu;
                if (forward)
                {
                    if (lt_s(f3, f1))
                        g.st32(entry, node);                  // the first branch only
                    else if (lt_s(f2, f5))
                        g.st32(entry, node + 8u);             // the second branch only
                    else
                    {
                        // both: the first branch pushed on top up to the +4 plane, the second from the +0xC plane
                        f0 = ldf(entry + 4u);
                        const bool cut = lt_s(f2, f3);
                        f6 = ldf(inverse + axis);
                        f4 = ldf(entry + 8u);
                        g.st32(pushed, node);
                        stf(pushed + 4u, f0);
                        g.st32(topAt, pushed);
                        stf(pushed + 8u, f4);
                        if (cut)
                        {
                            f0 = sub_s(f2, f3);
                            f0 = mul_s(f6, f0);
                            f0 = add_s(f4, f0);
                            stf(pushed + 8u, f0);
                        }
                        g.st32(entry, node + 8u);
                        if (lt_s(f5, f1))
                        {
                            f0 = sub_s(f1, f5);
                            f1 = ldf(entry + 4u);
                            f0 = mul_s(f6, f0);
                            f1 = add_s(f1, f0);
                            stf(entry + 4u, f1);
                        }
                    }
                }
                else
                {
                    if (lt_s(f2, f3))
                        g.st32(entry, node + 8u);             // the second branch only
                    else if (lt_s(f5, f1))
                        g.st32(entry, node);                  // the first branch only
                    else
                    {
                        // both: the second branch pushed on top up to the +0xC plane, the first from the +4 plane
                        f0 = ldf(entry + 4u);
                        f6 = ldf(inverse + axis);
                        const bool cut = lt_s(f3, f1);
                        f4 = ldf(entry + 8u);
                        g.st32(pushed, node + 8u);
                        stf(pushed + 4u, f0);
                        g.st32(topAt, pushed);
                        stf(pushed + 8u, f4);
                        if (cut)
                        {
                            f0 = sub_s(f1, f3);
                            f0 = mul_s(f6, f0);
                            f0 = add_s(f4, f0);
                            stf(pushed + 8u, f0);
                        }
                        g.st32(entry, node);
                        if (lt_s(f2, f5))
                        {
                            f0 = sub_s(f2, f5);
                            f1 = ldf(entry + 4u);
                            f0 = mul_s(f6, f0);
                            f1 = add_s(f1, f0);
                            stf(entry + 4u, f1);
                        }
                    }
                }
            } while (g.ld8(g.ld32(g.ld32(topAt)) + 1u) == 0xFFu);
        }

        // a leaf: its triangles
        const uint32_t leaf = g.ld32(g.ld32(topAt));
        g.st16(rangeAt, g.ld16(leaf + 2u));
        g.st16(rangeAt + 2u, g.ld8(leaf + 1u));
        uint32_t index = g.ld16(rangeAt);
        auto inRange = [&]() {
            return static_cast<int32_t>(index) < static_cast<int32_t>(g.ld16(rangeAt) + g.ld16(rangeAt + 2u));
        };
        if (inRange())
        {
            ctx->f[23] = ldf(reg(ctx, 28) - 0x7FCCu);
            setReg(ctx, 20, 0xC);
            ctx->f[22] = ldf(reg(ctx, 28) - 0x7FC8u);
            ctx->f[21] = 0.0f;
            ctx->f[20] = 1.0f;
        }
        for (; inRange(); index = (index + 1u) & 0xFFFFu)
        {
            setReg(ctx, 17, index);
            const uint32_t remap = g.ld32(collision + 0x24u);
            const uint32_t triangleIndex = remap != 0 ? g.ld16(remap + index * 2u) : index;
            setReg(ctx, 7, triangleIndex); // a3
            setReg(ctx, 9, g.ld32(trianglesAt)); // t1
            const uint32_t triangle = g.ld32(trianglesAt) + triangleIndex * 8u;
            const uint32_t p2 = g.ld16(triangle + 4u) * 0xCu + vertices, p0 = g.ld16(triangle) * 0xCu + vertices;
            const uint32_t p1 = g.ld16(triangle + 2u) * 0xCu + vertices;
            // the edges, P = direction x edge2 and the determinant
            f7 = sub_s(ldf(p1), f0 = ldf(p0));
            stf(edge1, f7);
            f10 = sub_s(ldf(p1 + 4u), f0 = ldf(p0 + 4u));
            stf(edge1 + 4u, f10);
            f8 = sub_s(ldf(p1 + 8u), f0 = ldf(p0 + 8u));
            stf(edge1 + 8u, f8);
            f4 = sub_s(ldf(p2), f0 = ldf(p0));
            stf(edge2, f4);
            f6 = sub_s(ldf(p2 + 4u), f0 = ldf(p0 + 4u));
            stf(edge2 + 4u, f6);
            f1 = sub_s(ldf(p2 + 8u), f0 = ldf(p0 + 8u));
            stf(edge2 + 8u, f1);
            f5 = ldf(direction + 4u);
            f2 = ldf(direction + 8u);
            f9 = mul_s(f5, f4);
            f0 = ldf(direction);
            f5 = mul_s(f5, f1);
            f4 = mul_s(f2, f4);
            f3 = mul_s(f0, f6);
            f2 = mul_s(f2, f6);
            f0 = mul_s(f0, f1);
            f6 = sub_s(f3, f9);
            f5 = sub_s(f5, f2);
            f4 = sub_s(f4, f0);
            stf(pVector + 8u, f6);
            stf(pVector, f5);
            stf(pVector + 4u, f4);
            f7 = mul_s(f7, f5);
            f10 = mul_s(f10, f4);
            f8 = mul_s(f8, f6);
            f7 = add_s(f7, f10);
            f10 = add_s(f7, f8); // the determinant
            if (!lt_s(ctx->f[23], f10))
                continue;
            f0 = neg_s(f10);
            f9 = mul_s(f0, ctx->f[22]); // the lower bound
            f11 = sub_s(f10, f9);       // the upper bound
            // u from T = start - v0
            f2 = sub_s(ldf(line), f0 = ldf(p0));
            f3 = ldf(line + 4u);
            f1 = ldf(line + 8u);
            stf(toStart, f2);
            f3 = sub_s(f3, f0 = ldf(p0 + 4u));
            stf(toStart + 4u, f3);
            f1 = sub_s(f1, f0 = ldf(p0 + 8u));
            stf(toStart + 8u, f1);
            f2 = mul_s(f2, f5);
            f3 = mul_s(f3, f4);
            f1 = mul_s(f1, f6);
            f2 = add_s(f2, f3);
            f8 = add_s(f2, f1); // u
            const bool uInside = le_s(f9, f8) && le_s(f8, f11);
            f3 = ldf(toStart + 8u);
            if (!uInside)
                continue;
            // v from Q = T x edge1
            f4 = ldf(edge1 + 4u);
            f2 = ldf(toStart + 4u);
            f7 = ldf(edge1 + 8u);
            f5 = mul_s(f3, f4);
            f0 = ldf(toStart);
            f1 = ldf(edge1);
            f6 = mul_s(f2, f7);
            f4 = mul_s(f0, f4);
            f2 = mul_s(f2, f1);
            f3 = mul_s(f3, f1);
            f0 = mul_s(f0, f7);
            f6 = sub_s(f6, f5);
            f4 = sub_s(f4, f2);
            f3 = sub_s(f3, f0);
            stf(qVector, f6);
            stf(qVector + 8u, f4);
            stf(qVector + 4u, f3);
            f2 = mul_s(ldf(direction), f6);
            f1 = mul_s(ldf(direction + 4u), f3);
            f0 = mul_s(ldf(direction + 8u), f4);
            f2 = add_s(f2, f1);
            f0 = add_s(f2, f0); // v
            bool vInside = false;
            if (le_s(f9, f0))
            {
                f0 = add_s(f8, f0); // u + v
                vInside = le_s(f0, f11);
            }
            f0 = ldf(qVector);
            if (!vInside)
                continue;
            // t from edge2 . Q
            f3 = ldf(edge2);
            f2 = ldf(edge2 + 4u);
            f4 = ldf(qVector + 4u);
            f3 = mul_s(f3, f0);
            f1 = ldf(edge2 + 8u);
            f2 = mul_s(f2, f4);
            f0 = ldf(qVector + 8u);
            f1 = mul_s(f1, f0);
            f3 = add_s(f3, f2);
            f3 = add_s(f3, f1);
            ctx->f[12] = f3;
            if (!(le_s(f9, f3) && le_s(f3, f11)))
                continue;
            ctx->f[12] = div_s(ctx->f[12], f10);

            // the hit record
            for (uint32_t b = 0; b < 0xCu; ++b) // ldl / ldr + lw
                g.st8(record + 0xCu + b, g.ld8(p0 + b));
            setReg(ctx, 8, g.ld32(p0 + 8u)); // t0
            g.st32(record + 0x18u, triangleIndex);
            g.st32(record + 0x1Cu, p0);
            g.st32(record + 0x20u, p1);
            g.st32(record + 0x24u, p2);
            f7 = sub_s(ldf(p1), f0 = ldf(p0));
            stf(normalEdge1, f7);
            f6 = sub_s(ldf(p1 + 4u), f0 = ldf(p0 + 4u));
            stf(normalEdge1 + 4u, f6);
            f5 = sub_s(ldf(p1 + 8u), f0 = ldf(p0 + 8u));
            stf(normalEdge1 + 8u, f5);
            f2 = sub_s(ldf(p2), f0 = ldf(p0));
            stf(normalEdge2, f2);
            f4 = sub_s(ldf(p2 + 4u), f0 = ldf(p0 + 4u));
            stf(normalEdge2 + 4u, f4);
            f1 = sub_s(ldf(p2 + 8u), f0 = ldf(p0 + 8u));
            stf(normalEdge2 + 8u, f1);
            f0 = mul_s(f6, f1);
            f6 = mul_s(f6, f2);
            f3 = mul_s(f7, f4);
            f2 = mul_s(f5, f2);
            f7 = mul_s(f7, f1);
            f5 = mul_s(f5, f4);
            f3 = sub_s(f3, f6);
            f2 = sub_s(f2, f7);
            f0 = sub_s(f0, f5);
            stf(record + 8u, f3);
            stf(record + 4u, f2);
            stf(record, f0);
            f0 = mul_s(f0, f0);
            f2 = mul_s(f2, f2);
            f3 = mul_s(f3, f3);
            f0 = add_s(add_s(f0, f2), f3);
            f0 = sqrt_s(f0);
            f4 = f0;
            if (lt_s(ctx->f[21], f0))
                f4 = div_s(ctx->f[20], f0);
            f0 = mul_s(ldf(record), f4);
            f1 = mul_s(ldf(record + 4u), f4);
            f2 = mul_s(ldf(record + 8u), f4);
            stf(record, f0);
            stf(record + 4u, f1);
            stf(record + 8u, f2);
            setReg(ctx, 6, data);
            if (call(rdram, ctx, runtime, callback, {context, record}) == 0)
                return finish(0);
        }
    } while (bottom < g.ld32(topAt));
    return finish(g.ld32(topAt) - 0xCu); // the game's v0 is left at the popped entry's address
}
} // namespace fn_0027a030

// ===== 0x27AB90 CollisionGeometryForAllLineHits (was 0027ab90_CollisionGeometryForAllLineHits.cpp) =====
// 0x27AB90 CollisionGeometryForAllLineHits(geometry, line, callback, data): the line {start +0, end +0xC} against a
// geometry's triangles through its collision tree (the collision data at the plugin offset gp-0x782C; without one
// it is 0x279DF8(geometry, line, callback, data)). The data: box (+4 / +0x10, the line must lie between them to use
// the tree), root {count byte +0x1C, has-children hword +0x1E}, nodes (+0x20: 16 bytes, {axis byte +0 (offset & 0xC),
// value +4, value +0xC} and two branches {+1: 0xFF = a node, else a triangle count; +2: node index / first
// triangle}), triangle remap (+0x24, u16 or none). A stack of {branch, clip flags} entries (+0x3C on the stack, the
// current entry's address kept at +0x144, the bottom at +0x1BC) starts with the root and the flags of the box faces
// the line crosses (bit 2*axis: end beyond the low face, bit 2*axis+1: start below the high face). A node sends the
// entry to the branch(es) the line's start / end reach on its axis (both: the second pushed with the flags for the
// face it no longer crosses cleared); an entry without flags takes the node's whole triangle range at once. Each
// triangle of a leaf (vertices of the first morph target, 12 bytes) is tested with 0x2917A8(line, v0, v1, v2) unless
// the flags are 0, and a hit fills a record (+0x160: unit normal, v0 +0xC, triangle index +0x18, vertex pointers
// +0x1C..+0x24) for callback(line, record, data) with f12 = 0; a callback returning 0 stops. Returns 0.
// PS2RECOMP-QUIRK: c.le.s / c.lt.s on the boxes and planes, sub.s / mul.s / add.s / sqrt.s / div.s for the normal
// (f0-f7, f20 = 1, f21 = 0 as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0027ab90 {
PS2X_DECOMP(0x27AB90, CollisionGeometryForAllLineHits, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x290);
    const uint32_t geometry = arg(ctx, 0), line = arg(ctx, 1);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x220, 21}, {0x270, 16}, {0x260, 17}, {0x250, 18},
                                                             {0x240, 19}, {0x230, 20}, {0x200, 23}, {0x1F0, 30},
                                                             {0x210, 22}};
    const uint32_t callbackAt = stackFrame.at(0x1B0), dataAt = stackFrame.at(0x1B4);
    const uint32_t trianglesAt = stackFrame.at(0x1B8), bottomAt = stackFrame.at(0x1BC);
    const uint32_t topAt = stackFrame.at(0x144), rangeAt = stackFrame.at(0x150);
    for (const auto &r : kSaved)
        if (r.n != 22)
            saveRegister(r.offset, r.n, true);
    saveRegister(0x1E0, 31, false);
    stf(stackFrame.at(0x288), ctx->f[21]);
    stf(stackFrame.at(0x280), ctx->f[20]);
    g.st32(callbackAt, arg(ctx, 2));
    g.st32(dataAt, arg(ctx, 3));
    saveRegister(0x210, 22, true);
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x1E0, 31, false);
        ctx->f[21] = ldf(stackFrame.at(0x288));
        ctx->f[20] = ldf(stackFrame.at(0x280));
        retVoid(ctx);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7];

    const uint32_t data = g.ld32(geometry + g.ld32(reg(ctx, 28) - 0x782Cu));
    setReg(ctx, 22, data);
    setReg(ctx, 21, line);
    if (data == 0)
    {
        const uint32_t v0 = call(rdram, ctx, runtime, 0x279DF8u, {geometry, line, g.ld32(callbackAt), g.ld32(dataAt)});
        finish();
        setReg(ctx, 2, v0);
        return;
    }
    g.st32(trianglesAt, g.ld32(geometry + 0x2Cu));
    const uint32_t vertices = g.ld32(g.ld32(geometry + 0x5Cu) + 0x14u);
    setReg(ctx, 9, vertices); // t1

    // is the line inside the box (start above +0x10, end below +4)?
    const uint32_t bottom = stackFrame.at(0x3C);
    bool inside = true;
    for (uint32_t k = 0; k < 3u && inside; ++k)
    {
        f1 = ldf(data + 0x10u + 4u * k);
        f0 = ldf(line + 4u * k);
        inside = le_s(f1, f0);
    }
    for (uint32_t k = 0; k < 3u && inside; ++k)
    {
        f1 = ldf(data + 4u + 4u * k);
        f0 = ldf(line + 0xCu + 4u * k);
        inside = le_s(f0, f1);
    }
    const uint32_t root = stackFrame.at(0x34);
    if (inside)
    {
        g.st16(root + 2u, 0);
        g.st8(root + 1u, 0xFF);
        g.st32(stackFrame.at(0), data);
        if (g.ld16(data + 0x1Eu) == 0)
            g.st8(root + 1u, g.ld8(data + 0x1Cu));
        for (uint32_t b = 0; b < 0x18u; ++b)
        {
            g.st8(stackFrame.at(4) + b, g.ld8(line + b));
            g.st8(stackFrame.at(0x1C) + b, g.ld8(line + b));
        }
        g.st32(bottom, root);
        // the faces the line crosses
        uint32_t flags = 0;
        f1 = ldf(line + 0xCu);
        f0 = ldf(data + 0x10u);
        if (lt_s(f0, f1))
            flags = 1;
        f1 = ldf(data + 0x14u);
        f0 = ldf(line + 0x10u);
        if (lt_s(f1, f0))
            flags |= 4;
        f1 = ldf(data + 0x18u);
        f0 = ldf(line + 0x14u);
        if (lt_s(f1, f0))
            flags |= 0x10;
        f1 = ldf(data + 4u);
        f0 = ldf(line);
        if (lt_s(f0, f1))
            flags |= 2;
        f1 = ldf(data + 8u);
        f0 = ldf(line + 4u);
        if (lt_s(f0, f1))
            flags |= 8;
        f1 = ldf(data + 0xCu);
        f0 = ldf(line + 8u);
        if (lt_s(f0, f1))
            flags |= 0x20;
        g.st32(bottom + 4u, flags);
        g.st32(topAt, bottom + 8u);
        g.st32(bottomAt, bottom);
    }
    else
    {
        g.st32(topAt, bottom);
        g.st32(bottomAt, bottom);
    }
    setReg(ctx, 30, 0xFF);
    const uint32_t record = stackFrame.at(0x160), edge1 = stackFrame.at(0x190), edge2 = stackFrame.at(0x1A0);
    while (g.ld32(bottomAt) < g.ld32(topAt))
    {
        uint32_t entry = g.ld32(topAt) - 8u; // pop
        g.st32(topAt, entry);
        uint32_t branch = g.ld32(entry);
        uint32_t flags;
        while (g.ld8(branch + 1u) == 0xFFu)
        {
            entry = g.ld32(topAt);
            const uint32_t nodes = g.ld32(g.ld32(stackFrame.at(0)) + 0x20u);
            if (g.ld32(entry + 4u) == 0)
            {
                // no faces to clip: the subtree's whole triangle range, from its leftmost to its rightmost leaf
                const uint32_t node = nodes + 16u * g.ld16(branch + 2u);
                uint32_t left = node;
                while (g.ld8(left + 1u) == 0xFFu)
                    left = nodes + 16u * g.ld16(left + 2u);
                const uint32_t first = g.ld16(left + 2u);
                uint32_t right = node + 8u;
                while (g.ld8(right + 1u) == 0xFFu)
                    right = nodes + 16u * g.ld16(right + 2u) + 8u;
                g.st16(rangeAt, first);
                g.st16(rangeAt + 2u, g.ld16(right + 2u) + g.ld8(right + 1u) - first);
                setReg(ctx, 23, 0);
                goto leaf;
            }
            {
                const uint32_t node = nodes + 16u * g.ld16(branch + 2u);
                const uint32_t axis = g.ld8(node) & 0xCu;
                const uint32_t onAxis = stackFrame.at(axis);
                f1 = ldf(node + 0xCu);
                f0 = ldf(onAxis + 4u); // the start
                if (lt_s(f0, f1))
                {
                    g.st32(entry, node); // the first branch only
                }
                else
                {
                    f1 = ldf(node + 4u);
                    f0 = ldf(onAxis + 0x10u); // the end
                    g.st32(entry, node + 8u);
                    if (le_s(f0, f1))
                    {
                        // both: the first branch pushed on top
                        f0 = ldf(onAxis + 0x1Cu);
                        const uint32_t pushed = entry + 8u;
                        const uint32_t oldFlags = g.ld32(entry + 4u);
                        g.st32(pushed, node);
                        g.st32(topAt, pushed);
                        g.st32(pushed + 4u, oldFlags);
                        if (le_s(f1, f0))
                            g.st32(pushed + 4u, oldFlags & ~(2u << (axis >> 1)));
                        f1 = ldf(node + 0xCu);
                        f0 = ldf(onAxis + 0x28u);
                        if (le_s(f0, f1))
                            g.st32(entry + 4u, g.ld32(entry + 4u) & ~(1u << (axis >> 1)));
                    }
                }
            }
            branch = g.ld32(g.ld32(topAt));
        }
        flags = g.ld32(g.ld32(topAt) + 4u);
        setReg(ctx, 23, flags);
        g.st16(rangeAt, g.ld16(branch + 2u));
        g.st16(rangeAt + 2u, g.ld8(branch + 1u));
    leaf:
        uint32_t index = g.ld16(rangeAt);
        auto inRange = [&]() {
            return static_cast<int32_t>(index) < static_cast<int32_t>(g.ld16(rangeAt) + g.ld16(rangeAt + 2u));
        };
        if (inRange())
        {
            ctx->f[21] = 0.0f;
            setReg(ctx, 8, 0xC); // t0: the vertex size
            ctx->f[20] = 1.0f;
        }
        for (; inRange(); index = (index + 1u) & 0xFFFFu)
        {
            setReg(ctx, 20, index);
            const uint32_t remap = g.ld32(data + 0x24u);
            const uint32_t triangleIndex = remap != 0 ? g.ld16(remap + index * 2u) : index;
            setReg(ctx, 19, triangleIndex);
            const uint32_t triangle = g.ld32(trianglesAt) + triangleIndex * 8u;
            const uint32_t p2 = g.ld16(triangle + 4u) * 0xCu + vertices, p0 = g.ld16(triangle) * 0xCu + vertices;
            const uint32_t p1 = g.ld16(triangle + 2u) * 0xCu + vertices;
            setReg(ctx, 18, p2);
            setReg(ctx, 16, p0);
            setReg(ctx, 17, p1);
            if (reg(ctx, 23) != 0)
            {
                saveRegister(0x1C0, 8, true);
                saveRegister(0x1D0, 9, true);
                const uint32_t hit = call(rdram, ctx, runtime, 0x2917A8u, {line, p0, p1, p2});
                loadRegister(0x1C0, 8, true);
                loadRegister(0x1D0, 9, true);
                if (hit == 0)
                    continue;
            }
            for (uint32_t b = 0; b < 0xCu; ++b) // ldl / ldr + lw
                g.st8(record + 0xCu + b, g.ld8(p0 + b));
            g.st32(record + 0x18u, triangleIndex);
            g.st32(record + 0x1Cu, p0);
            g.st32(record + 0x20u, p1);
            g.st32(record + 0x24u, p2);
            f7 = sub_s(ldf(p1), f0 = ldf(p0));
            stf(edge1, f7);
            f6 = sub_s(ldf(p1 + 4u), f0 = ldf(p0 + 4u));
            stf(edge1 + 4u, f6);
            f5 = sub_s(ldf(p1 + 8u), f0 = ldf(p0 + 8u));
            stf(edge1 + 8u, f5);
            f2 = sub_s(ldf(p2), f0 = ldf(p0));
            stf(edge2, f2);
            f4 = sub_s(ldf(p2 + 4u), f0 = ldf(p0 + 4u));
            stf(edge2 + 4u, f4);
            f1 = sub_s(ldf(p2 + 8u), f0 = ldf(p0 + 8u));
            stf(edge2 + 8u, f1);
            f0 = mul_s(f6, f1);
            f6 = mul_s(f6, f2);
            f3 = mul_s(f7, f4);
            f2 = mul_s(f5, f2);
            f7 = mul_s(f7, f1);
            f5 = mul_s(f5, f4);
            f3 = sub_s(f3, f6);
            f2 = sub_s(f2, f7);
            f0 = sub_s(f0, f5);
            stf(record + 8u, f3);
            stf(record + 4u, f2);
            stf(record, f0);
            f0 = mul_s(f0, f0);
            f2 = mul_s(f2, f2);
            f3 = mul_s(f3, f3);
            f0 = add_s(add_s(f0, f2), f3);
            f0 = sqrt_s(f0);
            f7 = f0;
            if (lt_s(ctx->f[21], f0))
                f7 = div_s(ctx->f[20], f0);
            f0 = mul_s(ldf(record), f7);
            f1 = mul_s(ldf(record + 4u), f7);
            f2 = mul_s(ldf(record + 8u), f7);
            stf(record, f0);
            stf(record + 4u, f1);
            stf(record + 8u, f2);
            ctx->f[12] = 0.0f;
            const uint32_t callback = g.ld32(callbackAt);
            saveRegister(0x1C0, 8, true);
            saveRegister(0x1D0, 9, true);
            const uint32_t keep = call(rdram, ctx, runtime, callback, {line, record, g.ld32(dataAt), callback});
            loadRegister(0x1C0, 8, true);
            loadRegister(0x1D0, 9, true);
            if (keep == 0)
            {
                finish();
                setReg(ctx, 2, 0);
                return;
            }
        }
    }
    finish();
    setReg(ctx, 2, 0);
}
} // namespace fn_0027ab90

// ===== 0x27B1F0 CollisionGeometryForAllSphereHits (was 0027b1f0_CollisionGeometryForAllSphereHits.cpp) =====
// 0x27B1F0 CollisionGeometryForAllSphereHits(geometry, sphere, context, callback, data): the sphere {centre +0,
// radius +0xC} against a geometry's triangles through its collision tree (the collision data at the plugin offset
// gp-0x782C, laid out as for 0x27AB90). Returns 0 at once when the sphere misses the data's box (squared distance from
// the centre to the box over radius squared). Two boxes go on the stack: the sphere's box (+0: centre + radius, +0xC:
// centre - radius) and one grown by the constant at gp-0x7FC4 (+0x20 / +0x2C); copies of both (+0x44 / +0x5C) are what
// the tree walk reads, through pointers kept at +0x248..+0x254. The walk is the one of 0x27AB90: a stack of {branch,
// clip flags} entries (+0x7C, current entry at +0x184, bottom at +0x258), the flags from the grown box against the data
// box, an entry without flags taking its subtree's whole triangle range. A leaf triangle (vertices of the first morph
// target, 12 bytes) is tested with 0x290FA8(sphere, v0, v1, v2, record, &distance) unless the flags are 0, when the
// record gets the unit normal and the distance is the centre's height above the triangle's plane. A hit fills the
// record (+0x1A0: v0 +0xC, triangle index +0x18, vertex pointers +0x1C..+0x24) and calls callback(context, record,
// data) with f12 = distance / radius; a callback returning 0 stops. Returns 0.
// Without collision data: every triangle (geometry[0x10] of them) through 0x290FA8 and the callback the same way (the
// record at +0x200, the distance at +0x234); returns the triangle pointer geometry[0x2C] when there are none.
// PS2RECOMP-QUIRK: c.lt.s / c.le.s on the boxes and planes, sub.s / mul.s / add.s / sqrt.s / div.s as in the game
// (f0-f7, f12, f20-f22).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0027b1f0 {
PS2X_DECOMP(0x27B1F0, CollisionGeometryForAllSphereHits, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x340);
    const uint32_t geometry = arg(ctx, 0), sphere = arg(ctx, 1);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    auto copy12 = [&](uint32_t to, uint32_t from) { // ldl / ldr + lw
        for (uint32_t b = 0; b < 0xCu; ++b)
            g.st8(to + b, g.ld8(from + b));
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x290, 30}, {0x2A0, 23}, {0x310, 16}, {0x300, 17},
                                                             {0x2F0, 18}, {0x2E0, 19}, {0x2C0, 21}, {0x2B0, 22},
                                                             {0x2D0, 20}};
    const uint32_t contextAt = stackFrame.at(0x238), callbackAt = stackFrame.at(0x23C), dataAt = stackFrame.at(0x240);
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x280, 31, false);
    stf(stackFrame.at(0x330), ctx->f[22]);
    stf(stackFrame.at(0x328), ctx->f[21]);
    stf(stackFrame.at(0x320), ctx->f[20]);
    g.st32(contextAt, arg(ctx, 2));
    g.st32(callbackAt, arg(ctx, 3));
    g.st32(dataAt, arg(ctx, 4));
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x280, 31, false);
        ctx->f[22] = ldf(stackFrame.at(0x330));
        ctx->f[21] = ldf(stackFrame.at(0x328));
        ctx->f[20] = ldf(stackFrame.at(0x320));
        return ret(ctx, value);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7];
    setReg(ctx, 30, geometry);
    setReg(ctx, 23, sphere);

    const uint32_t data = g.ld32(geometry + g.ld32(reg(ctx, 28) - 0x782Cu));
    setReg(ctx, 20, data);
    if (data == 0)
    {
        // no collision data: every triangle
        setReg(ctx, 20, 0);
        f1 = ldf(sphere + 0xCu);
        const uint32_t vertices = g.ld32(g.ld32(geometry + 0x5Cu) + 0x14u);
        setReg(ctx, 21, vertices);
        ctx->f[20] = div_s(f0 = 1.0f, f1);
        const uint32_t triangles = g.ld32(geometry + 0x2Cu);
        if (static_cast<int32_t>(g.ld32(geometry + 0x10u)) <= 0)
            return finish(triangles);
        const uint32_t record = stackFrame.at(0x200), distanceAt = stackFrame.at(0x234);
        setReg(ctx, 22, 0xC);
        uint32_t triangle = triangles;
        for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(geometry + 0x10u));
             ++i, triangle += 8u)
        {
            setReg(ctx, 20, i);
            setReg(ctx, 17, triangle);
            const uint32_t p0 = g.ld16(triangle) * 0xCu + vertices, p1 = g.ld16(triangle + 2u) * 0xCu + vertices;
            const uint32_t p2 = g.ld16(triangle + 4u) * 0xCu + vertices;
            setReg(ctx, 16, p0);
            setReg(ctx, 19, p1);
            setReg(ctx, 18, p2);
            const uint32_t hit = call(rdram, ctx, runtime, 0x290FA8u, {sphere, p0, p1, p2, record, distanceAt});
            f0 = ldf(distanceAt);
            if (hit == 0)
                continue;
            f0 = mul_s(f0, ctx->f[20]);
            stf(distanceAt, f0);
            copy12(record + 0xCu, p0);
            ctx->f[12] = ldf(distanceAt);
            g.st32(record + 0x1Cu, p0);
            g.st32(record + 0x20u, p1);
            g.st32(record + 0x24u, p2);
            g.st32(record + 0x18u, i);
            if (call(rdram, ctx, runtime, g.ld32(callbackAt), {g.ld32(contextAt), record, g.ld32(dataAt),
                                                                 g.ld32(p0 + 8u)}) == 0)
                return finish(0);
        }
        return finish(0);
    }

    // does the sphere touch the data's box?
    auto gap = [&](uint32_t k) { // the centre's distance outside the box on axis k (f0)
        f1 = ldf(sphere + 4u * k);
        f2 = ldf(data + 0x10u + 4u * k);
        if (lt_s(f1, f2))
            return f0 = sub_s(f2, f1);
        f2 = ldf(data + 4u + 4u * k);
        f0 = 0.0f;
        if (lt_s(f2, f1))
            f0 = sub_s(f1, f2);
        return f0;
    };
    gap(0);
    f3 = mul_s(f0, f0);
    gap(1);
    f0 = mul_s(f0, f0);
    f3 = add_s(f3, f0);
    gap(2);
    f0 = mul_s(f0, f0);
    f7 = ldf(sphere + 0xCu);
    f1 = mul_s(f7, f7);
    f0 = add_s(f3, f0);
    if (!le_s(f0, f1))
        return finish(0);

    ctx->f[22] = div_s(f0 = 1.0f, f7);
    f6 = mul_s(f7, ldf(reg(ctx, 28) - 0x7FC4u));
    // the sphere's box (+0 high corner, +0xC low corner) and the grown one at +0x20
    auto box = [&](uint32_t at, float r) {
        copy12(at, sphere);
        copy12(at + 0xCu, at);
        for (uint32_t k = 0; k < 3u; ++k)
        {
            stf(at + 0xCu + 4u * k, sub_s(ldf(at + 0xCu + 4u * k), r));
            stf(at + 4u * k, add_s(ldf(at + 4u * k), r));
        }
        f0 = ldf(at + 8u);
    };
    box(stackFrame.at(0), f7);
    box(stackFrame.at(0x20), f6);
    const uint32_t vertices = g.ld32(g.ld32(geometry + 0x5Cu) + 0x14u);
    const uint32_t trianglesAt = stackFrame.at(0x244);
    g.st32(trianglesAt, g.ld32(geometry + 0x2Cu));
    setReg(ctx, 30, g.ld32(geometry + 0x2Cu));
    setReg(ctx, 11, vertices); // t3

    const uint32_t topAt = stackFrame.at(0x184), bottomAt = stackFrame.at(0x258), rangeAt = stackFrame.at(0x190);
    const uint32_t bottom = stackFrame.at(0x7C), root = stackFrame.at(0x74);
    // is the sphere's box inside the data's box (the loads run one ahead, as in the game)?
    bool inside = true;
    f0 = ldf(stackFrame.at(0));
    for (uint32_t k = 0; k < 3u && inside; ++k)
    {
        inside = le_s(ldf(data + 0x10u + 4u * k), f0);
        f0 = ldf(stackFrame.at(4u + 4u * k));
    }
    for (uint32_t k = 0; k < 3u && inside; ++k)
    {
        inside = le_s(f0, ldf(data + 4u + 4u * k));
        if (k < 2u)
            f0 = ldf(stackFrame.at(0x10u + 4u * k));
    }
    if (inside)
    {
        g.st16(root + 2u, 0);
        g.st8(root + 1u, 0xFF);
        g.st32(stackFrame.at(0x40), data);
        if (g.ld16(data + 0x1Eu) == 0)
            g.st8(root + 1u, g.ld8(data + 0x1Cu));
        for (uint32_t b = 0; b < 0x18u; ++b)
        {
            g.st8(stackFrame.at(0x44) + b, g.ld8(stackFrame.at(0) + b));
            g.st8(stackFrame.at(0x5C) + b, g.ld8(stackFrame.at(0x20) + b));
        }
        g.st32(bottom, root);
        // the data box faces the grown box crosses
        uint32_t flags = 0;
        f0 = ldf(stackFrame.at(0x2C));
        if (lt_s(ldf(data + 0x10u), f0))
            flags = 1;
        f0 = ldf(stackFrame.at(0x30));
        if (lt_s(ldf(data + 0x14u), f0))
            flags |= 4;
        f0 = ldf(stackFrame.at(0x34));
        if (lt_s(ldf(data + 0x18u), f0))
            flags |= 0x10;
        f0 = ldf(stackFrame.at(0x20));
        if (lt_s(f0, ldf(data + 4u)))
            flags |= 2;
        f0 = ldf(stackFrame.at(0x24));
        if (lt_s(f0, ldf(data + 8u)))
            flags |= 8;
        f0 = ldf(stackFrame.at(0x28));
        if (lt_s(f0, ldf(data + 0xCu)))
            flags |= 0x20;
        f1 = ldf(data + 0xCu);
        g.st32(bottom + 4u, flags);
        g.st32(topAt, bottom + 8u);
        g.st32(bottomAt, bottom);
    }
    else
    {
        g.st32(topAt, bottom);
        g.st32(bottomAt, bottom);
    }
    setReg(ctx, 8, stackFrame.at(0x44)); // t0
    if (!(g.ld32(bottomAt) < g.ld32(topAt)))
        return finish(0);

    const uint32_t lowStartAt = stackFrame.at(0x248), lowEndAt = stackFrame.at(0x24C);
    const uint32_t grownStartAt = stackFrame.at(0x250), grownEndAt = stackFrame.at(0x254);
    g.st32(lowStartAt, stackFrame.at(0x44));
    setReg(ctx, 30, 0xFF);
    g.st32(lowEndAt, stackFrame.at(0x50));
    g.st32(grownStartAt, stackFrame.at(0x5C));
    g.st32(grownEndAt, stackFrame.at(0x68));
    const uint32_t record = stackFrame.at(0x1A0), edge1 = stackFrame.at(0x1E0), edge2 = stackFrame.at(0x1F0);
    const uint32_t centreToV0 = stackFrame.at(0x1D0), distanceAt = stackFrame.at(0x230);
    do
    {
        uint32_t entry = g.ld32(topAt) - 8u; // pop
        g.st32(topAt, entry);
        uint32_t branch = g.ld32(entry);
        while (g.ld8(branch + 1u) == 0xFFu)
        {
            entry = g.ld32(topAt);
            const uint32_t nodes = g.ld32(g.ld32(stackFrame.at(0x40)) + 0x20u);
            if (g.ld32(entry + 4u) == 0)
            {
                // no faces to clip: the subtree's whole triangle range, from its leftmost to its rightmost leaf
                setReg(ctx, 8, g.ld32(stackFrame.at(0x40)));
                const uint32_t node = nodes + 16u * g.ld16(branch + 2u);
                uint32_t left = node;
                while (g.ld8(left + 1u) == 0xFFu)
                    left = nodes + 16u * g.ld16(left + 2u);
                const uint32_t first = g.ld16(left + 2u);
                uint32_t right = node + 8u;
                while (g.ld8(right + 1u) == 0xFFu)
                    right = nodes + 16u * g.ld16(right + 2u) + 8u;
                g.st16(rangeAt, first);
                g.st16(rangeAt + 2u, g.ld16(right + 2u) + g.ld8(right + 1u) - first);
                setReg(ctx, 22, 0);
                goto leaf;
            }
            {
                const uint32_t node = nodes + 16u * g.ld16(branch + 2u);
                const uint32_t axis = g.ld8(node) & 0xCu;
                f1 = ldf(g.ld32(lowStartAt) + axis);
                f0 = ldf(node + 0xCu);
                setReg(ctx, 8, g.ld32(lowEndAt));
                if (lt_s(f1, f0))
                {
                    g.st32(entry, node); // the first branch only
                }
                else
                {
                    f1 = ldf(node + 4u);
                    g.st32(entry, node + 8u);
                    f0 = ldf(g.ld32(lowEndAt) + axis);
                    if (le_s(f0, f1))
                    {
                        // both: the first branch pushed on top
                        const uint32_t pushed = entry + 8u;
                        g.st32(pushed, node);
                        f0 = ldf(g.ld32(grownStartAt) + axis);
                        const uint32_t oldFlags = g.ld32(entry + 4u);
                        g.st32(topAt, pushed);
                        g.st32(pushed + 4u, oldFlags);
                        if (le_s(f1, f0))
                            g.st32(pushed + 4u, oldFlags & ~(2u << (axis >> 1)));
                        setReg(ctx, 8, g.ld32(grownEndAt));
                        f1 = ldf(node + 0xCu);
                        f0 = ldf(g.ld32(grownEndAt) + axis);
                        if (le_s(f0, f1))
                            g.st32(entry + 4u, g.ld32(entry + 4u) & ~(1u << (axis >> 1)));
                    }
                }
            }
            branch = g.ld32(g.ld32(topAt));
        }
        setReg(ctx, 22, g.ld32(g.ld32(topAt) + 4u));
        g.st16(rangeAt, g.ld16(branch + 2u));
        g.st16(rangeAt + 2u, g.ld8(branch + 1u));
    leaf:
        uint32_t index = g.ld16(rangeAt);
        auto inRange = [&]() {
            return static_cast<int32_t>(index) < static_cast<int32_t>(g.ld16(rangeAt) + g.ld16(rangeAt + 2u));
        };
        if (inRange())
        {
            ctx->f[21] = 0.0f;
            setReg(ctx, 10, 0xC); // t2: the vertex size
            ctx->f[20] = 1.0f;
        }
        for (; inRange(); index = (index + 1u) & 0xFFFFu)
        {
            setReg(ctx, 19, index);
            const uint32_t remap = g.ld32(data + 0x24u);
            const uint32_t triangleIndex = remap != 0 ? g.ld16(remap + index * 2u) : index;
            setReg(ctx, 21, triangleIndex);
            const uint32_t triangle = g.ld32(trianglesAt) + triangleIndex * 8u;
            const uint32_t p2 = g.ld16(triangle + 4u) * 0xCu + vertices, p0 = g.ld16(triangle) * 0xCu + vertices;
            const uint32_t p1 = g.ld16(triangle + 2u) * 0xCu + vertices;
            setReg(ctx, 18, p2);
            setReg(ctx, 16, p0);
            setReg(ctx, 17, p1);
            if (reg(ctx, 22) != 0)
            {
                saveRegister(0x260, 10, true);
                saveRegister(0x270, 11, true);
                const uint32_t hit = call(rdram, ctx, runtime, 0x290FA8u, {sphere, p0, p1, p2, record, distanceAt});
                loadRegister(0x260, 10, true);
                loadRegister(0x270, 11, true);
                if (hit == 0)
                    continue;
            }
            else
            {
                // no test: the plane's unit normal, and the centre's height above it
                f7 = sub_s(ldf(p1), f0 = ldf(p0));
                stf(edge1, f7);
                f6 = sub_s(ldf(p1 + 4u), f0 = ldf(p0 + 4u));
                stf(edge1 + 4u, f6);
                f5 = sub_s(ldf(p1 + 8u), f0 = ldf(p0 + 8u));
                stf(edge1 + 8u, f5);
                f2 = sub_s(ldf(p2), f0 = ldf(p0));
                stf(edge2, f2);
                f4 = sub_s(ldf(p2 + 4u), f0 = ldf(p0 + 4u));
                stf(edge2 + 4u, f4);
                f1 = sub_s(ldf(p2 + 8u), f0 = ldf(p0 + 8u));
                stf(edge2 + 8u, f1);
                f0 = mul_s(f6, f1);
                f6 = mul_s(f6, f2);
                f3 = mul_s(f7, f4);
                f2 = mul_s(f5, f2);
                f7 = mul_s(f7, f1);
                f5 = mul_s(f5, f4);
                f3 = sub_s(f3, f6);
                f2 = sub_s(f2, f7);
                f0 = sub_s(f0, f5);
                stf(record + 8u, f3);
                stf(record + 4u, f2);
                stf(record, f0);
                f0 = mul_s(f0, f0);
                f2 = mul_s(f2, f2);
                f3 = mul_s(f3, f3);
                f0 = add_s(add_s(f0, f2), f3);
                f0 = sqrt_s(f0);
                if (lt_s(ctx->f[21], f0))
                    f0 = div_s(ctx->f[20], f0);
                f4 = mul_s(ldf(record), f0);
                f5 = mul_s(ldf(record + 4u), f0);
                f6 = mul_s(ldf(record + 8u), f0);
                stf(record, f4);
                stf(record + 4u, f5);
                stf(record + 8u, f6);
                f1 = sub_s(ldf(sphere), f0 = ldf(p0));
                stf(centreToV0, f1);
                f3 = sub_s(ldf(sphere + 4u), f0 = ldf(p0 + 4u));
                stf(centreToV0 + 4u, f3);
                f2 = sub_s(ldf(sphere + 8u), f0 = ldf(p0 + 8u));
                stf(centreToV0 + 8u, f2);
                f1 = mul_s(f1, f4);
                f3 = mul_s(f3, f5);
                f2 = mul_s(f2, f6);
                f1 = add_s(add_s(f1, f3), f2);
                stf(distanceAt, f1);
            }
            f0 = mul_s(ldf(distanceAt), ctx->f[22]);
            stf(distanceAt, f0);
            copy12(record + 0xCu, p0);
            ctx->f[12] = ldf(distanceAt);
            saveRegister(0x260, 10, true);
            saveRegister(0x270, 11, true);
            g.st32(record + 0x18u, triangleIndex);
            g.st32(record + 0x1Cu, p0);
            g.st32(record + 0x20u, p1);
            g.st32(record + 0x24u, p2);
            const uint32_t keep = call(rdram, ctx, runtime, g.ld32(callbackAt),
                                       {g.ld32(contextAt), record, g.ld32(dataAt), g.ld32(p0 + 8u)});
            loadRegister(0x260, 10, true);
            loadRegister(0x270, 11, true);
            if (keep == 0)
                return finish(0);
        }
    } while (g.ld32(bottomAt) < g.ld32(topAt));
    return finish(0);
}
} // namespace fn_0027b1f0

// ===== 0x27BB90 GeometryForAllLineIntersectionsMorphed (was 0027bb90_GeometryForAllLineIntersectionsMorphed.cpp) =====
// 0x27BB90 GeometryForAllLineIntersectionsMorphed(geometry, interpolator, line, context, callback, data): the line /
// triangle test of 0x279968 on the geometry's vertices blended between the interpolator's two morph targets as in
// 0x27C1E0 (the same target's vertices used in place, else each corner start + (end - start) * blend, built on the
// stack +0 / +0xC / +0x18). On the stack: d = end - start (+0x30), e1 (+0x70), e2 (+0x80), s (+0x90), p (+0xA0),
// q (+0xB0), the normal's edges (+0xC0 / +0xD0); det must be above the constant at gp-0x7FC0, low = -det * (the
// constant at gp-0x7FBC). The record (+0x40) gets the unit normal, v0 (+0xC), the triangle index (+0x18) and the
// vertex pointers (+0x1C / +0x20 / +0x24); callback(context, record, data) gets f12 = t / det and sees a3 = the
// callback. A callback returning 0 stops. Returns the triangle count when it is 0 or less, else 0.
// PS2RECOMP-QUIRK: sub.s / mul.s / add.s / neg.s / div.s / sqrt.s / c.lt.s / c.le.s as in the game (f0-f12, f20-f23).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0027bb90 {
PS2X_DECOMP(0x27BB90, GeometryForAllLineIntersectionsMorphed, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x1B0);
    const uint32_t geometry = arg(ctx, 0), interpolator = arg(ctx, 1), line = arg(ctx, 2);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x140, 20}, {0x110, 23}, {0x100, 30}, {0x180, 16},
                                                             {0x170, 17}, {0x160, 18}, {0x150, 19}, {0x130, 21},
                                                             {0x120, 22}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0xF0, 31, false);
    for (int n = 23; n >= 20; --n)
        stf(stackFrame.at(0x190u + 8u * (n - 20)), ctx->f[n]);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0xF0, 31, false);
        for (int n = 23; n >= 20; --n)
            ctx->f[n] = ldf(stackFrame.at(0x190u + 8u * (n - 20)));
        return ret(ctx, value);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7], &f8 = ctx->f[8], &f9 = ctx->f[9], &f10 = ctx->f[10], &f11 = ctx->f[11];
    float &f12 = ctx->f[12];
    setReg(ctx, 20, line);
    setReg(ctx, 23, geometry);
    setReg(ctx, 30, arg(ctx, 5));
    const uint32_t contextAt = stackFrame.at(0xE0), callbackAt = stackFrame.at(0xE4);
    g.st32(contextAt, arg(ctx, 3));
    g.st32(callbackAt, arg(ctx, 4));
    const uint32_t data = arg(ctx, 5);

    const uint32_t direction = stackFrame.at(0x30), record = stackFrame.at(0x40), edge1 = stackFrame.at(0x70);
    const uint32_t edge2 = stackFrame.at(0x80), fromV0 = stackFrame.at(0x90), p = stackFrame.at(0xA0);
    const uint32_t q = stackFrame.at(0xB0), normalEdge1 = stackFrame.at(0xC0), normalEdge2 = stackFrame.at(0xD0);
    f3 = ldf(line);
    f1 = sub_s(ldf(line + 0xCu), f3);
    f4 = ldf(line + 4u);
    f3 = ldf(line + 8u);
    f2 = sub_s(ldf(line + 0x10u), f4);
    stf(direction, f1);
    f0 = sub_s(ldf(line + 0x14u), f3);
    stf(direction + 4u, f2);
    stf(direction + 8u, f0);

    // the two morph targets' vertices and the blend
    const uint32_t targets = g.ld32(geometry + 0x5Cu);
    const uint32_t startAt = stackFrame.at(0x24), endAt = stackFrame.at(0x28), blendAt = stackFrame.at(0x2C);
    const int32_t startTarget = static_cast<int16_t>(g.ld16(interpolator + 4u));
    const int32_t endTarget = static_cast<int16_t>(g.ld16(interpolator + 6u));
    f1 = ldf(interpolator + 0x10u);
    f0 = mul_s(ldf(interpolator + 0xCu), f1);
    g.st32(startAt, g.ld32(targets + static_cast<uint32_t>(startTarget * 0x1C) + 0x14u));
    stf(blendAt, f0);
    g.st32(endAt, g.ld32(targets + static_cast<uint32_t>(endTarget * 0x1C) + 0x14u));
    uint32_t p0 = stackFrame.at(0), p1 = stackFrame.at(0xC), p2 = stackFrame.at(0x18);
    setReg(ctx, 16, p0);
    setReg(ctx, 18, p1);
    setReg(ctx, 17, p2);
    setReg(ctx, 22, 0);
    const int32_t count = static_cast<int32_t>(g.ld32(geometry + 0x10u));
    if (count <= 0)
        return finish(static_cast<uint32_t>(count));
    uint32_t triangle = g.ld32(geometry + 0x2Cu);
    ctx->f[23] = ldf(reg(ctx, 28) - 0x7FC0u);
    ctx->f[22] = ldf(reg(ctx, 28) - 0x7FBCu);
    setReg(ctx, 21, 0xC);
    ctx->f[21] = 0.0f;
    ctx->f[20] = 1.0f;
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(geometry + 0x10u)); ++i, triangle += 8u)
    {
        setReg(ctx, 22, i);
        setReg(ctx, 19, triangle);
        const uint32_t start = g.ld32(startAt), end = g.ld32(endAt);
        if (start == end)
        {
            p0 = g.ld16(triangle) * 0xCu + end;
            p1 = g.ld16(triangle + 2u) * 0xCu + end;
            p2 = g.ld16(triangle + 4u) * 0xCu + end;
            setReg(ctx, 16, p0);
            setReg(ctx, 18, p1);
            setReg(ctx, 17, p2);
        }
        else
        {
            // blend each corner into p0 / p1 / p2 (the stack)
            auto blend = [&](uint32_t index, uint32_t out, bool first, float &x, float &y, float &z) {
                const uint32_t a = start + index * 0xCu, b = end + index * 0xCu;
                x = sub_s(ldf(b), ldf(a));
                stf(out, x);
                y = sub_s(ldf(b + 4u), ldf(a + 4u));
                stf(out + 4u, y);
                z = sub_s(ldf(b + 8u), ldf(a + 8u));
                if (first) // the blend stays in f4 for the other corners
                    f4 = ldf(blendAt);
                x = mul_s(x, f4);
                y = mul_s(y, f4);
                z = mul_s(z, f4);
                stf(out, x);
                stf(out + 4u, y);
                stf(out + 8u, z);
                x = add_s(x, f0 = ldf(a));
                stf(out, x);
                y = add_s(y, f0 = ldf(a + 4u));
                stf(out + 4u, y);
                z = add_s(z, f0 = ldf(a + 8u));
                stf(out + 8u, z);
            };
            blend(g.ld16(triangle), p0, true, f2, f1, f3);
            blend(g.ld16(triangle + 2u), p1, false, f3, f1, f2);
            blend(g.ld16(triangle + 4u), p2, false, f3, f1, f2);
        }
        f8 = sub_s(ldf(p1), f0 = ldf(p0));
        stf(edge1, f8);
        f10 = sub_s(ldf(p1 + 4u), f0 = ldf(p0 + 4u));
        stf(edge1 + 4u, f10);
        f9 = sub_s(ldf(p1 + 8u), f0 = ldf(p0 + 8u));
        stf(edge1 + 8u, f9);
        f4 = sub_s(ldf(p2), f0 = ldf(p0));
        stf(edge2, f4);
        f6 = sub_s(ldf(p2 + 4u), f0 = ldf(p0 + 4u));
        stf(edge2 + 4u, f6);
        f1 = sub_s(ldf(p2 + 8u), f0 = ldf(p0 + 8u));
        stf(edge2 + 8u, f1);
        // p = d x e2, det = e1 . p
        f5 = ldf(direction + 4u);
        f2 = ldf(direction + 8u);
        f7 = mul_s(f5, f4);
        f0 = ldf(direction);
        f5 = mul_s(f5, f1);
        f4 = mul_s(f2, f4);
        f3 = mul_s(f0, f6);
        f2 = mul_s(f2, f6);
        f0 = mul_s(f0, f1);
        f6 = sub_s(f3, f7);
        f5 = sub_s(f5, f2);
        f4 = sub_s(f4, f0);
        stf(p + 8u, f6);
        stf(p, f5);
        stf(p + 4u, f4);
        f8 = mul_s(f8, f5);
        f10 = mul_s(f10, f4);
        f9 = mul_s(f9, f6);
        f8 = add_s(f8, f10);
        f8 = add_s(f8, f9);
        if (!lt_s(ctx->f[23], f8))
            continue;
        f0 = neg_s(f8);
        f10 = mul_s(f0, ctx->f[22]); // low
        f11 = sub_s(f8, f10);        // high
        // u = s . p
        f2 = sub_s(ldf(line), f0 = ldf(p0));
        f3 = ldf(line + 4u);
        f1 = ldf(line + 8u);
        stf(fromV0, f2);
        f3 = sub_s(f3, f0 = ldf(p0 + 4u));
        stf(fromV0 + 4u, f3);
        f1 = sub_s(f1, f0 = ldf(p0 + 8u));
        stf(fromV0 + 8u, f1);
        f2 = mul_s(f2, f5);
        f3 = mul_s(f3, f4);
        f1 = mul_s(f1, f6);
        f2 = add_s(f2, f3);
        f9 = add_s(f2, f1);
        const bool uIn = le_s(f10, f9) && le_s(f9, f11);
        f3 = ldf(fromV0 + 8u);
        if (!uIn)
            continue;
        // q = s x e1, v = d . q
        f4 = ldf(edge1 + 4u);
        f2 = ldf(fromV0 + 4u);
        f7 = ldf(edge1 + 8u);
        f5 = mul_s(f3, f4);
        f0 = ldf(fromV0);
        f1 = ldf(edge1);
        f6 = mul_s(f2, f7);
        f4 = mul_s(f0, f4);
        f2 = mul_s(f2, f1);
        f3 = mul_s(f3, f1);
        f0 = mul_s(f0, f7);
        f6 = sub_s(f6, f5);
        f4 = sub_s(f4, f2);
        f3 = sub_s(f3, f0);
        stf(q, f6);
        stf(q + 8u, f4);
        stf(q + 4u, f3);
        f0 = ldf(direction);
        f2 = ldf(direction + 4u);
        f0 = mul_s(f0, f6);
        f1 = ldf(direction + 8u);
        f2 = mul_s(f2, f3);
        f1 = mul_s(f1, f4);
        f0 = add_s(f0, f2);
        f0 = add_s(f0, f1);
        bool vIn = false;
        if (le_s(f10, f0))
        {
            f0 = add_s(f9, f0);
            vIn = le_s(f0, f11);
        }
        f0 = ldf(q);
        if (!vIn)
            continue;
        // t = e2 . q
        f2 = ldf(edge2);
        f3 = ldf(edge2 + 4u);
        f4 = ldf(q + 4u);
        f2 = mul_s(f2, f0);
        f1 = ldf(edge2 + 8u);
        f3 = mul_s(f3, f4);
        f0 = ldf(q + 8u);
        f1 = mul_s(f1, f0);
        f2 = add_s(f2, f3);
        f2 = add_s(f2, f1);
        const bool low = le_s(f10, f2);
        f12 = f2;
        if (!(low && le_s(f2, f11)))
            continue;
        f12 = div_s(f12, f8);

        // the record
        for (uint32_t b = 0; b < 0xCu; ++b) // ldl / ldr + lw
            g.st8(record + 0xCu + b, g.ld8(p0 + b));
        g.st32(record + 0x18u, i);
        g.st32(record + 0x1Cu, p0);
        g.st32(record + 0x20u, p1);
        g.st32(record + 0x24u, p2);
        f7 = sub_s(ldf(p1), f0 = ldf(p0));
        stf(normalEdge1, f7);
        f6 = sub_s(ldf(p1 + 4u), f0 = ldf(p0 + 4u));
        stf(normalEdge1 + 4u, f6);
        f5 = sub_s(ldf(p1 + 8u), f0 = ldf(p0 + 8u));
        stf(normalEdge1 + 8u, f5);
        f2 = sub_s(ldf(p2), f0 = ldf(p0));
        stf(normalEdge2, f2);
        f4 = sub_s(ldf(p2 + 4u), f0 = ldf(p0 + 4u));
        stf(normalEdge2 + 4u, f4);
        f1 = sub_s(ldf(p2 + 8u), f0 = ldf(p0 + 8u));
        stf(normalEdge2 + 8u, f1);
        f0 = mul_s(f6, f1);
        f6 = mul_s(f6, f2);
        f3 = mul_s(f7, f4);
        f2 = mul_s(f5, f2);
        f7 = mul_s(f7, f1);
        f5 = mul_s(f5, f4);
        f3 = sub_s(f3, f6);
        f2 = sub_s(f2, f7);
        f0 = sub_s(f0, f5);
        stf(record + 8u, f3);
        stf(record + 4u, f2);
        stf(record, f0);
        f0 = mul_s(f0, f0);
        f2 = mul_s(f2, f2);
        f3 = mul_s(f3, f3);
        f0 = add_s(f0, f2);
        f0 = add_s(f0, f3);
        f0 = sqrt_s(f0);
        f3 = f0;
        if (lt_s(ctx->f[21], f0))
            f3 = div_s(ctx->f[20], f0);
        f0 = mul_s(ldf(record), f3);
        f1 = mul_s(ldf(record + 4u), f3);
        f2 = mul_s(ldf(record + 8u), f3);
        stf(record, f0);
        stf(record + 4u, f1);
        stf(record + 8u, f2);
        setReg(ctx, 7, g.ld32(callbackAt));
        if (call(rdram, ctx, runtime, g.ld32(callbackAt), {g.ld32(contextAt), record, data}) == 0)
            return finish(0);
    }
    return finish(0);
}
} // namespace fn_0027bb90

// ===== 0x27C1E0 GeometryForAllSphereHits (was 0027c1e0_GeometryForAllSphereHits.cpp) =====
// 0x27C1E0 GeometryForAllSphereHits(geometry, interpolator, sphere, context, callback, data): for each of the geometry's
// triangles (geometry[0x10] of them, 8 bytes at geometry[0x2C]: three u16 vertex indices) that 0x290FA8(sphere, v0,
// v1, v2, record, &distance) says the sphere {centre +0, radius +0xC} touches, calls callback(context, record, data)
// with f12 = distance / radius (also stored back). The vertices come from the morph targets (0x1C bytes at
// geometry[0x5C], vertices at +0x14) named by the interpolator's start / end (s16 at +4 / +6): the same target's
// vertices are used in place, else each vertex is start + (end - start) * (interpolator[0xC] * interpolator[0x10]),
// built on the stack (+0 / +0xC / +0x18). The record (+0x30 on the stack) gets v0's position (+0xC), the triangle
// index (+0x18) and the vertex pointers (+0x1C / +0x20 / +0x24). A callback returning 0 stops. Returns the triangle
// count when it is 0 or less, else 0.
// PS2RECOMP-QUIRK: div.s / sub.s / mul.s / add.s as in the game (f0-f4, f12, f20 = 1 / radius).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0027c1e0 {
PS2X_DECOMP(0x27C1E0, GeometryForAllSphereHits, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x120);
    const uint32_t geometry = arg(ctx, 0), interpolator = arg(ctx, 1), sphere = arg(ctx, 2);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x90, 23}, {0x80, 30}, {0x100, 16}, {0xF0, 17},
                                                             {0xE0, 18}, {0xD0, 19}, {0xC0, 20}, {0xB0, 21},
                                                             {0xA0, 22}};
    saveRegister(0x90, 23, true);
    saveRegister(0x80, 30, true);
    stf(stackFrame.at(0x110), ctx->f[20]);
    for (const auto &r : kSaved)
        if (r.n != 23 && r.n != 30)
            saveRegister(r.offset, r.n, true);
    saveRegister(0x70, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x70, 31, false);
        ctx->f[20] = ldf(stackFrame.at(0x110));
        return ret(ctx, value);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4];
    setReg(ctx, 23, geometry);
    setReg(ctx, 30, sphere);
    ctx->f[20] = div_s(1.0f, ldf(sphere + 0xCu));
    const uint32_t contextAt = stackFrame.at(0x64), callbackAt = stackFrame.at(0x68), dataAt = stackFrame.at(0x6C);
    g.st32(contextAt, arg(ctx, 3));
    g.st32(callbackAt, arg(ctx, 4));
    g.st32(dataAt, arg(ctx, 5));

    // the two morph targets' vertices and the blend
    const uint32_t targets = g.ld32(geometry + 0x5Cu);
    const uint32_t startAt = stackFrame.at(0x24), endAt = stackFrame.at(0x28), blendAt = stackFrame.at(0x2C);
    const int32_t startTarget = static_cast<int16_t>(g.ld16(interpolator + 4u));
    const int32_t endTarget = static_cast<int16_t>(g.ld16(interpolator + 6u));
    f1 = ldf(interpolator + 0x10u);
    f0 = mul_s(ldf(interpolator + 0xCu), f1);
    g.st32(startAt, g.ld32(targets + static_cast<uint32_t>(startTarget * 0x1C) + 0x14u));
    stf(blendAt, f0);
    g.st32(endAt, g.ld32(targets + static_cast<uint32_t>(endTarget * 0x1C) + 0x14u));
    uint32_t p0 = stackFrame.at(0), p1 = stackFrame.at(0xC), p2 = stackFrame.at(0x18);
    setReg(ctx, 19, p0);
    setReg(ctx, 22, p1);
    setReg(ctx, 21, p2);
    setReg(ctx, 20, 0);
    const int32_t count = static_cast<int32_t>(g.ld32(geometry + 0x10u));
    if (count <= 0)
        return finish(static_cast<uint32_t>(count));
    uint32_t triangle = g.ld32(geometry + 0x2Cu);
    setReg(ctx, 17, triangle);
    setReg(ctx, 18, 0xC);
    const uint32_t record = stackFrame.at(0x30), distanceAt = stackFrame.at(0x60);
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(geometry + 0x10u)); ++i, triangle += 8u)
    {
        setReg(ctx, 20, i);
        setReg(ctx, 17, triangle);
        const uint32_t start = g.ld32(startAt), end = g.ld32(endAt);
        if (start == end)
        {
            p0 = g.ld16(triangle) * 0xCu + end;
            p1 = g.ld16(triangle + 2u) * 0xCu + end;
            p2 = g.ld16(triangle + 4u) * 0xCu + end;
            setReg(ctx, 19, p0);
            setReg(ctx, 22, p1);
            setReg(ctx, 21, p2);
        }
        else
        {
            // blend each corner into p0 / p1 / p2 (the stack)
            auto blend = [&](uint32_t index, uint32_t out, bool first, float &x, float &y, float &z) {
                const uint32_t a = start + index * 0xCu, b = end + index * 0xCu;
                x = sub_s(ldf(b), ldf(a));
                stf(out, x);
                y = sub_s(ldf(b + 4u), ldf(a + 4u));
                stf(out + 4u, y);
                z = sub_s(ldf(b + 8u), ldf(a + 8u));
                if (first) // the blend stays in f4 for the other corners
                    f4 = ldf(blendAt);
                x = mul_s(x, f4);
                y = mul_s(y, f4);
                z = mul_s(z, f4);
                stf(out, x);
                stf(out + 4u, y);
                stf(out + 8u, z);
                x = add_s(x, f0 = ldf(a));
                stf(out, x);
                y = add_s(y, f0 = ldf(a + 4u));
                stf(out + 4u, y);
                z = add_s(z, f0 = ldf(a + 8u));
                stf(out + 8u, z);
            };
            blend(g.ld16(triangle), p0, true, f2, f1, f3);
            blend(g.ld16(triangle + 2u), p1, false, f3, f1, f2);
            blend(g.ld16(triangle + 4u), p2, false, f3, f1, f2);
        }
        setReg(ctx, 16, record);
        if (call(rdram, ctx, runtime, 0x290FA8u, {sphere, p0, p1, p2, record, distanceAt}) == 0)
            continue;
        for (uint32_t b = 0; b < 0xCu; ++b) // ldl / ldr + lw
            g.st8(record + 0xCu + b, g.ld8(p0 + b));
        f0 = mul_s(ldf(distanceAt), ctx->f[20]);
        g.st32(record + 0x18u, i);
        g.st32(record + 0x1Cu, p0);
        g.st32(record + 0x20u, p1);
        ctx->f[12] = f0;
        g.st32(record + 0x24u, p2);
        stf(distanceAt, f0);
        const uint32_t callback = g.ld32(callbackAt);
        setReg(ctx, 7, callback);
        if (call(rdram, ctx, runtime, callback, {g.ld32(contextAt), record, g.ld32(dataAt)}) == 0)
            return finish(0);
    }
    return finish(0);
}
} // namespace fn_0027c1e0

// ===== 0x27C500 WorldForAllSectorIntersections (was 0027c500_WorldForAllSectorIntersections.cpp) =====
// 0x27C500 WorldForAllSectorIntersections(world, intersection, callback, data) (RenderWare
// RpWorldForAllWorldSectorIntersections): calls callback(intersection, sector, data) for the world sectors the
// intersection (type at +0x18, jump table 0x6ACBE0) touches:
//   1 line: 0x276B70 WorldForAllSectorsOnLine(world, intersection, callback, data);
//   2 point: a box of zero size at the point; 4 box: the box (+0 sup, +0xC inf); both walk the sector tree from
//     world[0x1C] with a stack in the frame (point: box +0x20, stack +0x38, top pointer at +0x13C; box: +0x140,
//     +0x158, +0x25C). A plane node {type +0 (axis offset 0 / 4 / 8; negative for a leaf sector), left +8,
//     right +0xC, right value +0x10, left value +0x14} goes left when sup[axis] < the left value, else right,
//     and left too (pushed on top) when inf[axis] <= the right value. A callback returning 0 stops;
//   3 sphere: 0x276EC0 WorldForAllSectorsInSphere(world, sphere = intersection, intersection, callback, data);
//   5 atomic: its world bounding sphere (0x254CF0, copied to the frame +0x260) through 0x276EC0;
//   others: nothing.
// Returns world.
// PS2RECOMP-QUIRK: c.lt.s / c.le.s (through the upper_fpu helpers); f0 / f1 as the game leaves them.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0027c500 {
PS2X_DECOMP(0x27C500, WorldForAllSectorIntersections, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x2E0); // the game's stack frame: point / box walk areas, the atomic's sphere
    const uint32_t world = arg(ctx, 0), intersection = arg(ctx, 1), callback = arg(ctx, 2), data = arg(ctx, 3);
    auto at = [&](uint32_t offset) { return stackFrame.at(offset); };
    auto copy = [&](uint32_t to, uint32_t from, uint32_t bytes) {
        for (uint32_t i = 0; i < bytes; ++i)
            g.st8(to + i, g.ld8(from + i));
    };
    auto ldf = [&](uint32_t a) { return fbits(g.ld32(a)); };

    // the sector tree walk for a box at `box`: the stack from `bottom`, its top pointer kept at `topAt`
    auto walk = [&](uint32_t box, uint32_t bottom, uint32_t topAt) {
        g.st32(topAt, bottom + 4u);
        g.st32(bottom, g.ld32(world + 0x1Cu));
        uint32_t top = g.ld32(topAt);
        while (bottom < top)
        {
            const uint32_t popped = g.ld32(top - 4u);
            g.st32(topAt, top - 4u);
            if (static_cast<int32_t>(g.ld32(popped)) >= 0)
                do
                {
                    const uint32_t slot = g.ld32(topAt);
                    const uint32_t node = g.ld32(slot);
                    const uint32_t axis = box + g.ld32(node);
                    ctx->f[1] = ldf(node + 0x14u);
                    ctx->f[0] = ldf(axis);
                    if (lt_s(ctx->f[0], ctx->f[1]))
                        g.st32(slot, g.ld32(node + 8u)); // left only
                    else
                    {
                        ctx->f[0] = ldf(axis + 0xCu);
                        ctx->f[1] = ldf(node + 0x10u);
                        const bool both = le_s(ctx->f[0], ctx->f[1]);
                        g.st32(slot, g.ld32(node + 0xCu)); // right
                        if (both)
                        {
                            const uint32_t left = g.ld32(node + 8u);
                            g.st32(topAt, slot + 4u);
                            g.st32(slot + 4u, left);
                        }
                    }
                } while (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(topAt)))) >= 0);
            // a leaf sector
            if (call(rdram, ctx, runtime, callback, {intersection, g.ld32(g.ld32(topAt)), data}) == 0)
                return;
            top = g.ld32(topAt);
        }
    };

    switch (g.ld32(intersection + 0x18u))
    {
    case 1: // line
        call(rdram, ctx, runtime, 0x276B70u, {world, intersection, callback, data});
        break;
    case 2: // point: a box {point, point}
        copy(at(0xC), intersection, 12);
        copy(at(0), intersection, 12);
        copy(at(0x20), at(0), 0x18);
        walk(at(0x20), at(0x38), at(0x13C));
        break;
    case 3: // sphere
        call(rdram, ctx, runtime, 0x276EC0u, {world, intersection, intersection, callback, data});
        break;
    case 4: // box
        copy(at(0x140), intersection, 0x18);
        walk(at(0x140), at(0x158), at(0x25C));
        break;
    case 5: // atomic: its world bounding sphere
    {
        const uint32_t sphere = call(rdram, ctx, runtime, 0x254CF0u, {g.ld32(intersection)});
        copy(at(0x260), sphere, 0x10);
        call(rdram, ctx, runtime, 0x276EC0u, {world, at(0x260), intersection, callback, data});
        break;
    }
    default:
        break;
    }
    return ret(ctx, world);
}
} // namespace fn_0027c500

// ===== 0x27C858 CollisionTestShape (was 0027c858_CollisionTestShape.cpp) =====
// 0x27C858 CollisionTestShape(object, shape, a2, a3): tests a shape against the object's collision (object[0x18]
// = its geometry, whose +0x18 count picks the tree tests below when 2 or more, else the plain ones), by the shape
// type at shape + 0x18 (any other type does nothing):
//   1 (line): the two points at shape + 0 go through the object's frame matrix (0x226528 RwFrameGetLTM(object[4]),
//     copied by 0x24B9F0, transformed by 0x24EBE8(out, shape, 2, matrix)), then 0x27BB90(geometry, object + 0x4C,
//     line, shape, a2, a3) or 0x27A030(geometry, line, shape, a2, a3).
//   3 (sphere): the centre goes through the matrix (count 1); the radius is shape[0xC] times the length of the
//     matrix's at row (+0x20 of the copy); then 0x27C1E0(geometry, object + 0x4C, sphere, shape, a2, a3) or
//     0x27B1F0(geometry, sphere, shape, a2, a3).
//   5 (atomic): the same with the 16-byte world bounding sphere of the atomic at shape + 0 (0x254CF0), its radius
//     at +0xC as the scale.
// Returns the object.
// PS2RECOMP-QUIRK: the row length uses mul.s / add.s / sqrt.s (f0-f2 left as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0027c858 {
PS2X_DECOMP(0x27C858, CollisionTestShape, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x180);
    const uint32_t object = arg(ctx, 0), shape = arg(ctx, 1), a2 = arg(ctx, 2), a3 = arg(ctx, 3);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x160, 17}, {0x150, 18}, {0x130, 20}, {0x120, 21}, {0x170, 16}, {0x140, 19}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x110, 31, false);
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x110, 31, false);
        return ret(ctx, object);
    };
    setReg(ctx, 17, shape);
    setReg(ctx, 18, object);
    setReg(ctx, 20, a2);
    setReg(ctx, 21, a3);
    // the length of the matrix's at row, times scale
    auto rowLength = [&](uint32_t row, float scale) {
        float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2];
        f0 = ldf(row);
        f2 = ldf(row + 4u);
        f0 = mul_s(f0, f0);
        f1 = ldf(row + 8u);
        f2 = mul_s(f2, f2);
        f1 = mul_s(f1, f1);
        f0 = add_s(f0, f2);
        f0 = add_s(f0, f1);
        f0 = sqrt_s(f0);
        f1 = scale;
        f0 = mul_s(f0, f1);
        return f0;
    };

    const uint32_t type = g.ld32(shape + 0x18u);
    if (type == 1)
    {
        const uint32_t geometry = g.ld32(object + 0x18u);
        setReg(ctx, 16, geometry);
        const uint32_t matrix = stackFrame.at(0), line = stackFrame.at(0x40);
        call(rdram, ctx, runtime, 0x24B9F0u, {matrix, call(rdram, ctx, runtime, 0x226528u, {g.ld32(object + 4u)})});
        call(rdram, ctx, runtime, 0x24EBE8u, {line, shape, 2, matrix});
        if (static_cast<int32_t>(g.ld32(geometry + 0x18u)) >= 2)
            call(rdram, ctx, runtime, 0x27BB90u, {geometry, object + 0x4Cu, line, shape, a2, a3});
        else
            call(rdram, ctx, runtime, 0x27A030u, {geometry, line, shape, a2, a3});
        return finish();
    }
    if (type == 3)
    {
        const uint32_t geometry = g.ld32(object + 0x18u);
        setReg(ctx, 16, geometry);
        const uint32_t sphere = stackFrame.at(0x60), matrix = stackFrame.at(0x70);
        call(rdram, ctx, runtime, 0x24B9F0u, {matrix, call(rdram, ctx, runtime, 0x226528u, {g.ld32(object + 4u)})});
        call(rdram, ctx, runtime, 0x24EBE8u, {sphere, shape, 1, matrix});
        stf(sphere + 0xCu, rowLength(matrix + 0x20u, ldf(shape + 0xCu)));
        if (static_cast<int32_t>(g.ld32(geometry + 0x18u)) >= 2)
            call(rdram, ctx, runtime, 0x27C1E0u, {geometry, object + 0x4Cu, sphere, shape, a2, a3});
        else
            call(rdram, ctx, runtime, 0x27B1F0u, {geometry, sphere, shape, a2, a3});
        return finish();
    }
    if (type == 5)
    {
        const uint32_t bounds = call(rdram, ctx, runtime, 0x254CF0u, {g.ld32(shape)});
        const uint32_t geometry = g.ld32(object + 0x18u);
        setReg(ctx, 19, geometry);
        const uint32_t worldSphere = stackFrame.at(0xB0), sphere = stackFrame.at(0xC0), matrix = stackFrame.at(0xD0);
        uint64_t low = 0, high = 0; // ldl / ldr: unaligned 8-byte copies through v1 and a1
        for (uint32_t b = 0; b < 8u; ++b)
        {
            low |= static_cast<uint64_t>(g.ld8(bounds + b)) << (8u * b);
            high |= static_cast<uint64_t>(g.ld8(bounds + 8u + b)) << (8u * b);
        }
        for (uint32_t b = 0; b < 8u; ++b)
        {
            g.st8(worldSphere + b, static_cast<uint8_t>(low >> (8u * b)));
            g.st8(worldSphere + 8u + b, static_cast<uint8_t>(high >> (8u * b)));
        }
        std::memcpy(&ctx->r[3], &low, 8);
        std::memcpy(&ctx->r[5], &high, 8); // a1 still holds it when RwFrameGetLTM is called
        setReg(ctx, 16, worldSphere);
        call(rdram, ctx, runtime, 0x24B9F0u, {matrix, call(rdram, ctx, runtime, 0x226528u, {g.ld32(object + 4u)})});
        call(rdram, ctx, runtime, 0x24EBE8u, {sphere, worldSphere, 1, matrix});
        stf(sphere + 0xCu, rowLength(matrix + 0x20u, ldf(worldSphere + 0xCu)));
        if (static_cast<int32_t>(g.ld32(geometry + 0x18u)) >= 2)
            call(rdram, ctx, runtime, 0x27C1E0u, {geometry, object + 0x4Cu, sphere, shape, a2, a3});
        else
            call(rdram, ctx, runtime, 0x27B1F0u, {geometry, sphere, shape, a2, a3});
        return finish();
    }
    return finish();
}
} // namespace fn_0027c858

// ===== 0x27CAE0 DispatchByKind27CAE0 (was 0027cae0_DispatchByKind27CAE0.cpp) =====
// 0x27CAE0 DispatchByKind27CAE0(a, item, c, d) (RenderWare): first 0x2294C0(a, item, c, d), then by the item's kind
// (+0x18, jump table at 0x6ACC00): 1 -> 0x277170(a, item, c, d); 2 -> 0x277978(a, &copy, item, c, d) with a copy of
// the item's first 12 bytes and a 0 word; 3 -> 0x277978(a, item, item, c, d); 4 -> 0x2776B8(a, item, c, d);
// 5 -> 0x277978(a, &copy, item, c, d) with a 16-byte copy of what 0x254CF0(item's first word) returns. Returns a.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0027cae0 {
PS2X_DECOMP(0x27CAE0, DispatchByKind27CAE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    // the game's own frame holds what its prologue saved (the callees are handed a pointer into it)
    for (int i = 0; i < 4; ++i) // s3 at +0x30 up to s0 at +0x60, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x30u + 0x10u * i)), &ctx->r[19 - i], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t a = arg(ctx, 0), item = arg(ctx, 1), c = arg(ctx, 2), d = arg(ctx, 3);
    const auto unaligned64 = [&](uint32_t at) { // ldl/ldr: any alignment
        uint64_t v = 0;
        for (int i = 7; i >= 0; --i)
            v = (v << 8) | g.ld8(at + static_cast<uint32_t>(i));
        return v;
    };
    call(rdram, ctx, runtime, 0x2294C0u, {a, item, c, d});
    const uint32_t kind = g.ld32(item + 0x18u) - 1u;
    setReg(ctx, 3, kind);
    if (kind >= 5u)
        return ret(ctx, a);
    switch (kind + 1u)
    {
    case 1:
        call(rdram, ctx, runtime, 0x277170u, {a, item, c, d});
        break;
    case 2:
    {
        const uint32_t copy = frame.at(0);
        const uint64_t first = unaligned64(item);
        const uint32_t third = g.ld32(item + 8u);
        st<uint64_t>(rdram, copy, first);
        g.st32(copy + 8u, third);
        g.st32(copy + 0xCu, 0);
        setReg64(ctx, 2, first);
        setReg(ctx, 3, third);
        call(rdram, ctx, runtime, 0x277978u, {a, copy, item, c, d});
        break;
    }
    case 3:
        call(rdram, ctx, runtime, 0x277978u, {a, item, item, c, d});
        break;
    case 4:
        call(rdram, ctx, runtime, 0x2776B8u, {a, item, c, d});
        break;
    default:
    {
        const uint32_t src = call(rdram, ctx, runtime, 0x254CF0u, {g.ld32(item)});
        const uint32_t copy = frame.at(0x10);
        const uint64_t lowHalf = unaligned64(src), highHalf = unaligned64(src + 8u);
        st<uint64_t>(rdram, copy, lowHalf);
        st<uint64_t>(rdram, copy + 8u, highHalf);
        setReg64(ctx, 9, lowHalf); // t1 / t2 are the copy's halves
        setReg64(ctx, 10, highHalf);
        call(rdram, ctx, runtime, 0x277978u, {a, copy, item, c, d});
        break;
    }
    }
    return ret(ctx, a);
}
} // namespace fn_0027cae0

// ===== 0x27CC20 DispatchByKind27CC20 (was 0027cc20_DispatchByKind27CC20.cpp) =====
// 0x27CC20 DispatchByKind27CC20(a, item, c, d) (RenderWare): by the item's kind (+0x18): 1 -> 0x277D58(a, item, c,
// d); 3 -> 0x278F88(a, item, item, c, d); 4 -> 0x2787D0(a, item, c, d); 5 -> 0x278F88(a, &copy, item, c, d) with
// a 16-byte copy of what 0x254CF0(item's first word) returns. Other kinds do nothing. Returns a.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0027cc20 {
PS2X_DECOMP(0x27CC20, DispatchByKind27CC20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (the last callee is handed a pointer into it)
    for (int i = 0; i < 4; ++i) // s3 at +0x20 up to s0 at +0x50, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x20u + 0x10u * i)), &ctx->r[19 - i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t a = arg(ctx, 0), item = arg(ctx, 1), c = arg(ctx, 2), d = arg(ctx, 3);
    const uint32_t kind = g.ld32(item + 0x18u);
    setReg(ctx, 2, 3);
    if (kind == 3)
        call(rdram, ctx, runtime, 0x278F88u, {a, item, item, c, d});
    else if (kind == 1)
        call(rdram, ctx, runtime, 0x277D58u, {a, item, c, d});
    else if (kind == 4)
        call(rdram, ctx, runtime, 0x2787D0u, {a, item, c, d});
    else if (kind == 5)
    {
        const uint32_t src = call(rdram, ctx, runtime, 0x254CF0u, {g.ld32(item)});
        const uint32_t copy = frame.at(0);
        const auto unaligned64 = [&](uint32_t at) { // ldl/ldr: any alignment
            uint64_t v = 0;
            for (int i = 7; i >= 0; --i)
                v = (v << 8) | g.ld8(at + static_cast<uint32_t>(i));
            return v;
        };
        const uint64_t lowHalf = unaligned64(src), highHalf = unaligned64(src + 8u);
        st<uint64_t>(rdram, copy, lowHalf);
        st<uint64_t>(rdram, copy + 8u, highHalf);
        setReg64(ctx, 3, lowHalf);
        setReg64(ctx, 9, highHalf); // t1 is the copy's second half
        call(rdram, ctx, runtime, 0x278F88u, {a, copy, item, c, d});
    }
    return ret(ctx, a);
}
} // namespace fn_0027cc20

// ===== 0x27CD40 DispatchByKind27CD40 (was 0027cd40_DispatchByKind27CD40.cpp) =====
// 0x27CD40 (a, object, c, d): picks the call by the object's kind (+0x18): 1 -> 0x27A030(a, object, object, c, d),
// 3 -> 0x27B1F0(a, object, object, c, d), 4 -> 0x27AB90(a, object, c, d), 5 -> 0x27B1F0(a, copy, object, c, d) where
// copy is a 16-byte copy (on the stack) of what 0x254CF0 gives for the object's +0. Any other kind does nothing.
// Always returns a.
#include "ps2x_decomp.h"
namespace fn_0027cd40 {
PS2X_DECOMP(0x27CD40, DispatchByKind27CD40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t a = arg(ctx, 0), object = arg(ctx, 1), c = arg(ctx, 2), d = arg(ctx, 3);
    switch (g.ld32(object + 0x18u))
    {
    case 1:
        call(rdram, ctx, runtime, 0x27A030u, {a, object, object, c, d});
        break;
    case 3:
        call(rdram, ctx, runtime, 0x27B1F0u, {a, object, object, c, d});
        break;
    case 4:
        call(rdram, ctx, runtime, 0x27AB90u, {a, object, c, d});
        break;
    case 5:
    {
        const uint32_t from = call(rdram, ctx, runtime, 0x254CF0u, {g.ld32(object)});
        const uint32_t copy = stackFrame.at(0);
        g.stu64(copy, g.ldu64(from)); // ldl/ldr, sdl/sdr: any alignment
        g.stu64(copy + 8u, g.ldu64(from + 8u));
        call(rdram, ctx, runtime, 0x27B1F0u, {a, copy, object, c, d});
        break;
    }
    default:
        break;
    }
    return ret(ctx, a);
}
} // namespace fn_0027cd40

// ===== 0x27CE68 StreamWriteSplineHeader27CE68 (was 0027ce68_StreamWriteSplineHeader27CE68.cpp) =====
// 0x27CE68 StreamWriteSplineHeader27CE68(object, stream): writes chunk 0x2C with a struct chunk (type 1, version
// 0x37002, build 0x65) of 0x24 bytes {+0 flags, +0x10..+0x1B, +4..+0xF, the halfwords +0x1C and +0x1E widened},
// then +0x1E 16-byte records from [+0x20] and, when flags bit 0 is set, +0x1C halfwords from [+0x24] (0x249E30).
// The chunk length is 0x30 + 16 per record (+ 2 per halfword). Returns the object, or NULL when a write fails.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0027ce68 {
PS2X_DECOMP(0x27CE68, StreamWriteSplineHeader27CE68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0), stream = arg(ctx, 1);
    Frame frame(ctx, 0x90);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    uint32_t length = (static_cast<uint32_t>(g.ld16(object + 0x1Eu)) << 4) + 0x30u;
    if (g.ld32(object) & 1u)
        length += static_cast<uint32_t>(g.ld16(object + 0x1Cu)) << 1;
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 0x2Cu, length, 0x37002u, 0x65u}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 1u, length - 0xCu, 0x37002u, 0x65u}) == 0)
        return ret(ctx, 0);
    const uint32_t header = frame.at(0), record = frame.at(0x30);
    const uint32_t flags = g.ld32(object);
    const uint64_t a = g.ldu64(object + 0x10u), b = g.ldu64(object + 4u);
    const uint32_t a2 = g.ld32(object + 0x18u), b2 = g.ld32(object + 0xCu);
    g.stu64(header + 4u, a);
    g.st32(header + 0xCu, a2);
    g.st64(header + 0x10u, b);
    g.st32(header + 0x18u, b2);
    g.st32(header, flags);
    g.st32(header + 0x1Cu, g.ld16(object + 0x1Cu));
    g.st32(header + 0x20u, g.ld16(object + 0x1Eu));
    setReg(ctx, 7, flags); // the registers the copy goes through
    setReg64(ctx, 8, b);
    setReg(ctx, 9, b2);
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, header, 0x24u}) == 0)
        return ret(ctx, 0);
    for (uint32_t i = 0; i < g.ld16(object + 0x1Eu); ++i)
    {
        const uint32_t from = g.ld32(object + 0x20u) + 16u * i;
        const uint64_t lo = g.ldu64(from), hi = g.ldu64(from + 8u);
        g.st64(record, lo);
        g.st64(record + 8u, hi);
        setReg64(ctx, 7, hi);
        if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, record, 0x10u}) == 0)
            return ret(ctx, 0);
    }
    if ((g.ld32(object) & 1u) == 0)
        return ret(ctx, object);
    if (call(rdram, ctx, runtime, 0x249E30u, {stream, g.ld32(object + 0x24u), static_cast<uint32_t>(g.ld16(object + 0x1Cu)) << 1}) == 0)
        return ret(ctx, 0);
    return ret(ctx, object);
}
} // namespace fn_0027ce68

// ===== 0x27D008 CollisionDataStreamReadOld (was 0027d008_CollisionDataStreamReadOld.cpp) =====
// 0x27D008 CollisionDataStreamReadOld(stream): reads the old-format collision data (under 0x2769A8). Finds the
// struct chunk (0x249C28(stream, 1, 0, &length)) and reads its 0x24-byte header (0x24D518): flags +0, a 24-byte box
// (+4 and +0x10, kept swapped: +0x10..+0x1B first), a u16 index count +0x1C and a u16 node count +0x20. Allocates
// (RwEngineInstance malloc, 0x730FC8 + 0x108, hint 0x3002C) 0x28 bytes, or node count * 16 + 0x37 with nodes, plus
// 1 + index count * 2 when flag bit 0 is set; when that fails, reports error 0x11D (0x24A120(0x80000013, size),
// 0x24A068) and returns 0. The data {flags, box +4, index count +0x1C, node count +0x1E, nodes +0x20 (16-aligned
// after +0x27, or 0), indices +0x24 (2-aligned after the nodes, or 0)} then gets its nodes (0x24D518, count * 16)
// and its indices (0x249E58, count * 2); a short read frees it (+0x10C free) and returns 0. Returns the data.
// (The game keeps an empty counting loop over the nodes; its a0 / a1 are left as in the game.)
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0027d008 {
PS2X_DECOMP(0x27D008, CollisionDataStreamReadOld, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x100); // the header at +0, the box copy at +0x30, the error at +0x50, the length at +0x60
    const uint32_t stream = arg(ctx, 0);
    constexpr uint32_t kMalloc = 0x730FC8u + 0x108u, kFree = 0x730FC8u + 0x10Cu;
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x90, 22}, {0xF0, 16}, {0xE0, 17}, {0xD0, 18},
                                                             {0xC0, 19}, {0xB0, 20}, {0xA0, 21}, {0x80, 23}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x70, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x70, 31, false);
        return ret(ctx, value);
    };
    auto ld64u = [&](uint32_t at) { // ldl / ldr
        uint64_t v = 0;
        for (uint32_t b = 0; b < 8u; ++b)
            v |= static_cast<uint64_t>(g.ld8(at + b)) << (8u * b);
        return v;
    };
    auto setReg64 = [&](int n, uint64_t v) { std::memcpy(&ctx->r[n], &v, 8); };
    auto sext = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    setReg(ctx, 22, stream);

    const uint32_t header = stackFrame.at(0), box = stackFrame.at(0x30), error = stackFrame.at(0x50);
    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 1, 0, stackFrame.at(0x60)}) == 0)
    {
        setReg(ctx, 16, 0x24);
        return finish(0);
    }
    setReg(ctx, 16, 0x24);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, header, 0x24}) != 0x24u)
        return finish(0);

    for (uint32_t b = 0; b < 0xCu; ++b) // header +4..+0xF to +0x3C, +0x10..+0x1B to +0x30
    {
        g.st8(box + 0xCu + b, g.ld8(header + 4u + b));
        g.st8(box + b, g.ld8(header + 0x10u + b));
    }
    setReg64(7, sext(g.ld32(header + 0x18u)));
    setReg64(6, ld64u(header + 0x10u));
    const uint32_t nodeCount = g.ld16(header + 0x20u), indexCount = g.ld16(header + 0x1Cu);
    const uint32_t flags = g.ld32(header);
    uint32_t size = nodeCount != 0 ? nodeCount * 16u + 0x37u : 0x28u;
    const bool hasIndices = (flags & 1u) != 0;
    if (hasIndices)
        size += 1u + indexCount * 2u;
    setReg(ctx, 16, nodeCount);
    setReg(ctx, 17, size);
    setReg(ctx, 18, flags);
    setReg(ctx, 19, indexCount);
    setReg(ctx, 20, error);
    setReg(ctx, 21, hasIndices ? 1u : 0u);
    setReg(ctx, 23, 0x730000u);

    const uint32_t data = call(rdram, ctx, runtime, g.ld32(kMalloc), {size, 0x3002Cu});
    if (data == 0)
    {
        g.st32(error, 0x11D);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        setReg(ctx, 17, 0);
        return finish(0);
    }
    g.st32(data, flags);
    g.st16(data + 0x1Cu, static_cast<uint16_t>(indexCount));
    g.st16(data + 0x1Eu, static_cast<uint16_t>(nodeCount));
    setReg64(4, ld64u(box));
    setReg64(6, ld64u(box + 8u));
    setReg64(7, ld64u(box + 0x10u));
    for (uint32_t b = 0; b < 0x18u; ++b)
        g.st8(data + 4u + b, g.ld8(box + b));
    uint32_t end = data + 0x28u;
    if (nodeCount != 0)
    {
        const uint32_t nodes = (data + 0x37u) & 0xFFFFFFF0u;
        g.st32(data + 0x20u, nodes);
        end = nodes + nodeCount * 16u;
    }
    else
        g.st32(data + 0x20u, 0);
    g.st32(data + 0x24u, hasIndices ? (end + 1u) & 0xFFFFFFFEu : 0u);
    setReg(ctx, 5, data);
    setReg(ctx, 17, data);

    if (const uint32_t count = g.ld16(data + 0x1Eu); count != 0)
    {
        setReg(ctx, 16, count * 16u);
        if (call(rdram, ctx, runtime, 0x24D518u, {stream, g.ld32(data + 0x20u), count * 16u}) != count * 16u)
        {
            call(rdram, ctx, runtime, g.ld32(kFree), {data});
            return finish(0);
        }
        const uint32_t again = g.ld16(data + 0x1Eu);
        if (again != 0)
        {
            setReg(ctx, 4, again & 3u);
            setReg(ctx, 5, again);
        }
    }
    else
        setReg(ctx, 16, 0);
    if ((g.ld32(data) & 1u) != 0)
    {
        if (call(rdram, ctx, runtime, 0x249E58u, {stream, g.ld32(data + 0x24u), g.ld16(data + 0x1Cu) * 2u}) != 0)
            return finish(data);
        call(rdram, ctx, runtime, g.ld32(kFree), {data});
        return finish(0);
    }
    setReg(ctx, 4, stream);
    return finish(data);
}
} // namespace fn_0027d008

// ===== 0x27D2B8 CollisionTreeStreamRead (was 0027d2b8_CollisionTreeStreamRead.cpp) =====
// 0x27D2B8 CollisionTreeStreamRead(stream, indexCount, nodeCount, box, failed): reads the collision tree of the
// current format (under 0x2769A8). *failed = 0. Allocates (RwEngineInstance malloc 0x7310D0, hint 0x3002C) the
// tree {flags +0 = 1, box +4 (24 bytes copied), index count +0x1C, node count +0x1E (both u16), nodes +0x20
// (16-aligned after +0x27, or 0 when there are none), indices +0x24 (2-aligned after the nodes)}: 0x28 or
// nodeCount * 16 + 0x37 bytes, plus 1 + indexCount * 2; failure reports error 0x11D (0x24A120(0x80000013, size),
// 0x24A068) and returns 0. With no nodes 4 bytes are skipped (0x24D880). Otherwise each 16-byte node is read: two
// u32 (0x249EF8, w0 / w1) and two reals at +4 / +0xC (0x249EA8): +0 = byte (w0 >> 16) | 1, +8 = byte w0 >> 16,
// +0xA = w1 low half, +2 = w1 high half, +1 / +9 = 0xFF when byte 1 / byte 0 of w0 is 2 (else 0). Then the tree's
// leaves are walked from a root half {+1 = 0xFF, +2 = 0} on the stack: a half whose +1 is 0xFF points at node +2
// (the node's second half is pushed, the walk goes on in its first half); any other half reads a u32 whose high
// half becomes its +1 (0xF0 or more: *failed = 1, the tree is freed, error 0x11D with 0x24A120(1), returns 0) and
// whose low half its +2, then the next half is popped, until none are left. Last the indices (u32 each, the low
// half kept) are read. A failed read frees the tree (+0x10C free) and returns 0. Returns the tree.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0027d2b8 {
PS2X_DECOMP(0x27D2B8, CollisionTreeStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x170); // error +0 / +0xB0, root half +0x10, the walk's stack from +0x24, reads +0xC0..+0xCF
    const uint32_t stream = arg(ctx, 0), box = arg(ctx, 3), failed = arg(ctx, 4);
    const uint32_t indexCount = arg(ctx, 1) & 0xFFFFu, nodeCount = arg(ctx, 2) & 0xFFFFu;
    constexpr uint32_t kMalloc = 0x7310D0u, kFree = 0x7310D4u;
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0xE0, 30}, {0x160, 16}, {0x150, 17}, {0x140, 18}, {0x130, 19},
                                                             {0x110, 21}, {0x120, 20}, {0x100, 22}, {0xF0, 23}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0xD0, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0xD0, 31, false);
        return ret(ctx, value);
    };
    auto ld64u = [&](uint32_t at) { // ldl / ldr
        uint64_t v = 0;
        for (uint32_t b = 0; b < 8u; ++b)
            v |= static_cast<uint64_t>(g.ld8(at + b)) << (8u * b);
        return v;
    };
    auto setReg64 = [&](int n, uint64_t v) { std::memcpy(&ctx->r[n], &v, 8); };
    auto readU32 = [&](uint32_t to) { return call(rdram, ctx, runtime, 0x249EF8u, {stream, to, 4}) != 0; };
    setReg(ctx, 30, failed);
    setReg(ctx, 17, nodeCount);
    setReg(ctx, 18, indexCount);
    setReg(ctx, 19, box);
    setReg(ctx, 21, stream);
    g.st32(failed, 0);

    const uint32_t size = (nodeCount != 0 ? nodeCount * 16u + 0x37u : 0x28u) + 1u + indexCount * 2u;
    setReg(ctx, 16, size);
    const uint32_t tree = call(rdram, ctx, runtime, g.ld32(kMalloc), {size, 0x3002Cu});
    if (tree == 0)
    {
        const uint32_t error = stackFrame.at(0);
        g.st32(error, 0x11D);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return finish(0);
    }
    g.st32(tree, 1);
    g.st16(tree + 0x1Cu, static_cast<uint16_t>(indexCount));
    g.st16(tree + 0x1Eu, static_cast<uint16_t>(nodeCount));
    const uint64_t box0 = ld64u(box), box8 = ld64u(box + 8u), box16 = ld64u(box + 0x10u);
    for (uint32_t b = 0; b < 8u; ++b)
    {
        g.st8(tree + 4u + b, static_cast<uint8_t>(box0 >> (8u * b)));
        g.st8(tree + 0xCu + b, static_cast<uint8_t>(box8 >> (8u * b)));
        g.st8(tree + 0x14u + b, static_cast<uint8_t>(box16 >> (8u * b)));
    }
    setReg64(4, box8);
    setReg64(6, box16);
    uint32_t end = tree + 0x28u;
    if (nodeCount != 0)
    {
        const uint32_t nodes = (tree + 0x37u) & 0xFFFFFFF0u;
        g.st32(tree + 0x20u, nodes);
        end = nodes + nodeCount * 16u;
    }
    else
        g.st32(tree + 0x20u, 0);
    g.st32(tree + 0x24u, (end + 1u) & 0xFFFFFFFEu);
    setReg(ctx, 19, tree);
    setReg(ctx, 20, 0);
    setReg(ctx, 5, tree);

    auto freeTree = [&]() {
        call(rdram, ctx, runtime, g.ld32(kFree), {tree});
        return finish(0);
    };
    if (g.ld16(tree + 0x1Eu) == 0)
    {
        if (call(rdram, ctx, runtime, 0x24D880u, {stream, 4}) == 0)
        {
            setReg(ctx, 7, 0x730000u);
            return freeTree();
        }
    }
    else
    {
        const uint32_t nodes = g.ld32(tree + 0x20u), w0At = stackFrame.at(0xC0), w1At = stackFrame.at(0xC4);
        setReg(ctx, 23, 2);
        setReg(ctx, 22, 0xFF);
        for (uint32_t i = 0; i < g.ld16(tree + 0x1Eu); ++i)
        {
            const uint32_t node = nodes + i * 16u;
            setReg(ctx, 16, node);
            setReg(ctx, 18, node + 0xCu);
            setReg(ctx, 17, node + 4u);
            if (!readU32(w0At) || !readU32(w1At) || call(rdram, ctx, runtime, 0x249EA8u, {stream, node + 4u, 4}) == 0 ||
                call(rdram, ctx, runtime, 0x249EA8u, {stream, node + 0xCu, 4}) == 0)
                return freeTree();
            const uint32_t high = g.ld16(w0At + 2u);
            g.st8(node + 8u, static_cast<uint8_t>(high));
            g.st8(node, static_cast<uint8_t>(high | 1u));
            g.st16(node + 0xAu, g.ld16(w1At));
            g.st16(node + 2u, g.ld16(w1At + 2u));
            g.st8(node + 1u, g.ld8(w0At + 1u) == 2 ? 0xFF : 0);
            g.st8(node + 9u, g.ld8(w0At) == 2 ? 0xFF : 0);
            setReg(ctx, 20, i + 1u);
        }

        // the walk over the leaves
        const uint32_t root = stackFrame.at(0x10), leafAt = stackFrame.at(0xC8);
        g.st16(root + 2u, 0);
        g.st8(root + 1u, 0xFF);
        uint32_t half = root, top = stackFrame.at(0x24), pending = 1;
        setReg(ctx, 22, 0xFF);
        setReg(ctx, 23, 1);
        setReg(ctx, 20, 0x11D);
        do
        {
            setReg(ctx, 16, half);
            setReg(ctx, 18, pending);
            setReg(ctx, 17, top);
            if (g.ld8(half + 1u) == 0xFF)
            {
                ++pending;
                const uint32_t child = g.ld32(tree + 0x20u) + g.ld16(half + 2u) * 16u;
                g.st32(top, child + 8u);
                half = child;
                top += 4u;
            }
            else
            {
                if (!readU32(leafAt))
                    return freeTree();
                const uint32_t type = g.ld16(leafAt + 2u);
                if (type >= 0xF0u)
                {
                    g.st32(failed, 1);
                    setReg(ctx, 6, 0x730FC8u);
                    call(rdram, ctx, runtime, g.ld32(kFree), {tree});
                    const uint32_t error = stackFrame.at(0xB0);
                    g.st32(error, 0x11D);
                    g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {1}));
                    call(rdram, ctx, runtime, 0x24A068u, {error});
                    return finish(0);
                }
                g.st8(half + 1u, static_cast<uint8_t>(type));
                top -= 4u;
                --pending;
                g.st16(half + 2u, g.ld16(leafAt));
                half = g.ld32(top);
            }
        } while (pending != 0);
        setReg(ctx, 16, half);
        setReg(ctx, 18, 0);
        setReg(ctx, 17, top);
    }

    if ((g.ld32(tree) & 1u) == 0)
        return finish(tree);
    setReg(ctx, 16, 0);
    if (g.ld16(tree + 0x1Cu) == 0)
        return finish(tree);
    setReg(ctx, 17, 0);
    const uint32_t indexAt = stackFrame.at(0xCC);
    for (uint32_t i = 0; i < g.ld16(tree + 0x1Cu); ++i)
    {
        const bool ok = readU32(indexAt);
        setReg(ctx, 16, i + 1u);
        if (!ok)
            return freeTree();
        g.st16(g.ld32(tree + 0x24u) + i * 2u, g.ld16(indexAt));
        setReg(ctx, 17, (i + 1u) * 2u);
    }
    return finish(tree);
}
} // namespace fn_0027d2b8

// ===== 0x27D6B0 RwFreeWrapper27D6B0 (was 0027d6b0_RwFreeWrapper27D6B0.cpp) =====
// 0x27D6B0 RwFreeWrapper27D6B0(p): frees p with RenderWare's free function (RwEngineInstance memoryFuncs.rwfree) and
// returns what that returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0027d6b0 {
PS2X_DECOMP(0x27D6B0, RwFreeWrapper27D6B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t rwFree = g.ld32(rw_engine::kFree);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, rwFree);
    call(rdram, ctx, runtime, rwFree);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0027d6b0

// ===== 0x27D6D8 RecordSize (was 0027d6d8_RecordSize.cpp) =====
// 0x27D6D8 RecordSize(record): 0x30 + 16 bytes for each of its halfword +0x1E entries, plus 2 bytes for each of its
// halfword +0x1C extras when flags (+0) bit 1 is set.
#include "ps2x_decomp.h"
namespace fn_0027d6d8 {
PS2X_DECOMP(0x27D6D8, RecordSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t record = arg(ctx, 0);
    uint32_t size = (static_cast<uint32_t>(g.ld16(record + 0x1Eu)) << 4) + 0x30u;
    setReg(ctx, 3, g.ld32(record) & 1u);
    setReg(ctx, 2, static_cast<uint32_t>(g.ld16(record + 0x1Eu)) << 4);
    if (g.ld32(record) & 1u)
    {
        setReg(ctx, 2, static_cast<uint32_t>(g.ld16(record + 0x1Cu)) << 1);
        size += static_cast<uint32_t>(g.ld16(record + 0x1Cu)) << 1;
    }
    setReg(ctx, 5, size);
    return ret(ctx, size);
}
} // namespace fn_0027d6d8

// ===== 0x27D720 RecordListsStreamRead (was 0027d720_RecordListsStreamRead.cpp) =====
// 0x27D720 RecordListsStreamRead(stream): reads a struct chunk (0x249C28(stream, 1, &length, &version)) holding
// four u32 (0x249EF8): a version +0x38, one unused, the list count +0x40 and another unused. A version above 0x100
// reports error 0x122 (0x24A120(0x80000004), 0x24A068) and returns 0. The result {count +0, lists +4} is allocated
// with its lists (RwEngineInstance malloc 0x7310D0, count * 8 + 8, hint 0x3001E; failure reports 0x80000013 and
// returns 0) and the lists {records +0 count, +4 records} cleared. Each list then reads its record count; a list with
// records allocates them (count * 0x14, hint 0x30122, cleared by memset 0x3124F4, each +0x10 = -1) and reads each
// one's 16 bytes (0x249EA8) and its u32 +0x10 (0x249EF8). Any failed read or allocation returns 0 (what was already
// allocated is left). Returns the result.
// (The game unrolls both clearing loops by four; counts are taken as small, unsigned. The loops' a0-a3 are left
// as in the game where a later fake callee sees them.)
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0027d720 {
PS2X_DECOMP(0x27D720, RecordListsStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xF0); // errors at +0 / +0x10 / +0x20, length +0x30, version +0x34, header +0x38, count +0x48
    const uint32_t stream = arg(ctx, 0);
    constexpr uint32_t kMalloc = 0x7310D0u;
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0xA0, 20}, {0x60, 30}, {0xE0, 16}, {0xD0, 17}, {0xC0, 18},
                                                             {0xB0, 19}, {0x90, 21}, {0x80, 22}, {0x70, 23}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x50, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x50, 31, false);
        return ret(ctx, value);
    };
    auto readU32 = [&](uint32_t to) { return call(rdram, ctx, runtime, 0x249EF8u, {stream, to, 4}) != 0; };
    auto report = [&](uint32_t error, uint32_t code, uint32_t size, bool sizeKnown) {
        g.st32(error, 0x122);
        const uint32_t message = sizeKnown ? call(rdram, ctx, runtime, 0x24A120u, {code, size})
                                           : call(rdram, ctx, runtime, 0x24A120u, {code});
        g.st32(error + 4u, message);
        call(rdram, ctx, runtime, 0x24A068u, {error});
    };
    setReg(ctx, 20, stream);
    setReg(ctx, 30, 0);

    const uint32_t header = stackFrame.at(0x38), countAt = stackFrame.at(0x48);
    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 1, stackFrame.at(0x30), stackFrame.at(0x34)}) == 0)
        return finish(0);
    for (uint32_t i = 0; i < 4u; ++i)
        if (!readU32(header + 4u * i))
            return finish(0);
    const uint32_t lists = g.ld32(header + 8u);
    setReg(ctx, 17, lists);
    if (g.ld32(header) > 0x100u)
    {
        report(stackFrame.at(0), 0x80000004u, 0, false);
        return finish(0);
    }

    const uint32_t size = lists * 8u + 8u;
    setReg(ctx, 18, stackFrame.at(0x10));
    setReg(ctx, 16, size);
    const uint32_t result = call(rdram, ctx, runtime, g.ld32(kMalloc), {size, 0x3001Eu});
    if (result == 0)
    {
        report(stackFrame.at(0x10), 0x80000013u, size, true);
        return finish(0);
    }
    const uint32_t entries = result + 8u;
    g.st32(result, lists);
    g.st32(result + 4u, entries);
    setReg(ctx, 5, 0);
    if (lists != 0)
    {
        for (uint32_t i = 0; i < lists; ++i)
        {
            g.st32(entries + i * 8u, 0);
            g.st32(entries + i * 8u + 4u, 0);
        }
        setReg(ctx, 7, entries); // a3 is left at the first list
    }
    setReg(ctx, 30, result);
    setReg(ctx, 21, 0);
    if (g.ld32(header + 8u) == 0)
        return finish(result);

    setReg(ctx, 23, 0);
    setReg(ctx, 22, 0);
    for (uint32_t i = 0; i < g.ld32(header + 8u); ++i)
    {
        if (!readU32(countAt))
        {
            setReg(ctx, 17, g.ld32(countAt));
            return finish(0);
        }
        const uint32_t count = g.ld32(countAt);
        setReg(ctx, 17, count);
        if (count != 0)
        {
            const uint32_t bytes = count * 0x14u, list = g.ld32(result + 4u) + i * 8u;
            setReg(ctx, 16, bytes);
            setReg(ctx, 19, list);
            setReg(ctx, 18, stackFrame.at(0x20));
            const uint32_t records = call(rdram, ctx, runtime, g.ld32(kMalloc), {bytes, 0x30122u});
            g.st32(list + 4u, records);
            if (records == 0)
            {
                report(stackFrame.at(0x20), 0x80000013u, bytes, true);
                setReg(ctx, 18, 0);
                return finish(0);
            }
            call(rdram, ctx, runtime, 0x3124F4u, {records, 0, bytes}); // memset
            const uint32_t first = g.ld32(list + 4u);
            for (uint32_t r = 0; r < count; ++r)
                g.st32(first + 0x10u + r * 0x14u, 0xFFFFFFFFu);
            setReg(ctx, 7, first); // a3 is left at the records
            g.st32(list, count);
            setReg(ctx, 18, 0);
            uint32_t record = g.ld32(g.ld32(result + 4u) + i * 8u + 4u);
            setReg(ctx, 16, record);
            if (g.ld32(countAt) != 0)
            {
                setReg(ctx, 17, record + 0x10u);
                for (uint32_t r = 0; r < g.ld32(countAt); ++r, record += 0x14u)
                {
                    if (call(rdram, ctx, runtime, 0x249EA8u, {stream, record, 0x10}) == 0)
                        return finish(0);
                    if (!readU32(record + 0x10u))
                        return finish(0);
                    setReg(ctx, 18, r + 1u);
                    setReg(ctx, 17, record + 0x24u);
                    setReg(ctx, 16, record + 0x14u);
                }
            }
        }
        setReg(ctx, 21, i + 1u);
        setReg(ctx, 23, (i + 1u) * 8u);
        setReg(ctx, 22, (i + 1u) * 8u);
    }
    return finish(result);
}
} // namespace fn_0027d720

// ===== 0x27DB08 FreeEntryTable (was 0027db08_FreeEntryTable.cpp) =====
// 0x27DB08 FreeEntryTable(table): frees (RwEngineInstance free, 0x730FC8 + 0x10C) the pointer of each of the
// table's count (+0) 8-byte entries (array at +4, pointer in the entry's second word) that is set, then the table
// itself; returns 0.
#include "ps2x_decomp.h"
namespace fn_0027db08 {
PS2X_DECOMP(0x27DB08, FreeEntryTable, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kFree = 0x730FC8u + 0x10Cu;
    const uint32_t table = arg(ctx, 0);
    if (g.ld32(table) != 0)
    {
        uint32_t entry = g.ld32(table + 4u) + 4u;
        for (uint32_t i = 0; i < g.ld32(table); ++i, entry += 8u)
        {
            const uint32_t p = g.ld32(entry);
            if (p != 0)
                call(rdram, ctx, runtime, g.ld32(kFree), {p});
        }
    }
    call(rdram, ctx, runtime, g.ld32(kFree), {table});
    return ret(ctx, 0);
}
} // namespace fn_0027db08

// ===== 0x27DBF0 MorphGeometryStreamRead (was 0027dbf0_MorphGeometryStreamRead.cpp) =====
// 0x27DBF0 MorphGeometryStreamRead(stream, length, geometry): the delta morph plugin's geometry stream reader (the
// data 0x27E608 MorphApplyDeltaTargets blends). Reads the target count (0x249EF8) and makes the geometry's morph
// data for it (0x27E1F0; at the plugin offset gp-0x7810: count +0, 0x40-byte targets +4). Then per target:
//   a name: its length, and that many bytes (0x24D518) into a block from RwEngineInstance +0x108 (hint 0x30122) at
//   +4, or 0 for none;
//   four words: flags +8, lock mode +0xC, the run-length list's byte count +0x14 and the vertex count +0x18; the
//   list's bytes (+0x10, a block of their own);
//   with vertices, one block (+0x1C) for the deltas the flags ask for, read into it in turn: positions (flag 2,
//   12 bytes a vertex, reals, +0x20), normals (0x10, 12, reals, +0x24), prelit colours (8, 4, bytes, +0x28) and
//   texture coordinates (4, 8, reals, +0x2C); else +0x1C = 0;
//   the bounding sphere (4 reals, +0x30), and the target's geometry (+0) = geometry.
// A failed read gives 0; a failed allocation also reports error 0x80000013 with its size (0x24A120 / 0x24A068, the
// record on the stack, code 0x122). Returns the stream.
// a2 / a3 are left as the game leaves them at the delta block's allocation (fake callees in the kit hash them).
#include "ps2x_decomp.h"
namespace fn_0027dbf0 {
PS2X_DECOMP(0x27DBF0, MorphGeometryStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xF0); // the game's stack frame: read words +0 / +0x40 / +0x44, error records +0x10 .. +0x34
    constexpr uint32_t kEngine = 0x730FC8u, kReadInt = 0x249EF8u, kReadReal = 0x249EA8u, kReadBytes = 0x24D518u;
    const uint32_t stream = arg(ctx, 0), geometry = arg(ctx, 2);
    const uint32_t gp = reg(ctx, 28);
    auto at = [&](uint32_t offset) { return stackFrame.at(offset); };
    auto alloc = [&](uint32_t size) { return call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {size, 0x30122u}); };
    // a failed allocation: error 0x80000013 with its size, set through the record at `record`; the read gives 0
    auto allocFailed = [&](uint32_t record, uint32_t size) {
        g.st32(at(record), 0x122u);
        g.st32(at(record + 4u), call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size}));
        call(rdram, ctx, runtime, 0x24A068u, {at(record)});
        return ret(ctx, 0);
    };

    if (call(rdram, ctx, runtime, kReadInt, {stream, at(0x40), 4}) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x27E1F0u, {geometry, g.ld32(at(0x40))});
    const uint32_t morph = g.ld32(geometry + g.ld32(gp - 0x7810u));
    if (g.ld32(morph) == 0)
        return ret(ctx, stream);
    g.st32(at(0x48), 0);
    uint32_t index = 0;
    do
    {
        const uint32_t target = g.ld32(morph + 4u) + g.ld32(at(0x48));
        // the name
        if (call(rdram, ctx, runtime, kReadInt, {stream, at(0x44), 4}) == 0)
            return ret(ctx, 0);
        const uint32_t nameLength = g.ld32(at(0x44));
        if (nameLength != 0)
        {
            const uint32_t name = alloc(nameLength);
            g.st32(target + 4u, name);
            if (name == 0)
                return allocFailed(0x10u, g.ld32(at(0x44)));
            if (call(rdram, ctx, runtime, kReadBytes, {stream, name, g.ld32(at(0x44))}) == 0)
                return ret(ctx, 0);
        }
        else
            g.st32(target + 4u, 0);

        // flags, lock mode, the run-length list and the vertex count
        if (call(rdram, ctx, runtime, kReadInt, {stream, at(0), 0x10u}) == 0)
            return ret(ctx, 0);
        g.st32(target + 8u, g.ld32(at(0)));
        g.st32(target + 0xCu, g.ld32(at(4)));
        const uint32_t runBytes = g.ld32(at(8));
        g.st32(target + 0x14u, runBytes);
        g.st32(target + 0x18u, g.ld32(at(0xC)));
        const uint32_t runs = alloc(runBytes);
        g.st32(target + 0x10u, runs);
        if (runs == 0)
            return allocFailed(0x20u, runBytes);
        if (call(rdram, ctx, runtime, kReadBytes, {stream, runs, runBytes}) == 0)
            return ret(ctx, 0);

        // the deltas
        const uint32_t vertices = g.ld32(target + 0x18u);
        if (vertices == 0)
            g.st32(target + 0x1Cu, 0);
        else
        {
            const uint32_t flags = g.ld32(target + 8u);
            uint32_t stride = (flags & 2u) ? 12u : 0u;
            if (flags & 0x10u)
                stride += 12u;
            if (flags & 8u)
                stride += 4u;
            if (flags & 4u)
                stride += 8u;
            const uint32_t size = stride * vertices;
            setReg(ctx, 6, flags & 4u);
            setReg(ctx, 7, flags & 0x10u);
            uint32_t block = alloc(size);
            g.st32(target + 0x1Cu, block);
            if (block == 0)
                return allocFailed(0x30u, size);
            // read `bytes` into the block as reals or bytes and remember where at `field`
            auto part = [&](uint32_t fn, uint32_t bytes, uint32_t field, bool advance) {
                if (call(rdram, ctx, runtime, fn, {stream, block, bytes}) == 0)
                    return false;
                g.st32(target + field, block);
                if (advance)
                    block += bytes;
                return true;
            };
            if ((g.ld32(target + 8u) & 2u) && !part(kReadReal, g.ld32(target + 0x18u) * 12u, 0x20u, true))
                return ret(ctx, 0);
            if ((g.ld32(target + 8u) & 0x10u) && !part(kReadReal, g.ld32(target + 0x18u) * 12u, 0x24u, true))
                return ret(ctx, 0);
            if ((g.ld32(target + 8u) & 8u) && !part(kReadBytes, g.ld32(target + 0x18u) * 4u, 0x28u, true))
                return ret(ctx, 0);
            if ((g.ld32(target + 8u) & 4u) && !part(kReadReal, g.ld32(target + 0x18u) * 8u, 0x2Cu, false))
                return ret(ctx, 0);
        }

        // the bounding sphere
        if (call(rdram, ctx, runtime, kReadReal, {stream, target + 0x30u, 0x10u}) == 0)
            return ret(ctx, 0);
        ++index;
        g.st32(target, geometry);
        g.st32(at(0x48), g.ld32(at(0x48)) + 0x40u);
    } while (index < g.ld32(morph));
    return ret(ctx, stream);
}
} // namespace fn_0027dbf0

// ===== 0x27DF50 PluginArray40StreamWrite (was 0027df50_PluginArray40StreamWrite.cpp) =====
// 0x27DF50 PluginArray40StreamWrite(stream, size, object): writes the plugin block at object + gp[-0x7810] ({count,
// entries of 0x40 bytes}): the count (0x249E08, 4 bytes), then per entry its name length + 1 (0 without a name;
// strlen at *(0x730FC8 + 0xF4)) and the name (0x24D6A8), the header {+8 flags, +0xC, +0x14 size, +0x18 n}
// (16 bytes), the +0x10 data (size bytes), then by flag the n-element arrays +0x20 (2: 12 bytes each), +0x24
// (0x10: 12), +0x28 (8: 4, written raw) and +0x2C (4: 8), and the 16 bytes at +0x30 (0x249D70 = converted writes).
// Returns the stream, or 0 when a write fails.
#include "ps2x_decomp.h"
namespace fn_0027df50 {
PS2X_DECOMP(0x27DF50, PluginArray40StreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0); // the header at +0, the name length at +0x10
    constexpr uint32_t kRw = 0x730FC8u, kWriteInts = 0x249E08u, kWriteRaw = 0x24D6A8u, kWriteReals = 0x249D70u;
    const uint32_t stream = arg(ctx, 0);
    const uint32_t block = g.ld32(arg(ctx, 2) + g.ld32(reg(ctx, 28) - 0x7810u));
    const uint32_t header = stackFrame.at(0), lengthAt = stackFrame.at(0x10);

    if (call(rdram, ctx, runtime, kWriteInts, {stream, block, 4}) == 0) // a0 is still the stream
        return ret(ctx, 0);
    for (uint32_t i = 0; i < g.ld32(block); ++i)
    {
        const uint32_t entry = g.ld32(block + 4u) + i * 0x40u;
        if (const uint32_t name = g.ld32(entry + 4u); name != 0)
            g.st32(lengthAt, call(rdram, ctx, runtime, g.ld32(kRw + 0xF4u), {name}) + 1u);
        else
            g.st32(lengthAt, 0);
        if (call(rdram, ctx, runtime, kWriteInts, {stream, lengthAt, 4}) == 0)
            return ret(ctx, 0);
        if (const uint32_t name = g.ld32(entry + 4u); name != 0)
        {
            if (call(rdram, ctx, runtime, kWriteRaw, {stream, name, g.ld32(lengthAt)}) == 0)
                return ret(ctx, 0);
        }
        else
            setReg(ctx, 6, g.ld32(lengthAt)); // the game loads it either way
        g.st32(header + 0x0u, g.ld32(entry + 0x8u));
        g.st32(header + 0x4u, g.ld32(entry + 0xCu));
        g.st32(header + 0x8u, g.ld32(entry + 0x14u));
        g.st32(header + 0xCu, g.ld32(entry + 0x18u));
        if (call(rdram, ctx, runtime, kWriteInts, {stream, header, 0x10}) == 0)
            return ret(ctx, 0);
        if (call(rdram, ctx, runtime, kWriteRaw, {stream, g.ld32(entry + 0x10u), g.ld32(entry + 0x14u)}) == 0)
            return ret(ctx, 0);
        if (g.ld32(entry + 0x18u) != 0)
        {
            struct Part { uint32_t flag, at, elementSize, writer; };
            constexpr Part kParts[] = {{2, 0x20, 12, kWriteReals}, {0x10, 0x24, 12, kWriteReals},
                                       {8, 0x28, 4, kWriteRaw}, {4, 0x2C, 8, kWriteReals}};
            for (const Part &part : kParts)
            {
                if ((g.ld32(entry + 8u) & part.flag) == 0)
                    continue;
                const uint32_t size = g.ld32(entry + 0x18u) * part.elementSize;
                if (call(rdram, ctx, runtime, part.writer, {stream, g.ld32(entry + part.at), size}) == 0)
                    return ret(ctx, 0);
            }
        }
        if (call(rdram, ctx, runtime, kWriteReals, {stream, entry + 0x30u, 0x10}) == 0)
            return ret(ctx, 0);
    }
    return ret(ctx, stream);
}
} // namespace fn_0027df50

// ===== 0x27E180 GeometryPlugin122Attach (was 0027e180_GeometryPlugin122Attach.cpp) =====
// 0x27E180 GeometryPlugin122Attach() (RenderWare plugin attach): registers a 4-byte geometry plugin, id 0x122
// (RpGeometryRegisterPlugin with constructor 0x27E460, destructor 0x27E478, copy 0x27E4D0), keeps its offset at
// gp-0x7810, and on success its stream functions (RpGeometryRegisterPluginStream: read 0x27DBF0, write 0x27DF50,
// size 0x27E4D8). Returns 0 when the first register failed, else whether the stream register's result is >= 0.
#include "ps2x_decomp.h"
namespace fn_0027e180 {
PS2X_DECOMP(0x27E180, GeometryPlugin122Attach, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t pluginId = 0x122;
    call(rdram, ctx, runtime, 0x256C90u, {4, pluginId, 0x27E460u, 0x27E478u, 0x27E4D0u});
    const int64_t offset = static_cast<int64_t>(reg64(ctx, 2));
    g.st32(reg(ctx, 28) - 0x7810u, static_cast<uint32_t>(offset));
    if (offset < 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x256CD8u, {pluginId, 0x27DBF0u, 0x27DF50u, 0x27E4D8u});
    ret(ctx, static_cast<int64_t>(reg64(ctx, 2)) < 0 ? 0 : 1);
}
} // namespace fn_0027e180

// ===== 0x27E1F0 CreateVertexArrays27E1F0 (was 0027e1f0_CreateVertexArrays27E1F0.cpp) =====
// 0x27E1F0 CreateVertexArrays27E1F0(owner, count) (RenderWare plugin constructor): a 12-byte block (RwMalloc, hint
// 0x30122) goes in the owner's plugin slot (offset gp-0x7810), cleared, {count, array, array + count*64}; the array
// is count*0x44 bytes, cleared. Returns owner, or NULL when either allocation fails (the block is freed again but
// the slot keeps pointing at it, as in the game).
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0027e1f0 {
PS2X_DECOMP(0x27E1F0, CreateVertexArrays27E1F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x80);
    const uint32_t owner = arg(ctx, 0), count = arg(ctx, 1), gl = rw_engine::kGlobals;
    const uint32_t slot = owner + g.ld32(reg(ctx, 28) - 0x7810u);
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(gl + 0x108u), {0xC, 0x30122u});
    g.st32(slot, block);
    if (block == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {block, 0, 0xC});
    g.st32(block, count);
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(count)) * 0x44;
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    const uint32_t bytes = static_cast<uint32_t>(product);
    setReg(ctx, 3, 0x44);
    const uint32_t array = call(rdram, ctx, runtime, g.ld32(gl + 0x108u), {bytes, 0x30122u});
    setReg(ctx, 6, bytes); // the branch's delay slot
    if (array == 0)
    {
        call(rdram, ctx, runtime, g.ld32(gl + 0x10Cu), {block});
        return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x3124F4u, {array, 0, bytes});
    g.st32(block + 4u, array);
    g.st32(block + 8u, array + (count << 6));
    return ret(ctx, owner);
}
} // namespace fn_0027e1f0

// ===== 0x27E2E8 DestroyPluginEntryArray (was 0027e2e8_DestroyPluginEntryArray.cpp) =====
// 0x27E2E8 DestroyPluginEntryArray(object): the object's plugin slot (at the offset in gp-0x7810) holds a block
// {count +0, entries +4}. Releases each entry with 0x27E380(object, index) (count re-read each step), frees the
// entries and the block (memoryFuncs rwfree) and clears the slot. Returns object.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0027e2e8 {
PS2X_DECOMP(0x27E2E8, DestroyPluginEntryArray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t object = reg64(ctx, 4);
    const uint32_t slot = static_cast<uint32_t>(object) + g.ld32(reg(ctx, 28) - 0x7810u);
    const uint32_t block = g.ld32(slot);
    if (g.ld32(block) != 0)
    {
        uint32_t i = 0;
        do
        {
            setReg64(ctx, 4, object);
            setReg(ctx, 5, i);
            call(rdram, ctx, runtime, 0x27E380u);
            ++i;
        } while (i < g.ld32(block));
        setReg(ctx, 5, i); // a1 = the final index, as the game leaves it
    }
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {g.ld32(block + 4u)});
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {block});
    g.st32(slot, 0);
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0027e2e8

// ===== 0x27E380 ClearPluginEntry (was 0027e380_ClearPluginEntry.cpp) =====
// 0x27E380 ClearPluginEntry(object, index): the index-th 0x40-byte entry of the object's plugin table (plugin at
// object + the offset at gp - 0x7810, its entries at +4): frees its three buffers (+4, +0x10, +0x1C; RwEngineInstance
// free 0x7310D4) and zeroes it (0x3124F4 memset); returns object.
#include "ps2x_decomp.h"
namespace fn_0027e380 {
PS2X_DECOMP(0x27E380, ClearPluginEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    const uint32_t plugin = g.ld32(object + g.ld32(reg(ctx, 28) - 0x7810u));
    const uint32_t entry = g.ld32(plugin + 4u) + (arg(ctx, 1) << 6);
    for (uint32_t o : {0x04u, 0x10u, 0x1Cu})
    {
        const uint32_t buffer = g.ld32(entry + o);
        if (buffer != 0)
            call(rdram, ctx, runtime, g.ld32(0x7310D4u), {buffer});
    }
    call(rdram, ctx, runtime, 0x3124F4u, {entry, 0, 0x40});
    return ret(ctx, object);
}
} // namespace fn_0027e380

// ===== 0x27E428 GetPluginObjectFirstWord (was 0027e428_GetPluginObjectFirstWord.cpp) =====
// 0x27E428 GetPluginObjectFirstWord(object): the plugin pointer at object + (offset kept at gp - 0x7810); returns
// the first word it points to, or 0 when it is null.
#include "ps2x_decomp.h"
namespace fn_0027e428 {
PS2X_DECOMP(0x27E428, GetPluginObjectFirstWord, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slot = arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x7810u);
    setReg(ctx, 4, slot);
    const uint32_t plugin = g.ld32(slot);
    if (plugin == 0)
        return ret(ctx, 0);
    return ret(ctx, g.ld32(plugin));
}
} // namespace fn_0027e428

// ===== 0x27E460 ClearPluginWord7810 (was 0027e460_ClearPluginWord7810.cpp) =====
// 0x27E460 ClearPluginWord7810(object) (reached through a pointer; its funcs2 entry 0x27E450 starts with the tail of
// the function before): the delta morph plugin's constructor for a geometry: clears the word at object + the plugin
// offset at gp - 0x7810 (the morph data pointer). Returns object.
#include "ps2x_decomp.h"
namespace fn_0027e460 {
PS2X_DECOMP(0x27E460, ClearPluginWord7810, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0);
    g.st32(object + g.ld32(reg(ctx, 28) - 0x7810u), 0);
    return ret(ctx, object);
}
} // namespace fn_0027e460

// ===== 0x27E478 ReleasePlugin7810 (was 0027e478_ReleasePlugin7810.cpp) =====
// 0x27E478 ReleasePlugin7810(obj): when obj's plugin word (obj + the offset at gp - 0x7810) points at something whose
// first word is set, 0x27E2E8(obj); then clears the plugin word; returns obj.
#include "ps2x_decomp.h"
namespace fn_0027e478 {
PS2X_DECOMP(0x27E478, ReleasePlugin7810, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t offsetAt = reg(ctx, 28) - 0x7810u;
    uint32_t offset = g.ld32(offsetAt);
    const uint32_t p = g.ld32(obj + offset);
    if (p != 0 && g.ld32(p) != 0)
    {
        call(rdram, ctx, runtime, 0x27E2E8u);
        offset = g.ld32(offsetAt);
    }
    g.st32(obj + offset, 0);
    setReg(ctx, 3, obj + offset);
    return ret(ctx, obj);
}
} // namespace fn_0027e478

// ===== 0x27E4D0 ReturnSelf_27E4D0 (was 0027e4d0_ReturnSelf_27E4D0.cpp) =====
// 0x27E4D0 ReturnSelf(object): returns its first argument unchanged (the whole 64-bit register, as daddu copies it).
#include "ps2x_decomp.h"
namespace fn_0027e4d0 {
PS2X_DECOMP(0x27E4D0, ReturnSelf_27E4D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
} // namespace fn_0027e4d0

// ===== 0x27E4D8 VertexArraysStreamSize27E4D8 (was 0027e4d8_VertexArraysStreamSize27E4D8.cpp) =====
// 0x27E4D8 VertexArraysStreamSize27E4D8(owner) (RenderWare plugin stream size): 0 without the owner's block (plugin
// slot at gp-0x7810), 4 for an empty one; else 4, plus for each 0x40-byte entry: 4, the name (+4) with its 0 when
// there is one (strlen hook, engine globals + 0xF4), 0x10 + the entry's +0x14 bytes, and +0x18 items of a size made
// from the flags (+8): 12 for bit 2, +12 for bit 0x10, +4 for bit 8, +8 for bit 4; then 0x10 more.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0027e4d8 {
PS2X_DECOMP(0x27E4D8, VertexArraysStreamSize27E4D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    const uint32_t block = g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x7810u));
    if (block == 0)
        return ret(ctx, 0);
    uint32_t size = 4;
    for (uint32_t i = 0; i < g.ld32(block); ++i)
    {
        const uint32_t entry = g.ld32(block + 4u) + i * 0x40u;
        size += 4;
        const uint32_t name = g.ld32(entry + 4u), flags = g.ld32(entry + 8u);
        if (name != 0)
            size += 1u + call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0xF4u), {name});
        const uint32_t base = (flags & 2u) != 0 ? 0xCu : 0u;
        uint32_t item = (flags & 0x10u) != 0 ? base + 0xCu : base;
        if ((flags & 8u) != 0)
            item += 4u;
        size += 0x10u + g.ld32(entry + 0x14u);
        const uint32_t itemSize = (flags & 4u) != 0 ? item + 8u : item;
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(itemSize)) *
                                static_cast<int32_t>(g.ld32(entry + 0x18u));
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product))); // mult: LO / HI
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
        // a0-a2 as the game's loop leaves them (the next strlen call sees them)
        setReg(ctx, 4, (flags & 4u) != 0 ? static_cast<uint32_t>(product) : (flags & 0x10u));
        setReg(ctx, 5, g.ld32(entry + 0x14u));
        setReg(ctx, 6, item);
        size += static_cast<uint32_t>(product) + 0x10u;
    }
    return ret(ctx, size);
}
} // namespace fn_0027e4d8

// ===== 0x27E608 MorphApplyDeltaTargets (was 0027e608_MorphApplyDeltaTargets.cpp) =====
// 0x27E608 MorphApplyDeltaTargets(object): blends delta morph targets into the object's geometry (object +0x18).
// The geometry's morph data (at its plugin offset gp-0x7810) holds the target count (+0), the targets (+4, 0x40
// bytes each) and the weights last applied (+8); the object's own data (at its plugin offset gp-0x7804) holds the
// current weights (+0) and a callback (+8). For each target whose weight changed (c.eq.s), the geometry is locked
// (0x256620 RpGeometryLock with the target's +0xC) and the target's run-length list (+0x10 bytes, +0x14 of them:
// bit 0x80 = that many (low 7 bits) vertices get a delta, else that many are skipped) drives up to four passes by
// its flags (+8): 2 positions (morph target 0's +0x14, deltas +0x20) and 0x10 normals (+0x18, deltas +0x24) get
// (current - last) * delta; 8 prelit colours (geometry +0x30, byte deltas +0x28) lose cvt.w.s(last * delta) and
// gain cvt.w.s(current * delta) per byte (A, B, G, R order); 4 texture coordinates (geometry +0x34, deltas +0x2C)
// get (current - last) * delta. Then the geometry is unlocked (0x256670) and the weight remembered. Last the
// callback runs with the object, which is returned.
// a1-a3 are left as the game leaves them at the unlock and the callback (fake callees in the kit hash them).
// PS2RECOMP-QUIRK: float subtracts / multiplies / adds and cvt.s.w / cvt.w.s (PS2 rules) through the upper_fpu helpers.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0027e608 {
PS2X_DECOMP(0x27E608, MorphApplyDeltaTargets, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xE0); // the game's stack frame: the object and the geometry's arrays at +0 .. +0x14
    const uint32_t object = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);
    const float savedF20 = ctx->f[20];
    float &delta = ctx->f[20]; // kept in f20 like the game
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    g.st32(stackFrame.at(0), object);
    auto finish = [&]() {
        const uint32_t self = g.ld32(stackFrame.at(0));
        call(rdram, ctx, runtime, g.ld32(object + g.ld32(gp - 0x7804u) + 8u), {self});
        delta = savedF20;
        return ret(ctx, g.ld32(stackFrame.at(0)));
    };

    const uint32_t geometry = g.ld32(object + 0x18u);
    const uint32_t morph = g.ld32(geometry + g.ld32(gp - 0x7810u));
    const uint32_t own = object + g.ld32(gp - 0x7804u);
    if (morph == 0)
        return finish();
    setReg(ctx, 5, 0);
    if (g.ld32(own) == 0)
        return finish();
    const uint32_t target0 = g.ld32(geometry + 0x5Cu);
    const uint32_t vertices = g.ld32(target0 + 0x14u), normals = g.ld32(target0 + 0x18u);
    const uint32_t colours = g.ld32(geometry + 0x30u), texCoords = g.ld32(geometry + 0x34u);
    g.st32(stackFrame.at(8), normals);
    g.st32(stackFrame.at(4), vertices);
    g.st32(stackFrame.at(0xC), colours);
    g.st32(stackFrame.at(0x10), texCoords);
    setReg(ctx, 6, colours);
    if (g.ld32(morph) == 0)
        return finish();

    for (uint32_t i = 0;;)
    {
        const uint32_t next = i + 1u;
        setReg(ctx, 6, next);
        g.st32(stackFrame.at(0x14), next);
        const uint32_t weightOffset = i * 4u;
        const float current = ldf(g.ld32(own) + weightOffset), last = ldf(g.ld32(morph + 8u) + weightOffset);
        if (!eq_s(current, last))
        {
            delta = sub_s(current, last);
            const uint32_t target = g.ld32(morph + 4u) + (i << 6);
            const uint32_t uvDeltas = g.ld32(target + 0x2Cu), posDeltas = g.ld32(target + 0x20u);
            const uint32_t normalDeltas = g.ld32(target + 0x24u), colourDeltas = g.ld32(target + 0x28u);
            const uint32_t runs = target + 0x10u; // {bytes, count}
            call(rdram, ctx, runtime, 0x256620u, {geometry, g.ld32(target + 0xCu)});

            // positions / normals / texture coordinates: base[vertex] += delta * deltas[k] (3 or 2 floats)
            auto addDeltas = [&](uint32_t base, uint32_t deltas, uint32_t floats) {
                const uint32_t count = g.ld32(runs + 4u);
                setReg(ctx, 5, count);
                if (count == 0)
                    return;
                const uint32_t bytes = g.ld32(runs);
                const uint32_t stride = floats * 4u;
                uint32_t vertex = 0, offset = 0;
                for (uint32_t run = 0; run < g.ld32(runs + 4u);)
                {
                    const uint32_t runAt = bytes + run;
                    const uint32_t b = g.ld8(runAt);
                    if ((b & 0x80u) == 0)
                        vertex += b & 0x7Fu;
                    else if ((b & 0x7Fu) != 0)
                    {
                        for (uint32_t k = 0; k < (g.ld8(runAt) & 0x7Fu); k = (k + 1u) & 0xFFu)
                        {
                            const uint32_t to = base + vertex * stride, from = deltas + offset;
                            const float x = ldf(to), y = ldf(to + 4u);
                            const float z = floats == 3u ? ldf(to + 8u) : 0.0f;
                            stf(to, add_s(x, mul_s(delta, ldf(from))));
                            stf(to + 4u, add_s(y, mul_s(delta, ldf(from + 4u))));
                            if (floats == 3u)
                                stf(to + 8u, add_s(z, mul_s(delta, ldf(from + 8u))));
                            ++vertex;
                            offset += stride;
                        }
                    }
                    ++run;
                }
                setReg(ctx, 5, g.ld32(runs + 4u));
                setReg(ctx, 6, offset);
                setReg(ctx, 7, bytes);
            };
            const uint32_t flags = g.ld32(target + 8u);
            if (flags & 2u)
                addDeltas(g.ld32(stackFrame.at(4)), posDeltas, 3);
            if (g.ld32(target + 8u) & 0x10u)
                addDeltas(g.ld32(stackFrame.at(8)), normalDeltas, 3);
            if (g.ld32(target + 8u) & 8u)
            {
                const uint32_t count = g.ld32(runs + 4u);
                setReg(ctx, 5, count);
                uint32_t vertex = 0, offset = 0;
                for (uint32_t run = 0; run < g.ld32(runs + 4u);)
                {
                    const uint32_t b = g.ld8(g.ld32(runs) + run);
                    if ((b & 0x80u) == 0)
                        vertex += b & 0x7Fu;
                    else if ((b & 0x7Fu) != 0)
                    {
                        for (uint32_t k = 0; k < (g.ld8(g.ld32(runs) + run) & 0x7Fu); k = (k + 1u) & 0xFFu)
                        {
                            const uint32_t from = colourDeltas + offset;
                            const uint32_t to = vertex * 4u + g.ld32(stackFrame.at(0xC));
                            const float d3 = cvtsw(static_cast<int32_t>(g.ld8(from + 3u)));
                            const float lastW = ldf(g.ld32(morph + 8u) + weightOffset);
                            const float currentW = ldf(g.ld32(own) + weightOffset);
                            int32_t c3 = static_cast<int32_t>(g.ld8(to + 3u));
                            int32_t c2 = static_cast<int32_t>(g.ld8(to + 2u));
                            int32_t c1 = static_cast<int32_t>(g.ld8(to + 1u));
                            int32_t c0 = static_cast<int32_t>(g.ld8(to));
                            // take off the last weight's share, byte by byte (A, B, G, R)
                            c3 -= cvtws(mul_s(lastW, d3));
                            g.st8(to + 3u, static_cast<uint8_t>(c3));
                            c2 -= cvtws(mul_s(lastW, cvtsw(static_cast<int32_t>(g.ld8(from + 2u)))));
                            g.st8(to + 2u, static_cast<uint8_t>(c2));
                            c1 -= cvtws(mul_s(lastW, cvtsw(static_cast<int32_t>(g.ld8(from + 1u)))));
                            g.st8(to + 1u, static_cast<uint8_t>(c1));
                            c0 -= cvtws(mul_s(lastW, cvtsw(static_cast<int32_t>(g.ld8(from)))));
                            g.st8(to, static_cast<uint8_t>(c0));
                            // and add the current one's
                            c3 += cvtws(mul_s(currentW, cvtsw(static_cast<int32_t>(g.ld8(from + 3u)))));
                            g.st8(to + 3u, static_cast<uint8_t>(c3));
                            c2 += cvtws(mul_s(currentW, cvtsw(static_cast<int32_t>(g.ld8(from + 2u)))));
                            g.st8(to + 2u, static_cast<uint8_t>(c2));
                            c1 += cvtws(mul_s(currentW, cvtsw(static_cast<int32_t>(g.ld8(from + 1u)))));
                            g.st8(to + 1u, static_cast<uint8_t>(c1));
                            c0 += cvtws(mul_s(currentW, cvtsw(static_cast<int32_t>(g.ld8(from)))));
                            g.st8(to, static_cast<uint8_t>(c0));
                            setReg(ctx, 6, static_cast<uint32_t>(c0));
                            setReg(ctx, 7, to + 4u);
                            ++vertex;
                            offset += 4u;
                        }
                    }
                    ++run;
                }
                setReg(ctx, 5, g.ld32(runs + 4u));
            }
            if (g.ld32(target + 8u) & 4u)
                addDeltas(g.ld32(stackFrame.at(0x10)), uvDeltas, 2);
            call(rdram, ctx, runtime, 0x256670u, {geometry});
        }
        // remember the weight
        ctx->f[0] = ldf(g.ld32(own) + weightOffset);
        stf(g.ld32(morph + 8u) + weightOffset, ctx->f[0]);
        i = g.ld32(stackFrame.at(0x14));
        setReg(ctx, 5, i);
        if (i >= g.ld32(morph))
            break;
    }
    return finish();
}
} // namespace fn_0027e608

// ===== 0x27EBF0 SetMorphTargetSource (was 0027ebf0_SetMorphTargetSource.cpp) =====
// 0x27EBF0 SetMorphTargetSource(object, source): the plugin block at object + gp[-0x7804] is {values, table}; the
// count is 0x27E428(object[0x18]) (asked again on every loop pass, as in the game).
// Without a source it clears the table's +8 slots and its +0 (when there is a table). With one it first makes what
// is missing: the table (count * 8 + 0x18 bytes from *(0x7310D0), flags 0x30122, cleared with 0x3124F4; +0xC = the
// zeroed list after the header, +8 = the pointer list after that) and the values (count * 4 bytes); a failed
// allocation reports {0x122, 0x24A120(0x80000013, size)} to 0x24A068 and returns 0. Then table {+0 source, +4 0},
// and for each i: when i < source[0] and the source's entry {.., value*} at source[4] + i * 8 has a value, slot i
// of +8 = that pointer, of +0xC = 0, and values[i] = the float it points at; otherwise all three are 0.
// Returns the object (0 when the object is 0 after an allocation, as in the game).
// PS2RECOMP-QUIRK: the floats are copied through f0 (the last one is left there as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0027ebf0 {
PS2X_DECOMP(0x27EBF0, SetMorphTargetSource, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0); // an error at +0 or +0x10
    constexpr uint32_t kFlags = 0x30122u;
    const uint32_t object = arg(ctx, 0), source = arg(ctx, 1);
    const uint32_t block = object + g.ld32(reg(ctx, 28) - 0x7804u);
    auto count = [&] { return call(rdram, ctx, runtime, 0x27E428u, {g.ld32(object + 0x18u)}); };
    // a cleared allocation, or the error report
    auto allocate = [&](uint32_t size, uint32_t errorAt) {
        const uint32_t memory = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {size, kFlags});
        if (memory == 0)
        {
            g.st32(errorAt, 0x122u);
            g.st32(errorAt + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size}));
            call(rdram, ctx, runtime, 0x24A068u, {errorAt});
            return 0u;
        }
        call(rdram, ctx, runtime, 0x3124F4u, {memory, 0, size});
        return memory;
    };

    if (source == 0)
    {
        if (g.ld32(block + 4u) == 0)
            return ret(ctx, object);
        for (uint32_t i = 0; i < count(); ++i)
            g.st32(g.ld32(g.ld32(block + 4u) + 8u) + i * 4u, 0);
        g.st32(g.ld32(block + 4u), 0);
        return ret(ctx, object);
    }

    if (g.ld32(block + 4u) == 0)
    {
        const uint32_t n = count();
        const uint32_t table = allocate(n * 8u + 0x18u, stackFrame.at(0));
        if (table == 0)
            return ret(ctx, 0);
        g.st32(table + 0xCu, table + 0x18u);
        g.st32(table + 0x8u, table + 0x18u + n * 4u);
        g.st32(object + g.ld32(reg(ctx, 28) - 0x7804u) + 4u, table);
        setReg(ctx, 5, object); // the game tests the object in a1
        if (object == 0)
            return ret(ctx, 0);
    }
    if (g.ld32(block) == 0)
    {
        const uint32_t at = object + g.ld32(reg(ctx, 28) - 0x7804u);
        const uint32_t size = count() << 2;
        const uint32_t values = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {size, kFlags});
        g.st32(at, values);
        if (values == 0)
        {
            g.st32(stackFrame.at(0x10), 0x122u);
            g.st32(stackFrame.at(0x14), call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size}));
            call(rdram, ctx, runtime, 0x24A068u, {stackFrame.at(0x10)});
            return ret(ctx, 0);
        }
        call(rdram, ctx, runtime, 0x3124F4u, {values, 0, size});
        if (object == 0)
            return ret(ctx, 0);
    }

    const uint32_t table = g.ld32(block + 4u), values = g.ld32(block);
    g.st32(table, source);
    g.st32(table + 4u, 0);
    for (uint32_t i = 0; i < count(); ++i)
    {
        const uint32_t entry = g.ld32(source + 4u) + i * 8u;
        if (i < g.ld32(source))
            setReg(ctx, 5, entry); // left in a1 for 0x27E428
        if (i < g.ld32(source) && g.ld32(entry + 4u) != 0)
        {
            g.st32(g.ld32(table + 8u) + i * 4u, g.ld32(entry + 4u));
            g.st32(g.ld32(table + 0xCu) + i * 4u, 0);
            ctx->f[0] = fbits(g.ld32(g.ld32(entry + 4u)));
            g.st32(values + i * 4u, g.ld32(g.ld32(entry + 4u)));
        }
        else
        {
            g.st32(g.ld32(table + 0xCu) + i * 4u, 0);
            g.st32(g.ld32(table + 8u) + i * 4u, 0);
            g.st32(values + i * 4u, 0);
        }
    }
    return ret(ctx, object);
}
} // namespace fn_0027ebf0

// ===== 0x27EE88 AddMorphTime (was 0027ee88_AddMorphTime.cpp) =====
// 0x27EE88 AddMorphTime(object, delta f12): advances the object's morph animation (the table at plugin block
// object + gp[-0x7804] + 4: +0 source, +4 total time, +8 current keys, +0xC slot times, +0x10 callback, +0x14 its
// data) by delta. For each slot (count from 0x27E428(object[0x18]), asked again on every pass) with a current key
// {start +0, end +4, duration +8, 1 / duration +0xC, next +0x10}: its time grows by delta and, while it passes the
// key's duration, moves on to the next key (source entries[slot].keys + next * 0x14; -1 ends the slot), noting a
// loop when the next key lies before the current one. The slot's value (block +0) is then interpolated
// start + time * (1 / duration) * (end - start). After a loop the callback(object, data) is called.
// Returns the object.
// PS2RECOMP-QUIRK: float adds / multiplies and compares; the f0-f3 left are the game's.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0027ee88 {
PS2X_DECOMP(0x27EE88, AddMorphTime, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    const float delta = ctx->f[12];
    const uint32_t block = object + g.ld32(reg(ctx, 28) - 0x7804u);
    const uint32_t table = g.ld32(block + 4u);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3];

    f0 = add_s(ldf(table + 4u), delta);
    uint32_t keys = g.ld32(table + 8u), times = g.ld32(table + 0xCu);
    stf(table + 4u, f0);
    bool looped = false;
    uint32_t a2 = reg(ctx, 6), a3 = reg(ctx, 7), t0 = reg(ctx, 8), t1 = reg(ctx, 9);
    for (uint32_t i = 0; i < call(rdram, ctx, runtime, 0x27E428u, {g.ld32(object + 0x18u)});
         ++i, keys += 4u, times += 4u)
    {
        a3 = keys + 4u;
        t1 = times + 4u;
        t0 = i + 1u;
        uint32_t current = g.ld32(keys);
        if (current == 0)
            continue;
        f0 = add_s(ldf(times), delta);
        stf(times, f0);
        f1 = ldf(current + 8u);
        if (lt_s(f1, f0))
        {
            f0 = sub_s(f0, f1);
            for (;;)
            {
                const uint32_t next = g.ld32(current + 0x10u);
                stf(times, f0);
                if (next == 0xFFFFFFFFu)
                {
                    g.st32(keys, 0);
                    break;
                }
                const uint32_t old = g.ld32(keys);
                const uint32_t entries = g.ld32(g.ld32(table) + 4u);
                const uint32_t key = g.ld32(entries + i * 8u + 4u) + g.ld32(old + 0x10u) * 0x14u;
                f1 = ldf(times);
                f0 = ldf(key + 8u);
                looped |= key < old;
                g.st32(keys, key);
                if (!lt_s(f0, f1))
                    break;
                f0 = sub_s(f1, f0);
                current = key;
            }
        }
        a2 = g.ld32(keys);
        if (a2 != 0)
        {
            f3 = ldf(a2);
            f1 = ldf(times);
            f2 = ldf(a2 + 0xCu);
            f0 = ldf(a2 + 4u);
            f1 = mul_s(f1, f2);
            f0 = sub_s(f0, f3);
            f1 = mul_s(f1, f0);
            f3 = add_s(f3, f1);
            stf(g.ld32(block) + i * 4u, f3);
        }
    }
    if (looped)
    {
        if (const uint32_t callback = g.ld32(table + 0x10u); callback != 0)
        {
            // the loop's registers are left in a2 / a3 / t0 / t1
            setReg(ctx, 6, a2);
            setReg(ctx, 7, a3);
            setReg(ctx, 8, t0);
            setReg(ctx, 9, t1);
            call(rdram, ctx, runtime, callback, {object, g.ld32(table + 0x14u)});
        }
    }
    return ret(ctx, object);
}
} // namespace fn_0027ee88

// ===== 0x27F038 AtomicPlugin122Attach (was 0027f038_AtomicPlugin122Attach.cpp) =====
// 0x27F038 AtomicPlugin122Attach() (RenderWare plugin attach): registers a 12-byte atomic plugin, id 0x122
// (RpAtomicRegisterPlugin with constructor 0x27F1F0, destructor 0x27F210, copy 0x27F280), keeps its offset at
// gp-0x7804, and on success sets its stream always / rights callbacks (0x27F3A0, 0x27F3E0). Returns 1, or 0 when
// the register failed (negative offset).
#include "ps2x_decomp.h"
namespace fn_0027f038 {
PS2X_DECOMP(0x27F038, AtomicPlugin122Attach, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t pluginId = 0x122;
    call(rdram, ctx, runtime, 0x255E78u, {0xC, pluginId, 0x27F1F0u, 0x27F210u, 0x27F280u});
    const int64_t offset = static_cast<int64_t>(reg64(ctx, 2));
    g.st32(reg(ctx, 28) - 0x7804u, static_cast<uint32_t>(offset));
    if (offset < 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x255F40u, {pluginId, 0x27F3A0u});
    call(rdram, ctx, runtime, 0x255F68u, {pluginId, 0x27F3E0u});
    ret(ctx, 1);
}
} // namespace fn_0027f038

// ===== 0x27F0A8 SetHandler48 (was 0027f0a8_SetHandler48.cpp) =====
// 0x27F0A8 SetHandler48(obj): keeps obj+0x48 in the record at obj + the offset held at gp-0x7804 (+8), then obj+0x48
// = 0x27E608 (a game function); returns obj.
#include "ps2x_decomp.h"
namespace fn_0027f0a8 {
PS2X_DECOMP(0x27F0A8, SetHandler48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0x48);
    const uint32_t t2 = obj + g.ld32(gp - 0x7804);
    g.st32(t2 + 8, t1);
    g.st32(obj + 0x48, 0x27E608u);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_0027f0a8

// ===== 0x27F0D0 TakePendingAndUpdate (was 0027f0d0_TakePendingAndUpdate.cpp) =====
// 0x27F0D0 TakePendingAndUpdate(obj): the plugin data of obj (offset at gp-0x7804) holds a pending word at +8; if
// it is set, it moves to obj+0x48 and the pending word is cleared. Then 0x27F4E8(obj, ...); returns what that
// returns.
#include "ps2x_decomp.h"
namespace fn_0027f0d0 {
PS2X_DECOMP(0x27F0D0, TakePendingAndUpdate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t pluginData = obj + g.ld32(reg(ctx, 28) - 0x7804u);
    const uint32_t pending = g.ld32(pluginData + 8u);
    if (pending != 0)
    {
        g.st32(obj + 0x48u, pending);
        g.st32(pluginData + 8u, 0);
    }
    setReg(ctx, 3, pluginData);
    setReg(ctx, 2, pending);
    call(rdram, ctx, runtime, 0x27F4E8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0027f0d0

// ===== 0x27F108 GetOrCreatePluginArray (was 0027f108_GetOrCreatePluginArray.cpp) =====
// 0x27F108 GetOrCreatePluginArray(object): the object's plugin array (object + the offset at gp - 0x7804); when not
// made yet, allocates 4 bytes for each of the 0x27E428(object +0x18) entries (RwEngineInstance malloc 0x7310D0, hint
// 0x30122) and zeroes it (memset), or on failure reports RwError {0x122, _rwerror(0x80000013, bytes)} (0x24A120,
// 0x24A068). Returns the array (0 on failure).
#include "ps2x_decomp.h"
namespace fn_0027f108 {
PS2X_DECOMP(0x27F108, GetOrCreatePluginArray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: the RwError record is at its +0
    const uint32_t object = arg(ctx, 0);
    const uint32_t slot = object + g.ld32(reg(ctx, 28) - 0x7804u);
    if (g.ld32(slot) != 0)
        return ret(ctx, g.ld32(slot));
    const uint32_t bytes = call(rdram, ctx, runtime, 0x27E428u, {g.ld32(object + 0x18u)}) << 2;
    const uint32_t array = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {bytes, 0x30122});
    g.st32(slot, array);
    if (array != 0)
        call(rdram, ctx, runtime, 0x3124F4u, {array, 0, bytes});
    else
    {
        g.st32(stackFrame.at(0), 0x122);
        g.st32(stackFrame.at(4), call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, bytes}));
        call(rdram, ctx, runtime, 0x24A068u, {stackFrame.at(0)});
    }
    return ret(ctx, g.ld32(slot));
}
} // namespace fn_0027f108

// ===== 0x27F1C0 SetPluginPair (was 0027f1c0_SetPluginPair.cpp) =====
// 0x27F1C0 SetPluginPair(object, a, b): the plugin record pointed to by the word at object + (offset at gp - 0x7804)
// + 4 gets +0x10 = a and +0x14 = b; returns object.
#include "ps2x_decomp.h"
namespace fn_0027f1c0 {
PS2X_DECOMP(0x27F1C0, SetPluginPair, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x7804u);
    setReg(ctx, 3, offset);
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t slot = arg(ctx, 0) + offset;
    setReg(ctx, 4, slot);
    const uint32_t record = g.ld32(slot + 4u);
    setReg(ctx, 7, record);
    g.st32(record + 0x14u, arg(ctx, 2));
    g.st32(record + 0x10u, arg(ctx, 1));
    return retVoid(ctx);
}
} // namespace fn_0027f1c0

// ===== 0x27F1F0 ClearPluginWords7804 (was 0027f1f0_ClearPluginWords7804.cpp) =====
// 0x27F1F0 ClearPluginWords7804(object) (reached through a pointer; its funcs2 entry 0x27F1E0 starts with the tail
// of the function before): clears the three words at object + the plugin offset at gp - 0x7804 (+8, +0, +4, in the
// game's order). Returns object.
#include "ps2x_decomp.h"
namespace fn_0027f1f0 {
PS2X_DECOMP(0x27F1F0, ClearPluginWords7804, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0);
    const uint32_t words = object + g.ld32(reg(ctx, 28) - 0x7804u);
    g.st32(words + 8u, 0);
    g.st32(words, 0);
    g.st32(words + 4u, 0);
    return ret(ctx, object);
}
} // namespace fn_0027f1f0

// ===== 0x27F210 FreePluginBuffers7804 (was 0027f210_FreePluginBuffers7804.cpp) =====
// 0x27F210 FreePluginBuffers7804(obj): frees (memoryFuncs rwfree) and clears the two buffers at +0 / +4 of obj's
// plugin data (obj + the offset at gp - 0x7804), and clears its +8; returns obj.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0027f210 {
PS2X_DECOMP(0x27F210, FreePluginBuffers7804, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t data = obj + g.ld32(reg(ctx, 28) - 0x7804u);
    for (uint32_t at = data; at <= data + 4u; at += 4u)
    {
        const uint32_t block = g.ld32(at);
        setReg(ctx, 4, block);
        setReg(ctx, 3, 0x730000u);
        if (block != 0)
        {
            const uint32_t fn = g.ld32(rw_engine::kFree);
            setReg(ctx, 2, fn);
            call(rdram, ctx, runtime, fn);
            g.st32(at, 0);
        }
    }
    g.st32(data + 8u, 0);
    return ret(ctx, obj);
}
} // namespace fn_0027f210

// ===== 0x27F280 CopyPluginArray27F280 (was 0027f280_CopyPluginArray27F280.cpp) =====
// 0x27F280 CopyPluginArray27F280(dst, src) (plugin copy callback; the extension sits at the plugin offset
// gp-0x7804): only when src has an owner (+0x18) with a non-zero count (0x27E428). dst's extension gets a new zeroed
// block of 4 * (dst owner's count) bytes (RwMalloc, hint 0x30122; NULL = error 0x80000013 with the size, 0x122 in
// the error record, return NULL), then src's words copied in (0x1D7F70 memcpy, 4 * src count bytes) or, without
// src words, that many bytes cleared (0x3124F4 memset); +4 = 0 and +8 = src's +8. Returns dst.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0027f280 {
PS2X_DECOMP(0x27F280, CopyPluginArray27F280, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: callees see the same stack addresses
    const uint64_t dst64 = reg64(ctx, 4);
    const uint32_t dst = static_cast<uint32_t>(dst64), src = arg(ctx, 1);
    if (g.ld32(src + 0x18u) == 0)
        return ret(ctx, dst);
    const uint32_t count = call(rdram, ctx, runtime, 0x27E428u, {g.ld32(src + 0x18u)});
    if (count == 0)
        return ret(ctx, dst);
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x7804u);
    const uint32_t to = dst + offset, from = src + offset;
    const uint32_t bytes = call(rdram, ctx, runtime, 0x27E428u, {g.ld32(dst + 0x18u)}) << 2;
    setReg(ctx, 3, 0x730000);
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {bytes, 0x30122u});
    g.st32(to, block);
    if (block == 0)
    {
        const uint32_t error = stackFrame.at(0);
        g.st32(error, 0x122);
        setReg(ctx, 2, 0x122);
        call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, bytes});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x3124F4u, {block, 0u, bytes});
    if (dst != 0)
    {
        const uint32_t words = g.ld32(from);
        if (words != 0)
            call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(to), words, count << 2});
        else
            call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(to), 0u, count << 2});
    }
    const uint32_t extra = g.ld32(from + 8u);
    g.st32(to + 4u, 0);
    g.st32(to + 8u, extra);
    return ret(ctx, dst);
}
} // namespace fn_0027f280

// ===== 0x27F3A0 Check27E428Then27F0A8 (was 0027f3a0_Check27E428Then27F0A8.cpp) =====
// 0x27F3A0 Check27E428Then27F0A8(obj): calls 0x27E428(obj's +0x18) and, when that gives non-zero, 0x27F0A8(obj).
// Returns 1 either way.
#include "ps2x_decomp.h"
namespace fn_0027f3a0 {
PS2X_DECOMP(0x27F3A0, Check27E428Then27F0A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x27E428u, {g.ld32(obj + 0x18u)});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 1);
    call(rdram, ctx, runtime, 0x27F0A8u, {obj});
    return ret(ctx, 1);
}
} // namespace fn_0027f3a0

// ===== 0x27F3E0 TakePendingAndUpdateWith1 (was 0027f3e0_TakePendingAndUpdateWith1.cpp) =====
// 0x27F3E0 TakePendingAndUpdateWith1(a): calls TakePendingAndUpdate (0x27F0D0) with a and 1; returns 1.
#include "ps2x_decomp.h"
namespace fn_0027f3e0 {
PS2X_DECOMP(0x27F3E0, TakePendingAndUpdateWith1, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 5, 1);
    call(rdram, ctx, runtime, 0x27F0D0u);
    return ret(ctx, 1);
}
} // namespace fn_0027f3e0

// ===== 0x27F400 RegisterAndStart122 (was 0027f400_RegisterAndStart122.cpp) =====
// 0x27F400 RegisterAndStart122(): 0x225798(0, 0x122, 0x27F458, 0x27F498) (plugin with its add / release refs), then
// 0x27E180() and 0x27F038(); 1 when all worked, else 0.
#include "ps2x_decomp.h"
namespace fn_0027f400 {
PS2X_DECOMP(0x27F400, RegisterAndStart122, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x225798u, {0, 0x122u, 0x27F458u, 0x27F498u});
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x27E180u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x27F038u);
    return ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
} // namespace fn_0027f400

// ===== 0x27F458 AddRef77F4 (was 0027f458_AddRef77F4.cpp) =====
// 0x27F458 AddRef77F4(x): the first user (count at gp - 0x77F4 still 0) runs 0x27F4D8(1); then counts it up;
// returns x.
#include "ps2x_decomp.h"
namespace fn_0027f458 {
PS2X_DECOMP(0x27F458, AddRef77F4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    const uint32_t counter = reg(ctx, 28) - 0x77F4u;
    const uint32_t before = g.ld32(counter);
    setReg(ctx, 2, before);
    if (before == 0)
        call(rdram, ctx, runtime, 0x27F4D8u, {1});
    const uint32_t count = g.ld32(counter) + 1u;
    setReg(ctx, 3, count);
    g.st32(counter, count);
    return ret(ctx, x);
}
} // namespace fn_0027f458

// ===== 0x27F498 ReleaseRef77F4 (was 0027f498_ReleaseRef77F4.cpp) =====
// 0x27F498 ReleaseRef77F4(x): counts down the reference count at gp - 0x77F4 and runs 0x27F4E0(x) when it reaches 0;
// returns x.
#include "ps2x_decomp.h"
namespace fn_0027f498 {
PS2X_DECOMP(0x27F498, ReleaseRef77F4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    const uint32_t count = g.ld32(reg(ctx, 28) - 0x77F4u) - 1u;
    g.st32(reg(ctx, 28) - 0x77F4u, count);
    setReg(ctx, 2, count);
    if (count == 0)
        call(rdram, ctx, runtime, 0x27F4E0u);
    return ret(ctx, x);
}
} // namespace fn_0027f498

// ===== 0x27F4D8 Return1_27F4D8 (was 0027f4d8_Return1_27F4D8.cpp) =====
// 0x27F4D8 Return1_27F4D8(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_0027f4d8 {
PS2X_DECOMP(0x27F4D8, Return1_27F4D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_0027f4d8

// ===== 0x27F4E0 Return1_27F4E0 (was 0027f4e0_Return1_27F4E0.cpp) =====
// 0x27F4E0 Return1_27F4E0(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_0027f4e0 {
PS2X_DECOMP(0x27F4E0, Return1_27F4E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_0027f4e0

// ===== 0x27F4E8 SetupAtomicPipelines (was 0027f4e8_SetupAtomicPipelines.cpp) =====
// 0x27F4E8 SetupAtomicPipelines(obj): 0x256598(obj->geometry (+0x18), 0x27F548, 0x265168(0x1002E)), then
// obj->pipeline (+0x6C) = 0x265168(2). Returns obj (the whole register).
#include "ps2x_decomp.h"
namespace fn_0027f4e8 {
PS2X_DECOMP(0x27F4E8, SetupAtomicPipelines, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t geometry = g.ld32(static_cast<uint32_t>(obj) + 0x18u);
    const uint32_t pipeline = call(rdram, ctx, runtime, 0x265168u, {0x1002Eu});
    call(rdram, ctx, runtime, 0x256598u, {geometry, 0x27F548u, pipeline});
    const uint32_t atomicPipeline = call(rdram, ctx, runtime, 0x265168u, {2});
    g.st32(static_cast<uint32_t>(obj) + 0x6Cu, atomicPipeline);
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0027f4e8

// ===== 0x27F548 SetField08ReturnSelf (was 0027f548_SetField08ReturnSelf.cpp) =====
// 0x27F548 SetField08ReturnSelf(object, value): object->+0x08 = value; returns object.
#include "ps2x_decomp.h"
namespace fn_0027f548 {
PS2X_DECOMP(0x27F548, SetField08ReturnSelf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 2, reg64(ctx, 4));
    g.st32(reg(ctx, 2) + 0x08u, arg(ctx, 1));
    return retVoid(ctx);
}
} // namespace fn_0027f548

// ===== 0x27F558 MatFXMaterialReleaseEffects (was 0027f558_MatFXMaterialReleaseEffects.cpp) =====
// 0x27F558 MatFXMaterialReleaseEffects(effects): a material's MatFX data (two 0x40-byte effect slots, each with a type
// at +0x20, switch through the table at 0x6ACC20): bump map (1) destroys the textures at +4 and +8 (0x22ADD0
// RwTextureDestroy, when set), environment map (2) the one at +4, dual (4) the one at +0, UV transform (5) just
// clears +0 / +4; types 0, 3 and 6 up do nothing. Then the whole 0x90 bytes are zeroed (memset 0x3124F4).
// Returns effects.
// a1 holds the slot's offset (index * 0x40) at each destroy call, as in the game.
#include "ps2x_decomp.h"
namespace fn_0027f558 {
PS2X_DECOMP(0x27F558, MatFXMaterialReleaseEffects, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kTextureDestroy = 0x22ADD0u, kMemset = 0x3124F4u;
    const uint32_t slots = arg(ctx, 0);
    auto destroy = [&](uint32_t texture) {
        if (texture != 0)
            call(rdram, ctx, runtime, kTextureDestroy, {texture});
    };
    for (uint32_t index = 0; index < 2u; ++index)
    {
        const uint32_t offset = index << 6, slot = slots + offset;
        setReg(ctx, 5, offset);
        switch (g.ld32(slot + 0x20u))
        {
        case 1:
            destroy(g.ld32(slot + 4u));
            destroy(g.ld32(slot + 8u));
            break;
        case 2:
            destroy(g.ld32(slot + 4u));
            break;
        case 4:
            destroy(g.ld32(slot));
            break;
        case 5:
            g.st32(slot + 4u, 0);
            g.st32(slot, 0);
            break;
        default:
            break;
        }
    }
    call(rdram, ctx, runtime, kMemset, {slots, 0, 0x90u});
    return ret(ctx, slots);
}
} // namespace fn_0027f558

// ===== 0x27F640 MatFXMaterialCopy (was 0027f640_MatFXMaterialCopy.cpp) =====
// 0x27F640 MatFXMaterialCopy(dst, src): the MatFX plugin's material copy callback: copies src's MatFX data (its
// plugin slot at the offset in gp-0x77E8, two effect slots typed 1 bump map, 2 environment map, 4 dual, 5 UV
// transform) to dst. Gives 0 when src has none, or when dst has none and making one fails (free list at *0x67E698,
// RwEngineInstance +0x118, hint 0x30120; a new one is cleared, 0x90 bytes, and stored). Then dst gets src's mode
// (0x2806F0, named SetTextureFilterMode: it sets the MatFX effects, with the record's +0x80) and each of src's
// two 64-byte slots is copied by its type at +0x20 (jump table 0x6ACC40) through the slot accessors:
//   1: first type-1 word and minus float (0x280C48 / 0x280C90) to 0x280BA0 / 0x280BF0, then the slot's +4 / +8
//      textures are copied raw and each gets one more reference (+0x54);
//   2: the type-2 word 4 / word 0 / float 8 / word C (0x280E98 / 0x280EE0 / 0x280F70 / 0x280F28) to 0x280CE0 (only
//      when word 4 is set) / 0x280D88 / 0x280E48 / 0x280DD8;
//   4: the type-4 word 0 and pair (0x281118 / 0x281160 into the frame) to 0x280FB8 (when set) / 0x281078;
//   5: the type-5 pair (0x281220 into the frame) to 0x2811C8;
//   0, 3 and 6 up: nothing.
// Quirk of the original: after a type-5 slot, src and dst become what 0x281220 / 0x2811C8 return (both return their
// object, so this changes nothing in practice). Returns dst.
// PS2RECOMP-QUIRK: none of its own float math (it only moves floats); kept in f20 like the game.
#include "ps2x_decomp.h"
namespace fn_0027f640 {
PS2X_DECOMP(0x27F640, MatFXMaterialCopy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xC0); // the game's stack frame: the out-parameters at +0 / +4 / +8 / +0xC
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t dstObject = arg(ctx, 0);
    uint32_t src = arg(ctx, 1), dst = dstObject;
    const uint32_t gp = reg(ctx, 28);
    const float savedF20 = ctx->f[20];
    float &f20 = ctx->f[20];
    auto finish = [&](uint32_t value) {
        f20 = savedF20;
        return ret(ctx, value);
    };

    const uint32_t srcRecord = g.ld32(src + g.ld32(gp - 0x77E8u));
    if (srcRecord == 0)
        return finish(0);
    uint32_t dstRecord = g.ld32(dstObject + g.ld32(gp - 0x77E8u));
    if (dstRecord == 0)
    {
        setReg(ctx, 3, 0x730000u);
        setReg(ctx, 6, 0x680000u); // the game's lui base for the free list stays in a2
        dstRecord = call(rdram, ctx, runtime, g.ld32(kEngine + 0x118u), {g.ld32(0x67E698u), 0x30120u});
        if (dstRecord == 0)
            return finish(0);
        call(rdram, ctx, runtime, 0x3124F4u, {dstRecord, 0, 0x90u});
        g.st32(dstObject + g.ld32(gp - 0x77E8u), dstRecord);
    }
    call(rdram, ctx, runtime, 0x2806F0u, {dstObject, g.ld32(srcRecord + 0x80u)});

    const uint32_t outs = stackFrame.at(0);
    for (uint32_t index = 0; index < 2u; ++index)
    {
        const uint32_t offset = index << 6;
        setReg(ctx, 5, offset);
        switch (g.ld32(srcRecord + offset + 0x20u))
        {
        case 1:
        {
            const uint32_t to = dstRecord + offset, from = srcRecord + offset;
            const uint32_t word = call(rdram, ctx, runtime, 0x280C48u, {src});
            call(rdram, ctx, runtime, 0x280C90u, {src});
            f20 = ctx->f[0];
            call(rdram, ctx, runtime, 0x280BA0u, {dst, word});
            ctx->f[12] = f20;
            call(rdram, ctx, runtime, 0x280BF0u, {dst});
            const uint32_t first = g.ld32(from + 4u);
            g.st32(to + 4u, first);
            g.st32(to + 8u, g.ld32(from + 8u));
            if (first != 0)
                g.st32(first + 0x54u, g.ld32(first + 0x54u) + 1u);
            const uint32_t second = g.ld32(to + 8u);
            if (second != 0)
                g.st32(second + 0x54u, g.ld32(second + 0x54u) + 1u);
            break;
        }
        case 2:
        {
            const uint32_t texture = call(rdram, ctx, runtime, 0x280E98u, {src});
            const uint32_t word0 = call(rdram, ctx, runtime, 0x280EE0u, {src});
            call(rdram, ctx, runtime, 0x280F70u, {src});
            f20 = ctx->f[0];
            const uint32_t wordC = call(rdram, ctx, runtime, 0x280F28u, {src});
            if (texture != 0)
                call(rdram, ctx, runtime, 0x280CE0u, {dst, texture});
            call(rdram, ctx, runtime, 0x280D88u, {dst, word0});
            call(rdram, ctx, runtime, 0x280DD8u, {dst, wordC});
            ctx->f[12] = f20;
            call(rdram, ctx, runtime, 0x280E48u, {dst});
            break;
        }
        case 4:
        {
            const uint32_t texture = call(rdram, ctx, runtime, 0x281118u, {src});
            call(rdram, ctx, runtime, 0x281160u, {src, outs, outs + 4u});
            if (texture != 0)
                call(rdram, ctx, runtime, 0x280FB8u, {dst, texture});
            call(rdram, ctx, runtime, 0x281078u, {dst, g.ld32(outs), g.ld32(outs + 4u)});
            break;
        }
        case 5:
        {
            const uint32_t newSrc = call(rdram, ctx, runtime, 0x281220u, {src, outs + 8u, outs + 0xCu});
            dst = call(rdram, ctx, runtime, 0x2811C8u, {dst, g.ld32(outs + 8u), g.ld32(outs + 0xCu)});
            src = newSrc;
            break;
        }
        default:
            break;
        }
    }
    return finish(dstObject);
}
} // namespace fn_0027f640

// ===== 0x27F8D8 MatFXMaterialStreamWrite (was 0027f8d8_MatFXMaterialStreamWrite.cpp) =====
// 0x27F8D8 MatFXMaterialStreamWrite(stream, length, material): the MatFX plugin's material stream writer (its data at
// the plugin offset in gp-0x77E8; effect types 1 bump map, 2 environment map, 4 dual, 5 UV transform). Writes
// the mode (+0x80), then for each of the two 64-byte slots its type (+0x20) and by type (jump table 0x6ACC60, the
// type read back from the frame):
//   1: minus the float at +0xC (0x249D70), then for the textures at +4 and +8 a "present" flag and, when present,
//      the texture itself (0x2232D8 RwTextureStreamWrite);
//   2: the float at +8 (written straight from the slot), the word at +0xC, then the flag and texture at +4;
//   4: the words at +4 and +8, then the flag and texture at +0;
//   0, 3, 5: nothing more.
// Every word goes through 0x249E08 from the frame (4 bytes). Any failed write gives 0; returns the stream.
// PS2RECOMP-QUIRK: neg.s on the +0xC float (through the upper_fpu helper).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0027f8d8 {
PS2X_DECOMP(0x27F8D8, MatFXMaterialStreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90); // the game's stack frame: the words written are staged at +0 .. +0x18
    constexpr uint32_t kWriteInt = 0x249E08u, kWriteReal = 0x249D70u, kTextureWrite = 0x2232D8u;
    const uint32_t stream = arg(ctx, 0), texture = arg(ctx, 2);
    const uint32_t record = g.ld32(texture + g.ld32(reg(ctx, 28) - 0x77E8u));
    auto at = [&](uint32_t offset) { return stackFrame.at(offset); };
    auto writeWord = [&](uint32_t offset, uint32_t value) {
        g.st32(at(offset), value);
        return call(rdram, ctx, runtime, kWriteInt, {stream, at(offset), 4u}) != 0;
    };
    // a present flag, then the texture when there is one
    auto writeTexture = [&](uint32_t offset, uint32_t tex) {
        if (!writeWord(offset, tex != 0 ? 1u : 0u))
            return false;
        if (g.ld32(at(offset)) == 0)
            return true;
        return call(rdram, ctx, runtime, kTextureWrite, {tex, stream}) != 0;
    };

    if (!writeWord(0, g.ld32(record + 0x80u)))
        return ret(ctx, 0);
    for (uint32_t index = 0; index < 2u; ++index)
    {
        const uint32_t slot = record + (index << 6);
        if (!writeWord(4, g.ld32(slot + 0x20u)))
            return ret(ctx, 0);
        bool ok = true;
        switch (g.ld32(at(4)))
        {
        case 1:
            ctx->f[0] = neg_s(fbits(g.ld32(slot + 0xCu))); // left in f0, as in the game
            g.st32(at(8), std::bit_cast<uint32_t>(ctx->f[0]));
            if (call(rdram, ctx, runtime, kWriteReal, {stream, at(8), 4u}) == 0)
                return ret(ctx, 0);
            if (!writeTexture(0xC, g.ld32(slot + 4u)))
                return ret(ctx, 0);
            ok = writeTexture(0x10, g.ld32(slot + 8u));
            break;
        case 2:
            if (call(rdram, ctx, runtime, kWriteReal, {stream, slot + 8u, 4u}) == 0)
                return ret(ctx, 0);
            if (!writeWord(0, g.ld32(slot + 0xCu)))
                return ret(ctx, 0);
            ok = writeTexture(0x14, g.ld32(slot + 4u));
            break;
        case 4:
            if (!writeWord(0, g.ld32(slot + 4u)) || !writeWord(0, g.ld32(slot + 8u)))
                return ret(ctx, 0);
            ok = writeTexture(0x18, g.ld32(slot));
            break;
        default:
            break;
        }
        if (!ok)
            return ret(ctx, 0);
    }
    return ret(ctx, stream);
}
} // namespace fn_0027f8d8

// ===== 0x27FB70 MatFXMaterialStreamRead (was 0027fb70_MatFXMaterialStreamRead.cpp) =====
// 0x27FB70 MatFXMaterialStreamRead(stream, length, material): the MatFX plugin's material stream reader (its data at
// the plugin offset in gp-0x77E8, made when missing: free list at *0x67E698, RwEngineInstance +0x118, hint
// 0x30120, cleared, 0x90 bytes; a failure gives 0). Reads the effects mode and sets it (0x2806F0), then for each
// of the two effect slots its type (jump table 0x6ACC80) and by type:
//   1 bump map: a real (the bumpiness), a flag + texture, a flag + texture; with the first texture the slot gets
//     both (+4, +8) and +0x10 = 1 / the height (+0xC) of the first texture's raster; else the second goes through
//     0x280858 (MatFXSetBumpMapTexture) and is destroyed, or the slot's +4 / +8 are cleared; then 0x280BF0 with
//     the real;
//   2 environment map: a real (coefficient), a word (frame buffer alpha), a flag + texture: 0x280CE0 with the
//     texture (then destroyed), 0x280E48 with the real, 0x280DD8 with the word;
//   4 dual: two words (8 bytes), a flag + texture: 0x280FB8 with the texture (then destroyed), 0x281078 with the
//     words;
//   0, 3, 5 and 6 up: nothing more.
// A "flag + texture" reads the flag (0x249EF8); when set it finds the texture chunk (0x249C28, type 6) and reads
// it (0x2233D0) with the error state saved (0x24A0D8) around it: a failed read whose error is 0x80000000 or 0x16
// counts as "no texture"; any other error is put back (0x24A068) and fails. When the bump map's second texture
// fails, the first is destroyed. Every word / real goes through the frame (0x249EF8 / 0x249EA8). Any failed read
// gives 0; returns the stream.
// PS2RECOMP-QUIRK: cvt.s.w / div.s for the bump map's 1 / height (through the upper_fpu helpers).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0027fb70 {
PS2X_DECOMP(0x27FB70, MatFXMaterialStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x110); // the game's stack frame: error records at +0 .. +0x40, read words at +0x30 .. +0x70
    constexpr uint32_t kEngine = 0x730FC8u;
    constexpr uint32_t kReadInt = 0x249EF8u, kReadReal = 0x249EA8u, kFindChunk = 0x249C28u, kErrorGet = 0x24A0D8u,
                       kErrorSet = 0x24A068u, kTextureRead = 0x2233D0u, kTextureDestroy = 0x22ADD0u;
    const uint32_t stream = arg(ctx, 0), material = arg(ctx, 2);
    const uint32_t gp = reg(ctx, 28);
    auto at = [&](uint32_t offset) { return stackFrame.at(offset); };
    auto read = [&](uint32_t fn, uint32_t offset, uint32_t bytes) {
        return call(rdram, ctx, runtime, fn, {stream, at(offset), bytes}) != 0;
    };
    // a flag, then (when set) the texture chunk; false = fail. texture = 0 when there is none.
    auto readTexture = [&](uint32_t flagOffset, uint32_t errorOffset, uint32_t &texture) {
        texture = 0;
        if (!read(kReadInt, flagOffset, 4u))
            return false;
        if (g.ld32(at(flagOffset)) == 0)
            return true;
        if (call(rdram, ctx, runtime, kFindChunk, {stream, 6, 0, 0}) == 0)
            return false;
        call(rdram, ctx, runtime, kErrorGet, {at(errorOffset)});
        texture = call(rdram, ctx, runtime, kTextureRead, {stream});
        if (texture != 0)
            return true;
        call(rdram, ctx, runtime, kErrorGet, {at(errorOffset)});
        const uint32_t error = g.ld32(at(errorOffset) + 4u);
        if (error == 0x80000000u || error == 0x16u)
            return true;
        call(rdram, ctx, runtime, kErrorSet, {at(errorOffset)});
        return false;
    };

    uint32_t record = g.ld32(material + g.ld32(gp - 0x77E8u));
    if (record == 0)
    {
        setReg(ctx, 3, 0x730000u);
        setReg(ctx, 6, 0x680000u); // the game's lui base for the free list stays in a2
        record = call(rdram, ctx, runtime, g.ld32(kEngine + 0x118u), {g.ld32(0x67E698u), 0x30120u});
        if (record == 0)
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x3124F4u, {record, 0, 0x90u});
        g.st32(material + g.ld32(gp - 0x77E8u), record);
    }
    if (!read(kReadInt, 0x50, 4u))
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x2806F0u, {material, g.ld32(at(0x50))});

    for (uint32_t index = 0; index < 2u; ++index)
    {
        if (!read(kReadInt, 0x54, 4u))
            return ret(ctx, 0);
        switch (g.ld32(at(0x54)))
        {
        case 1: // bump map
        {
            const uint32_t slot = record + (index << 6);
            uint32_t bumped, bump;
            if (!read(kReadReal, 0x58, 4u))
                return ret(ctx, 0);
            if (!readTexture(0x5C, 0x00, bumped))
                return ret(ctx, 0);
            if (!readTexture(0x60, 0x10, bump))
            {
                if (bumped != 0)
                    call(rdram, ctx, runtime, kTextureDestroy, {bumped});
                return ret(ctx, 0);
            }
            if (bumped != 0)
            {
                const uint32_t raster = g.ld32(bumped);
                ctx->f[1] = cvtsw(static_cast<int32_t>(g.ld32(raster + 0xCu)));
                g.st32(slot + 8u, bump);
                g.st32(slot + 4u, bumped);
                ctx->f[0] = div_s(1.0f, ctx->f[1]);
                g.st32(slot + 0x10u, std::bit_cast<uint32_t>(ctx->f[0]));
                setReg(ctx, 2, raster);
            }
            else if (bump != 0)
            {
                call(rdram, ctx, runtime, 0x280858u, {material, bump});
                call(rdram, ctx, runtime, kTextureDestroy, {bump});
            }
            else
            {
                g.st32(slot + 8u, 0);
                g.st32(slot + 4u, 0);
            }
            ctx->f[12] = fbits(g.ld32(at(0x58)));
            call(rdram, ctx, runtime, 0x280BF0u, {material});
            break;
        }
        case 2: // environment map
        {
            uint32_t texture;
            if (!read(kReadReal, 0x64, 4u) || !read(kReadInt, 0x68, 4u))
                return ret(ctx, 0);
            if (!readTexture(0x6C, 0x20, texture))
                return ret(ctx, 0);
            if (texture != 0)
            {
                call(rdram, ctx, runtime, 0x280CE0u, {material, texture});
                call(rdram, ctx, runtime, kTextureDestroy, {texture});
            }
            ctx->f[12] = fbits(g.ld32(at(0x64)));
            call(rdram, ctx, runtime, 0x280E48u, {material});
            call(rdram, ctx, runtime, 0x280DD8u, {material, g.ld32(at(0x68))});
            break;
        }
        case 4: // dual
        {
            uint32_t texture;
            if (!read(kReadInt, 0x30, 8u))
                return ret(ctx, 0);
            if (!readTexture(0x70, 0x40, texture))
                return ret(ctx, 0);
            if (texture != 0)
            {
                call(rdram, ctx, runtime, 0x280FB8u, {material, texture});
                call(rdram, ctx, runtime, kTextureDestroy, {texture});
            }
            call(rdram, ctx, runtime, 0x281078u, {material, g.ld32(at(0x30)), g.ld32(at(0x34))});
            break;
        }
        default:
            break;
        }
    }
    return ret(ctx, stream);
}
} // namespace fn_0027fb70

// ===== 0x280040 SamplingRecordStreamSize (was 00280040_SamplingRecordStreamSize.cpp) =====
// 0x280040 SamplingRecordStreamSize(object): the stream size of the object's sampling record (its plugin slot at
// the offset in gp-0x77E8; 0 when it has none or its mode +0x80 is 0): 4, plus for each of its two 0x40-byte halves
// 4 and, by the half's kind (+0x20, a jump table at 0x6ACCA0 in the game): kind 1 4 + two names (+4 and +8), kind 2
// 8 + the name at +4, kind 4 8 + the name at +0; a name counts 0x10 + 0x223278(name), or 4 when missing.
#include "ps2x_decomp.h"
namespace fn_00280040 {
PS2X_DECOMP(0x280040, SamplingRecordStreamSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    const uint32_t record = g.ld32(object + g.ld32(reg(ctx, 28) - 0x77E8u));
    if (record == 0 || g.ld32(record + 0x80u) == 0)
        return ret(ctx, 0);
    uint32_t size = 4;
    for (uint32_t half = 0; half < 2; ++half)
    {
        const uint32_t at = record + half * 0x40u;
        auto nameSize = [&](uint32_t name) -> uint32_t
        {
            if (name == 0)
                return 4;
            setReg(ctx, 5, half * 0x40u); // the game's a1
            return call(rdram, ctx, runtime, 0x223278u, {name}) + 0x10u;
        };
        size += 4;
        switch (g.ld32(at + 0x20u))
        {
        case 1:
            size += 4;
            size += nameSize(g.ld32(at + 4u));
            size += nameSize(g.ld32(at + 8u));
            break;
        case 2:
            size += 8;
            size += nameSize(g.ld32(at + 4u));
            break;
        case 4:
            size += 8;
            size += nameSize(g.ld32(at));
            break;
        default: // 0, 3, 5 and others add nothing more
            break;
        }
    }
    return ret(ctx, size);
}
} // namespace fn_00280040

// ===== 0x280150 CreateMaskedTexture (was 00280150_CreateMaskedTexture.cpp) =====
// 0x280150 CreateMaskedTexture (mask, base): builds a new texture from base's raster image with mask's raster as its alpha (or a solid white
// mask when there is none): both rasters are read into 32-bit images (0x226DB0 / 0x226EC8 / 0x228130), the base image is
// resized to the mask's size when they differ (0x228F60), the mask applied (0x227030, 0x227140), a raster format found
// (0x228200; flag 0x9000 added when the source raster's +0x23 has bit 7) and a raster and texture made from it (0x2286C0,
// 0x228198, 0x22AD40). The texture gets the source's filter byte and its address modes when both nibbles agree (else
// 0), and a name that interleaves the two textures' names (base's twice without a mask), at most 30 characters
// (0x22AE08). Returns the texture
#include "decomp_d.h"
namespace fn_00280150 {
PS2X_DECOMP(0x280150, CreateMaskedTexture, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x100);
    const uint32_t mask = arg(ctx, 0), base = arg(ctx, 1);
    const uint32_t sp = frame.at(0);
    const auto result = [&]() { return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto newImage = [&](uint32_t w, uint32_t h) {
        jal(rdram, ctx, runtime, 0x226DB0u, {w, h, 0x20});
        const uint32_t image = result();
        jal(rdram, ctx, runtime, 0x226EC8u, {image});
        return image;
    };
    const uint32_t baseRaster = g.ld32(base);
    g.st32(sp + 0x40, 0);
    const uint32_t baseW = g.ld32(baseRaster + 0xC), baseH = g.ld32(baseRaster + 0x10);
    g.st32(sp + 0x44, baseW);
    g.st32(sp + 0x48, baseH);
    uint32_t colour = newImage(baseW, baseH);
    jal(rdram, ctx, runtime, 0x228130u, {colour, baseRaster});
    uint32_t w, h, alpha;
    const uint32_t baseName = base + 0x10;
    const auto pointFormat = [&]() {
        for (uint32_t k = 0; k < 4; ++k)
            g.st32(sp + 0x4C + k * 4, sp + 0x30 + k * 4);
    };
    if (mask != 0)
    {
        const uint32_t maskRaster = g.ld32(mask);
        g.st32(sp + 0x40, maskRaster);
        w = g.ld32(maskRaster + 0xC);
        h = g.ld32(maskRaster + 0x10);
        alpha = newImage(w, h);
        jal(rdram, ctx, runtime, 0x228130u, {alpha, g.ld32(sp + 0x40)});
        pointFormat();
    }
    else
    {
        h = g.ld32(baseRaster + 0x10);
        w = g.ld32(baseRaster + 0xC);
        alpha = newImage(w, h);
        pointFormat();
        for (int32_t row = 0; row < static_cast<int32_t>(h); ++row) // solid white
        {
            if (static_cast<int32_t>(w) <= 0)
                continue;
            const uint32_t pixels = g.ld32(alpha + 0x14);
            for (uint32_t col = 0; col < w; ++col)
                g.st32(g.ld32(alpha + 0x10) * row + pixels + col * 4, 0xFFFFFFFFu);
        }
    }
    if (w != g.ld32(sp + 0x44) || h != g.ld32(sp + 0x48))
    {
        const uint32_t resized = newImage(w, h);
        jal(rdram, ctx, runtime, 0x228F60u, {resized, colour});
        jal(rdram, ctx, runtime, 0x226E58u, {colour});
        colour = resized;
    }
    jal(rdram, ctx, runtime, 0x227030u, {colour});
    jal(rdram, ctx, runtime, 0x227140u, {alpha, colour});
    jal(rdram, ctx, runtime, 0x228200u, {alpha, 4, g.ld32(sp + 0x4C), g.ld32(sp + 0x50), g.ld32(sp + 0x54), g.ld32(sp + 0x58)});
    const uint32_t sourceFlags = mask != 0 ? g.ld8(g.ld32(sp + 0x40) + 0x23) : g.ld8(baseRaster + 0x23);
    const uint32_t format = g.ld32(sp + 0x3C);
    if ((sourceFlags << 8) & 0x8000)
        g.st32(sp + 0x3C, format | 0x9000);
    jal(rdram, ctx, runtime, 0x2286C0u, {g.ld32(sp + 0x30), g.ld32(sp + 0x34), g.ld32(sp + 0x38), g.ld32(sp + 0x3C)});
    const uint32_t raster = result();
    jal(rdram, ctx, runtime, 0x228198u, {raster, alpha});
    jal(rdram, ctx, runtime, 0x22AD40u, {raster});
    const uint32_t texture = result();
    // filter byte, and the address modes (+0x50 nibbles) only when u and v agree
    const uint32_t filtering = mask != 0 ? g.ld32(mask + 0x50) : g.ld32(base + 0x50);
    const uint32_t u = (filtering & 0xF00) >> 8, v = (filtering & 0xF000) >> 12;
    const uint32_t mode = (u ^ v) != 0 ? 0 : u;
    uint32_t bits = (g.ld32(texture + 0x50) & 0xFFFF00FFu) | (mode << 8) | (mode << 12);
    bits = (bits & 0xFFFFFF00u) | (filtering & 0xFF);
    g.st32(texture + 0x50, bits);
    setReg(ctx, 5, mode << 12); // left in a1 / a2 by the game
    setReg(ctx, 6, filtering & 0xFF);
    jal(rdram, ctx, runtime, 0x226E58u, {alpha});
    jal(rdram, ctx, runtime, 0x226E58u, {colour});
    jal(rdram, ctx, runtime, 0x3124F4u, {sp, 0, 0x20});
    // the name: one character from each name in turn
    const uint32_t names = sp + 0x20;
    if (mask != 0)
    {
        g.st32(names + 4, baseName);
        g.st32(names, mask + 0x10);
    }
    else
    {
        g.st32(names, baseName);
        g.st32(names + 4, baseName);
    }
    uint32_t out = sp;
    int32_t length = 0;
    while (length < 30 && (g.ld8(g.ld32(names)) != 0 || g.ld8(g.ld32(names + 4)) != 0))
    {
        for (uint32_t k = 0; k < 2; ++k)
        {
            const uint32_t p = g.ld32(names + k * 4);
            const uint32_t c = g.ld8(p);
            if (c != 0)
            {
                g.st8(out, c);
                g.st32(names + k * 4, p + 1);
                ++out;
                ++length;
            }
        }
    }
    g.st8(out, 0);
    setReg(ctx, 6, names); // left by the copy loop
    setReg(ctx, 7, out);
    setReg(ctx, 8, length);
    jal(rdram, ctx, runtime, 0x22AE08u, {texture, sp});
    ret(ctx, texture);
}
} // namespace fn_00280150

// ===== 0x2805C0 AttachPlugins2805C0 (was 002805c0_AttachPlugins2805C0.cpp) =====
// 0x2805C0 AttachPlugins2805C0(): registers plugin 0x120 with six RenderWare plugin registries, in order, stopping
// at the first failure (negative result): 0x225798 (frame; size 0, callbacks 0x2812F8 / 0x281290), 0x257E00 (size 4,
// 0x281398 / 0x2813B0 / 0x27F640) storing its offset at gp-0x77E8, 0x257E48 stream callbacks (0x27FB70 / 0x27F8D8 /
// 0x280040), 0x255E78 (size 4, 0x281420 / 0x281438 / 0x281450) to gp-0x77E4, 0x255F08 (0x2814A8 / 0x281478 /
// 0x281508), 0x25B7A8 (size 4, 0x281520 / 0x281538 / 0x281550) to gp-0x77E0, 0x25B7F0 (0x2815A8 / 0x281578 /
// 0x281608). Returns 1 when all worked, else 0.
#include "ps2x_decomp.h"
namespace fn_002805c0 {
PS2X_DECOMP(0x2805C0, AttachPlugins2805C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame
    const uint32_t gp = reg(ctx, 28);
    const auto failed = [&](uint32_t v) { return static_cast<int32_t>(v) < 0; };
    if (failed(call(rdram, ctx, runtime, 0x225798u, {0u, 0x120u, 0x2812F8u, 0x281290u})))
        return ret(ctx, 0);
    uint32_t v = call(rdram, ctx, runtime, 0x257E00u, {4u, 0x120u, 0x281398u, 0x2813B0u, 0x27F640u});
    g.st32(gp - 0x77E8u, v);
    if (failed(v) || failed(call(rdram, ctx, runtime, 0x257E48u, {0x120u, 0x27FB70u, 0x27F8D8u, 0x280040u})))
        return ret(ctx, 0);
    v = call(rdram, ctx, runtime, 0x255E78u, {4u, 0x120u, 0x281420u, 0x281438u, 0x281450u});
    g.st32(gp - 0x77E4u, v);
    if (failed(v) || failed(call(rdram, ctx, runtime, 0x255F08u, {0x120u, 0x2814A8u, 0x281478u, 0x281508u})))
        return ret(ctx, 0);
    v = call(rdram, ctx, runtime, 0x25B7A8u, {4u, 0x120u, 0x281520u, 0x281538u, 0x281550u});
    g.st32(gp - 0x77E0u, v);
    if (failed(v))
        return ret(ctx, 0);
    v = call(rdram, ctx, runtime, 0x25B7F0u, {0x120u, 0x2815A8u, 0x281578u, 0x281608u});
    return ret(ctx, failed(v) ? 0u : 1u);
}
} // namespace fn_002805c0

// ===== 0x2806F0 SetTextureFilterMode (was 002806f0_SetTextureFilterMode.cpp) =====
// 0x2806F0 SetTextureFilterMode(texture, mode): the texture's sampling record (its plugin slot at the offset in
// gp-0x77E8) is made when missing (free list at *0x67E698, RwEngineInstance +0x118, hint
// 0x30120; cleared, 0x90 bytes; a failure gives 0). A different mode than the record's +0x80 (or mode 0) first
// releases the old setup (0x27F558). Then +0x80 = mode and (jump table 0x6ACCC0) 1: +0x20 = 1; 2: +0x20 = 2;
// 3: +0x20 = 1, +0x60 = 2; 4: +0x20 = 4 and 0x281078(texture, 5, 6); 5: +0x20 = 5; 6: +0x20 = 5, +0x60 = 4 and
// 0x281078(texture, 5, 6). Last the texture's sampling bits are rebuilt (0x281730). Returns the texture.
#include "ps2x_decomp.h"
namespace fn_002806f0 {
PS2X_DECOMP(0x2806F0, SetTextureFilterMode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t texture = arg(ctx, 0), mode = arg(ctx, 1);
    const uint32_t gp = reg(ctx, 28);
    uint32_t record = g.ld32(texture + g.ld32(gp - 0x77E8u));
    if (record == 0)
    {
        setReg(ctx, 3, 0x730000u);
        setReg(ctx, 6, 0x680000u); // the game's lui base for the free list stays in a2
        record = call(rdram, ctx, runtime, g.ld32(kEngine + 0x118u), {g.ld32(0x67E698u), 0x30120u});
        if (record == 0)
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x3124F4u, {record, 0, 0x90u});
        g.st32(texture + g.ld32(gp - 0x77E8u), record);
    }
    if (mode == 0 || (g.ld32(record + 0x80u) != 0 && g.ld32(record + 0x80u) != mode))
        call(rdram, ctx, runtime, 0x27F558u, {record});
    g.st32(record + 0x80u, mode);
    switch (mode)
    {
    case 1: g.st32(record + 0x20u, 1); break;
    case 2: g.st32(record + 0x20u, 2); break;
    case 3:
        g.st32(record + 0x60u, 2);
        g.st32(record + 0x20u, 1);
        break;
    case 4:
        g.st32(record + 0x20u, 4);
        call(rdram, ctx, runtime, 0x281078u, {texture, 5, 6});
        break;
    case 5: g.st32(record + 0x20u, 5); break;
    case 6:
        g.st32(record + 0x60u, 4);
        g.st32(record + 0x20u, 5);
        call(rdram, ctx, runtime, 0x281078u, {texture, 5, 6});
        break;
    default: break;
    }
    call(rdram, ctx, runtime, 0x281730u, {texture});
    return ret(ctx, texture);
}
} // namespace fn_002806f0

// ===== 0x280858 MatFXSetBumpMapTexture (was 00280858_MatFXSetBumpMapTexture.cpp) =====
// 0x280858 MatFXSetBumpMapTexture(material, texture): sets the bump texture of the material's bump-map effect (the
// first of the two 0x40-byte effect slots at material + gp[-0x77E8] whose +0x20 type is 1; slot 0 is taken as
// null when none is). The slot's old bump texture (+8) and bumped texture (+4) are destroyed (0x22ADD0); +0x10 is
// cleared only along with the bumped one. With no texture, +0x10 = 1 / the height (+0xC) of the material
// texture's raster and the material is returned. Otherwise the texture is kept (+8, its refcount +0x54 grows);
// when its raster, or the material texture's raster, has no height the material is returned. The bumped
// texture's name is the two names (texture + 0x10) interleaved a character at a time (the material
// texture's first, at most 30 characters); it is looked up in the current dictionary (0x22B070, then 0x22AFD8)
// and used (refcount + 1) when found, else built by 0x2818F0(material texture, texture) (0 returned when that
// fails) and added to the dictionary (0x22AF48). Then +0x10 = 1 / the bumped raster's height; returns the material.
// PS2RECOMP-QUIRK: 1.0 / cvt.s.w(height) with div.s (f0 / f1 left as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00280858 {
PS2X_DECOMP(0x280858, MatFXSetBumpMapTexture, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90); // the bumped texture's name at +0, the two name cursors at +0x20 / +0x24
    const uint32_t material = arg(ctx, 0), texture = arg(ctx, 1);
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x40, 20}, {0x70, 17}, {0x80, 16}, {0x60, 18}, {0x50, 19}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x30, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x30, 31, false);
        return ret(ctx, value);
    };
    setReg(ctx, 20, material);
    setReg(ctx, 17, texture);
    auto setScale = [&](uint32_t slot, uint32_t bumped) { // slot + 0x10 = 1 / the raster's height
        ctx->f[1] = cvtsw(static_cast<int32_t>(g.ld32(g.ld32(bumped) + 0xCu)));
        ctx->f[0] = div_s(1.0f, ctx->f[1]);
        g.st32(slot + 0x10u, std::bit_cast<uint32_t>(ctx->f[0]));
    };

    const uint32_t effects = g.ld32(material + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t slot = 0;
    for (uint32_t i = 0; i < 2u; ++i)
        if (g.ld32(effects + i * 0x40u + 0x20u) == 1)
        {
            slot = effects + i * 0x40u;
            break;
        }
    setReg(ctx, 18, slot);
    setReg(ctx, 5, effects); // the search leaves a1 / a2 for the destroys
    setReg(ctx, 6, 1);
    if (const uint32_t old = g.ld32(slot + 8u); old != 0)
    {
        call(rdram, ctx, runtime, 0x22ADD0u, {old});
        g.st32(slot + 8u, 0);
    }
    if (const uint32_t old = g.ld32(slot + 4u); old != 0)
    {
        call(rdram, ctx, runtime, 0x22ADD0u, {old});
        g.st32(slot + 4u, 0);
        g.st32(slot + 0x10u, 0); // the game clears it only here
    }
    if (texture == 0)
    {
        setScale(slot, g.ld32(material));
        return finish(material);
    }

    g.st32(texture + 0x54u, g.ld32(texture + 0x54u) + 1u);
    g.st32(slot + 8u, texture);
    const uint32_t base = g.ld32(material);
    setReg(ctx, 19, base);
    if (g.ld32(g.ld32(texture) + 0xCu) == 0)
        return finish(material);
    if (base != 0 && g.ld32(g.ld32(base) + 0xCu) == 0)
        return finish(material);

    const uint32_t name = stackFrame.at(0), firstAt = stackFrame.at(0x20), secondAt = stackFrame.at(0x24);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x20}); // memset
    g.st32(firstAt, (base != 0 ? base : texture) + 0x10u);
    g.st32(secondAt, texture + 0x10u);
    uint32_t out = name, a1 = reg(ctx, 5), count = 0;
    uint64_t a0;
    std::memcpy(&a0, &ctx->r[4], 8);
    for (;;)
    {
        if (count >= 30u)
            break;
        a1 = out;
        if (g.ld8(g.ld32(firstAt)) == 0 && g.ld8(g.ld32(secondAt)) == 0)
            break;
        uint32_t from = g.ld32(firstAt);
        uint8_t c = g.ld8(from);
        a0 = c;
        if (c != 0)
        {
            g.st8(out, c);
            g.st32(firstAt, from + 1u);
            ++out;
            a1 = out;
            ++count;
        }
        from = g.ld32(secondAt);
        c = g.ld8(from);
        a0 = c;
        if (c != 0)
        {
            g.st8(a1, c);
            g.st32(secondAt, from + 1u);
            ++out;
            ++count;
        }
    }
    g.st8(out, 0);
    // the loop's registers are left in a0-a3 / t0 / t1
    std::memcpy(&ctx->r[4], &a0, 8);
    setReg(ctx, 5, a1);
    setReg(ctx, 6, firstAt);
    setReg(ctx, 7, out);
    setReg(ctx, 8, count);
    setReg(ctx, 9, firstAt);
    const uint32_t dictionary = call(rdram, ctx, runtime, 0x22B070u, {});
    setReg(ctx, 16, dictionary);
    g.st32(slot + 4u, 0);
    if (dictionary != 0)
        g.st32(slot + 4u, call(rdram, ctx, runtime, 0x22AFD8u, {dictionary, name}));
    if (const uint32_t found = g.ld32(slot + 4u); found != 0)
        g.st32(found + 0x54u, g.ld32(found + 0x54u) + 1u);
    else
    {
        const uint32_t bumped = call(rdram, ctx, runtime, 0x2818F0u, {base, texture});
        g.st32(slot + 4u, bumped);
        if (bumped == 0)
            return finish(0);
        if (dictionary != 0)
            call(rdram, ctx, runtime, 0x22AF48u, {dictionary, bumped});
    }
    setScale(slot, g.ld32(slot + 4u));
    return finish(material);
}
} // namespace fn_00280858

// ===== 0x280AB8 EnsurePipelineSelected (was 00280ab8_EnsurePipelineSelected.cpp) =====
// 0x280AB8 EnsurePipelineSelected(obj): if obj's plugin flag (offset at gp-0x77E4) is still 0, picks obj's pipeline
// (0x281840 SelectPipeline6C) and sets the flag to 1 when that returned nonzero, else 0. Returns obj (the whole
// register).
#include "ps2x_decomp.h"
namespace fn_00280ab8 {
PS2X_DECOMP(0x280AB8, EnsurePipelineSelected, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t flag = static_cast<uint32_t>(obj) + g.ld32(reg(ctx, 28) - 0x77E4u);
    if (g.ld32(flag) == 0)
    {
        call(rdram, ctx, runtime, 0x281840u);
        g.st32(flag, reg64(ctx, 2) != 0 ? 1u : 0u);
    }
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00280ab8

// ===== 0x280B18 InitPluginFlag77E0 (was 00280b18_InitPluginFlag77E0.cpp) =====
// 0x280B18 InitPluginFlag77E0(obj): when obj's plugin flag (obj + the offset at gp - 0x77E0) is 0, runs 0x281898(obj):
// on success sets the flag to 1 and returns obj, on failure returns NULL. A set flag returns obj straight away.
#include "ps2x_decomp.h"
namespace fn_00280b18 {
PS2X_DECOMP(0x280B18, InitPluginFlag77E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x77E0u);
    const uint32_t flag = obj + offset;
    setReg(ctx, 3, offset);
    if (g.ld32(flag) != 0)
        return ret(ctx, obj);
    call(rdram, ctx, runtime, 0x281898u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    g.st32(flag, 1);
    return ret(ctx, obj);
}
} // namespace fn_00280b18

// ===== 0x280B80 GetPluginField80 (was 00280b80_GetPluginField80.cpp) =====
// 0x280B80 GetPluginField80(object): the plugin pointer at object + (offset at gp - 0x77E8); its +0x80 word, or 0
// when it is null.
#include "ps2x_decomp.h"
namespace fn_00280b80 {
PS2X_DECOMP(0x280B80, GetPluginField80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t plugin = g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x77E8u));
    setReg(ctx, 4, plugin);
    if (plugin == 0)
        return ret(ctx, 0);
    return ret(ctx, g.ld32(plugin + 0x80u));
}
} // namespace fn_00280b80

// ===== 0x280BA0 SetState1SlotWord0 (was 00280ba0_SetState1SlotWord0.cpp) =====
// 0x280BA0 SetState1SlotWord0(obj, value): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), sets the +0
// word of the first whose +0x20 is 1 to value. Returns obj. Quirk of the original: if neither is, value is written
// at address 0.
#include "ps2x_decomp.h"
namespace fn_00280ba0 {
PS2X_DECOMP(0x280BA0, SetState1SlotWord0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t slots = g.ld32(obj + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t found = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + (i << 6) + 0x20) == 1)
        {
            found = slots + (i << 6);
            break;
        }
    g.st32(found, value);
    ret(ctx, obj);
}
} // namespace fn_00280ba0

// ===== 0x280BF0 SetState1SlotNegFloatC (was 00280bf0_SetState1SlotNegFloatC.cpp) =====
// 0x280BF0 SetState1SlotNegFloatC(obj, f12): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), sets the
// float at +0xC of the first whose +0x20 is 1 to -f12 (also left in f0). Returns obj. Quirk of the original: if
// neither is, it is written at address 0xC.
#include "upper_fpu.h"
namespace fn_00280bf0 {
PS2X_DECOMP(0x280BF0, SetState1SlotNegFloatC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t slots = g.ld32(obj + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t found = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + (i << 6) + 0x20) == 1)
        {
            found = slots + (i << 6);
            break;
        }
    const float v = neg_s(farg(ctx, 0));
    ctx->f[0] = v;
    g.stf(found + 0xC, v);
    ret(ctx, obj);
}
} // namespace fn_00280bf0

// ===== 0x280C48 FindState1Slot (was 00280c48_FindState1Slot.cpp) =====
// 0x280C48 FindState1Slot(obj): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), returns the +0 word of
// the first whose +0x20 is 1. Quirk of the original: if neither is, it returns the word at address 0.
#include "ps2x_decomp.h"
namespace fn_00280c48 {
PS2X_DECOMP(0x280C48, FindState1Slot, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slots = g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x77E8u));
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t slot = slots + (i << 6);
        if (g.ld32(slot + 0x20) == 1)
            return ret(ctx, g.ld32(slot));
    }
    ret(ctx, g.ld32(0));
}
} // namespace fn_00280c48

// ===== 0x280C90 GetState1SlotNegFloatC (was 00280c90_GetState1SlotNegFloatC.cpp) =====
// 0x280C90 GetState1SlotNegFloatC(obj): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), minus the float
// at +0xC of the first whose +0x20 is 1 (in f0; v0 = that slot). Quirk of the original: if neither is, minus the
// float at address 0xC (v0 = 0).
#include "upper_fpu.h"
namespace fn_00280c90 {
PS2X_DECOMP(0x280C90, GetState1SlotNegFloatC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slots = g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t found = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + (i << 6) + 0x20) == 1)
        {
            found = slots + (i << 6);
            break;
        }
    ctx->f[0] = neg_s(g.ldf(found + 0xC));
    ret(ctx, found);
}
} // namespace fn_00280c90

// ===== 0x280CE0 SetType2ChannelTexture (was 00280ce0_SetType2ChannelTexture.cpp) =====
// 0x280CE0 SetType2ChannelTexture(object, texture): the object's plugin block (at the offset in gp-0x77E8) holds two
// channels of 0x40 bytes; the first whose type (+0x20) is 2 (with none, the game uses address 0) gets the texture
// (+4): the texture's refCount (+0x54) goes up, the channel's old texture, if any, is destroyed (0x22ADD0
// RwTextureDestroy). Returns object.
#include "ps2x_decomp.h"
namespace fn_00280ce0 {
PS2X_DECOMP(0x280CE0, SetType2ChannelTexture, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t object = reg64(ctx, 4);
    const uint32_t texture = arg(ctx, 1);
    const uint32_t channels = g.ld32(static_cast<uint32_t>(object) + g.ld32(reg(ctx, 28) - 0x77E8u));
    setReg(ctx, 6, 2); // a2 holds the type looked for (callees see it)
    uint32_t channel = 0;
    for (uint32_t i = 0; i < 2; ++i)
    {
        if (g.ld32(channels + (i << 6) + 0x20u) == 2)
        {
            channel = channels + (i << 6);
            break;
        }
    }
    g.st32(texture + 0x54u, g.ld32(texture + 0x54u) + 1u);
    const uint32_t old = g.ld32(channel + 4u);
    if (old != 0)
    {
        call(rdram, ctx, runtime, 0x22ADD0u, {old});
        g.st32(channel + 4u, 0);
    }
    g.st32(channel + 4u, texture);
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00280ce0

// ===== 0x280D88 SetState2SlotWord0 (was 00280d88_SetState2SlotWord0.cpp) =====
// 0x280D88 SetState2SlotWord0(obj, value): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), sets the +0
// word of the first whose +0x20 is 2 to value. Returns obj. Quirk of the original: if neither is, value is written
// at address 0.
#include "ps2x_decomp.h"
namespace fn_00280d88 {
PS2X_DECOMP(0x280D88, SetState2SlotWord0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t slots = g.ld32(obj + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t found = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + (i << 6) + 0x20) == 2)
        {
            found = slots + (i << 6);
            break;
        }
    g.st32(found, value);
    ret(ctx, obj);
}
} // namespace fn_00280d88
