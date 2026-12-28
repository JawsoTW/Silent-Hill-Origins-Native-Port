// Hand-written game functions 0x1A7E40 to 0x1A9D98 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1A7E40 PushFromEdge_1A7E40
//   0x1A7FB8 Reset_1A7FB8
//   0x1A7FF0 Call1A7678XZ
//   0x1A8020 SnapToFloor_1A8020
//   0x1A8070 FindAreaAt_1A8070
//   0x1A8198 WalkCells_1A8198
//   0x1A8330 WalkFloor_1A8330
//   0x1A8708 InitCursor_1A8708
//   0x1A87D8 DestroyWithChild_1A87D8
//   0x1A8850 ClearField8_1A8850
//   0x1A8858 Get4_1A8858
//   0x1A8860 SetTwoVec3sOrWarn
//   0x1A88C0 SetupScale_1A8C00
//   0x1A8968 GetC_1A8968
//   0x1A8970 Call1C_1A8970
//   0x1A8998 Nothing_1A8998
//   0x1A89A0 Return3_1A89A0
//   0x1A89A8 GetPolygon_1A89A8
//   0x1A89F8 ReturnZeroF_1A89F8
//   0x1A8A08 DeletingDtor_69B440_1A8A08
//   0x1A8A38 GlobalCtors_1A8A38
//   0x1A8A58 GlobalDtors_1A8A58
//   0x1A8A80 GridCellAt_1A8C08
//   0x1A8B88 StaticInit_1A8B88
//   0x1A8BE0 CopyHeadToNext_1A8BE0
//   0x1A8C00 SetField0_1A8C00
//   0x1A8C08 CollectCell_1A8C08
//   0x1A8CC8 ClearStack_1A8CC8
//   0x1A8CD8 GlobalCtors_1A8CD8
//   0x1A8CF8 GlobalDtors_1A8CF8
//   0x1A8D18 PumpItems_1A8D18
//   0x1A8E28 ExpandPathNode_1A8E28
//   0x1A9010 DeletingDtor_69B490_1A9010
//   0x1A9048 InitView_1A9048
//   0x1A9120 Shutdown_1A9120
//   0x1A91B0 Setup_1A91B0
//   0x1A9248 Refresh_1A9248
//   0x1A92C8 GetField20_1A92C8
//   0x1A92D0 Get10_1A92D0
//   0x1A92D8 FindOrAddItem_1A92D8
//   0x1A9368 SumParts_1A9368
//   0x1A9410 Nothing_1A9410
//   0x1A9418 LookupByKey16_1A9418
//   0x1A9438 Call1A9520
//   0x1A9458 Clear101Words
//   0x1A9488 DeletingArrayDtor_1A9488
//   0x1A94E0 HashLookup_1A94E0
//   0x1A9520 HashInsert_1A9520
//   0x1A9570 Mod101_1A9570
//   0x1A9590 FindById16At0
//   0x1A95C8 ClearWord0_RetObj
//   0x1A95D8 DeletingDtor_1A95D8
//   0x1A9600 InitGrid_1A9600
//   0x1A96A0 FreeHandle_1A96A0
//   0x1A96D8 Call1A9838
//   0x1A96F8 AllocSlot_1A98A8
//   0x1A97D8 FreeChain_1A97D8
//   0x1A9838 InitFreeChain_1A9838
//   0x1A98A8 GetRow_1A98A8
//   0x1A98C0 NextRowValue16
//   0x1A9910 InitStack_1A9910
//   0x1A9948 DeletingDtor_69B540_1A9948
//   0x1A9978 Nothing_1A9978
//   0x1A9980 ClearSlots_1A9980
//   0x1A99B8 PushHeap_1A99B8
//   0x1A9A18 ResiftMatching_1A9A18
//   0x1A9AC8 PopHeap_1A9AC8
//   0x1A9B50 IsEmpty_1A9B50
//   0x1A9B60 DeletingDtor_69B540_1A9B60
//   0x1A9B90 ClearField200_RetObj
//   0x1A9BA0 HeapSiftUpByFloatC
//   0x1A9C20 SiftHeap_1A9C20
//   0x1A9D40 NewHandle_3390CC
//   0x1A9D68 DeletingDtor_69B588_1A9D68
//   0x1A9D98 Nothing_1A9D98

// ===== 0x1A7E40 PushFromEdge_1A7E40 (was 001a7e40_PushFromEdge_1A7E40.cpp) =====
// 0x1A7E40 PushFromEdge_1A7E40(tri, i, pos): edge i of the triangle (points of 12 bytes from +4, x and z, to the
// next point, wrapping after 2) as a 2D segment; 0x1A5828(&edge, pos) gives the distance. Further than 0.001:
// returns 0. Else pos (+0/+4) moves out along 0x1A57F0(&edge) by the distance (minus 0.001 when not above 0, as a
// size, at least 0.001) and returns 1.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a7e40 {
PS2X_DECOMP(0x1A7E40, PushFromEdge_1A7E40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tri = arg(ctx, 0), i = arg(ctx, 1), pos = arg(ctx, 2);
    uint32_t j = i + 1u;
    if (2u < j)
        j = 0;
    const uint32_t pi = tri + 4u + i * 12u, pj = tri + 4u + j * 12u;
    Frame f(ctx, 0x80);
    const uint32_t edge = f.at(0);
    g.stf(f.at(0x34u), g.ldf(pj + 8u));
    g.stf(f.at(0x20u), g.ldf(pi));
    g.stf(f.at(0x24u), g.ldf(pi + 8u));
    g.stf(f.at(0x30u), g.ldf(pj));
    g.st64(edge, g.ld64(f.at(0x20u)));
    g.st64(edge + 8u, g.ld64(f.at(0x30u)));
    g.st32(f.at(0x18u), 0);
    call(rdram, ctx, runtime, 0x1A5828u, {edge, pos, tri + 0xCu + i * 12u, j * 12u, 12u});
    float dist = ctx->f[0];
    ctx->f[1] = asFloat(0x3A83126Fu);
    if (!FPU_C_OLE_S(dist, ctx->f[1]))
    {
        ret(ctx, 0);
        return;
    }
    if (FPU_C_OLE_S(dist, 0.0f))
        dist = FPU_SUB_S(dist, ctx->f[1]);
    dist = FPU_ABS_S(dist);
    if (FPU_C_OLT_S(dist, ctx->f[1]))
        dist = ctx->f[1];
    const uint32_t dir = call(rdram, ctx, runtime, 0x1A57F0u, {edge});
    const uint64_t d = g.ld64(dir);
    g.st64(f.at(0x20u), d);
    g.st64(f.at(0x40u), d);
    setReg64(ctx, 7, d);
    const float px = g.ldf(pos), py = g.ldf(pos + 4u);
    g.stf(f.at(0x40u), FPU_MUL_S(g.ldf(f.at(0x40u)), dist));
    g.stf(f.at(0x44u), FPU_MUL_S(g.ldf(f.at(0x44u)), dist));
    g.st64(f.at(0x30u), g.ld64(f.at(0x40u)));
    setReg64(ctx, 5, g.ld64(f.at(0x40u)));
    ctx->f[0] = g.ldf(f.at(0x30u));
    ctx->f[1] = g.ldf(f.at(0x34u));
    g.stf(pos, FPU_ADD_S(px, ctx->f[0]));
    g.stf(pos + 4u, FPU_ADD_S(py, ctx->f[1]));
    ret(ctx, 1);
}
} // namespace fn_001a7e40

// ===== 0x1A7FB8 Reset_1A7FB8 (was 001a7fb8_Reset_1A7FB8.cpp) =====
// 0x1A7FB8 Reset_1A7FB8(obj): 0x1A9D40(obj, 1), clears the halfword at obj+0x2E and returns obj.
#include "ps2x_decomp.h"
namespace fn_001a7fb8 {
PS2X_DECOMP(0x1A7FB8, Reset_1A7FB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1A9D40u, {obj, 1});
    g.st16(obj + 0x2Eu, 0);
    ret(ctx, obj);
}
} // namespace fn_001a7fb8

// ===== 0x1A7FF0 Call1A7678XZ (was 001a7ff0_Call1A7678XZ.cpp) =====
// 0x1A7FF0 Call1A7678XZ(a, p): 0x1A7678(a, &{p.x, p.z}) (floats +0 and +8 of p copied to the stack: 0x20-byte frame,
// return address at +0x10).
#include "ps2x_decomp.h"
namespace fn_001a7ff0 {
PS2X_DECOMP(0x1A7FF0, Call1A7678XZ, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 1);
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const float z = g.ldf(p + 8u), x = g.ldf(p);
    g.stf(f.at(4), z);
    g.stf(f.at(0), x);
    ctx->f[1] = z;
    ctx->f[0] = x;
    setReg64(ctx, 2, reg64(ctx, 5));
    setReg(ctx, 5, f.at(0));
    call(rdram, ctx, runtime, 0x1A7678u);
    retVoid(ctx);
}
} // namespace fn_001a7ff0

// ===== 0x1A8020 SnapToFloor_1A8020 (was 001a8020_SnapToFloor_1A8020.cpp) =====
// 0x1A8020 SnapToFloor_1A8020(area, pos): asks 0x1A7B70(area, &xz) with pos's x and z; when it moves them, they are
// written back to pos+0 and pos+4 (not +8: the game's own slip, kept).
#include "ps2x_decomp.h"
namespace fn_001a8020 {
PS2X_DECOMP(0x1A8020, SnapToFloor_1A8020, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t area = arg(ctx, 0), pos = arg(ctx, 1);
    Frame f(ctx, 0x30);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x1A7B70 sees next to x and z
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x20u), q[0]);
        g.st64(f.at(0x28u), q[1]);
    }
    g.stf(f.at(0), g.ldf(pos));
    g.stf(f.at(4u), g.ldf(pos + 8u));
    const uint32_t moved = call(rdram, ctx, runtime, 0x1A7B70u, {area, f.at(0)});
    ctx->f[0] = g.ldf(f.at(0));
    if (moved != 0)
    {
        ctx->f[1] = g.ldf(f.at(4u));
        g.stf(pos, ctx->f[0]);
        g.stf(pos + 4u, ctx->f[1]);
    }
    retVoid(ctx);
}
} // namespace fn_001a8020

// ===== 0x1A8070 FindAreaAt_1A8070 (was 001a8070_FindAreaAt_1A8070.cpp) =====
// 0x1A8070 FindAreaAt_1A8070(self, pos): the first of self's areas (+8 array of 0x30-byte entries, +4 count) that
// holds pos (Call1A7678XZ(area, pos)), or 0. With a grid (+0x10) it only looks through the grid cell for pos
// (GridCellAt_1A8C08(0x6F8200, pos): {+0 list {items, +0x200 count}, +4 cursor}), from the cell's cursor on.
#include "ps2x_decomp.h"
namespace fn_001a8070 {
PS2X_DECOMP(0x1A8070, FindAreaAt_1A8070, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x50}, {20, 0x20}, {16, 0x60}, {18, 0x40}, {19, 0x30}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    const uint32_t self = arg(ctx, 0), pos = arg(ctx, 1);
    const uint64_t posReg = reg64(ctx, 5);
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
        retVoid(ctx);
    };
    // Whether area holds pos.
    const auto holds = [&](uint64_t area) {
        setReg64(ctx, 4, area);
        setReg64(ctx, 5, posReg);
        call(rdram, ctx, runtime, 0x1A7FF0u, {}); // Call1A7678XZ(area, pos)
        return reg64(ctx, 2) != 0;
    };
    setReg64(ctx, 17, reg64(ctx, 4));
    setReg(ctx, 2, g.ld32(self + 8u));
    setReg64(ctx, 20, posReg);
    if (g.ld32(self + 8u) == 0)
        return finish(0);
    setReg(ctx, 2, g.ld32(self + 0x10u));
    setReg(ctx, 4, 0x700000u);
    if (g.ld32(self + 0x10u) != 0)
    {
        // The grid: the areas listed in pos's cell.
        setReg64(ctx, 5, posReg);
        setReg(ctx, 4, 0x6F8200u);
        call(rdram, ctx, runtime, 0x1A8A80u, {}); // GridCellAt_1A8C08(0x6F8200, pos)
        const uint32_t cell = static_cast<uint32_t>(reg64(ctx, 2));
        setReg(ctx, 17, cell);
        const uint32_t list = g.ld32(cell);
        setReg(ctx, 2, list);
        setReg(ctx, 3, g.ld32(list + 0x200u));
        if (g.ld32(list + 0x200u) == 0)
            return finish(0);
        for (;;)
        {
            const uint32_t items = g.ld32(cell);
            const uint32_t cursor = g.ld32(cell + 4u);
            setReg(ctx, 5, cursor);
            const uint32_t end = items + (g.ld32(items + 0x200u) << 2);
            setReg(ctx, 3, end);
            setReg(ctx, 2, cursor + 4u);
            uint32_t area = 0;
            if (cursor != end)
            {
                area = g.ld32(cursor);
                setReg(ctx, 3, area);
                g.st32(cell + 4u, cursor + 4u);
            }
            setReg(ctx, 16, area);
            setReg(ctx, 4, area);
            if (area == 0)
                return finish(0);
            if (holds(area))
                return finish(area);
        }
    }

    // No grid: every area in turn.
    ctx->f[0] = g.ldf(pos);
    setReg(ctx, 18, 0u);
    ctx->f[1] = g.ldf(pos + 8u);
    setReg(ctx, 2, g.ld32(self + 4u));
    g.stf(frame.at(0u), ctx->f[0]);
    g.stf(frame.at(4u), ctx->f[1]);
    if (g.ld32(self + 4u) == 0)
        return finish(0);
    setReg(ctx, 19, 0u);
    for (uint32_t i = 0;;)
    {
        const uint32_t area = g.ld32(self + 8u) + 0x30u * i;
        setReg(ctx, 16, area);
        setReg(ctx, 18, i + 1u);
        if (holds(area))
            return finish(area);
        ++i;
        const bool more = i < g.ld32(self + 4u);
        setReg(ctx, 19, 0x30u * i);
        if (!more)
            return finish(0);
    }
}
} // namespace fn_001a8070

