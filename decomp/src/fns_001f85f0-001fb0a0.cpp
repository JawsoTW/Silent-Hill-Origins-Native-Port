// Hand-written game functions 0x1F85F0 to 0x1FB0A0 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1F85F0 SjThrow_1F85F0
//   0x1F8768 SjPopAndThrow_1F8768
//   0x1F8880 CallEhMatcher_1F8880
//   0x1F88C8 GetShort6
//   0x1F88D0 GetShort4
//   0x1F88D8 FindTightestRange
//   0x1F89B0 FindCoveringEntry_1F89B0
//   0x1F8AF8 ResolveSlot_1F8AF8
//   0x1F8B80 Combine1F8AF8Pair
//   0x1F8C00 MakeRef_1FA780
//   0x1F8C90 Nothing_1F8C90
//   0x1F8C98 UnwindToHandler_1F8C98
//   0x1F8FC8 Throw_1F8FC8
//   0x1F91A8 Rethrow_1F91A8
//   0x1F9390 muldi3
//   0x1F93F0 Terminate_1F93F0
//   0x1F9428 SwapHandler_5BF248
//   0x1F9438 Unexpected_1F9438
//   0x1F9478 FirstWordOfHandlerBlock
//   0x1F9498 Touch_1F8510
//   0x1F94D0 NewOrTerminate_1F94D0
//   0x1F94F8 CallFree_1F94F8
//   0x1F9518 ResolveCached
//   0x1F9588 NewNode_1F9518
//   0x1F9618 EndCatch_1F9618
//   0x1F96E0 ClearHandlerFlag_1F96E0
//   0x1F9710 CheckEhSpec_1F9710
//   0x1F98C8 ThrowNew6A2EB0_1F98C8
//   0x1F9948 ThrowNew6A2E98_1F9948
//   0x1F99C8 UncaughtException_1F99C8
//   0x1F9A00 CallSlot4AndLoad
//   0x1F9A28 Dtor_1F9A28
//   0x1F9A58 SetVtable_6A2CE0
//   0x1F9A70 TypeInfoOf_bad_exception
//   0x1F9AC0 Dtor_1F9AC0
//   0x1F9AF0 SetVtable_6A2CF8
//   0x1F9B08 GetOrInit_6B4148
//   0x1F9B48 ReadVarint
//   0x1F9B90 ReadSVarint
//   0x1F9BE0 MergeByKey
//   0x1F9CE0 EndFdeSort
//   0x1F9F48 CountUsedRecords
//   0x1F9F90 CollectSpans
//   0x1FA018 InitObject
//   0x1FA158 FindFde
//   0x1FA240 ReadCieAugmentation_1FA240
//   0x1FA348 ExecuteCfaInsn_1FA348
//   0x1FA6E0 RegisterFrameInfo
//   0x1FA708 DeregisterFrameInfo
//   0x1FA780 FrameStateFor_1FA780
//   0x1FA958 SplitFdes_1FA958
//   0x1FAAD0 SwapHandler_5BF5DC
//   0x1FAAE0 ReturnSecond_1FAAE0
//   0x1FAAE8 ReturnSecond_1FAAE8
//   0x1FAAF0 BadAllocWhat
//   0x1FAB00 GetOrInit_7354A0
//   0x1FAB50 Dtor_1FAB50
//   0x1FAB80 DeletingDtor_6A2EC8
//   0x1FABB0 SameNamePtr
//   0x1FABF0 InitObj_6A2E50
//   0x1FAC18 InitObj_6A2E68
//   0x1FAC38 InitTypeInfo_6A2E80
//   0x1FAC58 UpcastIfSameType
//   0x1FAC88 SiTypeInfoDcast
//   0x1FAD20 ClassDcast_1FAD20
//   0x1FAEF8 InitTypeInfo_6A2E50
//   0x1FAF18 TypeInfoOf_class_type_info
//   0x1FAF68 TypeInfoDtor_1FAF68
//   0x1FAF88 InitTypeInfo_6A2E68
//   0x1FAFA8 TypeInfoOf_si_type_info
//   0x1FAFF8 TypeInfoDtor_1FAFF8
//   0x1FB018 InitTypeInfo_6A2E80b
//   0x1FB030 TypeInfoOf_user_type_info
//   0x1FB080 TypeInfoDtor_1FB080
//   0x1FB0A0 Dtor_1FB0A0

// ===== 0x1F85F0 SjThrow_1F85F0 (was 001f85f0_SjThrow_1F85F0.cpp) =====
// 0x1F85F0 SjThrow_1F85F0(): the setjmp/longjmp throw (__sjthrow). With the exception context (the function at
// 0x5BEC54): when the top handler record (*(ctx+4)) has cleanups (+4), records a builtin_setjmp in this frame (the
// record {top, 0, jmpbuf {fp, 0x1F86A8, sp}} at fp+0) and makes it the top, runs the cleanups (each {next, fn, arg}
// is popped, then fn(arg, 2)) and puts the old top back; a throw out of a cleanup comes back to 0x1F86A8 and calls
// 0x1F8430 (terminate). Then, unless there is an exception (+8) and a handler record with a jmpbuf: terminate. Pops the
// top record and longjmps to it: fp, sp and pc from its jmpbuf (+8, +0x10, +0xC).
// 0x750-byte frame (fp = sp): records at +0, the context +0x640, &top +0x644, &cleanups +0x648, self +0x64C.
// Tested in the kit in jump-out mode (JUMPOUT=1, decomp-0900/JUMPOUT.md): 4,000 cases match up to the point
// where it jumps out or calls something that never returns, mutants caught. Not yet run in the game.
// Entered with pc = 0x1F86A8 it is the setjmp landing (fp, sp restored by the longjmp); the kit does not test that
// entry.
#include "ps2x_decomp.h"
namespace fn_001f85f0 {
PS2X_DECOMP(0x1F85F0, SjThrow_1F85F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    // fp +0x6D0, ra +0x6E0, s7 .. s0 +0x6C0 .. +0x650, f20 .. f31 +0x6F0 .. +0x748 (never restored here)
    const auto saveRegs = [&](uint32_t base) {
        g.st64(base + 0x6D0u, reg64(ctx, 30));
        g.st64(base + 0x6E0u, reg64(ctx, 31));
        for (int k = 0; k < 8; ++k)
            g.st64(base + 0x6C0u - k * 0x10u, reg64(ctx, 23 - k));
        for (int k = 0; k < 12; ++k)
            g.stf(base + 0x6F0u + k * 8u, ctx->f[20 + k]);
    };
    // (the registers each step leaves are mirrored: the fake callees in the test kit log a0-t3)
    const bool landing = ctx->pc == 0x1F86A8u; // a longjmp back into our own setjmp
    uint32_t fp;
    bool withCleanups = true;
    uint32_t link = reg(ctx, 31); // ra: the link of the last jal / jalr (left in ra at the longjmp)
    if (landing)
        fp = reg(ctx, 30);
    else
    {
        const uint32_t sp = reg(ctx, 29) - 0x750u; // no Frame: the frame is left by the longjmp
        setReg(ctx, 29, sp);
        saveRegs(sp);
        fp = sp;
        setReg(ctx, 30, fp);
        const uint32_t ehc = call(rdram, ctx, runtime, g.ld32(0x5BEC54u)); // the exception context
        link = 0x1F865Cu;
        g.st32(fp + 0x640u, ehc);
        const uint32_t top = g.ld32(ehc + 4u);
        setReg(ctx, 3, top);
        setReg(ctx, 5, top + 4u);
        g.st32(fp + 0x644u, ehc + 4u);
        g.st32(fp + 0x648u, top + 4u);
        if (g.ld32(top + 4u) == 0)
        {
            withCleanups = false;
            setReg(ctx, 2, 0x200000u);
        }
        else
        {
            g.st32(fp + 0x0u, top); // our record: next = the old top, no cleanups
            g.st32(fp + 0x4u, 0u);
            g.st32(fp + 0x8u, fp); // builtin_setjmp: fp, landing, sp
            g.st32(fp + 0xCu, 0x1F86A8u);
            g.st32(fp + 0x64Cu, fp);
            g.st32(fp + 0x10u, sp);
            setReg(ctx, 3, fp + 8u);
        }
    }
    if (withCleanups)
    {
        if (!landing)
        {
            g.st32(g.ld32(fp + 0x644u), g.ld32(fp + 0x64Cu)); // our record is the top while the cleanups run
            setReg(ctx, 6, g.ld32(fp + 0x644u));
            uint32_t c = g.ld32(g.ld32(fp + 0x648u));
            setReg(ctx, 3, c);
            while (c != 0)
            {
                const uint32_t next = g.ld32(c), arg0 = g.ld32(c + 8u), fn = g.ld32(c + 4u);
                const uint32_t slot = g.ld32(fp + 0x648u);
                setReg(ctx, 2, next);
                setReg(ctx, 6, slot);
                setReg(ctx, 3, fn);
                g.st32(slot, next); // pop it, then run it
                call(rdram, ctx, runtime, fn, {arg0, 2u});
                link = 0x1F86ECu;
                c = g.ld32(g.ld32(fp + 0x648u));
                setReg(ctx, 3, c);
            }
            setReg(ctx, 5, g.ld32(fp + 0x64Cu));
            setReg(ctx, 6, g.ld32(fp + 0x644u));
            const uint32_t oldTop = g.ld32(g.ld32(fp + 0x64Cu));
            setReg(ctx, 2, oldTop);
            g.st32(g.ld32(fp + 0x644u), oldTop); // the old top again
        }
        else
        {
            setReg(ctx, 2, g.ld32(fp + 0x64Cu));
            call(rdram, ctx, runtime, 0x1F8430u); // a cleanup threw: terminate
        }
    }
    const uint32_t ehc = g.ld32(fp + 0x640u);
    setReg(ctx, 3, ehc);
    const uint32_t thrown = g.ld32(ehc + 8u);
    setReg(ctx, 2, thrown);
    setReg(ctx, 5, g.ld32(fp + 0x644u));
    uint32_t rec = 0;
    bool ok = false;
    if (thrown != 0)
    {
        rec = g.ld32(g.ld32(fp + 0x644u));
        setReg(ctx, 4, rec);
        setReg(ctx, 2, g.ld32(rec));
        setReg(ctx, 3, rec + 8u);
        ok = g.ld32(rec) != 0;
    }
    if (!ok)
    {
        call(rdram, ctx, runtime, 0x1F8430u); // terminate
        setReg(ctx, 6, g.ld32(fp + 0x644u));
        rec = g.ld32(g.ld32(fp + 0x644u));
        setReg(ctx, 3, rec + 8u);
    }
    setReg(ctx, 5, g.ld32(fp + 0x644u));
    g.st32(g.ld32(fp + 0x644u), g.ld32(rec)); // pop it
    setReg(ctx, 4, rec);
    setReg(ctx, 30, g.ld32(rec + 8u)); // __builtin_longjmp
    const uint32_t to = g.ld32(rec + 0xCu);
    setReg(ctx, 2, to);
    setReg(ctx, 29, g.ld32(rec + 0x10u));
    setReg(ctx, 31, link);
    ctx->pc = to;
}
} // namespace fn_001f85f0

// ===== 0x1F8768 SjPopAndThrow_1F8768 (was 001f8768_SjPopAndThrow_1F8768.cpp) =====
// 0x1F8768 SjPopAndThrow_1F8768(): __sjpopnthrow: pops the top handler record and throws again. When the top record
// (*(ctx+4) of the exception context from the function at 0x5BEC54) has cleanups (+4), records a builtin_setjmp in this
// frame (as 0x1F85F0; landing 0x1F8810, which is also where the normal path goes on), makes it the top, runs the
// cleanups ({next, fn, arg} popped, then fn(arg, 2)) and puts the old top back. Then pops one record and calls
// 0x1F85F0 (SjThrow), which never comes back (the code after it is the next function, 0x1F8880).
// 0x750-byte frame: records at +0, &top +0x640, &cleanups +0x644, self +0x648.
// Tested in the kit in jump-out mode (JUMPOUT=1, decomp-0900/JUMPOUT.md): 4,000 cases match up to the point
// where it jumps out or calls something that never returns, mutants caught. Not yet run in the game.
// Entered with pc = 0x1F8810 it is the setjmp landing (sp restored by the longjmp); the kit does not test that
// entry.
#include "ps2x_decomp.h"
namespace fn_001f8768 {
PS2X_DECOMP(0x1F8768, SjPopAndThrow_1F8768, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    // fp +0x6D0, ra +0x6E0, s7 .. s0 +0x6C0 .. +0x650, f20 .. f31 +0x6F0 .. +0x748 (never restored here)
    const auto saveRegs = [&](uint32_t base) {
        g.st64(base + 0x6D0u, reg64(ctx, 30));
        g.st64(base + 0x6E0u, reg64(ctx, 31));
        for (int k = 0; k < 8; ++k)
            g.st64(base + 0x6C0u - k * 0x10u, reg64(ctx, 23 - k));
        for (int k = 0; k < 12; ++k)
            g.stf(base + 0x6F0u + k * 8u, ctx->f[20 + k]);
    };
    // (the registers each step leaves are mirrored: the fake callees in the test kit log a0-t3)
    const bool landing = ctx->pc == 0x1F8810u;
    uint32_t sp = reg(ctx, 29);
    bool withCleanups = true;
    if (!landing)
    {
        sp -= 0x750u; // no Frame: never popped
        setReg(ctx, 29, sp);
        saveRegs(sp);
        const uint32_t ehc = call(rdram, ctx, runtime, g.ld32(0x5BEC54u)); // the exception context
        const uint32_t top = g.ld32(ehc + 4u);
        setReg(ctx, 3, top);
        g.st32(sp + 0x640u, ehc + 4u);
        g.st32(sp + 0x644u, top + 4u);
        if (g.ld32(top + 4u) == 0)
        {
            withCleanups = false;
            setReg(ctx, 2, 0x200000u);
        }
        else
        {
            g.st32(sp + 0x0u, top);
            g.st32(sp + 0x4u, 0u);
            g.st32(sp + 0x8u, sp); // builtin_setjmp: fp (= sp here), landing, sp
            g.st32(sp + 0xCu, 0x1F8810u);
            g.st32(sp + 0x648u, sp);
            g.st32(sp + 0x10u, sp);
            setReg(ctx, 2, 0x1F8810u);
            setReg(ctx, 3, sp + 8u);
        }
    }
    if (withCleanups) // 0x1F8810
    {
        g.st32(g.ld32(sp + 0x640u), g.ld32(sp + 0x648u));
        uint32_t c = g.ld32(g.ld32(sp + 0x644u));
        setReg(ctx, 2, g.ld32(sp + 0x644u));
        setReg(ctx, 3, c);
        while (c != 0)
        {
            const uint32_t next = g.ld32(c), arg0 = g.ld32(c + 8u), fn = g.ld32(c + 4u);
            const uint32_t slot = g.ld32(sp + 0x644u);
            setReg(ctx, 2, next);
            setReg(ctx, 6, slot);
            setReg(ctx, 3, fn);
            g.st32(slot, next);
            call(rdram, ctx, runtime, fn, {arg0, 2u});
            c = g.ld32(g.ld32(sp + 0x644u));
            setReg(ctx, 2, c);
            setReg(ctx, 3, c);
        }
        const uint32_t oldTop = g.ld32(g.ld32(sp + 0x648u));
        g.st32(g.ld32(sp + 0x640u), oldTop);
    }
    const uint32_t topSlot = g.ld32(sp + 0x640u);
    const uint32_t rec = g.ld32(topSlot);
    const uint32_t next = g.ld32(rec);
    setReg(ctx, 6, topSlot);
    setReg(ctx, 2, rec);
    setReg(ctx, 3, next);
    g.st32(topSlot, next); // pop one record
    call(rdram, ctx, runtime, 0x1F85F0u); // SjThrow: never comes back
    setReg(ctx, 31, 0x1F8880u); // falls into the next function
    ctx->pc = 0x1F8880u;
}
} // namespace fn_001f8768

