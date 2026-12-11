// 0x12D9E8 ReadCharacterSettings_12D9E8(character, x): reads a character's settings after the base reader
// func_120200. The records found under the
// key *0x6B4748 each set one value by kind (jump table 0x68DAE0): floats at +0x1944.., +0x1508.., +0x19A8..,
// +0x1A08.., +0x1AC4..+0x1AF0, +0x1B0C..+0x1B44, +0x1BD0..; names given to func_1FF380 at +0x1630..+0x16B8 (type
// "return RwReal") and +0x14C4 ("RwMatrix*"); entries looked up by name (FindEntry38ByName_10F398 in +0x310) at
// +0x14D8, +0x14E8, +0x1504, +0x1514, +0x1AF4, +0x1AF8; angles in degrees with their cosines (+0x1928, +0x1930);
// the cosine of half angles into the object at *0x338AC0. Then kind 8 under *0x6B4660 gives +0xBD8, and each
// record of kind 0 under *0x701A68 goes to the method +0x2B8. After FindTargets_137D50 and _138B78, the values
// +0x130..+0x140 of the object at +0xC replace +0x1AC0 (and +0x1ABC), +0x1AD0, +0x1AD4, +0x1AC4, +0x1AC8 where
// they are not below 0. Returns the object at +0xC.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's
// c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x12D9E8, ReadCharacterSettings_12D9E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t cursor = frame.at(0);
    auto record = [&] { return g.ld32(cursor); };
    auto next = [&] {
        const uint32_t r = record();
        g.st32(cursor, r + g.ld32(r));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    };
    auto copyFloat = [&](uint32_t off) { g.stf(obj + off, g.ldf(record() + 8)); };
    auto setName = [&](uint32_t off, uint32_t type) {
        call(rdram, ctx, runtime, 0x1FF380u, {obj + off, record() + 8, type});
    };
    // an angle in degrees: kept as it is, with its cosine beside it
    auto angle = [&](uint32_t off, uint32_t cosOff) {
        const float degrees = g.ldf(record() + 8);
        g.stf(obj + off, degrees);
        ctx->f[12] = FPU_MUL_S(degrees, asFloat(0x3C8EFA33u)); // pi / 180
        call(rdram, ctx, runtime, 0x26C3A0u, {});
        g.stf(obj + cosOff, ctx->f[0]);
    };
    // the cosine of half an angle in degrees, into the shared object at *0x338AC0
    auto halfAngle = [&](uint32_t off) {
        const uint32_t shared = g.ld32(0x338AC0u);
        ctx->f[12] = FPU_MUL_S(g.ldf(record() + 8), asFloat(0x3C0EFA35u)); // pi / 360
        call(rdram, ctx, runtime, 0x26C3A0u, {});
        g.stf(shared + off, ctx->f[0]);
    };

    call(rdram, ctx, runtime, 0x120200u, {obj, x});

    // the settings records: each kind +4 sets one value from the data at +8
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4748u)});
    while (g.ld32(record()) != 0)
    {
        const uint32_t r = record();
        switch (g.ld32(r + 4)) // the jump table at 0x68DAE0
        {
        case 0:
            copyFloat(0x1944);
            break;
        case 1:
            copyFloat(0x1948);
            break;
        case 4:
            copyFloat(0x194C);
            break;
        case 5:
            g.st32(obj + 0x14E8, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, r + 8}));
            break;
        case 6:
            g.st32(obj + 0x14D8, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, r + 8}));
            break;
        case 7:
            copyFloat(0x14D4);
            break;
        case 8:
            g.stf(obj + 0x14D0, FPU_CVT_S_W(g.ld32(r + 8))); // a whole number, kept as a float
            break;
        case 9:
        case 10:
            angle(0x1928, 0x192C);
            break;
        case 11:
            angle(0x1930, 0x1934);
            break;
        case 12:
            setName(0x1630, 0x68DAC8u); // "return RwReal"
            break;
        case 13:
            setName(0x1638, 0x68DAC8u); // "return RwReal"
            break;
        case 14:
            setName(0x1640, 0x68DAC8u); // "return RwReal"
            break;
        case 15:
            setName(0x1648, 0x68DAC8u); // "return RwReal"
            break;
        case 16:
            setName(0x1650, 0x68DAC8u); // "return RwReal"
            break;
        case 17:
            setName(0x1658, 0x68DAC8u); // "return RwReal"
            break;
        case 18:
            setName(0x1660, 0x68DAC8u); // "return RwReal"
            break;
        case 19:
            setName(0x1698, 0x68DAC8u); // "return RwReal"
            break;
        case 20:
            setName(0x1668, 0x68DAC8u); // "return RwReal"
            break;
        case 21:
            setName(0x1670, 0x68DAC8u); // "return RwReal"
            break;
        case 22:
            setName(0x1678, 0x68DAC8u); // "return RwReal"
            break;
        case 23:
            setName(0x1680, 0x68DAC8u); // "return RwReal"
            break;
        case 24:
            setName(0x1688, 0x68DAC8u); // "return RwReal"
            break;
        case 25:
            setName(0x1690, 0x68DAC8u); // "return RwReal"
            break;
        case 26:
            setName(0x16A0, 0x68DAC8u); // "return RwReal"
            break;
        case 27:
            setName(0x16A8, 0x68DAC8u); // "return RwReal"
            break;
        case 28:
            setName(0x16B0, 0x68DAC8u); // "return RwReal"
            break;
        case 29:
            setName(0x16B8, 0x68DAC8u); // "return RwReal"
            break;
        case 38:
            setName(0x14C4, 0x68D8A0u); // "RwMatrix*"
            break;
        case 39:
            g.st32(obj + 0x1504, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, r + 8}));
            break;
        case 40:
            copyFloat(0x1508);
            break;
        case 41:
            copyFloat(0x150C);
            break;
        case 42:
            copyFloat(0x1510);
            break;
        case 43:
            g.st32(obj + 0x1514, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, r + 8}));
            break;
        case 44:
            copyFloat(0x1518);
            break;
        case 45:
            copyFloat(0x151C);
            break;
        case 46:
            copyFloat(0x1520);
            break;
        case 47:
            g.stf(g.ld32(0x338AC0u) + 0x128, g.ldf(r + 8));
            break;
        case 48:
            halfAngle(0x12C);
            break;
        case 49:
            halfAngle(0x130);
            break;
        case 50:
            copyFloat(0x19A8);
            break;
        case 51:
            copyFloat(0x19AC);
            break;
        case 52:
            copyFloat(0x19B0);
            break;
        case 53:
            copyFloat(0x19B4);
            break;
        case 54:
            copyFloat(0x19B8);
            break;
        case 55:
            copyFloat(0x19BC);
            break;
        case 56:
            copyFloat(0x19C0);
            break;
        case 57:
            copyFloat(0x1A08);
            break;
        case 58:
            copyFloat(0x1A0C);
            break;
        case 59:
            copyFloat(0x1A10);
            break;
        case 60:
            copyFloat(0x1A14);
            break;
        case 61:
            copyFloat(0x1A18);
            break;
        case 62:
            copyFloat(0x1A1C);
            break;
        case 63:
            copyFloat(0x1A20);
            break;
        case 64:
            copyFloat(0x1ABC);
            copyFloat(0x1AC0);
            break;
        case 65:
            copyFloat(0x1AD0);
            break;
        case 66:
            copyFloat(0x1AD4);
            break;
        case 67:
            copyFloat(0x1AD8);
            break;
        case 68:
            copyFloat(0x1ADC);
            break;
        case 69:
            copyFloat(0x1AC4);
            break;
        case 70:
            copyFloat(0x1AC8);
            break;
        case 71:
            copyFloat(0x1AE0);
            break;
        case 72:
            g.st32(obj + 0x1B2C, g.ld32(r + 8));
            break;
        case 73:
            copyFloat(0x1B3C);
            break;
        case 74:
            copyFloat(0x1B40);
            break;
        case 75:
            copyFloat(0x1B44);
            break;
        case 76:
            copyFloat(0x1B34);
            break;
        case 77:
            copyFloat(0x1B38);
            break;
        case 78:
            copyFloat(0x1AE4);
            break;
        case 79:
            copyFloat(0x1AE8);
            break;
        case 80:
            copyFloat(0x1AEC);
            break;
        case 81:
            copyFloat(0x1AF0);
            break;
        case 82:
            g.st32(obj + 0x1AF4, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, r + 8}));
            break;
        case 83:
            g.st32(obj + 0x1AF8, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, r + 8}));
            break;
        case 84:
            copyFloat(0x1B1C);
            break;
        case 85:
            copyFloat(0x1B20);
            break;
        case 86:
            copyFloat(0x1B24);
            break;
        case 87:
            copyFloat(0x1B0C);
            break;
        case 88:
            copyFloat(0x1B10);
            break;
        case 89:
            copyFloat(0x1B14);
            break;
        case 90:
            copyFloat(0x1B18);
            break;
        case 93:
            copyFloat(0x1954);
            break;
        case 94:
            copyFloat(0x1BD0);
            break;
        case 95:
            copyFloat(0x1BD4);
            break;
        case 96:
            copyFloat(0x1BD8);
            break;
        case 97:
            copyFloat(0x1BDC);
            break;
        case 98:
            copyFloat(0x1BE0);
            break;
        default: // kinds 2, 3, 30-37, 91, 92 and above 98 are not read here
            break;
        }
        next();
    }

    // the records under the second key: kind 8 gives +0xBD8
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4660u)});
    while (g.ld32(record()) != 0)
    {
        const uint32_t r = record();
        if (g.ld32(r + 4) == 8)
            g.stf(obj + 0xBD8, g.ldf(r + 8));
        next();
    }

    // the records under the third key: each of kind 0 goes to the object's method at +0x2B8
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x701A68u)});
    while (g.ld32(record()) != 0)
    {
        const uint32_t r = record();
        if (g.ld32(r + 4) == 0)
        {
            const uint32_t extra = g.ld32(obj + 0xE4) != 0 ? g.ld32(obj + 0xD8) : 0;
            const uint32_t vtable = g.ld32(obj + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x2B8));
            const uint32_t method = g.ld32(vtable + 0x2BC);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, method);
            call(rdram, ctx, runtime, method, {obj + delta, r + 8, extra});
        }
        next();
    }

    call(rdram, ctx, runtime, 0x137D50u, {obj, x});
    call(rdram, ctx, runtime, 0x138B78u, {obj, x});

    // values the linked object +0xC gives (those not below 0) win over the records
    const uint32_t linked = g.ld32(obj + 0xC);
    auto take = [&](uint32_t from, uint32_t to) {
        const float v = g.ldf(linked + from);
        const float kept = setCC(ctx, FPU_C_LE_S(0.0f, v)) ? v : g.ldf(obj + to);
        g.stf(obj + to, kept);
        return kept;
    };
    g.stf(obj + 0x1ABC, take(0x130, 0x1AC0));
    take(0x134, 0x1AD0);
    take(0x138, 0x1AD4);
    take(0x13C, 0x1AC4);
    ctx->f[0] = take(0x140, 0x1AC8);
    ctx->f[1] = 0.0f;
    ret(ctx, linked);
}
