// Hand-written game functions 0x16F808 to 0x1721B8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x16F808 New16F850_16F808
//   0x16F850 Construct_16F850
//   0x16F8A0 Destruct_16F8A0
//   0x16F958 StaticConstructors_16F958
//   0x16F978 StaticDestructors_16F978
//   0x16F998 PointInPolyline
//   0x16FA68 SegmentsCross_16FA68
//   0x16FE60 ReadRecords_16FE60
//   0x16FF28 FileStatics_16FF28
//   0x16FFA0 New16FFF0_16FFA0
//   0x16FFF0 Construct_16FFF0
//   0x170070 Destruct_170070
//   0x170110 PointInArea_170110
//   0x170200 CrossesPath_170200
//   0x170320 CallDoNothing_170320
//   0x170340 StopSound114_170340
//   0x170388 StopSound11C_170388
//   0x1703D0 StaticConstructors_1703D0
//   0x1703F0 StaticDestructors_1703F0
//   0x170410 Construct_170410
//   0x170540 HandleMessage_170540
//   0x170690 ReadRecords_170690
//   0x170940 FileStatics_170940
//   0x1709E8 InitIds_1709E8
//   0x170A78 LoadAndQuery_170A78
//   0x170B40 Destruct_170B40
//   0x170C58 SetMode_170C58
//   0x170D58 StaticConstructors_170D58
//   0x170D78 StaticDestructors_170D78
//   0x170D98 ReadRecords_170D98
//   0x170EF0 ScanSlots12C
//   0x171030 FileStatics_171030
//   0x1710A8 New1710F0_1710A8
//   0x1710F0 Construct_1710F0
//   0x171168 Destruct_171168
//   0x1711F0 HandleMessage_1711F0
//   0x171258 UpdateThenScan_171258
//   0x171290 UpdateThenScan_171290
//   0x1712C8 StaticConstructors_1712C8
//   0x1712E8 StaticDestructors_1712E8
//   0x171308 ReadRecords_171308
//   0x171460 Finish_171460
//   0x1715E8 Finish_1715E8
//   0x171770 InView_171770
//   0x1718E8 FileStatics_1718E8
//   0x171978 Create_171978
//   0x1719C8 Construct_1719C8
//   0x171A28 Destruct_171A28
//   0x171AD8 ConstructWithVtables_171AD8
//   0x171B18 SetVtables_171B18
//   0x171B48 Call170690_171B48
//   0x171B68 IsNearOrigin_171B68
//   0x171C10 DoNothing_171C10
//   0x171C18 StaticConstructors_171C18
//   0x171C38 StaticDestructors_171C38
//   0x171C58 SetVtableAndCall_171C58
//   0x171C80 SetVtableAndCall_171C80
//   0x171CA8 SetVtableAndCall_171CA8
//   0x171CD0 InitVtable695830
//   0x171CE8 Delete_171CE8
//   0x171D18 CallIfSet_171D18
//   0x171D48 Call171D88_171D48
//   0x171D68 Call171DC0_171D68
//   0x171D88 CallOwnerVirtual58_171D88
//   0x171DC0 CallOwnerVirtual60_171DC0
//   0x171DF8 ClearFields_171DF8
//   0x171E40 SetMember_171E40
//   0x171EE8 AddChild_171EE8
//   0x171F50 RemoveFromList8
//   0x171FD0 ClearFields_171FD0
//   0x172028 AddPending_172028
//   0x1720C0 DoNothing_1720C0
//   0x1720C8 ClearFields_1720C8
//   0x172110 SetMember_172110
//   0x1721B8 AddChild_1721B8

// ===== 0x16F808 New16F850_16F808 (was 0016f808_New16F850_16F808.cpp) =====
// 0x16F808 New16F850_16F808(owner): allocates 0x54 bytes (func_2023C0 (0x2023C0)(0x54, 2)),
// constructs it with func_16F850 (0x16F850)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0016f808 {
PS2X_DECOMP(0x16F808, New16F850_16F808, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x54, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x16F850u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0016f808

// ===== 0x16F850 Construct_16F850 (was 0016f850_Construct_16F850.cpp) =====
// 0x16F850 Construct_16F850(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x695160 and +0x34 = 0x695118, the members at +0x44, +0x4C set up (func_1FEF98 (0x1FEF98)); returns
// obj
#include "ps2x_decomp.h"
namespace fn_0016f850 {
PS2X_DECOMP(0x16F850, Construct_16F850, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x695160u);
    g.st32(o + 0x34, 0x695118u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x44});
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x4C});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0016f850

// ===== 0x16F8A0 Destruct_16F8A0 (was 0016f8a0_Destruct_16F8A0.cpp) =====
// 0x16F8A0 Destruct_16F8A0(obj, flags): vtables +0x3C = 0x695160 and +0x34 = 0x695118; func_1FEC30 (0x1FEC30)(obj +
// 0x38, obj + 0x44), func_1FEB08 (0x1FEB08) on the members +0x44 and +0x4C, leaves the list 0x6F8898 (func_1FEC30(obj
// + 0x38, list)), destroys the members (DeletingDtor (0x1FEFB0)(m, 2), +0x4C first); then the base func_13C210
// (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0016f8a0 {
PS2X_DECOMP(0x16F8A0, Destruct_16F8A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x695160u);
    g.st32(obj + 0x34, 0x695118u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x4C});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8898u});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x4C, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x44, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0016f8a0

// ===== 0x16F958 StaticConstructors_16F958 (was 0016f958_StaticConstructors_16F958.cpp) =====
// 0x16F958 StaticConstructors_16F958(): runs the static constructors of one source file: func_16F790 (0x16F790)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016f958 {
PS2X_DECOMP(0x16F958, StaticConstructors_16F958, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16F790u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016f958

// ===== 0x16F978 StaticDestructors_16F978 (was 0016f978_StaticDestructors_16F978.cpp) =====
// 0x16F978 StaticDestructors_16F978(): runs the static destructors of one source file: func_16F790 (0x16F790)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016f978 {
PS2X_DECOMP(0x16F978, StaticDestructors_16F978, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16F790u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016f978

// ===== 0x16F998 PointInPolyline (was 0016f998_PointInPolyline.cpp) =====
// 0x16F998 PointInPolyline(p, poly): p is two floats in one 64-bit register (x low, y high); poly =
// {count +0, points +4: 0xC bytes each, x at +0, y at +8}; counts the edges between neighbouring points (count - 1 of
// them, no closing edge) that a ray from p towards +x crosses (y between the ends, one end inclusive); returns that
// count & 1 (f0 = the last value the walk left there)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0016f998 {
PS2X_DECOMP(0x16F998, PointInPolyline, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t poly = arg(ctx, 1);
    const uint64_t p = reg64(ctx, 4);
    const float px = asFloat(static_cast<uint32_t>(p)), py = asFloat(static_cast<uint32_t>(p >> 32));
    int32_t left = static_cast<int32_t>(g.ld32(poly)) - 1;
    uint32_t crossings = 0;
    if (left <= 0)
    {
        ret(ctx, 0);
        return;
    }
    float f0 = ctx->f[0];
    for (uint32_t e = g.ld32(poly + 4); left != 0; --left, e += 0xC)
    {
        const float y0 = g.ldf(e + 8);
        bool cross = false;
        if (setCC(ctx, FPU_C_LE_S(y0, py)))
        {
            f0 = g.ldf(e + 0x14);
            cross = setCC(ctx, FPU_C_LT_S(py, f0));
        }
        if (!cross)
        {
            if (!setCC(ctx, FPU_C_LT_S(py, y0)))
                continue;
            f0 = g.ldf(e + 0x14);
            if (!setCC(ctx, FPU_C_LE_S(f0, py)))
                continue;
        }
        const float ya = g.ldf(e + 8), yb = g.ldf(e + 0x14), xa = g.ldf(e + 0), xb = g.ldf(e + 0xC);
        f0 = FPU_SUB_S(xb, xa);
        const float x = FPU_ADD_S(xa, FPU_MUL_S(FPU_DIV_S(FPU_SUB_S(py, ya), FPU_SUB_S(yb, ya)), f0));
        if (setCC(ctx, FPU_C_LT_S(px, x)))
            ++crossings;
    }
    ctx->f[0] = f0;
    ret(ctx, crossings & 1u);
}
} // namespace fn_0016f998

// ===== 0x16FA68 SegmentsCross_16FA68 (was 0016fa68_SegmentsCross_16FA68.cpp) =====
// 0x16FA68 SegmentsCross_16FA68(first, second): whether two 2D segments (each two x, y points, 16 bytes) touch or
// cross: the ends of each lie on different sides of (or on) the other, by the turn test below. Returns 1 or 0; f0 and
// lo / hi are left as the last turn test and product leave them.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0016fa68 {
namespace
{
    struct Point
    {
        float x, y;
    };

    // which way a -> b -> c turns: 1 / -1 by the cross product, and for points in a line -1 when c is behind a,
    // 1 when c is past b and 0 when c is on the segment. f0 is what the game leaves in it.
    int32_t turn(R5900Context *ctx, Point a, Point b, Point c)
    {
        using namespace ps2x_decomp_fpu;
        const float dx1 = sub_s(b.x, a.x), dy1 = sub_s(b.y, a.y);
        const float dy2 = sub_s(c.y, a.y), dx2 = sub_s(c.x, a.x);
        const float lhs = mul_s(dx1, dy2), rhs = mul_s(dy1, dx2);
        ctx->f[0] = lhs;
        if (lt_s(lhs, rhs))
            return 1;
        if (lt_s(rhs, lhs))
            return -1;
        ctx->f[0] = mul_s(dx1, dx2);
        if (lt_s(ctx->f[0], 0.0f))
            return -1;
        ctx->f[0] = mul_s(dy1, dy2);
        if (lt_s(ctx->f[0], 0.0f))
            return -1;
        const float along = add_s(mul_s(dx1, dx1), mul_s(dy1, dy1));
        ctx->f[0] = add_s(mul_s(dx2, dx2), mul_s(dy2, dy2));
        return le_s(ctx->f[0], along) ? 0 : 1;
    }
}

PS2X_DECOMP(0x16FA68, SegmentsCross_16FA68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t first = arg(ctx, 0), second = arg(ctx, 1);
    // PS2RECOMP-QUIRK: sub.s / mul.s / add.s / c.lt.s / c.le.s go through the recompiler's FPU helpers.
    const auto point = [&](uint32_t at) { return Point{g.ldf(at), g.ldf(at + 4)}; };
    const Point a = point(first), b = point(first + 8), c = point(second), d = point(second + 8);
    const auto mult = [ctx](int32_t x, int32_t y) {
        const int64_t product = int64_t(x) * y;
        ctx->lo = sext(uint32_t(product));
        ctx->hi = sext(uint32_t(uint64_t(product) >> 32));
        return int32_t(product);
    };

    const int32_t c1 = turn(ctx, a, b, c);
    if (mult(c1, turn(ctx, a, b, d)) > 0)
        return ret(ctx, 0);
    const int32_t c3 = turn(ctx, c, d, a);
    ret(ctx, mult(c3, turn(ctx, c, d, b)) < 1 ? 1 : 0);
}
} // namespace fn_0016fa68

