// Hand-written game functions 0x16C978 to 0x16F790 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x16C978 Destruct_16C978
//   0x16CAE8 HandleMessage_16CAE8
//   0x16CC08 ReadRecords_16CC08
//   0x16CE40 FileStatics_16CE40
//   0x16CEC0 Create_16CEC0
//   0x16CF08 Construct_16CF08
//   0x16CFD0 StartTimerA8
//   0x16D040 AdvanceTimerA8
//   0x16D098 Update_16D098
//   0x16D218 NameChangedD0
//   0x16D270 MatchesLookup_16D270
//   0x16D310 StaticConstructors_16D310
//   0x16D330 StaticDestructors_16D330
//   0x16D350 ReadRecords_16D350
//   0x16D418 FileStatics_16D418
//   0x16D490 New16D4D8_16D490
//   0x16D4D8 Construct_16D4D8
//   0x16D528 Destruct_16D528
//   0x16D5B0 HandleMessage_16D5B0
//   0x16D648 DestroyStatics_16D648
//   0x16D668 StaticDestructors_16D668
//   0x16D688 HandleMessage_16D688
//   0x16D838 ReadRecords_16D838
//   0x16D950 FileStatics_16D950
//   0x16D9C8 New16DA10_16D9C8
//   0x16DA10 Construct_16DA10
//   0x16DA88 Destruct_16DA88
//   0x16DB28 StaticConstructors_16DB28
//   0x16DB48 StaticDestructors_16DB48
//   0x16DB68 HandleMessage_16DB68
//   0x16DCA0 ReadRecords_16DCA0
//   0x16DD98 FileStatics_16DD98
//   0x16DE10 New16DE58_16DE10
//   0x16DE58 Construct_16DE58
//   0x16DEB8 Destruct_16DEB8
//   0x16DF98 StaticConstructors_16DF98
//   0x16DFB8 StaticDestructors_16DFB8
//   0x16DFD8 HandleMessage_16DFD8
//   0x16E3F0 ReadRecords_16E3F0
//   0x16E758 FileStatics_16E758
//   0x16E7D0 Create_16E7D0
//   0x16E818 DoNothing_16E818
//   0x16E820 Construct_16E820
//   0x16E898 Destruct_16E898
//   0x16E9B0 StaticConstructors_16E9B0
//   0x16E9D0 StaticDestructors_16E9D0
//   0x16E9F0 HandleMessage_16E9F0
//   0x16EAB8 ReadRecords_16EAB8
//   0x16EBD0 FileStatics_16EBD0
//   0x16EC50 Create_16EC50
//   0x16EC98 Construct_16EC98
//   0x16ECF0 Destruct_16ECF0
//   0x16ED70 StaticConstructors_16ED70
//   0x16ED90 StaticDestructors_16ED90
//   0x16EDB0 ReadRecords_16EDB0
//   0x16EED8 FileStatics_16EED8
//   0x16EF50 New16EF98_16EF50
//   0x16EF98 Construct_16EF98
//   0x16F008 Destruct_16F008
//   0x16F0D0 HandleMessage_16F0D0
//   0x16F170 Update_16F170
//   0x16F1D0 Update_16F1D0
//   0x16F240 StaticConstructors_16F240
//   0x16F260 StaticDestructors_16F260
//   0x16F280 ReadRecords_16F280
//   0x16F328 FileStatics_16F328
//   0x16F3A0 New16F3E8_16F3A0
//   0x16F3E8 Construct_16F3E8
//   0x16F448 Destruct_16F448
//   0x16F4C8 StopOnMessage_16F4C8
//   0x16F548 StaticConstructors_16F548
//   0x16F568 StaticDestructors_16F568
//   0x16F588 HandleMessage_16F588
//   0x16F6C0 ReadRecords_16F6C0
//   0x16F790 FileStatics_16F790

// ===== 0x16C978 Destruct_16C978 (was 0016c978_Destruct_16C978.cpp) =====
// 0x16C978 Destruct_16C978(obj, flags): sets the vtables obj+0x3C = 0x694C20 and obj+0x34 = 0x694BD8, deletes the
// buffers obj+0xC8 / +0xD0, releases the refs obj+0x44 / +0xB8 / +0xC0 from the holder obj+0x38 (ReleaseRef
// (0x1FEC30)) and clears them (func_1FEB08 (0x1FEB08)), clears the ten refs of the array obj+0x4C, releases 0x6F8880,
// destroys +0xC0 / +0xB8 (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)), the array from its last ref (ref, 0) and +0x44,
// and ends in Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0016c978 {
PS2X_DECOMP(0x16C978, Destruct_16C978, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x90);
    const uint32_t holder = obj + 0x38, array = obj + 0x4C, arrayEnd = obj + 0x9C;
    g.st32(obj + 0x3C, 0x694C20u);
    const uint32_t bufferA = g.ld32(obj + 0xC8);
    g.st32(obj + 0x34, 0x694BD8u);
    call(rdram, ctx, runtime, 0x2022E0u, {bufferA});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0xD0)});
    for (uint32_t off : {0x44u, 0xB8u, 0xC0u})
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {holder, obj + off});
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + off});
    }
    for (uint32_t ref = array; ref != arrayEnd; ref += 8)
        call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    call(rdram, ctx, runtime, 0x1FEC30u, {holder, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xC0, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xB8, 2});
    if (array != 0)
        for (uint32_t ref = arrayEnd; ref != array;)
        {
            ref -= 8;
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 0});
        }
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x44, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0016c978

// ===== 0x16CAE8 HandleMessage_16CAE8 (was 0016cae8_HandleMessage_16CAE8.cpp) =====
// 0x16CAE8 HandleMessage_16CAE8(obj, msg): msg = {id, data}. After DoNothing_13C2F0 (0x13C2F0): the id +0xB8 turns it
// on (+0xB4 = 1, logged with VarArgsStub16A060 (0x16A060)(0x694AC8, 0)), the id +0xC0 off (0x694AE8). While on and
// MatchesLookup_16D270 (0x16D270), NameChangedD0 (0x16D218) and LoadAndQuery_170A78 (0x170A78)(+0xB0) all agree: the
// id +0x44 is logged (VarArgsStub1691F0 (0x1691F0)(2, 0x694B08, 0, id ? id->+0x14 : 0)) and starts the timer
// (StartTimerA8 0x16CFD0); the id at 0x6F8880 advances it by data->+8 when +0xAC is set (AdvanceTimerA8 0x16D040).
#include "ps2x_decomp.h"
namespace fn_0016cae8 {
PS2X_DECOMP(0x16CAE8, HandleMessage_16CAE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x13C2F0u);
    if (g.ld32(msg) == g.ld32(obj + 0xB8))
    {
        call(rdram, ctx, runtime, 0x16A060u, {0x694AC8u, 0});
        g.st32(obj + 0xB4, 1);
    }
    if (g.ld32(msg) == g.ld32(obj + 0xC0))
    {
        call(rdram, ctx, runtime, 0x16A060u, {0x694AE8u, 0});
        g.st32(obj + 0xB4, 0);
    }
    if (g.ld32(obj + 0xB4) == 0)
        return ret(ctx, 0u);
    if (call(rdram, ctx, runtime, 0x16D270u, {obj}) == 0)
        return retVoid(ctx);
    if (call(rdram, ctx, runtime, 0x16D218u, {obj}) == 0)
        return retVoid(ctx);
    if (call(rdram, ctx, runtime, 0x170A78u, {g.ld32(obj + 0xB0)}) == 0)
        return retVoid(ctx);
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0x44))
    {
        call(rdram, ctx, runtime, 0x1691F0u, {2, 0x694B08u, 0, id != 0 ? g.ld32(id + 0x14) : 0u});
        call(rdram, ctx, runtime, 0x16CFD0u, {obj});
        return retVoid(ctx);
    }
    if (id != g.ld32(0x6F8880u))
        return ret(ctx, 0x700000u);
    if (g.ld32(obj + 0xAC) == 0)
        return ret(ctx, 0u);
    const uint32_t data = g.ld32(msg + 4);
    setReg(ctx, 2, data);
    ctx->f[12] = g.ldf(data + 8);
    call(rdram, ctx, runtime, 0x16D040u, {obj});
    retVoid(ctx);
}
} // namespace fn_0016cae8

// ===== 0x16CC08 ReadRecords_16CC08 (was 0016cc08_ReadRecords_16CC08.cpp) =====
// 0x16CC08 ReadRecords_16CC08(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF6A0)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x694B30): types 0 / 14 / 15 assign the refs obj+0x44 / +0xB8 / +0xC0 (AssignRef1FECD8
// (0x1FF3D0)(obj+0x38, ref, data, 0)), types 1-10 name the refs obj+0x4C..+0x94 (Call1FEB08Then1FE690 (0x1FF380)
// (ref, data, 0)), types 11 / 19 copy the data string to obj+0xC8 / +0xD0 (DuplicateString (0x206D58)(data, 0)),
// types 12 / 13 / 20 / 21 store "data word set" in obj+0xCC / +0xB4 / +0xD4 / +0xD8, type 16 the data float in
// obj+0xA4 and types 17 / 18 the data word in obj+0xA0 / +0xB0. Each step moves the cursor by the size and calls
// SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_0016cc08 {
PS2X_DECOMP(0x16CC08, ReadRecords_16CC08, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6BF6A0u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        const uint32_t data = record + 8;
        setReg(ctx, 2, 0x690000u);
        switch (type)
        {
        case 0:
        case 14:
        case 15:
        {
            const uint32_t field = type == 0 ? 0x44u : type == 14 ? 0xB8u : 0xC0u;
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + field, data, 0});
            break;
        }
        case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x4C + 8 * (type - 1), data, 0});
            break;
        case 11:
            g.st32(obj + 0xC8, call(rdram, ctx, runtime, 0x206D58u, {data, 0}));
            break;
        case 19:
            g.st32(obj + 0xD0, call(rdram, ctx, runtime, 0x206D58u, {data, 0}));
            break;
        case 12:
            g.st32(obj + 0xCC, g.ld32(data) != 0 ? 1 : 0);
            break;
        case 13:
            g.st32(obj + 0xB4, g.ld32(data) != 0 ? 1 : 0);
            break;
        case 16:
            ctx->f[0] = g.ldf(data);
            g.stf(obj + 0xA4, ctx->f[0]);
            break;
        case 17:
            g.st32(obj + 0xA0, g.ld32(data));
            break;
        case 18:
            g.st32(obj + 0xB0, g.ld32(data));
            break;
        case 20:
            g.st32(obj + 0xD4, g.ld32(data) != 0 ? 1 : 0);
            break;
        case 21:
            g.st32(obj + 0xD8, g.ld32(data) != 0 ? 1 : 0);
            break;
        default:
            break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0016cc08