// ===== 0x1A8198 WalkCells_1A8198 (was 001a8198_WalkCells_1A8198.cpp) =====
// 0x1A8198 WalkCells_1A8198(grid, from, cell, to, &at): walks the grid's cells (0x30 bytes from +8, count +4)
// from cell toward to (x/z of both kept on the stack) with 0x1A7358(cell, &line, &next, &u, &v), storing each
// cell reached in *at; result 2 means go on to the cell next (0xFFFF = none, a blocked cell (+0x2E & 0x8000) or
// over 1000 steps stops with 0). Returns whether the last step gave 1.
#include "ps2x_decomp.h"
namespace fn_001a8198 {
PS2X_DECOMP(0x1A8198, WalkCells_1A8198, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t grid = arg(ctx, 0), from = arg(ctx, 1), cell = arg(ctx, 2), to = arg(ctx, 3), at = arg(ctx, 4);
    Frame f(ctx, 0xE0);
    g.st64(f.at(0x60u), reg64(ctx, 31)); // the prologue's saves, which 0x1A7358 sees next to its out-values
    {
        uint64_t q[14];
        std::memcpy(q, &ctx->r[16], 112);
        const uint32_t offs[7] = {0xD0u, 0xC0u, 0xB0u, 0xA0u, 0x90u, 0x80u, 0x70u}; // s0 .. s6
        for (uint32_t k = 0; k < 7; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
    }
    ctx->f[2] = g.ldf(from + 8u);
    ctx->f[3] = g.ldf(to + 8u);
    ctx->f[0] = g.ldf(from);
    ctx->f[1] = g.ldf(to);
    g.stf(f.at(0), ctx->f[0]);
    g.stf(f.at(4u), ctx->f[2]);
    g.stf(f.at(0x10u), ctx->f[1]);
    g.stf(f.at(0x14u), ctx->f[3]);
    const uint32_t line = f.at(0x20u), next = f.at(0x50u), u = f.at(0x54u), v = f.at(0x40u);
    g.st64(line, g.ld64(f.at(0)));
    g.st64(line + 8u, g.ld64(f.at(0x10u)));
    g.st32(f.at(0x38u), 0);
    if (reg64(ctx, 6) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t base = g.ld32(grid + 8u);
    uint16_t start = 0xFFFFu;
    if (base != 0)
    {
        const uint32_t idx = (cell - base) / 0x30u;
        if (idx < g.ld32(grid + 4u))
            start = static_cast<uint16_t>(idx);
    }
    g.st16(next, start);
    g.st32(at, cell);
    setReg64(ctx, 4, reg64(ctx, 6));
    uint32_t steps = 0;
    for (;;)
    {
        call(rdram, ctx, runtime, 0x1A7358u, {static_cast<uint32_t>(reg64(ctx, 4)), line, next, u, v});
        const uint64_t r = reg64(ctx, 2);
        if (r != 2)
        {
            ret(ctx, r == 1 ? 1u : 0u);
            return;
        }
        const uint32_t id = g.ld16(next);
        if (id == 0xFFFFu || steps >= 1000u)
        {
            ret(ctx, 0);
            return;
        }
        ++steps;
        const uint32_t cells = g.ld32(grid + 8u);
        const uint32_t c = cells == 0 ? 0u : id < g.ld32(grid + 4u) ? cells + id * 0x30u : 0u;
        if (g.ld16(c + 0x2Eu) & 0x8000u)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(at, c);
        setReg(ctx, 4, c);
    }
}
} // namespace fn_001a8198

// ===== 0x1A8330 WalkFloor_1A8330 (was 001a8330_WalkFloor_1A8330.cpp) =====
// 0x1A8330 WalkFloor_1A8330(mesh, from, tri, to, t0 = triOut*): moves along the floor mesh (triangles of 0x30 bytes
// at mesh +0x8, count +0x4) from (from.x, from.z) towards (to.x, to.z), starting in tri. A segment on the stack
// (start +0x20, end +0x28) is stepped while it is longer than 1e-5 (squared): 0x1A7358 finds the edge it crosses.
// Crossing into a neighbour (edge id, 0xFFFF = none) moves into that triangle with the start just past the crossing
// point (1% of the way to the end, 0x1A57C0). Crossing a wall edge puts the start at the crossing, slides along the
// edge (0x1A78A8) and pulls the end in to 90% (0x1A57D8). Staying inside (0) clamps the start onto the triangle
// (0x1A7B70) and makes it the end too; 1 stops. The end is written back to to.x / to.z and the triangle to *triOut.
// v0 keeps the start's raw words when the segment ran out, else 1; f0 the end's z.
// The function list runs this entry on into the next functions; only this first function is written here.
// x / z pairs, copied as raw words
// dst = a + (b - a) * scale, through the temporaries the original uses (x / y pairs)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a8330 {
PS2X_DECOMP(0x1A8330, WalkFloor_1A8330, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mesh = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 3);
    uint32_t tri = arg(ctx, 2);
    const uint32_t triOut = static_cast<uint32_t>(reg64(ctx, 8));
    Frame f(ctx, 0x160);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        const uint32_t slots[8] = {0x140u, 0x130u, 0x120u, 0x110u, 0x100u, 0xF0u, 0xE0u, 0xD0u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0xC0u), q[16]);
        g.st64(f.at(0xC8u), q[17]);
        g.st64(f.at(0xB0u), reg64(ctx, 31));
        g.stf(f.at(0x158u), ctx->f[21]);
        g.stf(f.at(0x150u), ctx->f[20]);
    }
    const uint32_t seg = f.at(0x20u), start = seg, end = f.at(0x28u), edgeId = f.at(0x70u), edgeIndex = f.at(0xA0u);
    const uint32_t hit = f.at(0x40u), step = f.at(0x50u), t60 = f.at(0x60u), t80 = f.at(0x80u), t90 = f.at(0x90u);
    g.st32(f.at(0x0u), g.ld32(from + 0x0u));
    g.st32(f.at(0x4u), g.ld32(from + 0x8u));
    g.st32(f.at(0x10u), g.ld32(to + 0x0u));
    g.st32(f.at(0x14u), g.ld32(to + 0x8u));
    g.st64(start, g.ld64(f.at(0x0u)));
    g.st64(end, g.ld64(f.at(0x10u)));
    g.st32(seg + 0x18u, 0);
    uint32_t index = 0xFFFFu;
    if (tri != 0)
        if (const uint32_t base = g.ld32(mesh + 0x8u); base != 0)
        {
            const uint32_t n = (tri - base) / 0x30u;
            if (static_cast<int32_t>(n) >= 0 && n < g.ld32(mesh + 0x4u))
                index = n;
        }
    g.st16(edgeId, index);
    auto towards = [&](uint32_t a, uint32_t b, float scale)
    {
        g.st64(t80, g.ld64(b));
        g.stf(t80 + 0u, FPU_SUB_S(g.ldf(t80 + 0u), g.ldf(a + 0u)));
        g.stf(t80 + 4u, FPU_SUB_S(g.ldf(t80 + 4u), g.ldf(a + 4u)));
        g.st64(step, g.ld64(t80));
        g.stf(step + 0u, FPU_MUL_S(g.ldf(step + 0u), scale));
        g.stf(step + 4u, FPU_MUL_S(g.ldf(step + 4u), scale));
        g.st64(t90, g.ld64(a));
        g.stf(t90 + 0u, FPU_ADD_S(g.ldf(t90 + 0u), g.ldf(step + 0u)));
        g.stf(t90 + 4u, FPU_ADD_S(g.ldf(t90 + 4u), g.ldf(step + 4u)));
        g.st64(t80, g.ld64(t90));
    };
    for (;;)
    {
        const uint64_t startBits = g.ld64(start);
        g.st64(t60, startBits);
        setReg64(ctx, 2, startBits); // v0 keeps the start's words
        g.stf(t60 + 0u, FPU_SUB_S(g.ldf(t60 + 0u), g.ldf(end + 0u)));
        g.stf(t60 + 4u, FPU_SUB_S(g.ldf(t60 + 4u), g.ldf(end + 4u)));
        g.st64(step, g.ld64(t60));
        const float dx = g.ldf(step + 0u), dz = g.ldf(step + 4u);
        if (!setCC(ctx, FPU_C_LT_S(asFloat(0x3727C5ACu), FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dz, dz)))))
            break;
        const uint32_t result = call(rdram, ctx, runtime, 0x1A7358u, {tri, seg, edgeId, edgeIndex, hit});
        if (result == 2)
        {
            const uint32_t edge = g.ld16(edgeId);
            if (edge != 0xFFFFu)
            {
                const uint32_t base = g.ld32(mesh + 0x8u);
                tri = base != 0 && edge < g.ld32(mesh + 0x4u) ? base + edge * 0x30u : 0u;
                towards(hit, end, asFloat(0x3C23D70Au)); // 0.01
                setReg64(ctx, 6, g.ld64(t90));
                call(rdram, ctx, runtime, 0x1A57C0u, {start, t80});
            }
            else
            {
                call(rdram, ctx, runtime, 0x1A57C0u, {start, hit});
                call(rdram, ctx, runtime, 0x1A78A8u, {tri, seg, g.ld32(edgeIndex)});
                towards(start, end, asFloat(0x3F666666u)); // 0.9
                call(rdram, ctx, runtime, 0x1A57D8u, {start, t80});
            }
            setReg(ctx, 2, 1);
            continue;
        }
        if (result == 0)
        {
            g.st64(step, g.ld64(start));
            setReg64(ctx, 2, g.ld64(start));
            call(rdram, ctx, runtime, 0x1A7B70u, {tri, step});
            call(rdram, ctx, runtime, 0x1A57C0u, {start, step});
            call(rdram, ctx, runtime, 0x1A57D8u, {start, step});
        }
        setReg(ctx, 2, 1);
        if (result == 1)
            break;
    }
    ctx->f[0] = g.ldf(end + 4u);
    g.st32(triOut, tri);
    g.st32(to + 0x8u, g.ld32(end + 4u));
    g.st32(to + 0x0u, g.ld32(end + 0u));
    retVoid(ctx);
}
} // namespace fn_001a8330

