// 0x120200 ReadCharacterBase_120200(character, x): the base settings reader of a character, after ReadRecords_1004C8.
// Under the key
// *0x701A68: each record of kind 1 is a matrix (+8, 64 bytes) made orthonormal (func_24B6F0) and given to the method
// +0x38; each of kind 0 names a part: a blend table is loaded for it (LoadBlendTable_120B98, when *0x338BC4's +0x5B0
// is set and +0xC70 is not), and unless AddEntry_1064A0 takes it into +0xF84, ParseCommand_125C50 may make it an
// attachment: for each entry of the list +0x320 (Entry98_1A05E8, its name +0x30 found by FindEntry60ByName_101BA0)
// and each of its sub-entries (FindSubName98_1A04C8), with the three records its names give
// (FindRecordByName_125AD0),
// a new attachment object (func_2023C0 0xB0 bytes, InitObject1500B0) at +0xF00 + 12 * n gets the sub-entry's
// values; up to four (entry, records) are kept on the stack and their records removed afterwards (RemovePairFromSlot
// _102890 / RemoveRecord60Item_1034B0). Under *0x6B4660 the kinds set flags and values (+0xC74.., +0xD18, +0xDD8,
// +0xE14.., names by FindEntry38ByName_10F398, func_1FF380 with type "CCharacterBehavi..." at 0x68BDD0). Then
// MakeShadow_120E10 unless +0xC00,
// and kind 7 under *0x6BEE88 gives +0xD14. Returns the last record walk's cursor (0 for none).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x120200, ReadCharacterBase_120200, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x220);
    const uint32_t cursor = frame.at(0), matrix = frame.at(0x10), made = frame.at(0x50);
    const uint32_t table = frame.at(0x10), entry = frame.at(0x90), entryName = frame.at(0xC0);
    const uint32_t list = obj + 0x320;
    g.st32(frame.at(0x130), x);
    // the records func_1FC700 finds under a key, one by one (func_1FC320 to the next)
    auto walk = [&](uint32_t key, auto &&body) {
        call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, key});
        uint32_t v0 = g.ld32(g.ld32(cursor));
        while (g.ld32(g.ld32(cursor)) != 0)
        {
            body(g.ld32(cursor));
            const uint32_t r = g.ld32(cursor);
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
            v0 = g.ld32(cursor);
        }
        return v0;
    };
    auto isSet = [&](uint32_t r) { return g.ld32(r + 8) != 0 ? 1u : 0u; };

    call(rdram, ctx, runtime, 0x1004C8u, {obj, x});

    // kind 1: a matrix, made orthonormal, for the method +0x38
    walk(g.ld32(0x701A68u), [&](uint32_t r) {
        if (g.ld32(r + 4) != 1)
            return;
        for (uint32_t o = 0; o < 0x40; o += 8)
            g.stu64(matrix + o, g.ldu64(r + 8 + o));
        setReg64(ctx, 7, g.ldu64(r + 0x38));
        setReg64(ctx, 8, g.ldu64(r + 0x40));
        call(rdram, ctx, runtime, 0x24B6F0u, {made, matrix});
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
        const uint32_t fn = g.ld32(vtable + 0x3C);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {obj + delta, made});
    });

    // kind 0: a part's name
    walk(g.ld32(0x701A68u), [&](uint32_t r) {
        if (g.ld32(r + 4) != 0)
            return;
        const uint32_t name = r + 8;
        if (g.ld32(g.ld32(0x338BC4u) + 0x5B0) != 0 && g.ld32(obj + 0xC70) == 0)
            call(rdram, ctx, runtime, 0x120B98u, {obj, name});
        if (call(rdram, ctx, runtime, 0x1064A0u, {obj + 0xF84, name}) != 0)
            return;
        if (call(rdram, ctx, runtime, 0x125C50u, {obj, name}) == 0)
            return;

        // the attachments: up to four (entry, record, record, record) kept in the table (+0 = entry, -1 for free)
        g.st32(frame.at(0x148), table);
        g.st32(frame.at(0x14C), list);
        uint32_t attached = 0;
        for (int row = 3; row >= 0; --row)
            g.st32(table + 0x10 * row, 0xFFFFFFFFu);
        g.st32(frame.at(0x134), g.ld32(g.ld32(list + 0x804)));
        auto count = [&] { return static_cast<int32_t>(g.ld32(frame.at(0x134))); };
        for (int32_t i = 0; i < count(); i = static_cast<int32_t>(g.ld32(frame.at(0x140))))
        {
            const uint32_t from = call(rdram, ctx, runtime, 0x1A05E8u, {list, static_cast<uint32_t>(i)});
            g.st32(frame.at(0x140), static_cast<uint32_t>(i + 1));
            for (uint32_t o = 0; o < 0x98; o += 8)
                g.stu64(entry + o, g.ldu64(from + o));
            g.st32(frame.at(0x138), 1);
            uint32_t sub = call(rdram, ctx, runtime, 0x1A04C8u, {list, 0, 0, static_cast<uint32_t>(i)});
            const uint32_t id = call(rdram, ctx, runtime, 0x101BA0u, {obj, entryName});
            if (id == 0xFFFFFFFFu || sub == 0)
                continue;
            do
            {
                g.st32(frame.at(0x144), g.ld32(frame.at(0x138)) + 1);
                const uint32_t first = call(rdram, ctx, runtime, 0x125AD0u, {obj, sub, id});
                const uint32_t second = call(rdram, ctx, runtime, 0x125AD0u, {obj, sub + 0x20, id});
                const uint32_t third = call(rdram, ctx, runtime, 0x125AD0u, {obj, sub + 0x40, id});
                if (first != 0xFFFF && second != 0xFFFF)
                {
                    g.st32(frame.at(0x13C), 0);
                    const uint32_t slot = obj + 0xF00 + 12 * attached;
                    const uint32_t block = call(rdram, ctx, runtime, 0x2023C0u, {0xB0, 2});
                    g.st32(slot + 8, call(rdram, ctx, runtime, 0x1500B0u, {block}));
                    call(rdram, ctx, runtime, 0x1A0630u, {list, slot, static_cast<uint32_t>(i)});
                    g.st32(obj + 0xF50, g.ld32(obj + 0xF50) + 1);
                    const uint32_t word = call(rdram, ctx, runtime, 0x103448u, {obj, second, id});
                    if (third != 0xFFFF)
                        g.st32(frame.at(0x13C), call(rdram, ctx, runtime, 0x103448u, {obj, third, id}));
                    attached = (attached + 1) & 0xFF;
                    // kept in the table: stop at this entry, or take the first free row
                    if (id != g.ld32(table))
                        for (uint32_t row = table; row < table + 0x40; row += 0x10)
                        {
                            if (g.ld32(row) == 0xFFFFFFFFu)
                            {
                                g.st32(row, id);
                                g.st32(row + 0xC, third);
                                g.st32(row + 8, second);
                                g.st32(row + 4, first);
                                break;
                            }
                            if (row + 0x10 < table + 0x40 && g.ld32(row + 0x10) == id)
                                break;
                        }
                    g.st32(slot, first);
                    const uint32_t att = g.ld32(slot + 8);
                    g.st32(slot + 4, g.ld32(sub + 0xA0));
                    g.st32(att, word);
                    g.st32(att + 4, g.ld32(frame.at(0x13C)));
                    const uint32_t copies[][2] = {{0xA8, 0x3C}, {0xB0, 0x44}, {0xB4, 0x48}, {0xA4, 0x38}, {0xAC, 0x4C},
                                                  {0xB8, 0x50}, {0xC8, 0x60}, {0xBC, 0x54}, {0xC0, 0x58}, {0xC4, 0x34}};
                    for (const auto &c : copies)
                        g.st32(att + c[1], g.ld32(sub + c[0]));
                    g.st32(att + 0x74, g.ld16(sub + 0xCC));
                    g.st32(att + 0x94, (g.ld32(sub + 0xCC) & 0xFFFF0000u) != 0 ? 1u : 0u);
                    g.st32(att + 0x64, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, sub + 0x60}));
                    g.st32(att + 0x68, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, sub + 0x80}));
                    const uint32_t bits = g.ld32(sub + 0xD8);
                    g.st32(att + 0x98, bits & 1);
                    g.st32(att + 0x9C, static_cast<uint32_t>(static_cast<int32_t>(g.ld32(sub + 0xD8)) >> 1) & 1);
                    g.st32(att + 0xA0, static_cast<uint32_t>(static_cast<int32_t>(g.ld32(sub + 0xD8)) >> 2) & 1);
                }
                const uint32_t index = g.ld32(frame.at(0x138));
                g.st32(frame.at(0x138), g.ld32(frame.at(0x144)));
                sub = call(rdram, ctx, runtime, 0x1A04C8u, {list, 0, index, static_cast<uint32_t>(i)});
            } while (sub != 0);
        }

        // the kept records go again
        for (uint32_t row = table; row < table + 0x40; row += 0x10)
        {
            const uint32_t id = g.ld32(row);
            if (id == 0xFFFFFFFFu)
                continue;
            const uint32_t second = g.ld32(row + 8);
            if (second != 0xFFFF && second != g.ld32(row + 4))
            {
                if (g.ld32(row + 0xC) != 0xFFFF)
                    call(rdram, ctx, runtime, 0x102890u, {obj, second, g.ld32(row + 0xC), id});
                else
                    call(rdram, ctx, runtime, 0x1034B0u, {obj, second, id});
            }
            else if (g.ld32(row + 0xC) != 0xFFFF)
                call(rdram, ctx, runtime, 0x1034B0u, {obj, g.ld32(row + 0xC), g.ld32(row)});
        }
    });

    // flags and values
    walk(g.ld32(0x6B4660u), [&](uint32_t r) {
        switch (g.ld32(r + 4))
        {
        case 0: g.st32(obj + 0xE14, g.ld32(r + 8)); break;
        case 1: g.st32(obj + 0xC9C, g.ld32(r + 8) == 0 ? 1u : 0u); break;
        case 2: g.st32(obj + 0xE84, isSet(r)); break;
        case 4: g.st32(obj + 0xD18, g.ld32(r + 8)); break;
        case 5: g.st32(obj + 0xC74, isSet(r)); break;
        case 6: g.st32(obj + 0xC78, isSet(r)); break;
        case 8:
            g.st32(obj + 0xBD8, g.ld32(r + 8));
            if (g.ld32(obj + 0x44) == 2)
                g.st32(obj + 0xBDC, g.ld32(r + 8));
            break;
        case 9: g.st32(obj + 0xEB8, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, r + 8})); break;
        case 0xA: g.st32(obj + 0xEBC, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, r + 8})); break;
        case 0xB: g.st32(obj + 0xEC0, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, r + 8})); break;
        case 0xC: g.st32(obj + 0xEC4, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, r + 8})); break;
        case 0xD: g.st32(obj + 0xC90, isSet(r)); break;
        case 0xE: g.st32(obj + 0xE24, g.ld32(r + 8)); break;
        case 0xF: g.st32(obj + 0xCA4, g.ld32(r + 8)); break;
        case 0x10: g.st32(obj + 0xDD8, g.ld32(r + 8)); break;
        case 0x11: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xBF0, r + 8, 0x68BDD0u}); break;
        case 0x12: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xBF8, r + 8, 0x68BDD0u}); break;
        case 0x13: g.st32(obj + 0xC98, isSet(r)); break;
        case 0x14:
            if (g.ld32(obj + 0xF6C) != 0)
                call(rdram, ctx, runtime, 0x1411D0u, {g.ld32(obj + 0xF6C), isSet(r)});
            break;
        case 0x15:
            if (g.ld32(obj + 0xEAC) != 0)
            {
                ctx->f[12] = g.ldf(r + 8);
                ctx->f[13] = ctx->f[12];
                call(rdram, ctx, runtime, 0x1672F0u, {g.ld32(obj + 0xEAC)});
            }
            break;
        default:
            break;
        }
    });
    if (g.ld32(obj + 0xC00) == 0)
        call(rdram, ctx, runtime, 0x120E10u, {obj, x});

    // kind 7: +0xD14
    ret(ctx, walk(g.ld32(0x6BEE88u), [&](uint32_t r) {
        if (g.ld32(r + 4) == 7)
            g.st32(obj + 0xD14, g.ld32(r + 8));
    }));
}