// ===== 0x16FE60 ReadRecords_16FE60 (was 0016fe60_ReadRecords_16FE60.cpp) =====
// 0x16FE60 ReadRecords_16FE60(obj, src): func_170690 (0x170690)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF728)) and walks its records {size, type, data...} until a
// size of 0: the data of type 0 goes to Call1FEB08Then1FE690 (0x1FF380)(obj + 0x114, data, 0), of type 1 to the same
// with obj + 0x11C. Each step moves the cursor by the size and calls func_1FC320 (0x1FC320)(&reader, 1). v0 = the
// last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_0016fe60 {
PS2X_DECOMP(0x16FE60, ReadRecords_16FE60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x170690u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF728u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type == 0)
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x114, record + 8, 0});
        else if (type == 1)
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x11C, record + 8, 0});
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0016fe60

// ===== 0x16FF28 FileStatics_16FF28 (was 0016ff28_FileStatics_16FF28.cpp) =====
// 0x16FF28 FileStatics_16FF28(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF728 = func_1FC9A8 (0x1FC9A8)(0x695220) and the
// pool
// at 0x6BF730 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x695220, New16FFF0_16FFA0 (0x16FFA0), 0x130));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0016ff28 {
PS2X_DECOMP(0x16FF28, FileStatics_16FF28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF728u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x695220u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF730u, 0x695220u, 0x16FFA0u, 0x130});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF730u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0016ff28

// ===== 0x16FFA0 New16FFF0_16FFA0 (was 0016ffa0_New16FFF0_16FFA0.cpp) =====
// 0x16FFA0 New16FFF0_16FFA0(owner): allocates 0x130 bytes (func_2023C0 (0x2023C0)(0x130, 2)),
// constructs it with func_16FFF0 (0x16FFF0)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0016ffa0 {
PS2X_DECOMP(0x16FFA0, New16FFF0_16FFA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x130, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x16FFF0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0016ffa0

// ===== 0x16FFF0 Construct_16FFF0 (was 0016fff0_Construct_16FFF0.cpp) =====
// 0x16FFF0 Construct_16FFF0(obj, x): base constructor func_170410 (0x170410)(obj), vtables +0x34 = 0x6951B0 and
// +0x3C = 0x695190, CallSetBothVectorsEx_196978 (0x196978)(obj + 0xF0), the refs at +0x114 and +0x11C cleared
// (ClearRef (0x1FEF98)), then func_1969E8 (0x1969E8)(obj + 0xF0, x); returns obj
#include "ps2x_decomp.h"
namespace fn_0016fff0 {
PS2X_DECOMP(0x16FFF0, Construct_16FFF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), x = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t member = obj + 0xF0;
    call(rdram, ctx, runtime, 0x170410u);
    g.st32(obj + 0x34, 0x6951B0u);
    g.st32(obj + 0x3C, 0x695190u);
    call(rdram, ctx, runtime, 0x196978u, {member});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x114});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x11C});
    setReg(ctx, 4, member);
    setReg64(ctx, 5, x);
    call(rdram, ctx, runtime, 0x1969E8u);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0016fff0

// ===== 0x170070 Destruct_170070 (was 00170070_Destruct_170070.cpp) =====
// 0x170070 Destruct_170070(obj, flags): vtables +0x3C = 0x695190 and +0x34 = 0x6951B0; func_1FEB08 (0x1FEB08) on the
// members +0x114 and +0x11C, destroys them (DeletingDtor (0x1FEFB0)(m, 2), +0x11C first) and +0xF0 (Delete_1969C0
// (0x1969C0)(obj + 0xF0, 2)); then the base func_170B40 (0x170B40)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_00170070 {
PS2X_DECOMP(0x170070, Destruct_170070, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x695190u);
    g.st32(obj + 0x34, 0x6951B0u);
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x114});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x11C});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x11C, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x114, 2});
    call(rdram, ctx, runtime, 0x1969C0u, {obj + 0xF0, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x170B40u);
    retVoid(ctx);
}
} // namespace fn_00170070

// ===== 0x170110 PointInArea_170110 (was 00170110_PointInArea_170110.cpp) =====
// 0x170110 PointInArea_170110(area, point): whether the point's x/z (point+0, +8) lies in the area: inside the
// bounds of its rectangle (AddressOfField4(area+0xF0): x in [+0xC, +0), z in [+0x14, +8)) and then inside its
// outline (PointInPolyline((x, z), GetField0_196A80(area+0xF0))). Returns 1 or 0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00170110 {
PS2X_DECOMP(0x170110, PointInArea_170110, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    std::memcpy(mem(rdram, frame.at(0x50u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const uint64_t areaReg = reg64(ctx, 4);
    const uint32_t area = arg(ctx, 0), point = arg(ctx, 1);
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x50u)), 16);
        std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x40u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x30u)), 8);
        retVoid(ctx);
    };
    setReg64(ctx, 16, areaReg);
    setReg(ctx, 4, area + 0xF0u);
    setReg(ctx, 17, 0u);
    ctx->f[0] = g.ldf(point);
    ctx->f[1] = g.ldf(point + 8u);
    g.stf(sp, ctx->f[0]);
    g.stf(sp + 4u, ctx->f[1]);
    call(rdram, ctx, runtime, 0x196A88u, {}); // AddressOfField4(area+0xF0): the rectangle
    const uint32_t rect = static_cast<uint32_t>(reg64(ctx, 2));
    setReg64(ctx, 3, g.ldu64(sp));
    g.stu64(sp + 0x10u, g.ldu64(sp));
    const float x = g.ldf(sp + 0x10u);
    ctx->f[2] = x;
    ctx->f[0] = g.ldf(rect + 0xCu);
    bool inside = false;
    setReg(ctx, 3, 0u);
    if (le_s(ctx->f[0], x))
    {
        const float z = g.ldf(sp + 0x14u);
        ctx->f[1] = z;
        ctx->f[0] = g.ldf(rect + 0x14u);
        if (le_s(ctx->f[0], z))
        {
            ctx->f[0] = g.ldf(rect);
            if (lt_s(x, ctx->f[0]))
            {
                ctx->f[0] = g.ldf(rect + 8u);
                inside = lt_s(z, ctx->f[0]);
                if (inside)
                    setReg(ctx, 3, 1u);
            }
        }
    }
    setReg(ctx, 2, 0u);
    if (!inside)
        return finish(0);
    setReg64(ctx, 2, g.ldu64(sp));
    g.stu64(sp + 0x20u, g.ldu64(sp));
    setReg(ctx, 4, area + 0xF0u);
    call(rdram, ctx, runtime, 0x196A80u, {}); // GetField0_196A80(area+0xF0): the outline
    setReg64(ctx, 5, reg64(ctx, 2));
    const uint64_t lo = g.ld32(sp + 0x20u), hi = g.ld32(sp + 0x24u);
    setReg64(ctx, 2, lo);
    setReg64(ctx, 4, hi << 32 | lo);
    call(rdram, ctx, runtime, 0x16F998u, {}); // PointInPolyline((x, z), outline)
    const uint64_t in = reg64(ctx, 2) != 0 ? 1u : 0u;
    setReg64(ctx, 17, in);
    finish(in);
}
} // namespace fn_00170110

// ===== 0x170200 CrossesPath_170200 (was 00170200_CrossesPath_170200.cpp) =====
// 0x170200 CrossesPath_170200(obj, seg): seg holds two points (x +0, z +8 and x +0xC, z +0x14); copies them to the
// stack as {x0, z0, x1, z1} and tests that segment against each edge of the path GetField0_196A80 (0x196A80)(obj +
// 0xF0) = {count, points (12 bytes, x +0 z +8)} with func_16FA68 (0x16FA68)(&seg, &edge, -, edge's second point).
// Returns 1 on the first hit, else 0.
#include "ps2x_decomp.h"
namespace fn_00170200 {
PS2X_DECOMP(0x170200, CrossesPath_170200, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), seg = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    const uint32_t sp = frame.at(0);
    ctx->f[3] = g.ldf(seg + 0x14);
    ctx->f[0] = g.ldf(seg + 0);
    ctx->f[1] = g.ldf(seg + 8);
    ctx->f[2] = g.ldf(seg + 0xC);
    g.stf(sp + 0, ctx->f[0]);
    g.stf(sp + 4, ctx->f[1]);
    g.stf(sp + 8, ctx->f[2]);
    g.stf(sp + 0xC, ctx->f[3]);
    setReg64(ctx, 2, g.ld64(sp));
    setReg64(ctx, 3, g.ld64(sp + 8));
    g.st64(sp + 0x10, g.ld64(sp));
    g.st64(sp + 0x18, g.ld64(sp + 8));
    const uint32_t path = call(rdram, ctx, runtime, 0x196A80u, {obj + 0xF0});
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(path) - 1); ++i)
    {
        const uint32_t point = g.ld32(path + 4) + i * 12;
        ctx->f[0] = g.ldf(point + 0);
        g.stf(sp + 0x40, ctx->f[0]);
        ctx->f[0] = g.ldf(g.ld32(path + 4) + i * 12 + 8);
        g.stf(sp + 0x44, ctx->f[0]);
        ctx->f[0] = g.ldf(g.ld32(path + 4) + i * 12 + 0xC);
        g.stf(sp + 0x50, ctx->f[0]);
        ctx->f[0] = g.ldf(g.ld32(path + 4) + i * 12 + 0x14);
        g.stf(sp + 0x54, ctx->f[0]);
        g.st64(sp + 0x30, g.ld64(sp + 0x40));
        const uint64_t second = g.ld64(sp + 0x50);
        g.st64(sp + 0x38, second);
        setReg(ctx, 4, sp + 0x10);
        setReg(ctx, 5, sp + 0x30);
        setReg64(ctx, 7, second);
        if (call(rdram, ctx, runtime, 0x16FA68u) != 0)
            return ret(ctx, 1u);
    }
    ret(ctx, 0u);
}
} // namespace fn_00170200

// ===== 0x170320 CallDoNothing_170320 (was 00170320_CallDoNothing_170320.cpp) =====
// 0x170320 CallDoNothing_170320(value): DoNothing_196A90 (0x196A90)(value + 0xF0, 1); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00170320 {
PS2X_DECOMP(0x170320, CallDoNothing_170320, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t value = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x196A90u, {value + 0xF0, 1});
    retVoid(ctx);
}
} // namespace fn_00170320