// ===== 0x16CE40 FileStatics_16CE40 (was 0016ce40_FileStatics_16CE40.cpp) =====
// 0x16CE40 FileStatics_16CE40(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF6A0 = func_1FC9A8 (0x1FC9A8)(0x694C40) and the
// pool
// at 0x6BF6A8 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x694C40, func_16CEC0 (0x16CEC0), 0xDC));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0016ce40 {
PS2X_DECOMP(0x16CE40, FileStatics_16CE40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF6A0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x694C40u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF6A8u, 0x694C40u, 0x16CEC0u, 0xDC});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF6A8u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0016ce40

// ===== 0x16CEC0 Create_16CEC0 (was 0016cec0_Create_16CEC0.cpp) =====
// 0x16CEC0 Create_16CEC0(arg): factory: allocates 0xDC bytes (0x2023C0(0xDC, 2)), builds the object in them
// (Construct_16CF08(obj, arg)) and returns its interface at obj+0x4, or 0 when there was no memory.
#include "ps2x_decomp.h"
namespace fn_0016cec0 {
PS2X_DECOMP(0x16CEC0, Create_16CEC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t argReg = reg64(ctx, 4);
    setReg(ctx, 5, 2u);
    setReg64(ctx, 16, argReg);
    setReg(ctx, 4, 0xDCu);
    call(rdram, ctx, runtime, 0x2023C0u, {}); // allocate 0xDC bytes from pool 2
    setReg64(ctx, 5, argReg);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x16CF08u, {}); // Construct_16CF08(obj, arg)
    const uint64_t obj = reg64(ctx, 2);
    const uint64_t face = obj == 0 ? 0u : sext(static_cast<uint32_t>(obj) + 0x4u);
    setReg64(ctx, 3, face);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    setReg64(ctx, 2, face);
    retVoid(ctx);
}
} // namespace fn_0016cec0

// ===== 0x16CF08 Construct_16CF08 (was 0016cf08_Construct_16CF08.cpp) =====
// 0x16CF08 Construct_16CF08(obj): base constructor func_13C168 (0x13C168)(obj), vtables +0x3C = 0x694C20 and +0x34 =
// 0x694BD8, the refs +0x44, +0x4C .. +0x94 (every 8), +0xB8 and +0xC0 cleared (ClearRef (0x1FEF98)), +0x9C .. +0xB0,
// +0xC8, +0xD0, +0xD4 = 0 and +0xD8 = 1; returns obj
#include "ps2x_decomp.h"
namespace fn_0016cf08 {
PS2X_DECOMP(0x16CF08, Construct_16CF08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x694C20u);
    g.st32(obj + 0x34, 0x694BD8u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x44});
    for (uint32_t ref = obj + 0x4C; ref != obj + 0x9C; ref += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {ref});
    for (uint32_t off = 0x9C; off <= 0xB0; off += 4)
        g.st32(obj + off, 0);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xB8});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xC0});
    g.st32(obj + 0xD8, 1);
    g.st32(obj + 0xC8, 0);
    g.st32(obj + 0xD0, 0);
    g.st32(obj + 0xD4, 0);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0016cf08

// ===== 0x16CFD0 StartTimerA8 (was 0016cfd0_StartTimerA8.cpp) =====
// 0x16CFD0 StartTimerA8(obj): unless the timer already runs (obj->+0xAC != 0, returned): when the length
// obj->+0xA4 is above 0 it starts it (+0xA8 = 0.0, +0xAC = 1, func_1FF260 (0x1FF260)(obj + 0x38, 0x6F8880, 0,
// 0x8000)), otherwise it is done at once: func_16D098 (0x16D098)(obj). Returns 1 then.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0016cfd0 {
PS2X_DECOMP(0x16CFD0, StartTimerA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t running = g.ld32(obj + 0xAC);
    setReg(ctx, 2, running);
    if (running != 0)
    {
        retVoid(ctx);
        return;
    }
    const float length = g.ldf(obj + 0xA4);
    ctx->f[0] = length;
    ctx->f[1] = 0.0f;
    setReg(ctx, 2, 1);
    if (setCC(ctx, lt_s(0.0f, length)))
    {
        g.st32(obj + 0xA8, 0);
        g.st32(obj + 0xAC, 1);
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    }
    else
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x16D098u);
    }
    retVoid(ctx);
}
} // namespace fn_0016cfd0

// ===== 0x16D040 AdvanceTimerA8 (was 0016d040_AdvanceTimerA8.cpp) =====
// 0x16D040 AdvanceTimerA8(obj, step f12): obj->+0xA8 += step; once it reaches obj->+0xA4 the timer stops
// (+0xAC = 0), func_1FEC30 (0x1FEC30)(obj + 0x38, 0x6F8880) and func_16D098 (0x16D098)(obj). f0 = the new time.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0016d040 {
PS2X_DECOMP(0x16D040, AdvanceTimerA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const float time = add_s(g.ldf(obj + 0xA8), farg(ctx, 0));
    const float end = g.ldf(obj + 0xA4);
    ctx->f[0] = time;
    ctx->f[1] = end;
    g.stf(obj + 0xA8, time);
    if (setCC(ctx, le_s(end, time)))
    {
        g.st32(obj + 0xAC, 0);
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x16D098u);
    }
    retVoid(ctx);
}
} // namespace fn_0016d040

// ===== 0x16D098 Update_16D098 (was 0016d098_Update_16D098.cpp) =====
// 0x16D098 Update_16D098(obj): counts obj+0x9C up and, when it reaches a set limit +0xA0, releases and clears the
// ref obj+0x44 (ReleaseRef (0x1FEC30) from the holder obj+0x38, func_1FEB08 (0x1FEB08)). Then for each of the ten
// slots obj+0x4C (8 bytes: ref, ..., count half +6), skipping the slot holding +0x44's ref while the float +0xA4 is
// 0, with a positive count it logs 0x694B88 (VarArgsStub1691F0 (0x1691F0)(4, fmt, 0, ref ? ref+0x14 : 0)) and
// releases the ref when live (NotifyAndRelease (0x1FF460)). Finally, when +0xD4 is clear, +0xD8 is set and the
// name +0xD0 is not empty, RemoveByName_190758 (0x190758)(the word 0x338B2C, name) and logs 0x694BA8 with it.
// PS2RECOMP-QUIRK: float compares follow host IEEE rules (NaN, Inf, denormals), as PS2Recomp's c.cond.s does; the
// real EE FPU has no NaN/Inf/denormals, so odd inputs can compare differently (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0016d098 {
PS2X_DECOMP(0x16D098, Update_16D098, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t count = g.ld32(obj + 0x9C) + 1, limit = g.ld32(obj + 0xA0);
    g.st32(obj + 0x9C, count);
    if (limit != 0 && !(count < limit))
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    }
    const uint32_t box = frame.at(0);
    for (uint32_t i = 0; i < 10; ++i)
    {
        const uint32_t slot = obj + 0x4C + i * 8;
        ctx->f[0] = g.ldf(obj + 0xA4);
        if (setCC(ctx, eq_s(ctx->f[0], 0.0f)))
        {
            const uint32_t current = g.ld32(obj + 0x44);
            if (current != 0 && g.ld32(slot) == current)
                continue;
        }
        if (static_cast<int16_t>(g.ld16(slot + 6)) <= 0)
            continue;
        const uint32_t ref = g.ld32(slot);
        g.st32(box, ref);
        const uint32_t again = g.ld32(slot);
        call(rdram, ctx, runtime, 0x1691F0u, {4, 0x694B88u, 0, again != 0 ? g.ld32(again + 0x14) : 0});
        const uint32_t held = g.ld32(box);
        if (held != g.ld32(0x701A70u) && g.ld32(held) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {box});
    }
    const uint32_t busy = g.ld32(obj + 0xD4);
    if (busy != 0)
        return ret(ctx, busy);
    const uint32_t name = g.ld32(obj + 0xD0);
    if (name == 0)
        return ret(ctx, 0u);
    if (g.ld8(name) == 0)
        return ret(ctx, 0u);
    if (g.ld32(obj + 0xD8) == 0)
        return ret(ctx, 0x340000u);
    call(rdram, ctx, runtime, 0x190758u, {g.ld32(0x338B2Cu), name});
    call(rdram, ctx, runtime, 0x1691F0u, {5, 0x694BA8u, 0, g.ld32(obj + 0xD0)});
    retVoid(ctx);
}
} // namespace fn_0016d098

// ===== 0x16D218 NameChangedD0 (was 0016d218_NameChangedD0.cpp) =====
// 0x16D218 NameChangedD0(obj): 1 when obj->+0xD0 is 0 or its first byte is 0; else 1 when
// 0x190E98(the word at 0x338B2C, obj->+0xD0) differs from obj->+0xD4 (all 64 bits), else 0
#include "ps2x_decomp.h"
namespace fn_0016d218 {
PS2X_DECOMP(0x16D218, NameChangedD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t s = g.ld32(obj + 0xD0);
    if (s == 0 || g.ld8(s) == 0)
    {
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x190E98u, {g.ld32(0x338B2Cu), s});
    ret(ctx, sext(g.ld32(obj + 0xD4)) != reg64(ctx, 2) ? 1u : 0u);
}
} // namespace fn_0016d218

// ===== 0x16D270 MatchesLookup_16D270 (was 0016d270_MatchesLookup_16D270.cpp) =====
// 0x16D270 MatchesLookup_16D270(obj): 1 when obj->+0xC8 is 0; else looks it up: a = func_1F48D0 (0x1F48D0)(obj),
// b = func_1F4F58 (0x1F4F58)(a, the word 0x3386C4, 0), func_1F4D20 (0x1F4D20)(b, obj->+0xC8, &out); returns whether
// all three gave something and out equals obj->+0xCC
#include "ps2x_decomp.h"
namespace fn_0016d270 {
PS2X_DECOMP(0x16D270, MatchesLookup_16D270, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t key = g.ld32(obj + 0xC8);
    if (key == 0)
        return ret(ctx, 1);
    const uint32_t table = g.ld32(0x3386C4u);
    call(rdram, ctx, runtime, 0x1F48D0u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, table);
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x1F4F58u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, key);
    setReg(ctx, 6, frame.at(0));
    call(rdram, ctx, runtime, 0x1F4D20u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    ret(ctx, g.ld32(frame.at(0)) == g.ld32(obj + 0xCC) ? 1u : 0u);
}
} // namespace fn_0016d270

