// Hand-written game functions 0x1486B0 to 0x14C950 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1486B0 StaticConstructors_1486B0
//   0x1486D0 StaticDestructors_1486D0
//   0x1486F0 ReadRecords_1486F0
//   0x1488B0 UpdateTurning_1488B0
//   0x148E48 FileStatics_148E48
//   0x148EC8 New148F10_148EC8
//   0x148F10 Construct_148F10
//   0x148FD8 Destruct_148FD8
//   0x149118 HandleMessage_149118
//   0x1491E0 TakeTarget_1491E0
//   0x149330 InitPart38State3_149330
//   0x149368 PlayPart38_149368
//   0x1493A8 StaticConstructors_1493A8
//   0x1493C8 StaticDestructors_1493C8
//   0x1493E8 ReadRecords_1493E8
//   0x149500 FlushQueue_149500
//   0x149608 FileStatics_149608
//   0x149640 Construct_149640
//   0x149690 CheckName_149690
//   0x149750 SetVtablesAndCall_149750
//   0x149780 CallDoNothing_149780
//   0x1497A0 AddRecord_1497A0
//   0x1498A0 RemoveKey_1498A0
//   0x149968 StaticConstructors_149968
//   0x149988 Construct_149988
//   0x149AA0 ReadRecords_149AA0
//   0x149B48 FileStatics_149B48
//   0x149BC0 New149988_149BC0
//   0x149C10 DestroyListener_149C10
//   0x149C98 HandleMessage_149C98
//   0x149D30 CallWithFields50_149D30
//   0x149D60 StaticConstructors_149D60
//   0x149D80 StaticDestructors_149D80
//   0x149DA0 Destruct_149DA0
//   0x149EF8 HandleMessage_149EF8
//   0x14A000 ReadRecords_14A000
//   0x14A140 Release_14A140
//   0x14A208 StaticInit_14A208
//   0x14A2F0 New14A338_14A2F0
//   0x14A338 Construct_14A338
//   0x14A420 CallIncFieldBCEx_14A420
//   0x14A450 StaticConstructors_14A450
//   0x14A470 StaticDestructors_14A470
//   0x14A490 Construct_14A490
//   0x14A658 OnMessage_14A658
//   0x14A8B0 ReadRecords_14A8B0
//   0x14A9F0 ReloadScene_14A9F0
//   0x14AC38 StaticInit_14AC38
//   0x14AD08 New14AD58_14AD08
//   0x14AD58 Construct_14AD58
//   0x14ADE8 Destruct_14ADE8
//   0x14AF08 SetCamera6BEEF0
//   0x14AFA8 Start_14AFA8
//   0x14B028 StaticConstructors_14B028
//   0x14B048 StaticDestructors_14B048
//   0x14B068 Construct_14B068
//   0x14B1E8 CheckNearby_14B1E8
//   0x14B3E0 ReadRecords_14B3E0
//   0x14B480 FileStatics_14B480
//   0x14B4F8 New14B068_14B4F8
//   0x14B548 DestroyListener_14B548
//   0x14B608 HandleMessage_14B608
//   0x14B6C0 Attach_14B6C0
//   0x14B760 ReleaseField68_14B760
//   0x14B798 DoNothing_14B798
//   0x14B7A0 CallWithFields50Hook_14B7A0
//   0x14B7D8 StaticConstructors_14B7D8
//   0x14B7F8 StaticDestructors_14B7F8
//   0x14B818 StepFallingPoint
//   0x14B938 Construct_14B938
//   0x14BA28 UpdateFadeOut_14BA28
//   0x14BC58 UpdateFalling_14BC58
//   0x14C110 ScatterPieces_14C110
//   0x14C510 SetupModel_14C510
//   0x14C950 ReleasePart_14C950

// ===== 0x1486B0 StaticConstructors_1486B0 (was 001486b0_StaticConstructors_1486B0.cpp) =====
// 0x1486B0 StaticConstructors_1486B0(): runs the static constructors of one source file: func_148148 (0x148148)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001486b0 {
PS2X_DECOMP(0x1486B0, StaticConstructors_1486B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x148148u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001486b0

// ===== 0x1486D0 StaticDestructors_1486D0 (was 001486d0_StaticDestructors_1486D0.cpp) =====
// 0x1486D0 StaticDestructors_1486D0(): runs the static destructors of one source file: func_148148 (0x148148)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001486d0 {
PS2X_DECOMP(0x1486D0, StaticDestructors_1486D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x148148u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001486d0

// ===== 0x1486F0 ReadRecords_1486F0 (was 001486f0_ReadRecords_1486F0.cpp) =====
// 0x1486F0 ReadRecords_1486F0(obj, x): the record reader as in
// ReadRecords_10B550 (records from func_1FC700 (0x1FC700)(&cursor, x, *0x6BEE78) after func_147878 (0x147878)(obj,
// x)):
// kind 0 gives func_1FF380 (0x1FF380)(obj + 0xE0, r + 8, 0x6915D0), kinds 1, 2 func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj
// +
// 0xE8 / + 0xF0, r + 8, 0), kinds 3, 4 func_1FF380(obj + 0xF8 / + 0x100, r + 8, 0x6915E0), kinds 5-7 the flags
// +0x108,
// +0x10C, +0x110 (r->+8 != 0), kinds 8-11 the floats +0x114, +0x118, +0x11C, +0x120
#include "ps2x_decomp.h"
namespace fn_001486f0 {
PS2X_DECOMP(0x1486F0, ReadRecords_1486F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x147878u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6BEE78u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x6915F0
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xE0, r + 8, 0x6915D0u});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xE8, r + 8, 0});
                break;
            case 2:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xF0, r + 8, 0});
                break;
            case 3:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xF8, r + 8, 0x6915E0u});
                break;
            case 4:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x100, r + 8, 0x6915E0u});
                break;
            case 5:
                g.st32(obj + 0x108, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 6:
                g.st32(obj + 0x10C, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 7:
                g.st32(obj + 0x110, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 8:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x114, ctx->f[0]);
                break;
            case 9:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x118, ctx->f[0]);
                break;
            case 10:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x11C, ctx->f[0]);
                break;
            case 11:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x120, ctx->f[0]);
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
} // namespace fn_001486f0

// ===== 0x1488B0 UpdateTurning_1488B0 (was 001488b0_UpdateTurning_1488B0.cpp) =====
// 0x1488B0 UpdateTurning_1488B0(obj, f12 = dt): turns a turning object (a door, a wheel). State +0x180: 2 waits out
// +0x188 and goes back to 1; 1 turns the angle +0x134 by +0x120 turns a second (360 degrees) times dt in the
// direction
// +0x184. With +0x110 the angle wraps around 0..360; else it stops at +0x138, and once within 0.1 of it either ends
// (no
// +0x10C: the link +0xF8 told when +0xFE > 0, NotifyAndRelease_1FF460 (0x1FF460) on {link, obj}, then
// InitPart38State3_149330 (0x149330)) or turns round (+0x10C: toward +0x114 it heads back to 0 telling +0xF8, waiting
// +0x11C; else it heads to +0x114 telling +0x100 when +0x106 > 0, waiting +0x118). Then the start matrix +0x140 is
// turned by the angle about the axis +0x128 around the pivot's position (GetPart40_13C330 (0x13C330) of +0x124,
// MatrixRotate24B8C8_24B8C8 (0x24B8C8), kind 2): with +0x108 only the object's position moves (GetPart40 of obj),
// else
// the whole matrix goes into the frame (+0x40 +0x10); then ClearFlags20003_24B650 (0x24B650) and
// LinkIntoList731084_2264B8
// (0x2264B8) on the frame. Returns 1 for states below 2, 2 for others not 1.PS2RECOMP-QUIRK: the compares follow IEEE
// rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001488b0 {
PS2X_DECOMP(0x1488B0, UpdateTurning_1488B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x70);
    const int32_t state = static_cast<int32_t>(g.ld32(obj + 0x180));
    if (state != 1)
    {
        if (state < 2)
        {
            ret(ctx, 1);
            return;
        }
        if (state == 2)
        {
            // waiting
            const float left = FPU_SUB_S(g.ldf(obj + 0x188), dt);
            g.stf(obj + 0x188, left);
            ctx->f[1] = 0.0f;
            ctx->f[0] = left;
            if (setCC(ctx, FPU_C_LE_S(left, 0.0f)))
                g.st32(obj + 0x180, 1);
        }
        ret(ctx, 2);
        return;
    }
    const uint32_t link = frame.at(0);
    // tell a linked object (+0xF8 or +0x100) the move is done
    auto tell = [&](uint32_t at) {
        const uint32_t other = g.ld32(obj + at);
        g.st32(link, other);
        g.st32(link + 4, obj);
        if (other != g.ld32(0x701A70u) && g.ld32(other) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {link});
    };
    const float kTurn = 360.0f;
    const float speed = g.ldf(obj + 0x184);
    const float turn = FPU_MUL_S(FPU_MUL_S(FPU_MUL_S(g.ldf(obj + 0x120), kTurn), dt), speed);
    float angle = FPU_ADD_S(g.ldf(obj + 0x134), turn);
    g.stf(obj + 0x134, angle);
    if (g.ld32(obj + 0x110) != 0)
    {
        // round and round
        if (setCC(ctx, FPU_C_LT_S(kTurn, angle)))
            g.stf(obj + 0x134, FPU_SUB_S(angle, kTurn));
        angle = g.ldf(obj + 0x134);
        if (setCC(ctx, FPU_C_LT_S(angle, 0.0f)))
            g.stf(obj + 0x134, FPU_ADD_S(angle, kTurn));
    }
    else
    {
        // up to the end angle
        const float end = g.ldf(obj + 0x138);
        const bool past = setCC(ctx, FPU_C_LT_S(0.0f, speed)) ? setCC(ctx, FPU_C_LT_S(end, angle))
                                                                : setCC(ctx, FPU_C_LT_S(angle, end));
        if (past)
            g.stf(obj + 0x134, end);
        const float off = FPU_ABS_S(FPU_SUB_S(g.ldf(obj + 0x134), g.ldf(obj + 0x138)));
        if (setCC(ctx, FPU_C_LE_S(off, asFloat(0x3DCCCCCDu))))
        {
            if (g.ld32(obj + 0x10C) == 0)
            {
                // done
                if (static_cast<int16_t>(g.ld16(obj + 0xFE)) > 0)
                    tell(0xF8);
                call(rdram, ctx, runtime, 0x149330u, {obj});
            }
            else
            {
                // turn round, after a wait
                if (setCC(ctx, FPU_C_LT_S(0.0f, FPU_MUL_S(g.ldf(obj + 0x184), g.ldf(obj + 0x114)))))
                {
                    if (static_cast<int16_t>(g.ld16(obj + 0xFE)) > 0)
                        tell(0xF8);
                    g.st32(obj + 0x138, 0);
                    const float wait = g.ldf(obj + 0x11C);
                    if (setCC(ctx, FPU_C_LT_S(g.ldf(obj + 0x138), wait)))
                    {
                        g.stf(obj + 0x188, wait);
                        g.st32(obj + 0x180, 2);
                    }
                }
                else
                {
                    if (static_cast<int16_t>(g.ld16(obj + 0x106)) > 0)
                        tell(0x100);
                    const float wait = g.ldf(obj + 0x118);
                    g.st32(obj + 0x138, g.ld32(obj + 0x114));
                    if (setCC(ctx, FPU_C_LT_S(0.0f, wait)))
                    {
                        g.stf(obj + 0x188, wait);
                        g.st32(obj + 0x180, 2);
                    }
                }
                g.stf(obj + 0x184, FPU_NEG_S(g.ldf(obj + 0x184)));
            }
        }
    }
    // the start matrix turned about the pivot
    const bool moveOnly = g.ld32(obj + 0x108) != 0;
    const uint32_t m = frame.at(moveOnly ? 0x10 : 0), pos = m + 0x30;
    for (uint32_t o = 0; o < 0x40; o += 8)
        g.st64(m + o, g.ld64(obj + 0x140 + o));
    if (moveOnly)
        setReg64(ctx, 5, g.ld64(obj + 0x178)); // a1: left by the copy
    else
        setReg64(ctx, 6, g.ld64(obj + 0x160)); // a2: left by the copy
    for (uint32_t o = 0; o < 12; o += 4)
    {
        const uint32_t pivot = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(obj + 0x124)});
        g.stf(pos + o, FPU_ADD_S(g.ldf(pos + o), FPU_NEG_S(g.ldf(pivot + o))));
    }
    ctx->f[12] = g.ldf(obj + 0x134);
    call(rdram, ctx, runtime, 0x24B8C8u, {m, obj + 0x128, 2});
    for (uint32_t o = 0; o < 12; o += 4)
    {
        const uint32_t pivot = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(obj + 0x124)});
        g.stf(pos + o, FPU_ADD_S(g.ldf(pos + o), g.ldf(pivot + o)));
    }
    if (moveOnly)
    {
        const uint32_t where = call(rdram, ctx, runtime, 0x13C330u, {obj});
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(where + o, g.ld32(pos + o));
        setReg64(ctx, 6, g.ld64(pos)); // a2: left by the copy
    }
    else
    {
        const uint32_t to = g.ld32(obj + 0x40) + 0x10;
        for (uint32_t o = 0; o < 0x40; o += 8)
            g.st64(to + o, g.ld64(m + o));
        setReg64(ctx, 5, g.ld64(m + 0x20)); // a1 / a2: left by the copy
        setReg64(ctx, 6, g.ld64(m + 0x28));
    }
    call(rdram, ctx, runtime, 0x24B650u, {g.ld32(obj + 0x40) + 0x10});
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)});
    retVoid(ctx);
}
} // namespace fn_001488b0

// ===== 0x148E48 FileStatics_148E48 (was 00148e48_FileStatics_148E48.cpp) =====
// 0x148E48 FileStatics_148E48(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BEE78 = func_1FC9A8 (0x1FC9A8)(0x691830) and the
// pool
// at 0x6BEE80 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x691830, New148F10_148EC8 (0x148EC8), 0x190));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00148e48 {
PS2X_DECOMP(0x148E48, FileStatics_148E48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BEE78u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x691830u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BEE80u, 0x691830u, 0x148EC8u, 0x190});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BEE80u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00148e48