// ===== 0x170340 StopSound114_170340 (was 00170340_StopSound114_170340.cpp) =====
// 0x170340 StopSound114_170340(obj, x): sound = obj->+0x114; unless it is the
// "none" handle (the word at 0x701A70) or sound->+0 is 0, func_1FF460 (0x1FF460)(&{sound, x}); returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_00170340 {
PS2X_DECOMP(0x170340, StopSound114_170340, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t none = g.ld32(0x701A70u), sound = g.ld32(arg(ctx, 0) + 0x114);
    setReg(ctx, 3, none);
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 4, sound);
    if (sound != none)
    {
        const uint32_t playing = g.ld32(sound);
        setReg(ctx, 2, playing);
        if (playing != 0)
        {
            g.st32(frame.at(0), sound);
            g.st32(frame.at(4), arg(ctx, 1));
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00170340

// ===== 0x170388 StopSound11C_170388 (was 00170388_StopSound11C_170388.cpp) =====
// 0x170388 StopSound11C_170388(obj, x): sound = obj->+0x11C; unless it is the
// "none" handle (the word at 0x701A70) or sound->+0 is 0, func_1FF460 (0x1FF460)(&{sound, x}); returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_00170388 {
PS2X_DECOMP(0x170388, StopSound11C_170388, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t none = g.ld32(0x701A70u), sound = g.ld32(arg(ctx, 0) + 0x11C);
    setReg(ctx, 3, none);
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 4, sound);
    if (sound != none)
    {
        const uint32_t playing = g.ld32(sound);
        setReg(ctx, 2, playing);
        if (playing != 0)
        {
            g.st32(frame.at(0), sound);
            g.st32(frame.at(4), arg(ctx, 1));
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00170388

// ===== 0x1703D0 StaticConstructors_1703D0 (was 001703d0_StaticConstructors_1703D0.cpp) =====
// 0x1703D0 StaticConstructors_1703D0(): runs the static constructors of one source file: func_16FF28 (0x16FF28)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001703d0 {
PS2X_DECOMP(0x1703D0, StaticConstructors_1703D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16FF28u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001703d0

// ===== 0x1703F0 StaticDestructors_1703F0 (was 001703f0_StaticDestructors_1703F0.cpp) =====
// 0x1703F0 StaticDestructors_1703F0(): runs the static destructors of one source file: func_16FF28 (0x16FF28)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001703f0 {
PS2X_DECOMP(0x1703F0, StaticDestructors_1703F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16FF28u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001703f0

// ===== 0x170410 Construct_170410 (was 00170410_Construct_170410.cpp) =====
// 0x170410 Construct_170410(obj): base constructor Construct_13C168 (0x13C168), vtables 0x695328 (+0x3C) / 0x695348
// (+0x34), +0xD0 = 0, clears the refs +0xD4 / +0xDC (ClearRef 0x1FEF98), +0xE8 = +0xEC = 0, sets the two matrices
// +0x50 and +0x90 to identity (right / up / at diagonal 1.0, the rest 0, flags +0xC |= 0x20003) and registers the
// names 0x6BF880 / 0x6BF888 on the list +0x38 (Call1FECD8IfNot701A70 0x1FF260 with 0, 0x8000). Returns obj.
#include "ps2x_decomp.h"
namespace fn_00170410 {
PS2X_DECOMP(0x170410, Construct_170410, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0xD0, 0);
    g.st32(obj + 0x3C, 0x695328u);
    g.st32(obj + 0x34, 0x695348u);
    setReg(ctx, 2, 0x695348u);
    setReg(ctx, 3, 0x695328u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xD4});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xDC});
    g.st32(obj + 0xE8, 0);
    g.st32(obj + 0xEC, 0);
    ctx->f[1] = 1.0f;
    ctx->f[0] = 0.0f;
    for (const uint32_t matrix : {obj + 0x50, obj + 0x90})
    {
        // RwMatrix: right +0, flags +0xC, up +0x10, at +0x20, pos +0x30
        g.stf(matrix + 0x28, 1.0f);
        g.stf(matrix + 0x14, 1.0f);
        g.stf(matrix + 0x00, 1.0f);
        for (uint32_t off : {0x10u, 0x08u, 0x04u, 0x24u, 0x20u, 0x18u, 0x34u, 0x38u, 0x30u})
            g.stf(matrix + off, 0.0f);
        const uint32_t flags = g.ld32(matrix + 0xC) | 0x20003u;
        g.st32(matrix + 0xC, flags);
        setReg(ctx, 2, flags);
        setReg(ctx, 3, matrix);
    }
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6BF880u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6BF888u, 0, 0x8000u});
    ret(ctx, obj);
}
} // namespace fn_00170410

// ===== 0x170540 HandleMessage_170540 (was 00170540_HandleMessage_170540.cpp) =====
// 0x170540 HandleMessage_170540(obj, msg): after DoNothing_13C2F0 (0x13C2F0): for the message (+0xEC)->+0 with a
// receiver +0xD0 and data msg->+4, works out a value by the data's kind (+0x1C: 1 or 2 call obj's virtual +0x48 / +0x40
// (through obj->+0x34) with data + 4, else 0) and passes (data->+0, value) to the receiver's virtual +0x10. The
// messages +0xD4 / +0xDC log 0x6952D8 / 0x6952F0 (VarArgsStub16A060 0x16A060) and set / clear +0xE4; the names
// 0x6BF880 / 0x6BF888 set / clear +0xE8.
#include "ps2x_decomp.h"
namespace fn_00170540 {
PS2X_DECOMP(0x170540, HandleMessage_170540, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    // a virtual call: this = base + the halfword at vtable + entry, the function at vtable + entry + 4
    const auto virtualCall = [&](uint32_t base, uint32_t vtable, uint32_t entry) {
        const uint32_t self = base + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + entry))));
        setReg(ctx, 3, vtable);
        setReg(ctx, 4, self);
        return call(rdram, ctx, runtime, g.ld32(vtable + entry + 4));
    };
    call(rdram, ctx, runtime, 0x13C2F0u);
    if (const uint32_t key = g.ld32(obj + 0xEC); key != 0 && g.ld32(msg) == g.ld32(key))
    {
        const uint32_t receiver = g.ld32(obj + 0xD0), data = g.ld32(msg + 4);
        setReg(ctx, 2, 1);
        if (receiver != 0 && data != 0)
        {
            const int32_t kind = static_cast<int32_t>(g.ld32(data + 0x1C));
            uint32_t value = 0;
            if (kind == 1 || kind == 2)
            {
                setReg(ctx, 5, data + 4);
                value = virtualCall(obj, g.ld32(obj + 0x34), kind == 1 ? 0x48u : 0x40u);
            }
            const uint32_t target = g.ld32(obj + 0xD0);
            setReg(ctx, 5, g.ld32(data));
            setReg(ctx, 6, value);
            setReg(ctx, 7, target);
            virtualCall(target, g.ld32(target + 4), 0x10);
        }
    }
    if (g.ld32(msg) == g.ld32(obj + 0xD4))
    {
        call(rdram, ctx, runtime, 0x16A060u, {0x6952D8u, 0});
        g.st32(obj + 0xE4, 1);
    }
    if (g.ld32(msg) == g.ld32(obj + 0xDC))
    {
        call(rdram, ctx, runtime, 0x16A060u, {0x6952F0u, 0});
        g.st32(obj + 0xE4, 0);
    }
    if (g.ld32(msg) == g.ld32(0x6BF880u))
        g.st32(obj + 0xE8, 1);
    const uint32_t id = g.ld32(msg), off = g.ld32(0x6BF888u);
    setReg(ctx, 3, off);
    setReg(ctx, 4, id);
    if (id == off)
        g.st32(obj + 0xE8, 0);
    ret(ctx, 0x6C0000u);
}
} // namespace fn_00170540

// ===== 0x170690 ReadRecords_170690 (was 00170690_ReadRecords_170690.cpp) =====
// 0x170690 ReadRecords_170690(obj, src): func_13BF68 (0x13BF68)(obj, src), then two passes over src with the chunk
// reader (InitPair_1FC320 (0x1FC700)(&reader, src, tag)). Pass 1 (tag = the word 0x701A68): every type 1 record's
// 0x40-byte matrix goes to obj+0x50 (MatrixOptimize24B528 (0x24B528)(m, 0)) and a copy to obj+0x90 (CopyMatrixFast
// (0x24B9F0), then optimised too). Pass 2 (tag = the word 0x6BF758; jump table 0x695310): type 0 stores "data word
// set" in obj+0xE4, types 1 / 2 assign the refs obj+0xD4 / +0xDC (AssignRef1FECD8 (0x1FF3D0)(obj+0x38, ref, data,
// 0)), type 3 calls SetMode_170C58 (0x170C58)(obj, data word), type 5 swaps the mode ref obj+0xEC (ReleaseRef
// (0x1FEC30) the old one; modes 0 / 1 / 2 pick 0x6BF738 / 0x6BF740 / 0x6BF748, added with Call1FECD8IfNot701A70
// (0x1FF260)(obj+0x38, ref, 0, 0x8000)). Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)
// (&reader, 1). v0 = the last cursor of pass 2 (0 without records).
#include "ps2x_decomp.h"
namespace fn_00170690 {
PS2X_DECOMP(0x170690, ReadRecords_170690, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    call(rdram, ctx, runtime, 0x13BF68u);
    const auto next = [&](uint32_t reader) {
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        return g.ld32(reader);
    };

    // pass 1: the matrices
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {reader, src, g.ld32(0x701A68u)});
    if (g.ld32(g.ld32(reader)) != 0)
    {
        uint32_t cursor;
        do
        {
            const uint32_t record = g.ld32(reader);
            if (g.ld32(record + 4) == 1)
            {
                const uint32_t matrix = obj + 0x50, copy = obj + 0x90;
                // copied as the game does: two halves of four doublewords, each loaded before it is stored
                uint64_t half[4];
                for (uint32_t h = 0; h < 0x40; h += 0x20)
                {
                    for (uint32_t k = 0; k < 4; ++k)
                        half[k] = g.ldu64(record + 8 + h + 8 * k);
                    for (uint32_t k = 0; k < 4; ++k)
                        g.stu64(matrix + h + 8 * k, half[k]);
                }
                setReg64(ctx, 6, half[1]); // a2 / a3 / t0 still hold the last three copied doublewords
                setReg64(ctx, 7, half[2]);
                setReg64(ctx, 8, half[3]);
                call(rdram, ctx, runtime, 0x24B528u, {matrix, 0});
                call(rdram, ctx, runtime, 0x24B9F0u, {copy, matrix});
                call(rdram, ctx, runtime, 0x24B528u, {copy, 0});
            }
            cursor = next(reader);
        } while (g.ld32(cursor) != 0);
    }

    // pass 2: the flags, refs and mode
    const uint32_t reader2 = frame.at(0x10);
    call(rdram, ctx, runtime, 0x1FC700u, {reader2, src, g.ld32(0x6BF758u)});
    if (g.ld32(g.ld32(reader2)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader2);
        const uint32_t type = g.ld32(record + 4);
        const uint32_t data = record + 8;
        setReg(ctx, 2, 0x690000u);
        switch (type)
        {
        case 0:
            g.st32(obj + 0xE4, g.ld32(data) != 0 ? 1 : 0);
            break;
        case 1:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xD4, data, 0});
            break;
        case 2:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xDC, data, 0});
            break;
        case 3:
            call(rdram, ctx, runtime, 0x170C58u, {obj, g.ld32(data)});
            break;
        case 5:
        {
            const uint32_t old = g.ld32(obj + 0xEC);
            if (old != 0)
                call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, old});
            g.st32(obj + 0xEC, 0);
            const uint32_t mode = g.ld32(data);
            if (mode == 0)
                g.st32(obj + 0xEC, 0x6BF738u);
            else if (mode == 1)
                g.st32(obj + 0xEC, 0x6BF740u);
            else if (mode == 2)
                g.st32(obj + 0xEC, 0x6BF748u);
            const uint32_t ref = g.ld32(obj + 0xEC);
            if (ref != 0)
                call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, ref, 0, 0x8000});
            break;
        }
        default:
            break;
        }
        cursor = next(reader2);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00170690