// ===== 0x16D310 StaticConstructors_16D310 (was 0016d310_StaticConstructors_16D310.cpp) =====
// 0x16D310 StaticConstructors_16D310(): runs the static constructors of one source file: func_16CE40 (0x16CE40)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016d310 {
PS2X_DECOMP(0x16D310, StaticConstructors_16D310, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16CE40u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016d310

// ===== 0x16D330 StaticDestructors_16D330 (was 0016d330_StaticDestructors_16D330.cpp) =====
// 0x16D330 StaticDestructors_16D330(): runs the static destructors of one source file: func_16CE40 (0x16CE40)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016d330 {
PS2X_DECOMP(0x16D330, StaticDestructors_16D330, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16CE40u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016d330

// ===== 0x16D350 ReadRecords_16D350 (was 0016d350_ReadRecords_16D350.cpp) =====
// 0x16D350 ReadRecords_16D350(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF6B0)) and walks its records {size, type, data...} until a
// size of 0: type 0 stores func_206D58 (0x206D58)(its data, 0) at obj+0x44; type 1 goes to func_1FF3D0 (0x1FF3D0)
// (obj + 0x38, obj + 0x48, its data, 0). Each step moves the cursor by the size and calls func_1FC320 (0x1FC320)
// (&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_0016d350 {
PS2X_DECOMP(0x16D350, ReadRecords_16D350, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6BF6B0u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type == 0)
            g.st32(obj + 0x44, call(rdram, ctx, runtime, 0x206D58u, {record + 8, 0}));
        else if (type == 1)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x48, record + 8, 0});
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0016d350

// ===== 0x16D418 FileStatics_16D418 (was 0016d418_FileStatics_16D418.cpp) =====
// 0x16D418 FileStatics_16D418(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF6B0 = func_1FC9A8 (0x1FC9A8)(0x694CF8) and the
// pool
// at 0x6BF6B8 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x694CF8, New16D4D8_16D490 (0x16D490), 0x50));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0016d418 {
PS2X_DECOMP(0x16D418, FileStatics_16D418, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF6B0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x694CF8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF6B8u, 0x694CF8u, 0x16D490u, 0x50});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF6B8u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0016d418

// ===== 0x16D490 New16D4D8_16D490 (was 0016d490_New16D4D8_16D490.cpp) =====
// 0x16D490 New16D4D8_16D490(owner): allocates 0x50 bytes (func_2023C0 (0x2023C0)(0x50, 2)),
// constructs it with func_16D4D8 (0x16D4D8)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0016d490 {
PS2X_DECOMP(0x16D490, New16D4D8_16D490, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x50, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x16D4D8u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0016d490

// ===== 0x16D4D8 Construct_16D4D8 (was 0016d4d8_Construct_16D4D8.cpp) =====
// 0x16D4D8 Construct_16D4D8(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x694C90 and +0x34 = 0x694CB0, the members at +0x48 set up (func_1FEF98 (0x1FEF98)); +0x44 = 0;
// returns obj
#include "ps2x_decomp.h"
namespace fn_0016d4d8 {
PS2X_DECOMP(0x16D4D8, Construct_16D4D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x694C90u);
    g.st32(o + 0x34, 0x694CB0u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x48});
    g.st32(o + 0x44, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0016d4d8

// ===== 0x16D528 Destruct_16D528 (was 0016d528_Destruct_16D528.cpp) =====
// 0x16D528 Destruct_16D528(obj, flags): vtables +0x3C = 0x694C90 and +0x34 = 0x694CB0; frees obj->+0x44 (func_2022E0
// (0x2022E0)); func_1FEC30 (0x1FEC30)(obj + 0x38, obj + 0x48); func_1FEB08 (0x1FEB08)(obj + 0x48); DeletingDtor_1FEFB0
// (0x1FEFB0)(obj + 0x48, 2); then the base func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0016d528 {
PS2X_DECOMP(0x16D528, Destruct_16D528, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t member = obj + 0x48;
    g.st32(obj + 0x3C, 0x694C90u);
    g.st32(obj + 0x34, 0x694CB0u);
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x44)});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, member});
    call(rdram, ctx, runtime, 0x1FEB08u, {member});
    call(rdram, ctx, runtime, 0x1FEFB0u, {member, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0016d528

// ===== 0x16D5B0 HandleMessage_16D5B0 (was 0016d5b0_HandleMessage_16D5B0.cpp) =====
// 0x16D5B0 HandleMessage_16D5B0(obj, msg): DoNothing_13C2F0 (0x13C2F0)(obj); when msg->+0 is obj->+0x48: two debug
// messages (VarArgsStub1691F0 (0x1691F0)(2, 0x694C50, 0, the id's +0x14 or 0) and (1, 0x694C70, 0, obj->+0x44)), then
// func_10D908 (0x10D908)(the word 0x3382F0, obj->+0x44, 1, 1)
#include "ps2x_decomp.h"
namespace fn_0016d5b0 {
PS2X_DECOMP(0x16D5B0, HandleMessage_16D5B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    const uint32_t mine = g.ld32(obj + 0x48);
    setReg(ctx, 2, mine);
    if (id != mine)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x690000u);
    const uint32_t detail = id != 0 ? g.ld32(id + 0x14) : 0u;
    call(rdram, ctx, runtime, 0x1691F0u, {2, 0x694C50u, 0, detail});
    call(rdram, ctx, runtime, 0x1691F0u, {1, 0x694C70u, 0, g.ld32(obj + 0x44)});
    call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), g.ld32(obj + 0x44), 1, 1});
    retVoid(ctx);
}
} // namespace fn_0016d5b0

// ===== 0x16D648 DestroyStatics_16D648 (was 0016d648_DestroyStatics_16D648.cpp) =====
// 0x16D648 DestroyStatics_16D648(): the file's static destructor (called from the .dtors list): FileStatics_16D418(1, 0xFFFF), the
// "destroy, all priorities" call of the file's statics function.
#include "ps2x_decomp.h"
namespace fn_0016d648 {
PS2X_DECOMP(0x16D648, DestroyStatics_16D648, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 4, 1u);
    setReg(ctx, 5, 0xFFFFu);
    call(rdram, ctx, runtime, 0x16D418u, {}); // FileStatics_16D418(1, 0xFFFF)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0016d648

// ===== 0x16D668 StaticDestructors_16D668 (was 0016d668_StaticDestructors_16D668.cpp) =====
// 0x16D668 StaticDestructors_16D668(): runs the static destructors of one source file: func_16D418 (0x16D418)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016d668 {
PS2X_DECOMP(0x16D668, StaticDestructors_16D668, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16D418u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016d668

// ===== 0x16D688 HandleMessage_16D688 (was 0016d688_HandleMessage_16D688.cpp) =====
// 0x16D688 HandleMessage_16D688(obj, msg): DoNothing_13C2F0 (0x13C2F0)(obj, msg), then by the message id:
// - obj+0x44's: releases the sound ref 0x6CBDC0 (with +0x4C set) or 0x6CBDB8 when it is live (NotifyAndRelease
//   (0x1FF460)({ref, obj+0x50})), copies the time +0x58 to +0x68 and, unless +0x6C is already set, takes the ref
//   0x6F8880 into obj+0x38 (Call1FECD8IfNot701A70 (0x1FF260)(obj+0x38, 0x6F8880, 0, 0x8000)) and sets +0x6C.
// - 0x6F8880's: counts +0x68 down by the data's step (msg+4 -> +8) and, once it is <= 0, releases 0x6CBDD0 (with
//   +0x4C set) or 0x6CBDC8 when live ({ref, obj+0x60}), releases obj+0x38 (ReleaseRef (0x1FEC30)(obj+0x38,
//   0x6F8880)) and clears +0x6C.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md). The c.le.s compare
// follows host IEEE rules (NaN, Inf, denormals), which the EE FPU does not have.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0016d688 {
PS2X_DECOMP(0x16D688, HandleMessage_16D688, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t box = frame.at(0);
    // releases the ref in the word `word` when it is not the empty ref 0x701A70 and still live
    const auto releaseSound = [&](uint32_t word, uint32_t owner) {
        const uint32_t ref = g.ld32(word);
        if (ref == g.ld32(0x701A70u) || g.ld32(ref) == 0)
            return;
        g.st32(box, ref);
        g.st32(box + 4, owner);
        call(rdram, ctx, runtime, 0x1FF460u, {box, owner});
    };
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0x44))
    {
        releaseSound(g.ld32(obj + 0x4C) != 0 ? 0x6CBDC0u : 0x6CBDB8u, obj + 0x50);
        ctx->f[0] = g.ldf(obj + 0x58);
        const uint32_t playing = g.ld32(obj + 0x6C);
        g.stf(obj + 0x68, ctx->f[0]);
        if (playing != 0)
            return ret(ctx, playing);
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
        g.st32(obj + 0x6C, 1);
        return ret(ctx, 1);
    }
    const uint32_t tick = g.ld32(0x6F8880u);
    if (id != tick)
        return ret(ctx, tick);
    const uint32_t data = g.ld32(msg + 4);
    ctx->f[1] = g.ldf(data + 8);
    ctx->f[2] = 0.0f;
    ctx->f[0] = sub_s(g.ldf(obj + 0x68), ctx->f[1]);
    g.stf(obj + 0x68, ctx->f[0]);
    if (!le_s(ctx->f[0], ctx->f[2]))
        return ret(ctx, data);
    releaseSound(g.ld32(obj + 0x4C) != 0 ? 0x6CBDD0u : 0x6CBDC8u, obj + 0x60);
    const uint32_t result = call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    g.st32(obj + 0x6C, 0);
    ret(ctx, result);
}
} // namespace fn_0016d688

// ===== 0x16D838 ReadRecords_16D838 (was 0016d838_ReadRecords_16D838.cpp) =====
// 0x16D838 ReadRecords_16D838(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF6C0)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x694D10): type 0 AssignRef1FECD8 (0x1FF3D0)(obj + 0x38, obj + 0x44, data, 0), 1 copies the
// first word of the data to obj+0x4C, 2 / 3 / 4 / 5 its first float to obj+0x54 / +0x58 / +0x5C / +0x64. Each step
// moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without
// records).
#include "ps2x_decomp.h"
namespace fn_0016d838 {
PS2X_DECOMP(0x16D838, ReadRecords_16D838, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6BF6C0u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    static const uint32_t kFloatAt[6] = {0, 0, 0x54, 0x58, 0x5C, 0x64};
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type == 0)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, record + 8, 0});
        else if (type == 1)
            g.st32(obj + 0x4C, g.ld32(record + 8));
        else if (type < 6)
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + kFloatAt[type], ctx->f[0]);
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0016d838

// ===== 0x16D950 FileStatics_16D950 (was 0016d950_FileStatics_16D950.cpp) =====
// 0x16D950 FileStatics_16D950(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF6C0 = func_1FC9A8 (0x1FC9A8)(0x694D90) and the
// pool
// at 0x6BF6C8 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x694D90, New16DA10_16D9C8 (0x16D9C8), 0x70));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0016d950 {
PS2X_DECOMP(0x16D950, FileStatics_16D950, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF6C0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x694D90u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF6C8u, 0x694D90u, 0x16D9C8u, 0x70});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF6C8u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0016d950