// ===== 0x148EC8 New148F10_148EC8 (was 00148ec8_New148F10_148EC8.cpp) =====
// 0x148EC8 New148F10_148EC8(owner): allocates 0x190 bytes (func_2023C0 (0x2023C0)(0x190, 2)),
// constructs it with func_148F10 (0x148F10)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00148ec8 {
PS2X_DECOMP(0x148EC8, New148F10_148EC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x190, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x148F10u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00148ec8

// ===== 0x148F10 Construct_148F10 (was 00148f10_Construct_148F10.cpp) =====
// 0x148F10 Construct_148F10(obj): a constructor: the base constructor func_147960 (0x147960)(obj), vtables
// +0x3C = 0x691780, +0x84 = 0x691620, +0x34 = 0x6917A0, +0x48 = 0x691660, the members at +0xE0, +0xE8, +0xF0, +0xF8,
// +0x100 set up (func_1FEF98 (0x1FEF98)), +0x120 = 0.1f, +0x184 = 1.0f, and +0x108 .. +0x11C, +0x124, +0x134, +0x180,
// +0x188 = 0; returns obj
#include "ps2x_decomp.h"
namespace fn_00148f10 {
PS2X_DECOMP(0x148F10, Construct_148F10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x147960u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x691780u);
    g.st32(o + 0x84, 0x691620u);
    g.st32(o + 0x34, 0x6917A0u);
    g.st32(o + 0x48, 0x691660u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xE0, 0x691620u, 0x6917A0u});
    for (uint32_t at = 0xE8; at <= 0x100; at += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    ctx->f[1] = 0.1f;
    ctx->f[0] = 1.0f;
    g.stf(o + 0x120, 0.1f);
    g.stf(o + 0x184, 1.0f);
    for (const uint32_t at : {0x108u, 0x10Cu, 0x110u, 0x114u, 0x118u, 0x11Cu, 0x124u, 0x134u, 0x180u, 0x188u})
        g.st32(o + at, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00148f10

// ===== 0x148FD8 Destruct_148FD8 (was 00148fd8_Destruct_148FD8.cpp) =====
// 0x148FD8 Destruct_148FD8(obj, x): the destructor body: the vtables 0x691780 (+0x3C), 0x691660 (+0x48), 0x691620
// (+0x84) and 0x6917A0 (+0x34) go back in, the ids at +0xE0, +0x100, +0xF8 are freed with func_1FEB08 (0x1FEB08),
// +0xE8
// and +0xF0 are taken off the listener list +0x38 (func_1FEC30 (0x1FEC30)) and freed, so is 0x6F8880, then
// func_1FEFB0 (0x1FEFB0)(id, 2) for +0x100, +0xF8, +0xF0, +0xE8, +0xE0 and the base destructor func_1479C0 (0x1479C0)
// (obj, x)
#include "ps2x_decomp.h"
namespace fn_00148fd8 {
PS2X_DECOMP(0x148FD8, Destruct_148FD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x691780u);
    g.st32(obj + 0x48, 0x691660u);
    g.st32(obj + 0x84, 0x691620u);
    g.st32(obj + 0x34, 0x6917A0u);
    const uint32_t list = obj + 0x38;
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xE0});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x100});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xF8});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0xE8});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xE8});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0xF0});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xF0});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8880u});
    const uint32_t ids[] = {0x100u, 0xF8u, 0xF0u, 0xE8u, 0xE0u};
    for (const uint32_t id : ids)
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + id, 2});
    call(rdram, ctx, runtime, 0x1479C0u, {obj, x});
    retVoid(ctx);
}
} // namespace fn_00148fd8

// ===== 0x149118 HandleMessage_149118 (was 00149118_HandleMessage_149118.cpp) =====
// 0x149118 HandleMessage_149118(obj, msg): the base handler func_147A10 (0x147A10)(obj, msg); then the
// message obj->+0xE8 -> func_1491E0 (0x1491E0)(obj) in state +0x180 = 0 or func_149368 (0x149368)(obj) in state 3; in
// states 1 and 2: the message obj->+0xF0 -> func_149330 (0x149330)(obj), the one at *0x6F8880 -> method 0x80 of obj's
// vtable at +0x34 with the float at msg->+4->+8
#include "ps2x_decomp.h"
namespace fn_00149118 {
PS2X_DECOMP(0x149118, HandleMessage_149118, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x147A10u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    const uint32_t state = g.ld32(obj + 0x180);
    if (id == g.ld32(obj + 0xE8))
    {
        setReg(ctx, 2, 3);
        if (state == 0)
            call(rdram, ctx, runtime, 0x1491E0u, {obj});
        else if (state == 3)
            call(rdram, ctx, runtime, 0x149368u, {obj});
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, state - 1 < 2 ? 1 : 0);
    if (state - 1 >= 2)
    {
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(obj + 0xF0))
    {
        call(rdram, ctx, runtime, 0x149330u, {obj});
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x700000u);
    if (id != g.ld32(0x6F8880u))
    {
        retVoid(ctx);
        return;
    }
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x80));
    const uint32_t method = g.ld32(vtable + 0x84);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, g.ld32(msg + 4));
    ctx->f[12] = g.ldf(g.ld32(msg + 4) + 8);
    call(rdram, ctx, runtime, method, {obj + delta, method});
    retVoid(ctx);
}
} // namespace fn_00149118

// ===== 0x1491E0 TakeTarget_1491E0 (was 001491e0_TakeTarget_1491E0.cpp) =====
// 0x1491E0 TakeTarget_1491E0(obj): asks the message +0xE0 for a target (func_1FF460 (0x1FF460), answer in the
// second word); with one: +0x124 = it, its frame's position (+0x40 -> +0x30..+0x3B) goes to +0x128, +0x134 = 0,
// +0x138 =
// +0x114 and the direction +0x184 = 1 or -1 (whether +0x114 is at least 0), its 0x40-byte matrix (+0x40 -> +0x10) to
// +0x140, func_1FF260 (0x1FF260)(obj + 0x38, 0x6F8880, 0, 0x8000) and +0x180 = 1; returns 1 (0 without a target).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001491e0 {
PS2X_DECOMP(0x1491E0, TakeTarget_1491E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t msg = frame.at(0);
    const uint32_t to = g.ld32(obj + 0xE0);
    g.st32(msg + 4, 0);
    g.st32(msg, to);
    if (to != g.ld32(0x701A70u) && g.ld32(to) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {msg});
    const uint32_t target = g.ld32(msg + 4);
    if (target == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(obj + 0x124, target);
    ctx->f[2] = -1.0f;
    const uint32_t pos = g.ld32(target + 0x40);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0x128 + i, g.ld32(pos + 0x30 + i));
    g.st32(obj + 0x134, 0);
    ctx->f[0] = g.ldf(obj + 0x114);
    ctx->f[1] = g.ldf(obj + 0x134);
    const bool ahead = setCC(ctx, FPU_C_OLE_S(ctx->f[1], ctx->f[0]));
    g.stf(obj + 0x138, ctx->f[0]);
    if (ahead)
        ctx->f[2] = 1.0f;
    g.stf(obj + 0x184, ctx->f[2]);
    const uint32_t from = g.ld32(obj + 0x40) + 0x10;
    for (uint32_t i = 0; i < 0x40; i += 4)
        g.st32(obj + 0x140 + i, g.ld32(from + i));
    setReg64(ctx, 8, g.ld64(from + 0x20)); // t0 / t1 / t2: left by the 64-bit copy
    setReg64(ctx, 9, g.ld64(from + 0x28));
    setReg64(ctx, 10, g.ld64(from + 0x30));
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    g.st32(obj + 0x180, 1);
    ret(ctx, 1);
}
} // namespace fn_001491e0

// ===== 0x149330 InitPart38State3_149330 (was 00149330_InitPart38State3_149330.cpp) =====
// 0x149330 InitPart38State3_149330(obj): func_1FEC30 (0x1FEC30)(obj + 0x38, 0x6F8880), then obj->+0x180 = 3;
// returns 3
#include "ps2x_decomp.h"
namespace fn_00149330 {
PS2X_DECOMP(0x149330, InitPart38State3_149330, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    g.st32(obj + 0x180, 3);
    ret(ctx, 3);
}
} // namespace fn_00149330

// ===== 0x149368 PlayPart38_149368 (was 00149368_PlayPart38_149368.cpp) =====
// 0x149368 PlayPart38_149368(obj): Call1FECD8IfNot701A70_1FF260 (0x1FF260)(obj + 0x38, 0x6F8880, 0, 0x8000),
// then obj->+0x180 = 1; returns 1
#include "ps2x_decomp.h"
namespace fn_00149368 {
PS2X_DECOMP(0x149368, PlayPart38_149368, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    g.st32(obj + 0x180, 1);
    ret(ctx, 1);
}
} // namespace fn_00149368

// ===== 0x1493A8 StaticConstructors_1493A8 (was 001493a8_StaticConstructors_1493A8.cpp) =====
// 0x1493A8 StaticConstructors_1493A8(): runs the static constructors of one source file: func_148E48 (0x148E48)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001493a8 {
PS2X_DECOMP(0x1493A8, StaticConstructors_1493A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x148E48u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001493a8

// ===== 0x1493C8 StaticDestructors_1493C8 (was 001493c8_StaticDestructors_1493C8.cpp) =====
// 0x1493C8 StaticDestructors_1493C8(): runs the static destructors of one source file: func_148E48 (0x148E48)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001493c8 {
PS2X_DECOMP(0x1493C8, StaticDestructors_1493C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x148E48u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001493c8

// ===== 0x1493E8 ReadRecords_1493E8 (was 001493e8_ReadRecords_1493E8.cpp) =====
// 0x1493E8 ReadRecords_1493E8(obj, x): the base call func_13BF68 (0x13BF68)(obj, x), then func_1FC700 (0x1FC700)
// (&cursor, x, *0x6BEE88) finds x's records; for each record r (until one with r->+0 = 0; the next is r + r->+0, then
// func_1FC320 (0x1FC320)(&cursor, 1)): kinds 4 and 5 point +0x44 / +0x48 at the text r + 8 (0 when it is empty),
// kind 6 sets +0x4C = (r->+8 != 0)
#include "ps2x_decomp.h"
namespace fn_001493e8 {
PS2X_DECOMP(0x1493E8, ReadRecords_1493E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6BEE88u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            const uint32_t kind = g.ld32(r + 4);
            if (kind == 4 || kind == 5)
            {
                const uint32_t at = kind == 4 ? 0x44u : 0x48u;
                g.st32(obj + at, r + 8);
                if (g.ld8(r + 8) == 0)
                    g.st32(obj + at, 0);
            }
            else if (kind == 6)
                g.st32(obj + 0x4C, g.ld32(r + 8) != 0 ? 1u : 0u);
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_001493e8

// ===== 0x149500 FlushQueue_149500 (was 00149500_FlushQueue_149500.cpp) =====
// 0x149500 FlushQueue_149500(f12): the float timer *0x3384D4 += f12; each time it passes 0.01 it loses 0.01 and,
// when the scene *0x33870C has a view +0xC whose +0x7C list has a first word, the queue *0x3384D0 is emptied: each
// entry
// (next at +0) goes to func_178C58 (0x178C58)(view, +4, +8, +0xC, +0x10) and is freed (func_2022E0 (0x2022E0)), with
// its +0x10 freed first when +0x10 and +0x14 are set. v0 is left as it came when the timer is not due.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00149500 {
PS2X_DECOMP(0x149500, FlushQueue_149500, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ctx->f[1] = asFloat(0x3C23D70Au); // 0.01
    ctx->f[0] = FPU_ADD_S(g.ldf(0x3384D4u), ctx->f[12]);
    const bool due = setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[0]));
    g.stf(0x3384D4u, ctx->f[0]);
    if (!due)
    {
        retVoid(ctx);
        return;
    }
    ctx->f[0] = FPU_SUB_S(ctx->f[0], ctx->f[1]);
    g.stf(0x3384D4u, ctx->f[0]);
    if (g.ld32(0x3384D0u) == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    const uint32_t view = g.ld32(g.ld32(0x33870Cu) + 0xC);
    if (view == 0 || g.ld32(view + 0x7C) == 0 || g.ld32(g.ld32(view + 0x7C)) == 0 || g.ld32(0x3384D0u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    do
    {
        const uint32_t e = g.ld32(0x3384D0u);
        g.st32(0x3384D0u, g.ld32(e));
        const uint32_t now = g.ld32(g.ld32(0x33870Cu) + 0xC);
        call(rdram, ctx, runtime, 0x178C58u, {now, g.ld32(e + 4), g.ld32(e + 8), g.ld32(e + 0xC), g.ld32(e + 0x10)});
        if (g.ld32(e + 0x10) != 0 && g.ld32(e + 0x14) != 0)
            call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(e + 0x10)});
        call(rdram, ctx, runtime, 0x2022E0u, {e});
    } while (g.ld32(0x3384D0u) != 0);
    ret(ctx, 0);
}
} // namespace fn_00149500

// ===== 0x149608 FileStatics_149608 (was 00149608_FileStatics_149608.cpp) =====
// 0x149608 FileStatics_149608(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file: on initialize at priority 0xFFFF, the word at 0x6BEE88 = func_1FC9A8 (0x1FC9A8)(0x691910); nothing to
// destroy
#include "ps2x_decomp.h"
namespace fn_00149608 {
PS2X_DECOMP(0x149608, FileStatics_149608, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu && reg64(ctx, 4) != 0)
    {
        const uint32_t made = call(rdram, ctx, runtime, 0x1FC9A8u, {0x691910u});
        g.st32(0x6BEE88u, made);
    }
    retVoid(ctx);
}
} // namespace fn_00149608

// ===== 0x149640 Construct_149640 (was 00149640_Construct_149640.cpp) =====
// 0x149640 Construct_149640(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x6918F0 and +0x34 = 0x6918A0, +0x44, +0x48, +0x4C = 0; returns obj
#include "ps2x_decomp.h"
namespace fn_00149640 {
PS2X_DECOMP(0x149640, Construct_149640, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x6918F0u);
    g.st32(o + 0x34, 0x6918A0u);
    g.st32(o + 0x44, 0);
    g.st32(o + 0x48, 0);
    g.st32(o + 0x4C, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00149640

// ===== 0x149690 CheckName_149690 (was 00149690_CheckName_149690.cpp) =====
// 0x149690 CheckName_149690(obj): unless the name obj->+0x48 is set and not empty and fails the lookup
// (r = func_1F48D0 (0x1F48D0)(obj), func_1F4F58 (0x1F4F58)(r, *0x3384CC, 0), func_1F4D20 (0x1F4D20)(that, name,
// &word) all nonzero and word == obj->+0x4C): method 0x40 of obj's vtable at +0x34
#include "ps2x_decomp.h"
namespace fn_00149690 {
PS2X_DECOMP(0x149690, CheckName_149690, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t name = g.ld32(obj + 0x48);
    g.st32(frame.at(0), 0);
    bool go = true;
    if (name != 0)
    {
        setReg(ctx, 2, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(name)))));
        if (g.ld8(name) != 0)
        {
            const uint32_t table = g.ld32(0x3384CCu);
            uint32_t ok = 0;
            const uint32_t r = call(rdram, ctx, runtime, 0x1F48D0u, {obj});
            if (r != 0)
            {
                const uint32_t r2 = call(rdram, ctx, runtime, 0x1F4F58u, {r, table, 0});
                if (r2 != 0)
                    ok = call(rdram, ctx, runtime, 0x1F4D20u, {r2, name, frame.at(0)}) != 0 ? 1u : 0u;
            }
            setReg(ctx, 2, g.ld32(frame.at(0)));
            go = false;
            if (ok != 0)
            {
                setReg(ctx, 2, g.ld32(frame.at(0)) ^ g.ld32(obj + 0x4C));
                go = g.ld32(frame.at(0)) == g.ld32(obj + 0x4C);
            }
        }
    }
    if (!go)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
    const uint32_t method = g.ld32(vtable + 0x44);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta});
    retVoid(ctx);
}
} // namespace fn_00149690

