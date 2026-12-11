// 0x18C200 ReadSettings_18C200(item, stream): reads an item's settings chunks. After 0x13BF68(item, stream) it walks
// the records of the stream's settings chunk (InitPair_1FC320 with the id at 0x6CBD70; records {size, kind, value at
// +8}; SkipToNextChunk after each). Kinds 0-36 set one field: words, pointers to the value, flags (value != 0),
// floats, counts where 0 means 999999 (kinds 16 and 18), a colour (kind 23: four bytes over 255 to +0xD4..+0xE0)
// and a level (kind 34: value + 1 when below 14). Then it walks the chunk with the id at 0x701A68: a kind 0 record
// names a file key (FindByKey16) whose type equals the string at 0x699138 (StrEqual), and that file's +0x18 goes to
// item+0x6C. Returns the end record of the second walk (0 when it was empty).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x18C200, ReadSettings_18C200, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0), stream = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t reader = frame.at(0), keys = frame.at(0x10), type = frame.at(0x30);
    const auto next = [&](uint32_t at) {
        const uint32_t record = g.ld32(at);
        g.st32(at, record + g.ld32(record));
        call(rdram, ctx, runtime, 0x1FC320u, {at, 1}); // SkipToNextChunk
    };

    call(rdram, ctx, runtime, 0x13BF68u, {item, stream});
    call(rdram, ctx, runtime, 0x1FC700u, {reader, stream, g.ld32(0x6CBD70u)}); // InitPair_1FC320
    while (g.ld32(g.ld32(reader)) != 0)
    {
        const uint32_t record = g.ld32(reader), kind = g.ld32(record + 4), value = record + 8;
        const uint32_t word = g.ld32(value);
        const auto countOr999999 = [&](uint32_t to) { g.st32(item + to, word != 0 ? word : 999999u); };
        switch (kind)
        {
        case 0: g.st32(item + 0x44, word); break;
        case 1: g.st32(item + 0x48, word); break;
        case 2: g.st32(item + 0x4C, value); break;
        case 3: g.st32(item + 0x50, value); break;
        case 4: g.st32(item + 0x54, value); break;
        case 5: g.st32(item + 0x58, value); break;
        case 6: g.st32(item + 0x5C, value); break;
        case 7: g.st32(item + 0x70, word != 0); break;
        case 8: g.st32(item + 0x74, word != 0); break;
        case 9: g.st32(item + 0x78, word != 0); break;
        case 10: g.st32(item + 0x7C, word != 0); break;
        case 11: g.st32(item + 0x80, word != 0); break;
        case 12: g.st32(item + 0x84, word); break;
        case 13: g.st32(item + 0x88, word); break;
        case 14: g.st32(item + 0x8C, word); break;
        case 15: g.st32(item + 0x90, word); break;
        case 16: countOr999999(0x94); break;
        case 17: g.st32(item + 0x98, word); break; // a float
        case 18: countOr999999(0x9C); break;
        case 19: g.st32(item + 0xA0, word); break;
        case 20: g.st32(item + 0xA4, value); break;
        case 21: g.st32(item + 0xE4, word != 0); break;
        case 22: g.st32(item + 0xC8, word); break;
        case 23:
        {
            // PS2RECOMP-QUIRK: cvt.s.w / mul.s go through the recompiler's FPU helpers.
            const float scale = fbits(0x3B808081u); // 1 / 255
            const float r = mul_s(cvtsw(int32_t(g.ld8(value))), scale);
            const float gr = mul_s(cvtsw(int32_t(g.ld8(value + 1))), scale);
            const float a = mul_s(cvtsw(int32_t(g.ld8(value + 3))), scale);
            const float b = mul_s(cvtsw(int32_t(g.ld8(value + 2))), scale);
            g.stf(item + 0xD4, r);
            g.stf(item + 0xD8, gr);
            g.stf(item + 0xE0, a);
            g.stf(item + 0xDC, b);
            break;
        }
        case 24: g.st32(item + 0xB4, word); break; // floats
        case 25: g.st32(item + 0xB8, word); break;
        case 26: g.st32(item + 0xC4, word); break;
        case 27: g.st32(item + 0xBC, word); break;
        case 28: g.st32(item + 0xC0, word); break;
        case 29: g.st32(item + 0xA8, value); break;
        case 30: g.st32(item + 0xAC, value); break;
        case 31: g.st32(item + 0xB0, value); break;
        case 32: g.st32(item + 0xCC, word); break; // floats
        case 33: g.st32(item + 0xD0, word); break;
        case 34:
            if (word < 14)
                g.st32(item + 0xE8, word + 1);
            break;
        case 36: g.st32(item + 0x60, value); break;
        default: break; // 35 and unknown kinds
        }
        next(reader);
    }

    call(rdram, ctx, runtime, 0x1FC700u, {keys, stream, g.ld32(0x701A68u)}); // InitPair_1FC320
    if (g.ld32(g.ld32(keys)) == 0)
        return ret(ctx, 0);
    do
    {
        const uint32_t record = g.ld32(keys);
        if (g.ld32(record + 4) == 0)
        {
            g.st32(type, 0);
            const uint32_t file = call(rdram, ctx, runtime, 0x2018F0u, {record + 8, type, 0, 0}); // FindByKey16
            if (file != 0 && g.ld32(type) != 0 &&
                call(rdram, ctx, runtime, 0x197160u, {0x699138u, g.ld32(type)}) != 0) // StrEqual
                g.st32(item + 0x6C, g.ld32(file + 0x18));
        }
        next(keys);
    } while (g.ld32(g.ld32(keys)) != 0);
    ret(ctx, g.ld32(keys));
}