// ===== 0x170940 FileStatics_170940 (was 00170940_FileStatics_170940.cpp) =====
// 0x170940 FileStatics_170940(initialize, priority): only for priority 0xFFFF: initialize != 0 clears the refs
// 0x6BF738, 0x6BF740, 0x6BF748, 0x6BF750 (ClearRef (0x1FEF98)) and sets the word 0x6BF758 = func_1FC9A8
// (0x1FC9A8)(0x6953B8); initialize == 0 destroys the refs in reverse order (DeletingDtor (0x1FEFB0)(ref, 2))
#include "ps2x_decomp.h"
namespace fn_00170940 {
PS2X_DECOMP(0x170940, FileStatics_170940, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) != 0xFFFFu)
        return ret(ctx, 0xFFFFu);
    if (reg64(ctx, 4) != 0)
    {
        for (const uint32_t ref : {0x6BF738u, 0x6BF740u, 0x6BF748u, 0x6BF750u})
            call(rdram, ctx, runtime, 0x1FEF98u, {ref});
        call(rdram, ctx, runtime, 0x1FC9A8u, {0x6953B8u});
        g.st32(0x6BF758u, reg(ctx, 2));
    }
    else
    {
        for (const uint32_t ref : {0x6BF750u, 0x6BF748u, 0x6BF740u, 0x6BF738u})
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    }
    retVoid(ctx);
}
} // namespace fn_00170940

// ===== 0x1709E8 InitIds_1709E8 (was 001709e8_InitIds_1709E8.cpp) =====
// 0x1709E8 InitIds_1709E8(): func_1FE690 (0x1FE690)(id, name, 0x695288) for the ids 0x6BF738, 0x6BF740, 0x6BF748 and
// 0x6BF750 with the names 0x695278, 0x695290, 0x6952A0 and 0x6952B0
#include "ps2x_decomp.h"
namespace fn_001709e8 {
PS2X_DECOMP(0x1709E8, InitIds_1709E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    static const uint32_t kIds[4][2] = {
        {0x6BF738u, 0x695278u}, {0x6BF740u, 0x695290u}, {0x6BF748u, 0x6952A0u}, {0x6BF750u, 0x6952B0u}};
    for (const auto &entry : kIds)
        call(rdram, ctx, runtime, 0x1FE690u, {entry[0], entry[1], 0x695288u});
    retVoid(ctx);
}
} // namespace fn_001709e8

// ===== 0x170A78 LoadAndQuery_170A78 (was 00170a78_LoadAndQuery_170A78.cpp) =====
// 0x170A78 LoadAndQuery_170A78(mode): mode 0 just returns 1. Otherwise a word on the stack is cleared, the table
// GetTable68EA90 (0x139120)(0) is taken, and when FindOrCreate_6B4144 (0x1F48D0)() gives a set that has the entry
// 0x6952C8 (func_1F4F58 (0x1F4F58)(set, 0x6952C8, 0)), Call1F5340Kind2 (0x1F4D48)(entry, table, &word) runs. Modes 1
// and 2 then return Global338974_17F600 (0x17F600)(), all others 1.
#include "ps2x_decomp.h"
namespace fn_00170a78 {
PS2X_DECOMP(0x170A78, LoadAndQuery_170A78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int64_t mode = static_cast<int64_t>(reg64(ctx, 4));
    const Frame frame(ctx, 0x60);
    if (mode == 0)
        return ret(ctx, 1u);
    const uint32_t word = frame.at(0);
    g.st32(word, 0);
    call(rdram, ctx, runtime, 0x139120u, {0});
    const uint64_t table = reg64(ctx, 2);
    call(rdram, ctx, runtime, 0x1F48D0u);
    if (const uint64_t set = reg64(ctx, 2); set != 0)
    {
        setReg64(ctx, 4, set);
        setReg(ctx, 5, 0x6952C8u);
        setReg(ctx, 6, 0);
        call(rdram, ctx, runtime, 0x1F4F58u);
        if (const uint64_t entry = reg64(ctx, 2); entry != 0)
        {
            setReg64(ctx, 4, entry);
            setReg64(ctx, 5, table);
            setReg(ctx, 6, word);
            call(rdram, ctx, runtime, 0x1F4D48u);
        }
    }
    if (mode == 1 || mode == 2)
    {
        call(rdram, ctx, runtime, 0x17F600u);
        return retVoid(ctx);
    }
    ret(ctx, 1u);
}
} // namespace fn_00170a78

// ===== 0x170B40 Destruct_170B40 (was 00170b40_Destruct_170B40.cpp) =====
// 0x170B40 Destruct_170B40(obj, flags): vtables 0x695328 (+0x3C) / 0x695348 (+0x34), deletes the mode object +0xD0
// (its virtual destructor: vtable +4, this-adjust +8, function +0xC, called with 3), unregisters the listener +0x38
// from +0xEC (if set), 0x6BF880, 0x6BF888, its refs +0xD4 / +0xDC and 0x6F8880 (ReleaseRef 0x1FEC30, func_1FEB08
// 0x1FEB08), deletes the refs (DeletingDtor_1FEFB0 0x1FEFB0 with 2) and ends with Destroy_13C210 (0x13C210)(obj,
// flags).
#include "ps2x_decomp.h"
namespace fn_00170b40 {
PS2X_DECOMP(0x170B40, Destruct_170B40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x60);
    const uint32_t listener = obj + 0x38;
    g.st32(obj + 0x3C, 0x695328u);
    g.st32(obj + 0x34, 0x695348u);
    setReg(ctx, 2, 0x695328u);
    setReg(ctx, 3, 0x695348u);
    if (const uint32_t mode = g.ld32(obj + 0xD0); mode != 0)
    {
        const uint32_t vtable = g.ld32(mode + 4);
        const int32_t adjust = static_cast<int16_t>(g.ld16(vtable + 8));
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, g.ld32(vtable + 0xC));
        setReg(ctx, 4, mode + adjust);
        setReg(ctx, 5, 3);
        setReg(ctx, 6, mode);
        call(rdram, ctx, runtime, g.ld32(vtable + 0xC));
        g.st32(obj + 0xD0, 0);
    }
    if (const uint32_t from = g.ld32(obj + 0xEC); from != 0)
        call(rdram, ctx, runtime, 0x1FEC30u, {listener, from});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6BF880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6BF888u});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, obj + 0xD4});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xD4});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, obj + 0xDC});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xDC});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xDC, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xD4, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_00170b40

// ===== 0x170C58 SetMode_170C58 (was 00170c58_SetMode_170C58.cpp) =====
// 0x170C58 SetMode_170C58(obj, mode): deletes the current mode object +0xD0 (its virtual destructor: vtable +4,
// this-adjust +8, function +0xC, called with 3) and makes the new one (func_2023C0 (0x2023C0)(size, 2), then its
// constructor with obj): 0 InitVtable695830 (0x171CD0, 8 bytes), 1 ClearFields_171DF8 (0x171DF8, 0x2C), 2
// ClearFields_171FD0 (0x171FD0, 0x30), 3 ClearFields_1720C8 (0x1720C8, 0x2C); other modes leave +0xD0 empty. v0 is the
// new object or what the game leaves.
#include "ps2x_decomp.h"
namespace fn_00170c58 {
PS2X_DECOMP(0x170C58, SetMode_170C58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int64_t mode = static_cast<int64_t>(reg64(ctx, 5)); // compared as the whole register
    const Frame frame(ctx, 0x30);
    if (const uint32_t old = g.ld32(obj + 0xD0); old != 0)
    {
        const uint32_t vtable = g.ld32(old + 4);
        const int32_t adjust = static_cast<int16_t>(g.ld16(vtable + 8));
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, g.ld32(vtable + 0xC));
        setReg(ctx, 4, old + adjust);
        setReg(ctx, 5, 3);
        setReg(ctx, 6, old);
        call(rdram, ctx, runtime, g.ld32(vtable + 0xC));
        g.st32(obj + 0xD0, 0);
    }
    uint32_t size, construct;
    switch (mode)
    {
    case 0: size = 8; construct = 0x171CD0u; break;
    case 1: size = 0x2C; construct = 0x171DF8u; break;
    case 2: size = 0x30; construct = 0x171FD0u; break;
    case 3: size = 0x2C; construct = 0x1720C8u; break;
    default:
        return ret(ctx, mode < 2 ? 1u : 3u);
    }
    const uint32_t made = call(rdram, ctx, runtime, 0x2023C0u, {size, 2});
    g.st32(obj + 0xD0, call(rdram, ctx, runtime, construct, {made, obj}));
    retVoid(ctx);
}
} // namespace fn_00170c58

// ===== 0x170D58 StaticConstructors_170D58 (was 00170d58_StaticConstructors_170D58.cpp) =====
// 0x170D58 StaticConstructors_170D58(): runs the static constructors of one source file: func_170940 (0x170940)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00170d58 {
PS2X_DECOMP(0x170D58, StaticConstructors_170D58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x170940u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00170d58

// ===== 0x170D78 StaticDestructors_170D78 (was 00170d78_StaticDestructors_170D78.cpp) =====
// 0x170D78 StaticDestructors_170D78(): runs the static destructors of one source file: func_170940 (0x170940)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00170d78 {
PS2X_DECOMP(0x170D78, StaticDestructors_170D78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x170940u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00170d78

// ===== 0x170D98 ReadRecords_170D98 (was 00170d98_ReadRecords_170D98.cpp) =====
// 0x170D98 ReadRecords_170D98(obj, src): func_171308 (0x171308)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF760)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x695430): type 0 copies the data word to obj+0x120, types 1-5 keep DuplicateString
// (0x206D58)(data, 0) in obj+0x12C + 4*(type-1) and count a non-empty copy (strlen (0x312AE0)) in obj+0x128. Each step
// moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_00170d98 {
PS2X_DECOMP(0x170D98, ReadRecords_170D98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x171308u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF760u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        if (type == 0)
            g.st32(obj + 0x120, g.ld32(record + 8));
        else if (type < 6)
        {
            const uint32_t copy = call(rdram, ctx, runtime, 0x206D58u, {record + 8, 0});
            g.st32(obj + 0x12C + (type - 1) * 4, copy);
            if (copy != 0 && call(rdram, ctx, runtime, 0x312AE0u, {copy}) != 0)
                g.st32(obj + 0x128, g.ld32(obj + 0x128) + 1);
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00170d98

// ===== 0x170EF0 ScanSlots12C (was 00170ef0_ScanSlots12C.cpp) =====
// 0x170EF0 ScanSlots12C(obj): looks through the 10 slot words at obj + 0x12C while obj->+0x128 is set,
// by mode obj->+0x120 (0: for the next used slot after obj->+0x124, else the first used one; 1: for the n-th used one
// with n from rand (0x316030) scaled by 2^-31), but keeps nothing (as the game does): returns what the walk leaves in
// v0 (10 for a later slot, the word of an earlier one, 0 / 40 when none, 1 for other modes)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00170ef0 {
PS2X_DECOMP(0x170EF0, ScanSlots12C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    auto slot = [&](int32_t i) { return g.ld32(obj + 0x12C + static_cast<uint32_t>(i) * 4); };
    const uint32_t on = g.ld32(obj + 0x128);
    if (on == 0)
    {
        ret(ctx, on);
        return;
    }
    const uint32_t mode = g.ld32(obj + 0x120);
    if (mode == 0)
    {
        int32_t i = static_cast<int32_t>(g.ld32(obj + 0x124)) + 1;
        while (i < 10 && slot(i) == 0)
            ++i;
        if (i != 10)
        {
            ret(ctx, 10);
            return;
        }
        const uint32_t first = slot(0);
        if (first != 0)
        {
            ret(ctx, first);
            return;
        }
        for (i = 1; i < 10; ++i)
        {
            const uint32_t w = slot(i);
            if (w != 0)
            {
                ret(ctx, w);
                return;
            }
        }
        ret(ctx, 0);
        return;
    }
    if (mode != 1)
    {
        ret(ctx, 1);
        return;
    }
    const int32_t r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u));
    const float f = FPU_MUL_S(FPU_CVT_S_W(static_cast<uint32_t>(r)), asFloat(0x30000000u));
    ctx->f[0] = f;
    int32_t left = cvtWS(f);
    const uint32_t first = slot(0);
    if (first != 0 && --left == 0)
    {
        ret(ctx, first);
        return;
    }
    for (int32_t i = 1;; ++i)
    {
        if (!(i < 10))
        {
            ret(ctx, static_cast<uint32_t>(i) << 2);
            return;
        }
        if (slot(i) == 0)
            continue;
        if (--left == 0)
        {
            ret(ctx, obj + static_cast<uint32_t>(i) * 4);
            return;
        }
    }
}
} // namespace fn_00170ef0

// ===== 0x171030 FileStatics_171030 (was 00171030_FileStatics_171030.cpp) =====
// 0x171030 FileStatics_171030(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF760 = func_1FC9A8 (0x1FC9A8)(0x6954D8) and the
// pool
// at 0x6BF768 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x6954D8, New1710F0_1710A8 (0x1710A8), 0x170));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00171030 {
PS2X_DECOMP(0x171030, FileStatics_171030, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF760u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6954D8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF768u, 0x6954D8u, 0x1710A8u, 0x170});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF768u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00171030