// ===== 0x1A8708 InitCursor_1A8708 (was 001a8708_InitCursor_1A8708.cpp) =====
// 0x1A8708 InitCursor_1A8708(create, id): only for id 0xFFFF. With create the global cursor 0x6F81B0 gets its
// vtable 0x69B3F0, +8 and +0x10 cleared and a fresh 8-byte link {vtable 0x69B308, owner} at +0xC (0x2023C0(8, 2));
// otherwise its link gets method 0x14 (vtable at +0, offset +0x10) with 3 and the cursor the vtable 0x69B440.
#include "ps2x_decomp.h"
namespace fn_001a8708 {
PS2X_DECOMP(0x1A8708, InitCursor_1A8708, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kCursor = 0x6F81B0u;
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        setReg(ctx, 2, 0xFFFFu);
        retVoid(ctx);
        return;
    }
    if (reg64(ctx, 4) != 0)
    {
        g.st32(kCursor, 0x69B3F0u);
        g.st32(kCursor + 8u, 0);
        g.st32(kCursor + 0x10u, 0);
        setReg(ctx, 3, 0x700000u);
        const uint32_t link = call(rdram, ctx, runtime, 0x2023C0u, {8u, 2});
        g.st32(kCursor + 0xCu, link);
        g.st32(link + 4u, kCursor);
        g.st32(link, 0x69B308u);
        setReg(ctx, 3, 0x69B308u);
        retVoid(ctx);
        return;
    }
    const uint32_t link = g.ld32(kCursor + 0xCu);
    g.st32(kCursor, 0x69B3F0u);
    setReg(ctx, 3, kCursor);
    setReg(ctx, 6, link);
    if (link != 0)
    {
        const uint32_t vt = g.ld32(link);
        const uint32_t off = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x10u))));
        const uint32_t fn = g.ld32(vt + 0x14u);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {link + off, 3});
    }
    g.st32(kCursor, 0x69B440u);
    setReg(ctx, 2, 0x69B440u);
    retVoid(ctx);
}
} // namespace fn_001a8708

// ===== 0x1A87D8 DestroyWithChild_1A87D8 (was 001a87d8_DestroyWithChild_1A87D8.cpp) =====
// 0x1A87D8 DestroyWithChild_1A87D8(obj, flags): sets obj +0 (the vtable) to 0x69B3F0; when the child at +0xC is set
// it calls the child's virtual slot +0x10 (this adjusted by the halfword there) with 3; then sets +0 to the base
// vtable 0x69B440 and frees obj (OperatorDelete_2022E0) when bit 0 of flags is set. Reached only through a vtable.
// (funcs2 starts it 10 words early, dead tails.)
#include "ps2x_decomp.h"
namespace fn_001a87d8 {
PS2X_DECOMP(0x1A87D8, DestroyWithChild_1A87D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flags = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    setReg(ctx, 2, 0x69B3F0u);
    g.st32(obj, 0x69B3F0u);
    const uint32_t child = g.ld32(obj + 0xCu);
    setReg(ctx, 6, child);
    if (child != 0u)
    {
        const uint32_t vtable = g.ld32(child);
        setReg(ctx, 2, vtable);
        const uint32_t fn = g.ld32(vtable + 0x14u);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {child + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + 0x10u))), 3u});
    }
    setReg(ctx, 2, 0x69B440u);
    setReg(ctx, 3, flags & 1u);
    g.st32(obj, 0x69B440u);
    if ((flags & 1u) != 0u)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001a87d8

// ===== 0x1A8850 ClearField8_1A8850 (was 001a8850_ClearField8_1A8850.cpp) =====
// 0x1A8850 ClearField8_1A8850(obj): obj+8 = 0.
#include "ps2x_decomp.h"
namespace fn_001a8850 {
PS2X_DECOMP(0x1A8850, ClearField8_1A8850, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 8u, 0);
    retVoid(ctx);
}
} // namespace fn_001a8850

// ===== 0x1A8858 Get4_1A8858 (was 001a8858_Get4_1A8858.cpp) =====
// 0x1A8858 Get4_1A8858(obj): returns the word at obj +4.
#include "ps2x_decomp.h"
namespace fn_001a8858 {
PS2X_DECOMP(0x1A8858, Get4_1A8858, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 4u));
}
} // namespace fn_001a8858

// ===== 0x1A8860 SetTwoVec3sOrWarn (was 001a8860_SetTwoVec3sOrWarn.cpp) =====
// 0x1A8860 SetTwoVec3sOrWarn(obj, v): if obj+0x10 is 0, 0x107A18(0x69B3C8) (a message); else copies the two vec3s at
// v (12 bytes each) to obj+0x30 and obj+0x40. v0 is left as the 8 bytes read last (whole register).
#include "ps2x_decomp.h"
namespace fn_001a8860 {
PS2X_DECOMP(0x1A8860, SetTwoVec3sOrWarn, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 1);
    if (g.ld32(obj + 0x10u) == 0)
    {
        call(rdram, ctx, runtime, 0x107A18u, {0x69B3C8u});
        return retVoid(ctx);
    }
    const uint64_t a = g.ldu64(v);
    const uint32_t aw = g.ld32(v + 8u);
    g.stu64(obj + 0x30u, a);
    g.st32(obj + 0x38u, aw);
    const uint64_t b = g.ldu64(v + 0xCu);
    const uint32_t bw = g.ld32(v + 0x14u);
    g.stu64(obj + 0x40u, b);
    g.st32(obj + 0x48u, bw);
    setReg64(ctx, 2, b);
    retVoid(ctx);
}
} // namespace fn_001a8860

// ===== 0x1A88C0 SetupScale_1A8C00 (was 001a88c0_SetupScale_1A8C00.cpp) =====
// 0x1A88C0 SetupScale_1A8C00(obj, a, b, w, h): nothing (returns 0) when obj+0x10 is 0; else obj+0x18 = a,
// obj+0x1C = b, u16 obj+0x14 = w, +0x16 = h, floats obj+0x20 = (obj+0x30 - obj+0x40) / w, obj+0x24 = (obj+0x38 -
// obj+0x48) / h (w, h as 16-bit), then returns 0x1A8C00(0x6F8200, obj, b, w, h).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a88c0 {
PS2X_DECOMP(0x1A88C0, SetupScale_1A8C00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a0 = reg64(ctx, 4);
    const uint32_t o = arg(ctx, 0);
    const uint32_t w = arg(ctx, 3) & 0xFFFFu, h = static_cast<uint32_t>(reg64(ctx, 8)) & 0xFFFFu;
    setReg64(ctx, 7, w);
    setReg64(ctx, 8, h);
    const uint32_t flag = g.ld32(o + 0x10u);
    setReg(ctx, 2, flag);
    if (flag == 0)
        return retVoid(ctx);
    const float fw = static_cast<float>(static_cast<int32_t>(w)), fh = static_cast<float>(static_cast<int32_t>(h));
    const float x0 = g.ldf(o + 0x30u), x1 = g.ldf(o + 0x40u), y0 = g.ldf(o + 0x38u), y1 = g.ldf(o + 0x48u);
    const float dx = FPU_SUB_S(x0, x1);
    g.st32(o + 0x18u, arg(ctx, 1));
    const float dy = FPU_SUB_S(y0, y1);
    g.st32(o + 0x1Cu, arg(ctx, 2));
    const float sx = FPU_DIV_S(dx, fw);
    g.st16(o + 0x14u, static_cast<uint16_t>(w));
    g.st16(o + 0x16u, static_cast<uint16_t>(h));
    const float sy = FPU_DIV_S(dy, fh);
    ctx->f[4] = fw;
    ctx->f[5] = fh;
    ctx->f[3] = x1;
    ctx->f[2] = y1;
    ctx->f[1] = sx;
    ctx->f[0] = sy;
    g.stf(o + 0x20u, sx);
    g.stf(o + 0x24u, sy);
    setReg(ctx, 4, 0x6F8200u);
    setReg64(ctx, 5, a0);
    call(rdram, ctx, runtime, 0x1A8C00u);
    retVoid(ctx);
}
} // namespace fn_001a88c0

// ===== 0x1A8968 GetC_1A8968 (was 001a8968_GetC_1A8968.cpp) =====
// 0x1A8968 GetC_1A8968(obj): returns the word at obj +0xC.
#include "ps2x_decomp.h"
namespace fn_001a8968 {
PS2X_DECOMP(0x1A8968, GetC_1A8968, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0xCu));
}
} // namespace fn_001a8968

// ===== 0x1A8970 Call1C_1A8970 (was 001a8970_Call1C_1A8970.cpp) =====
// 0x1A8970 Call1C_1A8970(obj): obj's method 0x1C (vtable at +0).
#include "ps2x_decomp.h"
namespace fn_001a8970 {
PS2X_DECOMP(0x1A8970, Call1C_1A8970, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t vt = g.ld32(obj);
    const uint32_t off = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x18u))));
    const uint32_t fn = g.ld32(vt + 0x1Cu);
    setReg(ctx, 3, vt);
    setReg(ctx, 6, off);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {obj + off});
    retVoid(ctx);
}
} // namespace fn_001a8970

// ===== 0x1A8998 Nothing_1A8998 (was 001a8998_Nothing_1A8998.cpp) =====
// 0x1A8998 Nothing_1A8998(): does nothing (an empty virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001a8998 {
PS2X_DECOMP(0x1A8998, Nothing_1A8998, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001a8998

// ===== 0x1A89A0 Return3_1A89A0 (was 001a89a0_Return3_1A89A0.cpp) =====
// 0x1A89A0 Return3_1A89A0(): returns 3 (a virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001a89a0 {
PS2X_DECOMP(0x1A89A0, Return3_1A89A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 3u);
}
} // namespace fn_001a89a0

// ===== 0x1A89A8 GetPolygon_1A89A8 (was 001a89a8_GetPolygon_1A89A8.cpp) =====
// 0x1A89A8 GetPolygon_1A89A8(mesh, node, side): the polygon index node +0x28 + 2*side (a halfword, 0xFFFF = none);
// returns mesh's polygon array (+8) + 0x30 * index, or 0 when there is none, the array is 0 or the index is not
// below the count (+4).
#include "ps2x_decomp.h"
namespace fn_001a89a8 {
PS2X_DECOMP(0x1A89A8, GetPolygon_1A89A8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mesh = arg(ctx, 0);
    const uint32_t entry = arg(ctx, 1) + (arg(ctx, 2) << 1);
    setReg(ctx, 6, arg(ctx, 2) << 1);
    setReg(ctx, 5, entry);
    const uint32_t index = g.ld16(entry + 0x28u);
    if (index == 0xFFFFu)
        return ret(ctx, 0u);
    const uint32_t polygons = g.ld32(mesh + 8u);
    setReg(ctx, 5, polygons);
    if (polygons == 0u)
        return ret(ctx, 0u);
    if (!(index < g.ld32(mesh + 4u)))
        return ret(ctx, 0u);
    const uint64_t product = static_cast<uint64_t>(index) * 0x30u;
    ctx->lo = sext(static_cast<uint32_t>(product));
    ctx->hi = sext(static_cast<uint32_t>(product >> 32));
    setReg(ctx, 4, static_cast<uint32_t>(product));
    ret(ctx, static_cast<uint32_t>(product) + polygons);
}
} // namespace fn_001a89a8

// ===== 0x1A89F8 ReturnZeroF_1A89F8 (was 001a89f8_ReturnZeroF_1A89F8.cpp) =====
// 0x1A89F8 ReturnZeroF_1A89F8(): returns 0.0f in f0 (a virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001a89f8 {
PS2X_DECOMP(0x1A89F8, ReturnZeroF_1A89F8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ctx->f[0] = 0.0f;
    retVoid(ctx);
}
} // namespace fn_001a89f8