// ===== 0x16D9C8 New16DA10_16D9C8 (was 0016d9c8_New16DA10_16D9C8.cpp) =====
// 0x16D9C8 New16DA10_16D9C8(owner): allocates 0x70 bytes (func_2023C0 (0x2023C0)(0x70, 2)),
// constructs it with func_16DA10 (0x16DA10)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0016d9c8 {
PS2X_DECOMP(0x16D9C8, New16DA10_16D9C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x70, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x16DA10u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0016d9c8

// ===== 0x16DA10 Construct_16DA10 (was 0016da10_Construct_16DA10.cpp) =====
// 0x16DA10 Construct_16DA10(obj): base constructor func_13C168 (0x13C168)(obj), vtables +0x3C = 0x694D70 and
// +0x34 = 0x694D28, the ref at +0x44 cleared (ClearRef (0x1FEF98)), +0x58 = -1.0f, +0x50 +0x54 +0x5C +0x60 +0x64
// +0x6C = 0; returns obj (f0 = -1.0f)
#include "ps2x_decomp.h"
namespace fn_0016da10 {
PS2X_DECOMP(0x16DA10, Construct_16DA10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x694D70u);
    g.st32(obj + 0x34, 0x694D28u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x44});
    const uint32_t minusOne = 0xBF800000u; // -1.0f
    ctx->f[0] = asFloat(minusOne);
    g.st32(obj + 0x50, 0);
    g.st32(obj + 0x58, minusOne);
    g.st32(obj + 0x5C, 0);
    g.st32(obj + 0x54, 0);
    g.st32(obj + 0x64, 0);
    g.st32(obj + 0x6C, 0);
    g.st32(obj + 0x50, 0);
    g.st32(obj + 0x60, 0);
    setReg(ctx, 3, obj + 0x50);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0016da10

// ===== 0x16DA88 Destruct_16DA88 (was 0016da88_Destruct_16DA88.cpp) =====
// 0x16DA88 Destruct_16DA88(obj, flags): vtables +0x3C = 0x694D70 and +0x34 = 0x694D28; func_1FEC30 (0x1FEC30)(obj +
// 0x38, obj + 0x44) and func_1FEB08 (0x1FEB08)(obj + 0x44); leaves the per-frame list (func_1FEC30(obj + 0x38,
// 0x6F8880)) when +0x6C is set; destroys the member +0x44 (DeletingDtor (0x1FEFB0)(obj + 0x44, 2)); then the base
// func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0016da88 {
PS2X_DECOMP(0x16DA88, Destruct_16DA88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x694D70u);
    g.st32(obj + 0x34, 0x694D28u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    if (g.ld32(obj + 0x6C) != 0)
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x44, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0016da88

// ===== 0x16DB28 StaticConstructors_16DB28 (was 0016db28_StaticConstructors_16DB28.cpp) =====
// 0x16DB28 StaticConstructors_16DB28(): runs the static constructors of one source file: func_16D950 (0x16D950)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016db28 {
PS2X_DECOMP(0x16DB28, StaticConstructors_16DB28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16D950u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016db28

// ===== 0x16DB48 StaticDestructors_16DB48 (was 0016db48_StaticDestructors_16DB48.cpp) =====
// 0x16DB48 StaticDestructors_16DB48(): runs the static destructors of one source file: func_16D950 (0x16D950)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016db48 {
PS2X_DECOMP(0x16DB48, StaticDestructors_16DB48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16D950u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016db48

// ===== 0x16DB68 HandleMessage_16DB68 (was 0016db68_HandleMessage_16DB68.cpp) =====
// 0x16DB68 HandleMessage_16DB68(obj, msg): unless a message box is open (func_1AE480 0x1AE480), the message obj->+0x44
// registers 0x6F8898 on the list +0x38 (Call1FECD8IfNot701A70 0x1FF260 with 0, 0x8000), calls SetGlobal339CEC
// (0x1D75F8; +0x5C = 1) when Global339CE0 (0x1D7550) is set, and opens the box "msg_box_ok" (0x694DB0) for obj->+0x54
// (func_1AD780 0x1AD780, into +0x58; SetFloat18 0x1AE3F0 with 0.3). The message 0x6F8898 unregisters it, calls
// ClearIfZero_339CEC (0x1D75D8) when +0x5C is set and plays the sound ref +0x4C (NotifyAndRelease 0x1FF460 on the
// stack pair {ref, 0}) when it is not the empty ref 0x701A70 and is live.
#include "ps2x_decomp.h"
namespace fn_0016db68 {
PS2X_DECOMP(0x16DB68, HandleMessage_16DB68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t id = g.ld32(arg(ctx, 1));
    const Frame frame(ctx, 0x50);
    const uint32_t pair = frame.at(0x10);
    constexpr uint32_t kOk = 0x6F8898u;
    setReg(ctx, 5, id);
    setReg(ctx, 3, 0x700000u);
    if (id == g.ld32(obj + 0x44))
    {
        call(rdram, ctx, runtime, 0x1AE480u);
        if (reg64(ctx, 2) != 0)
            return retVoid(ctx);
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, kOk, 0, 0x8000u});
        call(rdram, ctx, runtime, 0x1D7550u);
        if (reg64(ctx, 2) != 0)
        {
            call(rdram, ctx, runtime, 0x1D75F8u);
            g.st32(obj + 0x5C, 1);
        }
        g.st32(frame.at(0), 0);
        const uint32_t box =
            call(rdram, ctx, runtime, 0x1AD780u, {g.ld32(obj + 0x54), 0x694DB0u, 0, 0, 0, 0, 0, 0}); // "msg_box_ok"
        ctx->f[12] = std::bit_cast<float>(0x3E99999Au); // 0.3
        g.st32(obj + 0x58, box);
        call(rdram, ctx, runtime, 0x1AE3F0u, {box});
        return retVoid(ctx);
    }
    const uint32_t ok = g.ld32(kOk);
    setReg(ctx, 2, ok);
    if (id != ok)
        return retVoid(ctx);
    call(rdram, ctx, runtime, 0x1AE480u);
    if (reg64(ctx, 2) != 0)
        return retVoid(ctx);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, kOk});
    if (g.ld32(obj + 0x5C) != 0)
        call(rdram, ctx, runtime, 0x1D75D8u);
    setReg(ctx, 3, 0x700000u);
    const uint32_t ref = g.ld32(obj + 0x4C), empty = g.ld32(0x701A70u);
    setReg(ctx, 4, ref);
    setReg(ctx, 2, empty);
    if (ref == empty)
        return retVoid(ctx);
    setReg(ctx, 2, pair);
    if (g.ld32(ref) == 0)
        return retVoid(ctx);
    g.st32(pair, ref);
    g.st32(pair + 4, 0);
    setReg(ctx, 4, pair);
    call(rdram, ctx, runtime, 0x1FF460u);
    retVoid(ctx);
}
} // namespace fn_0016db68

// ===== 0x16DCA0 ReadRecords_16DCA0 (was 0016dca0_ReadRecords_16DCA0.cpp) =====
// 0x16DCA0 ReadRecords_16DCA0(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF6D0)) and walks its records {size, type, data...} until a
// size of 0: type 0 goes to AssignRef1FECD8 (0x1FF3D0)(obj + 0x38, obj + 0x44, its data, 0), type 1 to
// Call1FEB08Then1FE690 (0x1FF380)(obj + 0x4C, its data, 0), type 2 is copied (DuplicateString (0x206D58)(its data,
// 0)) to obj+0x54. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the
// last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_0016dca0 {
PS2X_DECOMP(0x16DCA0, ReadRecords_16DCA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x50);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF6D0u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type == 1)
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x4C, record + 8, 0});
        else if (type == 0)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, record + 8, 0});
        else if (type == 2)
            g.st32(obj + 0x54, call(rdram, ctx, runtime, 0x206D58u, {record + 8, 0, record + 8}));
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0016dca0

// ===== 0x16DD98 FileStatics_16DD98 (was 0016dd98_FileStatics_16DD98.cpp) =====
// 0x16DD98 FileStatics_16DD98(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF6D0 = func_1FC9A8 (0x1FC9A8)(0x694E28) and the
// pool
// at 0x6BF6D8 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x694E28, New16DE58_16DE10 (0x16DE10), 0x60));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0016dd98 {
PS2X_DECOMP(0x16DD98, FileStatics_16DD98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF6D0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x694E28u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF6D8u, 0x694E28u, 0x16DE10u, 0x60});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF6D8u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0016dd98