// ===== 0x1F8880 CallEhMatcher_1F8880 (was 001f8880_CallEhMatcher_1F8880.cpp) =====
// 0x1F8880 CallEhMatcher_1F8880(type): the current exception (the word at 0x1F8510()+0): when its matcher (+0) is
// set, returns matcher(exception, type, 0) != 0; otherwise 0. 0x20-byte frame: s0 +0, ra +0x10.
#include "ps2x_decomp.h"
namespace fn_001f8880 {
PS2X_DECOMP(0x1F8880, CallEhMatcher_1F8880, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    g.st64(sp + 0x0u, reg64(ctx, 16));
    g.st64(sp + 0x10u, reg64(ctx, 31));
    setReg64(ctx, 16, reg64(ctx, 4));
    const uint32_t globals = call(rdram, ctx, runtime, 0x1F8510u);
    const uint32_t exc = g.ld32(globals);
    setReg(ctx, 4, exc);
    const uint32_t matcher = g.ld32(exc);
    setReg(ctx, 2, matcher);
    setReg64(ctx, 5, reg64(ctx, 16));
    uint32_t result = 0;
    if (matcher != 0)
    {
        setReg(ctx, 6, 0u);
        call(rdram, ctx, runtime, matcher);
        result = reg64(ctx, 2) != 0 ? 1u : 0u; // sltu v0, zero, v0 (the whole register)
    }
    setReg64(ctx, 31, g.ld64(sp + 0x10u));
    setReg64(ctx, 16, g.ld64(sp + 0x0u));
    ret(ctx, result);
}
} // namespace fn_001f8880

// ===== 0x1F88C8 GetShort6 (was 001f88c8_GetShort6.cpp) =====
// 0x1F88C8 GetShort6(p): the signed 16-bit value at p+6.
#include "ps2x_decomp.h"
namespace fn_001f88c8 {
PS2X_DECOMP(0x1F88C8, GetShort6, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, static_cast<uint32_t>(static_cast<int16_t>(ld16(rdram, arg(ctx, 0) + 6u))));
}
} // namespace fn_001f88c8

// ===== 0x1F88D0 GetShort4 (was 001f88d0_GetShort4.cpp) =====
// 0x1F88D0 GetShort4(p): the signed 16-bit value at p+4.
#include "ps2x_decomp.h"
namespace fn_001f88d0 {
PS2X_DECOMP(0x1F88D0, GetShort4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, static_cast<uint32_t>(static_cast<int16_t>(ld16(rdram, arg(ctx, 0) + 4u))));
}
} // namespace fn_001f88d0

// ===== 0x1F88D8 FindTightestRange (was 001f88d8_FindTightestRange.cpp) =====
// 0x1F88D8 FindTightestRange(x, table): table of {lo, hi, value} ending with lo = -1; among the entries with
// lo <= x < hi (unsigned; x the whole register) keeps the first one, replacing it by a later one that lies inside it
// (hi <= best.hi and best.lo <= lo); once one is found, stops at the first entry with x < lo. Returns its value, or 0
// (also for a null table).
#include "ps2x_decomp.h"
namespace fn_001f88d8 {
PS2X_DECOMP(0x1F88D8, FindTightestRange, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tbl = arg(ctx, 1);
    const uint64_t x = reg64(ctx, 4);
    if (reg64(ctx, 5) == 0)
        return ret(ctx, 0);
    int32_t best = -1;
    if (g.ld32(tbl) != 0xFFFFFFFFu)
    {
        uint32_t p = tbl;
        int32_t idx = 0;
        for (;;)
        {
            const uint32_t lo = g.ld32(p);
            bool tail = true;
            if (!(x < sext(lo)))
            {
                const uint32_t hi = g.ld32(p + 4u);
                if (x < sext(hi))
                {
                    tail = false;
                    if (best == -1)
                        best = idx;
                    else
                    {
                        const uint32_t b = static_cast<uint32_t>(best) * 12u + tbl;
                        if (!(g.ld32(b + 4u) < hi) && !(lo < g.ld32(b)))
                            best = idx;
                    }
                }
            }
            if (tail && best >= 0 && x < sext(g.ld32(p)))
                break;
            p += 12u;
            ++idx;
            if (g.ld32(p) == 0xFFFFFFFFu)
                break;
        }
    }
    if (best == -1)
        return ret(ctx, 0);
    ret(ctx, g.ld32(static_cast<uint32_t>(best) * 12u + tbl + 8u));
}
} // namespace fn_001f88d8

// ===== 0x1F89B0 FindCoveringEntry_1F89B0 (was 001f89b0_FindCoveringEntry_1F89B0.cpp) =====
// 0x1F89B0 FindCoveringEntry(pc, table, check, resume, done): walks a table of 0x10-byte entries {+0 start, +4 end,
// +8 value, +0xC data} at table+8, ended by a start of -1, for entries with start <= pc - 1 < end (unsigned). With
// resume set, pc is instead an entry of the table: the walk goes on after it (or from it when its start is -1) and
// looks for its end - 1. An entry without data gives its value (the first one found is kept); an entry with data is
// passed to check's function (check +0: fn(check, data, table)), skipped while check has no function or the
// function answers 0, and otherwise ends the walk with *done = 0. *done starts at 1. Returns the first value found.
#include "ps2x_decomp.h"
namespace fn_001f89b0 {
PS2X_DECOMP(0x1F89B0, FindCoveringEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pc = arg(ctx, 0), table = arg(ctx, 1), check = arg(ctx, 2), resume = arg(ctx, 3);
    const uint32_t done = static_cast<uint32_t>(reg64(ctx, 8));
    const Frame frame(ctx, 0x80);
    for (int s = 0; s <= 6; ++s)
        st<uint64_t>(rdram, frame.at(0x10u * s), reg64(ctx, 16 + s));
    st<uint64_t>(rdram, frame.at(0x70), reg64(ctx, 31));

    uint32_t found = 0;
    g.st32(done, 1u);
    if (table == 0)
    {
        ret(ctx, 0u);
        return;
    }
    const uint32_t entries = table + 8u;
    setReg(ctx, 8, entries);
    uint32_t index = 0, key;
    if (resume != 0)
    {
        index = static_cast<uint32_t>(static_cast<int32_t>(pc - entries) >> 4);
        key = g.ld32(pc + 4u) - 1u;
        if (g.ld32(index * 0x10u + entries) != 0xFFFFFFFFu)
            ++index;
    }
    else
        key = pc - 1u;

    for (uint32_t e = index * 0x10u + entries; g.ld32(e) != 0xFFFFFFFFu; e += 0x10u)
    {
        if (key < g.ld32(e) || !(key < g.ld32(e + 4u)))
            continue;
        const uint32_t data = g.ld32(e + 0xCu);
        if (data == 0)
        {
            if (found == 0)
                found = g.ld32(e + 8u);
            continue;
        }
        const uint32_t fn = g.ld32(check);
        if (fn == 0)
            continue;
        if (call(rdram, ctx, runtime, fn, {check, data, table}) == 0)
            continue;
        if (found == 0)
            found = g.ld32(e + 8u);
        g.st32(done, 0u);
        break;
    }
    ret(ctx, found);
}
} // namespace fn_001f89b0

// ===== 0x1F8AF8 ResolveSlot_1F8AF8 (was 001f8af8_ResolveSlot_1F8AF8.cpp) =====
// 0x1F8AF8 ResolveSlot_1F8AF8(i, obj): slot kinds are bytes at obj+0x29C, slot values 64-bit at obj+0x18. While
// slot i has kind 2 (a redirect) i = the low word of its value. Kind 1: returns obj+0 + that low word; any other
// kind: returns 0x314EA8(1, obj, i).
#include "ps2x_decomp.h"
namespace fn_001f8af8 {
PS2X_DECOMP(0x1F8AF8, ResolveSlot_1F8AF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kKinds = 0x29Cu, kValues = 0x18u;
    const uint32_t obj = arg(ctx, 1);
    const uint32_t kinds = obj + kKinds;
    uint64_t i = reg64(ctx, 4);
    setReg(ctx, 8, kinds);
    if (static_cast<int8_t>(g.ld8(kinds + static_cast<uint32_t>(i))) == 2)
    {
        setReg(ctx, 7, obj + kValues);
        do
            i = sext(static_cast<uint32_t>(g.ld64(obj + kValues + (static_cast<uint32_t>(i) << 3))));
        while (static_cast<int8_t>(g.ld8(kinds + static_cast<uint32_t>(i))) == 2);
    }
    setReg64(ctx, 6, i);
    if (static_cast<int8_t>(g.ld8(kinds + static_cast<uint32_t>(i))) == 1)
    {
        ret(ctx, g.ld32(obj) + g.ld32(obj + (static_cast<uint32_t>(i) << 3) + kValues));
        return;
    }
    setReg(ctx, 4, 1);
    call(rdram, ctx, runtime, 0x314EA8u);
    retVoid(ctx);
}
} // namespace fn_001f8af8

// ===== 0x1F8B80 Combine1F8AF8Pair (was 001f8b80_Combine1F8AF8Pair.cpp) =====
// 0x1F8B80 Combine1F8AF8Pair(a, b, c): x = 0x1F8AF8(a, b, 0), y = 0x1F8AF8(a, c, 0), then returns
// 0x1D7F70(y, x, mode) with mode 16 for a below 31, 8 for a above 63, else 4 (a compared as a signed 64-bit value).
#include "ps2x_decomp.h"
namespace fn_001f8b80 {
PS2X_DECOMP(0x1F8B80, Combine1F8AF8Pair, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t a = reg64(ctx, 4), c = reg64(ctx, 6);
    call(rdram, ctx, runtime, 0x1F8AF8u, {arg(ctx, 0), arg(ctx, 1), 0u});
    const uint64_t x = reg64(ctx, 2);
    setReg64(ctx, 4, a);
    setReg64(ctx, 5, c);
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x1F8AF8u);
    const int64_t sa = static_cast<int64_t>(a);
    const uint32_t mode = sa < 0x1F ? 16u : (sa > 0x3F ? 8u : 4u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, x);
    setReg(ctx, 6, mode);
    call(rdram, ctx, runtime, 0x1D7F70u);
    retVoid(ctx);
}
} // namespace fn_001f8b80