// ===== 0x1A8A08 DeletingDtor_69B440_1A8A08 (was 001a8a08_DeletingDtor_69B440_1A8A08.cpp) =====
// 0x1A8A08 DeletingDtor_69B440_1A8A08(obj, flags): sets obj +0 (a vtable) to 0x69B440, then frees obj (OperatorDelete_2022E0) when bit 0
// of flags is set. Reached only through a vtable.
#include "ps2x_decomp.h"
namespace fn_001a8a08 {
PS2X_DECOMP(0x1A8A08, DeletingDtor_69B440_1A8A08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x10);
    setReg(ctx, 2, 0x69B440u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    g.st32(obj, 0x69B440u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001a8a08

// ===== 0x1A8A38 GlobalCtors_1A8A38 (was 001a8a38_GlobalCtors_1A8A38.cpp) =====
// 0x1A8A38 GlobalCtors_1A8A38(): constructs this file's globals: InitCursor_1A8708(1, 0xFFFF) (the compiler's static initialisation and
// destruction function, called with initialise = 1). Reached only through the constructor / destructor tables.
#include "ps2x_decomp.h"
namespace fn_001a8a38 {
PS2X_DECOMP(0x1A8A38, GlobalCtors_1A8A38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1A8708u, {1u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001a8a38

// ===== 0x1A8A58 GlobalDtors_1A8A58 (was 001a8a58_GlobalDtors_1A8A58.cpp) =====
// 0x1A8A58 GlobalDtors_1A8A58(): destroys this file's globals: InitCursor_1A8708(0, 0xFFFF) (the compiler's static initialisation and
// destruction function, called with initialise = 0). Reached only through the constructor / destructor tables.
#include "ps2x_decomp.h"
namespace fn_001a8a58 {
PS2X_DECOMP(0x1A8A58, GlobalDtors_1A8A58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1A8708u, {0u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001a8a58

// ===== 0x1A8A80 GridCellAt_1A8C08 (was 001a8a80_GridCellAt_1A8C08.cpp) =====
// 0x1A8A80 GridCellAt_1A8C08(obj, pos): clears obj's count (+0x204) words at obj+4, then the count; finds the cell
// of pos.x / pos.z in the grid at obj+0 (origin +0x40 / +0x48, cell size +0x20 / +0x24, u16 width / height +0x14
// / +0x16; truncated, as 16 bits) and calls 0x1A8C08(obj, cx, cy) when it is inside. Then obj+0x214 = obj+0x210;
// returns obj+0x210.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a8a80 {
PS2X_DECOMP(0x1A8A80, GridCellAt_1A8C08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64), pos = arg(ctx, 1);
    const uint32_t words = obj + 4u;
    for (uint32_t i = 0; i < g.ld32(words + 0x200u); ++i)
        g.st32(words + i * 4u, 0);
    g.st32(words + 0x200u, 0);
    const float pz = g.ldf(pos + 8u), px = g.ldf(pos);
    const uint32_t grid = g.ld32(obj);
    const float dx = FPU_SUB_S(px, g.ldf(grid + 0x40u));
    const float dz = FPU_SUB_S(pz, g.ldf(grid + 0x48u));
    const uint32_t cx = static_cast<uint32_t>(cvtWS(FPU_DIV_S(dx, g.ldf(grid + 0x20u)))) & 0xFFFFu;
    const float qz = FPU_DIV_S(dz, g.ldf(grid + 0x24u));
    const uint32_t cyRaw = static_cast<uint32_t>(cvtWS(qz));
    const uint32_t cy = cyRaw & 0xFFFFu;
    const uint32_t w = g.ld16(grid + 0x14u), h = g.ld16(grid + 0x16u);
    ctx->f[1] = FPU_DIV_S(dx, g.ldf(grid + 0x20u));
    ctx->f[2] = qz;
    ctx->f[0] = asFloat(cyRaw);
    setReg(ctx, 5, grid);
    setReg(ctx, 6, cyRaw);
    if (cx < w)
    {
        setReg(ctx, 6, cy);
        if (cy < h)
        {
            setReg64(ctx, 4, obj64);
            setReg(ctx, 5, cx);
            call(rdram, ctx, runtime, 0x1A8C08u);
        }
    }
    g.st32(obj + 0x214u, g.ld32(obj + 0x210u));
    ret(ctx, obj + 0x210u);
}
} // namespace fn_001a8a80

// ===== 0x1A8B88 StaticInit_1A8B88 (was 001a8b88_StaticInit_1A8B88.cpp) =====
// 0x1A8B88 StaticInit_1A8B88(init, priority): for (1, 0xFFFF): *0x6F8200 = 0, 0x1A8CC8(0x6F8204), *0x6F8410 =
// 0x6F8204, then 0x1A8BE0(0x6F8410).
#include "ps2x_decomp.h"
namespace fn_001a8b88 {
PS2X_DECOMP(0x1A8B88, StaticInit_1A8B88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFF);
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x700000u);
    if (reg64(ctx, 4) == 0)
    {
        retVoid(ctx);
        return;
    }
    constexpr uint32_t kBase = 0x6F8200u;
    g.st32(kBase, 0);
    call(rdram, ctx, runtime, 0x1A8CC8u, {kBase + 4u});
    g.st32(kBase + 0x210u, kBase + 4u);
    call(rdram, ctx, runtime, 0x1A8BE0u, {kBase + 0x210u});
    retVoid(ctx);
}
} // namespace fn_001a8b88

// ===== 0x1A8BE0 CopyHeadToNext_1A8BE0 (was 001a8be0_CopyHeadToNext_1A8BE0.cpp) =====
// 0x1A8BE0 CopyHeadToNext_1A8BE0(p): p+4 = p+0; returns that word.
#include "ps2x_decomp.h"
namespace fn_001a8be0 {
PS2X_DECOMP(0x1A8BE0, CopyHeadToNext_1A8BE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    const uint32_t w = g.ld32(p);
    g.st32(p + 4u, w);
    ret(ctx, w);
}
} // namespace fn_001a8be0

// ===== 0x1A8C00 SetField0_1A8C00 (was 001a8c00_SetField0_1A8C00.cpp) =====
// 0x1A8C00 SetField0_1A8C00(obj, value): the word at +0 of the object = value.
#include "ps2x_decomp.h"
namespace fn_001a8c00 {
PS2X_DECOMP(0x1A8C00, SetField0_1A8C00, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj, value);
    retVoid(ctx);
}
} // namespace fn_001a8c00

// ===== 0x1A8C08 CollectCell_1A8C08 (was 001a8c08_CollectCell_1A8C08.cpp) =====
// 0x1A8C08 CollectCell_1A8C08(obj, x, y): the map at obj[0] {+4 count, +8 entries (0x30 bytes), +0x14 width (u16),
// +0x18 cells (u16), +0x1C lists (u16, ended by 0xFFFF)}: each entry index in cell (x, y)'s list is appended (as an
// entry pointer, or 0 when out of range or without entries) to the pointers at obj+4 (count at obj+0x204).
#include "ps2x_decomp.h"
namespace fn_001a8c08 {
PS2X_DECOMP(0x1A8C08, CollectCell_1A8C08, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t x = arg(ctx, 1) & 0xFFFFu, y = arg(ctx, 2) & 0xFFFFu;
    const uint32_t map = g.ld32(obj);
    const uint32_t cell = g.ld16(((g.ld16(map + 0x14u) * y + x) << 1) + g.ld32(map + 0x18u));
    setReg(ctx, 2, 0xFFFF);
    if (cell == 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    uint32_t at = g.ld32(map + 0x1Cu) + (cell << 1);
    if (at == 0 || g.ld16(at) == 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    do
    {
        const uint32_t m = g.ld32(obj);
        const uint32_t index = g.ld16(at);
        const uint32_t entries = g.ld32(m + 8u);
        at += 2u;
        uint32_t e = 0;
        if (entries != 0 && index < g.ld32(m + 4u))
            e = index * 0x30u + entries;
        const uint32_t n = g.ld32(obj + 0x204u);
        g.st32(obj + 4u + (n << 2), e);
        g.st32(obj + 0x204u, n + 1u);
        setReg(ctx, 2, n + 1u);
    } while (g.ld16(at) != 0xFFFFu);
    setReg(ctx, 3, 0xFFFF);
    retVoid(ctx);
}
} // namespace fn_001a8c08

// ===== 0x1A8CC8 ClearStack_1A8CC8 (was 001a8cc8_ClearStack_1A8CC8.cpp) =====
// 0x1A8CC8 ClearStack_1A8CC8(stack): empties it (count +0x200 = 0) and returns it. The function list runs this entry
// on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001a8cc8 {
PS2X_DECOMP(0x1A8CC8, ClearStack_1A8CC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stack = arg(ctx, 0);
    g.st32(stack + 0x200u, 0);
    ret(ctx, stack);
}
} // namespace fn_001a8cc8

// ===== 0x1A8CD8 GlobalCtors_1A8CD8 (was 001a8cd8_GlobalCtors_1A8CD8.cpp) =====
// 0x1A8CD8 GlobalCtors_1A8CD8(): constructs this file's globals: StaticInit_1A8B88(1, 0xFFFF) (the compiler's static initialisation and
// destruction function, called with initialise = 1). Reached only through the constructor / destructor tables.
#include "ps2x_decomp.h"
namespace fn_001a8cd8 {
PS2X_DECOMP(0x1A8CD8, GlobalCtors_1A8CD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1A8B88u, {1u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001a8cd8

// ===== 0x1A8CF8 GlobalDtors_1A8CF8 (was 001a8cf8_GlobalDtors_1A8CF8.cpp) =====
// 0x1A8CF8 GlobalDtors_1A8CF8(): destroys this file's globals: StaticInit_1A8B88(0, 0xFFFF) (the compiler's static initialisation and
// destruction function, called with initialise = 0). Reached only through the constructor / destructor tables.
#include "ps2x_decomp.h"
namespace fn_001a8cf8 {
PS2X_DECOMP(0x1A8CF8, GlobalDtors_1A8CF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1A8B88u, {0u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001a8cf8

// ===== 0x1A8D18 PumpItems_1A8D18 (was 001a8d18_PumpItems_1A8D18.cpp) =====
// 0x1A8D18 PumpItems_1A8D18(self, most): unless self is done (+0x20), takes up to `most` items from its source
// (+0x18): while the source isn't empty (its virtual +0x38), it takes the next item (source virtual +0x30) and asks
// self (virtual functions of the vtable at +0x50) whether it wants it (+0x38): an unwanted item is handed to +0x40
// and counts toward `most`; a wanted one is opened (+0x48, the result kept in +0x10) and ends the pump: started
// (+0x24 = 1) when it opened, otherwise done. An empty source also ends it as done (+0x20 = 1, +0x24 = +0x28 = 0).
#include "ps2x_decomp.h"
namespace fn_001a8d18 {
PS2X_DECOMP(0x1A8D18, PumpItems_1A8D18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0x50}, {20, 0x10}, {17, 0x40}, {18, 0x30}, {19, 0x20}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t self = arg(ctx, 0);
    const uint64_t most = reg64(ctx, 5);
    const auto finish = [&]() {
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        retVoid(ctx);
    };
    // obj's virtual function at `slot` of the vtable at vtableAt (this = obj + the halfword there, the function
    // after it); a1 is set by the caller.
    const auto virtualCall = [&](uint32_t obj, uint32_t vtableAt, uint32_t slot) {
        const uint32_t vtable = g.ld32(vtableAt);
        setReg(ctx, 3, vtable);
        const int32_t adjust = static_cast<int16_t>(g.ld16(vtable + slot));
        const uint32_t fn = g.ld32(vtable + slot + 4u);
        setReg(ctx, 2, fn);
        setReg(ctx, 4, obj + static_cast<uint32_t>(adjust));
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    setReg64(ctx, 16, reg64(ctx, 4));
    setReg(ctx, 2, g.ld32(self + 0x20u));
    setReg64(ctx, 20, most);
    if (g.ld32(self + 0x20u) != 0)
        return finish();
    uint64_t taken = 0;
    setReg(ctx, 19, 0u);
    setReg(ctx, 18, 1u);
    for (;;)
    {
        const bool more = taken < most;
        setReg(ctx, 2, more ? 1u : 0u);
        if (!more)
            return finish();
        const uint32_t source = g.ld32(self + 0x18u);
        setReg(ctx, 5, source);
        if (virtualCall(source, source, 0x38u) != 0) // source->virtual +0x38(source): empty?
            break;
        const uint32_t source2 = g.ld32(self + 0x18u);
        setReg(ctx, 5, source2);
        const uint64_t item = virtualCall(source2, source2, 0x30u); // source->virtual +0x30(source): next item
        setReg64(ctx, 17, item);
        setReg64(ctx, 5, item);
        const uint64_t wanted = virtualCall(self, self + 0x50u, 0x38u); // self->virtual +0x38(item)
        setReg64(ctx, 5, item);
        if (wanted == 0)
        {
            ++taken;
            setReg64(ctx, 19, taken);
            virtualCall(self, self + 0x50u, 0x40u); // self->virtual +0x40(item): pass it on
            continue;
        }
        const uint64_t opened = virtualCall(self, self + 0x50u, 0x48u); // self->virtual +0x48(item): open it
        g.st32(self + 0x10u, static_cast<uint32_t>(opened));
        if (opened != 0)
        {
            g.st32(self + 0x24u, 1u);
            g.st32(self + 0x28u, 0u);
            g.st32(self + 0x20u, 1u);
            return finish();
        }
        break;
    }
    g.st32(self + 0x20u, 1u);
    g.st32(self + 0x28u, 0u);
    g.st32(self + 0x24u, 0u);
    finish();
}
} // namespace fn_001a8d18

// ===== 0x1A8E28 ExpandPathNode_1A8E28 (was 001a8e28_ExpandPathNode_1A8E28.cpp) =====
// 0x1A8E28 ExpandPathNode_1A8E28(self, node): one step of the path search. node = {+0 key, +4 parent, +8 cost so
// far, +0xC estimate, +0x10 open, +0x14 closed}. For each of the graph's (+0x14) neighbours of node's key (virtual
// +0x28 count, +0x30 nth), skipping the parent: the cost through node is node's cost plus the edge cost (graph
// virtual +0x38); self (virtual +0x30 of the vtable at +0x50) gives the neighbour's record (none ends the step).
// A record that is open or closed with a cost no worse is left alone; otherwise it takes node as its parent, the new
// cost and an estimate (cost + SumParts_1A9368(self+0x2C, key, goal +0xC)), stops being closed, and is pushed into
// the open queue (+0x18 virtual +0x20, then open) or re-sorted there (virtual +0x28). Then node is closed (+0x14 = 1).
// Returns 1.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001a8e28 {
PS2X_DECOMP(0x1A8E28, ExpandPathNode_1A8E28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x60}, {18, 0x50}, {19, 0x40}, {20, 0x30}, {16, 0x70}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const uint64_t selfReg = reg64(ctx, 4), nodeReg = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0), node = arg(ctx, 1);
    const auto finish = [&]() {
        setReg(ctx, 2, 1u);
        g.st32(node + 0x14u, 1u); // node is closed
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x20u)), 8);
        retVoid(ctx);
    };
    // obj's virtual function at `slot` of the vtable at vtableAt; the other arguments are set by the caller.
    const auto virtualCall = [&](uint32_t obj, uint32_t vtableAt, uint32_t slot) {
        const uint32_t vtable = g.ld32(vtableAt);
        const int32_t adjust = static_cast<int16_t>(g.ld16(vtable + slot));
        const uint32_t fn = g.ld32(vtable + slot + 4u);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, fn);
        setReg(ctx, 4, obj + static_cast<uint32_t>(adjust));
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    setReg64(ctx, 17, selfReg);
    setReg64(ctx, 18, nodeReg);
    setReg(ctx, 19, 0u);
    const uint32_t graph = g.ld32(self + 0x14u);
    setReg(ctx, 6, graph);
    setReg(ctx, 5, g.ld32(node));
    const uint64_t count = virtualCall(graph, graph, 0x28u); // graph->virtual +0x28(key): neighbour count
    setReg64(ctx, 20, count);
    if (count == 0)
        return finish();
    for (uint64_t i = 0; i < count;)
    {
        const uint32_t graph2 = g.ld32(self + 0x14u);
        setReg(ctx, 7, graph2);
        setReg64(ctx, 6, i);
        setReg(ctx, 5, g.ld32(node));
        const uint64_t neighbourReg = virtualCall(graph2, graph2, 0x30u); // graph->virtual +0x30(key, i)
        const uint32_t neighbour = static_cast<uint32_t>(neighbourReg);
        setReg64(ctx, 16, neighbourReg);
        const uint32_t parent = g.ld32(node + 4u);
        setReg(ctx, 2, parent);
        if (parent != 0)
        {
            setReg(ctx, 2, g.ld32(parent));
            if (static_cast<uint64_t>(sext(g.ld32(parent))) == neighbourReg) // the way back
            {
                ++i;
                setReg64(ctx, 19, i);
                continue;
            }
        }
        g.st32(sp, neighbour);
        setReg64(ctx, 6, neighbourReg);
        g.st32(sp + 4u, node);
        const uint32_t graph3 = g.ld32(self + 0x14u);
        setReg(ctx, 7, graph3);
        setReg(ctx, 5, g.ld32(node));
        virtualCall(graph3, graph3, 0x38u); // graph->virtual +0x38(key, neighbour): the edge cost (f0)
        ctx->f[1] = add_s(g.ldf(node + 8u), ctx->f[0]);
        setReg64(ctx, 5, neighbourReg);
        ctx->f[2] = add_s(ctx->f[1], 0.0f);
        setReg64(ctx, 6, nodeReg);
        g.stf(sp + 8u, ctx->f[1]);
        g.stf(sp + 0xCu, ctx->f[2]);
        const uint64_t recordReg = virtualCall(self, self + 0x50u, 0x30u); // self->virtual +0x30(neighbour, node)
        const uint32_t record = static_cast<uint32_t>(recordReg);
        setReg64(ctx, 16, recordReg);
        if (recordReg == 0)
            return finish();
        // Open or closed already: only a cheaper way changes it.
        bool seen = g.ld32(record + 0x10u) != 0;
        setReg(ctx, 2, g.ld32(record + 0x10u));
        if (!seen)
        {
            seen = g.ld32(record + 0x14u) != 0;
            setReg(ctx, 2, g.ld32(record + 0x14u));
        }
        bool better = true;
        if (seen)
        {
            ctx->f[1] = g.ldf(record + 8u);
            ctx->f[0] = g.ldf(sp + 8u);
            better = !le_s(ctx->f[1], ctx->f[0]);
        }
        if (!better)
        {
            ++i;
            setReg64(ctx, 19, i);
            continue;
        }
        g.st32(record + 4u, node);
        setReg(ctx, 4, self + 0x2Cu);
        ctx->f[0] = g.ldf(sp + 8u);
        g.stf(record + 8u, ctx->f[0]);
        setReg(ctx, 5, g.ld32(sp));
        setReg(ctx, 6, g.ld32(self + 0xCu));
        call(rdram, ctx, runtime, 0x1A9368u, {}); // SumParts_1A9368(self+0x2C, neighbour, goal): the estimate (f0)
        ctx->f[1] = add_s(g.ldf(record + 8u), ctx->f[0]);
        setReg(ctx, 2, g.ld32(record + 0x14u));
        g.stf(record + 0xCu, ctx->f[1]);
        if (g.ld32(record + 0x14u) != 0)
            g.st32(record + 0x14u, 0u);
        setReg(ctx, 2, g.ld32(record + 0x10u));
        setReg(ctx, 5, record);
        const uint32_t queue = g.ld32(self + 0x18u);
        setReg(ctx, 6, queue);
        if (g.ld32(record + 0x10u) != 0)
            virtualCall(queue, queue, 0x28u); // queue->virtual +0x28(record): re-sort
        else
        {
            virtualCall(queue, queue, 0x20u); // queue->virtual +0x20(record): push
            setReg(ctx, 2, 1u);
            g.st32(record + 0x10u, 1u);
        }
        ++i;
        setReg64(ctx, 19, i);
        setReg(ctx, 2, i < count ? 1u : 0u);
    }
    finish();
}
} // namespace fn_001a8e28

// ===== 0x1A9010 DeletingDtor_69B490_1A9010 (was 001a9010_DeletingDtor_69B490_1A9010.cpp) =====
// 0x1A9010 DeletingDtor_69B490_1A9010(obj, flags): sets obj +0x50 (a vtable) to 0x69B490, then frees obj (OperatorDelete_2022E0) when bit 0
// of flags is set. Reached only through a vtable. (funcs2 starts it 2 words early, a dead tail; the same code as 0x1A6EA0.)
#include "ps2x_decomp.h"
namespace fn_001a9010 {
PS2X_DECOMP(0x1A9010, DeletingDtor_69B490_1A9010, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x10);
    setReg(ctx, 2, 0x69B490u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    g.st32(obj + 0x50u, 0x69B490u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001a9010

// ===== 0x1A9048 InitView_1A9048 (was 001a9048_InitView_1A9048.cpp) =====
// 0x1A9048 InitView_1A9048(view, owner): +0x14 = owner, +0x10 = 0, +0 = -1; +0x18 = 0x1A9910(0x2023C0(0x20C, 2))
// with its method +0x10/+0x14(0x96); +0x1C = a new 0x194-byte block set up by 0x1A9458; the list at +0x2C (count
// +0x4C) is emptied and gets the owner's method +0x40/+0x44 result when that is not 0. Returns the slot it went to.
#include "ps2x_decomp.h"
namespace fn_001a9048 {
PS2X_DECOMP(0x1A9048, InitView_1A9048, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t view = arg(ctx, 0), owner = arg(ctx, 1);
    g.st32(view + 0x14u, owner);
    g.st32(view + 0x10u, 0);
    g.st32(view, 0xFFFFFFFFu);
    const uint32_t mem = call(rdram, ctx, runtime, 0x2023C0u, {0x20Cu, 2});
    const uint32_t cam = call(rdram, ctx, runtime, 0x1A9910u, {mem});
    g.st32(view + 0x18u, cam);
    {
        const uint32_t vt = g.ld32(cam);
        const uint32_t fn = g.ld32(vt + 0x14u);
        call(rdram, ctx, runtime, fn, {cam + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x10u))), 0x96u, fn});
    }
    const uint32_t block = call(rdram, ctx, runtime, 0x2023C0u, {0x194u, 2});
    call(rdram, ctx, runtime, 0x1A9458u, {block});
    g.st32(view + 0x1Cu, block);
    g.st32(view + 0x4Cu, 0);
    const uint32_t vt = g.ld32(owner);
    const uint32_t first = call(rdram, ctx, runtime, g.ld32(vt + 0x44u), {owner + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x40u)))});
    if (first == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t n = g.ld32(view + 0x4Cu);
    const uint32_t slot = view + 0x2Cu + n * 4u;
    g.st32(slot, first);
    g.st32(view + 0x4Cu, n + 1u);
    setReg(ctx, 3, n + 1u);
    ret(ctx, slot);
}
} // namespace fn_001a9048

// ===== 0x1A9120 Shutdown_1A9120 (was 001a9120_Shutdown_1A9120.cpp) =====
// 0x1A9120 Shutdown_1A9120(self): clears +0x28, calls the owner's (+0x18) virtual functions at slots +0x18 (with
// the owner) and +8 (with 3) when there is one, lets the table +0x1C know (Nothing_1A9410), deletes the table
// (DeletingArrayDtor_1A9488(table, 2), OperatorDelete) and clears +0x4C.
#include "ps2x_decomp.h"
namespace fn_001a9120 {
PS2X_DECOMP(0x1A9120, Shutdown_1A9120, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t self = arg(ctx, 0);
    setReg64(ctx, 17, reg64(ctx, 4));
    g.st32(self + 0x28u, 0u);
    const auto virtualCall = [&](uint32_t obj, uint32_t slot) {
        const uint32_t vtable = g.ld32(obj);
        setReg(ctx, 2, vtable);
        const int32_t adjust = static_cast<int16_t>(g.ld16(vtable + slot));
        const uint32_t fn = g.ld32(vtable + slot + 4u);
        setReg(ctx, 3, fn);
        setReg(ctx, 4, obj + static_cast<uint32_t>(adjust));
        call(rdram, ctx, runtime, fn, {});
    };
    const uint32_t owner = g.ld32(self + 0x18u);
    setReg(ctx, 5, owner);
    virtualCall(owner, 0x18u); // owner->virtual +0x18(owner)
    const uint32_t owner2 = g.ld32(self + 0x18u);
    setReg(ctx, 6, owner2);
    setReg(ctx, 5, 3u);
    if (owner2 != 0)
        virtualCall(owner2, 0x8u); // owner->virtual +8(3, owner)
    setReg(ctx, 4, g.ld32(self + 0x1Cu));
    call(rdram, ctx, runtime, 0x1A9410u, {}); // Nothing_1A9410(table)
    const uint32_t table = g.ld32(self + 0x1Cu);
    setReg(ctx, 16, table);
    if (table != 0)
    {
        setReg(ctx, 4, table);
        setReg(ctx, 5, 2u);
        call(rdram, ctx, runtime, 0x1A9488u, {}); // DeletingArrayDtor_1A9488(table, 2)
        setReg(ctx, 4, table);
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(table)
    }
    g.st32(self + 0x4Cu, 0u);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001a9120

// ===== 0x1A91B0 Setup_1A91B0 (was 001a91b0_Setup_1A91B0.cpp) =====
// 0x1A91B0 Setup_1A91B0(obj, a, b): r = obj+0x14's method 0x1C (vtable at +0, with a), obj+0xC = the same method with
// b, obj+8 = obj's method 0x34 (vtable at +0x50) with (r, 0), then 0x1A9248(obj).
#include "ps2x_decomp.h"
namespace fn_001a91b0 {
PS2X_DECOMP(0x1A91B0, Setup_1A91B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), b = arg(ctx, 2);
    auto method = [&](uint32_t target, uint32_t vt, uint32_t off, uint32_t a1, uint32_t a2)
    {
        return call(rdram, ctx, runtime, g.ld32(vt + off + 4u),
                    {target + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + off)))), a1, a2});
    };
    uint32_t p = g.ld32(obj + 0x14u);
    const uint32_t r = method(p, g.ld32(p), 0x18u, arg(ctx, 1), p);
    p = g.ld32(obj + 0x14u);
    g.st32(obj + 0xCu, method(p, g.ld32(p), 0x18u, b, p));
    g.st32(obj + 8u, method(obj, g.ld32(obj + 0x50u), 0x30u, r, 0));
    call(rdram, ctx, runtime, 0x1A9248u, {obj});
    retVoid(ctx);
}
} // namespace fn_001a91b0