// ===== 0x16DE10 New16DE58_16DE10 (was 0016de10_New16DE58_16DE10.cpp) =====
// 0x16DE10 New16DE58_16DE10(owner): allocates 0x60 bytes (func_2023C0 (0x2023C0)(0x60, 2)),
// constructs it with func_16DE58 (0x16DE58)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0016de10 {
PS2X_DECOMP(0x16DE10, New16DE58_16DE10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x60, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x16DE58u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0016de10

// ===== 0x16DE58 Construct_16DE58 (was 0016de58_Construct_16DE58.cpp) =====
// 0x16DE58 Construct_16DE58(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x694E08 and +0x34 = 0x694DC0, the members at +0x44, +0x4C set up (func_1FEF98 (0x1FEF98)); +0x54,
// +0x58, +0x5C = 0; returns obj
#include "ps2x_decomp.h"
namespace fn_0016de58 {
PS2X_DECOMP(0x16DE58, Construct_16DE58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x694E08u);
    g.st32(o + 0x34, 0x694DC0u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x44});
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x4C});
    g.st32(o + 0x54, 0);
    g.st32(o + 0x58, 0);
    g.st32(o + 0x5C, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0016de58

// ===== 0x16DEB8 Destruct_16DEB8 (was 0016deb8_Destruct_16DEB8.cpp) =====
// 0x16DEB8 Destruct_16DEB8(obj, flags): puts back the vtables 0x694E08 (+0x3C) and 0x694DC0 (+0x34), frees the block
// +0x54 (OperatorDelete (0x2022E0), clearing it) and lets go of +0x58 (func_1AE140 (0x1AE140)(it, 1)) where set,
// releases the links +0x44 and +0x4C (ReleaseRef (0x1FEC30)(obj + 0x38, +0x44), func_1FEB08 (0x1FEB08) on both),
// leaves 0x6F8898, destroys the links (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2), +0x4C first) and ends in Destroy_13C210
// (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0016deb8 {
PS2X_DECOMP(0x16DEB8, Destruct_16DEB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x60);
    const uint32_t links = obj + 0x38, first = obj + 0x44, second = obj + 0x4C;
    g.st32(obj + 0x3C, 0x694E08u);
    g.st32(obj + 0x34, 0x694DC0u);
    if (const uint32_t block = g.ld32(obj + 0x54); block != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {block});
        g.st32(obj + 0x54, 0);
    }
    if (const uint32_t other = g.ld32(obj + 0x58); other != 0)
        call(rdram, ctx, runtime, 0x1AE140u, {other, 1});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, first});
    call(rdram, ctx, runtime, 0x1FEB08u, {first});
    call(rdram, ctx, runtime, 0x1FEB08u, {second});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, 0x6F8898u});
    call(rdram, ctx, runtime, 0x1FEFB0u, {second, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {first, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0016deb8

// ===== 0x16DF98 StaticConstructors_16DF98 (was 0016df98_StaticConstructors_16DF98.cpp) =====
// 0x16DF98 StaticConstructors_16DF98(): runs the static constructors of one source file: func_16DD98 (0x16DD98)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016df98 {
PS2X_DECOMP(0x16DF98, StaticConstructors_16DF98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16DD98u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016df98

// ===== 0x16DFB8 StaticDestructors_16DFB8 (was 0016dfb8_StaticDestructors_16DFB8.cpp) =====
// 0x16DFB8 StaticDestructors_16DFB8(): runs the static destructors of one source file: func_16DD98 (0x16DD98)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016dfb8 {
PS2X_DECOMP(0x16DFB8, StaticDestructors_16DFB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16DD98u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016dfb8

// ===== 0x16DFD8 HandleMessage_16DFD8 (was 0016dfd8_HandleMessage_16DFD8.cpp) =====
// 0x16DFD8 HandleMessage_16DFD8(gate, msg): a gate trigger's message handler. After the base DoNothing_13C2F0, a
// position message (id = the object behind +0x44, position at msg+4 ->+4) measures the position against the gate's
// two planes (point +0x6C / normal +0x84 and point +0x78 / normal +0x90) and, when armed (+0xCC and +0x60), checks it
// lies inside the gate box around its part (GetPart40: half widths +0xB4 along normal +0x9C, +0xB8 along +0xA8).
// Inside, crossing plane 1 from in front to behind arms the back trigger (+0x68), else crossing plane 2 arms the
// front trigger (+0x64); an armed front trigger fires when plane 1 is crossed back (from behind to in front), sending
// the ref +0x48 through the vtable entry at +0x34 (+0x40 offset, +0x44 function), logging it and notifying what that
// leaves; the back trigger likewise on plane 2 with the ref +0x50. The plane distances are kept in +0x58 / +0x5C.
// Unarmed it only arms +0x60. Any message with id +0xBC sets +0xCC, one with id +0xC4 clears it. Returns +0xC4.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0016dfd8 {
PS2X_DECOMP(0x16DFD8, HandleMessage_16DFD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gate = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t refPair = frame.at(0x50);
    call(rdram, ctx, runtime, 0x13C2F0u, {gate, msg}); // DoNothing_13C2F0

    // PS2RECOMP-QUIRK: sub.s / mul.s / add.s / neg.s / c.lt.s / c.le.s go through the recompiler's FPU helpers.
    // (pos - origin) . normal, leaving the last product in f0 as the game does
    const auto distance = [&](const float pos[3], const float origin[3], uint32_t normal) {
        const float x = mul_s(sub_s(pos[0], origin[0]), g.ldf(normal));
        const float y = mul_s(sub_s(pos[1], origin[1]), g.ldf(normal + 4));
        ctx->f[0] = mul_s(sub_s(pos[2], origin[2]), g.ldf(normal + 8));
        return add_s(add_s(x, y), ctx->f[0]);
    };
    const auto at = [&](uint32_t p, float v[3]) {
        for (uint32_t c = 0; c < 3; ++c)
            v[c] = g.ldf(p + 4 * c);
    };
    // sends the ref through the vtable entry, logs it and notifies what the entry leaves
    const auto fire = [&](uint32_t refField, uint32_t text) {
        g.st32(refPair, g.ld32(gate + refField));
        g.st32(refPair + 4, 0);
        const uint32_t vtable = g.ld32(gate + 0x34);
        call(rdram, ctx, runtime, g.ld32(vtable + 0x44), {gate + uint32_t(int32_t(int16_t(g.ld16(vtable + 0x40)))), refPair});
        const uint32_t ref = g.ld32(gate + refField);
        call(rdram, ctx, runtime, 0x1691F0u, {4, text, 0, ref != 0 ? g.ld32(ref + 0x14) : 0u}); // VarArgsStub1691F0
        const uint32_t left = g.ld32(refPair);
        if (left != g.ld32(0x701A70u) && g.ld32(left) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {refPair}); // NotifyAndRelease
    };

    const uint32_t idObject = g.ld32(gate + 0x44);
    const uint32_t data = g.ld32(msg + 4);
    if (idObject != 0 && g.ld32(msg) == g.ld32(idObject) && data != 0)
    {
        float pos[3], origin[3];
        at(data + 4, pos);
        const uint32_t part = call(rdram, ctx, runtime, 0x13C330u, {gate}); // GetPart40
        at(gate + 0x6C, origin);
        const float d1 = distance(pos, origin, gate + 0x84);
        at(gate + 0x78, origin);
        const float d2 = distance(pos, origin, gate + 0x90);
        [&] {
            if (g.ld32(gate + 0xCC) == 0 || g.ld32(gate + 0x60) == 0)
            {
                g.st32(gate + 0x60, 1);
                return;
            }
            float centre[3];
            at(part, centre);
            const float across = distance(pos, centre, gate + 0x9C);
            const float up = distance(pos, centre, gate + 0xA8);
            const float height = g.ldf(gate + 0xB8);
            if (!lt_s(up, height))
                return;
            ctx->f[0] = neg_s(height);
            if (!lt_s(ctx->f[0], up))
                return;
            const float width = g.ldf(gate + 0xB4);
            ctx->f[0] = width;
            if (!lt_s(across, width))
                return;
            ctx->f[0] = neg_s(width);
            if (!lt_s(ctx->f[0], across))
                return;

            ctx->f[0] = g.ldf(gate + 0x58);
            if (le_s(0.0f, ctx->f[0]) && lt_s(d1, 0.0f))
                g.st32(gate + 0x68, 1);
            else
            {
                ctx->f[0] = g.ldf(gate + 0x5C);
                if (le_s(0.0f, ctx->f[0]) && lt_s(d2, 0.0f))
                    g.st32(gate + 0x64, 1);
            }
            if (g.ld32(gate + 0x64) != 0)
            {
                ctx->f[0] = g.ldf(gate + 0x58);
                if (lt_s(ctx->f[0], 0.0f) && le_s(0.0f, d1))
                {
                    fire(0x48, 0x694E40u);
                    g.st32(gate + 0x64, 0);
                    return;
                }
            }
            if (g.ld32(gate + 0x68) == 0)
                return;
            ctx->f[0] = g.ldf(gate + 0x5C);
            if (!lt_s(ctx->f[0], 0.0f) || !le_s(0.0f, d2))
                return;
            fire(0x50, 0x694E68u);
            g.st32(gate + 0x68, 0);
        }();
        g.stf(gate + 0x58, d1);
        g.stf(gate + 0x5C, d2);
    }
    if (g.ld32(msg) == g.ld32(gate + 0xBC))
        g.st32(gate + 0xCC, 1);
    if (g.ld32(msg) == g.ld32(gate + 0xC4))
        g.st32(gate + 0xCC, 0);
    ret(ctx, g.ld32(gate + 0xC4));
}
} // namespace fn_0016dfd8

// ===== 0x16E3F0 ReadRecords_16E3F0 (was 0016e3f0_ReadRecords_16E3F0.cpp) =====
// 0x16E3F0 ReadRecords_16E3F0(obj, src): after func_13BF68 (0x13BF68)(obj, src), the chunk reader on the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x701A68)) looks for a type 1 record: the first one sets the
// box from the parts (GetPart10 0x13C350 the size, GetPart40 0x13C330 the centre): corners +0x6C = centre - size/2
// and +0x78 = centre + size/2, the size's direction +0x84 (Vec3Normalize 0x24EA20) and its opposite +0x90, half the
// lengths (Vec3Length 0x24EAA0) of GetPart20 / GetPart30 at +0xB4 / +0xB8 and their directions at +0x9C / +0xA8.
// A second reader (key 0x6BF6E4) then walks all records by type (table 0x694E90): 0 sets +0xCC to value != 0;
// 1 / 2 refs into +0xBC / +0xC4 (AssignRef1FECD8 0x1FF3D0 with +0x38); 3 / 4 Call1FEB08Then1FE690 (0x1FF380) into
// +0x48 / +0x50; 6 swaps the sound +0x44 (ReleaseRef 0x1FEC30) for 0x6BF738 + 8 * value (values 0-3) and starts it
// (Call1FECD8IfNot701A70 0x1FF260, 0, 0x8000). Each step moves the cursor by the size and calls SkipToNextChunk
// (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0016e3f0 {
PS2X_DECOMP(0x16E3F0, ReadRecords_16E3F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x90);
    const uint32_t reader = frame.at(0), half = frame.at(0x10), second = frame.at(0x10);
    const uint32_t normalize = 0x24EA20u, length = 0x24EAA0u, skip = 0x1FC320u;
    const auto initReader = [&](uint32_t at, uint32_t key) {
        setReg(ctx, 4, at);
        setReg64(ctx, 5, src);
        setReg(ctx, 6, key);
        call(rdram, ctx, runtime, 0x1FC700u);
    };
    const auto step = [&](uint32_t at) {
        const uint32_t record = g.ld32(at);
        g.st32(at, record + g.ld32(record));
        call(rdram, ctx, runtime, skip, {at, 1});
    };

    call(rdram, ctx, runtime, 0x13BF68u);
    initReader(reader, g.ld32(0x701A68u));
    // the first type 1 record sets the box
    while (g.ld32(g.ld32(reader)) != 0)
    {
        if (g.ld32(g.ld32(reader) + 4) != 1)
        {
            step(reader);
            continue;
        }
        // PS2RECOMP-QUIRK: mul.s / add.s / sub.s / neg.s go through the recompiler's FPU helpers.
        const float minusHalf = fbits(0xBF000000u), plusHalf = fbits(0x3F000000u);
        const uint32_t size = call(rdram, ctx, runtime, 0x13C350u, {obj}); // GetPart10
        for (uint32_t k = 0; k < 3; ++k)
            g.stf(half + 4 * k, mul_s(g.ldf(size + 4 * k), minusHalf));
        const uint32_t centre = call(rdram, ctx, runtime, 0x13C330u, {obj}); // GetPart40
        for (uint32_t k = 0; k < 3; ++k)
            g.stf(obj + 0x6C + 4 * k, add_s(g.ldf(centre + 4 * k), g.ldf(half + 4 * k)));
        call(rdram, ctx, runtime, normalize, {obj + 0x84, half});
        for (uint32_t k = 0; k < 3; ++k)
            g.stf(obj + 0x78 + 4 * k, sub_s(g.ldf(centre + 4 * k), g.ldf(half + 4 * k)));
        for (uint32_t k = 0; k < 3; ++k)
            g.stf(obj + 0x90 + 4 * k, neg_s(g.ldf(obj + 0x84 + 4 * k)));
        const uint32_t across = call(rdram, ctx, runtime, 0x13C388u, {obj}); // GetPart20
        const uint32_t up = call(rdram, ctx, runtime, 0x13C3C0u, {obj});     // GetPart30
        call(rdram, ctx, runtime, length, {across});
        g.stf(obj + 0xB4, mul_s(ctx->f[0], plusHalf));
        call(rdram, ctx, runtime, length, {up});
        g.stf(obj + 0xB8, mul_s(ctx->f[0], plusHalf));
        call(rdram, ctx, runtime, normalize, {obj + 0x9C, across});
        call(rdram, ctx, runtime, normalize, {obj + 0xA8, up});
        break;
    }

    // the second walk, by type
    initReader(second, g.ld32(0x6BF6E4u));
    if (g.ld32(g.ld32(second)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(second);
        const uint32_t value = record + 8;
        switch (g.ld32(record + 4))
        {
        case 0:
            g.st32(obj + 0xCC, g.ld32(value) != 0 ? 1 : 0);
            break;
        case 1:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xBC, value, 0});
            break;
        case 2:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xC4, value, 0});
            break;
        case 3:
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x48, value, 0});
            break;
        case 4:
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x50, value, 0});
            break;
        case 6:
        {
            if (const uint32_t sound = g.ld32(obj + 0x44); sound != 0)
                call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, sound}); // ReleaseRef
            g.st32(obj + 0x44, 0);
            const uint32_t which = g.ld32(value);
            if (which <= 3)
                g.st32(obj + 0x44, 0x6BF738u + 8 * which);
            if (const uint32_t sound = g.ld32(obj + 0x44); sound != 0)
                call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, sound, 0, 0x8000});
            break;
        }
        default:
            break;
        }
        step(second);
        cursor = g.ld32(second);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0016e3f0