// ===== 0x149750 SetVtablesAndCall_149750 (was 00149750_SetVtablesAndCall_149750.cpp) =====
// 0x149750 SetVtablesAndCall_149750(obj, ...): obj->+0x3C = 0x6918F0 and obj->+0x34 = 0x6918A0 (its two
// vtables), then func_13C210 (0x13C210) with the same arguments (a destructor handing over to its base class);
// returns
// what that returns
#include "ps2x_decomp.h"
namespace fn_00149750 {
PS2X_DECOMP(0x149750, SetVtablesAndCall_149750, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x6918F0u);
    setReg(ctx, 3, 0x6918A0u);
    g.st32(obj + 0x3C, 0x6918F0u);
    g.st32(obj + 0x34, 0x6918A0u);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_00149750

// ===== 0x149780 CallDoNothing_149780 (was 00149780_CallDoNothing_149780.cpp) =====
// 0x149780 CallDoNothing_149780(): DoNothing_13C2F0 (0x13C2F0)(); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00149780 {
PS2X_DECOMP(0x149780, CallDoNothing_149780, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13C2F0u);
    retVoid(ctx);
}
} // namespace fn_00149780

// ===== 0x1497A0 AddRecord_1497A0 (was 001497a0_AddRecord_1497A0.cpp) =====
// 0x1497A0 AddRecord_1497A0(a, key, c, data, size): a new 0x18-byte node (func_2023C0 (0x2023C0)(0x18, 2))
// {next, a, key, c, data, size}; with data set and size above 0 the data is copied into a new buffer of size bytes
// (func_202490 (0x202490)(size, 2), func_1D7F70 (0x1D7F70)(buffer, data, size)) kept instead; the node goes on the
// end of the list at *0x3384D0 (next at +0); returns 0
#include "ps2x_decomp.h"
namespace fn_001497a0 {
PS2X_DECOMP(0x1497A0, AddRecord_1497A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), key = arg(ctx, 1), c = arg(ctx, 2), data = arg(ctx, 3);
    const int32_t size = static_cast<int32_t>(arg(ctx, 4));
    const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {0x18, 2});
    g.st32(node + 4, a);
    g.st32(node + 8, key);
    g.st32(node + 0xC, c);
    g.st32(node + 0x10, data);
    g.st32(node + 0x14, static_cast<uint32_t>(size));
    if (data != 0 && size > 0)
    {
        const uint32_t buffer = call(rdram, ctx, runtime, 0x202490u, {static_cast<uint32_t>(size), 2});
        call(rdram, ctx, runtime, 0x1D7F70u, {buffer, g.ld32(node + 0x10), static_cast<uint32_t>(size)});
        g.st32(node + 0x10, buffer);
    }
    uint32_t last = g.ld32(0x3384D0u);
    if (last == 0)
    {
        g.st32(0x3384D0u, node);
        g.st32(node, 0);
        ret(ctx, 0);
        return;
    }
    while (g.ld32(last) != 0)
        last = g.ld32(last);
    g.st32(node, g.ld32(last));
    g.st32(last, node);
    ret(ctx, 0);
}
} // namespace fn_001497a0

// ===== 0x1498A0 RemoveKey_1498A0 (was 001498a0_RemoveKey_1498A0.cpp) =====
// 0x1498A0 RemoveKey_1498A0(key): the list at *0x3384D0 (next at +0) is reversed in place, then walked: each
// node whose +8 is key is freed (func_2022E0 (0x2022E0)), with its buffer +0x10 first when both +0x10 and +0x14 are
// set; every other node is pushed back on the front of the list (so the list keeps its order)
#include "ps2x_decomp.h"
namespace fn_001498a0 {
PS2X_DECOMP(0x1498A0, RemoveKey_1498A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 0);
    uint32_t reversed = 0;
    setReg(ctx, 2, g.ld32(0x3384D0u));
    while (g.ld32(0x3384D0u) != 0)
    {
        const uint32_t node = g.ld32(0x3384D0u);
        g.st32(0x3384D0u, g.ld32(node));
        g.st32(node, reversed);
        reversed = node;
        setReg(ctx, 2, node);
    }
    for (uint32_t node = reversed; node != 0;)
    {
        const uint32_t next = g.ld32(node);
        setReg(ctx, 2, g.ld32(node + 8));
        if (g.ld32(node + 8) == key)
        {
            const uint32_t buf = g.ld32(node + 0x10);
            if (buf != 0)
            {
                setReg(ctx, 2, g.ld32(node + 0x14));
                if (g.ld32(node + 0x14) != 0)
                    call(rdram, ctx, runtime, 0x2022E0u, {buf});
            }
            call(rdram, ctx, runtime, 0x2022E0u, {node});
        }
        else
        {
            setReg(ctx, 2, g.ld32(0x3384D0u));
            g.st32(node, g.ld32(0x3384D0u));
            g.st32(0x3384D0u, node);
        }
        node = next;
    }
    retVoid(ctx);
}
} // namespace fn_001498a0

// ===== 0x149968 StaticConstructors_149968 (was 00149968_StaticConstructors_149968.cpp) =====
// 0x149968 StaticConstructors_149968(): runs the static constructors of one source file: func_149608 (0x149608)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00149968 {
PS2X_DECOMP(0x149968, StaticConstructors_149968, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x149608u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00149968

// ===== 0x149988 Construct_149988 (was 00149988_Construct_149988.cpp) =====
// 0x149988 Construct_149988(obj, x): a constructor: the base constructor func_149640 (0x149640)(obj, x),
// +0x54 = +0x58 = 0, +0x50 = x, vtables +0x3C = 0x691960 and +0x34 = 0x691980, the messages 0x6BF898 and 0x6BF8A0
// registered on obj + 0x38 (func_1FF260 (0x1FF260)(.., 0, 0x8000)); then the name n = 0x691930, or, when func_1FE2A8
// (0x1FE2A8)(x) is set, the text r + 8 of the last record of kind 0 among x's records (func_1FC700 (0x1FC700)
// (&cursor, x, *0x6BEE90), walked with func_1FC320 (0x1FC320)) when there is one, goes to func_107A18 (0x107A18)
// (0x691938, n) (only when func_1FE2A8 was set); returns obj
#include "ps2x_decomp.h"
namespace fn_00149988 {
PS2X_DECOMP(0x149988, Construct_149988, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), x = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x149640u, {o, x});
    g.st32(o + 0x54, 0);
    g.st32(o + 0x58, 0);
    g.st32(o + 0x50, x);
    g.st32(o + 0x3C, 0x691960u);
    g.st32(o + 0x34, 0x691980u);
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6BF898u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6BF8A0u, 0, 0x8000});
    if (call(rdram, ctx, runtime, 0x1FE2A8u, {x}) != 0)
    {
        uint32_t name = 0x691930u;
        call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6BEE90u)});
        while (g.ld32(g.ld32(cursor)) != 0)
        {
            const uint32_t r = g.ld32(cursor);
            setReg(ctx, 6, g.ld32(r));
            setReg(ctx, 7, r + 8);
            setReg(ctx, 3, g.ld32(r + 4));
            if (g.ld32(r + 4) == 0)
                name = r + 8;
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        }
        call(rdram, ctx, runtime, 0x107A18u, {0x691938u, name});
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00149988

// ===== 0x149AA0 ReadRecords_149AA0 (was 00149aa0_ReadRecords_149AA0.cpp) =====
// 0x149AA0 ReadRecords_149AA0(obj, x): the base call func_1493E8 (0x1493E8)(obj, x), then func_1FC700
// (0x1FC700)(&cursor, x, *0x6BEE90) finds x's records; for each record r (until one with r->+0 = 0; the next is r +
// r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)): a record of kind 0 makes obj->+0x54 point at its text r + 8, or 0
// when that text is empty
#include "ps2x_decomp.h"
namespace fn_00149aa0 {
PS2X_DECOMP(0x149AA0, ReadRecords_149AA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x1493E8u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6BEE90u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 0)
            {
                g.st32(obj + 0x54, r + 8);
                if (g.ld8(r + 8) == 0)
                    g.st32(obj + 0x54, 0);
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_00149aa0

// ===== 0x149B48 FileStatics_149B48 (was 00149b48_FileStatics_149B48.cpp) =====
// 0x149B48 FileStatics_149B48(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BEE90 = func_1FC9A8 (0x1FC9A8)(0x6919D0) and the
// pool
// at 0x6BEE98 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x6919D0, New149988_149BC0 (0x149BC0), 0x60));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00149b48 {
PS2X_DECOMP(0x149B48, FileStatics_149B48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BEE90u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6919D0u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BEE98u, 0x6919D0u, 0x149BC0u, 0x60});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BEE98u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00149b48

// ===== 0x149BC0 New149988_149BC0 (was 00149bc0_New149988_149BC0.cpp) =====
// 0x149BC0 New149988_149BC0(owner): allocates 0x60 bytes (func_2023C0 (0x2023C0)(0x60, 2)),
// constructs it with func_149988 (0x149988)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00149bc0 {
PS2X_DECOMP(0x149BC0, New149988_149BC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x60, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x149988u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00149bc0

// ===== 0x149C10 DestroyListener_149C10 (was 00149c10_DestroyListener_149C10.cpp) =====
// 0x149C10 DestroyListener_149C10(obj, flags): a destructor (in the vtables at 0x691960 / 0x691980; funcs2 starts it
// 2 words
// early at 0x149C08, a dead tail). Puts back its own vtables (+0x3C, +0x34), stops listening (ReleaseRef_1FEC30 on
// +0x38) for the refs 0x6BF898 and 0x6BF8A0, drops its key +0x50 (RemoveKey_1498A0) and goes on to the base
// destructor (SetVtablesAndCall_149750).
#include "ps2x_decomp.h"
namespace fn_00149c10 {
PS2X_DECOMP(0x149C10, DestroyListener_149C10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t listener = obj + 0x38;
    setReg(ctx, 2, 0x691960u);
    setReg(ctx, 3, 0x691980u);
    g.st32(obj + 0x3C, 0x691960u);
    g.st32(obj + 0x34, 0x691980u);
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6BF898u});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6BF8A0u});
    call(rdram, ctx, runtime, 0x1498A0u, {g.ld32(obj + 0x50)});
    call(rdram, ctx, runtime, 0x149750u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_00149c10

// ===== 0x149C98 HandleMessage_149C98 (was 00149c98_HandleMessage_149C98.cpp) =====
// 0x149C98 HandleMessage_149C98(obj, msg): the base handler func_149780 (0x149780)(obj, msg); then with the
// name s = obj->+0x54 (when set and not empty): the message at *0x6BF898 -> func_1FE088 (0x1FE088)(s, 0); the one at
// *0x6BF8A0 -> func_1FE118 (0x1FE118)(s)
#include "ps2x_decomp.h"
namespace fn_00149c98 {
PS2X_DECOMP(0x149C98, HandleMessage_149C98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x149780u, {obj, msg});
    if (g.ld32(msg) == g.ld32(0x6BF898u))
    {
        const uint32_t s = g.ld32(obj + 0x54);
        if (s != 0 && g.ld8(s) != 0)
            call(rdram, ctx, runtime, 0x1FE088u, {s, 0});
    }
    setReg(ctx, 2, 0x6C0000u);
    if (g.ld32(msg) != g.ld32(0x6BF8A0u))
    {
        retVoid(ctx);
        return;
    }
    const uint32_t s = g.ld32(obj + 0x54);
    if (s == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(s)))));
    if (g.ld8(s) != 0)
        call(rdram, ctx, runtime, 0x1FE118u, {s});
    retVoid(ctx);
}
} // namespace fn_00149c98

// ===== 0x149D30 CallWithFields50_149D30 (was 00149d30_CallWithFields50_149D30.cpp) =====
// 0x149D30 CallWithFields50_149D30(obj): func_1497A0 (0x1497A0)(obj->+0x54, obj->+0x50, obj->+0x58,
// obj->+0x5C, 0); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00149d30 {
PS2X_DECOMP(0x149D30, CallWithFields50_149D30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 2, reg64(ctx, 4));
    setReg64(ctx, 8, 0);
    setReg(ctx, 7, g.ld32(obj + 0x5C));
    setReg(ctx, 4, g.ld32(obj + 0x54));
    setReg(ctx, 5, g.ld32(obj + 0x50));
    setReg(ctx, 6, g.ld32(obj + 0x58));
    call(rdram, ctx, runtime, 0x1497A0u);
    retVoid(ctx);
}
} // namespace fn_00149d30

// ===== 0x149D60 StaticConstructors_149D60 (was 00149d60_StaticConstructors_149D60.cpp) =====
// 0x149D60 StaticConstructors_149D60(): runs the static constructors of one source file: func_149B48 (0x149B48)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00149d60 {
PS2X_DECOMP(0x149D60, StaticConstructors_149D60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x149B48u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00149d60

// ===== 0x149D80 StaticDestructors_149D80 (was 00149d80_StaticDestructors_149D80.cpp) =====
// 0x149D80 StaticDestructors_149D80(): runs the static destructors of one source file: func_149B48 (0x149B48)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00149d80 {
PS2X_DECOMP(0x149D80, StaticDestructors_149D80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x149B48u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00149d80

// ===== 0x149DA0 Destruct_149DA0 (was 00149da0_Destruct_149DA0.cpp) =====
// 0x149DA0 Destruct_149DA0(obj, x): the destructor body: the vtables 0x691AB8 (+0x3C) and 0x691A70 (+0x34) go
// back in, the listeners 0x6BEEB8 and 0x6BEEA0 and the ids +0x44, +0x4C, +0x54 are taken off the listener list +0x38
// (func_1FEC30 (0x1FEC30)) and freed (func_1FEB08 (0x1FEB08)), so are 0x6BEEA8, 0x6BEEB0 and +0x5C; then func_1FEFB0
// (0x1FEFB0)(id, 2) for +0x5C, +0x54, +0x4C, +0x44 and the base destructor func_13C210 (0x13C210)(obj, x)
#include "ps2x_decomp.h"
namespace fn_00149da0 {
PS2X_DECOMP(0x149DA0, Destruct_149DA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x691AB8u);
    g.st32(obj + 0x34, 0x691A70u);
    const uint32_t list = obj + 0x38;
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6BEEB8u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BEEB8u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6BEEA0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BEEA0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BEEA8u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BEEB0u});
    const uint32_t own[] = {0x44u, 0x4Cu, 0x54u};
    for (const uint32_t off : own)
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + off});
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + off});
    }
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x5C});
    const uint32_t ids[] = {0x5Cu, 0x54u, 0x4Cu, 0x44u};
    for (const uint32_t off : ids)
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    call(rdram, ctx, runtime, 0x13C210u, {obj, x});
    retVoid(ctx);
}
} // namespace fn_00149da0