// ===== 0x1F8C00 MakeRef_1FA780 (was 001f8c00_MakeRef_1FA780.cpp) =====
// 0x1F8C00 MakeRef_1FA780(a, obj, c): p = 0x1FA780(a, c) (0 -> returns 0); with s = the u16 at p+0x298: *p = the
// low word at 0x1F8AF8(s, obj, 0) when slot s of obj has a kind (byte at obj+0x29C+s), else obj+0; then *p += p+8.
// Returns p.
#include "ps2x_decomp.h"
namespace fn_001f8c00 {
PS2X_DECOMP(0x1F8C00, MakeRef_1FA780, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    setReg64(ctx, 5, reg64(ctx, 6));
    call(rdram, ctx, runtime, 0x1FA780u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t p = reg(ctx, 2);
    const uint32_t s = g.ld16(p + 0x298u);
    setReg(ctx, 5, obj);
    if (g.ld8(obj + s + 0x29Cu) != 0)
    {
        call(rdram, ctx, runtime, 0x1F8AF8u, {s, obj, 0u});
        g.st32(p, static_cast<uint32_t>(g.ld64(reg(ctx, 2))));
    }
    else
        g.st32(p, g.ld32(obj));
    g.st32(p, g.ld32(p) + g.ld32(p + 8u));
    ret(ctx, p);
}
} // namespace fn_001f8c00

// ===== 0x1F8C90 Nothing_1F8C90 (was 001f8c90_Nothing_1F8C90.cpp) =====
// 0x1F8C90 Nothing_1F8C90(): does nothing.
#include "ps2x_decomp.h"
namespace fn_001f8c90 {
PS2X_DECOMP(0x1F8C90, Nothing_1F8C90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001f8c90

// ===== 0x1F8C98 UnwindToHandler_1F8C98 (was 001f8c98_UnwindToHandler_1F8C98.cpp) =====
// 0x1F8C98 UnwindToHandler_1F8C98(exc, pc, state, frameOut): the unwinder's search-and-restore phase. a3 points at the
// current frame record. Walks the frames (0x1F8C00(pc, frame, previousFrame) gives the next one, 0 at the end): for each
// it asks the frame's language data (+4) for a handler, either with the exception's pending catch (exc+0xC, first frame
// only, 0x1F89B0(.., 1, &found)), as a cleanup when the data's first word is 0xFFFFFFFE (0x1F89B0(.., 0, &found)), or
// plainly (0x1F88D8(pc, data)). A handler with found set ends the walk; one with found clear is remembered (pc, handler
// and a 0x2F0-byte copy of the frame on the stack) the first time and the walk goes on. The next pc comes from
// 0x1F8AF8(slot, frame, previousFrame) minus 1.
// After the walk: a remembered cleanup frame is used instead (0x1F8C90 when the walk also saw a found handler); no
// handler at all calls 0x1F8430 (terminate). The handler goes to exc+0. If the handler's frame is not the first one, the
// state buffer is copied into that frame record and the frames from the first up to it are unwound again, restoring
// each frame's saved registers (0x1F8B80(reg, frame, state) for each of the 0x4F slots whose byte at +0x29C is set,
// skipping the frame's own return-address slot +0x29A). The handler frame goes to *frameOut; returns the handler.
// 0x6A0-byte frame: s0 +0x600 .. s7 +0x670, fp +0x680, ra +0x690; locals frameOut +0x5E4, first pc +0x5E8, remembered
// handler +0x5EC and pc +0x5F0, two flags +0x5F4/+0x5F8, found flag +0x5E0, the frame copy +0x2F0.
// Tested in the kit (4,000 cases match, with tailored frames and callee results); not yet run in the game.
#include "ps2x_decomp.h"
namespace fn_001f8c98 {
PS2X_DECOMP(0x1F8C98, UnwindToHandler_1F8C98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x6A0);
    const uint32_t sp = f.at(0);
    g.st64(sp + 0x680u, reg64(ctx, 30));
    g.st64(sp + 0x660u, reg64(ctx, 22));
    g.st64(sp + 0x650u, reg64(ctx, 21));
    g.st64(sp + 0x640u, reg64(ctx, 20));
    g.st64(sp + 0x630u, reg64(ctx, 19));
    g.st64(sp + 0x600u, reg64(ctx, 16));
    g.st64(sp + 0x690u, reg64(ctx, 31));
    g.st64(sp + 0x670u, reg64(ctx, 23));
    g.st64(sp + 0x620u, reg64(ctx, 18));
    g.st64(sp + 0x610u, reg64(ctx, 17));

    const uint32_t exc = reg(ctx, 4);   // s3
    uint32_t pc = reg(ctx, 5);          // s0
    const uint32_t state = reg(ctx, 6); // fp
    const uint32_t frameOut = reg(ctx, 7);
    uint32_t handler = 0u;              // s5
    uint32_t prev = sp;                 // s4

    // copies a 0x2F0-byte frame record 32 bytes at a time, then the last 16
    const auto copyRecord = [&](uint32_t from, uint32_t to) {
        uint32_t i = 0u;
        for (; i != 0x2E0u; i += 0x20u)
        {
            const uint64_t a = g.ld64(from + i), b = g.ld64(from + i + 8u);
            const uint64_t c = g.ld64(from + i + 0x10u), d = g.ld64(from + i + 0x18u);
            g.st64(to + i, a);
            g.st64(to + i + 8u, b);
            g.st64(to + i + 0x10u, c);
            g.st64(to + i + 0x18u, d);
        }
        const uint64_t a = g.ld64(from + i), b = g.ld64(from + i + 8u);
        g.st64(to + i, a);
        g.st64(to + i + 8u, b);
    };
    // the argument registers the copy loops leave behind (the fake callees log a0-t3)
    const auto copyLeftovers = [&](uint32_t from, bool second) {
        if (!second)
        {
            setReg64(ctx, 4, 1u);
            setReg64(ctx, 5, 1u);
            setReg64(ctx, 6, g.ld64(from + 0x2E0u));
            setReg64(ctx, 7, g.ld64(from + 0x2E8u));
            setReg64(ctx, 8, g.ld64(from + 0x2D8u));
        }
        else
        {
            setReg64(ctx, 8, g.ld64(from + 0x2E0u));
            setReg64(ctx, 4, g.ld64(from + 0x2E8u));
            setReg64(ctx, 5, g.ld64(from + 0x2C8u));
            setReg64(ctx, 6, g.ld64(from + 0x2D0u));
        }
    };
    // the next pc: the frame's return-address slot value minus 1
    const auto nextPc = [&](uint32_t frame, uint32_t before) {
        const uint32_t at = call(rdram, ctx, runtime, 0x1F8AF8u, {(uint32_t)g.ld16(frame + 0x29Au), frame, before});
        return (uint32_t)g.ld64(at) - 1u;
    };

    g.st32(sp + 0x5E4u, frameOut);
    const uint32_t pending = g.ld32(exc + 0xCu);
    const uint32_t lsdaArg = g.ld32(exc + 8u); // s7
    g.st32(sp + 0x5E8u, pc);
    bool first = pending != 0u; // s6
    uint32_t frame = g.ld32(frameOut); // s1
    g.st32(sp + 0x5F4u, 0u);
    g.st32(sp + 0x5F8u, 0u);
    g.st32(sp + 0x5E0u, 0u);

    // walk the frames
    uint32_t cur = frame; // s2
    for (;;)
    {
        cur = frame;
        frame = call(rdram, ctx, runtime, 0x1F8C00u, {pc, cur, prev});
        prev = cur;
        if (frame == 0u)
            break;
        const uint32_t lsda = g.ld32(frame + 4u);
        const bool cleanupOnly = lsda != 0u && g.ld32(lsda) == 0xFFFFFFFEu;
        if (first)
        {
            first = false;
            handler = call(rdram, ctx, runtime, 0x1F89B0u, {g.ld32(exc + 0xCu), lsda, lsdaArg, 1u, sp + 0x5E0u});
            g.st32(exc + 0xCu, 0u);
        }
        else if (cleanupOnly)
            handler = call(rdram, ctx, runtime, 0x1F89B0u, {pc, lsda, lsdaArg, 0u, sp + 0x5E0u});
        else
        {
            setReg(ctx, 6, lsdaArg); // a2 = s7 in the branch's delay slot
            handler = call(rdram, ctx, runtime, 0x1F88D8u, {pc, lsda});
        }

        if (handler != 0u)
        {
            if (g.ld32(sp + 0x5E0u) == 0u)
            {
                g.st32(sp + 0x5F4u, 0u); // a real catch: stop here
                break;
            }
            if (g.ld32(sp + 0x5F8u) == 0u)
            {
                // the first cleanup: remember it
                copyRecord(frame, sp + 0x2F0u);
                copyLeftovers(sp + 0x2F0u, false);
                g.st32(sp + 0x5F0u, pc);
                g.st32(sp + 0x5ECu, handler);
                g.st32(sp + 0x5F8u, 1u);
                g.st32(sp + 0x5F4u, 1u);
            }
        }
        pc = nextPc(frame, cur);
    }

    const uint32_t saw = g.ld32(sp + 0x5F8u);
    const uint32_t both = g.ld32(sp + 0x5F4u);
    setReg(ctx, 5, saw);
    setReg(ctx, 6, both);
    if (saw != 0u)
    {
        frame = sp + 0x2F0u;
        handler = g.ld32(sp + 0x5ECu);
        pc = g.ld32(sp + 0x5F0u);
        if (both != 0u)
            call(rdram, ctx, runtime, 0x1F8C90u);
    }
    if (handler == 0u)
        call(rdram, ctx, runtime, 0x1F8430u); // terminate: never comes back
    g.st32(exc, handler);

    const uint32_t firstPc = g.ld32(sp + 0x5E8u);
    setReg(ctx, 7, firstPc);
    const uint32_t stopPc = pc; // s6
    if (pc != firstPc)
    {
        copyRecord(state, frame);
        copyLeftovers(state, true);
        pc = g.ld32(sp + 0x5E8u);
        setReg(ctx, 7, pc);
        if (g.ld32(sp + 0x5E8u) != stopPc)
        {
            // unwind again from the first frame, restoring saved registers
            do
            {
                cur = frame;
                frame = call(rdram, ctx, runtime, 0x1F8C00u, {pc, cur, prev});
                prev = cur;
                uint32_t raSlot = g.ld16(frame + 0x29Au);
                for (uint32_t r = 0u; (int32_t)r < 0x4F; ++r)
                {
                    if (r == raSlot)
                        continue;
                    if ((int8_t)g.ld8(frame + 0x29Cu + r) == 0)
                        continue;
                    call(rdram, ctx, runtime, 0x1F8B80u, {r, frame, state});
                    raSlot = g.ld16(frame + 0x29Au);
                }
                const uint32_t at = call(rdram, ctx, runtime, 0x1F8AF8u, {raSlot, frame, cur});
                pc = (uint32_t)g.ld64(at) - 1u;
                cur = frame;
            } while (pc != stopPc);
        }
        setReg(ctx, 4, 2u);
        setReg64(ctx, 3, (uint64_t)(int64_t)(int8_t)g.ld8(frame + g.ld16(frame + 0x29Au) + 0x29Cu));
    }
    else
        frame = state;

    g.st32(g.ld32(sp + 0x5E4u), frame);
    setReg64(ctx, 31, g.ld64(sp + 0x690u));
    setReg64(ctx, 30, g.ld64(sp + 0x680u));
    setReg64(ctx, 23, g.ld64(sp + 0x670u));
    setReg64(ctx, 22, g.ld64(sp + 0x660u));
    setReg64(ctx, 21, g.ld64(sp + 0x650u));
    setReg64(ctx, 20, g.ld64(sp + 0x640u));
    setReg64(ctx, 19, g.ld64(sp + 0x630u));
    setReg64(ctx, 18, g.ld64(sp + 0x620u));
    setReg64(ctx, 17, g.ld64(sp + 0x610u));
    setReg64(ctx, 16, g.ld64(sp + 0x600u));
    ret(ctx, handler);
}
} // namespace fn_001f8c98

// ===== 0x1F8FC8 Throw_1F8FC8 (was 001f8fc8_Throw_1F8FC8.cpp) =====
// 0x1F8FC8 Throw_1F8FC8(): the SJLJ-free C++ throw (__throw): finds the handler for the exception being thrown and
// jumps to it. Saves every callee-saved register in a 0x6F0-byte frame, gets the exception context (the function at
// 0x5BEC54; when it has no exception, +8, calls 0x1F8430 terminate), builds the frame state for this frame
// (0x1FA780(0x1F906C, ...); 0 calls terminate) with its CFA = frame + 0x6F0, copies it (0x2F0 bytes) and lets
// 0x1F8C98 (UnwindToHandler) walk the frames from the caller's return address - 1 to the handler, which also writes
// the handler frame's saved registers into this frame. Then the saved ra slot becomes 0x1F9138, every register comes
// back from the frame, and the game returns to 0x1F9138, which jumps to the handler with sp moved by the CFA
// difference (v0 = the exception context).
// Tested in the kit in jump-out mode (JUMPOUT=1, decomp-0900/JUMPOUT.md): 4,000 cases match up to the point
// where it jumps out or calls something that never returns, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"
namespace fn_001f8fc8 {
PS2X_DECOMP(0x1F8FC8, Throw_1F8FC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    // fp +0x670, ra +0x680, s7 .. s0 +0x660 .. +0x5F0, f20 .. f31 +0x690 .. +0x6E8
    const auto saveRegs = [&](uint32_t base) {
        g.st64(base + 0x670u, reg64(ctx, 30));
        g.st64(base + 0x680u, reg64(ctx, 31));
        for (int k = 0; k < 8; ++k)
            g.st64(base + 0x660u - k * 0x10u, reg64(ctx, 23 - k));
        for (int k = 0; k < 12; ++k)
            g.stf(base + 0x690u + k * 8u, ctx->f[20 + k]);
    };
    const auto restoreRegs = [&](uint32_t base) {
        setReg64(ctx, 31, g.ld64(base + 0x680u));
        setReg64(ctx, 30, g.ld64(base + 0x670u));
        for (int k = 0; k < 8; ++k)
            setReg64(ctx, 23 - k, g.ld64(base + 0x660u - k * 0x10u));
        for (int k = 0; k < 12; ++k)
            ctx->f[31 - k] = g.ldf(base + 0x6E8u - k * 8u);
    };
    const auto copyState = [&](uint32_t from, uint32_t to) { // 0x2F0 bytes, 64 bits at a time
        for (uint32_t o = 0; o < 0x2F0u; o += 8u)
            g.st64(to + o, g.ld64(from + o));
    };
    const uint32_t sp = reg(ctx, 29) - 0x6F0u; // no Frame: the frame is left by the jump to the handler
    setReg(ctx, 29, sp);
    saveRegs(sp);
    const uint32_t fp = sp;
    setReg(ctx, 30, fp);
    const uint32_t ehc = call(rdram, ctx, runtime, g.ld32(0x5BEC54u)); // the exception context
    g.st32(fp + 0x5E4u, ehc);
    g.st32(fp + 0x5E8u, fp + 0x2F0u);
    const uint32_t thrown = g.ld32(ehc + 8u);
    g.st32(fp + 0x5E0u, fp);
    setReg(ctx, 2, thrown);
    setReg(ctx, 3, ehc);
    if (thrown == 0)
    {
        call(rdram, ctx, runtime, 0x1F8430u); // terminate
        setReg(ctx, 5, fp + 0x5E0u);
    }
    else
        setReg(ctx, 6, fp + 0x5E0u);
    g.st32(fp + 0x5ECu, fp + 0x5E0u);
    setReg(ctx, 7, 0x200000u);
    const uint32_t state = call(rdram, ctx, runtime, 0x1FA780u, {0x1F906Cu, g.ld32(fp + 0x5E0u)});
    setReg(ctx, 3, state);
    g.st32(fp + 0x5E0u, state);
    if (state == 0)
        call(rdram, ctx, runtime, 0x1F8430u); // terminate
    const uint32_t st = g.ld32(fp + 0x5E0u);
    g.st32(st, fp + 0x6F0u); // this frame's CFA
    copyState(st, g.ld32(fp + 0x5E8u));
    setReg64(ctx, 8, g.ld64(st + 0x2D8u)); // t0: the copy loop's last chunk word
    const uint32_t handler = call(rdram, ctx, runtime, 0x1F8C98u,
                                  {g.ld32(fp + 0x5E4u), g.ld32(fp + 0x680u) - 1u, g.ld32(fp + 0x5E8u), g.ld32(fp + 0x5ECu)});
    const uint32_t move = g.ld32(g.ld32(fp + 0x5E0u)) - g.ld32(g.ld32(fp + 0x5E8u));
    g.st32(fp + 0x680u, 0x1F9138u); // the saved ra's low word
    setReg(ctx, 2, g.ld32(fp + 0x5E4u));
    setReg(ctx, 4, handler);
    setReg(ctx, 3, move);
    restoreRegs(fp); // ra = 0x1F9138 now
    setReg(ctx, 29, fp + 0x6F0u + move); // jr ra (addiu sp, 0x6F0), then at 0x1F9138: jr a0 (addu sp, v1)
    ctx->pc = handler;
}
} // namespace fn_001f8fc8

// ===== 0x1F91A8 Rethrow_1F91A8 (was 001f91a8_Rethrow_1F91A8.cpp) =====
// 0x1F91A8 Rethrow_1F91A8(index): as 0x1F8FC8 (Throw), but first stores index at the exception context's +0xC, and
// works from a 0x700-byte frame (CFA = frame + 0x700; frame state from 0x1FA780(0x1F9254, ...)); the saved ra slot
// becomes 0x1F9320, which jumps to the handler.
// Tested in the kit in jump-out mode (JUMPOUT=1, decomp-0900/JUMPOUT.md): 4,000 cases match up to the point
// where it jumps out or calls something that never returns, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"
namespace fn_001f91a8 {
PS2X_DECOMP(0x1F91A8, Rethrow_1F91A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    // fp +0x680, ra +0x690, s7 .. s0 +0x670 .. +0x600, f20 .. f31 +0x6A0 .. +0x6F8
    const auto saveRegs = [&](uint32_t base) {
        g.st64(base + 0x680u, reg64(ctx, 30));
        g.st64(base + 0x690u, reg64(ctx, 31));
        for (int k = 0; k < 8; ++k)
            g.st64(base + 0x670u - k * 0x10u, reg64(ctx, 23 - k));
        for (int k = 0; k < 12; ++k)
            g.stf(base + 0x6A0u + k * 8u, ctx->f[20 + k]);
    };
    const auto restoreRegs = [&](uint32_t base) {
        setReg64(ctx, 31, g.ld64(base + 0x690u));
        setReg64(ctx, 30, g.ld64(base + 0x680u));
        for (int k = 0; k < 8; ++k)
            setReg64(ctx, 23 - k, g.ld64(base + 0x670u - k * 0x10u));
        for (int k = 0; k < 12; ++k)
            ctx->f[31 - k] = g.ldf(base + 0x6F8u - k * 8u);
    };
    const auto copyState = [&](uint32_t from, uint32_t to) { // 0x2F0 bytes, 64 bits at a time
        for (uint32_t o = 0; o < 0x2F0u; o += 8u)
            g.st64(to + o, g.ld64(from + o));
    };
    const uint32_t sp = reg(ctx, 29) - 0x700u; // no Frame: the frame is left by the jump to the handler
    setReg(ctx, 29, sp);
    saveRegs(sp); // the caller's fp is saved before fp = sp
    const uint32_t fp = sp;
    setReg(ctx, 30, fp);
    g.st32(fp + 0x5E4u, arg(ctx, 0));
    const uint32_t ehc = call(rdram, ctx, runtime, g.ld32(0x5BEC54u)); // the exception context
    g.st32(fp + 0x5E8u, ehc);
    g.st32(fp + 0x5ECu, fp + 0x2F0u);
    const uint32_t thrown = g.ld32(ehc + 8u);
    g.st32(fp + 0x5E0u, fp);
    setReg(ctx, 2, thrown);
    setReg(ctx, 3, ehc);
    if (thrown == 0)
        call(rdram, ctx, runtime, 0x1F8430u); // terminate
    setReg(ctx, 6, g.ld32(fp + 0x5E4u));
    setReg(ctx, 7, fp + 0x5E0u);
    g.st32(g.ld32(fp + 0x5E8u) + 0xCu, g.ld32(fp + 0x5E4u));
    g.st32(fp + 0x5F0u, fp + 0x5E0u);
    setReg(ctx, 8, 0x200000u);
    const uint32_t state = call(rdram, ctx, runtime, 0x1FA780u, {0x1F9254u, g.ld32(fp + 0x5E0u)});
    g.st32(fp + 0x5E0u, state);
    setReg(ctx, 3, state);
    if (state == 0)
        call(rdram, ctx, runtime, 0x1F8430u); // terminate
    const uint32_t st = g.ld32(fp + 0x5E0u);
    g.st32(st, fp + 0x700u); // this frame's CFA
    copyState(st, g.ld32(fp + 0x5ECu));
    setReg64(ctx, 8, g.ld64(st + 0x2D8u)); // t0: the copy loop's last chunk word
    const uint32_t handler = call(rdram, ctx, runtime, 0x1F8C98u,
                                  {g.ld32(fp + 0x5E8u), g.ld32(fp + 0x690u) - 1u, g.ld32(fp + 0x5ECu), g.ld32(fp + 0x5F0u)});
    const uint32_t move = g.ld32(g.ld32(fp + 0x5E0u)) - g.ld32(g.ld32(fp + 0x5ECu));
    g.st32(fp + 0x690u, 0x1F9320u); // the saved ra's low word
    setReg(ctx, 2, g.ld32(fp + 0x5E8u));
    setReg(ctx, 4, handler);
    setReg(ctx, 3, move);
    restoreRegs(fp); // ra = 0x1F9320 now
    setReg(ctx, 29, fp + 0x700u + move); // jr ra (addiu sp, 0x700), then at 0x1F9320: jr a0 (addu sp, v1)
    ctx->pc = handler;
}
} // namespace fn_001f91a8

// ===== 0x1F9390 muldi3 (was 001f9390_muldi3.cpp) =====
// 0x1F9390 __muldi3(a, b): a * b for 64-bit integers (gcc's helper; the low 64 bits, so signed and unsigned agree).
#include "ps2x_decomp.h"
namespace fn_001f9390 {
PS2X_DECOMP(0x1F9390, muldi3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4) * reg64(ctx, 5));
    retVoid(ctx);
}
} // namespace fn_001f9390

// ===== 0x1F93F0 Terminate_1F93F0 (was 001f93f0_Terminate_1F93F0.cpp) =====
// 0x1F93F0 Terminate_1F93F0(): std::terminate: calls the terminate handler (the word at 0x5BEC50), which never comes back.
// 0x10 bytes are taken off sp and ra is saved at +0, then never given back: the code after the call is the start
// of the next function (0x1F9408), which the game runs with ra = 0x1F9408 (the call's link) and this frame still in place.
// Tested in the kit in jump-out mode (JUMPOUT=1, decomp-0900/JUMPOUT.md): 4,000 cases match up to the point
// where it jumps out or calls something that never returns, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"
namespace fn_001f93f0 {
PS2X_DECOMP(0x1F93F0, Terminate_1F93F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp = reg(ctx, 29) - 0x10u; // no Frame: the frame is never popped
    setReg(ctx, 29, sp);
    setReg(ctx, 2, 0x5C0000u);
    const uint32_t handler = g.ld32(0x5BEC50u); // the terminate handler
    setReg(ctx, 3, handler);
    g.st64(sp, reg64(ctx, 31));
    call(rdram, ctx, runtime, handler);
    setReg(ctx, 31, 0x1F9408u); // falls into the next function
    ctx->pc = 0x1F9408u;
}
} // namespace fn_001f93f0

