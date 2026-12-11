// 0x133F08 LoadSettings_133F08(obj): reads the player's saved settings. Each one takes its name
// (GetTable68EA90_139120 (0x139120)), the settings store (FindOrCreate_6B4144_1F48D0 (0x1F48D0)) and its section
// named
// at 0x68DC80 (FindOrAddByName_1F4F58 (0x1F4F58)), then a reader by type (Call1F5340Kind7_1F4DD0 (0x1F4DD0) strings,
// Kind5_1F4DA0 (0x1F4DA0) floats, Kind1_1F4D20 (0x1F4D20) ints, Kind2_1F4D48 (0x1F4D48)). The names 1 and 2 go to
// SetNames_126E10 (0x126E10); 4 the health max +0xBD8, 3 the health share (1 at most; +0xBDC = +0xBD8 times it); 6 /
// 7
// the flags +0x1988 / +0x1524 (1 by default); 9 +0x1ABC (+0x1AC0 by default); 8 / 10 +0x1ACC / +0x1AB4; 14 the held
// item
// (SetHeld_137AC8 (0x137AC8)); 13 both +0x1B84 and +0x1B88, which is returned.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x133F08, LoadSettings_133F08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t name1 = frame.at(0), name2 = frame.at(4), share = frame.at(8), held = frame.at(0xC);
    const uint32_t last = frame.at(0x10);
    const uint32_t kSection = 0x68DC80u;
    g.st32(name1, 0);
    g.st32(name2, 0);
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {1});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 4, store);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 4, section);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4DD0u, {section, name, name1});
        }
    }
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {2});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 5, kSection);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 5, name);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4DD0u, {section, name, name2});
        }
    }
    call(rdram, ctx, runtime, 0x126E10u, {obj, name1, name2});
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {4});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 4, store);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 4, section);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4DA0u, {section, name, obj + 0xBD8});
        }
    }
    g.stf(share, 1.0f);
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {3});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 4, store);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 4, section);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4DA0u, {section, name, share});
        }
    }
    if (setCC(ctx, FPU_C_LT_S(1.0f, g.ldf(share))))
        g.stf(share, 1.0f);
    g.st32(obj + 0x1988, 1);
    g.stf(obj + 0xBDC, FPU_MUL_S(g.ldf(obj + 0xBD8), g.ldf(share)));
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {6});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 4, store);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 4, section);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4D20u, {section, name, obj + 0x1988});
        }
    }
    g.st32(obj + 0x1524, 1);
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {7});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 4, store);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 4, section);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4D20u, {section, name, obj + 0x1524});
        }
    }
    g.stf(obj + 0x1ABC, g.ldf(obj + 0x1AC0));
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {9});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 4, store);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 4, section);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4DA0u, {section, name, obj + 0x1ABC});
        }
    }
    g.st32(obj + 0x1ACC, 0);
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {8});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 4, store);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 4, section);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4DA0u, {section, name, obj + 0x1ACC});
        }
    }
    g.st32(obj + 0x1AB4, 0);
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {10});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 4, store);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 4, section);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4DA0u, {section, name, obj + 0x1AB4});
        }
    }
    g.st32(held, 0);
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {14});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 5, kSection);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 5, name);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4D20u, {section, name, held});
        }
    }
    call(rdram, ctx, runtime, 0x137AC8u, {obj, g.ld32(held)});
    g.st32(last, 0);
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {13});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 4, store);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 4, section);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4D48u, {section, name, last});
        }
    }
    const uint32_t value = g.ld32(last);
    g.st32(obj + 0x1B84, value);
    g.st32(obj + 0x1B88, value);
    ret(ctx, value);
}
