// 0x1D40E0 StepEventScript(script, arg): runs the current step of an event script. The script holds +0x84 a table of
// 0x98-byte steps ({op, name +4, +0x84 / +0x88 / +0x8C values, +0x94 done}), +0x88 their count and +0x8C the current
// one. With no steps it only checks the request [0x6F8800] (GetOrCreate2F0F60 with 0x6F8808) and runs the save menu
// (StepSaveMenu_1D5280 with arg) when it answers 0x9003. A finished step moves on. Moving on past the last step ends
// the run: state 0xD (StepEventState_1D5578), the two swaps (+0x94 / +0x98, SwapGlobal6F882C / 6F8830), and every
// step's done flag and the count are cleared. Otherwise the step's op (0-23) posts a request to [0x6F8800] (ops 1-5,
// 7-12, 22), manages the entry tables [0x6F8834] (0x38 bytes, names at +0x18), [0x6F8838] (0x34 bytes) and their
// count [0x6F883C], checks the save data (op 6 / 16: 0xDEADF00D marks and Crc32_1D3380), marks matching records done
// (FindRecord98_1D6228, ops 13 / 14), queues new steps (op 18: op 12 for every entry without flag 0x20), calls the
// script's handler (op 20: [+8]+0x94 on script + [+8]+0x90), or sets a state (ops 15, 17, 19, 21, 23).
// Returns what the last call returned, the next step index (1 after ops 4 / 17 / 19), -1 (op 15 without a match)
// or the table address.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D40E0, StepEventScript, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t script = arg(ctx, 0), arg1 = arg(ctx, 1);
    const Frame frame(ctx, 0x4C0);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{16, 0x4B0}, {17, 0x4A0}, {18, 0x490}, {19, 0x480}, {20, 0x470},
                              {21, 0x460}, {22, 0x450}, {23, 0x440}, {30, 0x430}, {31, 0x420}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, static_cast<uint32_t>(reg64(ctx, 2)));
    };
    const auto finishWith = [&](uint32_t v0) {
        setReg(ctx, 2, v0);
        finish();
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto args = [&](std::initializer_list<uint32_t> v) { // a0.. as the game sets them; the rest stay as they are
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    const auto callWith = [&](uint32_t fn, std::initializer_list<uint32_t> v) { args(v); return callAt(fn); };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    enum { A0 = 4, A1 = 5, A2 = 6, A3 = 7, T0 = 8, T1 = 9, T2 = 10 };
    constexpr uint32_t kRequest = 0x6F8800u, kEntries = 0x6F8834u, kBlocks = 0x6F8838u, kCount = 0x6F883Cu;
    constexpr uint32_t kStateStep = 0x1D5578u, kFindRecord = 0x1D6228u, kSprintf = 0x313F10u, kStrcpy = 0x3129C8u;
    constexpr uint32_t kFormat = 0x6A1098u, kMark = 0xDEADF00Du;
    const auto steps = [&]() { return g.ld32(script + 0x84u); };
    const auto count = [&]() { return static_cast<int32_t>(g.ld32(script + 0x88u)); };
    const auto setState = [&](uint32_t state) { return callWith(kStateStep, {script, state}); }; // StepEventState_1D5578

    // the end of the run: state 0xD, the swaps, every step's done flag and the count cleared
    const auto endRun = [&]() {
        setState(0xDu);
        const uint32_t swapA = g.ld32(script + 0x94u);
        g.st32(script + 0x8Cu, 0u);
        if (swapA != 0)
            callWith(0x1D65A8u, {script, swapA}); // SwapGlobal6F882C
        const uint32_t swapB = g.ld32(script + 0x98u);
        if (swapB != 0)
            callWith(0x1D65B8u, {script, swapB}); // SwapGlobal6F8830
        g.st32(script + 0x90u, 0u);
        if (count() <= 0)
        {
            setReg(ctx, 2, static_cast<uint32_t>(count()));
            g.st32(script + 0x88u, 0u);
            return finish();
        }
        for (int32_t i = 0; i < count(); ++i)
            g.st32(steps() + 0x98u * static_cast<uint32_t>(i) + 0x94u, 0u);
        g.st32(script + 0x88u, 0u);
        return finishWith(0u);
    };
    // moves on to step next; past the last one the run ends. Returns next, or 1 for the copies that move on from the
    // index read at the start (they keep the comparison in v0)
    const auto advanceTo = [&](uint32_t next, bool fromStart) {
        const int32_t n = count();
        g.st32(script + 0x8Cu, next);
        if (static_cast<int32_t>(next) < n)
            return finishWith(fromStart ? 1u : next);
        return endRun();
    };
    const auto advance = [&](uint32_t next) { return advanceTo(next, true); };
    const auto advanceReload = [&]() { return advanceTo(g.ld32(script + 0x8Cu) + 1u, false); };
    // the index of the first entry of [0x6F8834] named name (strcmp 0x31287C), or -1
    const auto findEntry = [&](uint32_t name) {
        int32_t found = -1;
        if (static_cast<int32_t>(g.ld32(kCount)) <= 0)
            return found;
        for (int32_t i = 0;;)
        {
            args({name, g.ld32(kEntries) + 0x38u * static_cast<uint32_t>(i) + 0x18u});
            callAt(0x31287Cu);
            if (reg64(ctx, 2) == 0)
                found = i;
            ++i;
            if (i >= static_cast<int32_t>(g.ld32(kCount)) || found != -1)
                return found;
        }
    };
    // FindRecord98 (script, kind, name) and its done flag set
    const auto markRecord = [&](uint32_t kind, uint32_t name) {
        const uint32_t record = callWith(kFindRecord, {script, kind, name});
        if (record != 0)
            g.st32(record + 0x94u, 1u);
    };
    // the first step of op type with its name replaced by the text at sp (strcpy, even to 4 without one)
    const auto renameStep = [&](uint32_t type) {
        const int32_t n = count();
        uint32_t found = 0, k = 0;
        setReg(ctx, A2, static_cast<uint32_t>(n));
        if (n > 0)
        {
            uint32_t p = steps();
            for (;;)
            {
                const uint32_t op = g.ld32(p);
                ++k;
                if (op == type)
                    found = p;
                p += 0x98u;
                if (static_cast<int32_t>(k) >= n || found != 0)
                    break;
            }
        }
        setReg(ctx, A3, k);
        callWith(kStrcpy, {found + 4u, sp});
    };

    const int32_t n = count();
    setReg(ctx, A2, static_cast<uint32_t>(n));
    if (n == 0)
    {
        const uint32_t answer = callWith(0x2F1B98u, {g.ld32(kRequest), 0x6F8808u}); // GetOrCreate2F0F60
        setReg(ctx, A2, answer);
        if ((answer & 0xFFFFu) == 0x9003u)
            callWith(0x1D5280u, {script, arg1}); // StepSaveMenu_1D5280
        return finish();
    }
    const uint32_t idx = g.ld32(script + 0x8Cu);
    setReg(ctx, T1, idx);
    setReg(ctx, A0, steps());
    const uint32_t step = steps() + mult(idx, 0x98u);
    const uint32_t name = step + 4u;
    if (g.ld32(step + 0x94u) != 0) // done: move on
    {
        const uint32_t next = idx + 1u;
        g.st32(script + 0x8Cu, next);
        if (static_cast<int32_t>(next) < n)
            return finishWith(next);
        return endRun();
    }
    const uint32_t op = g.ld32(step);
    if (op >= 24u)
        return finishWith(0x6A0000u);
    setReg(ctx, A0, g.ld32(0x6A10C0u + 4u * op));
    switch (op)
    {
    case 0:
        return finishWith(0x6A10C0u);
    case 1:
        callWith(0x2F0F60u, {g.ld32(kRequest), 0x6F8808u}); // PostRequest2
        return finish();
    case 2:
        callWith(0x2F0EB0u, {g.ld32(kRequest)}); // PostRequest4
        return finish();
    case 3: // drop both tables, then ask for the entries
    {
        callWith(0x2022E0u, {g.ld32(kEntries)}); // OperatorDelete
        setReg(ctx, A0, g.ld32(kBlocks));
        g.st32(kEntries, 0u);
        callAt(0x2022E0u);
        setReg(ctx, A0, 0u);
        g.st32(kBlocks, 0u);
        callAt(0x2022E0u);
        setReg(ctx, T0, 0u);
        setReg(ctx, T1, kCount);
        callWith(0x2F1440u, {g.ld32(kRequest), name, 0u, ~0u}); // PostRequestANamed
        return finish();
    }
    case 4: // the entry table for [0x6F883C] entries, filled by the request
    {
        const uint32_t entries = g.ld32(kCount);
        if (entries == 0)
            return advance(idx + 1u);
        const uint32_t table = callWith(0x202490u, {mult(entries, 0x38u), 2u});
        setReg(ctx, A3, g.ld32(kCount));
        setReg(ctx, T0, table);
        g.st32(kEntries, table);
        setReg(ctx, T1, kCount);
        callWith(0x2F1440u, {g.ld32(kRequest), name, 0u});
        return finish();
    }
    case 5:
        callWith(0x2F1668u, {g.ld32(kRequest), name, 0u}); // PostRequestCNamed
        return finish();
    case 6: // save data checks, then the op 7 request
    {
        if (g.ld32(script + 0x20u) == kMark || g.ld32(script + 0x1Cu) == kMark || g.ld32(script + 0x24u) == kMark)
        {
            setState(8u);
            return finish();
        }
        if (callWith(0x1D3380u, {script + 0x28u, 0x28u}) != g.ld32(script + 0x24u)) // Crc32_1D3380
        {
            setState(8u);
            return finish();
        }
        g.st32(sp + 0x400u, 0u);
        g.st32(sp + 0x404u, 0u);
        callWith(0x1D2E90u, {sp + 0x400u, sp + 0x404u}); // GetGlobalPair339B70
        if (g.ld32(step + 0x84u) == g.ld32(sp + 0x400u))
        {
            callWith(0x1D2E38u, {0u, 0u}); // Replace339B70
            g.st32(step + 0x84u, 0u);
        }
        g.st32(step + 0x8Cu, 0x34u);
        g.st32(step + 0x88u, g.ld32(script + 0x1Cu));
    }
        [[fallthrough]];
    case 7: // a buffer of +0x88 bytes (made when missing) for the request
    {
        if (g.ld32(step + 0x84u) == 0)
        {
            const uint32_t buffer = callWith(0x202490u, {g.ld32(step + 0x88u), 2u});
            g.st32(step + 0x84u, buffer);
            callWith(0x1D2E38u, {buffer, g.ld32(step + 0x88u)});
        }
        setReg(ctx, T0, g.ld32(step + 0x88u));
        callWith(0x2F1020u, {g.ld32(kRequest), name, g.ld32(step + 0x84u), g.ld32(step + 0x8Cu)}); // PostRequest5Named
        return finish();
    }
    case 8:
        callWith(0x2F1570u, {g.ld32(kRequest), name}); // PostRequestBNamed
        return finish();
    case 9:
        callWith(0x2F1260u, {g.ld32(kRequest), name}); // PostRequest7Named
        return finish();
    case 10:
        setReg(ctx, T0, g.ld32(step + 0x88u));
        callWith(0x2F1140u, {g.ld32(kRequest), name, g.ld32(step + 0x84u), g.ld32(step + 0x8Cu)}); // PostRequest6Named
        return finish();
    case 11:
        callWith(0x2F1768u, {g.ld32(kRequest), name, g.ld32(step + 0x84u)}); // PostRequest9TwoNames
        return finish();
    case 12:
        callWith(0x2F1358u, {g.ld32(kRequest), name}); // PostRequest8Named
        return finish();
    case 13: // a known entry: its kind 8 record done and state 7; else the kind 3 / 4 records of "<name>" and kind 14
        if (findEntry(name) != -1)
        {
            markRecord(8u, name);
            setState(7u);
        }
        else
        {
            callWith(kSprintf, {sp, 0x6A0FD8u, name});
            markRecord(3u, sp);
            markRecord(4u, sp);
            markRecord(0xEu, name);
        }
        return advanceReload();
    case 14: // the kind 9 records of the two current names and of the step's name, when they are entries
    {
        for (uint32_t key : {0x339B80u, 0x339B84u})
        {
            const int32_t found = findEntry(g.ld32(key));
            if (key == 0x339B80u || found != -1) // the first name is loaded in a delay slot, the second only when found
                setReg(ctx, A3, g.ld32(key));
            if (found != -1)
            {
                callWith(kSprintf, {sp, kFormat, name});
                markRecord(9u, sp);
            }
        }
        if (findEntry(name) != -1)
        {
            callWith(kSprintf, {sp, kFormat, name, name});
            markRecord(9u, sp);
        }
        return advanceReload();
    }
    case 15:
        if (findEntry(name) == -1)
            return finishWith(~0u);
        setState(9u);
        return finish();
    case 16: // the save pair's checksum must match +0x20
    {
        g.st32(sp + 0x408u, 0u);
        g.st32(sp + 0x40Cu, 0u);
        callWith(0x1D2E90u, {sp + 0x408u, sp + 0x40Cu}); // GetGlobalPair339B70
        if (callWith(0x1D3380u, {g.ld32(sp + 0x408u), g.ld32(sp + 0x40Cu)}) == g.ld32(script + 0x20u))
            return advanceReload();
        setState(8u);
        return finish();
    }
    case 17: // when every block is marked, state 0xA once the timer passes [0x6F8810]
    {
        const int32_t blocks = static_cast<int32_t>(g.ld32(kCount));
        uint32_t k = 0, unmarked = 0;
        setReg(ctx, A0, static_cast<uint32_t>(blocks));
        if (blocks > 0)
        {
            setReg(ctx, T0, static_cast<uint32_t>(blocks));
            setReg(ctx, A2, kMark);
            setReg(ctx, T2, 1u);
            uint32_t p = g.ld32(kBlocks) + 4u;
            for (;;)
            {
                const uint32_t mark = g.ld32(p);
                ++k;
                p += 0x34u;
                if (mark != kMark)
                    unmarked = 1;
                if (static_cast<int32_t>(k) >= blocks || unmarked != 0)
                    break;
            }
        }
        setReg(ctx, A1, unmarked);
        setReg(ctx, A3, k);
        if (unmarked != 0)
            return advance(idx + 1u);
        callWith(0x1D65E8u, {sp + 0x410u}); // SetDword0A4
        if (sext(g.ld32(0x6F8810u)) < g.ld64(sp + 0x410u))
        {
            setState(0xAu);
            return finish();
        }
        return advanceReload();
    }
    case 18: // a step of op 12 for every entry without flag 0x20 ("<name>..."), then one for the name itself
    {
        const auto addStep = [&](uint32_t text) {
            const int32_t c = count();
            if (c >= 0x40)
                return;
            const uint32_t s = steps() + mult(static_cast<uint32_t>(c), 0x98u);
            g.st32(s, 0xCu);
            callWith(kStrcpy, {s + 4u, text});
            for (uint32_t off : {0x94u, 0x84u, 0x88u, 0x8Cu})
                g.st32(s + off, 0u);
            g.st32(script + 0x88u, static_cast<uint32_t>(count() + 1));
        };
        if (static_cast<int32_t>(g.ld32(kCount)) > 0)
            for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(kCount)); ++i)
            {
                const uint32_t entry = g.ld32(kEntries) + 0x38u * static_cast<uint32_t>(i);
                if ((g.ld16(entry + 0x14u) & 0x20u) != 0)
                    continue;
                callWith(kSprintf, {sp, kFormat, name, entry + 0x18u});
                addStep(sp);
            }
        addStep(name);
        return advanceReload();
    }
    case 19:
        if (g.ld32(kCount) == 0)
        {
            setState(0xBu);
            return finish();
        }
        return advance(idx + 1u);
    case 20: // the script's handler
    {
        const uint32_t type = g.ld32(script + 8u);
        const int16_t adjust = static_cast<int16_t>(g.ld16(type + 0x90u));
        setReg(ctx, T0, 0u);
        setReg(ctx, T1, 0u);
        args({script + static_cast<uint32_t>(static_cast<int32_t>(adjust)), name, 0u, 0u});
        callAt(g.ld32(type + 0x94u));
        return advanceReload();
    }
    case 21:
        setState(0xCu);
        return advanceReload();
    case 22: // the block table for the entries (remade unless it is the step's), then one request per block
    {
        const uint32_t old = g.ld32(kBlocks);
        if (old == 0 || old != g.ld32(step + 0x84u))
        {
            callWith(0x2022E0u, {old}); // OperatorDelete
            g.st32(kBlocks, 0u);
            const uint32_t entries = g.ld32(kCount);
            setReg(ctx, A0, 0x34u);
            if (entries != 0)
            {
                g.st32(kBlocks, callWith(0x202490u, {mult(entries, 0x34u), 2u}));
            }
            g.st32(step + 0x88u, 0u);
            g.st32(step + 0x84u, g.ld32(kBlocks));
        }
        const uint32_t k = g.ld32(step + 0x88u);
        if (static_cast<int32_t>(k) >= static_cast<int32_t>(g.ld32(kCount)))
            return advanceReload();
        const uint32_t text = callWith(0x1D66F8u, {k}); // Entry38Plus18
        callWith(kSprintf, {sp, kFormat, text, text});
        const uint32_t blocksAt = g.ld32(kBlocks);
        const uint32_t offset = mult(g.ld32(step + 0x88u), 0x34u);
        setReg(ctx, T0, 0x34u);
        setReg(ctx, T1, blocksAt);
        callWith(0x2F1020u, {g.ld32(kRequest), sp, blocksAt + offset, 0u}); // PostRequest5Named
        g.st32(step + 0x88u, g.ld32(step + 0x88u) + 1u);
        return finish();
    }
    default: // 23: the largest entry; unmarked, its name goes into the first op 7 and op 6 steps
    {
        const uint32_t best = callWith(0x1D3BC8u, {script}); // FindLargest56_6F8834
        setReg(ctx, A3, best);
        if (reg64(ctx, 2) == ~0ull)
        {
            setReg(ctx, A0, 0x34u);
            setState(0xBu);
            return finish();
        }
        const uint32_t block = mult(best, 0x34u) + g.ld32(kBlocks);
        if (g.ld32(block + 4u) == kMark)
        {
            setReg(ctx, A2, 0x38u);
            setState(8u);
            return advanceReload();
        }
        const uint32_t text = mult(best, 0x38u) + g.ld32(kEntries) + 0x18u;
        callWith(kSprintf, {sp, kFormat, text, text});
        renameStep(7u);
        renameStep(6u);
        return advanceReload();
    }
    }
}