// ===== 0x1F9428 SwapHandler_5BF248 (was 001f9428_SwapHandler_5BF248.cpp) =====
// 0x1F9428 SwapHandler_5BF248(fn): stores fn in the word at 0x5BF248 and returns the old one (a set_*_handler).
#include "ps2x_decomp.h"
namespace fn_001f9428 {
PS2X_DECOMP(0x1F9428, SwapHandler_5BF248, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t old = ld32(rdram, 0x5BF248u);
    st32(rdram, 0x5BF248u, arg(ctx, 0));
    setReg(ctx, 3, 0x5C0000u);
    ret(ctx, old);
}
} // namespace fn_001f9428

// ===== 0x1F9438 Unexpected_1F9438 (was 001f9438_Unexpected_1F9438.cpp) =====
// 0x1F9438 Unexpected_1F9438(): std::unexpected: calls the unexpected handler (the word at 0x5BF248), which never comes back.
// 0x10 bytes are taken off sp and ra is saved at +0, then never given back: the code after the call is the start
// of the next function (0x1F9450), which the game runs with ra = 0x1F9450 (the call's link) and this frame still in place.
// Tested in the kit in jump-out mode (JUMPOUT=1, decomp-0900/JUMPOUT.md): 4,000 cases match up to the point
// where it jumps out or calls something that never returns, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"
namespace fn_001f9438 {
PS2X_DECOMP(0x1F9438, Unexpected_1F9438, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp = reg(ctx, 29) - 0x10u; // no Frame: the frame is never popped
    setReg(ctx, 29, sp);
    setReg(ctx, 2, 0x5C0000u);
    const uint32_t handler = g.ld32(0x5BF248u); // the unexpected handler
    setReg(ctx, 3, handler);
    g.st64(sp, reg64(ctx, 31));
    call(rdram, ctx, runtime, handler);
    setReg(ctx, 31, 0x1F9450u); // falls into the next function
    ctx->pc = 0x1F9450u;
}
} // namespace fn_001f9438

// ===== 0x1F9478 FirstWordOfHandlerBlock (was 001f9478_FirstWordOfHandlerBlock.cpp) =====
// 0x1F9478 FirstWordOfHandlerBlock(): the word at HandlerResultPlus8() (0x1F8510).
#include "ps2x_decomp.h"
namespace fn_001f9478 {
PS2X_DECOMP(0x1F9478, FirstWordOfHandlerBlock, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t block = call(rdram, ctx, runtime, 0x1F8510u);
    ret(ctx, ld32(rdram, block));
}
} // namespace fn_001f9478

// ===== 0x1F9498 Touch_1F8510 (was 001f9498_Touch_1F8510.cpp) =====
// 0x1F9498 Touch_1F8510(): p = *0x1F8510(); p+0x14 = 1 and the 64-bit count at p+0x20 goes up by 1; returns p.
#include "ps2x_decomp.h"
namespace fn_001f9498 {
PS2X_DECOMP(0x1F9498, Touch_1F8510, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x1F8510u);
    const uint32_t p = g.ld32(reg(ctx, 2));
    const uint64_t count = g.ld64(p + 0x20u);
    g.st32(p + 0x14u, 1);
    g.st64(p + 0x20u, count + 1u);
    setReg(ctx, 2, p);
    retVoid(ctx);
}
} // namespace fn_001f9498

// ===== 0x1F94D0 NewOrTerminate_1F94D0 (was 001f94d0_NewOrTerminate_1F94D0.cpp) =====
// 0x1F94D0 NewOrTerminate_1F94D0(size...): C++ operator new: p = 0x3151C8 (Malloc) with the arguments as they are;
// when it gives 0, calls 0x1F93F0 (std::terminate, which runs the terminate handler and never comes back).
// Returns v0 as it is after the last call. (If terminate ever came back, the game would spin at 0x1F94F0, since ra is
// reloaded before that jal; the kit therefore never gives a 0 here.) 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"
namespace fn_001f94d0 {
PS2X_DECOMP(0x1F94D0, NewOrTerminate_1F94D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x3151C8u);
    setReg64(ctx, 31, g.ld64(sp));
    if (reg64(ctx, 2) == 0) // bnez tests the whole register
    {
        call(rdram, ctx, runtime, 0x1F93F0u); // std::terminate
    }
    retVoid(ctx);
}
} // namespace fn_001f94d0

// ===== 0x1F94F8 CallFree_1F94F8 (was 001f94f8_CallFree_1F94F8.cpp) =====
// 0x1F94F8 CallFree_1F94F8(p): free(p) (0x315218); returns what it returns.
#include "ps2x_decomp.h"
namespace fn_001f94f8 {
PS2X_DECOMP(0x1F94F8, CallFree_1F94F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x315218u);
    retVoid(ctx);
}
} // namespace fn_001f94f8

// ===== 0x1F9518 ResolveCached (was 001f9518_ResolveCached.cpp) =====
// 0x1F9518 ResolveCached(obj, getter, info): 0 when info is given and its kind (int16 at info+4) is not 4. With
// getter -1 (as a whole register): returns obj+8 as cached. Otherwise r = 0x1FB278(getter(), word obj+0xC, word
// obj+0x28); a non-zero r is cached in obj+8. Returns r.
#include "ps2x_decomp.h"
namespace fn_001f9518 {
PS2X_DECOMP(0x1F9518, ResolveCached, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), info = arg(ctx, 2);
    const uint64_t getter = reg64(ctx, 5);
    if (info != 0)
    {
        const int16_t kind = static_cast<int16_t>(ld16(rdram, info + 4u));
        setReg(ctx, 3, static_cast<uint32_t>(static_cast<int32_t>(kind)));
        if (kind != 4)
        {
            ret(ctx, 0);
            return;
        }
    }
    if (getter == ~0ull)
    {
        ret(ctx, ld32(rdram, obj + 8u));
        return;
    }
    const uint32_t value = call(rdram, ctx, runtime, static_cast<uint32_t>(getter));
    const uint32_t result = call(rdram, ctx, runtime, 0x1FB278u, {value, ld32(rdram, obj + 0xCu), ld32(rdram, obj + 0x28u)});
    if (result != 0)
        st32(rdram, obj + 8u, result);
    retVoid(ctx);
}
} // namespace fn_001f9518

// ===== 0x1F9588 NewNode_1F9518 (was 001f9588_NewNode_1F9518.cpp) =====
// 0x1F9588 NewNode_1F9518(a, b, c): p = 0x1F94D0(0x30) (allocates); p {+0 0x1F9518 (handler), +4 u16 4, +6 u16 1,
// +8 a, +0xC b, +0x10 c, +0x14 0, +0x20 0 (64-bit), +0x28 a}; then p is pushed on the list at *0x1F8510() (p+0x18 =
// old head). Returns the list holder.
#include "ps2x_decomp.h"
namespace fn_001f9588 {
PS2X_DECOMP(0x1F9588, NewNode_1F9518, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x1F94D0u, {0x30u});
    const uint32_t p = reg(ctx, 2);
    g.st32(p + 0xCu, b);
    g.st32(p + 0x10u, c);
    g.st32(p + 0x28u, a);
    g.st32(p + 8u, a);
    g.st64(p + 0x20u, 0);
    g.st32(p + 0x14u, 0);
    g.st32(p, 0x1F9518u);
    g.st16(p + 4u, 4);
    g.st16(p + 6u, 1);
    setReg(ctx, 4, 4);
    call(rdram, ctx, runtime, 0x1F8510u);
    const uint32_t holder = reg(ctx, 2);
    g.st32(p + 0x18u, g.ld32(holder));
    g.st32(holder, p);
    retVoid(ctx);
}
} // namespace fn_001f9588

// ===== 0x1F9618 EndCatch_1F9618 (was 001f9618_EndCatch_1F9618.cpp) =====
// 0x1F9618 EndCatch_1F9618(exc): C++ __cxa_end_catch-style release of a caught exception header. Counts down its
// 64-bit handler count (+0x20); when that reaches 0, and unless exc is the most recently caught one (the first in
// the globals' caught list, 0x1F8510() +0) with its rethrown flag (+0x14) clear, takes exc off the caught list
// (linked by +0x18; not finding it calls 0x1F93F0 std::terminate, which never comes back), runs its destructor
// (+0x10, when set) on the object (+8) with 2, then 0x1FB740(type, +0xC): when that gives 0, frees +0x28 with
// 0x1F94F8; finally frees exc with 0x1F94F8. 0x20-byte frame: s0 +0, ra +0x10.
#include "ps2x_decomp.h"
namespace fn_001f9618 {
PS2X_DECOMP(0x1F9618, EndCatch_1F9618, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    g.st64(sp + 0x0u, reg64(ctx, 16));
    g.st64(sp + 0x10u, reg64(ctx, 31));
    const uint32_t exc = arg(ctx, 0);
    setReg64(ctx, 16, reg64(ctx, 4));
    const uint32_t globals = call(rdram, ctx, runtime, 0x1F8510u);
    setReg64(ctx, 4, reg64(ctx, 2));
    const uint64_t count = g.ld64(exc + 0x20u) - 1u;
    setReg64(ctx, 3, count);
    g.st64(exc + 0x20u, count);
    const auto done = [&]() {
        setReg64(ctx, 31, g.ld64(sp + 0x10u));
        setReg64(ctx, 16, g.ld64(sp + 0x0u));
        retVoid(ctx);
    };
    if (count != 0)
        return done();
    uint32_t node = g.ld32(globals);
    setReg(ctx, 3, node);
    if (node == exc)
    {
        const uint32_t rethrown = g.ld32(exc + 0x14u);
        setReg(ctx, 2, rethrown);
        if (rethrown == 0)
            return done();
    }
    // find the link that points at exc: the globals' head (+0) or a caught header's next (+0x18)
    uint32_t link = globals;
    bool found = false;
    if (node != 0)
    {
        if (node == exc)
            found = true;
        else
        {
            uint32_t next = g.ld32(node + 0x18u);
            for (;;)
            {
                setReg(ctx, 2, next);
                link = node + 0x18u;
                setReg(ctx, 4, link);
                if (next == 0)
                    break;
                node = g.ld32(link);
                setReg(ctx, 3, node);
                if (next == exc)
                {
                    found = node != 0;
                    break;
                }
                next = g.ld32(node + 0x18u);
            }
        }
    }
    uint32_t after;
    if (found)
        after = g.ld32(exc + 0x18u);
    else
    {
        after = call(rdram, ctx, runtime, 0x1F93F0u); // std::terminate: never comes back
        link = arg(ctx, 0);
    }
    setReg(ctx, 2, after);
    const uint32_t dtor = g.ld32(exc + 0x10u);
    setReg(ctx, 3, dtor);
    g.st32(link, after); // unlink
    if (dtor != 0)
    {
        setReg(ctx, 5, 2u);
        setReg(ctx, 4, g.ld32(exc + 8u));
        call(rdram, ctx, runtime, dtor);
    }
    setReg(ctx, 4, g.ld32(exc + 0xCu));
    if (call(rdram, ctx, runtime, 0x1FB740u) == 0)
    {
        setReg(ctx, 4, g.ld32(exc + 0x28u));
        call(rdram, ctx, runtime, 0x1F94F8u);
    }
    setReg64(ctx, 4, reg64(ctx, 16));
    call(rdram, ctx, runtime, 0x1F94F8u);
    done();
}
} // namespace fn_001f9618

// ===== 0x1F96E0 ClearHandlerFlag_1F96E0 (was 001f96e0_ClearHandlerFlag_1F96E0.cpp) =====
// 0x1F96E0 ClearHandlerFlag_1F96E0(): the C++ exception globals' current exception (the word at 0x1F8510()):
// when there is none, calls 0x1F93F0 (std::terminate, never comes back); then clears its +0x14 word.
// Terminate never comes back in the game (if it did, the game would spin at 0x1F9704, since ra is reloaded before
// that jal), so the store after it is never reached that way; the kit never gives an empty slot. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"
namespace fn_001f96e0 {
PS2X_DECOMP(0x1F96E0, ClearHandlerFlag_1F96E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    const uint32_t globals = call(rdram, ctx, runtime, 0x1F8510u);
    uint32_t exc = g.ld32(globals);
    setReg(ctx, 2, exc);
    setReg64(ctx, 31, g.ld64(sp));
    if (exc == 0)
    {
        exc = call(rdram, ctx, runtime, 0x1F93F0u); // std::terminate
    }
    g.st32(exc + 0x14u, 0u);
    retVoid(ctx);
}
} // namespace fn_001f96e0

// ===== 0x1F9710 CheckEhSpec_1F9710 (was 001f9710_CheckEhSpec_1F9710.cpp) =====
// 0x1F9710 CheckEhSpec_1F9710(count, typeList): the exception-specification check (__check_eh_spec). Takes the current
// exception record (*0x1F8510()). If any of the count types at typeList matches it (0x1FB278(type, rec+0xC, rec+8)), it
// clears the handler flag (0x1F96E0) and rethrows (0x1F8FC8). Otherwise it calls unexpected (0x1F9438) and throws; if
// the record changed (0x1F9498) the new one is checked the same way. Last it checks the list against bad_exception's type
// (0x1F9A70); a match throws a new bad_exception (vtable 0x6A2CE0, pushed with 0x1F9588(exc, type, 0x1F9A28)), and no
// match calls terminate (0x1F93F0).
// Copied exactly, quirks included: in the first two loops a matching entry does not count down, so only a throw that
// never returns ends them; after a bad_exception throw the loop carries on with s0 = the exception pointer.
// The landing pads at 0x1F98A4 (0x1F9618(s4), then 0x1F8FC8) and 0x1F98B4 (back to 0x1F9788) are only reached by the
// unwinder setting pc, so they are not part of this C.
// 0x80-byte frame: +0 the vtable word, s0 +0x10, s1 +0x20, s2 +0x30, s3 +0x40, s4 +0x50, s5 +0x60, ra +0x70.
// Tested in the kit in jump-out mode (JUMPOUT=1, decomp-0900/JUMPOUT.md) (also with JUMPOUT_NORET="-0x1F9438 -0x1F8FC8" to reach the later loops): 4,000 cases match up to the point
// where it jumps out or calls something that never returns, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"
namespace fn_001f9710 {
PS2X_DECOMP(0x1F9710, CheckEhSpec_1F9710, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp = reg(ctx, 29) - 0x80u; // no Frame: never popped
    setReg(ctx, 29, sp);
    g.st64(sp + 0x60u, reg64(ctx, 21));
    g.st64(sp + 0x40u, reg64(ctx, 19));
    const uint32_t list = reg(ctx, 5);
    const int32_t count = (int32_t)reg(ctx, 4);
    setReg(ctx, 21, list);
    g.st64(sp + 0x30u, reg64(ctx, 18));
    setReg(ctx, 19, (uint32_t)count);
    g.st64(sp + 0x70u, reg64(ctx, 31));
    g.st64(sp + 0x50u, reg64(ctx, 20));
    g.st64(sp + 0x20u, reg64(ctx, 17));
    g.st64(sp + 0x10u, reg64(ctx, 16));

    uint32_t rec = g.ld32(call(rdram, ctx, runtime, 0x1F8510u));
    setReg(ctx, 18, rec);

    // Loop A: does the exception match an allowed type?
    if (count > 0)
    {
        uint32_t entry = list;
        uint32_t left = (uint32_t)count;
        do
        {
            setReg(ctx, 17, entry);
            setReg(ctx, 16, left);
            const uint32_t hit = call(rdram, ctx, runtime, 0x1FB278u,
                                      {g.ld32(entry), g.ld32(rec + 0xCu), g.ld32(rec + 8u)});
            if (hit == 0u)
                left--;
            else
            {
                call(rdram, ctx, runtime, 0x1F96E0u);
                call(rdram, ctx, runtime, 0x1F8FC8u); // rethrow: never comes back
            }
            entry += 4u;
        } while (left != 0u);
        setReg(ctx, 17, entry);
        setReg(ctx, 16, left);
    }

    call(rdram, ctx, runtime, 0x1F9438u); // unexpected
    call(rdram, ctx, runtime, 0x1F8FC8u);
    const uint32_t now = call(rdram, ctx, runtime, 0x1F9498u);
    setReg(ctx, 20, now);
    if (rec != now)
    {
        rec = now;
        setReg(ctx, 18, rec);
        // Loop B: the same check on the new record.
        if (count > 0)
        {
            uint32_t entry = list;
            uint32_t left = (uint32_t)count;
            do
            {
                setReg(ctx, 17, entry);
                setReg(ctx, 16, left);
                const uint32_t hit = call(rdram, ctx, runtime, 0x1FB278u,
                                          {g.ld32(entry), g.ld32(now + 0xCu), g.ld32(now + 8u)});
                if (hit == 0u)
                    left--;
                else
                {
                    call(rdram, ctx, runtime, 0x1F96E0u);
                    call(rdram, ctx, runtime, 0x1F8FC8u);
                }
                entry += 4u;
            } while (left != 0u);
        }
    }

    // Loop C: is bad_exception allowed?
    uint32_t badType = call(rdram, ctx, runtime, 0x1F9A70u);
    uint32_t i = 0u; // s0
    uint32_t s2 = rec;
    setReg(ctx, 16, i);
    setReg(ctx, 17, badType);
    if (count <= 0)
        goto noMatch;

loopC:
    {
        const uint32_t hit = call(rdram, ctx, runtime, 0x1FB278u,
                                  {g.ld32(list + (i << 2)), badType, g.ld32(s2 + 8u)});
        if (hit == 0u)
            goto next;
        s2 = 0x6A0000u;
        badType = 0x6A2CE0u;
        setReg(ctx, 18, s2);
        setReg(ctx, 17, badType);
        g.st32(sp, badType);
        i = call(rdram, ctx, runtime, 0x1F94D0u, {4u}); // allocate the bad_exception
        setReg(ctx, 16, i);
        g.st32(i, badType);
        goto pushAndThrow;
    }

throwAgain:
    call(rdram, ctx, runtime, 0x1F8FC8u);
pushAndThrow:
    {
        g.st32(sp, s2 + 0x2CF8u);
        const uint32_t vtable = g.ld32(i);
        setReg(ctx, 3, vtable);
        const uint32_t type = call(rdram, ctx, runtime, g.ld32(vtable + 4u));
        call(rdram, ctx, runtime, 0x1F9588u, {i, type, 0x1F9A28u}); // push the exception
        call(rdram, ctx, runtime, 0x1F8FC8u);                        // throw: never comes back
    }
next:
    i++;
    setReg(ctx, 16, i);
    setReg(ctx, 2, i << 2); // the branch's delay slot (sll v0, s0, 2) runs either way
    if ((int32_t)i < count)
        goto loopC;

noMatch:
    call(rdram, ctx, runtime, 0x1F93F0u); // terminate
    call(rdram, ctx, runtime, 0x1F8FC8u);
    g.st32(sp, s2 + 0x2CF8u);
    goto throwAgain;
}
} // namespace fn_001f9710