// ===== 0x16E758 FileStatics_16E758 (was 0016e758_FileStatics_16E758.cpp) =====
// 0x16E758 FileStatics_16E758(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the pool at 0x6BF6E0 is set up for the type 0x694F20
// (func_1FE1A8 (0x1FE1A8)(pool, 0x694F20, func_16E7D0 (0x16E7D0), 0xD0)) and the word at 0x6BF6E4 =
// func_1FC9A8 (0x1FC9A8)(0x694F20); else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0016e758 {
PS2X_DECOMP(0x16E758, FileStatics_16E758, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF6E0u, 0x694F20u, 0x16E7D0u, 0xD0});
            g.st32(0x6BF6E4u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x694F20u}));
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF6E0u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0016e758

// ===== 0x16E7D0 Create_16E7D0 (was 0016e7d0_Create_16E7D0.cpp) =====
// 0x16E7D0 Create_16E7D0(arg): factory: allocates 0xD0 bytes (0x2023C0(0xD0, 2)), builds the object in them
// (Construct_16E820(obj, arg)) and returns its interface at obj+0x4, or 0 when there was no memory.
#include "ps2x_decomp.h"
namespace fn_0016e7d0 {
PS2X_DECOMP(0x16E7D0, Create_16E7D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t argReg = reg64(ctx, 4);
    setReg(ctx, 5, 2u);
    setReg64(ctx, 16, argReg);
    setReg(ctx, 4, 0xD0u);
    call(rdram, ctx, runtime, 0x2023C0u, {}); // allocate 0xD0 bytes from pool 2
    setReg64(ctx, 5, argReg);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x16E820u, {}); // Construct_16E820(obj, arg)
    const uint64_t obj = reg64(ctx, 2);
    const uint64_t face = obj == 0 ? 0u : sext(static_cast<uint32_t>(obj) + 0x4u);
    setReg64(ctx, 3, face);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    setReg64(ctx, 2, face);
    retVoid(ctx);
}
} // namespace fn_0016e7d0

// ===== 0x16E818 DoNothing_16E818 (was 0016e818_DoNothing_16E818.cpp) =====
// 0x16E818 DoNothing_16E818(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0016e818 {
PS2X_DECOMP(0x16E818, DoNothing_16E818, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0016e818

// ===== 0x16E820 Construct_16E820 (was 0016e820_Construct_16E820.cpp) =====
// 0x16E820 Construct_16E820(obj): base constructor func_13C168 (0x13C168)(obj), +0x44 = 0, vtables +0x3C =
// 0x694EB0 and +0x34 = 0x694ED0, the refs at +0x48 +0x50 +0xBC +0xC4 cleared (ClearRef (0x1FEF98)), +0x58 ... +0x68
// = 0; returns obj
#include "ps2x_decomp.h"
namespace fn_0016e820 {
PS2X_DECOMP(0x16E820, Construct_16E820, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x3C, 0x694EB0u);
    g.st32(obj + 0x34, 0x694ED0u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x48});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x50});
    for (uint32_t field = 0x58; field <= 0x68; field += 4)
        g.st32(obj + field, 0);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xBC});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xC4});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0016e820

// ===== 0x16E898 Destruct_16E898 (was 0016e898_Destruct_16E898.cpp) =====
// 0x16E898 Destruct_16E898(obj, flags): vtables 0x694EB0 (+0x3C) / 0x694ED0 (+0x34), unregisters the listener +0x38
// from +0x44 (if set), its refs +0xBC / +0xC4 and 0x6F8880 (ReleaseRef 0x1FEC30; func_1FEB08 0x1FEB08 on +0x48, +0x50,
// +0xBC, +0xC4), deletes the refs +0xC4, +0xBC, +0x50, +0x48 (DeletingDtor_1FEFB0 0x1FEFB0 with 2) and ends with
// Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0016e898 {
PS2X_DECOMP(0x16E898, Destruct_16E898, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x80);
    const uint32_t listener = obj + 0x38;
    g.st32(obj + 0x3C, 0x694EB0u);
    g.st32(obj + 0x34, 0x694ED0u);
    setReg(ctx, 2, 0x694EB0u);
    setReg(ctx, 3, 0x694ED0u);
    if (const uint32_t from = g.ld32(obj + 0x44); from != 0)
        call(rdram, ctx, runtime, 0x1FEC30u, {listener, from});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x48});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x50});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, obj + 0xBC});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xBC});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, obj + 0xC4});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xC4});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6F8880u});
    for (const uint32_t ref : {obj + 0xC4, obj + 0xBC, obj + 0x50, obj + 0x48})
        call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0016e898

// ===== 0x16E9B0 StaticConstructors_16E9B0 (was 0016e9b0_StaticConstructors_16E9B0.cpp) =====
// 0x16E9B0 StaticConstructors_16E9B0(): runs the static constructors of one source file: func_16E758 (0x16E758)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016e9b0 {
PS2X_DECOMP(0x16E9B0, StaticConstructors_16E9B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16E758u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016e9b0

// ===== 0x16E9D0 StaticDestructors_16E9D0 (was 0016e9d0_StaticDestructors_16E9D0.cpp) =====
// 0x16E9D0 StaticDestructors_16E9D0(): runs the static destructors of one source file: func_16E758 (0x16E758)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016e9d0 {
PS2X_DECOMP(0x16E9D0, StaticDestructors_16E9D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16E758u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016e9d0

// ===== 0x16E9F0 HandleMessage_16E9F0 (was 0016e9f0_HandleMessage_16E9F0.cpp) =====
// 0x16E9F0 HandleMessage_16E9F0(obj, msg): after the base handler func_13C2F0 (0x13C2F0), for the id obj->+0x44: logs
// VarArgsStub1691F0 (0x1691F0)(2, 0x694F30, 0, id ? id->+0x14 : 0), stops the sound handle at the word 0x6B4510 with
// the position {+0x50, +0x54, +0x4C, +0x5C} (func_1FF460 (0x1FF460)(&{handle, &position}); not the "none" handle
// 0x701A70 or when handle->+0 is 0) and, when +0x58 is set, func_1FEC30 (0x1FEC30)(obj + 0x38, obj + 0x44)
#include "ps2x_decomp.h"
namespace fn_0016e9f0 {
PS2X_DECOMP(0x16E9F0, HandleMessage_16E9F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t position = frame.at(0), request = frame.at(0x10);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    if (id != g.ld32(obj + 0x44))
        return ret(ctx, g.ld32(obj + 0x44));
    call(rdram, ctx, runtime, 0x1691F0u, {2, 0x694F30u, 0, id != 0 ? g.ld32(id + 0x14) : 0u});
    const uint32_t handle = g.ld32(0x6B4510u);
    ctx->f[2] = g.ldf(obj + 0x54);
    ctx->f[0] = g.ldf(obj + 0x50);
    ctx->f[1] = g.ldf(obj + 0x4C);
    g.st32(position + 4, g.ld32(obj + 0x54));
    g.st32(position, g.ld32(obj + 0x50));
    g.st32(position + 8, g.ld32(obj + 0x4C));
    g.st32(position + 0xC, g.ld32(obj + 0x5C));
    setReg(ctx, 5, handle);
    setReg(ctx, 4, g.ld32(0x701A70u));
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
    {
        g.st32(request, handle);
        g.st32(request + 4, position);
        call(rdram, ctx, runtime, 0x1FF460u, {request});
    }
    const uint32_t joined = g.ld32(obj + 0x58);
    setReg(ctx, 5, obj + 0x44);
    if (joined == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    retVoid(ctx);
}
} // namespace fn_0016e9f0

// ===== 0x16EAB8 ReadRecords_16EAB8 (was 0016eab8_ReadRecords_16EAB8.cpp) =====
// 0x16EAB8 ReadRecords_16EAB8(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF6E8)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x694F60): type 0 AssignRef1FECD8 (0x1FF3D0)(obj + 0x38, obj + 0x44, data, 0), 1 / 2 / 3 copy
// the first float of the data to obj+0x4C / +0x50 / +0x54, 4 / 5 the first word to obj+0x58 / +0x5C. Each step moves
// the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_0016eab8 {
PS2X_DECOMP(0x16EAB8, ReadRecords_16EAB8, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6BF6E8u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type == 0)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, record + 8, 0});
        else if (type <= 3)
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + 0x4C + (type - 1) * 4, ctx->f[0]);
        }
        else if (type <= 5)
            g.st32(obj + 0x58 + (type - 4) * 4, g.ld32(record + 8));
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0016eab8

// ===== 0x16EBD0 FileStatics_16EBD0 (was 0016ebd0_FileStatics_16EBD0.cpp) =====
// 0x16EBD0 FileStatics_16EBD0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF6E8 = func_1FC9A8 (0x1FC9A8)(0x694FE0) and the
// pool
// at 0x6BF6F0 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x694FE0, func_16EC50 (0x16EC50), 0x60));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0016ebd0 {
PS2X_DECOMP(0x16EBD0, FileStatics_16EBD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF6E8u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x694FE0u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF6F0u, 0x694FE0u, 0x16EC50u, 0x60});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF6F0u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0016ebd0

