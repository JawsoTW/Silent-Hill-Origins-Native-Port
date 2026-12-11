// 0x18BA50 PickItemName_18BA50(self): when the list [0x338B2C] doesn't have self's name (+0xC0) yet
// (HasName_190DF0), it gives self a display name (+0xC4). First it asks the text table 0x698F50 (FindOrCreate_6B4144,
// FindOrAddByName(.., 0), Call1F5340Kind7(.., self+0xC0, self+0xC4)); when that finds nothing it picks one of the
// size names [0x338AD4] / [0x338AD8] / [0x338ADC] / [0x338AE0] by comparing the list's total size
// (SumScaled_190F28, plus SoftFloatToUInt(extra+0xBDC) when Addr6F8948's extra block +0x14 is set) with the limits
// +0x120 / +0x124 / +0x128. Then it registers the name in the text table (FindOrAddByName(.., 1),
// Call1F5080Mode7): a real name (not 0 and not the default [0x338AE0]) also gets its item (+0xC8 =
// FindOrAddNamed_18D538(list, name)) set up (SetupItem_191B50); otherwise the default name is registered for +0xC0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18BA50, PickItemName_18BA50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x50}, {20, 0x20}, {16, 0x60}, {18, 0x40}, {19, 0x30}, {21, 0x10}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4);
    const uint32_t self = arg(ctx, 0);
    const auto finish = [&]() {
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        retVoid(ctx);
    };
    const uint32_t textTable = 0x698F50u;
    setReg(ctx, 2, 0x340000u);
    setReg64(ctx, 17, selfReg);
    const uint32_t list = g.ld32(0x338B2Cu);
    setReg(ctx, 20, list);
    setReg(ctx, 5, g.ld32(self + 0xC0u));
    setReg(ctx, 4, list);
    call(rdram, ctx, runtime, 0x190DF0u, {}); // HasName_190DF0(list, self+0xC0)
    if (reg64(ctx, 2) != 0)
        return finish();

    // Ask the text table for a name.
    const uint32_t name0 = g.ld32(self + 0xC0u);
    setReg(ctx, 16, 0x6A0000u);
    setReg(ctx, 19, name0);
    setReg(ctx, 21, 0x6A0000u);
    call(rdram, ctx, runtime, 0x1F48D0u, {}); // FindOrCreate_6B4144()
    setReg(ctx, 16, textTable);
    setReg(ctx, 18, self + 0xC4u);
    bool found = false;
    if (reg64(ctx, 2) != 0)
    {
        setReg64(ctx, 4, reg64(ctx, 2));
        setReg(ctx, 5, textTable);
        setReg(ctx, 6, 0u);
        call(rdram, ctx, runtime, 0x1F4F58u, {}); // FindOrAddByName(table, 0x698F50, 0)
        const uint64_t entry = reg64(ctx, 2);
        setReg64(ctx, 4, entry);
        if (entry != 0)
        {
            setReg(ctx, 5, name0);
            setReg(ctx, 6, self + 0xC4u);
            call(rdram, ctx, runtime, 0x1F4DD0u, {}); // Call1F5340Kind7(entry, self+0xC0, self+0xC4)
            found = reg64(ctx, 2) != 0;
        }
    }
    setReg(ctx, 2, found ? 1u : 0u);
    setReg(ctx, 18, 0x340000u);

    if (!found)
    {
        // Pick a size name from the list's total size.
        setReg(ctx, 4, list);
        call(rdram, ctx, runtime, 0x190F28u, {}); // SumScaled_190F28(list)
        uint64_t total = reg64(ctx, 2);
        setReg64(ctx, 16, total);
        call(rdram, ctx, runtime, 0x1D8030u, {}); // Addr6F8948_1D8030()
        const uint32_t frameInfo = static_cast<uint32_t>(reg64(ctx, 2));
        const uint32_t extra = g.ld32(frameInfo + 0x14u);
        setReg(ctx, 2, extra);
        if (extra != 0)
        {
            ctx->f[12] = g.ldf(extra + 0xBDCu);
            call(rdram, ctx, runtime, 0x1F8088u, {}); // SoftFloatToUInt([+0xBDC])
            total = static_cast<uint64_t>(sext(static_cast<uint32_t>(total) + static_cast<uint32_t>(reg64(ctx, 2))));
            setReg64(ctx, 16, total);
        }
        uint32_t pick;
        const uint64_t limit0 = sext(g.ld32(self + 0x120u));
        if (!(limit0 < total))
        {
            pick = 0x338AD4u;
            setReg(ctx, 3, 0x340000u);
        }
        else
        {
            const uint64_t limit1 = sext(g.ld32(self + 0x124u));
            if (!(limit1 < total))
            {
                pick = 0x338AD8u;
                setReg(ctx, 3, 0x340000u);
            }
            else
            {
                const uint64_t limit2 = sext(g.ld32(self + 0x128u));
                if (limit2 < total)
                    pick = 0x338AE0u;
                else
                {
                    pick = 0x338ADCu;
                    setReg(ctx, 3, 0x340000u);
                }
            }
        }
        const uint32_t name = g.ld32(pick);
        setReg(ctx, 2, name);
        g.st32(self + 0xC4u, name);
    }

    // Register the name.
    const uint32_t name = g.ld32(self + 0xC4u);
    setReg(ctx, 4, name);
    bool real = false;
    if (name != 0)
    {
        setReg(ctx, 5, g.ld32(0x338AE0u));
        call(rdram, ctx, runtime, 0x197160u, {}); // StrEqual(name, [0x338AE0])
        real = reg64(ctx, 2) == 0;
    }
    if (real)
    {
        setReg(ctx, 5, g.ld32(self + 0xC4u));
        setReg(ctx, 4, list);
        setReg(ctx, 16, textTable);
        call(rdram, ctx, runtime, 0x18D538u, {}); // FindOrAddNamed_18D538(list, name)
        g.st32(self + 0xC8u, static_cast<uint32_t>(reg64(ctx, 2)));
        setReg64(ctx, 4, selfReg);
        call(rdram, ctx, runtime, 0x191B50u, {}); // SetupItem_191B50(self)
        const uint32_t key = g.ld32(self + 0xC0u);
        setReg(ctx, 18, key);
        call(rdram, ctx, runtime, 0x1F48D0u, {}); // FindOrCreate_6B4144()
        setReg64(ctx, 4, reg64(ctx, 2));
        if (reg64(ctx, 2) == 0)
            return finish();
        setReg(ctx, 5, textTable);
        setReg(ctx, 6, 1u);
        call(rdram, ctx, runtime, 0x1F4F58u, {}); // FindOrAddByName(table, 0x698F50, 1)
        setReg64(ctx, 4, reg64(ctx, 2));
        if (reg64(ctx, 2) == 0)
            return finish();
        setReg(ctx, 6, g.ld32(self + 0xC4u));
        setReg(ctx, 5, key);
        call(rdram, ctx, runtime, 0x1F4C58u, {}); // Call1F5080Mode7_1F4C58(entry, self+0xC0, self+0xC4)
        return finish();
    }
    const uint32_t key = g.ld32(self + 0xC0u);
    setReg(ctx, 17, key);
    setReg(ctx, 16, textTable);
    call(rdram, ctx, runtime, 0x1F48D0u, {}); // FindOrCreate_6B4144()
    setReg64(ctx, 4, reg64(ctx, 2));
    if (reg64(ctx, 2) == 0)
        return finish();
    setReg(ctx, 5, textTable);
    setReg(ctx, 6, 1u);
    call(rdram, ctx, runtime, 0x1F4F58u, {}); // FindOrAddByName(table, 0x698F50, 1)
    setReg(ctx, 6, g.ld32(0x338AE0u));
    if (reg64(ctx, 2) == 0)
        return finish();
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, key);
    call(rdram, ctx, runtime, 0x1F4C58u, {}); // Call1F5080Mode7_1F4C58(entry, self+0xC0, [0x338AE0])
    finish();
}