// ===== 0x1F98C8 ThrowNew6A2EB0_1F98C8 (was 001f98c8_ThrowNew6A2EB0_1F98C8.cpp) =====
// 0x1F98C8 ThrowNew6A2EB0_1F98C8(): throws a new exception object (vtable 0x6A2EB0): allocates the 4-byte exception (0x1F94D0), sets its vtable word to
// 0x6A2EB0, gets its type with the virtual call at vtable+4, pushes it (0x1F9588(exc, type, 0x1FB138)) and throws
// (0x1F8FC8), which never comes back. The code after the throw (another 0x1F8FC8, then the push again) is mirrored as
// the game lays it out, as an endless loop that only a returning throw would ever run.
// 0x50-byte frame: the type's vtable word +0, s0 +0x10, s1 +0x20, s2 +0x30, ra +0x40.
// Tested in the kit in jump-out mode (JUMPOUT=1, decomp-0900/JUMPOUT.md): 4,000 cases match up to the point
// where it jumps out or calls something that never returns, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"
namespace fn_001f98c8 {
PS2X_DECOMP(0x1F98C8, ThrowNew6A2EB0_1F98C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp = reg(ctx, 29) - 0x50u; // no Frame: never popped
    setReg(ctx, 29, sp);
    g.st64(sp + 0x20u, reg64(ctx, 17));
    g.st64(sp + 0x30u, reg64(ctx, 18));
    g.st64(sp + 0x40u, reg64(ctx, 31));
    g.st64(sp + 0x10u, reg64(ctx, 16));
    setReg(ctx, 17, 0x6A2EB0u);
    setReg(ctx, 18, 0x6A0000u);
    g.st32(sp, 0x6A2EB0u);
    const uint32_t exc = call(rdram, ctx, runtime, 0x1F94D0u, {4u}); // allocate the exception
    setReg(ctx, 16, exc);
    g.st32(exc, 0x6A2EB0u);
    for (;;)
    {
        g.st32(sp, 0x6A2CF8u);
        setReg(ctx, 2, 0x6A2CF8u);
        const uint32_t vtable = g.ld32(exc);
        setReg(ctx, 3, vtable);
        const uint32_t type = call(rdram, ctx, runtime, g.ld32(vtable + 4u));
        call(rdram, ctx, runtime, 0x1F9588u, {exc, type, 0x1FB138u}); // push the exception
        call(rdram, ctx, runtime, 0x1F8FC8u); // throw: never comes back
        g.st32(sp, 0x6A2CF8u);
        setReg(ctx, 2, 0x6A2CF8u);
        call(rdram, ctx, runtime, 0x1F8FC8u);
    }
}
} // namespace fn_001f98c8

// ===== 0x1F9948 ThrowNew6A2E98_1F9948 (was 001f9948_ThrowNew6A2E98_1F9948.cpp) =====
// 0x1F9948 ThrowNew6A2E98_1F9948(): throws a new exception object (vtable 0x6A2E98): allocates the 4-byte exception (0x1F94D0), sets its vtable word to
// 0x6A2E98, gets its type with the virtual call at vtable+4, pushes it (0x1F9588(exc, type, 0x1FB0A0)) and throws
// (0x1F8FC8), which never comes back. The code after the throw (another 0x1F8FC8, then the push again) is mirrored as
// the game lays it out, as an endless loop that only a returning throw would ever run.
// 0x50-byte frame: the type's vtable word +0, s0 +0x10, s1 +0x20, s2 +0x30, ra +0x40.
// Tested in the kit in jump-out mode (JUMPOUT=1, decomp-0900/JUMPOUT.md): 4,000 cases match up to the point
// where it jumps out or calls something that never returns, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"
namespace fn_001f9948 {
PS2X_DECOMP(0x1F9948, ThrowNew6A2E98_1F9948, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp = reg(ctx, 29) - 0x50u; // no Frame: never popped
    setReg(ctx, 29, sp);
    g.st64(sp + 0x20u, reg64(ctx, 17));
    g.st64(sp + 0x30u, reg64(ctx, 18));
    g.st64(sp + 0x40u, reg64(ctx, 31));
    g.st64(sp + 0x10u, reg64(ctx, 16));
    setReg(ctx, 17, 0x6A2E98u);
    setReg(ctx, 18, 0x6A0000u);
    g.st32(sp, 0x6A2E98u);
    const uint32_t exc = call(rdram, ctx, runtime, 0x1F94D0u, {4u}); // allocate the exception
    setReg(ctx, 16, exc);
    g.st32(exc, 0x6A2E98u);
    for (;;)
    {
        g.st32(sp, 0x6A2CF8u);
        setReg(ctx, 2, 0x6A2CF8u);
        const uint32_t vtable = g.ld32(exc);
        setReg(ctx, 3, vtable);
        const uint32_t type = call(rdram, ctx, runtime, g.ld32(vtable + 4u));
        call(rdram, ctx, runtime, 0x1F9588u, {exc, type, 0x1FB0A0u}); // push the exception
        call(rdram, ctx, runtime, 0x1F8FC8u); // throw: never comes back
        g.st32(sp, 0x6A2CF8u);
        setReg(ctx, 2, 0x6A2CF8u);
        call(rdram, ctx, runtime, 0x1F8FC8u);
    }
}
} // namespace fn_001f9948

// ===== 0x1F99C8 UncaughtException_1F99C8 (was 001f99c8_UncaughtException_1F99C8.cpp) =====
// 0x1F99C8 UncaughtException_1F99C8(): std::uncaught_exception: 1 when there is a current exception
// (0x1F8510()+0) whose caught flag (+0x14) is 0, else 0. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"
namespace fn_001f99c8 {
PS2X_DECOMP(0x1F99C8, UncaughtException_1F99C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    const uint32_t exc = g.ld32(call(rdram, ctx, runtime, 0x1F8510u));
    setReg(ctx, 2, exc);
    uint32_t result = 0;
    if (exc != 0)
    {
        const uint32_t caught = g.ld32(exc + 0x14u);
        setReg(ctx, 2, caught);
        result = caught == 0 ? 1u : 0u;
    }
    setReg(ctx, 3, result);
    setReg64(ctx, 31, g.ld64(sp));
    ret(ctx, result);
}
} // namespace fn_001f99c8

// ===== 0x1F9A00 CallSlot4AndLoad (was 001f9a00_CallSlot4AndLoad.cpp) =====
// 0x1F9A00 CallSlot4AndLoad(obj): the word at what obj's virtual function at vtable+4 returns (obj passed on).
#include "ps2x_decomp.h"
namespace fn_001f9a00 {
PS2X_DECOMP(0x1F9A00, CallSlot4AndLoad, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t vtable = ld32(rdram, arg(ctx, 0));
    const uint32_t fn = ld32(rdram, vtable + 4u);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, fn);
    const uint32_t p = call(rdram, ctx, runtime, fn);
    ret(ctx, ld32(rdram, p));
}
} // namespace fn_001f9a00