// ===== 0x1710A8 New1710F0_1710A8 (was 001710a8_New1710F0_1710A8.cpp) =====
// 0x1710A8 New1710F0_1710A8(owner): allocates 0x170 bytes (func_2023C0 (0x2023C0)(0x170, 2)),
// constructs it with func_1710F0 (0x1710F0)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_001710a8 {
PS2X_DECOMP(0x1710A8, New1710F0_1710A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x170, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x1710F0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_001710a8

// ===== 0x1710F0 Construct_1710F0 (was 001710f0_Construct_1710F0.cpp) =====
// 0x1710F0 Construct_1710F0(obj): base constructor Construct_1719C8 (0x1719C8)(obj), vtables +0x3C = 0x695448 and
// +0x34 = 0x695468, +0x120 = 1, +0x124 = -1, +0x128 = 0, then memset (0x3124F4) of 0x28 bytes at +0x12C and 0xC bytes
// at +0x158; returns obj
#include "ps2x_decomp.h"
namespace fn_001710f0 {
PS2X_DECOMP(0x1710F0, Construct_1710F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x1719C8u);
    g.st32(obj + 0x128, 0);
    g.st32(obj + 0x3C, 0x695448u);
    g.st32(obj + 0x120, 1);
    g.st32(obj + 0x124, 0xFFFFFFFFu);
    g.st32(obj + 0x34, 0x695468u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x12C, 0, 0x28});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x158, 0, 0xC});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_001710f0

// ===== 0x171168 Destruct_171168 (was 00171168_Destruct_171168.cpp) =====
// 0x171168 Destruct_171168(obj, flags): vtables +0x3C = 0x695448 and +0x34 = 0x695468; frees the ten buffers at
// +0x12C ... +0x150 that are set (func_2022E0 (0x2022E0)) and clears them; then the base func_171A28 (0x171A28)(obj,
// flags)
#include "ps2x_decomp.h"
namespace fn_00171168 {
PS2X_DECOMP(0x171168, Destruct_171168, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x695448u);
    g.st32(obj + 0x34, 0x695468u);
    for (uint32_t i = 0; i < 10; ++i)
    {
        const uint32_t slot = obj + 0x12C + i * 4;
        const uint32_t buffer = g.ld32(slot);
        if (buffer != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u, {buffer});
            g.st32(slot, 0);
        }
    }
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x171A28u);
    retVoid(ctx);
}
} // namespace fn_00171168

// ===== 0x1711F0 HandleMessage_1711F0 (was 001711f0_HandleMessage_1711F0.cpp) =====
// 0x1711F0 HandleMessage_1711F0(obj, msg): when msg->+0 is the word at 0x6BF740, obj->+0xD0 is set and p = msg->+4
// has +0x1C == 2, copies p's position (+4..+0xC) to obj + 0x158; always ends with func_170540 (0x170540)(obj, msg,
// ...)
#include "ps2x_decomp.h"
namespace fn_001711f0 {
PS2X_DECOMP(0x1711F0, HandleMessage_1711F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 3, g.ld32(0x6BF740u));
    setReg(ctx, 2, id);
    if (id == g.ld32(0x6BF740u))
    {
        setReg(ctx, 2, g.ld32(obj + 0xD0));
        if (g.ld32(obj + 0xD0) != 0)
        {
            const uint32_t p = g.ld32(msg + 4);
            setReg(ctx, 6, p);
            setReg(ctx, 2, 2);
            if (p != 0 && g.ld32(p + 0x1C) == 2)
            {
                ctx->f[0] = g.ldf(p + 4);
                g.st32(obj + 0x158, g.ld32(p + 4));
                ctx->f[1] = g.ldf(p + 8);
                g.st32(obj + 0x15C, g.ld32(p + 8));
                ctx->f[0] = g.ldf(p + 0xC);
                g.st32(obj + 0x160, g.ld32(p + 0xC));
            }
        }
    }
    call(rdram, ctx, runtime, 0x170540u);
    retVoid(ctx);
}
} // namespace fn_001711f0

// ===== 0x171258 UpdateThenScan_171258 (was 00171258_UpdateThenScan_171258.cpp) =====
// 0x171258 UpdateThenScan_171258(obj): func_171460 (0x171460)(obj); then when obj->+0xF0 is set,
// ScanSlots12C_170EF0 (0x170EF0)(obj) and returns what that returns; else returns 0
#include "ps2x_decomp.h"
namespace fn_00171258 {
PS2X_DECOMP(0x171258, UpdateThenScan_171258, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x171460u);
    const uint32_t on = g.ld32(obj + 0xF0);
    setReg(ctx, 2, on);
    if (on != 0)
        call(rdram, ctx, runtime, 0x170EF0u, {obj});
    retVoid(ctx);
}
} // namespace fn_00171258

// ===== 0x171290 UpdateThenScan_171290 (was 00171290_UpdateThenScan_171290.cpp) =====
// 0x171290 UpdateThenScan_171290(obj): func_1715E8 (0x1715E8)(obj); then when obj->+0xF8 is set,
// ScanSlots12C_170EF0 (0x170EF0)(obj) and returns what that returns; else returns 0
#include "ps2x_decomp.h"
namespace fn_00171290 {
PS2X_DECOMP(0x171290, UpdateThenScan_171290, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1715E8u);
    const uint32_t on = g.ld32(obj + 0xF8);
    setReg(ctx, 2, on);
    if (on != 0)
        call(rdram, ctx, runtime, 0x170EF0u, {obj});
    retVoid(ctx);
}
} // namespace fn_00171290

// ===== 0x1712C8 StaticConstructors_1712C8 (was 001712c8_StaticConstructors_1712C8.cpp) =====
// 0x1712C8 StaticConstructors_1712C8(): runs the static constructors of one source file: func_171030 (0x171030)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001712c8 {
PS2X_DECOMP(0x1712C8, StaticConstructors_1712C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x171030u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001712c8

// ===== 0x1712E8 StaticDestructors_1712E8 (was 001712e8_StaticDestructors_1712E8.cpp) =====
// 0x1712E8 StaticDestructors_1712E8(): runs the static destructors of one source file: func_171030 (0x171030)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001712e8 {
PS2X_DECOMP(0x1712E8, StaticDestructors_1712E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x171030u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001712e8

// ===== 0x171308 ReadRecords_171308 (was 00171308_ReadRecords_171308.cpp) =====
// 0x171308 ReadRecords_171308(obj, src): Call170690_171B48 (0x171B48)(obj, src), then opens the chunk reader at the
// stack (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF770)) and walks its records {size, type, data...}
// until a size of 0 (jump table 0x695540): types 0 / 1 Call1FEB08Then1FE690 (0x1FF380)(obj+0xF0 / +0xF8, data, 0),
// types 2 / 4 keep DuplicateString (0x206D58)(data, 0) in obj+0x100 / +0x108, types 3 / 5 / 6 keep "data word is
// set" in obj+0x104 / +0x10C / +0x110. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)
// (&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_00171308 {
PS2X_DECOMP(0x171308, ReadRecords_171308, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x171B48u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF770u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4), data = record + 8;
        setReg(ctx, 2, 0x690000u);
        switch (type)
        {
        case 0: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xF0, data, 0}); break;
        case 1: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xF8, data, 0}); break;
        case 2: g.st32(obj + 0x100, call(rdram, ctx, runtime, 0x206D58u, {data, 0})); break;
        case 3: g.st32(obj + 0x104, g.ld32(data) != 0 ? 1u : 0u); break;
        case 4: g.st32(obj + 0x108, call(rdram, ctx, runtime, 0x206D58u, {data, 0})); break;
        case 5: g.st32(obj + 0x10C, g.ld32(data) != 0 ? 1u : 0u); break;
        case 6: g.st32(obj + 0x110, g.ld32(data) != 0 ? 1u : 0u); break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00171308

// ===== 0x171460 Finish_171460 (was 00171460_Finish_171460.cpp) =====
// 0x171460 Finish_171460(obj, arg): runs when obj's flag check passes: with a flag id (+0x100) the group named by the
// word 0x3386C8 (FindOrCreate_6B4144 (0x1F48D0), FindOrAddByName (0x1F4F58)) must hold it (Call1F5340Kind1
// (0x1F4D20)(group, id, &value)) with the value +0x104; and when obj has a name (+0x108, not empty) HasName20
// (0x190E98)(the word 0x338B2C, name) must differ from +0x10C. Then it logs 0x695560 (VarArgsStub1691F0 (0x1691F0)(4, fmt,
// 0, ref ? ref+0x14 : 0)) for the ref obj+0xF0, releases that ref when live (NotifyAndRelease (0x1FF460)({ref,
// arg})) and, for a set +0x110 with a name, RemoveByName_190758 (0x190758)(the word 0x338B2C, name) and logs 0x695590.
#include "ps2x_decomp.h"
namespace fn_00171460 {
PS2X_DECOMP(0x171460, Finish_171460, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint32_t flagId = g.ld32(obj + 0x100);
    if (flagId != 0)
    {
        const uint32_t groupName = g.ld32(0x3386C8u);
        bool held = false;
        const uint32_t root = call(rdram, ctx, runtime, 0x1F48D0u);
        if (root != 0)
        {
            const uint32_t group = call(rdram, ctx, runtime, 0x1F4F58u, {root, groupName, 0});
            if (group != 0)
            {
                call(rdram, ctx, runtime, 0x1F4D20u, {group, flagId, frame.at(0x10)});
                held = reg64(ctx, 2) != 0;
            }
        }
        if (!held || g.ld32(frame.at(0x10)) != g.ld32(obj + 0x104))
            return ret(ctx, 0u);
    }
    const uint32_t name = g.ld32(obj + 0x108);
    if (name != 0 && g.ld8(name) != 0)
    {
        call(rdram, ctx, runtime, 0x190E98u, {g.ld32(0x338B2Cu), name});
        if (reg64(ctx, 2) == sx(g.ld32(obj + 0x10C)))
            return ret(ctx, 0x690000u);
    }
    const uint32_t logged = g.ld32(obj + 0xF0);
    call(rdram, ctx, runtime, 0x1691F0u, {4, 0x695560u, 0, logged != 0 ? g.ld32(logged + 0x14) : 0});
    const uint32_t ref = g.ld32(obj + 0xF0);
    uint32_t last;
    if (ref == g.ld32(0x701A70u))
        last = 0x700000u;
    else if (g.ld32(ref) == 0)
        last = 0;
    else
    {
        const uint32_t box = frame.at(0);
        g.st32(box, ref);
        g.st32(box + 4, value);
        last = call(rdram, ctx, runtime, 0x1FF460u, {box});
    }
    const uint32_t name2 = g.ld32(obj + 0x108);
    if (name2 == 0)
        return ret(ctx, last);
    if (g.ld8(name2) == 0)
        return ret(ctx, 0u);
    if (g.ld32(obj + 0x110) == 0)
        return ret(ctx, 0x340000u);
    call(rdram, ctx, runtime, 0x190758u, {g.ld32(0x338B2Cu), name2});
    call(rdram, ctx, runtime, 0x1691F0u, {5, 0x695590u, 0, g.ld32(obj + 0x108)});
    retVoid(ctx);
}
} // namespace fn_00171460

