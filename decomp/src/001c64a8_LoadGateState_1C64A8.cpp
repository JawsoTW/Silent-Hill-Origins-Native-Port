// 0x1C64A8 LoadGateState(menu): opens a gate menu and loads its saved gates. After UpdateFlag14From17E428 the range
// +0x260, when set, goes to the middle (SetRange256Mid 0x1B6DF0); the block +0x44 has +0x1E0..+0x1EC, +0xF4, +0x2C
// and +0x1D0 cleared and the six gate words +0x278.. are cleared. For each gate i the word named by the 0x20-byte
// entry at 0x69F1B8 (+0x14) is read from the save table under [0x3398E8] (FindOrCreate_6B4144 0x1F48D0,
// FindOrAddByName 0x1F4F58, Call1F5340Kind1 0x1F4D20 into +0x278 + 4i; a failed read clears it); the gate's value
// +0x2A0 + 16i is the entry's first float when it is set, else its second, and +0x2A4 + 16i is cleared. The word
// +0x270 is read the same way under the name 0x69EFF8, and +0x274 and +0x290..+0x298 are cleared. Returns whether
// that last read worked.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C64A8, LoadGateState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const int saves[10][2] = {{17, 0x90}, {16, 0xA0}, {18, 0x80}, {19, 0x70}, {20, 0x60},
                              {21, 0x50}, {22, 0x40}, {23, 0x30}, {30, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    // reads one saved word: table, entry by the current name, then the word into dest; 1 when it worked
    // (destEarly: the game loads dest before it tests the entry)
    const auto readSaved = [&](uint32_t key, uint32_t name, uint32_t dest, bool destEarly) -> uint32_t {
        setReg(ctx, 16, name);
        const uint32_t table = callAt(0x1F48D0u); // FindOrCreate_6B4144
        setReg(ctx, 4, table);
        if (table == 0)
            return 0u;
        setReg(ctx, 5, name);
        setReg(ctx, 6, 0u);
        const uint32_t entry = callAt(0x1F4F58u); // FindOrAddByName
        setReg(ctx, 4, entry);
        if (destEarly)
            setReg(ctx, 6, dest);
        if (entry == 0)
            return 0u;
        setReg(ctx, 6, dest);
        setReg(ctx, 5, key);
        return callAt(0x1F4D20u) != 0 ? 1u : 0u; // Call1F5340Kind1
    };
    setReg(ctx, 17, menu);

    callAt(0x1AEF80u); // UpdateFlag14From17E428 (menu)
    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    setReg(ctx, 2, menu + 0x270u);
    if (range != 0)
        callAt(0x1B6DF0u); // SetRange256Mid
    g.st32(frame.at(0u), menu + 0x270u);
    for (uint32_t i = 4; i < 8u; ++i)
        g.st32(g.ld32(menu + 0x44u) + 4u * i + 0x1D0u, 0u);
    g.st32(g.ld32(menu + 0x44u) + 0xF4u, 0u);
    g.st32(g.ld32(menu + 0x44u) + 0x2Cu, 0u);
    g.st32(g.ld32(menu + 0x44u) + 0x1D0u, 0u);
    setReg(ctx, 30, 0u);
    setReg(ctx, 4, menu + 0x278u);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x18u);
    callAt(0x3124F4u); // memset(gates, 0, 0x18)
    for (uint32_t i = 0; i < 6u; ++i)
    {
        const uint32_t entry = 0x69F1B8u + 0x20u * i;
        const uint32_t word = menu + 0x278u + 4u * i;
        setReg(ctx, 20, entry);
        setReg(ctx, 19, word);
        setReg(ctx, 21, word);
        setReg(ctx, 22, menu + 0x2A0u + 16u * i);
        setReg(ctx, 23, menu + 0x2A4u + 16u * i);
        const uint32_t key = g.ld32(entry + 0x14u);
        setReg(ctx, 18, key);
        const uint32_t ok = readSaved(key, g.ld32(0x3398E8u), word, false);
        setReg(ctx, 2, ok);
        if (ok == 0)
            g.st32(word, 0u);
        setReg(ctx, 2, g.ld32(word));
        setReg(ctx, 3, menu + 0x2A0u + 16u * i);
        ctx->f[0] = g.ldf(g.ld32(word) != 0 ? entry : entry + 4u);
        g.stf(menu + 0x2A0u + 16u * i, ctx->f[0]);
        g.st32(menu + 0x2A4u + 16u * i, 0u);
        setReg(ctx, 30, i + 1u);
        setReg(ctx, 2, i + 1u < 6u ? 1u : 0u);
    }
    setReg(ctx, 20, 0x69F1B8u + 0x20u * 6u);
    setReg(ctx, 23, menu + 0x2A4u + 16u * 6u);
    setReg(ctx, 19, menu + 0x278u + 4u * 6u);
    setReg(ctx, 22, menu + 0x2A0u + 16u * 6u);
    setReg(ctx, 21, menu + 0x278u + 4u * 6u);
    setReg(ctx, 18, 0x69EFF8u);
    const uint32_t ok = readSaved(0x69EFF8u, g.ld32(0x3398E8u), g.ld32(frame.at(0u)), true);
    if (ok == 0)
        g.st32(menu + 0x270u, 0u);
    for (uint32_t off : {0x298u, 0x294u, 0x290u, 0x274u})
        g.st32(menu + off, 0u);
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ret(ctx, ok);
}