// ===== 0x1F9A28 Dtor_1F9A28 (was 001f9a28_Dtor_1F9A28.cpp) =====
// 0x1F9A28 Dtor_1F9A28(obj, flags): destructor: the vtable (word at obj) goes back to the base one, 0x6A2CF8; obj is
// freed (operator delete, 0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"
namespace fn_001f9a28 {
PS2X_DECOMP(0x1F9A28, Dtor_1F9A28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 0), 0x6A2CF8u);
    setReg(ctx, 2, 0x6A2CF8u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_001f9a28

// ===== 0x1F9A58 SetVtable_6A2CE0 (was 001f9a58_SetVtable_6A2CE0.cpp) =====
// 0x1F9A58 SetVtable_6A2CE0(obj): constructor body: the vtable (word at obj) = 0x6A2CE0; returns obj.
#include "ps2x_decomp.h"
namespace fn_001f9a58 {
PS2X_DECOMP(0x1F9A58, SetVtable_6A2CE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    st32(rdram, obj, 0x6A2CE0u);
    setReg(ctx, 3, 0x6A2CE0u);
    ret(ctx, obj);
}
} // namespace fn_001f9a58

// ===== 0x1F9A70 TypeInfoOf_bad_exception (was 001f9a70_TypeInfoOf_bad_exception.cpp) =====
// 0x1F9A70 TypeInfoOf_bad_exception(): the type_info of class bad_exception (gcc 2 __tf function): the first call (word at 0x735490
// still 0) makes sure the base class's one exists (0x1F9B08, exception) and builds 0x735490 with 0x1FAC18(node, name
// 0x6A2D10, base info 0x6B4148). Returns 0x735490.
#include "ps2x_decomp.h"
namespace fn_001f9a70 {
PS2X_DECOMP(0x1F9A70, TypeInfoOf_bad_exception, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t info = 0x735490u;
    setReg(ctx, 3, 0x730000u);
    if (ld32(rdram, info) == 0)
    {
        call(rdram, ctx, runtime, 0x1F9B08u);
        call(rdram, ctx, runtime, 0x1FAC18u, {info, 0x6A2D10u, 0x6B4148u});
    }
    ret(ctx, info);
}
} // namespace fn_001f9a70

// ===== 0x1F9AC0 Dtor_1F9AC0 (was 001f9ac0_Dtor_1F9AC0.cpp) =====
// 0x1F9AC0 Dtor_1F9AC0(obj, flags): destructor: the vtable (word at obj) goes back to the base one, 0x6A2CF8; obj is
// freed (operator delete, 0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"
namespace fn_001f9ac0 {
PS2X_DECOMP(0x1F9AC0, Dtor_1F9AC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 0), 0x6A2CF8u);
    setReg(ctx, 2, 0x6A2CF8u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_001f9ac0

// ===== 0x1F9AF0 SetVtable_6A2CF8 (was 001f9af0_SetVtable_6A2CF8.cpp) =====
// 0x1F9AF0 SetVtable_6A2CF8(obj): constructor body: the vtable (word at obj) = 0x6A2CF8; returns obj.
#include "ps2x_decomp.h"
namespace fn_001f9af0 {
PS2X_DECOMP(0x1F9AF0, SetVtable_6A2CF8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    st32(rdram, obj, 0x6A2CF8u);
    setReg(ctx, 3, 0x6A2CF8u);
    ret(ctx, obj);
}
} // namespace fn_001f9af0

// ===== 0x1F9B08 GetOrInit_6B4148 (was 001f9b08_GetOrInit_6B4148.cpp) =====
// 0x1F9B08 GetOrInit_6B4148(): the object at 0x6B4148; the first time (its first word is 0) it is set up with
// 0x1FAC38(obj, 0x6A2D20). Returns the object.
#include "ps2x_decomp.h"
namespace fn_001f9b08 {
PS2X_DECOMP(0x1F9B08, GetOrInit_6B4148, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kObj = 0x6B4148u;
    if (g.ld32(kObj) == 0)
        call(rdram, ctx, runtime, 0x1FAC38u, {kObj, 0x6A2D20u});
    ret(ctx, kObj);
}
} // namespace fn_001f9b08

// ===== 0x1F9B48 ReadVarint (was 001f9b48_ReadVarint.cpp) =====
// 0x1F9B48 ReadVarint(p, out): reads a number stored 7 bits per byte, low bits first, bit 0x80 = more follow; *out =
// it; returns the address after it.
#include "ps2x_decomp.h"
namespace fn_001f9b48 {
PS2X_DECOMP(0x1F9B48, ReadVarint, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t p = arg(ctx, 0);
    uint8_t b = g.ld8(p++);
    uint32_t value = b & 0x7Fu, shift = 0;
    while (b & 0x80u)
    {
        b = g.ld8(p++);
        shift += 7;
        value |= (b & 0x7Fu) << (shift & 31); // the EE shifts by the low 5 bits
    }
    g.st32(arg(ctx, 1), value);
    ret(ctx, p);
}
} // namespace fn_001f9b48

// ===== 0x1F9B90 ReadSVarint (was 001f9b90_ReadSVarint.cpp) =====
// 0x1F9B90 ReadSVarint(p, out): reads a signed LEB128 number at p (7 bits a byte, low first, bit 0x80 = more; sign
// from bit 0x40 of the last byte when fewer than 32 bits were read) into *out; returns p after it. Shifts use the
// low 5 bits of the count, as the EE's sllv.
#include "ps2x_decomp.h"
namespace fn_001f9b90 {
PS2X_DECOMP(0x1F9B90, ReadSVarint, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t p = arg(ctx, 0);
    uint32_t shift = 0, v = 0, b;
    do
    {
        b = g.ld8(p++);
        v |= (b & 0x7Fu) << (shift & 31u);
        shift += 7;
    } while (b & 0x80u);
    if (shift < 32 && (b & 0x40u))
        v |= 0xFFFFFFFFu << (shift & 31u);
    g.st32(arg(ctx, 1), v);
    ret(ctx, p);
}
} // namespace fn_001f9b90

// ===== 0x1F9BE0 MergeByKey (was 001f9be0_MergeByKey.cpp) =====
// 0x1F9BE0 MergeByKey(dst, src): merges the sorted pointer array src = {array +0, count +4} into the sorted array dst
// (same layout, room assumed), by the items' +8 key (ascending, signed difference), working from the back; dst's
// count becomes the sum (returned). An empty src leaves everything (v0 too) as it was.
#include "ps2x_decomp.h"
namespace fn_001f9be0 {
PS2X_DECOMP(0x1F9BE0, MergeByKey, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t n2 = g.ld32(src + 4);
    if (n2 == 0)
        return retVoid(ctx);
    const uint32_t n1 = g.ld32(dst + 4), a = g.ld32(dst), b = g.ld32(src);
    auto after = [&](uint32_t item, uint32_t key) // item's key is after key
    { return static_cast<int32_t>(g.ld32(item + 8) - key) > 0; };
    uint32_t i = n1, j = n2;
    do
    {
        --j;
        const uint32_t item = g.ld32(b + j * 4);
        if (i != 0 && after(g.ld32(a + (i - 1) * 4), g.ld32(item + 8)))
        {
            const uint32_t key = g.ld32(item + 8);
            do
            {
                g.st32(a + (i + j) * 4, g.ld32(a + (i - 1) * 4));
                --i;
            } while (i != 0 && after(g.ld32(a + (i - 1) * 4), key));
        }
        g.st32(a + (i + j) * 4, item);
    } while (j != 0);
    g.st32(dst + 4, n1 + n2);
    ret(ctx, n1 + n2);
}
} // namespace fn_001f9be0

// ===== 0x1F9CE0 EndFdeSort (was 001f9ce0_EndFdeSort.cpp) =====
// 0x1F9CE0 EndFdeSort(accu, count): libgcc's end_fde_sort (frame.c, the GCC 2.9x unwinder). accu is two fde vectors,
// linear {array +0, count +4} and erratic {array +8, count +0xC}; an fde's pc_begin is at +8. The linear count must
// be count, else abort 0x314EA8. fde_split 0x1FA958 moves the out-of-order fdes to erratic (the two counts must add
// up to the old one, else abort); erratic is heap-sorted here (inlined frame_heapsort: every index from the end
// down is sifted, not just the upper half), merged back by fde_merge 0x1F9BE0 and freed (0x315218). Returns the
// linear array. The order test is the signed difference of the pc_begins.
// When the second abort comes back (it never does in the game), the count used is t5 as the callee left it: the
// load of the erratic count is in a likely branch's delay slot.
#include "ps2x_decomp.h"
namespace fn_001f9ce0 {
PS2X_DECOMP(0x1F9CE0, EndFdeSort, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t accu = arg(ctx, 0), count = arg(ctx, 1);
    const uint32_t erratic = accu + 8u;
    const uint32_t oldCount = g.ld32(accu + 4u);
    if (oldCount != count)
        call(rdram, ctx, runtime, 0x314EA8u, {}); // abort
    call(rdram, ctx, runtime, 0x1FA958u, {accu, erratic}); // fde_split
    uint32_t n;
    if (g.ld32(accu + 4u) + g.ld32(accu + 0xCu) == oldCount)
        n = g.ld32(erratic + 4u);
    else
    {
        call(rdram, ctx, runtime, 0x314EA8u, {}); // abort
        n = reg(ctx, 13);
    }
    const uint32_t a = g.ld32(erratic);
    auto slot = [&](uint32_t i) { return a + i * 4u; };
    auto later = [&](uint32_t x, uint32_t y) { // fde x starts after fde y
        return static_cast<int32_t>(g.ld32(x + 8u) - g.ld32(y + 8u)) > 0;
    };
    auto swap = [&](uint32_t i, uint32_t j) {
        const uint32_t x = g.ld32(slot(i)), y = g.ld32(slot(j));
        g.st32(slot(i), y);
        g.st32(slot(j), x);
    };
    // frame_downheap: sift a[i] down the heap a[0..hi)
    auto downheap = [&](uint32_t i, uint32_t hi) {
        for (uint32_t j = 2u * i + 1u; j < hi; j = 2u * i + 1u)
        {
            const uint32_t left = g.ld32(slot(j));
            if (j + 1u < hi && later(g.ld32(slot(j + 1u)), left) && later(g.ld32(slot(j + 1u)), g.ld32(slot(i))))
            {
                swap(i, j + 1u);
                i = j + 1u;
                continue;
            }
            if (!later(left, g.ld32(slot(i))))
                break;
            swap(i, j);
            i = j;
        }
    };
    if (n != 0)
    {
        for (uint32_t m = n - 1u;; --m)
        {
            downheap(m, n);
            if (m == 0)
                break;
        }
        for (uint32_t hi = n - 1u; hi > 0; --hi)
        {
            swap(0, hi);
            downheap(0, hi);
        }
    }
    call(rdram, ctx, runtime, 0x1F9BE0u, {accu, erratic}); // fde_merge
    call(rdram, ctx, runtime, 0x315218u, {g.ld32(erratic)}); // free
    ret(ctx, g.ld32(accu));
}
} // namespace fn_001f9ce0

// ===== 0x1F9F48 CountUsedRecords (was 001f9f48_CountUsedRecords.cpp) =====
// 0x1F9F48 CountUsedRecords(p): records {size, a, b, ...} one after another (next = p + size + 4) until a size of 0;
// counts those with both a and b non-zero.
#include "ps2x_decomp.h"
namespace fn_001f9f48 {
PS2X_DECOMP(0x1F9F48, CountUsedRecords, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t p = arg(ctx, 0);
    uint32_t size = g.ld32(p);
    uint32_t n = 0;
    if (size == 0)
        return ret(ctx, 0);
    do
    {
        if (g.ld32(p + 4u) != 0 && g.ld32(p + 8u) != 0)
            ++n;
        p = p + size + 4u;
        size = g.ld32(p);
    } while (size != 0);
    ret(ctx, n);
}
} // namespace fn_001f9f48

// ===== 0x1F9F90 CollectSpans (was 001f9f90_CollectSpans.cpp) =====
// 0x1F9F90 CollectSpans(node, list, lo, hi): walks a packed list of records (record size at +0, a 0 size ends it;
// the next record starts 4 bytes after this one's size), adding every record with +4 and +8 set to list (array
// list->+0, count +4) and widening [*lo, *hi) to cover {start +8, length +0xC}.
#include "ps2x_decomp.h"
namespace fn_001f9f90 {
PS2X_DECOMP(0x1F9F90, CollectSpans, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 1), lop = arg(ctx, 2), hip = arg(ctx, 3);
    uint32_t node = arg(ctx, 0);
    const bool any = g.ld32(node) != 0;
    uint32_t lo = g.ld32(lop), hi = g.ld32(hip), v0 = 0;
    if (any)
        do
        {
            if (g.ld32(node + 4) != 0 && g.ld32(node + 8) != 0)
            {
                const uint32_t count = g.ld32(list + 4), array = g.ld32(list);
                g.st32(array + count * 4, node);
                g.st32(list + 4, count + 1);
                const uint32_t start = g.ld32(node + 8), end = start + g.ld32(node + 0xC);
                if (start < lo)
                    lo = start;
                if (hi < end)
                    hi = end;
            }
            v0 = node + g.ld32(node);
            node = v0 + 4;
        } while (g.ld32(node) != 0);
    g.st32(lop, lo);
    g.st32(hip, hi);
    ret(ctx, v0); // what the original leaves in v0
}
} // namespace fn_001f9f90

// ===== 0x1FA018 InitObject (was 001fa018_InitObject.cpp) =====
// 0x1FA018 InitObject(ob): libgcc's init_object (frame.c, GCC 2.9x): sorts a registered object's fdes. ob: pc_begin
// +0, pc_end +4, fde_begin +8, fde_array +0xC (before this: 0, or a 0-ended list of fde chains), count +0x10.
// Counts the fdes (count_fdes 0x1F9F48 over every chain), takes the two sort arrays (malloc 0x3151C8, count * 4
// each, not checked), adds every fde (add_fdes 0x1F9F90, which also widens pc_begin/pc_end, started at -1 and 0),
// then end_fde_sort 0x1F9CE0 gives the sorted array, stored at +0xC with the pc range.
#include "ps2x_decomp.h"
namespace fn_001fa018 {
PS2X_DECOMP(0x1FA018, InitObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80); // the fde_accumulator at +0 (linear +0/+4, erratic +8/+0xC), pc_begin +0x10, pc_end +0x14
    const uint32_t ob = arg(ctx, 0);
    const uint32_t accu = frame.at(0), pcBegin = frame.at(0x10), pcEnd = frame.at(0x14);
    const uint32_t chains = g.ld32(ob + 0xCu);
    uint32_t count = 0;
    if (chains == 0)
        count = call(rdram, ctx, runtime, 0x1F9F48u, {g.ld32(ob + 8u)});
    else
        for (uint32_t at = chains; g.ld32(at) != 0; at += 4)
            count += call(rdram, ctx, runtime, 0x1F9F48u, {g.ld32(at)});
    g.st32(ob + 0x10u, count);
    g.st32(accu, call(rdram, ctx, runtime, 0x3151C8u, {count << 2}));      // linear.array
    g.st32(accu + 8u, call(rdram, ctx, runtime, 0x3151C8u, {count << 2})); // erratic.array
    g.st32(pcBegin, 0xFFFFFFFFu);
    g.st32(accu + 4u, 0);
    g.st32(accu + 0xCu, 0);
    g.st32(pcEnd, 0);
    const uint32_t chains2 = g.ld32(ob + 0xCu);
    if (chains2 == 0)
        call(rdram, ctx, runtime, 0x1F9F90u, {g.ld32(ob + 8u), accu, pcBegin, pcEnd});
    else
        for (uint32_t at = chains2; g.ld32(at) != 0; at += 4)
            call(rdram, ctx, runtime, 0x1F9F90u, {g.ld32(at), accu, pcBegin, pcEnd});
    const uint32_t sorted = call(rdram, ctx, runtime, 0x1F9CE0u, {accu, count});
    g.st32(ob + 0xCu, sorted);
    g.st32(ob + 4u, g.ld32(pcEnd));
    g.st32(ob, g.ld32(pcBegin));
    ret(ctx, sorted);
}
} // namespace fn_001fa018

// ===== 0x1FA158 FindFde (was 001fa158_FindFde.cpp) =====
// 0x1FA158 FindFde(pc): gcc 2.9x frame.c find_fde: walks the registered objects from 0x701A50 {+0 pc_begin, +4
// pc_end, +0xC fde_array, +0x10 count, +0x14 next} (an object not set up yet, pc_begin 0, goes through 0x1FA018
// frame_init first) to the one whose range holds pc, then binary-searches its sorted FDEs (+8 pc_begin, +0xC
// pc_range) for the one covering pc. Returns that FDE or 0.
#include "ps2x_decomp.h"
namespace fn_001fa158 {
PS2X_DECOMP(0x1FA158, FindFde, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pc = arg(ctx, 0);
    uint32_t object = g.ld32(0x701A50u);
    for (; object != 0; object = g.ld32(object + 0x14u))
    {
        if (g.ld32(object) == 0)
            call(rdram, ctx, runtime, 0x1FA018u, {object});
        if (pc < g.ld32(object))
            continue;
        if (pc < g.ld32(object + 0x4u))
            break;
    }
    if (object == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t lo = 0, hi = g.ld32(object + 0x10u);
    while (lo < hi)
    {
        const uint32_t mid = (lo + hi) >> 1;
        const uint32_t fde = g.ld32(g.ld32(object + 0xCu) + 4u * mid);
        const uint32_t begin = g.ld32(fde + 0x8u);
        if (pc < begin)
            hi = mid;
        else if (pc < begin + g.ld32(fde + 0xCu))
        {
            ret(ctx, fde);
            return;
        }
        else
            lo = mid + 1u;
    }
    ret(ctx, 0);
}
} // namespace fn_001fa158

// ===== 0x1FA240 ReadCieAugmentation_1FA240 (was 001fa240_ReadCieAugmentation_1FA240.cpp) =====
// 0x1FA240 ReadCieAugmentation(fde, info): reads the start of an exception-frame CIE for the unwinder. The CIE is at
// fde - fde[1]; its augmentation string at +0xD goes in info[0]. Strings other than 0x6A2D30 and 0x6A2D38 that do not
// start with 'z' are not understood: 0. Otherwise after the string comes, for 0x6A2D38 only, a 4-byte word
// (info[1], else 0), then the code alignment (ReadVarint, info[2]), the data alignment (ReadSVarint, info[3]) and
// the return-address column byte (info[4]); a 'z' string then has an augmentation length (ReadVarint) to skip.
// Returns where the CIE's data goes on.
#include "ps2x_decomp.h"
namespace fn_001fa240 {
PS2X_DECOMP(0x1FA240, ReadCieAugmentation, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fde = arg(ctx, 0), info = arg(ctx, 1);
    constexpr uint32_t kPlain = 0x6A2D30u, kWithWord = 0x6A2D38u;
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 17));
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 18));
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 16));
    const auto strcmp = [&](uint32_t a, uint32_t b) { return call(rdram, ctx, runtime, 0x31287Cu, {a, b}); };

    const uint32_t augmentation = fde - g.ld32(fde + 4u) + 0xDu;
    g.st32(info, augmentation);
    if (strcmp(augmentation, kPlain) != 0 && strcmp(g.ld32(info), kWithWord) != 0 &&
        static_cast<int8_t>(g.ld8(g.ld32(info))) != 'z')
        return ret(ctx, 0);
    const uint32_t end = g.ld32(info) + call(rdram, ctx, runtime, 0x312AE0u, {g.ld32(info)}); // strlen
    uint32_t at = end + 1u;
    if (strcmp(g.ld32(info), kWithWord) == 0)
    {
        at = end + 5u;
        g.st32(info + 4u, g.ldu32(end + 1u));
    }
    else
        g.st32(info + 4u, 0);
    at = call(rdram, ctx, runtime, 0x1F9B48u, {at, info + 8u}); // ReadVarint
    at = call(rdram, ctx, runtime, 0x1F9B90u, {at, info + 0xCu}); // ReadSVarint
    g.st32(info + 0x10u, g.ld8(at));
    ++at;
    if (static_cast<int8_t>(g.ld8(g.ld32(info))) == 'z')
    {
        const uint32_t lengthWord = frame.at(0);
        at = call(rdram, ctx, runtime, 0x1F9B48u, {at, lengthWord}); // ReadVarint
        at += g.ld32(lengthWord);
    }
    ret(ctx, at);
}
} // namespace fn_001fa240