// ===== 0x1715E8 Finish_1715E8 (was 001715e8_Finish_1715E8.cpp) =====
// 0x1715E8 Finish_1715E8(obj, arg): runs when obj's flag check passes: with a flag id (+0x100) the group named by the
// word 0x3386C8 (FindOrCreate_6B4144 (0x1F48D0), FindOrAddByName (0x1F4F58)) must hold it (Call1F5340Kind1
// (0x1F4D20)(group, id, &value)) with the value +0x104; and when obj has a name (+0x108, not empty) HasName20
// (0x190E98)(the word 0x338B2C, name) must differ from +0x10C. Then it logs 0x6955C0 (VarArgsStub1691F0 (0x1691F0)(4, fmt,
// 0, ref ? ref+0x14 : 0)) for the ref obj+0xF8, releases that ref when live (NotifyAndRelease (0x1FF460)({ref,
// arg})) and, for a set +0x110 with a name, RemoveByName_190758 (0x190758)(the word 0x338B2C, name) and logs 0x695590.
#include "ps2x_decomp.h"
namespace fn_001715e8 {
PS2X_DECOMP(0x1715E8, Finish_1715E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint32_t flagId = g.ld32(obj + 0x100);
    if (flagId != 0)
    {
        const uint32_t groupName = g.ld32(0x3386C8u);
        bool held = false;
        const uint32_t root = call(rdram, ctx, runtime, 0x1F48D0u);
        if (root != 0)
        {
            const uint32_t group = call(rdram, ctx, runtime, 0x1F4F58u, {root, groupName, 0});
            if (group != 0)
            {
                call(rdram, ctx, runtime, 0x1F4D20u, {group, flagId, frame.at(0x10)});
                held = reg64(ctx, 2) != 0;
            }
        }
        if (!held || g.ld32(frame.at(0x10)) != g.ld32(obj + 0x104))
            return ret(ctx, 0u);
    }
    const uint32_t name = g.ld32(obj + 0x108);
    if (name != 0 && g.ld8(name) != 0)
    {
        call(rdram, ctx, runtime, 0x190E98u, {g.ld32(0x338B2Cu), name});
        if (reg64(ctx, 2) == sx(g.ld32(obj + 0x10C)))
            return ret(ctx, 0x690000u);
    }
    const uint32_t logged = g.ld32(obj + 0xF8);
    call(rdram, ctx, runtime, 0x1691F0u, {4, 0x6955C0u, 0, logged != 0 ? g.ld32(logged + 0x14) : 0});
    const uint32_t ref = g.ld32(obj + 0xF8);
    uint32_t last;
    if (ref == g.ld32(0x701A70u))
        last = 0x700000u;
    else if (g.ld32(ref) == 0)
        last = 0;
    else
    {
        const uint32_t box = frame.at(0);
        g.st32(box, ref);
        g.st32(box + 4, value);
        last = call(rdram, ctx, runtime, 0x1FF460u, {box});
    }
    const uint32_t name2 = g.ld32(obj + 0x108);
    if (name2 == 0)
        return ret(ctx, last);
    if (g.ld8(name2) == 0)
        return ret(ctx, 0u);
    if (g.ld32(obj + 0x110) == 0)
        return ret(ctx, 0x340000u);
    call(rdram, ctx, runtime, 0x190758u, {g.ld32(0x338B2Cu), name2});
    call(rdram, ctx, runtime, 0x1691F0u, {5, 0x695590u, 0, g.ld32(obj + 0x108)});
    retVoid(ctx);
}
} // namespace fn_001715e8

// ===== 0x171770 InView_171770 (was 00171770_InView_171770.cpp) =====
// 0x171770 InView_171770(obj, a1): copies the 0x60-byte matrix template 0x6955F0 to the stack, lets ModuleHookC
// (0x24EBE8)(&box, a1, 2, obj+0x90) turn it into six planes {n.x, n.y, n.z, d} and the box obj+0x90 into two corner
// points at sp+0x60, then tests both points against each plane (n . p + d <= 0 counts as inside). v0 = 0 when both
// points are outside one plane, else 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float compares follow host IEEE rules (NaN, Inf, denormals), as PS2Recomp's c.cond.s does; the
// real EE FPU has no NaN/Inf/denormals, so odd inputs can compare differently (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00171770 {
PS2X_DECOMP(0x171770, InView_171770, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x90);
    const uint32_t planes = frame.at(0), points = frame.at(0x60);
    constexpr uint32_t kTemplate = 0x6955F0u;
    for (uint32_t k = 0; k < 0x60; k += 8)
        g.stu64(planes + k, g.ldu64(kTemplate + k));
    for (int r = 0; r < 4; ++r) // the last copied doublewords are still in t0-t3
        setReg64(ctx, 8 + r, g.ldu64(kTemplate + 0x40 + r * 8));
    setReg(ctx, 4, points);
    setReg(ctx, 6, 2);
    setReg(ctx, 7, obj + 0x90);
    call(rdram, ctx, runtime, 0x24EBE8u);
    // the game keeps the two points in f13 f12 f11 / f10 f9 f8, the plane in f4 f5 f3 f6 and 0 in f7
    float *f = ctx->f;
    f[13] = g.ldf(points);
    f[12] = g.ldf(points + 4);
    f[11] = g.ldf(points + 8);
    f[7] = 0.0f;
    f[10] = g.ldf(points + 0xC);
    f[9] = g.ldf(points + 0x10);
    f[8] = g.ldf(points + 0x14);
    for (uint32_t i = 0; i < 6; ++i)
    {
        const uint32_t plane = planes + i * 0x10;
        f[4] = g.ldf(plane);
        f[5] = g.ldf(plane + 4);
        f[3] = g.ldf(plane + 8);
        f[6] = g.ldf(plane + 0xC);
        f[0] = mul_s(f[13], f[4]);
        f[2] = mul_s(f[12], f[5]);
        f[1] = mul_s(f[11], f[3]);
        f[0] = add_s(add_s(add_s(f[0], f[2]), f[1]), f[6]);
        const bool firstInside = setCC(ctx, le_s(f[0], f[7]));
        f[0] = mul_s(f[10], f[4]);
        f[1] = mul_s(f[9], f[5]);
        f[2] = mul_s(f[8], f[3]);
        f[0] = add_s(add_s(add_s(f[0], f[1]), f[2]), f[6]);
        const bool secondInside = setCC(ctx, le_s(f[0], f[7]));
        if (!firstInside && !secondInside)
            return ret(ctx, 0u);
    }
    ret(ctx, 1u);
}
} // namespace fn_00171770

// ===== 0x1718E8 FileStatics_1718E8 (was 001718e8_FileStatics_1718E8.cpp) =====
// 0x1718E8 FileStatics_1718E8(initialize, priority): the file's static setup and teardown, only for priority 0xFFFF.
// Setup: the word 0x6BF770 = func_1FC9A8 (0x1FC9A8)(0x695770), func_1FE1A8 (0x1FE1A8)(0x6BF778, 0x695770, 0x171978,
// 0x120), the word 0x6BF77C = func_1FC9A8(0x695780). Teardown: func_1FD730 (0x1FD730)(0x6BF778, 2).
#include "ps2x_decomp.h"
namespace fn_001718e8 {
PS2X_DECOMP(0x1718E8, FileStatics_1718E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t initialize = reg64(ctx, 4), priority = reg64(ctx, 5);
    setReg(ctx, 2, 0xFFFF);
    if (priority != 0xFFFF)
    {
        retVoid(ctx);
        return;
    }
    if (initialize == 0)
    {
        call(rdram, ctx, runtime, 0x1FD730u, {0x6BF778u, 2});
        retVoid(ctx);
        return;
    }
    g.st32(0x6BF770u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x695770u}));
    call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF778u, 0x695770u, 0x171978u, 0x120});
    g.st32(0x6BF77Cu, call(rdram, ctx, runtime, 0x1FC9A8u, {0x695780u}));
    retVoid(ctx);
}
} // namespace fn_001718e8

// ===== 0x171978 Create_171978 (was 00171978_Create_171978.cpp) =====
// 0x171978 Create_171978(arg): factory: allocates 0x120 bytes (0x2023C0(0x120, 2)), builds the object in them
// (Construct_1719C8(obj, arg)) and returns its interface at obj+0x4, or 0 when there was no memory.
#include "ps2x_decomp.h"
namespace fn_00171978 {
PS2X_DECOMP(0x171978, Create_171978, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t argReg = reg64(ctx, 4);
    setReg(ctx, 5, 2u);
    setReg64(ctx, 16, argReg);
    setReg(ctx, 4, 0x120u);
    call(rdram, ctx, runtime, 0x2023C0u, {}); // allocate 0x120 bytes from pool 2
    setReg64(ctx, 5, argReg);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1719C8u, {}); // Construct_1719C8(obj, arg)
    const uint64_t obj = reg64(ctx, 2);
    const uint64_t face = obj == 0 ? 0u : sext(static_cast<uint32_t>(obj) + 0x4u);
    setReg64(ctx, 3, face);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    setReg64(ctx, 2, face);
    retVoid(ctx);
}
} // namespace fn_00171978

// ===== 0x1719C8 Construct_1719C8 (was 001719c8_Construct_1719C8.cpp) =====
// 0x1719C8 Construct_1719C8(obj): a constructor: the base constructor func_171AD8 (0x171AD8)(obj),
// vtables +0x3C = 0x695650 and +0x34 = 0x695670, the members at +0xF0, +0xF8 set up (func_1FEF98 (0x1FEF98)); +0x100,
// +0x108, +0x10C, +0x110 = 0; returns obj
#include "ps2x_decomp.h"
namespace fn_001719c8 {
PS2X_DECOMP(0x1719C8, Construct_1719C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x171AD8u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x695650u);
    g.st32(o + 0x34, 0x695670u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xF0});
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xF8});
    g.st32(o + 0x100, 0);
    g.st32(o + 0x108, 0);
    g.st32(o + 0x10C, 0);
    g.st32(o + 0x110, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001719c8

// ===== 0x171A28 Destruct_171A28 (was 00171a28_Destruct_171A28.cpp) =====
// 0x171A28 Destruct_171A28(obj, flags): vtables +0x3C = 0x695650 and +0x34 = 0x695670; frees the buffers +0x100 and
// +0x108 (OperatorDelete (0x2022E0)); func_1FEB08 (0x1FEB08) on the members +0xF0 and +0xF8 and destroys them
// (DeletingDtor (0x1FEFB0)(m, 2), +0xF8 first); then the base SetVtables_171B18 (0x171B18)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_00171a28 {
PS2X_DECOMP(0x171A28, Destruct_171A28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x695650u);
    const uint32_t first = g.ld32(obj + 0x100);
    g.st32(obj + 0x34, 0x695670u);
    call(rdram, ctx, runtime, 0x2022E0u, {first});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x108)});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xF0});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xF8});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xF8, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xF0, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x171B18u);
    retVoid(ctx);
}
} // namespace fn_00171a28