// ===== 0x149EF8 HandleMessage_149EF8 (was 00149ef8_HandleMessage_149EF8.cpp) =====
// 0x149EF8 HandleMessage_149EF8(obj, msg): the base handler func_13C2F0 (0x13C2F0)(obj, msg); the message
// *0x6BEEA0 aimed at obj->+0x74 (msg->+4->+0): a position on the stack (func_13C3F8 (0x13C3F8)(obj, buf)) sent with
// the sound *0x6BEEA8 ({handle, buf} to func_1FF460 (0x1FF460) unless the handle is the "none" handle *0x701A70 or
// its
// word +0 is 0); the message obj->+0x44 when +0x6C is set: func_14A140 (0x14A140)(obj), +0x68 = 1 and, when +0x64 is
// set, the member +0x44 unregistered (func_1FEC30 (0x1FEC30)(obj + 0x38, it), func_1FEB08 (0x1FEB08)); the message
// obj->+0x4C sets +0x6C = 1, obj->+0x54 sets it to 0
#include "ps2x_decomp.h"
namespace fn_00149ef8 {
PS2X_DECOMP(0x149EF8, HandleMessage_149EF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(0x6BEEA0u))
    {
        setReg(ctx, 2, g.ld32(msg + 4));
        if (g.ld32(obj + 0x74) != g.ld32(g.ld32(msg + 4)))
        {
            retVoid(ctx);
            return;
        }
        call(rdram, ctx, runtime, 0x13C3F8u, {obj, frame.at(0)});
        const uint32_t handle = g.ld32(0x6BEEA8u);
        setReg(ctx, 2, 0x6C0000u); // the lui of the handle's address
        if (handle == g.ld32(0x701A70u))
        {
            retVoid(ctx);
            return;
        }
        setReg(ctx, 2, frame.at(0x40));
        if (g.ld32(handle) != 0)
        {
            g.st32(frame.at(0x40), handle);
            g.st32(frame.at(0x44), frame.at(0));
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x40)});
        }
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(obj + 0x44))
    {
        setReg(ctx, 2, g.ld32(obj + 0x6C));
        if (g.ld32(obj + 0x6C) == 0)
        {
            retVoid(ctx);
            return;
        }
        call(rdram, ctx, runtime, 0x14A140u, {obj});
        g.st32(obj + 0x68, 1);
        setReg(ctx, 2, 1);
        if (g.ld32(obj + 0x64) != 0)
        {
            call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
            call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
        }
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(obj + 0x4C))
    {
        g.st32(obj + 0x6C, 1);
        setReg(ctx, 2, 1);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0x54));
    if (id == g.ld32(obj + 0x54))
        g.st32(obj + 0x6C, 0);
    retVoid(ctx);
}
} // namespace fn_00149ef8

// ===== 0x14A000 ReadRecords_14A000 (was 0014a000_ReadRecords_14A000.cpp) =====
// 0x14A000 ReadRecords_14A000(obj, x): the record reader as in
// ReadRecords_10B550 (records from func_1FC700 (0x1FC700)(&cursor, x, *0x6BEEC0) after func_13BF68 (0x13BF68)(obj,
// x)):
// kinds 0-2 give func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0x4C / + 0x54 / + 0x44, r + 8, 0), kind 3 func_1FF380
// (0x1FF380)(obj + 0x5C, r + 8, 0), kinds 4-6 the flags +0x64, +0x6C, +0x70 (r->+8 != 0), kind 7 nothing
#include "ps2x_decomp.h"
namespace fn_0014a000 {
PS2X_DECOMP(0x14A000, ReadRecords_14A000, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6BEEC0u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x691A50
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x4C, r + 8, 0});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x54, r + 8, 0});
                break;
            case 2:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, r + 8, 0});
                break;
            case 3:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x5C, r + 8, 0});
                break;
            case 4:
                g.st32(obj + 0x64, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 5:
                g.st32(obj + 0x6C, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 6:
                g.st32(obj + 0x70, g.ld32(r + 8) != 0 ? 1u : 0u);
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
} // namespace fn_0014a000

// ===== 0x14A140 Release_14A140 (was 0014a140_Release_14A140.cpp) =====
// 0x14A140 Release_14A140(obj): func_17B138 (0x17B138)(*0x33870C, obj, obj->+0x74), func_17B0A8
// (0x17B0A8) with the same when +0x70 is set; then when the short +0x62 is above 0 the sound {obj->+0x5C, 0} on the
// stack is stopped (func_1FF460 (0x1FF460)) and when the short at 0x6BEEB6 is above 0 the sound {*0x6BEEB0, obj},
// each
// unless the handle is the "none" handle *0x701A70 or its word +0 is 0
#include "ps2x_decomp.h"
namespace fn_0014a140 {
PS2X_DECOMP(0x14A140, Release_14A140, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x17B138u, {g.ld32(0x33870Cu), obj, g.ld32(obj + 0x74)});
    if (g.ld32(obj + 0x70) != 0)
        call(rdram, ctx, runtime, 0x17B0A8u, {g.ld32(0x33870Cu), obj, g.ld32(obj + 0x74)});
    setReg(ctx, 2, 0x700000u);
    if (static_cast<int16_t>(g.ld16(obj + 0x62)) > 0)
    {
        const uint32_t handle = g.ld32(obj + 0x5C);
        g.st32(frame.at(0), handle);
        g.st32(frame.at(4), 0);
        if (handle != g.ld32(0x701A70u))
        {
            setReg(ctx, 2, g.ld32(handle));
            if (g.ld32(handle) != 0)
                call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    setReg(ctx, 2, 0x700000u);
    if (static_cast<int16_t>(g.ld16(0x6BEEB6u)) <= 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t handle = g.ld32(0x6BEEB0u);
    g.st32(frame.at(4), obj);
    g.st32(frame.at(0), handle);
    if (handle != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(handle));
        if (g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    }
    retVoid(ctx);
}
} // namespace fn_0014a140

// ===== 0x14A208 StaticInit_14A208 (was 0014a208_StaticInit_14A208.cpp) =====
// 0x14A208 StaticInit_14A208(init, which): the set-up / tear-down of a group of globals, only for which 0xFFFF: with
// init set, the members 0x6BEEA0 .. 0x6BEEB8 set up (func_1FEF98 (0x1FEF98)), *0x6BEEC0 = func_1FC9A8
// (0x1FC9A8)(0x691AD8) and func_1FE1A8 (0x1FE1A8)(0x6BEEC8, 0x691AD8, 0x14A2F0, 0x78); with init 0, func_1FD730
// (0x1FD730)(0x6BEEC8, 2) and the member destructors func_1FEFB0 (0x1FEFB0)(member, 2) in reverse order
#include "ps2x_decomp.h"
namespace fn_0014a208 {
PS2X_DECOMP(0x14A208, StaticInit_14A208, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t init = arg(ctx, 0);
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    if (init != 0)
    {
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6BEEA0u});
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6BEEA8u});
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6BEEB0u});
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6BEEB8u});
        g.st32(0x6BEEC0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x691AD8u}));
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BEEC8u, 0x691AD8u, 0x14A2F0u, 0x78});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FD730u, {0x6BEEC8u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BEEB8u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BEEB0u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BEEA8u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BEEA0u, 2});
    }
    retVoid(ctx);
}
} // namespace fn_0014a208

// ===== 0x14A2F0 New14A338_14A2F0 (was 0014a2f0_New14A338_14A2F0.cpp) =====
// 0x14A2F0 New14A338_14A2F0(owner): allocates 0x78 bytes (func_2023C0 (0x2023C0)(0x78, 2)),
// constructs it with func_14A338 (0x14A338)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0014a2f0 {
PS2X_DECOMP(0x14A2F0, New14A338_14A2F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x78, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x14A338u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0014a2f0

// ===== 0x14A338 Construct_14A338 (was 0014a338_Construct_14A338.cpp) =====
// 0x14A338 Construct_14A338(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj), vtables
// +0x3C = 0x691AB8 and +0x34 = 0x691A70, the members at +0x44, +0x4C, +0x54, +0x5C set up (func_1FEF98 (0x1FEF98)),
// +0x68 = +0x70 = 0, +0x6C = +0x64 = 1, +0x74 = -1; the globals 0x6BEEA0, 0x6BEEA8, 0x6BEEB0 set up with func_1FE690
// (0x1FE690)(at, 0x6919F0 / 0x691A08 / 0x691A18, 0 / 0 / 0x691A30), and the first registered on obj + 0x38
// (func_1FF260 (0x1FF260)(.., 0, 0x8000)); returns obj
#include "ps2x_decomp.h"
namespace fn_0014a338 {
PS2X_DECOMP(0x14A338, Construct_14A338, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x691AB8u);
    g.st32(o + 0x34, 0x691A70u);
    for (const uint32_t at : {0x44u, 0x4Cu, 0x54u, 0x5Cu})
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    g.st32(o + 0x68, 0);
    g.st32(o + 0x70, 0);
    g.st32(o + 0x6C, 1);
    g.st32(o + 0x74, 0xFFFFFFFFu);
    g.st32(o + 0x64, 1);
    setReg(ctx, 2, 0xFFFFFFFFu);
    setReg(ctx, 3, 1);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEEA0u, 0x6919F0u, 0});
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6BEEA0u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEEA8u, 0x691A08u, 0});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEEB0u, 0x691A18u, 0x691A30u});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0014a338

// ===== 0x14A420 CallIncFieldBCEx_14A420 (was 0014a420_CallIncFieldBCEx_14A420.cpp) =====
// 0x14A420 CallIncFieldBCEx_14A420(obj): res = IncFieldBC (0x178E40)(obj->+0xC, obj), then obj->+0x74 = res; returns
// what that returns
#include "ps2x_decomp.h"
namespace fn_0014a420 {
PS2X_DECOMP(0x14A420, CallIncFieldBCEx_14A420, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    setReg64(ctx, 5, objWhole);
    const uint32_t res = call(rdram, ctx, runtime, 0x178E40u, {g.ld32(obj + 0xC)});
    g.st32(obj + 0x74, res);
    retVoid(ctx);
}
} // namespace fn_0014a420

// ===== 0x14A450 StaticConstructors_14A450 (was 0014a450_StaticConstructors_14A450.cpp) =====
// 0x14A450 StaticConstructors_14A450(): runs the static constructors of one source file: func_14A208 (0x14A208)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0014a450 {
PS2X_DECOMP(0x14A450, StaticConstructors_14A450, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x14A208u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0014a450

// ===== 0x14A470 StaticDestructors_14A470 (was 0014a470_StaticDestructors_14A470.cpp) =====
// 0x14A470 StaticDestructors_14A470(): runs the static destructors of one source file: func_14A208 (0x14A208)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0014a470 {
PS2X_DECOMP(0x14A470, StaticDestructors_14A470, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x14A208u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0014a470

// ===== 0x14A490 Construct_14A490 (was 0014a490_Construct_14A490.cpp) =====
// 0x14A490 Construct_14A490(obj): names the object: the id string func_139120 (0x139120)(13) is looked up in
// the table func_1F48D0 (0x1F48D0) gives (func_1F4F58 (0x1F4F58)(table, 0x691B98, 0), then func_1F4D48
// (0x1F4D48)(entry,
// id, &n)); the name is printed with func_313F10 (0x313F10)(buf, 0x691B68, *0x3384E0, place, func_139108
// (0x139108)(n))
// where place is func_1390E8 (0x1390E8)(obj + 0x54) when +0x58 is set, else func_1391C0 (0x1391C0)(); +0x48 =
// func_206D58 (0x206D58)(buf, 0); the messages 0x6BEED0 (registered by func_1FF260 (0x1FF260) only when +0x64 is 0),
// 0x6BEED8 and 0x6BEEE0 get their names (func_1FE690 (0x1FE690)), and 0x6BEEA0 and 0x6BEEE0 are registered on obj +
// 0x38; last func_1FE088 (0x1FE088)(+0x48, 0); returns what that returns
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_0014a490 {
PS2X_DECOMP(0x14A490, Construct_14A490, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x460);
    const uint32_t buf = frame.at(0), n = frame.at(0x400);
    g.st32(n, 0);
    const uint32_t id = call(rdram, ctx, runtime, 0x139120u, {0xD});
    const uint32_t table = call(rdram, ctx, runtime, 0x1F48D0u);
    if (table != 0)
    {
        const uint32_t entry = call(rdram, ctx, runtime, 0x1F4F58u, {table, 0x691B98u, 0});
        if (entry != 0)
            call(rdram, ctx, runtime, 0x1F4D48u, {entry, id, n});
    }
    const uint32_t prefix = g.ld32(0x3384E0u);
    if (g.ld32(obj + 0x58) != 0)
    {
        const uint32_t number = call(rdram, ctx, runtime, 0x139108u, {g.ld32(n)});
        const uint32_t place = call(rdram, ctx, runtime, 0x1390E8u, {obj + 0x54});
        call(rdram, ctx, runtime, 0x313F10u, {buf, 0x691B68u, prefix, place, number});
    }
    else
    {
        const uint32_t number = call(rdram, ctx, runtime, 0x139108u, {g.ld32(n)});
        const uint32_t place = call(rdram, ctx, runtime, 0x1391C0u); // a0 still holds n
        call(rdram, ctx, runtime, 0x313F10u, {buf, 0x691B68u, prefix, place, number});
    }
    g.st32(obj + 0x48, call(rdram, ctx, runtime, 0x206D58u, {buf, 0}));
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEED0u, 0x691BA8u, 0});
    if (g.ld32(obj + 0x64) == 0)
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6BEED0u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEED8u, 0x691BC0u, 0});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6BEEA0u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEEE0u, 0x691BD8u, 0});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6BEEE0u, 0, 0x8000});
    (static_cast<void>(call(rdram, ctx, runtime, 0x1FE088u, {g.ld32(obj + 0x48), 0})), retVoid(ctx));
}
} // namespace fn_0014a490

// ===== 0x14A658 OnMessage_14A658 (was 0014a658_OnMessage_14A658.cpp) =====
// 0x14A658 OnMessage_14A658(obj, msg): func_13C2F0 (0x13C2F0)(obj, msg) first; then by the message type: *0x6BEED0
// makes obj the current scene (*0x3384DC = obj, *0x3384D8 = +0x54 or func_139138 (0x139138)(0x3384D8)), sends
// *0x6BEED8
// (obj + 0x44) and, when the saved state 0x6BEEF0 is marked (+0x40), sends *0x6BEEA8 (0x6BEEF0) and clears the mark;
// *0x6BEEA0 with *msg->+4 = -1 answers with the state (the saved copy when marked, else func_13C3F8 (0x13C3F8)) to
// *0x6BEEA8; *0x6BEEE0 (only for the current scene) and +0x5C run func_14AFA8 (0x14AFA8); *0x6F8900 reloads the scene
// (ReloadScene_14A9F0); func_1FF460 (0x1FF460) sends
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_0014a658 {
PS2X_DECOMP(0x14A658, OnMessage_14A658, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    const uint32_t buf = frame.at(0), msg2 = frame.at(0x10), state = frame.at(0x20);
    const uint32_t saved = 0x6BEEF0u, marked = saved + 0x40;
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    const uint32_t type = g.ld32(msg);
    if (type == g.ld32(0x6BEED0u))
    {
        g.st32(0x3384DCu, obj);
        if (g.ld32(obj + 0x58) != 0)
            g.st32(0x3384D8u, g.ld32(obj + 0x54));
        else
            call(rdram, ctx, runtime, 0x139138u, {0x3384D8u});
        const uint32_t loaded = g.ld32(0x6BEED8u);
        g.st32(buf + 4, obj + 0x44);
        g.st32(buf, loaded);
        if (loaded != g.ld32(0x701A70u) && g.ld32(loaded) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {buf, loaded});
        if (g.ld32(marked) == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t shown = g.ld32(0x6BEEA8u);
        if (shown != g.ld32(0x701A70u) && g.ld32(shown) != 0)
        {
            g.st32(msg2, shown);
            g.st32(msg2 + 4, saved);
            call(rdram, ctx, runtime, 0x1FF460u, {msg2, saved});
        }
        g.st32(marked, 0);
        ret(ctx, saved);
        return;
    }
    if (type == g.ld32(0x6BEEA0u))
    {
        const uint32_t asked = g.ld32(msg + 4);
        if (g.ld32(asked) != 0xFFFFFFFFu)
        {
            ret(ctx, asked);
            return;
        }
        if (g.ld32(marked) != 0)
        {
            for (uint32_t i = 0; i < 0x40; i += 4)
                g.st32(state + i, g.ld32(saved + i));
            setReg64(ctx, 6, g.ld64(saved + 0x28)); // left in a2 by the 64-bit copy
            setReg(ctx, 7, saved);
            g.st32(marked, 0);
        }
        else
        {
            call(rdram, ctx, runtime, 0x13C3F8u, {obj, state});
        }
        const uint32_t shown = g.ld32(0x6BEEA8u);
        uint32_t v0 = 0x6C0000u;
        if (shown != g.ld32(0x701A70u))
        {
            v0 = g.ld32(shown);
            if (v0 != 0)
            {
                g.st32(buf, shown);
                g.st32(buf + 4, state);
                v0 = call(rdram, ctx, runtime, 0x1FF460u, {buf, shown});
            }
        }
        ret(ctx, v0);
        return;
    }
    if (type == g.ld32(0x6BEEE0u))
    {
        if (obj != g.ld32(0x3384DCu))
        {
            ret(ctx, 0x340000u);
            return;
        }
        (static_cast<void>(call(rdram, ctx, runtime, 0x14AFA8u, {obj})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(obj + 0x5C))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x14AFA8u, {obj})), retVoid(ctx));
        return;
    }
    if (type != g.ld32(0x6F8900u))
    {
        ret(ctx, 0x700000u);
        return;
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x14A9F0u, {obj})), retVoid(ctx));
}
} // namespace fn_0014a658