// ===== 0x1FA348 ExecuteCfaInsn_1FA348 (was 001fa348_ExecuteCfaInsn_1FA348.cpp) =====
// 0x1FA348 ExecuteCfaInsn(p, state, info, pc): gcc 2.95 frame.c execute_cfa_insn, one DWARF call-frame instruction
// for the exception unwinder. advance_loc / set_loc / advance_loc1-4 move *pc; offset / offset_extended mark a
// register saved at offset * data_align, restore_extended unmarks it, register saves it in another register;
// def_cfa / def_cfa_register / def_cfa_offset set the CFA, remember_state / restore_state push and pop a copy of the
// state (0x2F8 bytes, Malloc / Free), GNU_window_save marks r16-r31 saved at 4 * (r - 16), GNU_args_size sets
// args_size; nop / undefined / same_value do nothing and anything else calls abort (0x314EA8). Returns the next p.
// The state: cfa_offset +8, args_size +0x10, reg_or_offset[] +0x18 (8 bytes each), cfa_reg +0x298 (16-bit),
// saved[] +0x29C, saved_state +0x2F0; the info: code_align +8, data_align +0xC.
#include "ps2x_decomp.h"
namespace fn_001fa348 {
PS2X_DECOMP(0x1FA348, ExecuteCfaInsn, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = arg(ctx, 1), info = arg(ctx, 2), pc = arg(ctx, 3);
    const Frame frame(ctx, 0x50);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 17));
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 18));
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    const uint32_t offsetAt = frame.at(0), regAt = frame.at(4), reg2At = frame.at(8); // the locals
    constexpr uint32_t kSaved = 0x29Cu, kRegOrOffset = 0x18u;
    constexpr uint8_t kUnsaved = 0, kSavedOffset = 1, kSavedReg = 2;

    // mult rd, rs, rt: rd = lo = low word of the 32 x 32 product, hi = high word
    const auto mult = [&](uint32_t a, uint32_t b) {
        const int64_t prod = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(prod));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(prod) >> 32));
        return static_cast<uint32_t>(prod);
    };
    uint32_t p = arg(ctx, 0);
    const auto uleb = [&](uint32_t to) { // decode_uleb128 (0x1F9B48)
        call(rdram, ctx, runtime, 0x1F9B48u, {p, to});
        p = static_cast<uint32_t>(reg64(ctx, 2));
    };
    const auto ld32u = [&](uint32_t a) { // lwl / lwr: an unaligned word
        return static_cast<uint32_t>(g.ld8(a)) | static_cast<uint32_t>(g.ld8(a + 1u)) << 8 |
               static_cast<uint32_t>(g.ld8(a + 2u)) << 16 | static_cast<uint32_t>(g.ld8(a + 3u)) << 24;
    };
    const auto setOffset = [&]() { // reg_or_offset[reg] = offset * data_align, saved[reg] = REG_SAVED_OFFSET
        const uint32_t offset = mult(g.ld32(offsetAt), g.ld32(info + 0xCu));
        const uint32_t reg = g.ld32(regAt);
        g.st8(state + kSaved + reg, kSavedOffset);
        g.st32(offsetAt, offset);
        g.st64(state + kRegOrOffset + reg * 8u, sext(offset));
    };

    const uint32_t insn = g.ld8(p);
    ++p;
    if ((insn & 0x40u) != 0) // DW_CFA_advance_loc
    {
        const uint32_t delta = mult(insn & 0x3Fu, g.ld32(info + 8u));
        g.st32(pc, g.ld32(pc) + delta);
    }
    else if ((insn & 0x80u) != 0) // DW_CFA_offset
    {
        g.st32(regAt, insn & 0x3Fu);
        uleb(offsetAt);
        setOffset();
    }
    else if ((insn & 0xC0u) != 0) // DW_CFA_restore (never reached, as in the game)
    {
        g.st32(regAt, insn & 0x3Fu);
        g.st8(state + kSaved + (insn & 0x3Fu), kUnsaved);
    }
    else
        switch (insn)
        {
        case 0x00: // DW_CFA_nop
        case 0x07: // DW_CFA_undefined
        case 0x08: // DW_CFA_same_value
            break;
        case 0x01: // DW_CFA_set_loc
            g.st32(pc, ld32u(p));
            p += 4u;
            break;
        case 0x02: // DW_CFA_advance_loc1
            g.st32(pc, g.ld32(pc) + g.ld8(p));
            p += 1u;
            break;
        case 0x03: // DW_CFA_advance_loc2
            g.st32(pc, g.ld32(pc) + (static_cast<uint32_t>(g.ld8(p)) | static_cast<uint32_t>(g.ld8(p + 1u)) << 8));
            p += 2u;
            break;
        case 0x04: // DW_CFA_advance_loc4
            g.st32(pc, g.ld32(pc) + ld32u(p));
            p += 4u;
            break;
        case 0x05: // DW_CFA_offset_extended
            uleb(regAt);
            uleb(offsetAt);
            setOffset();
            break;
        case 0x06: // DW_CFA_restore_extended
            uleb(regAt);
            g.st8(state + kSaved + g.ld32(regAt), kUnsaved);
            break;
        case 0x09: // DW_CFA_register
        {
            uleb(regAt);
            uleb(reg2At);
            const uint32_t reg = g.ld32(regAt);
            g.st8(state + kSaved + reg, kSavedReg);
            g.st64(state + kRegOrOffset + reg * 8u, g.ld32(reg2At)); // zero-extended
            break;
        }
        case 0x0A: // DW_CFA_remember_state
        {
            call(rdram, ctx, runtime, 0x3151C8u, {0x2F8u}); // Malloc
            const uint32_t copy = static_cast<uint32_t>(reg64(ctx, 2));
            for (uint32_t k = 0; k < 0x2F8u; k += 8u)
                g.st64(copy + k, g.ld64(state + k));
            g.st32(state + 0x2F0u, copy);
            break;
        }
        case 0x0B: // DW_CFA_restore_state
        {
            const uint32_t save = g.ld32(state + 0x2F0u);
            for (uint32_t k = 0; k < 0x2F8u; k += 8u)
                g.st64(state + k, g.ld64(save + k));
            // the registers the 32-byte copy loop leaves, which Free sees
            setReg(ctx, 5, state + 0x2E0u);
            setReg(ctx, 6, save + 0x2E0u);
            setReg64(ctx, 7, g.ld64(save + 0x2D0u));
            setReg64(ctx, 8, g.ld64(save + 0x2D8u));
            setReg64(ctx, 9, g.ld64(save + 0x2E0u));
            setReg(ctx, 4, save);
            call(rdram, ctx, runtime, 0x315218u, {}); // Free
            break;
        }
        case 0x0C: // DW_CFA_def_cfa
            uleb(regAt);
            uleb(offsetAt);
            g.st16(state + 0x298u, static_cast<uint16_t>(g.ld32(regAt)));
            g.st64(state + 8u, sext(g.ld32(offsetAt)));
            break;
        case 0x0D: // DW_CFA_def_cfa_register
            uleb(regAt);
            g.st16(state + 0x298u, static_cast<uint16_t>(g.ld32(regAt)));
            break;
        case 0x0E: // DW_CFA_def_cfa_offset
            uleb(offsetAt);
            g.st64(state + 8u, sext(g.ld32(offsetAt)));
            break;
        case 0x2D: // DW_CFA_GNU_window_save
            for (uint32_t reg = 16; reg < 32; ++reg)
            {
                g.st8(state + kSaved + reg, kSavedOffset);
                g.st32(regAt, reg + 1u);
                g.st64(state + kRegOrOffset + reg * 8u, (reg - 16u) * 4u);
            }
            break;
        case 0x2E: // DW_CFA_GNU_args_size
            uleb(offsetAt);
            g.st64(state + 0x10u, sext(g.ld32(offsetAt)));
            break;
        default:
            // abort() sees a0 = the jump table's default target (or still the caller's p when insn is past the table)
            if (insn < 0x2Fu)
                setReg(ctx, 4, 0x1FA6BCu);
            call(rdram, ctx, runtime, 0x314EA8u, {});
            break;
        }
    ret(ctx, p);
}
} // namespace fn_001fa348

// ===== 0x1FA6E0 RegisterFrameInfo (was 001fa6e0_RegisterFrameInfo.cpp) =====
// 0x1FA6E0 RegisterFrameInfo(begin, object): __register_frame_info: object {+0 pc_begin 0, +4 pc_end 0, +8
// fde_begin = begin, +0xC = begin, +0x10 count 0, +0x14 next = the list at 0x701A50}, and object becomes the
// list head. Returns the old head.
#include "ps2x_decomp.h"
namespace fn_001fa6e0 {
PS2X_DECOMP(0x1FA6E0, RegisterFrameInfo, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t begin = arg(ctx, 0), object = arg(ctx, 1);
    const uint32_t head = ld32(rdram, 0x701A50u);
    st32(rdram, object + 0xCu, begin);
    st32(rdram, object + 0x14u, head);
    st32(rdram, 0x701A50u, object);
    st32(rdram, object + 8u, begin);
    st32(rdram, object + 4u, 0);
    st32(rdram, object + 0u, 0);
    st32(rdram, object + 0x10u, 0);
    setReg(ctx, 3, 0x700000u);
    ret(ctx, head);
}
} // namespace fn_001fa6e0

// ===== 0x1FA708 DeregisterFrameInfo (was 001fa708_DeregisterFrameInfo.cpp) =====
// 0x1FA708 DeregisterFrameInfo(begin): __deregister_frame_info: finds the object registered for begin in the list
// at 0x701A50 (object {+0 pc_begin, +8 fde_begin, +0xC sorted table, +0x14 next}), unlinks it and frees its table
// (free, 0x315218) when pc_begin is set; returns the object. Not found: abort (0x314EA8, tail).
#include "ps2x_decomp.h"
namespace fn_001fa708 {
PS2X_DECOMP(0x1FA708, DeregisterFrameInfo, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint64_t begin = reg64(ctx, 4);
    uint32_t link = 0x701A50u;
    setReg(ctx, 2, 0x700000u);
    if (g.ld32(link) != 0)
    {
        for (;;)
        {
            const uint32_t object = g.ld32(link);
            const uint32_t next = g.ld32(object + 0x14u);
            setReg(ctx, 2, next);
            if (sext(g.ld32(object + 8u)) == begin)
            {
                const uint32_t pcBegin = g.ld32(object);
                g.st32(link, next);
                if (pcBegin != 0)
                    call(rdram, ctx, runtime, 0x315218u, {g.ld32(object + 0xCu)});
                ret(ctx, object);
                return;
            }
            link = object + 0x14u;
            if (next == 0)
                break;
        }
    }
    setReg(ctx, 5, link);
    call(rdram, ctx, runtime, 0x314EA8u);
    retVoid(ctx);
}
} // namespace fn_001fa708

// ===== 0x1FA780 FrameStateFor_1FA780 (was 001fa780_FrameStateFor_1FA780.cpp) =====
// 0x1FA780 FrameStateFor(pc, state): libgcc frame_state_for (the old DWARF2 unwinder). Finds the FDE for pc, reads
// its CIE's augmentation (0x1FA240 into the info on the stack), clears a 0x2F8-byte frame state, takes the return
// column and code alignment from the info, runs the CIE's initial instructions, skips the FDE's 'z' augmentation
// data, then runs the FDE's instructions while pc is at or past the location they reach (from pc_begin +8), and
// copies the first 0x2F0 bytes of the state out. Returns state, or 0 with no FDE or a bad CIE.
#include "ps2x_decomp.h"
namespace fn_001fa780 {
PS2X_DECOMP(0x1FA780, FrameStateFor, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pc = arg(ctx, 0), out = arg(ctx, 1);
    const Frame frame(ctx, 0x3C0);
    const int saves[9][2] = {{22, 0x390}, {23, 0x3A0}, {18, 0x350}, {31, 0x3B0}, {21, 0x380},
                             {20, 0x370}, {19, 0x360}, {17, 0x340}, {16, 0x330}};
    for (const auto &sv : saves)
        st<uint64_t>(rdram, frame.at(static_cast<uint32_t>(sv[1])), reg64(ctx, sv[0]));

    const uint32_t fde = call(rdram, ctx, runtime, 0x1FA158u, {pc}); // find_fde
    if (fde == 0)
        return ret(ctx, 0u);
    const uint32_t info = frame.at(0), fs = frame.at(0x20);
    uint32_t p = call(rdram, ctx, runtime, 0x1FA240u, {fde, info}); // extract_cie_info
    if (p == 0)
        return ret(ctx, 0u);
    call(rdram, ctx, runtime, 0x3124F4u, {fs, 0u, 0x2F8u}); // memset
    const uint32_t cie = fde - (g.ld32(fde + 4u) - 4u);
    g.st16(fs + 0x29Au, g.ld16(info + 0x10u)); // retaddr_column
    const uint32_t codeAlign = g.ld32(info + 4u);
    g.st32(fs + 4u, codeAlign);
    setReg(ctx, 5, codeAlign);

    // the CIE's initial instructions
    uint32_t end = cie + g.ld32(cie) + 4u;
    while (p < end)
        p = call(rdram, ctx, runtime, 0x1FA348u, {p, fs, info, 0u}); // execute_cfa_insn

    p = fde + 0x10u;
    if (static_cast<int8_t>(g.ld8(g.ld32(info))) == 'z')
    {
        const uint32_t lenAt = frame.at(0x320);
        p = call(rdram, ctx, runtime, 0x1F9B48u, {p, lenAt}) + g.ld32(lenAt); // read_uleb128
    }
    end = fde + g.ld32(fde) + 4u;
    const uint32_t locAt = frame.at(0x324);
    const uint32_t pcBegin = g.ld32(fde + 8u);
    g.st32(locAt, pcBegin);
    if (p < end && !(pc < pcBegin))
    {
        do
            p = call(rdram, ctx, runtime, 0x1FA348u, {p, fs, info, locAt});
        while (p < end && !(pc < g.ld32(locAt)));
    }
    for (uint32_t k = 0; k < 0x2F0u; k += 8u)
        g.st64(out + k, g.ld64(fs + k));
    ret(ctx, out);
}
} // namespace fn_001fa780

// ===== 0x1FA958 SplitFdes_1FA958 (was 001fa958_SplitFdes_1FA958.cpp) =====
// 0x1FA958 SplitFdes(linear, erratic): libgcc's fde_split (older frame.c). Walking the sorted vector {+0 array, +4
// count} it keeps a chain of indices (an array of count words made on the stack, alloca style, -1 ending it) of
// the longest increasing run by pc_begin (fde +8, signed difference); entries that fall out of order are moved to
// the erratic vector (its array cached, its count +4 bumped) and cleared, then the vector is packed down. A leaf.
// Returns count * 4 (the packing loop's last delay slot), or 0 with no entries.
#include "ps2x_decomp.h"
namespace fn_001fa958 {
PS2X_DECOMP(0x1FA958, SplitFdes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t linear = arg(ctx, 0), erratic = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 30));
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 16));

    const uint32_t count = g.ld32(linear + 4u);
    const uint32_t bytes = (((count << 5) >> 3) + 15u) >> 4 << 4;
    const uint32_t chain = frame.at(0) - bytes;
    const uint32_t none = 0xFFFFFFFFu;
    const auto pc = [&](uint32_t index) { return g.ld32(g.ld32(g.ld32(linear) + index * 4u) + 8u); };

    uint32_t chainEnd = none;
    for (uint32_t i = 0; i < count; ++i)
    {
        uint32_t probe = chainEnd;
        if (probe != none && static_cast<int32_t>(pc(i) - pc(probe)) < 0)
        {
            const uint32_t out = g.ld32(erratic);
            do
            {
                const uint32_t n = g.ld32(erratic + 4u);
                const uint32_t moved = g.ld32(g.ld32(linear) + probe * 4u);
                const uint32_t next = g.ld32(chain + probe * 4u);
                g.st32(out + n * 4u, moved);
                g.st32(erratic + 4u, n + 1u);
                g.st32(g.ld32(linear) + probe * 4u, 0u);
                probe = next;
            } while (probe != none && static_cast<int32_t>(pc(i) - pc(probe)) < 0);
        }
        g.st32(chain + i * 4u, probe);
        chainEnd = i;
    }

    uint32_t kept = 0;
    const uint32_t array = g.ld32(linear);
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t f = g.ld32(array + i * 4u);
        if (f != 0)
            g.st32(array + kept++ * 4u, f);
    }
    g.st32(linear + 4u, kept);
    ret(ctx, count * 4u);
}
} // namespace fn_001fa958

// ===== 0x1FAAD0 SwapHandler_5BF5DC (was 001faad0_SwapHandler_5BF5DC.cpp) =====
// 0x1FAAD0 SwapHandler_5BF5DC(fn): stores fn in the word at 0x5BF5DC and returns the old one (a set_*_handler).
#include "ps2x_decomp.h"
namespace fn_001faad0 {
PS2X_DECOMP(0x1FAAD0, SwapHandler_5BF5DC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t old = ld32(rdram, 0x5BF5DCu);
    st32(rdram, 0x5BF5DCu, arg(ctx, 0));
    setReg(ctx, 3, 0x5C0000u);
    ret(ctx, old);
}
} // namespace fn_001faad0

// ===== 0x1FAAE0 ReturnSecond_1FAAE0 (was 001faae0_ReturnSecond_1FAAE0.cpp) =====
// 0x1FAAE0 ReturnSecond_1FAAE0(a, b): returns b.
#include "ps2x_decomp.h"
namespace fn_001faae0 {
PS2X_DECOMP(0x1FAAE0, ReturnSecond_1FAAE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 5));
    retVoid(ctx);
}
} // namespace fn_001faae0

// ===== 0x1FAAE8 ReturnSecond_1FAAE8 (was 001faae8_ReturnSecond_1FAAE8.cpp) =====
// 0x1FAAE8 ReturnSecond_1FAAE8(a, b): returns b.
#include "ps2x_decomp.h"
namespace fn_001faae8 {
PS2X_DECOMP(0x1FAAE8, ReturnSecond_1FAAE8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 5));
    retVoid(ctx);
}
} // namespace fn_001faae8

// ===== 0x1FAAF0 BadAllocWhat (was 001faaf0_BadAllocWhat.cpp) =====
// 0x1FAAF0 BadAllocWhat(): bad_alloc::what(): the string "bad_alloc" at 0x6A2E00.
#include "ps2x_decomp.h"
namespace fn_001faaf0 {
PS2X_DECOMP(0x1FAAF0, BadAllocWhat, ps2x_decomp::Leaf)
{
    ps2x_decomp::ret(ctx, 0x6A2E00u);
}
} // namespace fn_001faaf0

// ===== 0x1FAB00 GetOrInit_7354A0 (was 001fab00_GetOrInit_7354A0.cpp) =====
// 0x1FAB00 GetOrInit_7354A0(): the object at 0x7354A0; the first time (its first word is 0) 0x1F9B08() runs and the
// object is set up with 0x1FAC18(obj, 0x6A2E30, 0x6B4148). Returns the object.
#include "ps2x_decomp.h"
namespace fn_001fab00 {
PS2X_DECOMP(0x1FAB00, GetOrInit_7354A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kObj = 0x7354A0u;
    if (g.ld32(kObj) == 0)
    {
        call(rdram, ctx, runtime, 0x1F9B08u);
        call(rdram, ctx, runtime, 0x1FAC18u, {kObj, 0x6A2E30u, 0x6B4148u});
    }
    ret(ctx, kObj);
}
} // namespace fn_001fab00