// ===== 0x171AD8 ConstructWithVtables_171AD8 (was 00171ad8_ConstructWithVtables_171AD8.cpp) =====
// 0x171AD8 ConstructWithVtables_171AD8(obj): func_170410 (0x170410)(obj) (the base class), then obj->+0x3C =
// 0x6956E0 and obj->+0x34 = 0x695700 (its two vtables); returns obj
#include "ps2x_decomp.h"
namespace fn_00171ad8 {
PS2X_DECOMP(0x171AD8, ConstructWithVtables_171AD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x170410u);
    setReg(ctx, 3, 0x6956E0u);
    setReg(ctx, 4, 0x695700u);
    g.st32(static_cast<uint32_t>(obj) + 0x3C, 0x6956E0u);
    g.st32(static_cast<uint32_t>(obj) + 0x34, 0x695700u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00171ad8

// ===== 0x171B18 SetVtables_171B18 (was 00171b18_SetVtables_171B18.cpp) =====
// 0x171B18 SetVtables_171B18(obj, ...): part of a destructor: vtables +0x3C = 0x6956E0 and +0x34 = 0x695700,
// then hands over to func_170B40 (0x170B40) with the same arguments
#include "ps2x_decomp.h"
namespace fn_00171b18 {
PS2X_DECOMP(0x171B18, SetVtables_171B18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x3C, 0x6956E0u);
    g.st32(obj + 0x34, 0x695700u);
    setReg(ctx, 2, 0x6956E0u);
    setReg(ctx, 3, 0x695700u);
    call(rdram, ctx, runtime, 0x170B40u);
    retVoid(ctx);
}
} // namespace fn_00171b18

// ===== 0x171B48 Call170690_171B48 (was 00171b48_Call170690_171B48.cpp) =====
// 0x171B48 Call170690_171B48(a0, a1, a2, a3): func_170690 (0x170690) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_00171b48 {
PS2X_DECOMP(0x171B48, Call170690_171B48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x170690u);
    retVoid(ctx);
}
} // namespace fn_00171b48

// ===== 0x171B68 IsNearOrigin_171B68 (was 00171b68_IsNearOrigin_171B68.cpp) =====
// 0x171B68 IsNearOrigin_171B68(obj, point): the same test as IsNearOrigin_1725C8 (0x1725C8): point transformed by
// obj's matrix +0x90 (ModuleHookC (0x24EBE8)(&out, point, 1, obj + 0x90)); 1 when x, y, z are all strictly
// between -0.5 and 0.5
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00171b68 {
PS2X_DECOMP(0x171B68, IsNearOrigin_171B68, ps2x_decomp::Calls)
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
            setReg(ctx, 2, above ? 1u : 0u);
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
} // namespace fn_00171b68

// ===== 0x171C10 DoNothing_171C10 (was 00171c10_DoNothing_171C10.cpp) =====
// 0x171C10 DoNothing_171C10(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00171c10 {
PS2X_DECOMP(0x171C10, DoNothing_171C10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00171c10

// ===== 0x171C18 StaticConstructors_171C18 (was 00171c18_StaticConstructors_171C18.cpp) =====
// 0x171C18 StaticConstructors_171C18(): runs the static constructors of one source file: func_1718E8 (0x1718E8)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00171c18 {
PS2X_DECOMP(0x171C18, StaticConstructors_171C18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1718E8u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00171c18

// ===== 0x171C38 StaticDestructors_171C38 (was 00171c38_StaticDestructors_171C38.cpp) =====
// 0x171C38 StaticDestructors_171C38(): runs the static destructors of one source file: func_1718E8 (0x1718E8)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00171c38 {
PS2X_DECOMP(0x171C38, StaticDestructors_171C38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1718E8u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00171c38

// ===== 0x171C58 SetVtableAndCall_171C58 (was 00171c58_SetVtableAndCall_171C58.cpp) =====
// 0x171C58 SetVtableAndCall_171C58(obj, ...): obj->+0x4 (its vtable) = 0x695800, then func_171CE8 (0x171CE8)
// with the same arguments (a destructor handing over to its base class); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00171c58 {
PS2X_DECOMP(0x171C58, SetVtableAndCall_171C58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 3, obj);
    setReg(ctx, 2, 0x695800u);
    g.st32(static_cast<uint32_t>(obj) + 4, 0x695800u);
    call(rdram, ctx, runtime, 0x171CE8u);
    retVoid(ctx);
}
} // namespace fn_00171c58

// ===== 0x171C80 SetVtableAndCall_171C80 (was 00171c80_SetVtableAndCall_171C80.cpp) =====
// 0x171C80 SetVtableAndCall_171C80(obj, ...): obj->+0x4 (its vtable) = 0x695800, then func_171CE8 (0x171CE8)
// with the same arguments (a destructor handing over to its base class); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00171c80 {
PS2X_DECOMP(0x171C80, SetVtableAndCall_171C80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 3, obj);
    setReg(ctx, 2, 0x695800u);
    g.st32(static_cast<uint32_t>(obj) + 4, 0x695800u);
    call(rdram, ctx, runtime, 0x171CE8u);
    retVoid(ctx);
}
} // namespace fn_00171c80

// ===== 0x171CA8 SetVtableAndCall_171CA8 (was 00171ca8_SetVtableAndCall_171CA8.cpp) =====
// 0x171CA8 SetVtableAndCall_171CA8(obj, ...): obj->+0x4 (its vtable) = 0x6957A0, then func_171CE8 (0x171CE8)
// with the same arguments (a destructor handing over to its base class); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00171ca8 {
PS2X_DECOMP(0x171CA8, SetVtableAndCall_171CA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 3, obj);
    setReg(ctx, 2, 0x6957A0u);
    g.st32(static_cast<uint32_t>(obj) + 4, 0x6957A0u);
    call(rdram, ctx, runtime, 0x171CE8u);
    retVoid(ctx);
}
} // namespace fn_00171ca8

// ===== 0x171CD0 InitVtable695830 (was 00171cd0_InitVtable695830.cpp) =====
// 0x171CD0 InitVtable695830(obj, value): obj+0 = value, obj+4 = 0x695830 (a table of methods); returns obj.
#include "ps2x_decomp.h"
namespace fn_00171cd0 {
PS2X_DECOMP(0x171CD0, InitVtable695830, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj, value);
    g.st32(obj + 4, 0x695830u);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00171cd0

// ===== 0x171CE8 Delete_171CE8 (was 00171ce8_Delete_171CE8.cpp) =====
// 0x171CE8 Delete_171CE8(obj, flags): a destructor: sets the vtable at +0x4 to 0x695830; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_00171ce8 {
PS2X_DECOMP(0x171CE8, Delete_171CE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t flags = reg64(ctx, 5);
    g.st32(arg(ctx, 0) + 0x4, 0x695830u);
    setReg(ctx, 2, 0x695830u);
    setReg(ctx, 5, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_00171ce8

// ===== 0x171D18 CallIfSet_171D18 (was 00171d18_CallIfSet_171D18.cpp) =====
// 0x171D18 CallIfSet_171D18(obj, x, on): when on is set, calls obj's virtual method at vtable (+4) +0x18 with
// (x, on)
#include "ps2x_decomp.h"
namespace fn_00171d18 {
PS2X_DECOMP(0x171D18, CallIfSet_171D18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 7, obj);
    if (reg64(ctx, 6) != 0)
    {
        const uint32_t o = static_cast<uint32_t>(obj);
        const uint32_t vtable = g.ld32(o + 4);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x18));
        const uint32_t method = g.ld32(vtable + 0x1C);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        setReg(ctx, 4, o + delta);
        call(rdram, ctx, runtime, method);
    }
    retVoid(ctx);
}
} // namespace fn_00171d18

// ===== 0x171D48 Call171D88_171D48 (was 00171d48_Call171D88_171D48.cpp) =====
// 0x171D48 Call171D88_171D48(a0, a1, a2, a3): func_171D88 (0x171D88) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_00171d48 {
PS2X_DECOMP(0x171D48, Call171D88_171D48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x171D88u);
    retVoid(ctx);
}
} // namespace fn_00171d48

// ===== 0x171D68 Call171DC0_171D68 (was 00171d68_Call171DC0_171D68.cpp) =====
// 0x171D68 Call171DC0_171D68(a0, a1, a2, a3): func_171DC0 (0x171DC0) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_00171d68 {
PS2X_DECOMP(0x171D68, Call171DC0_171D68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x171DC0u);
    retVoid(ctx);
}
} // namespace fn_00171d68

// ===== 0x171D88 CallOwnerVirtual58_171D88 (was 00171d88_CallOwnerVirtual58_171D88.cpp) =====
// 0x171D88 CallOwnerVirtual58_171D88(handle): owner = handle->+0; when owner->+0xE4 is set, the virtual
// call at slot +0x58 of owner's vtable (owner->+0x34) on owner; returns what that returns (v0 = 0 when +0xE4 is 0)
#include "ps2x_decomp.h"
namespace fn_00171d88 {
PS2X_DECOMP(0x171D88, CallOwnerVirtual58_171D88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = g.ld32(arg(ctx, 0));
    setReg(ctx, 6, owner);
    const uint32_t on = g.ld32(owner + 0xE4);
    setReg(ctx, 2, on);
    if (on != 0)
    {
        const uint32_t vtable = g.ld32(owner + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58));
        const uint32_t method = g.ld32(vtable + 0x5C);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        setReg(ctx, 4, owner + static_cast<uint32_t>(delta));
        call(rdram, ctx, runtime, method);
    }
    retVoid(ctx);
}
} // namespace fn_00171d88

// ===== 0x171DC0 CallOwnerVirtual60_171DC0 (was 00171dc0_CallOwnerVirtual60_171DC0.cpp) =====
// 0x171DC0 CallOwnerVirtual60_171DC0(handle): owner = handle->+0; when owner->+0xE4 is set, the virtual
// call at slot +0x60 of owner's vtable (owner->+0x34) on owner; returns what that returns (v0 = 0 when +0xE4 is 0)
#include "ps2x_decomp.h"
namespace fn_00171dc0 {
PS2X_DECOMP(0x171DC0, CallOwnerVirtual60_171DC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = g.ld32(arg(ctx, 0));
    setReg(ctx, 6, owner);
    const uint32_t on = g.ld32(owner + 0xE4);
    setReg(ctx, 2, on);
    if (on != 0)
    {
        const uint32_t vtable = g.ld32(owner + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x60));
        const uint32_t method = g.ld32(vtable + 0x64);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        setReg(ctx, 4, owner + static_cast<uint32_t>(delta));
        call(rdram, ctx, runtime, method);
    }
    retVoid(ctx);
}
} // namespace fn_00171dc0

// ===== 0x171DF8 ClearFields_171DF8 (was 00171df8_ClearFields_171DF8.cpp) =====
// 0x171DF8 ClearFields_171DF8(obj, value): *obj = value, then obj->+0x28 = 0, then obj->+4 = 0x695800, then memset
// (0x3124F4)(obj + 8, 0, 32), then returns obj (64-bit)
#include "ps2x_decomp.h"
namespace fn_00171df8 {
PS2X_DECOMP(0x171DF8, ClearFields_171DF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    g.st32(obj, value);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 4, 0x695800u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 8, 0, 32u});
    setReg64(ctx, 2, objWhole); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00171df8