// ===== 0x1A9248 Refresh_1A9248 (was 001a9248_Refresh_1A9248.cpp) =====
// 0x1A9248 Refresh_1A9248(obj): with no source at obj+8: +0x20 = 1, +0x24 = +0x28 = 0. Otherwise +0x20 = 0, +0x28 =
// 1, source+0xC = source+8 + 0x1A9368(obj + 0x2C, source[0], obj+0xC), and obj+0x18's method 0x24 gets the source.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a9248 {
PS2X_DECOMP(0x1A9248, Refresh_1A9248, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = g.ld32(obj + 8u);
    setReg(ctx, 2, 1);
    if (src == 0)
    {
        g.st32(obj + 0x28u, 0);
        g.st32(obj + 0x20u, 1);
        g.st32(obj + 0x24u, 0);
        retVoid(ctx);
        return;
    }
    g.st32(obj + 0x20u, 0);
    g.st32(obj + 0x28u, 1);
    call(rdram, ctx, runtime, 0x1A9368u, {obj + 0x2Cu, g.ld32(src), g.ld32(obj + 0xCu)});
    const uint32_t s = g.ld32(obj + 8u);
    ctx->f[1] = FPU_ADD_S(g.ldf(s + 8u), ctx->f[0]);
    g.stf(s + 0xCu, ctx->f[1]);
    const uint32_t target = g.ld32(obj + 0x18u);
    const uint32_t vt = g.ld32(target);
    call(rdram, ctx, runtime, g.ld32(vt + 0x24u),
         {target + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x20u)))), g.ld32(obj + 8u), target});
    retVoid(ctx);
}
} // namespace fn_001a9248

