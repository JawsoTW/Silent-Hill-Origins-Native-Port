// 0x177E10 Construct_177E10(obj, stream): builds a zone's surface settings from its stream. After the base
// constructor (Construct_13C168) it sets the vtables (+0x34 = 0x696968, +0x3C = 0x696948), clears the world (+0x44),
// the BSP (+0xC8), the surface table (+0xC0 / count +0xC4) and, for each of three settings sets (0x28 bytes from
// +0x48: two scales, two floats, two value pointers, a word, two flags, a colour set +0x24), its pointers, word and
// colour set. The settings chunk (InitPair_1FC320 with the id at 0x6BF85C; records {size, kind, value at +8}) fills
// the sets: kinds 0-8, 9-17 and 18-26 are the same nine fields of sets 0, 1 and 2 (27-entry jump table 0x696890;
// the scales are the value / 100). The chunk with the id at 0x701A68 names files (kind 0 records, FindByKey16): a
// "rwID_WORLD" gives the world (+0x18 of the file), a "rwID_RWS" is a colour set added to the bank at 0x338668
// (AddColourSet_163568(.., 0x696878, 0, 1)) for each set whose name (+0x14) equals the file's name (StrEqual), and a
// "rwID_CBSP" gives the BSP. Then, with a world, each of its sectors (count +0x14, list +0x10) gets a surface type in
// the table: its first plugin entry's array entry 0 when that entry is a kind 1 one whose name has "surfaceType",
// else set 0's word (+0x60). Returns obj.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x177E10, Construct_177E10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), stream = arg(ctx, 1);
    const Frame frame(ctx, 0xE0);
    const uint32_t reader = frame.at(0), files = frame.at(0x10), matches = frame.at(0x20);
    const uint32_t typeAt = frame.at(0x30), nameAt = frame.at(0x34);
    g.st32(frame.at(0x38), obj + 0x5C);
    const auto next = [&](uint32_t at) {
        const uint32_t record = g.ld32(at);
        g.st32(at, record + g.ld32(record));
        call(rdram, ctx, runtime, 0x1FC320u, {at, 1}); // SkipToNextChunk
    };
    const auto strEqual = [&](uint32_t a, uint32_t b) { return call(rdram, ctx, runtime, 0x197160u, {a, b}) != 0; }; // StrEqual

    call(rdram, ctx, runtime, 0x13C168u, {obj, stream}); // Construct_13C168
    g.st32(obj + 0x34, 0x696968u);
    g.st32(obj + 0x3C, 0x696948u);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0xC8, 0);
    g.st32(obj + 0xC0, 0);
    g.st32(obj + 0xC4, 0);
    for (uint32_t k = 0; k < 3; ++k)
    {
        const uint32_t set = obj + 0x48 + 0x28 * k;
        g.st32(set + 0x10, 0);
        g.st32(set + 0x14, 0);
        g.st32(set + 0x18, 0);
        g.st32(set + 0x24, 0);
    }

    // PS2RECOMP-QUIRK: div.s goes through the recompiler's FPU helper.
    call(rdram, ctx, runtime, 0x1FC700u, {reader, stream, g.ld32(0x6BF85Cu)}); // InitPair_1FC320
    while (g.ld32(g.ld32(reader)) != 0)
    {
        const uint32_t record = g.ld32(reader), kind = g.ld32(record + 4), value = record + 8;
        if (kind < 27)
        {
            const uint32_t set = obj + 0x48 + 0x28 * (kind / 9);
            switch (kind % 9)
            {
            case 0: g.st32(set + 0x18, g.ld32(value)); break;
            case 1: g.st32(set + 0x14, value); break;
            case 2: g.stf(set + 0, div_s(g.ldf(value), fbits(0x42C80000u))); break; // / 100
            case 3: g.stf(set + 4, div_s(g.ldf(value), fbits(0x42C80000u))); break;
            case 4: g.st32(set + 8, g.ld32(value)); break; // floats
            case 5: g.st32(set + 0xC, g.ld32(value)); break;
            case 6: g.st32(set + 0x1C, g.ld32(value) != 0); break;
            case 7: g.st32(set + 0x10, value); break;
            case 8: g.st32(set + 0x20, g.ld32(value) != 0); break;
            }
        }
        next(reader);
    }

    call(rdram, ctx, runtime, 0x1FC700u, {files, stream, g.ld32(0x701A68u)}); // InitPair_1FC320
    while (g.ld32(g.ld32(files)) != 0)
    {
        const uint32_t record = g.ld32(files);
        if (g.ld32(record + 4) == 0)
        {
            const uint32_t key = record + 8;
            const uint32_t file = call(rdram, ctx, runtime, 0x2018F0u, {key, typeAt, 0, nameAt}); // FindByKey16
            if (strEqual(g.ld32(typeAt), 0x696470u)) // "rwID_WORLD"
                g.st32(obj + 0x44, g.ld32(file + 0x18));
            else if (strEqual(g.ld32(typeAt), 0x6965C0u)) // "rwID_RWS"
            {
                call(rdram, ctx, runtime, 0x3124F4u, {matches, ~0u, 0xC}); // memset
                uint32_t found = 0;
                for (uint32_t k = 0; k < 3; ++k)
                {
                    const uint32_t name = g.ld32(g.ld32(frame.at(0x38)) + 0x28 * k);
                    if (name == 0 || !strEqual(g.ld32(nameAt), name))
                        continue;
                    g.st32(matches + 4 * found, k);
                    ++found;
                }
                if (int32_t(found) > 0)
                {
                    const uint32_t colours = call(rdram, ctx, runtime, 0x163568u, {g.ld32(0x338668u), key, 0x696878u, 0, 1}); // AddColourSet_163568
                    if (colours != 0 && g.ld32(colours + 0x660) != 0)
                        for (uint32_t m = 0; m < found; ++m)
                        {
                            const uint32_t k = g.ld32(matches + 4 * m);
                            const int64_t product = int64_t(int32_t(k)) * 0x28;
                            ctx->lo = sext(uint32_t(product));
                            ctx->hi = sext(uint32_t(uint64_t(product) >> 32));
                            if (k < 3)
                                g.st32(obj + 0x6C + uint32_t(product), g.ld32(colours + 0x40));
                        }
                }
            }
            else if (strEqual(g.ld32(typeAt), 0x696540u)) // "rwID_CBSP"
                g.st32(obj + 0xC8, g.ld32(file + 0x18));
        }
        next(files);
    }

    if (const uint32_t world = g.ld32(obj + 0x44); world != 0)
        g.st32(obj + 0xC4, g.ld32(world + 0x14));
    const uint32_t table = call(rdram, ctx, runtime, 0x202490u, {g.ld32(obj + 0xC4) << 2, 2});
    g.st32(obj + 0xC0, table);
    call(rdram, ctx, runtime, 0x3124F4u, {table, 0, g.ld32(obj + 0xC4) << 2}); // memset
    // PS2RECOMP-QUIRK: blez tests the low 32 bits.
    for (int32_t k = 0; k < int32_t(g.ld32(obj + 0xC4)); ++k)
    {
        const uint32_t sector = g.ld32(g.ld32(g.ld32(obj + 0x44) + 0x10) + 4 * uint32_t(k));
        uint32_t surface = g.ld32(obj + 0x60);
        if (int32_t(call(rdram, ctx, runtime, 0x286FA8u, {sector})) > 0) // CountUsedPluginEntries_286FA8
        {
            const uint32_t entry = call(rdram, ctx, runtime, 0x286F78u, {sector, 0}); // GetTableEntry16_286F78
            const uint32_t entryKind = call(rdram, ctx, runtime, 0x287088u, {entry}); // GetField4_287088
            const uint32_t name = call(rdram, ctx, runtime, 0x287080u, {entry}); // GetField0_287080
            surface = g.ld32(obj + 0x60);
            if (entryKind == 1)
            {
                if (call(rdram, ctx, runtime, 0x317470u, {name, 0x696880u}) != 0) // strstr "surfaceType"
                    surface = call(rdram, ctx, runtime, 0x287090u, {entry, 0}); // GetArrayEntry_287090
                else
                    surface = g.ld32(obj + 0x60);
            }
        }
        g.st32(g.ld32(obj + 0xC0) + 4 * uint32_t(k), surface);
    }
    ret(ctx, obj);
}