// ===== 0x14A8B0 ReadRecords_14A8B0 (was 0014a8b0_ReadRecords_14A8B0.cpp) =====
// 0x14A8B0 ReadRecords_14A8B0(obj, x): the record reader as in
// ReadRecords_10B550 (records from func_1FC700 (0x1FC700)(&cursor, x, *0x6BEF40) after func_13BF68 (0x13BF68)(obj,
// x)):
// kinds 0 and 2 copy r->+8 to +0x4C / +0x54, kind 1 sets +0x50 = func_206D58 (0x206D58)(r + 8, 0), kinds 3 and 5 the
// flags +0x58 / +0x64 (r->+8 != 0), kind 4 func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0x5C, r + 8, 0)
#include "ps2x_decomp.h"
namespace fn_0014a8b0 {
PS2X_DECOMP(0x14A8B0, ReadRecords_14A8B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6BEF40u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x691BF0
            {
            case 0:
                g.st32(obj + 0x4C, g.ld32(r + 8));
                break;
            case 1:
                g.st32(obj + 0x50, call(rdram, ctx, runtime, 0x206D58u, {r + 8, 0}));
                break;
            case 2:
                g.st32(obj + 0x54, g.ld32(r + 8));
                break;
            case 3:
                g.st32(obj + 0x58, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 4:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x5C, r + 8, 0});
                break;
            case 5:
                g.st32(obj + 0x64, g.ld32(r + 8) != 0 ? 1u : 0u);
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
} // namespace fn_0014a8b0

// ===== 0x14A9F0 ReloadScene_14A9F0 (was 0014a9f0_ReloadScene_14A9F0.cpp) =====
// 0x14A9F0 ReloadScene_14A9F0(obj): only while +0x68 is set: the name is built with func_313F10 (0x313F10)(buf,
// 0x691B68, *0x3384E0, name, number), where the number is func_139108 (0x139108)(n), n from func_1F4D48
// (0x1F4D48)(the
// 0x691B98 entry of func_1F48D0 (0x1F48D0), func_139120 (0x139120)(0xD)), and the name func_1390E8 (0x1390E8)(obj +
// 0x54)
// when +0x58 is set, else func_1391C0 (0x1391C0); the file func_206D58 (0x206D58)(buf, 0) replaces +0x48
// (func_1FE118,
// func_204108, func_1FD0E0, func_2012A0, func_2022E0 on the old one, func_1FE088 (0x1FE088)(new, 0)) unless
// func_197160
// (0x197160) says it is the same, when it is just released; +0x50 is released, +0x4C = +0x50 = 0, *0x3384DC = obj,
// *0x3384D8 = +0x54 (or func_139138 (0x139138)(0x3384D8)); the messages *0x6BEED8 (obj + 0x44) and *0x6BEEA8 (+0x40 +
// 0x10) are sent (func_1FF460 (0x1FF460)); +0x68 = 0, func_1FEC30 (0x1FEC30)(obj + 0x38, 0x6F8900), func_1F0C28
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_0014a9f0 {
PS2X_DECOMP(0x14A9F0, ReloadScene_14A9F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x460);
    const uint32_t buf = frame.at(0), msg = frame.at(0x10), out = frame.at(0x400);
    if (g.ld32(obj + 0x68) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(out, 0);
    const uint32_t kind = call(rdram, ctx, runtime, 0x139120u, {0xD});
    uint32_t table = call(rdram, ctx, runtime, 0x1F48D0u);
    if (table != 0)
    {
        const uint32_t entry = call(rdram, ctx, runtime, 0x1F4F58u, {table, 0x691B98u, 0});
        if (entry != 0)
            call(rdram, ctx, runtime, 0x1F4D48u, {entry, kind, out});
    }
    const uint32_t prefix = g.ld32(0x3384E0u);
    uint32_t number = 0, name = 0;
    if (g.ld32(obj + 0x58) != 0)
    {
        number = call(rdram, ctx, runtime, 0x139108u, {g.ld32(out)});
        if (obj + 0x54 != 0)
            name = call(rdram, ctx, runtime, 0x1390E8u, {obj + 0x54});
        else
            name = call(rdram, ctx, runtime, 0x1391C0u);
    }
    else
    {
        number = call(rdram, ctx, runtime, 0x139108u, {g.ld32(out)});
        name = call(rdram, ctx, runtime, 0x1391C0u);
    }
    call(rdram, ctx, runtime, 0x313F10u, {buf, 0x691B68u, prefix, name, number});
    const uint32_t file = call(rdram, ctx, runtime, 0x206D58u, {buf, 0});
    if (call(rdram, ctx, runtime, 0x197160u, {file, g.ld32(obj + 0x48)}) == 0)
    {
        call(rdram, ctx, runtime, 0x1FE118u, {g.ld32(obj + 0x48)});
        call(rdram, ctx, runtime, 0x204108u, {0});
        call(rdram, ctx, runtime, 0x1FD0E0u, {0});
        call(rdram, ctx, runtime, 0x2012A0u);
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x48)});
        g.st32(obj + 0x48, file);
        call(rdram, ctx, runtime, 0x1FE088u, {file, 0});
    }
    else
    {
        call(rdram, ctx, runtime, 0x2022E0u, {file});
    }
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x50)});
    g.st32(obj + 0x50, 0);
    g.st32(obj + 0x4C, 0);
    g.st32(0x3384DCu, obj);
    if (g.ld32(obj + 0x58) != 0)
        g.st32(0x3384D8u, g.ld32(obj + 0x54));
    else
        call(rdram, ctx, runtime, 0x139138u, {0x3384D8u});
    const uint32_t loaded = g.ld32(0x6BEED8u);
    g.st32(buf + 4, obj + 0x44);
    g.st32(buf, loaded);
    if (loaded != g.ld32(0x701A70u) && g.ld32(loaded) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {buf, loaded});
    const uint32_t shown = g.ld32(0x6BEEA8u), where = g.ld32(obj + 0x40) + 0x10;
    setReg(ctx, 5, where);
    if (shown != g.ld32(0x701A70u) && g.ld32(shown) != 0)
    {
        g.st32(msg, shown);
        g.st32(msg + 4, where);
        call(rdram, ctx, runtime, 0x1FF460u, {msg, where});
    }
    g.st32(obj + 0x68, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8900u});
    (static_cast<void>(call(rdram, ctx, runtime, 0x1F0C28u)), retVoid(ctx));
}
} // namespace fn_0014a9f0

// ===== 0x14AC38 StaticInit_14AC38 (was 0014ac38_StaticInit_14AC38.cpp) =====
// 0x14AC38 StaticInit_14AC38(init, which): the set-up / tear-down of a group of globals, only for which
// 0xFFFF: with init set, the members 0x6BEED0, 0x6BEED8, 0x6BEEE0 set up (func_1FEF98 (0x1FEF98)), *0x6BEF30 = 0,
// *0x6BEF40 = func_1FC9A8 (0x1FC9A8)(0x691C70) and func_1FE1A8 (0x1FE1A8)(0x6BEF48, 0x691C70, 0x14AD08, 0x6C); with
// init 0, func_1FD730 (0x1FD730)(0x6BEF48, 2) and the member destructors func_1FEFB0 (0x1FEFB0)(member, 2) in reverse
// order
#include "ps2x_decomp.h"
namespace fn_0014ac38 {
PS2X_DECOMP(0x14AC38, StaticInit_14AC38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t init = arg(ctx, 0);
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    if (init != 0)
    {
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6BEED0u});
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6BEED8u});
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6BEEE0u});
        g.st32(0x6BEF30u, 0);
        g.st32(0x6BEF40u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x691C70u}));
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BEF48u, 0x691C70u, 0x14AD08u, 0x6C});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FD730u, {0x6BEF48u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BEEE0u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BEED8u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BEED0u, 2});
    }
    retVoid(ctx);
}
} // namespace fn_0014ac38

// ===== 0x14AD08 New14AD58_14AD08 (was 0014ad08_New14AD58_14AD08.cpp) =====
// 0x14AD08 New14AD58_14AD08(owner): allocates 0x6C bytes (func_2023C0 (0x2023C0)(0x6C, 2)),
// constructs it with func_14AD58 (0x14AD58)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0014ad08 {
PS2X_DECOMP(0x14AD08, New14AD58_14AD08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x6C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x14AD58u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0014ad08

// ===== 0x14AD58 Construct_14AD58 (was 0014ad58_Construct_14AD58.cpp) =====
// 0x14AD58 Construct_14AD58(obj, x): a constructor: the base constructor func_13C168 (0x13C168)(obj, x),
// vtables +0x3C = 0x691C08 and +0x34 = 0x691C28, the member at +0x5C set up (func_1FEF98 (0x1FEF98)), +0x44 = x,
// +0x48, +0x50, +0x54, +0x58, +0x64, +0x68 = 0, then func_107A18 (0x107A18)(0x691B70) when func_1FE2A8 (0x1FE2A8)(x)
// is nonzero; returns obj
#include "ps2x_decomp.h"
namespace fn_0014ad58 {
PS2X_DECOMP(0x14AD58, Construct_14AD58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), x = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(o + 0x3C, 0x691C08u);
    g.st32(o + 0x34, 0x691C28u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x5C});
    g.st32(o + 0x44, x);
    for (const uint32_t at : {0x48u, 0x50u, 0x54u, 0x58u, 0x64u, 0x68u})
        g.st32(o + at, 0);
    if (call(rdram, ctx, runtime, 0x1FE2A8u, {x}) != 0)
        call(rdram, ctx, runtime, 0x107A18u, {0x691B70u});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0014ad58

// ===== 0x14ADE8 Destruct_14ADE8 (was 0014ade8_Destruct_14ADE8.cpp) =====
// 0x14ADE8 Destruct_14ADE8(obj, x): the destructor body: the two vtables 0x691C28 (+0x34) and 0x691C08 (+0x3C)
// go back in, *0x3384DC is cleared when it is obj, func_1FE118 (0x1FE118)(+0x48), func_2022E0 (0x2022E0) for +0x48
// and +0x50, the listeners are taken off with func_1FEC30 (0x1FEC30)(obj + 0x38, it) and freed with func_1FEB08
// (0x1FEB08), func_1FEFB0 (0x1FEFB0)(obj + 0x5C, 2), then the base destructor func_13C210 (0x13C210)(obj, x)
#include "ps2x_decomp.h"
namespace fn_0014ade8 {
PS2X_DECOMP(0x14ADE8, Destruct_14ADE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    g.st32(obj + 0x34, 0x691C28u);
    g.st32(obj + 0x3C, 0x691C08u);
    if (g.ld32(0x3384DCu) == obj)
        g.st32(0x3384DCu, 0);
    const uint32_t list = obj + 0x38, own = obj + 0x5C;
    call(rdram, ctx, runtime, 0x1FE118u, {g.ld32(obj + 0x48)});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x48)});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x50)});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6BEED0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BEED0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BEED8u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6BEEA0u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6BEEE0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BEEE0u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, own});
    call(rdram, ctx, runtime, 0x1FEB08u, {own});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8878u});
    call(rdram, ctx, runtime, 0x1FEFB0u, {own, 2});
    call(rdram, ctx, runtime, 0x13C210u, {obj, x});
    retVoid(ctx);
}
} // namespace fn_0014ade8

// ===== 0x14AF08 SetCamera6BEEF0 (was 0014af08_SetCamera6BEEF0.cpp) =====
// 0x14AF08 SetCamera6BEEF0(obj): copies 64 bytes from p to 0x6BEEF0, sets 0x6BEF30 = 1 and 0x3384D8 = 0 (v0 keeps the
// upper half of an address).
#include "ps2x_decomp.h"
namespace fn_0014af08 {
PS2X_DECOMP(0x14AF08, SetCamera6BEEF0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t t1 = g.ldu64(obj);
    const uint64_t t2 = g.ldu64(obj + 8);
    const uint64_t t3 = g.ldu64(obj + 0x10);
    g.stu64(0x6BEEF0u, t1);
    g.stu64(0x6BEEF8u, t2);
    g.stu64(0x6BEF00u, t3);
    const uint64_t t4 = g.ldu64(obj + 0x18);
    const uint64_t t5 = g.ldu64(obj + 0x20);
    const uint64_t t6 = g.ldu64(obj + 0x28);
    g.stu64(0x6BEF08u, t4);
    g.stu64(0x6BEF10u, t5);
    g.stu64(0x6BEF18u, t6);
    const uint64_t t7 = g.ldu64(obj + 0x30);
    const uint64_t t8 = g.ldu64(obj + 0x38);
    g.stu64(0x6BEF20u, t7);
    g.stu64(0x6BEF28u, t8);
    g.st32(0x6BEF30u, 1);
    g.st32(0x3384D8u, 0);
    ret(ctx, 0x6C0000u);
}
} // namespace fn_0014af08

// ===== 0x14AFA8 Start_14AFA8 (was 0014afa8_Start_14AFA8.cpp) =====
// 0x14AFA8 Start_14AFA8(obj): obj->+0x68 = 1, func_1FF260 (0x1FF260)(obj + 0x38, 0x6F8900, 0, 0xFFFF), then
// with s = func_1D8030 (0x1D8030)()->+0x14 when set: method 0x38 of obj's vtable at +0x34 with (s->+0x40 + 0x10) and
// func_1FC840 (0x1FC840)(s + 4)
#include "ps2x_decomp.h"
namespace fn_0014afa8 {
PS2X_DECOMP(0x14AFA8, Start_14AFA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x68, 1);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8900u, 0, 0xFFFF});
    const uint32_t r = call(rdram, ctx, runtime, 0x1D8030u);
    const uint32_t sub = g.ld32(r + 0x14);
    if (sub == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
    const uint32_t method = g.ld32(vtable + 0x3C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, g.ld32(sub + 0x40) + 0x10});
    call(rdram, ctx, runtime, 0x1FC840u, {sub + 4});
    retVoid(ctx);
}
} // namespace fn_0014afa8