// ===== 0x1FAB50 Dtor_1FAB50 (was 001fab50_Dtor_1FAB50.cpp) =====
// 0x1FAB50 Dtor_1FAB50(obj, flags): destructor: the vtable (word at obj) goes back to the base one, 0x6A2CF8; obj is
// freed (operator delete, 0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"
namespace fn_001fab50 {
PS2X_DECOMP(0x1FAB50, Dtor_1FAB50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 0), 0x6A2CF8u);
    setReg(ctx, 2, 0x6A2CF8u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_001fab50

// ===== 0x1FAB80 DeletingDtor_6A2EC8 (was 001fab80_DeletingDtor_6A2EC8.cpp) =====
// 0x1FAB80 DeletingDtor_6A2EC8(obj, flags): obj's vtable (+4) = 0x6A2EC8, then frees obj (0x2022E0) when bit 0 of
// flags is set.
#include "ps2x_decomp.h"
namespace fn_001fab80 {
PS2X_DECOMP(0x1FAB80, DeletingDtor_6A2EC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 4u, 0x6A2EC8u);
    setReg(ctx, 2, 0x6A2EC8u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_001fab80

// ===== 0x1FABB0 SameNamePtr (was 001fabb0_SameNamePtr.cpp) =====
// 0x1FABB0 SameNamePtr(a, b): 1 if a == b (whole registers) or strcmp(*a, *b) == 0, else 0.
#include "ps2x_decomp.h"
namespace fn_001fabb0 {
PS2X_DECOMP(0x1FABB0, SameNamePtr, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) == reg64(ctx, 4))
        return ret(ctx, 1);
    const uint32_t sa = g.ld32(arg(ctx, 0));
    const uint32_t sb = g.ld32(arg(ctx, 1));
    call(rdram, ctx, runtime, 0x31287Cu, {sa, sb});
    ret(ctx, reg64(ctx, 2) != 0 ? 0u : 1u);
}
} // namespace fn_001fabb0

// ===== 0x1FABF0 InitObj_6A2E50 (was 001fabf0_InitObj_6A2E50.cpp) =====
// 0x1FABF0 InitObj_6A2E50(p, a, b, c): when p is not 0: p {+0 a, +4 vtable 0x6A2E50, +8 b, +C c}. v0 is left as
// 0x6A2E50, or 0x6A0000 when p is 0, as in the game.
#include "ps2x_decomp.h"
namespace fn_001fabf0 {
PS2X_DECOMP(0x1FABF0, InitObj_6A2E50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0x6A0000u);
        return;
    }
    g.st32(p + 0xCu, arg(ctx, 3));
    g.st32(p, arg(ctx, 1));
    g.st32(p + 4u, 0x6A2E50u);
    g.st32(p + 8u, arg(ctx, 2));
    ret(ctx, 0x6A2E50u);
}
} // namespace fn_001fabf0

// ===== 0x1FAC18 InitObj_6A2E68 (was 001fac18_InitObj_6A2E68.cpp) =====
// 0x1FAC18 InitObj_6A2E68(p, a, b): when p is not 0: p {+0 a, +4 vtable 0x6A2E68, +8 b}. v0 is left as 0x6A2E68,
// or 0x6A0000 when p is 0, as in the game.
#include "ps2x_decomp.h"
namespace fn_001fac18 {
PS2X_DECOMP(0x1FAC18, InitObj_6A2E68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0x6A0000u);
        return;
    }
    g.st32(p + 8u, arg(ctx, 2));
    g.st32(p, arg(ctx, 1));
    g.st32(p + 4u, 0x6A2E68u);
    ret(ctx, 0x6A2E68u);
}
} // namespace fn_001fac18

// ===== 0x1FAC38 InitTypeInfo_6A2E80 (was 001fac38_InitTypeInfo_6A2E80.cpp) =====
// 0x1FAC38 InitTypeInfo_6A2E80(obj, name): when obj is not 0: name at obj+0, vtable (+4) = 0x6A2E80. v0 is left
// holding 0x6A2E80 (0x6A0000 when obj is 0).
#include "ps2x_decomp.h"
namespace fn_001fac38 {
PS2X_DECOMP(0x1FAC38, InitTypeInfo_6A2E80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    if (obj == 0)
    {
        ret(ctx, 0x6A0000u);
        return;
    }
    st32(rdram, obj, arg(ctx, 1));
    st32(rdram, obj + 4u, 0x6A2E80u);
    ret(ctx, 0x6A2E80u);
}
} // namespace fn_001fac38

// ===== 0x1FAC58 UpcastIfSameType (was 001fac58_UpcastIfSameType.cpp) =====
// 0x1FAC58 UpcastIfSameType(info, target, unused, obj): obj when SameNamePtr(info, target) (0x1FABB0) is true,
// else 0.
#include "ps2x_decomp.h"
namespace fn_001fac58 {
PS2X_DECOMP(0x1FAC58, UpcastIfSameType, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 3);
    const uint32_t same = call(rdram, ctx, runtime, 0x1FABB0u);
    ret(ctx, same != 0 ? obj : 0u);
}
} // namespace fn_001fac58

// ===== 0x1FAC88 SiTypeInfoDcast (was 001fac88_SiTypeInfoDcast.cpp) =====
// 0x1FAC88 SiTypeInfoDcast(info, target, a, obj, b, c): __si_type_info::dcast: obj when info is target
// (SameNamePtr, 0x1FABB0); otherwise asks the base type (word info+8) through its vtable (base+4, entry +0x10:
// {delta (int16), function at +0x14}) with (base + delta, target, a, obj, b, c).
#include "ps2x_decomp.h"
namespace fn_001fac88 {
PS2X_DECOMP(0x1FAC88, SiTypeInfoDcast, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t info = arg(ctx, 0), target = arg(ctx, 1), a = arg(ctx, 2), obj = arg(ctx, 3);
    const uint32_t b = arg(ctx, 4), c = arg(ctx, 5);
    if (call(rdram, ctx, runtime, 0x1FABB0u) != 0)
    {
        ret(ctx, obj);
        return;
    }
    const uint32_t base = g.ld32(info + 8u);
    const uint32_t vtable = g.ld32(base + 4u);
    const int16_t delta = static_cast<int16_t>(g.ld16(vtable + 0x10u));
    const uint32_t fn = g.ld32(vtable + 0x14u);
    setReg(ctx, 10, base);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {base + static_cast<uint32_t>(static_cast<int32_t>(delta)), target, a, obj, b, c});
    retVoid(ctx);
}
} // namespace fn_001fac88

// ===== 0x1FAD20 ClassDcast_1FAD20 (was 001fad20_ClassDcast_1FAD20.cpp) =====
// 0x1FAD20 ClassDcast(this, desired, isPublic, objptr, sub, subptr): the old g++ runtime's
// __class_type_info::dcast. The same type (SameNamePtr 0x1FABB0) is objptr itself. Otherwise each base (+0xC of
// them at +8, 8 bytes each: type, then flags with the access in bits 30-31, virtual in bit 29 and the offset
// below) that is public when isPublic asks for it is searched through its type's dcast (vtable +4, slot +0x10 /
// +0x14) at objptr + offset (through a pointer for a virtual base). The first match is kept; a different second
// match is ambiguous (0) unless sub's position decides between them (desired's own dcast of sub against each).
#include "ps2x_decomp.h"
namespace fn_001fad20 {
PS2X_DECOMP(0x1FAD20, ClassDcast, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0), desired = arg(ctx, 1), isPublic = arg(ctx, 2), objptr = arg(ctx, 3);
    const uint32_t sub = arg(ctx, 4), subptr = arg(ctx, 5);
    const Frame frame(ctx, 0xB0);
    const int saves[10][2] = {{20, 0x50}, {18, 0x30}, {30, 0x90}, {23, 0x80}, {21, 0x60},
                              {31, 0xA0}, {22, 0x70}, {19, 0x40}, {17, 0x20}, {16, 0x10}};
    for (const auto &sv : saves)
        st<uint64_t>(rdram, frame.at(static_cast<uint32_t>(sv[1])), reg64(ctx, sv[0]));
    g.st32(frame.at(0), objptr);

    if (call(rdram, ctx, runtime, 0x1FABB0u, {self, desired}) != 0) // SameNamePtr
        return ret(ctx, g.ld32(frame.at(0)));
    // a type's dcast through its vtable (+4): this adjusted by the slot's +0x10, the function at +0x14
    const auto dcast = [&](uint32_t type, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1) {
        const uint32_t vt = g.ld32(type + 4u);
        const uint32_t adj = type + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x10u))));
        return call(rdram, ctx, runtime, g.ld32(vt + 0x14u), {adj, a1, a2, a3, t0, t1});
    };
    uint32_t count = g.ld32(self + 0xCu);
    uint32_t match = 0;
    g.st32(frame.at(4), 0u);
    if (count == 0)
        return ret(ctx, 0u);
    for (uint32_t off = 0;; off += 8u)
    {
        const uint32_t base = g.ld32(self + 8u) + off;
        bool next = isPublic != 0 && (g.ld32(base + 4u) >> 30) != 1u; // not public
        if (!next)
        {
            const uint32_t flags = g.ld32(base + 4u);
            uint32_t p = g.ld32(frame.at(0)) + (flags & 0x1FFFFFFFu);
            if ((flags >> 29) & 1u) // virtual
                p = g.ld32(p);
            const uint32_t type = g.ld32(base);
            setReg(ctx, 10, type);
            const uint32_t found = dcast(type, desired, isPublic, p, sub, subptr);
            next = true;
            if (found != 0 && found != match)
            {
                if (match == 0)
                    match = found;
                else
                {
                    if (sub == 0)
                        return ret(ctx, 0u);
                    const uint32_t a = dcast(desired, sub, 1u, match, 0u, 0u);
                    const uint32_t b = dcast(desired, sub, 1u, found, 0u, 0u);
                    if (a == b)
                        return ret(ctx, 0u);
                    if (a != subptr)
                    {
                        match = found;
                        if (b != subptr)
                            return ret(ctx, 0u);
                    }
                }
            }
            count = g.ld32(self + 0xCu);
        }
        const uint32_t i = g.ld32(frame.at(4)) + 1u;
        g.st32(frame.at(4), i);
        if (!(i < count))
            break;
    }
    ret(ctx, match);
}
} // namespace fn_001fad20

// ===== 0x1FAEF8 InitTypeInfo_6A2E50 (was 001faef8_InitTypeInfo_6A2E50.cpp) =====
// 0x1FAEF8 InitTypeInfo_6A2E50(obj, name, a, b): {+0 name, +4 vtable 0x6A2E50, +8 a, +0xC b}; returns obj.
#include "ps2x_decomp.h"
namespace fn_001faef8 {
PS2X_DECOMP(0x1FAEF8, InitTypeInfo_6A2E50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    st32(rdram, obj, arg(ctx, 1));
    st32(rdram, obj + 8u, arg(ctx, 2));
    st32(rdram, obj + 4u, 0x6A2E50u);
    st32(rdram, obj + 0xCu, arg(ctx, 3));
    ret(ctx, obj);
}
} // namespace fn_001faef8

// ===== 0x1FAF18 TypeInfoOf_class_type_info (was 001faf18_TypeInfoOf_class_type_info.cpp) =====
// 0x1FAF18 TypeInfoOf_class_type_info(): the type_info of class class_type_info (gcc 2 __tf function): the first call (word at 0x7354B0
// still 0) makes sure the base class's one exists (0x1FB030, user_type_info) and builds 0x7354B0 with 0x1FAC18(node, name
// 0x6A2ED8, base info 0x7354C0). Returns 0x7354B0.
#include "ps2x_decomp.h"
namespace fn_001faf18 {
PS2X_DECOMP(0x1FAF18, TypeInfoOf_class_type_info, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t info = 0x7354B0u;
    setReg(ctx, 3, 0x730000u);
    if (ld32(rdram, info) == 0)
    {
        call(rdram, ctx, runtime, 0x1FB030u);
        call(rdram, ctx, runtime, 0x1FAC18u, {info, 0x6A2ED8u, 0x7354C0u});
    }
    ret(ctx, info);
}
} // namespace fn_001faf18

// ===== 0x1FAF68 TypeInfoDtor_1FAF68 (was 001faf68_TypeInfoDtor_1FAF68.cpp) =====
// 0x1FAF68 TypeInfoDtor_1FAF68(obj, flags): destructor of a type_info subclass: passes straight on to type_info's
// (0x1FAB80, which resets the vtable and frees obj when bit 0 of flags is set).
#include "ps2x_decomp.h"
namespace fn_001faf68 {
PS2X_DECOMP(0x1FAF68, TypeInfoDtor_1FAF68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FAB80u);
    retVoid(ctx);
}
} // namespace fn_001faf68

// ===== 0x1FAF88 InitTypeInfo_6A2E68 (was 001faf88_InitTypeInfo_6A2E68.cpp) =====
// 0x1FAF88 InitTypeInfo_6A2E68(obj, name, base): {+0 name, +4 vtable 0x6A2E68, +8 base}; returns obj.
#include "ps2x_decomp.h"
namespace fn_001faf88 {
PS2X_DECOMP(0x1FAF88, InitTypeInfo_6A2E68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    st32(rdram, obj, arg(ctx, 1));
    st32(rdram, obj + 8u, arg(ctx, 2));
    st32(rdram, obj + 4u, 0x6A2E68u);
    ret(ctx, obj);
}
} // namespace fn_001faf88

// ===== 0x1FAFA8 TypeInfoOf_si_type_info (was 001fafa8_TypeInfoOf_si_type_info.cpp) =====
// 0x1FAFA8 TypeInfoOf_si_type_info(): the type_info of class si_type_info (gcc 2 __tf function): the first call (word at 0x7354D0
// still 0) makes sure the base class's one exists (0x1FB030, user_type_info) and builds 0x7354D0 with 0x1FAC18(node, name
// 0x6A2EF0, base info 0x7354C0). Returns 0x7354D0.
#include "ps2x_decomp.h"
namespace fn_001fafa8 {
PS2X_DECOMP(0x1FAFA8, TypeInfoOf_si_type_info, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t info = 0x7354D0u;
    setReg(ctx, 3, 0x730000u);
    if (ld32(rdram, info) == 0)
    {
        call(rdram, ctx, runtime, 0x1FB030u);
        call(rdram, ctx, runtime, 0x1FAC18u, {info, 0x6A2EF0u, 0x7354C0u});
    }
    ret(ctx, info);
}
} // namespace fn_001fafa8

// ===== 0x1FAFF8 TypeInfoDtor_1FAFF8 (was 001faff8_TypeInfoDtor_1FAFF8.cpp) =====
// 0x1FAFF8 TypeInfoDtor_1FAFF8(obj, flags): destructor of a type_info subclass: passes straight on to type_info's
// (0x1FAB80, which resets the vtable and frees obj when bit 0 of flags is set).
#include "ps2x_decomp.h"
namespace fn_001faff8 {
PS2X_DECOMP(0x1FAFF8, TypeInfoDtor_1FAFF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FAB80u);
    retVoid(ctx);
}
} // namespace fn_001faff8

// ===== 0x1FB018 InitTypeInfo_6A2E80b (was 001fb018_InitTypeInfo_6A2E80b.cpp) =====
// 0x1FB018 InitTypeInfo_6A2E80b(obj, name): name at obj+0, vtable (+4) = 0x6A2E80; returns obj.
#include "ps2x_decomp.h"
namespace fn_001fb018 {
PS2X_DECOMP(0x1FB018, InitTypeInfo_6A2E80b, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    st32(rdram, obj, arg(ctx, 1));
    st32(rdram, obj + 4u, 0x6A2E80u);
    setReg(ctx, 3, 0x6A2E80u);
    ret(ctx, obj);
}
} // namespace fn_001fb018

// ===== 0x1FB030 TypeInfoOf_user_type_info (was 001fb030_TypeInfoOf_user_type_info.cpp) =====
// 0x1FB030 TypeInfoOf_user_type_info(): the type_info of class user_type_info (gcc 2 __tf function): the first call (word at 0x7354C0
// still 0) makes sure the base class's one exists (0x1FB210, type_info) and builds 0x7354C0 with 0x1FAC18(node, name
// 0x6A2F08, base info 0x6B4150). Returns 0x7354C0.
#include "ps2x_decomp.h"
namespace fn_001fb030 {
PS2X_DECOMP(0x1FB030, TypeInfoOf_user_type_info, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t info = 0x7354C0u;
    setReg(ctx, 3, 0x730000u);
    if (ld32(rdram, info) == 0)
    {
        call(rdram, ctx, runtime, 0x1FB210u);
        call(rdram, ctx, runtime, 0x1FAC18u, {info, 0x6A2F08u, 0x6B4150u});
    }
    ret(ctx, info);
}
} // namespace fn_001fb030

// ===== 0x1FB080 TypeInfoDtor_1FB080 (was 001fb080_TypeInfoDtor_1FB080.cpp) =====
// 0x1FB080 TypeInfoDtor_1FB080(obj, flags): destructor of a type_info subclass: passes straight on to type_info's
// (0x1FAB80, which resets the vtable and frees obj when bit 0 of flags is set).
#include "ps2x_decomp.h"
namespace fn_001fb080 {
PS2X_DECOMP(0x1FB080, TypeInfoDtor_1FB080, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FAB80u);
    retVoid(ctx);
}
} // namespace fn_001fb080

// ===== 0x1FB0A0 Dtor_1FB0A0 (was 001fb0a0_Dtor_1FB0A0.cpp) =====
// 0x1FB0A0 Dtor_1FB0A0(obj, flags): destructor: the vtable (word at obj) goes back to the base one, 0x6A2CF8; obj is
// freed (operator delete, 0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"
namespace fn_001fb0a0 {
PS2X_DECOMP(0x1FB0A0, Dtor_1FB0A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 0), 0x6A2CF8u);
    setReg(ctx, 2, 0x6A2CF8u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_001fb0a0