// ===== 0x171E40 SetMember_171E40 (was 00171e40_SetMember_171E40.cpp) =====
// 0x171E40 SetMember_171E40(obj, x, on): looks for x in obj's array (+0x8, count at +0x28); when on and x is missing, obj's
// virtual method at vtable +0x4 slot 0x18 (int16 delta at +0x18, method at +0x1C) adds it; when off and x is
// there, the method at slot 0x20 (delta +0x20, method +0x24) removes it. Both get (obj + delta, x, on, obj, found).
#include "ps2x_decomp.h"
namespace fn_00171e40 {
PS2X_DECOMP(0x171E40, SetMember_171E40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), x = reg64(ctx, 5), on = reg64(ctx, 6);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    bool found = false;
    uint32_t i = 0;
    uint64_t v0 = sext(g.ld32(obj + 0x28));
    if (v0 != 0)
    {
        v0 = sext(g.ld32(obj + 8));
        found = v0 == x;
        while (!found)
        {
            ++i;
            const bool more = i < sext(g.ld32(obj + 0x28));
            v0 = sext(i << 2);
            if (!more)
                break;
            v0 = sext(obj + (i << 2));
            found = sext(g.ld32(obj + 8 + (i << 2))) == x;
        }
    }
    setReg64(ctx, 7, objWhole);
    setReg(ctx, 8, found ? 1u : 0u);
    setReg64(ctx, 2, v0);
    setReg(ctx, 4, i);
    if (found == (on != 0))
        return retVoid(ctx);
    const uint32_t slot = found ? 0x20u : 0x18u;
    const uint32_t vtable = g.ld32(obj + 4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
    const uint32_t method = g.ld32(vtable + slot + 4);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    setReg(ctx, 4, obj + delta);
    call(rdram, ctx, runtime, method);
    retVoid(ctx);
}
} // namespace fn_00171e40

// ===== 0x171EE8 AddChild_171EE8 (was 00171ee8_AddChild_171EE8.cpp) =====
// 0x171EE8 AddChild_171EE8(obj, child): when obj holds fewer than 8 (the count at +0x28), a non-null child
// goes into the next of the slots at +8 and is counted; then, when the owner obj->+0 has its +0xE4 set, the owner's
// virtual method at vtable +0x58 is called
#include "ps2x_decomp.h"
namespace fn_00171ee8 {
PS2X_DECOMP(0x171EE8, AddChild_171EE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), child = arg(ctx, 1);
    const uint32_t n = g.ld32(obj + 0x28);
    setReg(ctx, 3, n);
    setReg(ctx, 2, n < 8);
    if (n < 8 && child != 0)
    {
        g.st32(obj + 8 + 4 * n, child);
        g.st32(obj + 0x28, n + 1);
        setReg(ctx, 2, obj + 4 * n);
        setReg(ctx, 3, n + 1);
    }
    const uint32_t owner = g.ld32(obj);
    setReg(ctx, 6, owner);
    setReg(ctx, 2, g.ld32(owner + 0xE4));
    if (g.ld32(owner + 0xE4) != 0)
    {
        const uint32_t vtable = g.ld32(owner + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58));
        const uint32_t method = g.ld32(vtable + 0x5C);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {owner + delta});
    }
    retVoid(ctx);
}
} // namespace fn_00171ee8

// ===== 0x171F50 RemoveFromList8 (was 00171f50_RemoveFromList8.cpp) =====
// 0x171F50 RemoveFromList8(obj, value): removes the first word equal to value (whole register compared; not 0) from
// the list of obj+0x28 words at obj+8: the last word is moved into its place, value goes to the last place and the
// count goes down by one. Returns that last address, 0 if not found (v0 left as it was for an empty list or value 0).
#include "ps2x_decomp.h"
namespace fn_00171f50 {
PS2X_DECOMP(0x171F50, RemoveFromList8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), arr = obj + 8;
    if (g.ld32(obj + 0x28) == 0 || reg64(ctx, 5) == 0)
        return retVoid(ctx);
    for (uint64_t i = 0;;)
    {
        const uint32_t at = arr + static_cast<uint32_t>(i) * 4;
        if (sext(g.ld32(at)) == reg64(ctx, 5))
        {
            g.st32(at, g.ld32(arr + ((g.ld32(obj + 0x28) - 1) << 2)));
            const uint32_t last = arr + ((g.ld32(obj + 0x28) - 1) << 2);
            g.st32(last, arg(ctx, 1));
            g.st32(obj + 0x28, g.ld32(obj + 0x28) - 1);
            return ret(ctx, last);
        }
        ++i;
        if (!(i < sext(g.ld32(obj + 0x28)))) // the count is re-read each time, compared as a 64-bit register
            return ret(ctx, 0);
    }
}
} // namespace fn_00171f50

// ===== 0x171FD0 ClearFields_171FD0 (was 00171fd0_ClearFields_171FD0.cpp) =====
// 0x171FD0 ClearFields_171FD0(obj, value): *obj = value, then obj->+0x28 = 0, then obj->+4 = 0x695800, then memset
// (0x3124F4)(obj + 8, 0, 32), then obj->+0x2C = 0, then obj->+4 = 0x6957D0, then returns obj (64-bit)
#include "ps2x_decomp.h"
namespace fn_00171fd0 {
PS2X_DECOMP(0x171FD0, ClearFields_171FD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    g.st32(obj, value);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 4, 0x695800u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 8, 0, 32u});
    g.st32(obj + 0x2C, 0);
    g.st32(obj + 4, 0x6957D0u);
    setReg64(ctx, 2, objWhole); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00171fd0

// ===== 0x172028 AddPending_172028 (was 00172028_AddPending_172028.cpp) =====
// 0x172028 AddPending_172028(obj, x): once only (obj->+0x2C) and only while the owner obj->+0 has +0xE4 set: x
// (when not 0) goes into the 8-slot array obj->+0x8 (count at +0x28) while there is room, the owner's virtual method
// at vtable +0x34 slot 0x58 (int16 delta at +0x58, method at +0x5C) runs, +0x2C = 1; returns 1
#include "ps2x_decomp.h"
namespace fn_00172028 {
PS2X_DECOMP(0x172028, AddPending_172028, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    if (const uint32_t done = g.ld32(obj + 0x2C); done != 0)
        return ret(ctx, done);
    const uint32_t owner = g.ld32(obj);
    if (g.ld32(owner + 0xE4) == 0)
        return ret(ctx, owner);
    const uint32_t count = g.ld32(obj + 0x28);
    if (count < 8 && x != 0)
    {
        g.st32(obj + 8 + (count << 2), static_cast<uint32_t>(x));
        g.st32(obj + 0x28, g.ld32(obj + 0x28) + 1);
    }
    const uint32_t current = g.ld32(obj);
    setReg(ctx, 6, current);
    if (g.ld32(current + 0xE4) != 0)
    {
        const uint32_t vtable = g.ld32(current + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58));
        const uint32_t method = g.ld32(vtable + 0x5C);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        setReg(ctx, 4, current + delta);
        call(rdram, ctx, runtime, method);
    }
    g.st32(obj + 0x2C, 1);
    ret(ctx, 1);
}
} // namespace fn_00172028

// ===== 0x1720C0 DoNothing_1720C0 (was 001720c0_DoNothing_1720C0.cpp) =====
// 0x1720C0 DoNothing_1720C0(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_001720c0 {
PS2X_DECOMP(0x1720C0, DoNothing_1720C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001720c0

// ===== 0x1720C8 ClearFields_1720C8 (was 001720c8_ClearFields_1720C8.cpp) =====
// 0x1720C8 ClearFields_1720C8(obj, value): *obj = value, then obj->+0x28 = 0, then obj->+4 = 0x6957A0, then memset
// (0x3124F4)(obj + 8, 0, 32), then returns obj (64-bit)
#include "ps2x_decomp.h"
namespace fn_001720c8 {
PS2X_DECOMP(0x1720C8, ClearFields_1720C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    g.st32(obj, value);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 4, 0x6957A0u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 8, 0, 32u});
    setReg64(ctx, 2, objWhole); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_001720c8

// ===== 0x172110 SetMember_172110 (was 00172110_SetMember_172110.cpp) =====
// 0x172110 SetMember_172110(obj, x, on): looks for x in obj's array (+0x8, count at +0x28); when on and x is missing, obj's
// virtual method at vtable +0x4 slot 0x18 (int16 delta at +0x18, method at +0x1C) adds it; when off and x is
// there, the method at slot 0x20 (delta +0x20, method +0x24) removes it. Both get (obj + delta, x, on, obj, found).
#include "ps2x_decomp.h"
namespace fn_00172110 {
PS2X_DECOMP(0x172110, SetMember_172110, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), x = reg64(ctx, 5), on = reg64(ctx, 6);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    bool found = false;
    uint32_t i = 0;
    uint64_t v0 = sext(g.ld32(obj + 0x28));
    if (v0 != 0)
    {
        v0 = sext(g.ld32(obj + 8));
        found = v0 == x;
        while (!found)
        {
            ++i;
            const bool more = i < sext(g.ld32(obj + 0x28));
            v0 = sext(i << 2);
            if (!more)
                break;
            v0 = sext(obj + (i << 2));
            found = sext(g.ld32(obj + 8 + (i << 2))) == x;
        }
    }
    setReg64(ctx, 7, objWhole);
    setReg(ctx, 8, found ? 1u : 0u);
    setReg64(ctx, 2, v0);
    setReg(ctx, 4, i);
    if (found == (on != 0))
        return retVoid(ctx);
    const uint32_t slot = found ? 0x20u : 0x18u;
    const uint32_t vtable = g.ld32(obj + 4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
    const uint32_t method = g.ld32(vtable + slot + 4);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    setReg(ctx, 4, obj + delta);
    call(rdram, ctx, runtime, method);
    retVoid(ctx);
}
} // namespace fn_00172110

// ===== 0x1721B8 AddChild_1721B8 (was 001721b8_AddChild_1721B8.cpp) =====
// 0x1721B8 AddChild_1721B8(obj, child): when obj holds fewer than 8 (the count at +0x28), a non-null child
// goes into the next of the slots at +8 and is counted; then, when the owner obj->+0 has its +0xE4 set, the owner's
// virtual method at vtable +0x58 is called
#include "ps2x_decomp.h"
namespace fn_001721b8 {
PS2X_DECOMP(0x1721B8, AddChild_1721B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), child = arg(ctx, 1);
    const uint32_t n = g.ld32(obj + 0x28);
    setReg(ctx, 3, n);
    setReg(ctx, 2, n < 8);
    if (n < 8 && child != 0)
    {
        g.st32(obj + 8 + 4 * n, child);
        g.st32(obj + 0x28, n + 1);
        setReg(ctx, 2, obj + 4 * n);
        setReg(ctx, 3, n + 1);
    }
    const uint32_t owner = g.ld32(obj);
    setReg(ctx, 6, owner);
    setReg(ctx, 2, g.ld32(owner + 0xE4));
    if (g.ld32(owner + 0xE4) != 0)
    {
        const uint32_t vtable = g.ld32(owner + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58));
        const uint32_t method = g.ld32(vtable + 0x5C);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {owner + delta});
    }
    retVoid(ctx);
}
} // namespace fn_001721b8