// ===== 0x14B028 StaticConstructors_14B028 (was 0014b028_StaticConstructors_14B028.cpp) =====
// 0x14B028 StaticConstructors_14B028(): runs the static constructors of one source file: func_14AC38 (0x14AC38)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0014b028 {
PS2X_DECOMP(0x14B028, StaticConstructors_14B028, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x14AC38u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0014b028

// ===== 0x14B048 StaticDestructors_14B048 (was 0014b048_StaticDestructors_14B048.cpp) =====
// 0x14B048 StaticDestructors_14B048(): runs the static destructors of one source file: func_14AC38 (0x14AC38)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0014b048 {
PS2X_DECOMP(0x14B048, StaticDestructors_14B048, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x14AC38u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0014b048

// ===== 0x14B068 Construct_14B068 (was 0014b068_Construct_14B068.cpp) =====
// 0x14B068 Construct_14B068(obj, x): the base constructor func_149640 (0x149640)(obj, x), +0x50 = x, the vtables
// 0x691D10 (+0x3C) and 0x691D30 (+0x34), +0x54/+0x58/+0x60/+0x64/+0x68 = 0, +0x5C = obj, obj listens for 0x6BF898 and
// 0x6BF8A0; when func_1FE2A8 (0x1FE2A8)(x) agrees, func_107A18 (0x107A18)(0x691CE8, name) with the name of x's last
// record of kind 0 (func_1FC700 (0x1FC700)(&cursor, x, *0x6BEF50); 0x691CE0 by default); then it listens for 0x6F8880
// and the first one (*0x3384E8) also for 0x6F8888; returns obj
#include "ps2x_decomp.h"
namespace fn_0014b068 {
PS2X_DECOMP(0x14B068, Construct_14B068, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x149640u, {obj, x});
    g.st32(obj + 0x54, 0);
    g.st32(obj + 0x64, 0);
    g.st32(obj + 0x68, 0);
    g.st32(obj + 0x50, x);
    g.st32(obj + 0x3C, 0x691D10u);
    g.st32(obj + 0x34, 0x691D30u);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6BF898u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6BF8A0u, 0, 0x8000});
    g.st32(obj + 0x60, 0);
    g.st32(obj + 0x58, 0);
    g.st32(obj + 0x5C, obj);
    if (call(rdram, ctx, runtime, 0x1FE2A8u, {x}) != 0)
    {
        uint32_t name = 0x691CE0u;
        call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6BEF50u)});
        while (g.ld32(g.ld32(cursor)) != 0)
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 0)
                name = r + 8;
            setReg(ctx, 7, r + 8);
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        }
        call(rdram, ctx, runtime, 0x107A18u, {0x691CE8u, name});
    }
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    if (g.ld32(0x3384E8u) == 0)
    {
        g.st32(0x3384E8u, obj);
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8888u, 0, 0});
    }
    ret(ctx, obj);
}
} // namespace fn_0014b068

// ===== 0x14B1E8 CheckNearby_14B1E8 (was 0014b1e8_CheckNearby_14B1E8.cpp) =====
// 0x14B1E8 CheckNearby_14B1E8(obj): when the name +0x48 is empty or the value found for it (func_1F48D0
// (0x1F48D0)(), func_1F4F58 (0x1F4F58)(.., *0x3384E4, 0), func_1F4D20 (0x1F4D20)(.., name, &value)) equals +0x4C: the
// player's target (func_1D8030 (0x1D8030)()->+0x14) with the reach r = (+0xC)->+0x100 + 2: while not engaged (+0x64
// and
// *0x3384EC clear, func_1A47B0 (0x1A47B0)()->+8 below 3) a target within (r + 6)^2 but beyond r^2 (func_126F20
// (0x126F20) from func_13C308 (0x13C308)(obj)) engages (func_14B7A0 (0x14B7A0), +0x64 = *0x3384EC = 1); once engaged,
// a
// target beyond (r + 6)^2 of +0x68 (func_13C330 (0x13C330)) disengages (func_14B760 (0x14B760), +0x64 = 0). Returns
// what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0014b1e8 {
PS2X_DECOMP(0x14B1E8, CheckNearby_14B1E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t at = frame.at(0), value = frame.at(0x10);
    const uint32_t name = g.ld32(obj + 0x48);
    if (name != 0 && static_cast<int8_t>(g.ld8(name)) != 0)
    {
        g.st32(value, 0);
        const uint32_t table = g.ld32(0x3384E4u);
        uint32_t found = call(rdram, ctx, runtime, 0x1F48D0u);
        if (found != 0)
            found = call(rdram, ctx, runtime, 0x1F4F58u, {found, table, 0});
        if (found != 0)
            found = call(rdram, ctx, runtime, 0x1F4D20u, {found, name, value}) != 0 ? 1 : 0;
        if (found == 0)
        {
            ret(ctx, g.ld32(value));
            return;
        }
        const uint32_t diff = g.ld32(value) ^ g.ld32(obj + 0x4C);
        if (diff != 0)
        {
            setReg(ctx, 3, 0);
            ret(ctx, diff);
            return;
        }
    }
    const float reach = g.ldf(g.ld32(obj + 0xC) + 0x100);
    const uint32_t target = g.ld32(call(rdram, ctx, runtime, 0x1D8030u) + 0x14);
    const uint32_t engaged = g.ld32(obj + 0x64);
    if (engaged == 0)
    {
        if (g.ld32(0x3384ECu) != 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t state = call(rdram, ctx, runtime, 0x1A47B0u);
        if (g.ld32(state + 8) >= 3)
        {
            ret(ctx, 0);
            return;
        }
        if (target == 0)
        {
            setReg(ctx, 5, at); // a1: set in the branch's delay slot
            ret(ctx, state);
            return;
        }
        call(rdram, ctx, runtime, 0x13C308u, {obj, at});
        const uint32_t v0 = call(rdram, ctx, runtime, 0x126F20u, {target, at});
        ctx->f[2] = ctx->f[0];
        ctx->f[1] = FPU_ADD_S(reach, 2.0f);
        ctx->f[0] = FPU_ADD_S(ctx->f[1], 6.0f);
        ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[0]);
        if (!setCC(ctx, FPU_C_OLE_S(ctx->f[2], ctx->f[0])))
        {
            ret(ctx, v0);
            return;
        }
        ctx->f[0] = FPU_MUL_S(ctx->f[1], ctx->f[1]);
        if (!setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[2])))
        {
            ret(ctx, v0);
            return;
        }
        call(rdram, ctx, runtime, 0x14B7A0u, {obj});
        g.st32(obj + 0x64, 1);
        g.st32(0x3384ECu, 1);
        ret(ctx, 1);
        return;
    }
    const uint32_t other = g.ld32(obj + 0x68);
    if (target == 0 || other == 0)
    {
        if (target != 0)
            setReg(ctx, 4, other);
        ret(ctx, engaged);
        return;
    }
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {other + 0x40});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(at + i, g.ld32(pos + i));
    setReg(ctx, 6, g.ld32(at + 8)); // a2: left by the copy
    const uint32_t v0 = call(rdram, ctx, runtime, 0x126F20u, {target, at});
    ctx->f[1] = FPU_ADD_S(reach, 2.0f);
    ctx->f[2] = 6.0f;
    ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[2]);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[1]);
    if (!setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[0])))
    {
        ret(ctx, v0);
        return;
    }
    call(rdram, ctx, runtime, 0x14B760u, {obj});
    g.st32(obj + 0x64, 0);
    retVoid(ctx);
}
} // namespace fn_0014b1e8

// ===== 0x14B3E0 ReadRecords_14B3E0 (was 0014b3e0_ReadRecords_14B3E0.cpp) =====
// 0x14B3E0 ReadRecords_14B3E0(obj, x): the base call func_1493E8 (0x1493E8)(obj, x), then func_1FC700
// (0x1FC700)(&cursor, x, *0x6BEF50) finds x's records; for each record r (until one with r->+0 = 0; the next is r +
// r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)): a record of kind 0 makes obj->+0x54 point at its text r + 8; at
// the end obj->+0x44 = 0
#include "ps2x_decomp.h"
namespace fn_0014b3e0 {
PS2X_DECOMP(0x14B3E0, ReadRecords_14B3E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x1493E8u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6BEF50u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 0)
                g.st32(obj + 0x54, r + 8);
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    g.st32(obj + 0x44, 0);
    ret(ctx, v0);
}
} // namespace fn_0014b3e0

// ===== 0x14B480 FileStatics_14B480 (was 0014b480_FileStatics_14B480.cpp) =====
// 0x14B480 FileStatics_14B480(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BEF50 = func_1FC9A8 (0x1FC9A8)(0x691D80) and the
// pool
// at 0x6BEF58 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x691D80, New14B068_14B4F8 (0x14B4F8), 0x6C));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0014b480 {
PS2X_DECOMP(0x14B480, FileStatics_14B480, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BEF50u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x691D80u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BEF58u, 0x691D80u, 0x14B4F8u, 0x6C});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BEF58u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0014b480

// ===== 0x14B4F8 New14B068_14B4F8 (was 0014b4f8_New14B068_14B4F8.cpp) =====
// 0x14B4F8 New14B068_14B4F8(owner): allocates 0x6C bytes (func_2023C0 (0x2023C0)(0x6C, 2)),
// constructs it with func_14B068 (0x14B068)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0014b4f8 {
PS2X_DECOMP(0x14B4F8, New14B068_14B4F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x6C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x14B068u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0014b4f8

// ===== 0x14B548 DestroyListener_14B548 (was 0014b548_DestroyListener_14B548.cpp) =====
// 0x14B548 DestroyListener_14B548(obj, flags): a destructor (in the vtables at 0x691D10 / 0x691D30; funcs2 starts it
// 2 words
// early at 0x14B540, a dead tail). Puts back its own vtables (+0x34, +0x3C), stops listening (ReleaseRef_1FEC30 on
// +0x38) for the refs 0x6BF898, 0x6BF8A0 and 0x6F8880, and for 0x6F8888 too while it is the current one *0x3384E8
// (then cleared); drops its key +0x50 (RemoveKey_1498A0) and goes on to the base destructor
// (SetVtablesAndCall_149750).
#include "ps2x_decomp.h"
namespace fn_0014b548 {
PS2X_DECOMP(0x14B548, DestroyListener_14B548, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t listener = obj + 0x38;
    setReg(ctx, 2, 0x691D30u);
    setReg(ctx, 3, 0x691D10u);
    g.st32(obj + 0x34, 0x691D30u);
    g.st32(obj + 0x3C, 0x691D10u);
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6BF898u});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6BF8A0u});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6F8880u});
    if (g.ld32(0x3384E8u) == obj)
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6F8888u});
        g.st32(0x3384E8u, 0);
    }
    call(rdram, ctx, runtime, 0x1498A0u, {g.ld32(obj + 0x50)});
    call(rdram, ctx, runtime, 0x149750u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_0014b548

// ===== 0x14B608 HandleMessage_14B608 (was 0014b608_HandleMessage_14B608.cpp) =====
// 0x14B608 HandleMessage_14B608(obj, msg): the base handler func_149780 (0x149780)(obj, msg); then by the id
// *msg, with the name s = obj->+0x54: *0x6BF898 -> func_1FE088 (0x1FE088)(s, 0) when s is set; *0x6BF8A0 ->
// func_1FE118 (0x1FE118)(s) when s is set; *0x6F8880 -> func_14B1E8 (0x14B1E8)(obj); *0x6F8888 -> *0x3384EC = 0
#include "ps2x_decomp.h"
namespace fn_0014b608 {
PS2X_DECOMP(0x14B608, HandleMessage_14B608, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x149780u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 2, 0x6C0000u);
    if (id == g.ld32(0x6BF898u))
    {
        if (g.ld32(obj + 0x54) != 0)
            call(rdram, ctx, runtime, 0x1FE088u, {g.ld32(obj + 0x54), 0});
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x700000u);
    if (id == g.ld32(0x6BF8A0u))
    {
        if (g.ld32(obj + 0x54) != 0)
            call(rdram, ctx, runtime, 0x1FE118u, {g.ld32(obj + 0x54)});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6F8880u))
    {
        call(rdram, ctx, runtime, 0x14B1E8u, {obj});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6F8888u))
    {
        setReg(ctx, 2, 0x340000u);
        g.st32(0x3384ECu, 0);
    }
    retVoid(ctx);
}
} // namespace fn_0014b608

// ===== 0x14B6C0 Attach_14B6C0 (was 0014b6c0_Attach_14B6C0.cpp) =====
// 0x14B6C0 Attach_14B6C0(obj, link): calls the function link->+0 (when set) with (obj, link->+8); with t =
// link->+4: t->+0x68 = obj - 0x44 (0 for no obj) when it is 0, then the 12 bytes at func_13C330 (0x13C330)(t) go to
// t->+0x68 + 0x2C40 and its +0x2D10 = 1
#include "ps2x_decomp.h"
namespace fn_0014b6c0 {
PS2X_DECOMP(0x14B6C0, Attach_14B6C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), link = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t fn = g.ld32(link);
    setReg(ctx, 2, fn);
    if (fn != 0)
        call(rdram, ctx, runtime, fn, {obj, g.ld32(link + 8)});
    const uint32_t t = g.ld32(link + 4);
    if (g.ld32(t + 0x68) == 0)
        g.st32(t + 0x68, obj != 0 ? obj - 0x44 : 0u);
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(link + 4)});
    g.stu64(frame.at(0), g.ldu64(pos));
    g.st32(frame.at(8), g.ld32(pos + 8));
    const uint32_t owner = g.ld32(g.ld32(link + 4) + 0x68);
    g.stu64(owner + 0x2C40, g.ldu64(frame.at(0)));
    g.st32(owner + 0x2C48, g.ld32(frame.at(8)));
    g.st32(owner + 0x2D10, 1);
    setReg(ctx, 4, 1);
    ret(ctx, owner);
}
} // namespace fn_0014b6c0

// ===== 0x14B760 ReleaseField68_14B760 (was 0014b760_ReleaseField68_14B760.cpp) =====
// 0x14B760 ReleaseField68_14B760(obj): when obj->+0x68 is set, func_1FC840 (0x1FC840)(it + 0x44) and
// obj->+0x68 = 0; returns what the call returned (v0 is left as it was when there was nothing)
#include "ps2x_decomp.h"
namespace fn_0014b760 {
PS2X_DECOMP(0x14B760, ReleaseField68_14B760, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t held = g.ld32(obj + 0x68);
    setReg(ctx, 4, held);
    if (held != 0)
    {
        call(rdram, ctx, runtime, 0x1FC840u, {held + 0x44});
        g.st32(obj + 0x68, 0);
    }
    retVoid(ctx);
}
} // namespace fn_0014b760

// ===== 0x14B798 DoNothing_14B798 (was 0014b798_DoNothing_14B798.cpp) =====
// 0x14B798 DoNothing_14B798(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0014b798 {
PS2X_DECOMP(0x14B798, DoNothing_14B798, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0014b798

// ===== 0x14B7A0 CallWithFields50Hook_14B7A0 (was 0014b7a0_CallWithFields50Hook_14B7A0.cpp) =====
// 0x14B7A0 CallWithFields50Hook_14B7A0(obj): func_1497A0 (0x1497A0)(obj->+0x54, obj->+0x50, 0x14B6C0,
// obj + 0x58, 0); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0014b7a0 {
PS2X_DECOMP(0x14B7A0, CallWithFields50Hook_14B7A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 8, 0);
    setReg(ctx, 4, g.ld32(obj + 0x54));
    setReg(ctx, 5, g.ld32(obj + 0x50));
    setReg(ctx, 6, 0x14B6C0u);
    setReg(ctx, 7, obj + 0x58);
    call(rdram, ctx, runtime, 0x1497A0u);
    retVoid(ctx);
}
} // namespace fn_0014b7a0