// ===== 0x1A92C8 GetField20_1A92C8 (was 001a92c8_GetField20_1A92C8.cpp) =====
// 0x1A92C8 GetField20_1A92C8(obj): the word at +0x20 of the object.
#include "ps2x_decomp.h"
namespace fn_001a92c8 {
PS2X_DECOMP(0x1A92C8, GetField20_1A92C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x20));
}
} // namespace fn_001a92c8

// ===== 0x1A92D0 Get10_1A92D0 (was 001a92d0_Get10_1A92D0.cpp) =====
// 0x1A92D0 Get10_1A92D0(obj): obj+0x10.
#include "ps2x_decomp.h"
namespace fn_001a92d0 {
PS2X_DECOMP(0x1A92D0, Get10_1A92D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x10u));
}
} // namespace fn_001a92d0

// ===== 0x1A92D8 FindOrAddItem_1A92D8 (was 001a92d8_FindOrAddItem_1A92D8.cpp) =====
// 0x1A92D8 FindOrAddItem_1A92D8(self, key, value): the item for key in self's table (+0x1C, LookupByKey16_1A9418),
// or a new one made by the singleton (AddItem_1A96F8(GetSingleton_1A9F10(), key, value, self)) and put in the
// table (Call1A9438(table, item)). Returns the item or 0.
#include "ps2x_decomp.h"
namespace fn_001a92d8 {
PS2X_DECOMP(0x1A92D8, FindOrAddItem_1A92D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0x40}, {17, 0x30}, {18, 0x20}, {19, 0x10}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4), key = reg64(ctx, 5), value = reg64(ctx, 6);
    const uint32_t self = arg(ctx, 0);
    const auto finish = [&]() {
        std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x30u)), 16);
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x40u)), 16);
        std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x20u)), 16);
        std::memcpy(&ctx->r[19], mem(rdram, frame.at(0x10u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        retVoid(ctx);
    };
    setReg64(ctx, 17, selfReg);
    setReg64(ctx, 18, key);
    setReg64(ctx, 19, value);
    setReg(ctx, 4, g.ld32(self + 0x1Cu));
    call(rdram, ctx, runtime, 0x1A9418u, {}); // LookupByKey16_1A9418(table, key)
    if (reg64(ctx, 2) != 0)
        return finish();
    call(rdram, ctx, runtime, 0x1A9F10u, {}); // GetSingleton_1A9F10()
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, key);
    setReg64(ctx, 6, value);
    setReg64(ctx, 7, selfReg);
    call(rdram, ctx, runtime, 0x1AA240u, {}); // AddItem_1A96F8(singleton, key, value, self)
    const uint64_t item = reg64(ctx, 2);
    if (item == 0)
        return finish();
    setReg64(ctx, 16, item);
    setReg(ctx, 4, g.ld32(self + 0x1Cu));
    setReg64(ctx, 5, item);
    call(rdram, ctx, runtime, 0x1A9438u, {}); // Call1A9438(table, item)
    setReg64(ctx, 2, item);
    finish();
}
} // namespace fn_001a92d8

// ===== 0x1A9368 SumParts_1A9368 (was 001a9368_SumParts_1A9368.cpp) =====
// 0x1A9368 SumParts_1A9368(parts, a, b): the sum of method 0xC (vtable at +0) of each of the parts+0x20 items at parts
// (with a, b), as a float.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a9368 {
PS2X_DECOMP(0x1A9368, SumParts_1A9368, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t parts = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    float sum = 0.0f;
    const uint32_t count = g.ld32(parts + 0x20u);
    setReg(ctx, 2, static_cast<int32_t>(count) <= 0 ? count : 0u); // what the loop test leaves in v0
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(parts + 0x20u)); ++i)
    {
        const uint32_t item = g.ld32(parts + static_cast<uint32_t>(i) * 4u);
        const uint32_t vt = g.ld32(item);
        call(rdram, ctx, runtime, g.ld32(vt + 0xCu),
             {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 8u)))), a, b, item});
        sum = FPU_ADD_S(sum, ctx->f[0]);
        setReg(ctx, 2, 0);
    }
    fret(ctx, sum);
}
} // namespace fn_001a9368

// ===== 0x1A9410 Nothing_1A9410 (was 001a9410_Nothing_1A9410.cpp) =====
// 0x1A9410 Nothing_1A9410(): does nothing (an empty function in the game).
#include "ps2x_decomp.h"
namespace fn_001a9410 {
PS2X_DECOMP(0x1A9410, Nothing_1A9410, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001a9410

// ===== 0x1A9418 LookupByKey16_1A9418 (was 001a9418_LookupByKey16_1A9418.cpp) =====
// 0x1A9418 LookupByKey16_1A9418(table, keyp): 0x1A94E0(table, the u16 at keyp).
#include "ps2x_decomp.h"
namespace fn_001a9418 {
PS2X_DECOMP(0x1A9418, LookupByKey16_1A9418, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x1A94E0u, {arg(ctx, 0), g.ld16(arg(ctx, 1))});
    retVoid(ctx);
}
} // namespace fn_001a9418

// ===== 0x1A9438 Call1A9520 (was 001a9438_Call1A9520.cpp) =====
// 0x1A9438 Call1A9520(...): passes its arguments on to 0x1A9520.
#include "ps2x_decomp.h"
namespace fn_001a9438 {
PS2X_DECOMP(0x1A9438, Call1A9520, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1A9520u);
    retVoid(ctx);
}
} // namespace fn_001a9438

// ===== 0x1A9458 Clear101Words (was 001a9458_Clear101Words.cpp) =====
// 0x1A9458 Clear101Words(p): clears 101 words from p (the loop runs from 100 down to 0); returns p.
#include "ps2x_decomp.h"
namespace fn_001a9458 {
PS2X_DECOMP(0x1A9458, Clear101Words, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t p = reg64(ctx, 4);
    for (uint32_t i = 0; i <= 100; ++i)
        g.st32(static_cast<uint32_t>(p) + i * 4u, 0);
    setReg64(ctx, 2, p);
    retVoid(ctx);
}
} // namespace fn_001a9458

// ===== 0x1A9488 DeletingArrayDtor_1A9488 (was 001a9488_DeletingArrayDtor_1A9488.cpp) =====
// 0x1A9488 DeletingArrayDtor_1A9488(obj, flags): (the elements need no clean-up) frees obj (0x2022E0) when bit 0 of
// flags is set; flags itself is passed on unchanged.
#include "ps2x_decomp.h"
namespace fn_001a9488 {
PS2X_DECOMP(0x1A9488, DeletingArrayDtor_1A9488, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 2) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_001a9488

// ===== 0x1A94E0 HashLookup_1A94E0 (was 001a94e0_HashLookup_1A94E0.cpp) =====
// 0x1A94E0 HashLookup_1A94E0(table, key): 0x1A9590(table + 4 * 0x1A9570(table, key), key).
#include "ps2x_decomp.h"
namespace fn_001a94e0 {
PS2X_DECOMP(0x1A94E0, HashLookup_1A94E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t table = reg64(ctx, 4), key = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1A9570u);
    const uint32_t slot = static_cast<uint32_t>(table) + (reg(ctx, 2) << 2);
    setReg64(ctx, 5, key);
    call(rdram, ctx, runtime, 0x1A9590u, {slot});
    retVoid(ctx);
}
} // namespace fn_001a94e0

// ===== 0x1A9520 HashInsert_1A9520 (was 001a9520_HashInsert_1A9520.cpp) =====
// 0x1A9520 HashInsert_1A9520(table, node): bucket = table + 4 * 0x1A9570(table, u16 at (word at node)); node+0x18 =
// the bucket's head, head = node. Returns the bucket's address.
#include "ps2x_decomp.h"
namespace fn_001a9520 {
PS2X_DECOMP(0x1A9520, HashInsert_1A9520, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), node = arg(ctx, 1);
    const uint32_t name = g.ld32(node);
    call(rdram, ctx, runtime, 0x1A9570u, {table, g.ld16(name)});
    const uint32_t bucket = (reg(ctx, 2) << 2) + table;
    const uint32_t head = g.ld32(bucket);
    g.st32(node + 0x18u, head);
    g.st32(bucket, node);
    ret(ctx, bucket);
}
} // namespace fn_001a9520

// ===== 0x1A9570 Mod101_1A9570 (was 001a9570_Mod101_1A9570.cpp) =====
// 0x1A9570 Mod101_1A9570(a0, n): n % 101 (unsigned).
#include "ps2x_decomp.h"
namespace fn_001a9570 {
PS2X_DECOMP(0x1A9570, Mod101_1A9570, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg(ctx, 3, 0x65);
    ret(ctx, arg(ctx, 1) % 101u);
}
} // namespace fn_001a9570

// ===== 0x1A9590 FindById16At0 (was 001a9590_FindById16At0.cpp) =====
// 0x1A9590 FindById16At0(list, id): the node of the list (*list, chained by +0x18) whose +0 points to the 16-bit id,
// or 0.
#include "ps2x_decomp.h"
namespace fn_001a9590 {
PS2X_DECOMP(0x1A9590, FindById16At0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t e = g.ld32(arg(ctx, 0)); e != 0; e = g.ld32(e + 0x18))
        if (g.ld16(g.ld32(e)) == reg64(ctx, 5))
            return ret(ctx, e);
    ret(ctx, 0);
}
} // namespace fn_001a9590

