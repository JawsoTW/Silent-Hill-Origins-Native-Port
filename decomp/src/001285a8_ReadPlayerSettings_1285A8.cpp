// 0x1285A8 ReadPlayerSettings_1285A8(player, x): reads the player's settings after the records reader
// ReadRecords_187F28 and the base reader
// ReadCharacterBase_120200 (on +0x40). The records under the key *0x6B4670 each set one value by kind (jump table
// 0x68C7F0): floats and words at +0x27B4..+0x28EC, +0x2BBC..+0x2BE0, +0x2D24..+0x2D70; flags (data not 0) such as
// +0x2840, +0x28A8, +0x2D84; angles in degrees kept as cosines (+0x27A8, +0x27AC, +0x27B0, +0x27E0, +0x27FC, +0x2818,
// +0x2D44) or in radians (+0x278C); names given to Call1FEB08Then1FE690_1FF380 at +0x29CC..+0x2A1C (type "return
// RwReal") and +0x2D74 ("RwUInt32", then registered on +0x78 through Call1FECD8IfNot701A70_1FF260); +0x2CF4 keeps the
// data itself and +0x2D68 an entry found by name in +0x350. Under *0x6BEE88 (jump table 0x68C940): the behaviours
// +0xC30 / +0xC38 ("CCharacterBehaviour*"), +0x27A0, a copied string at +0x27A4 (the old one freed), and duplicated
// strings at +0x2C30, +0x28C4, +0x28C8; each of these records sets +0x1500. Under *0x6BEE90 (any record sets +0x2C50
// = x): kind 0 keeps its data at +0x2C6C, kinds 1 / 2 name +0x2D48 / +0x2D50, kind 3 with data not 0 walks the body's
// children (ForEachChild_13BBC0) and sets +0x2D7C. Under *0x6B47BC, kind 0 keeps its data at +0x2C70. With +0x1500
// set
// the body's children are walked at the end.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s
// does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1285A8, ReadPlayerSettings_1285A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0xD0);
    const float kDegToRad = asFloat(0x3C8EFA35u); // pi / 180
    // the records under one key, with a cursor on the stack: +0 size, +4 kind, +8 data
    auto first = [&](uint32_t cursor, uint32_t key) { call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, key}); };
    auto more = [&](uint32_t cursor) { return g.ld32(g.ld32(cursor)) != 0; };
    auto next = [&](uint32_t cursor) {
        const uint32_t r = g.ld32(cursor);
        g.st32(cursor, r + g.ld32(r));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    };
    auto setName = [&](uint32_t off, uint32_t type) {
        call(rdram, ctx, runtime, 0x1FF380u, {self + off, g.ld32(frame.at(0)) + 8, type});
    };
    auto copyFloat = [&](uint32_t off) { g.stf(self + off, g.ldf(g.ld32(frame.at(0)) + 8)); };
    auto copyWord = [&](uint32_t off) { g.st32(self + off, g.ld32(g.ld32(frame.at(0)) + 8)); };
    auto copyFlag = [&](uint32_t off) { g.st32(self + off, g.ld32(g.ld32(frame.at(0)) + 8) != 0); };
    // an angle in degrees, kept as its cosine
    auto cosine = [&](uint32_t off) {
        ctx->f[12] = FPU_MUL_S(g.ldf(g.ld32(frame.at(0)) + 8), kDegToRad);
        call(rdram, ctx, runtime, 0x26C3A0u, {});
        g.stf(self + off, ctx->f[0]);
    };

    call(rdram, ctx, runtime, 0x187F28u, {self, x});
    call(rdram, ctx, runtime, 0x120200u, {self + 0x40, x});

    // the settings records: each kind +4 sets one value from the data at +8
    const uint32_t settings = frame.at(0);
    first(settings, g.ld32(0x6B4670u));
    while (more(settings))
    {
        const uint32_t r = g.ld32(settings);
        switch (g.ld32(r + 4)) // the jump table at 0x68C7F0
        {
        case 0:
            g.stf(self + 0x278C, FPU_MUL_S(g.ldf(r + 8), kDegToRad)); // kept in radians
            break;
        case 1:
            setName(0x29CC, 0x68C7B0u); // "return RwReal"
            break;
        case 2:
            setName(0x29D4, 0x68C7B0u); // "return RwReal"
            break;
        case 3:
            setName(0x29DC, 0x68C7B0u); // "return RwReal"
            break;
        case 4:
            setName(0x29E4, 0x68C7B0u); // "return RwReal"
            break;
        case 5:
            setName(0x29EC, 0x68C7B0u); // "return RwReal"
            break;
        case 6:
            setName(0x29FC, 0x68C7B0u); // "return RwReal"
            break;
        case 7:
            setName(0x2A04, 0x68C7B0u); // "return RwReal"
            break;
        case 8:
            setName(0x2A0C, 0x68C7B0u); // "return RwReal"
            break;
        case 9:
            setName(0x2A14, 0x68C7B0u); // "return RwReal"
            break;
        case 10:
            setName(0x2A1C, 0x68C7B0u); // "return RwReal"
            break;
        case 11:
            copyWord(0x2BBC);
            break;
        case 12:
            copyWord(0x2BC0);
            break;
        case 13:
            copyFlag(0x2C60);
            break;
        case 14:
            cosine(0x27A8);
            break;
        case 15:
            copyFloat(0x27B4);
            break;
        case 16:
            copyFloat(0x27C0);
            break;
        case 17:
            copyFloat(0x27CC);
            break;
        case 18:
            cosine(0x27AC);
            break;
        case 19:
            copyFloat(0x27B8);
            break;
        case 20:
            copyFloat(0x27C4);
            break;
        case 21:
            copyFloat(0x27D0);
            break;
        case 22:
            cosine(0x27B0);
            break;
        case 23:
            copyFloat(0x27BC);
            break;
        case 24:
            copyFloat(0x27C8);
            break;
        case 25:
            copyFloat(0x27D4);
            break;
        case 26:
            copyFloat(0x27D8);
            break;
        case 27:
            copyFloat(0x28C0);
            break;
        case 28:
            copyFlag(0x2840);
            break;
        case 29:
            copyFlag(0x28A8);
            break;
        case 30:
            copyFlag(0x27DC);
            break;
        case 31:
            cosine(0x27E0);
            break;
        case 32:
            copyFloat(0x27E4);
            break;
        case 33:
            copyFloat(0x27E8);
            break;
        case 34:
            copyFloat(0x27EC);
            break;
        case 35:
            copyFloat(0x27F0);
            break;
        case 36:
            copyFlag(0x27F8);
            break;
        case 37:
            cosine(0x27FC);
            break;
        case 38:
            copyFloat(0x2800);
            break;
        case 39:
            copyFloat(0x2804);
            break;
        case 40:
            copyFloat(0x2808);
            break;
        case 41:
            copyFloat(0x280C);
            break;
        case 42:
            copyFlag(0x2814);
            break;
        case 43:
            cosine(0x2818);
            break;
        case 44:
            copyFloat(0x281C);
            break;
        case 45:
            copyFloat(0x2820);
            break;
        case 46:
            copyFloat(0x2824);
            break;
        case 47:
            copyFloat(0x2828);
            break;
        case 48:
            copyFloat(0x2830);
            break;
        case 49:
            copyFloat(0x2834);
            break;
        case 50:
            copyFloat(0x2838);
            break;
        case 51:
            copyFloat(0x283C);
            break;
        case 52:
            copyFloat(0x2BD0);
            break;
        case 53:
            copyFloat(0x2BD4);
            break;
        case 54:
            copyFloat(0x2BD8);
            break;
        case 55:
            copyFloat(0x2BDC);
            break;
        case 56:
            copyWord(0x2BE0);
            break;
        case 57:
            copyFlag(0x2D60);
            break;
        case 58:
            copyFloat(0x2D64);
            break;
        case 59:
            copyWord(0x28D0);
            break;
        case 60:
            copyWord(0x28CC);
            break;
        case 61:
            copyFloat(0x28DC);
            break;
        case 62:
            copyFloat(0x28E0);
            break;
        case 63:
            copyFloat(0x28E4);
            break;
        case 64:
            copyFloat(0x28D4);
            break;
        case 65:
            copyFloat(0x28D8);
            break;
        case 66:
            copyFloat(0x28E8);
            break;
        case 67:
            copyFloat(0x28EC);
            break;
        case 68:
            g.st32(self + 0x2CF4, r + 8); // the data itself
            break;
        case 69:
            g.st32(self + 0x2D04, 0);
            g.st32(self + 0x2D08, 0);
            g.st32(self + 0x2D00, 0);
            copyFloat(0x2D08);
            break;
        case 70:
            copyFlag(0x2D28);
            break;
        case 71:
            copyWord(0x2D24);
            break;
        case 72:
            copyFlag(0x2D1C);
            break;
        case 73:
            copyWord(0x2D30);
            break;
        case 74:
            copyFloat(0x2D38);
            break;
        case 75:
            copyFloat(0x2D3C);
            break;
        case 76:
            copyFloat(0x2D34);
            break;
        case 77:
            copyFloat(0x2D40);
            break;
        case 78:
            {
                const float degrees = g.ldf(r + 8);
                ctx->f[12] = FPU_MUL_S(degrees, kDegToRad);
                g.stf(self + 0x2D44, degrees);
                call(rdram, ctx, runtime, 0x26C3A0u, {});
                g.stf(self + 0x2D44, ctx->f[0]);
                break;
            }
        case 79:
            g.st32(self + 0x2D68, call(rdram, ctx, runtime, 0x10F398u, {self + 0x350, r + 8}));
            break;
        case 80:
            setName(0x2D74, 0x68C7C0u); // "RwUInt32"
            call(rdram, ctx, runtime, 0x1FF260u, {self + 0x78, self + 0x2D74, 0, 0x8000});
            break;
        case 81:
            copyFloat(0x2D6C);
            break;
        case 82:
            copyFloat(0x2D70);
            break;
        case 83:
            copyFlag(0x2D84);
            break;
        default: // kinds 84 and above are not read here
            break;
        }
        next(settings);
    }

    // the behaviours and strings
    const uint32_t behaviours = frame.at(0x10);
    first(behaviours, g.ld32(0x6BEE88u));
    while (more(behaviours))
    {
        const uint32_t r = g.ld32(behaviours);
        switch (g.ld32(r + 4)) // the jump table at 0x68C940
        {
        case 0:
            call(rdram, ctx, runtime, 0x1FF380u, {self + 0xC30, r + 8, 0x68C7D0u}); // "CCharacterBehaviour*"
            break;
        case 1:
            call(rdram, ctx, runtime, 0x1FF380u, {self + 0xC38, r + 8, 0x68C7D0u}); // "CCharacterBehaviour*"
            break;
        case 2:
            g.st32(self + 0x27A0, g.ld32(r + 8));
            break;
        case 3:
        {
            const uint32_t old = g.ld32(self + 0x27A4), text = r + 8;
            if (old != 0)
                call(rdram, ctx, runtime, 0x202350u, {old});
            g.st32(self + 0x27A4, 0);
            if (text != 0)
            {
                const uint32_t length = call(rdram, ctx, runtime, 0x312AE0u, {text});
                const uint32_t copy = call(rdram, ctx, runtime, 0x202490u, {length + 1, 2});
                g.st32(self + 0x27A4, copy);
                call(rdram, ctx, runtime, 0x3129C8u, {copy, text});
            }
            break;
        }
        case 4:
            g.st32(self + 0x2C30, call(rdram, ctx, runtime, 0x206D58u, {r + 8, 0}));
            break;
        case 8:
            g.st32(self + 0x28C4, call(rdram, ctx, runtime, 0x206D58u, {r + 8, 0}));
            break;
        case 9:
            g.st32(self + 0x28C8, call(rdram, ctx, runtime, 0x206D58u, {r + 8, 0}));
            break;
        default: // kinds 5-7 and 10 and above are not read here
            break;
        }
        next(behaviours);
        g.st32(self + 0x1500, 1);
    }

    // the third key
    const uint32_t links = frame.at(0x20);
    first(links, g.ld32(0x6BEE90u));
    if (more(links))
        g.st32(self + 0x2C50, x);
    while (more(links))
    {
        const uint32_t r = g.ld32(links);
        switch (g.ld32(r + 4))
        {
        case 0:
            g.st32(self + 0x2C6C, r + 8);
            break;
        case 1:
            call(rdram, ctx, runtime, 0x1FF380u, {self + 0x2D48, r + 8, 0x68C7E8u}); // "" (no type)
            break;
        case 2:
            call(rdram, ctx, runtime, 0x1FF380u, {self + 0x2D50, r + 8, 0x68C7E8u}); // "" (no type)
            break;
        case 3:
            if (g.ld32(r + 8) != 0)
            {
                call(rdram, ctx, runtime, 0x13BBC0u, {self + 0x40, g.ld32(self + 0x40 + 0xC4), 0});
                g.st32(self + 0x2D7C, 1);
            }
            break;
        default:
            break;
        }
        next(links);
    }

    // the fourth key: kind 0 keeps its data
    const uint32_t extras = frame.at(0x30);
    first(extras, g.ld32(0x6B47BCu));
    while (more(extras))
    {
        const uint32_t r = g.ld32(extras);
        if (g.ld32(r + 4) == 0 && r + 8 != 0)
            g.st32(self + 0x2C70, r + 8);
        next(extras);
    }

    if (g.ld32(self + 0x1500) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x13BBC0u, {self + 0x40, g.ld32(self + 0x40 + 0xC4), 0});
    retVoid(ctx);
}