// ===== 0x14B7D8 StaticConstructors_14B7D8 (was 0014b7d8_StaticConstructors_14B7D8.cpp) =====
// 0x14B7D8 StaticConstructors_14B7D8(): runs the static constructors of one source file: func_14B480 (0x14B480)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0014b7d8 {
PS2X_DECOMP(0x14B7D8, StaticConstructors_14B7D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x14B480u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0014b7d8

// ===== 0x14B7F8 StaticDestructors_14B7F8 (was 0014b7f8_StaticDestructors_14B7F8.cpp) =====
// 0x14B7F8 StaticDestructors_14B7F8(): runs the static destructors of one source file: func_14B480 (0x14B480)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0014b7f8 {
PS2X_DECOMP(0x14B7F8, StaticDestructors_14B7F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x14B480u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0014b7f8

// ===== 0x14B818 StepFallingPoint (was 0014b818_StepFallingPoint.cpp) =====
// 0x14B818 StepFallingPoint(obj, p): p = {+4 index, +8 dt, +0xC an array of 16-byte velocities}: the
// velocity at the index loses 9.8 * dt in y, then obj->+4's position at +0x80 moves by velocity * dt and the index
// goes up by one; returns obj (the whole register; f0 = the new y)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0014b818 {
PS2X_DECOMP(0x14B818, StepFallingPoint, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t body = g.ld32(obj + 4);
    const float dt = g.ldf(p + 8);
    const uint32_t vel = g.ld32(p + 0xC) + (g.ld32(p + 4) << 4);
    const float fall = FPU_MUL_S(dt, asFloat(0x411CCCCDu));
    g.stf(vel + 4, FPU_SUB_S(g.ldf(vel + 4), fall));
    const float dt2 = g.ldf(p + 8);
    const uint32_t v = g.ld32(p + 0xC) + (g.ld32(p + 4) << 4);
    const float sx = FPU_MUL_S(g.ldf(v + 0), dt2);
    const float sy = FPU_MUL_S(g.ldf(v + 4), dt2);
    const float sz = FPU_MUL_S(g.ldf(v + 8), dt2);
    const float x = FPU_ADD_S(g.ldf(body + 0x80), sx);
    const float y = FPU_ADD_S(g.ldf(body + 0x84), sy);
    const float z = FPU_ADD_S(g.ldf(body + 0x88), sz);
    g.stf(body + 0x80, x);
    g.stf(body + 0x84, y);
    g.stf(body + 0x88, z);
    g.st32(p + 4, g.ld32(p + 4) + 1);
    ctx->f[0] = y;
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0014b818

// ===== 0x14B938 Construct_14B938 (was 0014b938_Construct_14B938.cpp) =====
// 0x14B938 Construct_14B938(obj): a constructor: vtable +4 = 0x691E48, +0 = 1, the parts at +8, +0x20,
// +0x38 set up (func_14CD08 (0x14CD08)), an empty loop of 8 turns, +0x50, +0x54, +0x150, +0x154 = 0, the blocks
// +0x60 (0x80 bytes), +0xE0 and +0x100 (0x20 bytes each) and +0x15C (12 bytes) cleared (memset 0x3124F4), +0x158 = 0,
// the message 0x6F8908 registered on obj (func_1FF260 (0x1FF260)(.., 0, 0x8000)), +0x120 = func_257830 (0x257830)
// (0x80); returns obj
#include "ps2x_decomp.h"
namespace fn_0014b938 {
PS2X_DECOMP(0x14B938, Construct_14B938, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 4, 0x691E48u);
    g.st32(o, 1);
    for (const uint32_t at : {8u, 0x20u, 0x38u})
        call(rdram, ctx, runtime, 0x14CD08u, {o + at});
    // the game's empty loop of 8 turns (an array of 8 members whose constructor does nothing), kept as it is;
    // volatile so the compiler keeps it
    for (volatile int32_t i = 6; i != -1; i = i - 1)
    {
    }
    setReg(ctx, 3, 0xFFFFFFFFu);
    g.st32(o + 0x50, 0);
    g.st32(o + 0x54, 0);
    g.st32(o + 0x150, 0);
    g.st32(o + 0x154, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {o + 0x60, 0, 0x80});
    call(rdram, ctx, runtime, 0x3124F4u, {o + 0xE0, 0, 0x20});
    call(rdram, ctx, runtime, 0x3124F4u, {o + 0x100, 0, 0x20});
    g.st32(o + 0x158, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {o + 0x15C, 0, 0xC});
    call(rdram, ctx, runtime, 0x1FF260u, {o, 0x6F8908u, 0, 0x8000});
    g.st32(o + 0x120, call(rdram, ctx, runtime, 0x257830u, {0x80}));
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0014b938

// ===== 0x14BA28 UpdateFadeOut_14BA28 (was 0014ba28_UpdateFadeOut_14BA28.cpp) =====
// 0x14BA28 UpdateFadeOut_14BA28(obj, dt): while a clump +0x20 is held its fade time +0x50 grows by dt. From 0.5 on
// it is let go: func_14D3D0 (0x14D3D0)(obj), RpClumpForAllAtomics_255168 (0x255168)(clump, 0x14CF08, {0, 0, obj +
// 0x100}),
// the +0x54 frames at +0xE0 are destroyed (RwFrameDestroy_226348 (0x226348)) and both lists cleared, then the 0x18
// bytes at
// +0x20 move to +0x38 and +0x20 is cleared. Before that the fade level is 1, falling as 1 - (t - 0.25) * 4 after
// 0.25;
// it goes to the atomics (0x255168 with 0x14B818 and {level, 0, dt, obj + 0x60}), to func_1DD808 (0x1DD808)(clump,
// level * 255) and, scaling the colour +0x124, to func_257128 (0x257128)(+0x120, colour). Then func_14BC58
// (0x14BC58)(obj,
// dt) and func_104738 (0x104738)(+0x14) when set.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0014ba28 {
PS2X_DECOMP(0x14BA28, UpdateFadeOut_14BA28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xA0);
    if (g.ld32(obj + 0x20) != 0)
    {
        const float half = 0.5f;
        ctx->f[0] = FPU_ADD_S(g.ldf(obj + 0x50), dt);
        g.stf(obj + 0x50, ctx->f[0]);
        if (setCC(ctx, FPU_C_OLE_S(half, ctx->f[0])))
        {
            const uint32_t walk = frame.at(0);
            call(rdram, ctx, runtime, 0x14D3D0u, {obj});
            g.st32(walk + 0, 0);
            g.st32(walk + 4, 0);
            g.st32(walk + 8, obj + 0x100);
            call(rdram, ctx, runtime, 0x255168u, {g.ld32(obj + 0x20), 0x14CF08u, walk});
            for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x54)); ++i)
            {
                call(rdram, ctx, runtime, 0x226348u, {g.ld32(obj + 0xE0 + 4 * i)});
                g.st32(obj + 0xE0 + 4 * i, 0);
                g.st32(obj + 0x100 + 4 * i, 0);
            }
            for (uint32_t i = 0; i < 0x18; i += 4)
                g.st32(obj + 0x38 + i, g.ld32(obj + 0x20 + i));
            call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x20, 0, 0x18});
        }
        else
        {
            const uint32_t fade = frame.at(0x10), colour = frame.at(0x20);
            const float quarter = 0.25f, one = 1.0f;
            g.st32(fade + 0xC, obj + 0x60);
            g.stf(fade + 8, dt);
            g.st32(fade + 4, 0);
            if (setCC(ctx, FPU_C_OLT_S(quarter, ctx->f[0])))
                g.stf(fade, FPU_SUB_S(one, FPU_MUL_S(FPU_SUB_S(ctx->f[0], quarter), 4.0f)));
            else
                g.stf(fade, one);
            call(rdram, ctx, runtime, 0x255168u, {g.ld32(obj + 0x20), 0x14B818u, fade});
            const int32_t alpha = cvtWS(FPU_MUL_S(g.ldf(fade), 255.0f));
            call(rdram, ctx, runtime, 0x1DD808u, {g.ld32(obj + 0x20), static_cast<uint32_t>(alpha)});
            for (uint32_t i = 0; i < 0x10; i += 4)
                g.st32(colour + i, g.ld32(obj + 0x124 + i));
            const float level = g.ldf(fade);
            for (uint32_t i = 0; i < 0x10; i += 4)
                g.stf(colour + i, FPU_MUL_S(g.ldf(colour + i), level));
            call(rdram, ctx, runtime, 0x257128u, {g.ld32(obj + 0x120), colour});
        }
    }
    ctx->f[12] = dt;
    uint32_t v0 = call(rdram, ctx, runtime, 0x14BC58u, {obj});
    const uint32_t owner = g.ld32(obj + 0x14);
    setReg(ctx, 4, owner);
    if (owner != 0)
        v0 = call(rdram, ctx, runtime, 0x104738u, {owner});
    ret(ctx, v0);
}
} // namespace fn_0014ba28

// ===== 0x14BC58 UpdateFalling_14BC58 (was 0014bc58_UpdateFalling_14BC58.cpp) =====
// 0x14BC58 UpdateFalling_14BC58(obj, f12 = dt): moves a thrown or dropped model (+8, its frame at model +4) while
// it falls (+0x150 set). On the first step (+0x154) it starts from the player's position (Addr6F8948_1D8030
// (0x1D8030)
// +0x14, GetPart40Vec40_13C308 (0x13C308)) at its own height. Gravity: velocity +0x144 += dt * -10, then the frame
// moves by velocity * dt, as a ray through the scene's world (GetField80_178E58 (0x178E58), QuerySegmentBsp_218558
// (0x218558)). On a hit it stops at the hit point and breaks apart away from the hit normal (ScatterPieces_14C110
// (0x14C110)); when something else takes it (AnyAccepts_13D660 (0x13D660)) it goes back and breaks apart against its
// velocity (made unit length: Dot3_1190B0 (0x1190B0)); either way it sends the 0x6B4780 notice (+0x20) and the
// 0x6B4740
// notice (+0x34, then cleared). It also breaks apart when it is more than the limit at 0x3384F0 above or below the
// player. Then the frame is updated (LinkIntoList731084_2264B8 (0x2264B8)) and the 0x6B4788 notice carries the model.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0014bc58 {
PS2X_DECOMP(0x14BC58, UpdateFalling_14BC58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const uint32_t model = g.ld32(obj + 0x8);
    if (model == 0)
    {
        retVoid(ctx); // v0: as it came in
        return;
    }
    const Frame frame(ctx, 0xD0);
    if (g.ld32(obj + 0x150) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t old = frame.at(0), step = frame.at(0x10), hit = frame.at(0x20), dir = frame.at(0x50);
    const uint32_t pair = frame.at(0x60);
    const uint32_t modelFrame = g.ld32(model + 4), matrix = modelFrame + 0x10, pos = matrix + 0x30;
    const uint32_t kNone = 0x701A70u; // the empty handle
    auto copy3 = [&](uint32_t to, uint32_t from) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    copy3(old, pos);
    if (g.ld32(obj + 0x154) != 0)
    {
        // the first step starts at the player, at its own height
        const uint32_t player = g.ld32(call(rdram, ctx, runtime, 0x1D8030u) + 0x14);
        const float height = g.ldf(old + 4);
        if (player != 0)
        {
            call(rdram, ctx, runtime, 0x13C308u, {player, old});
            g.stf(old + 4, height);
        }
        g.st32(obj + 0x154, 0);
    }
    g.stf(obj + 0x144, FPU_ADD_S(g.ldf(obj + 0x144), FPU_MUL_S(dt, -10.0f)));
    copy3(step, obj + 0x140);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(step + o, FPU_MUL_S(g.ldf(step + o), dt));
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(pos + o, FPU_ADD_S(g.ldf(pos + o), g.ldf(step + o)));
    setReg64(ctx, 7, g.ld64(obj + 0x140)); // a3: left by the copy
    const uint32_t world = call(rdram, ctx, runtime, 0x178E58u, {g.ld32(g.ld32(0x33870Cu) + 0xC)});
    // sends the notice through the handle at `handleAt` with data
    auto notice = [&](uint32_t handleAt, uint32_t data) {
        const uint32_t handle = g.ld32(handleAt);
        if (handle == g.ld32(kNone) || g.ld32(handle) == 0)
            return false;
        g.st32(pair + 0, handle);
        g.st32(pair + 4, data);
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
        return true;
    };
    // the 0x6B4740 notice with +0x34, which is cleared
    auto dropNotice = [&]() {
        notice(0x6B4740u, g.ld32(obj + 0x34));
        g.st32(obj + 0x34, 0);
    };
    // breaks apart against the velocity
    auto breakAgainstVelocity = [&]() {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(dir + o, -g.ldf(obj + 0x140 + o));
        call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
        const float len = FPU_SQRT_S(ctx->f[0]);
        ctx->f[3] = len;
        if (setCC(ctx, FPU_C_LT_S(0.0f, len)))
            ctx->f[3] = FPU_DIV_S(1.0f, len);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(dir + o, FPU_MUL_S(g.ldf(dir + o), ctx->f[3]));
        call(rdram, ctx, runtime, 0x14C110u, {obj, dir});
    };
    if (call(rdram, ctx, runtime, 0x218558u, {world, old, pos, hit}) == 1)
    {
        copy3(pos, hit);
        copy3(dir, hit + 0x10); // away from the hit normal
        setReg(ctx, 6, g.ld32(hit + 0x18)); // a2: left by the copy
        call(rdram, ctx, runtime, 0x14C110u, {obj, dir});
        notice(0x6B4780u, g.ld32(obj + 0x20));
        dropNotice();
    }
    else
    {
        setReg(ctx, 5, pos);
        if (call(rdram, ctx, runtime, 0x13D660u, {old}) != 0)
        {
            copy3(pos, old);
            setReg64(ctx, 7, g.ld64(obj + 0x140)); // a3: left by the copy
            breakAgainstVelocity();
            setReg(ctx, 6, g.ld32(obj + 0x20)); // a2: left
            notice(0x6B4780u, g.ld32(obj + 0x20));
            dropNotice();
        }
    }
    // too far above or below the player: break apart
    if (g.ld32(call(rdram, ctx, runtime, 0x1D8030u) + 0x14) != 0)
    {
        const uint32_t player = g.ld32(call(rdram, ctx, runtime, 0x1D8030u) + 0x14);
        const uint32_t playerPos = call(rdram, ctx, runtime, 0x13C330u, {player});
        const float gap = FPU_ABS_S(FPU_SUB_S(g.ldf(playerPos + 4), g.ldf(pos + 4)));
        if (setCC(ctx, FPU_C_LT_S(g.ldf(0x3384F0u), gap)))
        {
            setReg(ctx, 6, g.ld32(obj + 0x148)); // a2: left by the copy
            breakAgainstVelocity();
            notice(0x6B4780u, g.ld32(obj + 0x20));
            dropNotice();
        }
    }
    call(rdram, ctx, runtime, 0x2264B8u, {modelFrame});
    const uint32_t last = g.ld32(0x6B4788u);
    if (last == g.ld32(kNone))
    {
        ret(ctx, 0x6B0000u); // v0: left from a lui
        return;
    }
    if (g.ld32(last) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(dir + 0, last);
    g.st32(dir + 4, g.ld32(obj + 0x8));
    call(rdram, ctx, runtime, 0x1FF460u, {dir});
    retVoid(ctx);
}
} // namespace fn_0014bc58

// ===== 0x14C110 ScatterPieces_14C110 (was 0014c110_ScatterPieces_14C110.cpp) =====
// 0x14C110 ScatterPieces_14C110(obj, dir): starts a model breaking into pieces. Copies +0x8..+0x1F to +0x20 and
// clears the old place (memset_3124F4 (0x3124F4)), counts the clump's (+0x20) atomics into +0x54
// (RpClumpGetNumAtomics_255098 (0x255098)), makes a frame for each at +0xE0 (NewImageObject_226248 (0x226248)) and
// hands
// them out with RpClumpForAllAtomics_255168 (0x255168) (callback 0x14CD28, data {0, +0xE0, +0x100}). Each piece i
// gets a
// velocity at +0x60 + 0x10 * i: a random direction (rand_316030 (0x316030), each part 2 * rand / 2^31 - 1, again
// while
// all three are 0) made unit length (sqrt of Dot3_1190B0 (0x1190B0); left as is when not above 0), turned around when
// dir is given and it points against it, y kept at 0 or above, made unit length again and scaled by a random speed
// 1..3. Last, unless +0x28 is 8, ApplyTintToModel_14CB50 (0x14CB50)(obj).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0014c110 {
PS2X_DECOMP(0x14C110, ScatterPieces_14C110, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), dir = arg(ctx, 1);
    const Frame frame(ctx, 0xF0);
    const uint32_t data = frame.at(0), copy = frame.at(0x10), rnd = frame.at(0x20), zero = frame.at(0x30);
    for (uint32_t o = 0; o < 0x18; o += 4)
        g.st32(obj + 0x20 + o, g.ld32(obj + 0x8 + o));
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x8, 0, 0x18});
    g.st32(obj + 0x50, 0);
    g.st32(obj + 0x54, call(rdram, ctx, runtime, 0x255098u, {g.ld32(obj + 0x20)}));
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x54)); ++i)
        g.st32(obj + 0xE0 + 4 * i, call(rdram, ctx, runtime, 0x226248u));
    g.st32(data + 0, 0);
    g.st32(data + 4, obj + 0xE0);
    g.st32(data + 8, obj + 0x100);
    call(rdram, ctx, runtime, 0x255168u, {g.ld32(obj + 0x20), 0x14CD28u, data});
    const float kScale = asFloat(0x30000000u); // 2^-31
    // 2 * rand / 2^31 + base
    auto random = [&](float base) {
        const float r = FPU_MUL_S(FPU_CVT_S_W(call(rdram, ctx, runtime, 0x316030u)), kScale);
        return FPU_ADD_S(FPU_ADD_S(r, r), base);
    };
    // v made unit length; left as is when its length is not above 0
    auto normalize = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float len = FPU_SQRT_S(ctx->f[0]);
        ctx->f[3] = len;
        if (setCC(ctx, FPU_C_LT_S(0.0f, len)))
            ctx->f[3] = FPU_DIV_S(1.0f, len);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(v + o), ctx->f[3]));
    };
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x54)); ++i)
    {
        const float speed = random(1.0f);
        float lenSq;
        do
        {
            g.stf(rnd + 0, random(-1.0f));
            g.stf(rnd + 4, random(-1.0f));
            const float z = random(-1.0f);
            g.stf(rnd + 8, z);
            const float x = g.ldf(rnd + 0), y = g.ldf(rnd + 4);
            lenSq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
        } while (setCC(ctx, FPU_C_EQ_S(lenSq, 0.0f)));
        normalize(rnd);
        const uint32_t vel = obj + 0x60 + 0x10 * i;
        for (uint32_t o = 0; o < 12; o += 4)
        {
            g.st32(copy + o, g.ld32(rnd + o));
            g.st32(vel + o, g.ld32(copy + o));
        }
        if (dir != 0)
        {
            const float dx = FPU_MUL_S(g.ldf(vel + 0), g.ldf(dir + 0)), dy = FPU_MUL_S(g.ldf(vel + 4), g.ldf(dir + 4));
            const float d = FPU_ADD_S(FPU_ADD_S(dx, dy), FPU_MUL_S(g.ldf(vel + 8), g.ldf(dir + 8)));
            if (setCC(ctx, FPU_C_LT_S(d, 0.0f)))
                for (uint32_t o = 0; o < 12; o += 4)
                    g.stf(vel + o, -g.ldf(vel + o));
        }
        g.st32(zero, 0);
        if (setCC(ctx, FPU_C_LT_S(g.ldf(vel + 4), g.ldf(zero))))
            g.st32(vel + 4, g.ld32(zero));
        const int32_t copiedZ = static_cast<int32_t>(g.ld32(copy + 8));
        setReg64(ctx, 6, static_cast<uint64_t>(static_cast<int64_t>(copiedZ))); // a2: left by the copy
        normalize(vel);
        for (uint32_t o = 0; o < 12; o += 4)
        {
            ctx->f[0] = FPU_MUL_S(g.ldf(vel + o), speed);
            g.stf(vel + o, ctx->f[0]);
        }
    }
    const uint32_t kind = g.ld32(obj + 0x28);
    if (kind == 8)
    {
        ret(ctx, 0); // v0: +0x28 ^ 8
        return;
    }
    call(rdram, ctx, runtime, 0x14CB50u, {obj});
    retVoid(ctx);
}
} // namespace fn_0014c110