// ===== 0x16EC50 Create_16EC50 (was 0016ec50_Create_16EC50.cpp) =====
// 0x16EC50 Create_16EC50(arg): factory: allocates 0x60 bytes (0x2023C0(0x60, 2)), builds the object in them
// (Construct_16EC98(obj, arg)) and returns its interface at obj+0x4, or 0 when there was no memory.
#include "ps2x_decomp.h"
namespace fn_0016ec50 {
PS2X_DECOMP(0x16EC50, Create_16EC50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t argReg = reg64(ctx, 4);
    setReg(ctx, 5, 2u);
    setReg64(ctx, 16, argReg);
    setReg(ctx, 4, 0x60u);
    call(rdram, ctx, runtime, 0x2023C0u, {}); // allocate 0x60 bytes from pool 2
    setReg64(ctx, 5, argReg);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x16EC98u, {}); // Construct_16EC98(obj, arg)
    const uint64_t obj = reg64(ctx, 2);
    const uint64_t face = obj == 0 ? 0u : sext(static_cast<uint32_t>(obj) + 0x4u);
    setReg64(ctx, 3, face);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    setReg64(ctx, 2, face);
    retVoid(ctx);
}
} // namespace fn_0016ec50

// ===== 0x16EC98 Construct_16EC98 (was 0016ec98_Construct_16EC98.cpp) =====
// 0x16EC98 Construct_16EC98(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x694FC0 and +0x34 = 0x694F78, the members at +0x44 set up (func_1FEF98 (0x1FEF98)); +0x4C, +0x50,
// +0x54, +0x58 = 0; returns obj
#include "ps2x_decomp.h"
namespace fn_0016ec98 {
PS2X_DECOMP(0x16EC98, Construct_16EC98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x694FC0u);
    g.st32(o + 0x34, 0x694F78u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x44});
    g.st32(o + 0x4C, 0);
    g.st32(o + 0x50, 0);
    g.st32(o + 0x54, 0);
    g.st32(o + 0x58, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0016ec98

// ===== 0x16ECF0 Destruct_16ECF0 (was 0016ecf0_Destruct_16ECF0.cpp) =====
// 0x16ECF0 Destruct_16ECF0(obj, flags): vtables +0x3C = 0x694FC0 and +0x34 = 0x694F78; func_1FEC30 (0x1FEC30)(obj +
// 0x38, obj + 0x44); func_1FEB08 (0x1FEB08)(obj + 0x44); DeletingDtor_1FEFB0 (0x1FEFB0)(obj + 0x44, 2); then the base
// func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0016ecf0 {
PS2X_DECOMP(0x16ECF0, Destruct_16ECF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t member = obj + 0x44;
    g.st32(obj + 0x3C, 0x694FC0u);
    g.st32(obj + 0x34, 0x694F78u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, member});
    call(rdram, ctx, runtime, 0x1FEB08u, {member});
    call(rdram, ctx, runtime, 0x1FEFB0u, {member, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0016ecf0

// ===== 0x16ED70 StaticConstructors_16ED70 (was 0016ed70_StaticConstructors_16ED70.cpp) =====
// 0x16ED70 StaticConstructors_16ED70(): runs the static constructors of one source file: func_16EBD0 (0x16EBD0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016ed70 {
PS2X_DECOMP(0x16ED70, StaticConstructors_16ED70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16EBD0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016ed70

// ===== 0x16ED90 StaticDestructors_16ED90 (was 0016ed90_StaticDestructors_16ED90.cpp) =====
// 0x16ED90 StaticDestructors_16ED90(): runs the static destructors of one source file: func_16EBD0 (0x16EBD0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016ed90 {
PS2X_DECOMP(0x16ED90, StaticDestructors_16ED90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16EBD0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016ed90

// ===== 0x16EDB0 ReadRecords_16EDB0 (was 0016edb0_ReadRecords_16EDB0.cpp) =====
// 0x16EDB0 ReadRecords_16EDB0(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF6F8)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x695000): type 0 / 1 AssignRef1FECD8 (0x1FF3D0)(obj + 0x38, obj + 0x44 / obj + 0x4C, data,
// 0), 2-5 copy the float to obj+0x54 / +0x5C / +0x58 / +0x60, 6 the word to obj+0x64. Each step moves the cursor by
// the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_0016edb0 {
PS2X_DECOMP(0x16EDB0, ReadRecords_16EDB0, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6BF6F8u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        constexpr uint32_t kFloatField[4] = {0x54u, 0x5Cu, 0x58u, 0x60u};
        switch (type)
        {
        case 0: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, record + 8, 0}); break;
        case 1: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x4C, record + 8, 0}); break;
        case 2:
        case 3:
        case 4:
        case 5:
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + kFloatField[type - 2], ctx->f[0]);
            break;
        case 6: g.st32(obj + 0x64, g.ld32(record + 8)); break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0016edb0

// ===== 0x16EED8 FileStatics_16EED8 (was 0016eed8_FileStatics_16EED8.cpp) =====
// 0x16EED8 FileStatics_16EED8(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF6F8 = func_1FC9A8 (0x1FC9A8)(0x695088) and the
// pool
// at 0x6BF700 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x695088, New16EF98_16EF50 (0x16EF50), 0x6C));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0016eed8 {
PS2X_DECOMP(0x16EED8, FileStatics_16EED8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF6F8u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x695088u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF700u, 0x695088u, 0x16EF50u, 0x6C});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF700u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0016eed8

// ===== 0x16EF50 New16EF98_16EF50 (was 0016ef50_New16EF98_16EF50.cpp) =====
// 0x16EF50 New16EF98_16EF50(owner): allocates 0x6C bytes (func_2023C0 (0x2023C0)(0x6C, 2)),
// constructs it with func_16EF98 (0x16EF98)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0016ef50 {
PS2X_DECOMP(0x16EF50, New16EF98_16EF50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x6C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x16EF98u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0016ef50

// ===== 0x16EF98 Construct_16EF98 (was 0016ef98_Construct_16EF98.cpp) =====
// 0x16EF98 Construct_16EF98(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x695068 and +0x34 = 0x695020, the members at +0x44, +0x4C set up (func_1FEF98 (0x1FEF98)); +0x54,
// +0x58, +0x60, +0x64 = 0; +0x5C = 1.0f; returns obj
#include "ps2x_decomp.h"
namespace fn_0016ef98 {
PS2X_DECOMP(0x16EF98, Construct_16EF98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x695068u);
    g.st32(o + 0x34, 0x695020u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x44});
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x4C});
    ctx->f[0] = 1.0f;
    g.st32(o + 0x54, 0);
    g.st32(o + 0x58, 0);
    g.st32(o + 0x60, 0);
    g.st32(o + 0x64, 0);
    g.st32(o + 0x5C, 0x3F800000u); // 1.0f
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0016ef98

// ===== 0x16F008 Destruct_16F008 (was 0016f008_Destruct_16F008.cpp) =====
// 0x16F008 Destruct_16F008(obj, flags): vtables +0x3C = 0x695068 and +0x34 = 0x695020; for the members +0x44 and +0x4C:
// func_1FEC30 (0x1FEC30)(obj + 0x38, m) and func_1FEB08 (0x1FEB08)(m); leaves the per-frame list (func_1FEC30(obj +
// 0x38, 0x6F8880)); destroys the members (DeletingDtor (0x1FEFB0)(m, 2), +0x4C first); then the base func_13C210
// (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0016f008 {
PS2X_DECOMP(0x16F008, Destruct_16F008, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x695068u);
    g.st32(obj + 0x34, 0x695020u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x4C});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x4C});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x4C, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x44, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0016f008

// ===== 0x16F0D0 HandleMessage_16F0D0 (was 0016f0d0_HandleMessage_16F0D0.cpp) =====
// 0x16F0D0 HandleMessage_16F0D0(obj, msg): after the base handler func_13C2F0 (0x13C2F0): id obj->+0x44 ->
// Update_16F170 (0x16F170)(obj); id obj->+0x4C -> Update_16F1D0 (0x16F1D0)(obj); the per-frame id (word 0x6F8880)
// counts the float timer +0x68 down by msg->+4->+4 and runs Update_16F1D0(obj) once it reaches 0

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0016f0d0 {
PS2X_DECOMP(0x16F0D0, HandleMessage_16F0D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 4, id);
    if (id == g.ld32(obj + 0x44))
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x16F170u);
        return retVoid(ctx);
    }
    if (id == g.ld32(obj + 0x4C))
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x16F1D0u);
        return retVoid(ctx);
    }
    if (id != g.ld32(0x6F8880u))
        return ret(ctx, 0x700000u);
    const uint32_t update = g.ld32(msg + 4);
    const float step = g.ldf(update + 4);
    const float left = sub_s(g.ldf(obj + 0x68), step);
    ctx->f[0] = left;
    ctx->f[1] = step;
    ctx->f[2] = 0.0f;
    g.stf(obj + 0x68, left);
    setReg(ctx, 2, update);
    if (setCC(ctx, le_s(left, 0.0f)))
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x16F1D0u);
    }
    retVoid(ctx);
}
} // namespace fn_0016f0d0

// ===== 0x16F170 Update_16F170 (was 0016f170_Update_16F170.cpp) =====
// 0x16F170 Update_16F170(obj): func_1D7588 (0x1D7588)(obj) with the floats at +0x5C and +0x54; then when the
// float at +0x60 is above 0 it goes to +0x68 and func_1FF260 (0x1FF260)(obj + 0x38, 0x6F8880, 0, 0x8000)
#include "ps2x_decomp.h"
namespace fn_0016f170 {
PS2X_DECOMP(0x16F170, Update_16F170, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[12] = g.ldf(obj + 0x5C);
    ctx->f[13] = g.ldf(obj + 0x54);
    call(rdram, ctx, runtime, 0x1D7588u);
    ctx->f[1] = g.ldf(obj + 0x60);
    ctx->f[0] = 0.0f;
    if (setCC(ctx, ctx->f[0] < ctx->f[1]))
    {
        g.st32(obj + 0x68, g.ld32(obj + 0x60));
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    }
    retVoid(ctx);
}
} // namespace fn_0016f170

// ===== 0x16F1D0 Update_16F1D0 (was 0016f1d0_Update_16F1D0.cpp) =====
// 0x16F1D0 Update_16F1D0(obj): func_1D7588 (0x1D7588)(obj) with 1.0 and the float at +0x58; when +0x64 is set,
// removes obj + 0x44 and obj + 0x4C from the list at obj + 0x38 (func_1FEC30 (0x1FEC30)); then removes 0x6F8880 too
#include "ps2x_decomp.h"
namespace fn_0016f1d0 {
PS2X_DECOMP(0x16F1D0, Update_16F1D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[12] = 1.0f;
    ctx->f[13] = g.ldf(obj + 0x58);
    call(rdram, ctx, runtime, 0x1D7588u);
    if (g.ld32(obj + 0x64) != 0)
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x4C});
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    retVoid(ctx);
}
} // namespace fn_0016f1d0