// ===== 0x1A95C8 ClearWord0_RetObj (was 001a95c8_ClearWord0_RetObj.cpp) =====
// 0x1A95C8 ClearWord0_RetObj(obj): *obj = 0; returns obj.
#include "ps2x_decomp.h"
namespace fn_001a95c8 {
PS2X_DECOMP(0x1A95C8, ClearWord0_RetObj, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_001a95c8

// ===== 0x1A95D8 DeletingDtor_1A95D8 (was 001a95d8_DeletingDtor_1A95D8.cpp) =====
// 0x1A95D8 DeletingDtor_1A95D8(obj, flags): frees obj (0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"
namespace fn_001a95d8 {
PS2X_DECOMP(0x1A95D8, DeletingDtor_1A95D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_001a95d8

// ===== 0x1A9600 InitGrid_1A9600 (was 001a9600_InitGrid_1A9600.cpp) =====
// 0x1A9600 InitGrid_1A9600(grid, width, rows, layers): width rounded up to whole words (w = width/4), cells = w*rows;
// grid {+0 data = 0x202490((cells + 4) * layers * 4, 2), +4 w, +8 rows, +0xC layers, +0x14 cells + 1, +0x18 0},
// then 0x1A9838(grid).
#include "ps2x_decomp.h"
namespace fn_001a9600 {
PS2X_DECOMP(0x1A9600, InitGrid_1A9600, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t grid = arg(ctx, 0), rows = arg(ctx, 2), layers = arg(ctx, 3);
    uint32_t width = arg(ctx, 1);
    if (width & 3u)
        width = (width & 0xFFFFFFFCu) + 4u;
    const uint32_t w = width >> 2;
    const uint32_t cells = w * rows;
    const uint32_t data = call(rdram, ctx, runtime, 0x202490u, {(layers * (cells + 4u)) << 2, 2});
    g.st32(grid + 4u, w);
    g.st32(grid + 8u, rows);
    g.st32(grid + 0xCu, layers);
    g.st32(grid + 0x18u, 0);
    g.st32(grid, data);
    g.st32(grid + 0x14u, cells + 1u);
    call(rdram, ctx, runtime, 0x1A9838u, {grid});
    retVoid(ctx);
}
} // namespace fn_001a9600

// ===== 0x1A96A0 FreeHandle_1A96A0 (was 001a96a0_FreeHandle_1A96A0.cpp) =====
// 0x1A96A0 FreeHandle_1A96A0(slot): frees *slot with 0x202350 when set, then clears it.
#include "ps2x_decomp.h"
namespace fn_001a96a0 {
PS2X_DECOMP(0x1A96A0, FreeHandle_1A96A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slot = arg(ctx, 0);
    if (const uint32_t h = g.ld32(slot))
        call(rdram, ctx, runtime, 0x202350u, {h});
    g.st32(slot, 0);
    retVoid(ctx);
}
} // namespace fn_001a96a0

// ===== 0x1A96D8 Call1A9838 (was 001a96d8_Call1A9838.cpp) =====
// 0x1A96D8 Call1A9838(...): passes its arguments on to 0x1A9838.
#include "ps2x_decomp.h"
namespace fn_001a96d8 {
PS2X_DECOMP(0x1A96D8, Call1A9838, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1A9838u);
    retVoid(ctx);
}
} // namespace fn_001a96d8

// ===== 0x1A96F8 AllocSlot_1A98A8 (was 001a96f8_AllocSlot_1A98A8.cpp) =====
// 0x1A96F8 AllocSlot_1A98A8(pool, handle): handle = {u16 block, u16 index}. When block is 0xFFFF or index is the last
// (pool+8 - 1): block = 0x1A98C0(pool) (-1 -> returns 0), its header word = (old block << 16) | 0xFFFF and the slot
// is index 0 of it; else the next index of the same block. Returns the slot address (block base 0x1A98A8(pool,
// block) + 4 + index * (pool+4) * 4) and updates *handle.
#include "ps2x_decomp.h"
namespace fn_001a96f8 {
PS2X_DECOMP(0x1A96F8, AllocSlot_1A98A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t pool = reg64(ctx, 4);
    const uint32_t p = static_cast<uint32_t>(pool), hp = arg(ctx, 1);
    const uint32_t h = g.ld32(hp);
    const uint32_t block = h & 0xFFFFu, index = h >> 16;
    uint64_t useBlock = block;
    uint32_t base, newIndex;
    const bool newBlock = block == 0xFFFFu || index == g.ld32(p + 8u) - 1u;
    if (!newBlock)
    {
        setReg64(ctx, 4, pool);
        setReg(ctx, 5, block);
        call(rdram, ctx, runtime, 0x1A98A8u);
        newIndex = index + 1u;
        base = reg(ctx, 2) + 4u + ((g.ld32(p + 4u) * newIndex) << 2);
    }
    else
    {
        setReg64(ctx, 4, pool);
        call(rdram, ctx, runtime, 0x1A98C0u);
        useBlock = reg64(ctx, 2);
        if (useBlock == ~0ull)
            return ret(ctx, 0);
        setReg64(ctx, 4, pool);
        setReg64(ctx, 5, useBlock);
        call(rdram, ctx, runtime, 0x1A98A8u);
        const uint32_t header = reg(ctx, 2);
        g.st32(header, (block << 16) | 0xFFFFu);
        newIndex = 0;
        base = header + 4u;
    }
    g.st32(hp, (newIndex << 16) | static_cast<uint32_t>(useBlock));
    ret(ctx, base);
}
} // namespace fn_001a96f8

// ===== 0x1A97D8 FreeChain_1A97D8 (was 001a97d8_FreeChain_1A97D8.cpp) =====
// 0x1A97D8 FreeChain_1A97D8(pool, first): puts the chain of records starting at id *first (u16; each record's u16 at
// +2 is the next id, 0xFFFF ends it) back on the pool's free list: pool {+0 records, +0x10 free head, +0x14 record
// size in words, +0x18 used count}; each freed record's word becomes 0xFFFF0000 | old free head, the head becomes its
// id and the count goes down. v0 is left as the last count (0xFFFF when the chain is empty), as in the game.
#include "ps2x_decomp.h"
namespace fn_001a97d8 {
PS2X_DECOMP(0x1A97D8, FreeChain_1A97D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kEnd = 0xFFFFu;
    const uint32_t pool = arg(ctx, 0);
    uint32_t id = g.ld16(arg(ctx, 1));
    uint32_t v0 = kEnd;
    while (id != kEnd)
    {
        const uint32_t rec = g.ld32(pool) + ((id * g.ld32(pool + 0x14u)) << 2);
        const uint32_t next = g.ld16(rec + 2u);
        g.st32(rec, 0xFFFF0000u);
        g.st32(rec, g.ld32(pool + 0x10u) | 0xFFFF0000u);
        g.st32(pool + 0x10u, id);
        v0 = g.ld32(pool + 0x18u) - 1u;
        g.st32(pool + 0x18u, v0);
        id = next;
    }
    ret(ctx, v0);
}
} // namespace fn_001a97d8

// ===== 0x1A9838 InitFreeChain_1A9838 (was 001a9838_InitFreeChain_1A9838.cpp) =====
// 0x1A9838 InitFreeChain_1A9838(pool): pool {+0 records, +0xC count, +0x14 record size in words}: links all records
// into the free chain (record i's word = 0xFFFF0000 | (i + 1), the last one 0xFFFFFFFF) and the head (+0x10) = 0.
// Returns -1 (v0 unchanged when there are no records). The count and size are read again for each record, as in
// the game.
#include "ps2x_decomp.h"
namespace fn_001a9838 {
PS2X_DECOMP(0x1A9838, InitFreeChain_1A9838, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0);
    uint32_t rec = g.ld32(pool);
    if (rec == 0)
    {
        retVoid(ctx);
        return;
    }
    if (g.ld32(pool + 0xCu) - 1u != 0)
    {
        uint64_t i = 0;
        do
        {
            ++i;
            g.st32(rec, static_cast<uint32_t>(i) | 0xFFFF0000u);
            const uint32_t stride = g.ld32(pool + 0x14u) << 2;
            const uint64_t last = sext(g.ld32(pool + 0xCu) - 1u);
            rec += stride;
            if (!(i < last))
                break;
        } while (true);
    }
    g.st32(rec, 0xFFFFFFFFu);
    g.st32(pool + 0x10u, 0);
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_001a9838

// ===== 0x1A98A8 GetRow_1A98A8 (was 001a98a8_GetRow_1A98A8.cpp) =====
// 0x1A98A8 GetRow_1A98A8(grid, row): the word at grid (data) + row * (word at +0x14, the row length in words) * 4.
#include "ps2x_decomp.h"
namespace fn_001a98a8 {
PS2X_DECOMP(0x1A98A8, GetRow_1A98A8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t grid = arg(ctx, 0);
    const uint32_t len = g.ld32(grid + 0x14u);
    ret(ctx, g.ld32(grid) + ((arg(ctx, 1) * len) << 2));
}
} // namespace fn_001a98a8

// ===== 0x1A98C0 NextRowValue16 (was 001a98c0_NextRowValue16.cpp) =====
// 0x1A98C0 NextRowValue16(it): it {+0 data, +0xC last, +0x10 value, +0x14 row length, +0x18 counter}: counter += 1;
// if counter > last returns -1; else returns value and sets value = the u16 at data + value * row length * 4.
#include "ps2x_decomp.h"
namespace fn_001a98c0 {
PS2X_DECOMP(0x1A98C0, NextRowValue16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t it = arg(ctx, 0);
    const uint32_t n = g.ld32(it + 0x18u) + 1u;
    const uint32_t last = g.ld32(it + 0xCu);
    g.st32(it + 0x18u, n);
    if (last < n)
        return ret(ctx, 0xFFFFFFFFu);
    const uint32_t v = g.ld32(it + 0x10u);
    const uint32_t len = g.ld32(it + 0x14u);
    const uint32_t data = g.ld32(it);
    g.st32(it + 0x10u, g.ld16(data + ((v * len) << 2)));
    ret(ctx, v);
}
} // namespace fn_001a98c0

// ===== 0x1A9910 InitStack_1A9910 (was 001a9910_InitStack_1A9910.cpp) =====
// 0x1A9910 InitStack_1A9910(obj): sets the type table +0 = 0x69B4F8 and sets up the part at +4 with 0x1A9B90(obj +4).
// Returns obj. The function list runs this entry on into the next functions (called through tables); only this
// first function is written here.
#include "ps2x_decomp.h"
namespace fn_001a9910 {
PS2X_DECOMP(0x1A9910, InitStack_1A9910, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x20);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x10u), q[0]);
        g.st64(f.at(0x18u), q[1]);
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    g.st32(obj, 0x69B4F8u);
    call(rdram, ctx, runtime, 0x1A9B90u, {obj + 4u});
    ret(ctx, obj);
}
} // namespace fn_001a9910

// ===== 0x1A9948 DeletingDtor_69B540_1A9948 (was 001a9948_DeletingDtor_69B540_1A9948.cpp) =====
// 0x1A9948 DeletingDtor_69B540_1A9948(obj, flags): sets obj +0 (a vtable) to 0x69B540, then frees obj (OperatorDelete_2022E0) when bit 0
// of flags is set. Reached only through a vtable.
#include "ps2x_decomp.h"
namespace fn_001a9948 {
PS2X_DECOMP(0x1A9948, DeletingDtor_69B540_1A9948, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x10);
    setReg(ctx, 2, 0x69B540u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    g.st32(obj, 0x69B540u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001a9948

// ===== 0x1A9978 Nothing_1A9978 (was 001a9978_Nothing_1A9978.cpp) =====
// 0x1A9978 Nothing_1A9978(): does nothing (an empty virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001a9978 {
PS2X_DECOMP(0x1A9978, Nothing_1A9978, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001a9978

// ===== 0x1A9980 ClearSlots_1A9980 (was 001a9980_ClearSlots_1A9980.cpp) =====
// 0x1A9980 ClearSlots_1A9980(obj): zeroes the first count words of the array at obj +4 (count at obj +0x204), then
// sets the count to 0. Leaves a0 = obj +4 and a1 = the old count.
#include "ps2x_decomp.h"
namespace fn_001a9980 {
PS2X_DECOMP(0x1A9980, ClearSlots_1A9980, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slots = arg(ctx, 0) + 4u;
    setReg(ctx, 4, slots);
    uint32_t i = 0;
    setReg(ctx, 2, g.ld32(slots + 0x200u));
    if (g.ld32(slots + 0x200u) != 0u)
    {
        do
        {
            g.st32(slots + 4u * i, 0u);
            ++i;
        } while (i < g.ld32(slots + 0x200u));
        setReg(ctx, 2, 0u);
    }
    setReg(ctx, 5, i);
    g.st32(slots + 0x200u, 0u);
    retVoid(ctx);
}
} // namespace fn_001a9980

// ===== 0x1A99B8 PushHeap_1A99B8 (was 001a99b8_PushHeap_1A99B8.cpp) =====
// 0x1A99B8 PushHeap_1A99B8(heap, item): heap = {+4 items[0x80], +0x204 count}. Appends item and sifts it up
// (HeapSiftUpByFloatC(items, count - 1, 0, item, 0)).
#include "ps2x_decomp.h"
namespace fn_001a99b8 {
PS2X_DECOMP(0x1A99B8, PushHeap_1A99B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t heap = arg(ctx, 0), item = arg(ctx, 1);
    setReg64(ctx, 7, reg64(ctx, 4));
    const uint32_t items = heap + 4u;
    setReg(ctx, 4, items);
    setReg(ctx, 6, 0u);
    setReg(ctx, 8, 0u);
    const uint32_t count = g.ld32(heap + 0x204u);
    const uint32_t slot = items + (count << 2);
    setReg(ctx, 2, slot);
    setReg(ctx, 3, count + 1u);
    g.st32(slot, item);
    g.st32(heap + 0x204u, count + 1u);
    const uint32_t bytes = g.ld32(items + 0x200u) << 2;
    const uint32_t end = items + bytes;
    setReg(ctx, 9, end);
    setReg(ctx, 7, g.ld32(end - 4u));
    setReg(ctx, 5, static_cast<uint32_t>((static_cast<int32_t>(bytes) >> 2) - 1));
    call(rdram, ctx, runtime, 0x1A9BA0u, {}); // HeapSiftUpByFloatC(items, count - 1, 0, the new item, 0)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001a99b8

// ===== 0x1A9A18 ResiftMatching_1A9A18 (was 001a9a18_ResiftMatching_1A9A18.cpp) =====
// 0x1A9A18 ResiftMatching_1A9A18(heap, key): heap = {+4 items[0x80], +0x204 count}. Goes through the items and
// sifts up each one whose first word is key's first word (HeapSiftUpByFloatC(items, index, 0, item, 0)), for when
// its value has changed.
#include "ps2x_decomp.h"
namespace fn_001a9a18 {
PS2X_DECOMP(0x1A9A18, ResiftMatching_1A9A18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    static const struct { int reg; uint32_t at; } saves[] = {{19, 0x20}, {20, 0x10}, {16, 0x50}, {17, 0x40}, {18, 0x30}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t heap = arg(ctx, 0), key = arg(ctx, 1);
    setReg64(ctx, 19, reg64(ctx, 4));
    const uint32_t items = heap + 4u;
    setReg(ctx, 7, items);
    const auto end = [&]() { return items + (g.ld32(items + 0x200u) << 2); };
    setReg(ctx, 2, end());
    setReg64(ctx, 20, reg64(ctx, 5));
    if (items != end())
    {
        setReg(ctx, 18, items);
        uint32_t at = items;
        setReg(ctx, 4, g.ld32(at));
        for (;;)
        {
            const uint32_t item = g.ld32(at);
            setReg(ctx, 17, items);
            setReg(ctx, 3, g.ld32(key));
            setReg(ctx, 2, g.ld32(item));
            const uint32_t next = at + 4u;
            setReg(ctx, 16, next);
            if (g.ld32(item) == g.ld32(key))
            {
                setReg(ctx, 7, item);
                setReg(ctx, 5, static_cast<uint32_t>((static_cast<int32_t>(next - items) >> 2) - 1));
                setReg(ctx, 4, items);
                setReg(ctx, 6, 0u);
                setReg(ctx, 8, 0u);
                call(rdram, ctx, runtime, 0x1A9BA0u, {}); // HeapSiftUpByFloatC(items, index, 0, item, 0)
            }
            setReg(ctx, 7, next);
            setReg(ctx, 2, end());
            if (next == end())
                break;
            at = next;
            setReg(ctx, 4, g.ld32(at));
        }
    }
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001a9a18

// ===== 0x1A9AC8 PopHeap_1A9AC8 (was 001a9ac8_PopHeap_1A9AC8.cpp) =====
// 0x1A9AC8 PopHeap_1A9AC8(heap): heap = {+4 items[0x80], +0x204 count}. Takes the top item: moves it to the last
// slot and sifts the last item down from the top (SiftHeap_1A9C20(items, 0, count - 1, last, 0)), clears
// items[count] when that is inside the array, lowers the count and returns the old top.
#include "ps2x_decomp.h"
namespace fn_001a9ac8 {
PS2X_DECOMP(0x1A9AC8, PopHeap_1A9AC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t heap = arg(ctx, 0);
    const uint32_t items = heap + 4u;
    setReg(ctx, 5, 0u);
    setReg(ctx, 8, 0u);
    setReg(ctx, 16, items);
    const uint32_t top = g.ld32(heap + 4u);
    setReg(ctx, 17, top);
    const uint32_t end = items + (g.ld32(items + 0x200u) << 2);
    setReg(ctx, 2, end);
    setReg(ctx, 4, items);
    setReg(ctx, 7, g.ld32(end - 4u));
    g.st32(end - 4u, top);
    setReg(ctx, 6, static_cast<uint32_t>(static_cast<int32_t>(end - 4u - items) >> 2));
    call(rdram, ctx, runtime, 0x1A9C20u, {}); // SiftHeap_1A9C20(items, 0, count - 1, last, 0)
    const uint32_t count = g.ld32(items + 0x200u);
    setReg(ctx, 2, count << 2);
    if (count < 0x80u)
    {
        setReg(ctx, 2, items + (count << 2));
        g.st32(items + (count << 2), 0u);
    }
    const uint32_t left = g.ld32(items + 0x200u) - 1u;
    setReg(ctx, 3, left);
    g.st32(items + 0x200u, left);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    setReg(ctx, 2, top);
    retVoid(ctx);
}
} // namespace fn_001a9ac8

// ===== 0x1A9B50 IsEmpty_1A9B50 (was 001a9b50_IsEmpty_1A9B50.cpp) =====
// 0x1A9B50 IsEmpty_1A9B50(obj): 1 when the count at obj +0x204 is 0, else 0.
#include "ps2x_decomp.h"
namespace fn_001a9b50 {
PS2X_DECOMP(0x1A9B50, IsEmpty_1A9B50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x204u) == 0u ? 1u : 0u);
}
} // namespace fn_001a9b50

// ===== 0x1A9B60 DeletingDtor_69B540_1A9B60 (was 001a9b60_DeletingDtor_69B540_1A9B60.cpp) =====
// 0x1A9B60 DeletingDtor_69B540_1A9B60(obj, flags): sets obj +0 (a vtable) to 0x69B540, then frees obj (OperatorDelete_2022E0) when bit 0
// of flags is set. Reached only through a vtable. (The same code as 0x1A9948.)
#include "ps2x_decomp.h"
namespace fn_001a9b60 {
PS2X_DECOMP(0x1A9B60, DeletingDtor_69B540_1A9B60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x10);
    setReg(ctx, 2, 0x69B540u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    g.st32(obj, 0x69B540u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001a9b60

// ===== 0x1A9B90 ClearField200_RetObj (was 001a9b90_ClearField200_RetObj.cpp) =====
// 0x1A9B90 ClearField200_RetObj(obj): obj+0x200 = 0; returns obj.
#include "ps2x_decomp.h"
namespace fn_001a9b90 {
PS2X_DECOMP(0x1A9B90, ClearField200_RetObj, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x200, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_001a9b90

// ===== 0x1A9BA0 HeapSiftUpByFloatC (was 001a9ba0_HeapSiftUpByFloatC.cpp) =====
// 0x1A9BA0 HeapSiftUpByFloatC(arr, i, top, item): binary-heap insert: while top < i and item's float +0xC < that of
// arr[parent] (parent = (i - 1) / 2, rounding toward 0), arr[i] = arr[parent] and i = parent; then arr[i] = item.
// Returns &arr[i]. (i and top compared as whole registers, as the EE's slt.)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a9ba0 {
PS2X_DECOMP(0x1A9BA0, HeapSiftUpByFloatC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t arr = arg(ctx, 0), item = arg(ctx, 3);
    const int64_t top = static_cast<int64_t>(reg64(ctx, 6));
    int64_t i = static_cast<int64_t>(reg64(ctx, 5));
    for (;;)
    {
        const uint32_t parent = static_cast<uint32_t>(static_cast<int32_t>(static_cast<uint32_t>(i) - 1u) / 2);
        if (!(top < i))
            break;
        const float key = g.ldf(item + 0xCu);
        const uint32_t up = g.ld32((parent << 2) + arr);
        const float upKey = g.ldf(up + 0xCu);
        ctx->f[1] = key;
        ctx->f[0] = upKey;
        if (!FPU_C_OLT_S(key, upKey))
            break;
        g.st32((static_cast<uint32_t>(i) << 2) + arr, up);
        i = static_cast<int64_t>(sext(parent));
    }
    const uint32_t slot = (static_cast<uint32_t>(i) << 2) + arr;
    g.st32(slot, item);
    ret(ctx, slot);
}
} // namespace fn_001a9ba0

// ===== 0x1A9C20 SiftHeap_1A9C20 (was 001a9c20_SiftHeap_1A9C20.cpp) =====
// 0x1A9C20 SiftHeap_1A9C20(heap, hole, n, item): the heap adjust of an array of n pointers ordered by the float at
// +0xC (smallest on top): the hole at `hole` moves down to a leaf through the smaller child, then item goes back up
// while its key is below its parent's (not above `hole`) and is stored there. Returns the address it went to.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a9c20 {
PS2X_DECOMP(0x1A9C20, SiftHeap_1A9C20, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t heap = arg(ctx, 0), item = arg(ctx, 3);
    const int32_t top = static_cast<int32_t>(arg(ctx, 1)), n = static_cast<int32_t>(arg(ctx, 2));
    auto at = [&](int32_t i) { return heap + (static_cast<uint32_t>(i) << 2); };
    int32_t hole = top;
    int32_t child = 2 * hole + 2;
    while (child < n)
    {
        const float left = g.ldf(g.ld32(at(child) - 4u) + 0xCu);
        const float right = g.ldf(g.ld32(at(child)) + 0xCu);
        ctx->f[0] = right;
        if (FPU_C_OLT_S(left, right))
            --child;
        g.st32(at(hole), g.ld32(at(child)));
        hole = child;
        child = 2 * hole + 2;
    }
    if (child == n)
    {
        g.st32(at(hole), g.ld32(at(child) - 4u));
        hole = child - 1;
    }
    int32_t parent = (hole - 1) / 2;
    while (top < hole)
    {
        const uint32_t up = g.ld32(at(parent));
        const float key = g.ldf(up + 0xCu);
        ctx->f[0] = key;
        if (!FPU_C_OLT_S(g.ldf(item + 0xCu), key))
            break;
        g.st32(at(hole), up);
        hole = parent;
        parent = (hole - 1) / 2;
    }
    g.st32(at(hole), item);
    setReg(ctx, 3, static_cast<uint32_t>(parent));
    ret(ctx, at(hole));
}
} // namespace fn_001a9c20

// ===== 0x1A9D40 NewHandle_3390CC (was 001a9d40_NewHandle_3390CC.cpp) =====
// 0x1A9D40 NewHandle_3390CC(h, kind): the u16 counter at 0x3390CC goes up by 1; h {+0 u16 the new count, +2 u16
// kind}; returns h (all 64 bits of a0).
#include "ps2x_decomp.h"
namespace fn_001a9d40 {
PS2X_DECOMP(0x1A9D40, NewHandle_3390CC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t h = reg64(ctx, 4);
    const uint16_t serial = static_cast<uint16_t>(g.ld16(0x3390CCu) + 1u);
    g.st16(0x3390CCu, serial);
    g.st16(static_cast<uint32_t>(h), serial);
    g.st16(static_cast<uint32_t>(h) + 2u, static_cast<uint16_t>(arg(ctx, 1)));
    setReg64(ctx, 2, h);
    retVoid(ctx);
}
} // namespace fn_001a9d40

// ===== 0x1A9D68 DeletingDtor_69B588_1A9D68 (was 001a9d68_DeletingDtor_69B588_1A9D68.cpp) =====
// 0x1A9D68 DeletingDtor_69B588_1A9D68(obj, flags): sets obj +0x18 (a vtable) to 0x69B588, then frees obj (OperatorDelete_2022E0) when bit 0
// of flags is set. Reached only through a vtable. (funcs2 starts it 2 words early; the same code as 0x1A70B8.)
#include "ps2x_decomp.h"
namespace fn_001a9d68 {
PS2X_DECOMP(0x1A9D68, DeletingDtor_69B588_1A9D68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x10);
    setReg(ctx, 2, 0x69B588u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    g.st32(obj + 0x18u, 0x69B588u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001a9d68

// ===== 0x1A9D98 Nothing_1A9D98 (was 001a9d98_Nothing_1A9D98.cpp) =====
// 0x1A9D98 Nothing_1A9D98(): does nothing (an empty virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001a9d98 {
PS2X_DECOMP(0x1A9D98, Nothing_1A9D98, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001a9d98