// ===== 0x14C510 SetupModel_14C510 (was 0014c510_SetupModel_14C510.cpp) =====
// 0x14C510 SetupModel_14C510(unused, out, def, owner): sets up a model from its definition. Finds def's entry in
// the dictionary at 0x338B2C (Call18D538_1902E0 (0x1902E0)), leaves when there is none; out +0 = its clump
// (CallIfField64_18C978 (0x18C978)), +4 = the clump's hierarchy (Query2266F0_206F90 (0x206F90)), attached
// (RpHAnimHierarchyAttach_250638 (0x250638)); +8 = def +0x54 - 2 for kinds 3..11 (a jump table), else 0. Every atomic
// gets the owner's bit (GetF6CField4_127010 (0x127010), RpClumpForAllAtomics_255168 (0x255168), callback 0x14D390);
// +0x10 = a copy of def's name (DuplicateString_206D58 (0x206D58)), +0x14 = def. When def +0x50 is 2 it builds the
// link
// table +0xC (_2023C0 (0x2023C0) 0x2C bytes, ClearSix_RetObj_105568 (0x105568), InitTable_105588 (0x105588) with the
// identity matrix at 0x6BEF60) from the entry's link records (GetField6C_18C9D0 (0x18C9D0); 0x20 bytes, grouped by
// +8):
// per group SetBuffer_1055F0 (0x1055F0), per record AddItem_105650 (0x105650) with the two bones found by id in the
// hierarchy (0 / 1 when missing), then AdvanceField10By12_105820 (0x105820); last ClearFields28And10_105838
// (0x105838)
// and +0x24 from the owner. Ends with a notice through 0x6B4768 carrying the clump.
#include "ps2x_decomp.h"
namespace fn_0014c510 {
PS2X_DECOMP(0x14C510, SetupModel_14C510, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 1), def = arg(ctx, 2), owner = arg(ctx, 3);
    if (def == 0)
    {
        retVoid(ctx); // v0: as it came in
        return;
    }
    const Frame frame(ctx, 0xC0);
    const uint32_t notice = frame.at(0), ownerAt = frame.at(0x10);
    const uint32_t entry = call(rdram, ctx, runtime, 0x1902E0u, {g.ld32(0x338B2Cu), def});
    if (entry == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(out + 0x0, call(rdram, ctx, runtime, 0x18C978u, {entry}));
    g.st32(out + 0x4, call(rdram, ctx, runtime, 0x206F90u, {g.ld32(out + 0x0)}));
    call(rdram, ctx, runtime, 0x250638u, {g.ld32(out + 0x4)});
    const uint32_t kind = g.ld32(def + 0x54) - 3;
    g.st32(out + 0x8, kind < 9 ? kind + 1 : 0u);
    const uint32_t bit = call(rdram, ctx, runtime, 0x127010u, {owner});
    call(rdram, ctx, runtime, 0x255168u, {g.ld32(out + 0x0), 0x14D390u, 1u << (bit & 31)});
    g.st32(out + 0x10, call(rdram, ctx, runtime, 0x206D58u, {def, 0}));
    g.st32(out + 0x14, def);
    if (g.ld32(def + 0x50) != 2)
    {
        g.st32(out + 0xC, 0);
    }
    else
    {
        const uint32_t links = call(rdram, ctx, runtime, 0x18C9D0u, {entry});
        g.st32(ownerAt, owner + 4);
        const uint32_t mem = call(rdram, ctx, runtime, 0x2023C0u, {0x2C, 2});
        g.st32(out + 0xC, call(rdram, ctx, runtime, 0x105568u, {mem}));
        // the number of groups (runs of records with the same +8)
        int32_t groups = 0;
        const int32_t records = static_cast<int32_t>(g.ld32(links + 0));
        if (records > 0)
        {
            uint32_t last = 0xFFFFFFFFu;
            for (int32_t r = 0; r < records; ++r)
            {
                const uint32_t key = g.ld32(g.ld32(links + 4) + 0x20 * r + 8);
                if (key != last)
                {
                    last = key;
                    ++groups;
                }
            }
        }
        // the identity matrix
        const uint32_t identity = 0x6BEF60u;
        for (uint32_t o : {0x30u, 0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
            g.stf(identity + o, 0.0f);
        for (uint32_t o : {0x0u, 0x28u, 0x14u})
            g.stf(identity + o, 1.0f);
        g.st32(identity + 0xC, g.ld32(identity + 0xC) | 0x20003u);
        call(rdram, ctx, runtime, 0x105588u, {g.ld32(out + 0xC), static_cast<uint32_t>(groups), identity, owner});
        // a bone's index in the hierarchy by its id, -1 when it has none
        auto findBone = [&](uint32_t hier, uint32_t id) {
            const int32_t bones = static_cast<int32_t>(g.ld32(hier + 4));
            for (int32_t b = 0; b < bones; ++b)
                if (g.ld32(g.ld32(hier + 0x10) + 0x10 * b) == id)
                    return b;
            return -1;
        };
        int32_t i = 0;
        for (int32_t group = 0; group < groups; ++group)
        {
            const uint32_t recs = g.ld32(links + 4);
            const int32_t total = static_cast<int32_t>(g.ld32(links + 0));
            const uint32_t key = g.ld32(recs + 0x20 * i + 8);
            int32_t end = i;
            if (i < total)
                for (end = i + 1; end < total && g.ld32(recs + 0x20 * end + 8) == key; ++end)
                    ;
            const int32_t run = end - i;
            setReg(ctx, 6, key); // a2 / a3 / t0: left
            setReg(ctx, 7, recs);
            setReg(ctx, 8, static_cast<uint32_t>(total));
            call(rdram, ctx, runtime, 0x1055F0u, {g.ld32(out + 0xC), static_cast<uint32_t>(run)});
            for (int32_t k = 0; k < run; ++k)
            {
                const uint32_t hier = g.ld32(out + 4);
                const uint32_t rec = g.ld32(links + 4) + 0x20 * i;
                ++i;
                int32_t bone = findBone(hier, g.ld32(rec + 0));
                int32_t parent = findBone(hier, g.ld32(rec + 4));
                if (parent < 0)
                    parent = 1;
                if (bone < 0)
                    bone = 0;
                const uint32_t nodes = g.ld32(hier + 0x10);
                const uint32_t boneAt = g.ld32(nodes + 0x10 * bone + 0xC) + 0x50;
                const uint32_t parentAt = g.ld32(nodes + 0x10 * parent + 0xC) + 0x50;
                ctx->f[12] = g.ldf(rec + 0xC);
                ctx->f[13] = g.ldf(rec + 0x10);
                call(rdram, ctx, runtime, 0x105650u,
                     {g.ld32(out + 0xC), boneAt, parentAt, rec + 0x14, static_cast<uint32_t>(bone), 2, 3});
            }
            setReg(ctx, 5, static_cast<uint32_t>(run)); // a1: left
            call(rdram, ctx, runtime, 0x105820u, {g.ld32(out + 0xC)});
        }
        call(rdram, ctx, runtime, 0x105838u, {g.ld32(out + 0xC)});
        const uint32_t info = g.ld32(g.ld32(g.ld32(ownerAt) + 8) + 0x7C);
        g.st32(g.ld32(out + 0xC) + 0x24, info != 0 ? g.ld32(info + 4) : 0u);
    }
    const uint32_t handle = g.ld32(0x6B4768u), clump = g.ld32(out + 0x0);
    if (handle == g.ld32(0x701A70u))
    {
        ret(ctx, handle); // v0: the empty handle
        return;
    }
    if (g.ld32(handle) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(notice + 0, handle);
    g.st32(notice + 4, clump);
    call(rdram, ctx, runtime, 0x1FF460u, {notice});
    retVoid(ctx);
}
} // namespace fn_0014c510

// ===== 0x14C950 ReleasePart_14C950 (was 0014c950_ReleasePart_14C950.cpp) =====
// 0x14C950 ReleasePart_14C950(obj, part): when part->+0 is set: func_14CA40 (0x14CA40)(obj, part, 0), the sound
// {*0x6B4770, part->+0} on the stack given to func_1FF460 (0x1FF460) unless the handle is the "none" handle *0x701A70
// or its word +0 is 0, func_250668 (0x250668)(part->+4) and +4 = 0 when that is set, func_2557E0 (0x2557E0)(part->
// +0); part->+0 = 0; when part->+0xC is set: func_1058A0 (0x1058A0)(it, 0), it is kept in obj's list at +0x15C (count
// +0x158) and +0xC = 0; part->+8 = 0; when part->+0x10 is set: func_190338 (0x190338)(*0x338B2C, it), freed
// (func_2022E0 (0x2022E0)) and +0x10 = 0
#include "ps2x_decomp.h"
namespace fn_0014c950 {
PS2X_DECOMP(0x14C950, ReleasePart_14C950, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), part = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    setReg(ctx, 2, g.ld32(part));
    if (g.ld32(part) != 0)
    {
        call(rdram, ctx, runtime, 0x14CA40u, {obj, part, 0});
        const uint32_t handle = g.ld32(0x6B4770u);
        const uint32_t first = g.ld32(part);
        setReg(ctx, 5, first);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), first);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0), first});
        }
        if (g.ld32(part + 4) != 0)
        {
            call(rdram, ctx, runtime, 0x250668u, {g.ld32(part + 4)});
            g.st32(part + 4, 0);
        }
        call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(part)});
    }
    g.st32(part, 0);
    if (g.ld32(part + 0xC) != 0)
    {
        call(rdram, ctx, runtime, 0x1058A0u, {g.ld32(part + 0xC), 0});
        const uint32_t n = g.ld32(obj + 0x158);
        g.st32(obj + 0x15C + n * 4, g.ld32(part + 0xC));
        g.st32(obj + 0x158, g.ld32(obj + 0x158) + 1);
        g.st32(part + 0xC, 0);
        setReg(ctx, 2, obj + n * 4);
    }
    g.st32(part + 8, 0);
    if (g.ld32(part + 0x10) != 0)
    {
        call(rdram, ctx, runtime, 0x190338u, {g.ld32(0x338B2Cu), g.ld32(part + 0x10)});
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(part + 0x10)});
        g.st32(part + 0x10, 0);
    }
    retVoid(ctx);
}
} // namespace fn_0014c950