// ===== 0x16F240 StaticConstructors_16F240 (was 0016f240_StaticConstructors_16F240.cpp) =====
// 0x16F240 StaticConstructors_16F240(): runs the static constructors of one source file: func_16EED8 (0x16EED8)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016f240 {
PS2X_DECOMP(0x16F240, StaticConstructors_16F240, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16EED8u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016f240

// ===== 0x16F260 StaticDestructors_16F260 (was 0016f260_StaticDestructors_16F260.cpp) =====
// 0x16F260 StaticDestructors_16F260(): runs the static destructors of one source file: func_16EED8 (0x16EED8)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016f260 {
PS2X_DECOMP(0x16F260, StaticDestructors_16F260, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16EED8u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016f260

// ===== 0x16F280 ReadRecords_16F280 (was 0016f280_ReadRecords_16F280.cpp) =====
// 0x16F280 ReadRecords_16F280(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF708)) and walks its records {size, type, data...} until a
// size of 0: a record of type 0 goes to func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0x44, its data, 0); each step moves
// the cursor by the size and calls func_1FC320 (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_0016f280 {
PS2X_DECOMP(0x16F280, ReadRecords_16F280, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6BF708u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        if (g.ld32(record + 4) == 0)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, record + 8, 0});
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0016f280

// ===== 0x16F328 FileStatics_16F328 (was 0016f328_FileStatics_16F328.cpp) =====
// 0x16F328 FileStatics_16F328(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF708 = func_1FC9A8 (0x1FC9A8)(0x695108) and the
// pool
// at 0x6BF710 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x695108, New16F3E8_16F3A0 (0x16F3A0), 0x4C));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0016f328 {
PS2X_DECOMP(0x16F328, FileStatics_16F328, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF708u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x695108u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF710u, 0x695108u, 0x16F3A0u, 0x4C});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF710u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0016f328

// ===== 0x16F3A0 New16F3E8_16F3A0 (was 0016f3a0_New16F3E8_16F3A0.cpp) =====
// 0x16F3A0 New16F3E8_16F3A0(owner): allocates 0x4C bytes (func_2023C0 (0x2023C0)(0x4C, 2)),
// constructs it with func_16F3E8 (0x16F3E8)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0016f3a0 {
PS2X_DECOMP(0x16F3A0, New16F3E8_16F3A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x4C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x16F3E8u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0016f3a0

// ===== 0x16F3E8 Construct_16F3E8 (was 0016f3e8_Construct_16F3E8.cpp) =====
// 0x16F3E8 Construct_16F3E8(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x6950E8 and +0x34 = 0x6950A0, the members at +0x44 set up (func_1FEF98 (0x1FEF98)); then
// func_1FF260 (0x1FF260)(obj + 0x38, 0x6F8880, 0, 0x8000); returns obj
#include "ps2x_decomp.h"
namespace fn_0016f3e8 {
PS2X_DECOMP(0x16F3E8, Construct_16F3E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x6950E8u);
    g.st32(o + 0x34, 0x6950A0u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x44});
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6F8880u, 0, 0x8000});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0016f3e8

// ===== 0x16F448 Destruct_16F448 (was 0016f448_Destruct_16F448.cpp) =====
// 0x16F448 Destruct_16F448(obj, flags): vtables +0x3C = 0x6950E8 and +0x34 = 0x6950A0; func_1FEC30 (0x1FEC30)(obj +
// 0x38, 0x6F8880); func_1FEB08 (0x1FEB08)(obj + 0x44); DeletingDtor_1FEFB0 (0x1FEFB0)(obj + 0x44, 2); then the base
// func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0016f448 {
PS2X_DECOMP(0x16F448, Destruct_16F448, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t member = obj + 0x44;
    g.st32(obj + 0x3C, 0x6950E8u);
    g.st32(obj + 0x34, 0x6950A0u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEB08u, {member});
    call(rdram, ctx, runtime, 0x1FEFB0u, {member, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0016f448

// ===== 0x16F4C8 StopOnMessage_16F4C8 (was 0016f4c8_StopOnMessage_16F4C8.cpp) =====
// 0x16F4C8 StopOnMessage_16F4C8(obj, msg): DoNothing_13C2F0 (0x13C2F0)(obj); when msg->+0 is the id in the word
// 0x6F8880: stops the sound handle obj->+0x44 (func_1FF460 (0x1FF460)(&{handle, 0}), not for the "none" handle at
// 0x701A70 or when handle->+0 is 0) and takes obj + 0x38 off that list (func_1FEC30 (0x1FEC30)(obj + 0x38, 0x6F8880))
#include "ps2x_decomp.h"
namespace fn_0016f4c8 {
PS2X_DECOMP(0x16F4C8, StopOnMessage_16F4C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(0x6F8880u);
    setReg(ctx, 2, id);
    if (g.ld32(msg) != id)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t handle = g.ld32(obj + 0x44);
    g.st32(frame.at(0), handle);
    g.st32(frame.at(4), 0);
    if (handle != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(handle));
        if (g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    retVoid(ctx);
}
} // namespace fn_0016f4c8

// ===== 0x16F548 StaticConstructors_16F548 (was 0016f548_StaticConstructors_16F548.cpp) =====
// 0x16F548 StaticConstructors_16F548(): runs the static constructors of one source file: func_16F328 (0x16F328)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016f548 {
PS2X_DECOMP(0x16F548, StaticConstructors_16F548, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16F328u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016f548

// ===== 0x16F568 StaticDestructors_16F568 (was 0016f568_StaticDestructors_16F568.cpp) =====
// 0x16F568 StaticDestructors_16F568(): runs the static destructors of one source file: func_16F328 (0x16F328)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016f568 {
PS2X_DECOMP(0x16F568, StaticDestructors_16F568, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16F328u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016f568

// ===== 0x16F588 HandleMessage_16F588 (was 0016f588_HandleMessage_16F588.cpp) =====
// 0x16F588 HandleMessage_16F588(obj, msg): for the message obj->+0x44 it unregisters that and registers 0x6F8898 on
// the list +0x38 (ReleaseRef 0x1FEC30, Call1FECD8IfNot701A70 0x1FF260 with 0, 0x8000), calls SetGlobal339CEC
// (0x1D75F8), plays the sound ref 0x6B4358, then func_10D908 (0x10D908)(0x3382F0, 0, 1, 1) and func_1EFC50
// (0x1EFC50)(0x6B4120, 0, 1, 1, 0, 1.0). For the message 0x6F8898, unless HasNonZero10_6B4120 (0x1EF8E0), it
// unregisters 0x6F8898 and plays the sound ref obj->+0x4C. A sound ref plays (NotifyAndRelease 0x1FF460 on the stack
// pair {ref, 0}) when it is not the empty ref 0x701A70 and is live.
#include "ps2x_decomp.h"
namespace fn_0016f588 {
PS2X_DECOMP(0x16F588, HandleMessage_16F588, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t pair = frame.at(0), list = obj + 0x38;
    constexpr uint32_t kOff = 0x6F8898u;
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 4, id);
    setReg(ctx, 5, obj + 0x44);
    // a sound ref: played when it is not the empty one and is live (a1 is left as it is)
    const auto play = [&](uint32_t ref) {
        const uint32_t empty = g.ld32(0x701A70u);
        setReg(ctx, 2, empty);
        if (ref == empty)
            return;
        setReg(ctx, 2, g.ld32(ref));
        if (g.ld32(ref) == 0)
            return;
        g.st32(pair, ref);
        g.st32(pair + 4, 0);
        setReg(ctx, 4, pair);
        call(rdram, ctx, runtime, 0x1FF460u);
    };
    if (id == g.ld32(obj + 0x44))
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0x44});
        call(rdram, ctx, runtime, 0x1FF260u, {list, kOff, 0, 0x8000u});
        call(rdram, ctx, runtime, 0x1D75F8u);
        const uint32_t ref = g.ld32(0x6B4358u);
        setReg(ctx, 3, ref);
        setReg(ctx, 4, 0x700000u);
        if (ref != g.ld32(0x701A70u))
        {
            setReg(ctx, 4, pair);
            if (g.ld32(ref) != 0)
            {
                g.st32(pair, ref);
                g.st32(pair + 4, 0);
                call(rdram, ctx, runtime, 0x1FF460u);
            }
        }
        call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), 0, 1, 1});
        ctx->f[12] = 1.0f;
        call(rdram, ctx, runtime, 0x1EFC50u, {g.ld32(0x6B4120u), 0, 1, 1, 0});
        return retVoid(ctx);
    }
    const uint32_t off = g.ld32(kOff);
    setReg(ctx, 2, off);
    if (id != off)
        return retVoid(ctx);
    if (call(rdram, ctx, runtime, 0x1EF8E0u) != 0)
        return retVoid(ctx);
    call(rdram, ctx, runtime, 0x1FEC30u, {list, kOff});
    const uint32_t ref = g.ld32(obj + 0x4C);
    setReg(ctx, 4, ref);
    const uint32_t empty = g.ld32(0x701A70u);
    setReg(ctx, 3, empty);
    setReg(ctx, 2, 0x700000u);
    if (ref == empty)
        return retVoid(ctx);
    (void)play;
    setReg(ctx, 2, g.ld32(ref));
    if (g.ld32(ref) == 0)
        return retVoid(ctx);
    g.st32(pair, ref);
    g.st32(pair + 4, 0);
    setReg(ctx, 4, pair);
    call(rdram, ctx, runtime, 0x1FF460u);
    retVoid(ctx);
}
} // namespace fn_0016f588

// ===== 0x16F6C0 ReadRecords_16F6C0 (was 0016f6c0_ReadRecords_16F6C0.cpp) =====
// 0x16F6C0 ReadRecords_16F6C0(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF718)) and walks its records {size, type, data...} until a
// size of 0: type 0 goes to AssignRef1FECD8 (0x1FF3D0)(obj + 0x38, obj + 0x44, its data, 0), type 1 to
// Call1FEB08Then1FE690 (0x1FF380)(obj + 0x4C, its data, 0). Each step moves the cursor by the size and calls
// SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_0016f6c0 {
PS2X_DECOMP(0x16F6C0, ReadRecords_16F6C0, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6BF718u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type == 0)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, record + 8, 0});
        else if (type == 1)
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x4C, record + 8, 0});
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0016f6c0

// ===== 0x16F790 FileStatics_16F790 (was 0016f790_FileStatics_16F790.cpp) =====
// 0x16F790 FileStatics_16F790(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF718 = func_1FC9A8 (0x1FC9A8)(0x695180) and the
// pool
// at 0x6BF720 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x695180, New16F850_16F808 (0x16F808), 0x54));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0016f790 {
PS2X_DECOMP(0x16F790, FileStatics_16F790, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF718u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x695180u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF720u, 0x695180u, 0x16F808u, 0x54});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF720u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0016f790
