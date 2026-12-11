// 0x176F08 ReadSettings_176F08(zone, stream): reads a zone's settings chunk (after 0x13BF68(zone, stream);
// InitPair_1FC320 with the id at 0x6BF850; records {size, kind, value at +8}; 27-entry jump table 0x6967B0) into its
// fields: names (DuplicateString), flags (value != 0), words, floats, a 12-byte vector taken from the record's +0x38,
// two colours (kind 5: four bytes to +0xF8 and over 255 to +0xE8..+0xF4; kind 25: four bytes to +0xF8+0x10) and a
// fog amount clamped to 0..1 (to 0x338698). Seeing a colour kind (5, 25, 26) copies the chosen colour (+0xF8 when
// +0x10C is set, else +0x108) to 0x33830C -> +0x10. Seeing a fog kind (9, 10, 12-18) applies them: the fog mode +0xC0
// (0-5, table 0x696820) to SetGlobals338474 (and a scale of 0.25 for mode 3, else 1.0, to 0x3386A8), +0xE0 to
// SetGlobal33E6F4_1E48C8, Update1E48D8, +0xD0 0 / 1 / 2 to 0x3384A0 = 0 / 0 / 1, +0xCC 0-5 to a level 0x100 / 0 / 0x40 /
// 0x80 / 0xC0 / 0x100 at 0x33849C (0 otherwise), +0xD4 to 0x3384A4, 1 to 0x33869C, +0xC8 to 0x3384B0 and
// SetFlag33849C(zone, 0). Returns what that last step leaves.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x176F08, ReadSettings_176F08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t zone = arg(ctx, 0), stream = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const uint32_t reader = frame.at(0);
    const auto copy4 = [&](uint32_t to, uint32_t from) {
        for (uint32_t k = 0; k < 4; ++k)
            g.st8(to + k, g.ld8(from + k));
    };
    const auto duplicate = [&](uint32_t from) { return call(rdram, ctx, runtime, 0x206D58u, {from, 0}); }; // DuplicateString

    call(rdram, ctx, runtime, 0x13BF68u, {zone, stream});
    bool fog = false, colour = false;
    uint64_t v0 = 0;
    call(rdram, ctx, runtime, 0x1FC700u, {reader, stream, g.ld32(0x6BF850u)}); // InitPair_1FC320
    // PS2RECOMP-QUIRK: cvt.s.w / mul.s / c.lt.s go through the recompiler's FPU helpers.
    while (g.ld32(g.ld32(reader)) != 0)
    {
        const uint32_t record = g.ld32(reader), kind = g.ld32(record + 4), value = record + 8;
        const uint32_t word = g.ld32(value);
        switch (kind)
        {
        case 0: g.st32(zone + 0x4C, duplicate(value)); break;
        case 1: g.st32(zone + 0x98, duplicate(value)); break;
        case 2: g.st32(zone + 0x9C, duplicate(value)); break;
        case 3:
            g.stu64(zone + 0x8C, g.ldu64(record + 0x38));
            g.st32(zone + 0x94, g.ld32(record + 0x40));
            break;
        case 4: g.st32(zone + 0x88, word != 0); break;
        case 5:
        {
            copy4(zone + 0xF8, value);
            const float scale = fbits(0x3B808081u); // 1 / 255
            const auto channel = [&](uint32_t k) { return mul_s(cvtsw(int32_t(g.ld8(zone + 0xF8 + k))), scale); };
            const float r = channel(0), gr = channel(1), a = channel(3), b = channel(2);
            g.stf(zone + 0xE8, r);
            g.stf(zone + 0xEC, gr);
            g.stf(zone + 0xF4, a);
            g.stf(zone + 0xF0, b);
            colour = true;
            break;
        }
        case 6: g.st32(zone + 0xFC, word); break; // floats
        case 7: g.st32(zone + 0x104, word); break;
        case 8: g.st32(zone + 0x100, word); break;
        case 9: g.st32(zone + 0xC0, word); fog = true; break;
        case 10: g.st32(zone + 0xC4, word != 0); fog = true; break;
        case 11:
        {
            float amount = g.ldf(value);
            if (lt_s(amount, 0.0f))
                amount = 0.0f;
            if (lt_s(fbits(0x3F800000u), amount))
                amount = fbits(0x3F800000u);
            g.stf(0x338698u, amount);
            break;
        }
        case 12: g.st32(zone + 0xC8, word != 0); fog = true; break;
        case 13: g.st32(zone + 0xCC, word); fog = true; break;
        case 14: g.st32(zone + 0xD0, word); fog = true; break;
        case 15: g.st32(zone + 0xD4, word != 0); fog = true; break;
        case 16: g.st32(zone + 0xD8, word != 0); fog = true; break;
        case 17: g.st32(zone + 0xDC, word); fog = true; break;
        case 18: g.st32(zone + 0xE0, word != 0); fog = true; break;
        case 19: g.st32(zone + 0x54, duplicate(value)); break;
        case 20: g.st32(zone + 0x130, word); break; // floats
        case 21: g.st32(zone + 0x134, word); break;
        case 22: g.st32(zone + 0x138, word); break;
        case 23: g.st32(zone + 0x13C, word); break;
        case 24: g.st32(zone + 0x140, word); break;
        case 25: copy4(zone + 0x108, value); colour = true; break;
        case 26: g.st32(zone + 0x10C, word != 0); colour = true; break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1}); // SkipToNextChunk
        v0 = g.ld32(reader); // the end record once the walk stops (0 when it never started)
    }

    if (colour)
    {
        const uint32_t target = g.ld32(0x33830Cu) + 0x10;
        if (g.ld32(zone + 0x10C) != 0)
        {
            copy4(target, zone + 0xF8);
            v0 = 0x340000u;
        }
        else
        {
            copy4(target, zone + 0x108);
            v0 = sext(uint32_t(g.ld8(zone + 0x108)) | uint32_t(g.ld8(zone + 0x109)) << 8 |
                      uint32_t(g.ld8(zone + 0x10A)) << 16 | uint32_t(g.ld8(zone + 0x10B)) << 24);
        }
    }
    if (!fog)
    {
        setReg64(ctx, 2, v0);
        return retVoid(ctx);
    }

    float scale = fbits(0x3F800000u);
    switch (g.ld32(zone + 0xC0))
    {
    case 2: call(rdram, ctx, runtime, 0x146860u, {1, 1}); break; // SetGlobals338474
    case 3:
        scale = fbits(0x3E800000u);
        call(rdram, ctx, runtime, 0x146860u, {0, g.ld32(zone + 0xC4)});
        break;
    case 5: call(rdram, ctx, runtime, 0x146860u, {1, 0}); break;
    case 0: case 1: case 4: call(rdram, ctx, runtime, 0x146860u, {0, g.ld32(zone + 0xC4)}); break;
    default: break;
    }
    g.stf(0x3386A8u, scale);
    call(rdram, ctx, runtime, 0x1E48C8u, {g.ld32(zone + 0xE0)}); // SetGlobal33E6F4_1E48C8
    call(rdram, ctx, runtime, 0x178A00u, {zone}); // Update1E48D8
    const int32_t mode = int32_t(g.ld32(zone + 0xD0));
    if (mode == 0 || mode == 1)
        g.st32(0x3384A0u, 0);
    else if (mode == 2)
        g.st32(0x3384A0u, 1);
    static const uint32_t kLevels[6] = {0x100, 0, 0x40, 0x80, 0xC0, 0x100};
    const uint32_t level = g.ld32(zone + 0xCC) < 6 ? kLevels[g.ld32(zone + 0xCC)] : 0;
    g.st32(0x33849Cu, level);
    g.st32(0x3384A4u, g.ld32(zone + 0xD4));
    g.st32(0x33869Cu, 1);
    g.st32(0x3384B0u, g.ld32(zone + 0xC8));
    (static_cast<void>(call(rdram, ctx, runtime, 0x178A68u, {zone, 0})), retVoid(ctx)); // SetFlag33849C
}
