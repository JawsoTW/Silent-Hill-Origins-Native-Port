// 0x192990 InitPadInput(input): resets a pad-input block and sets up its button names. Clears +0x68 / +0x6C, sets
// +0x70 to 0.25 and the six bytes at +0x168 to 0 (memset 0x3124F4). The first time ([0x338B4C] set) it opens pad
// port 0 (0x293728, PadPortOpen 0x293AD8 with the buffer 0x6CBE40, PadSetActDirect 0x2942E8 with 0x338B50, WaitPad
// 0x1925E8) and clears the flag; then it reads the pad (ReadPad_194458). The name table at +0x38 gets the strings
// 0x6F8880 / 0x6F8898 (Call1FECD8IfNot701A70 0x1FF260, flags 0x8000), the references +0x84 +0xD4 +0x104 +0x10C
// +0x11C +0x8C from 0x699710.. with 0x699720 (AssignRef1FECD8 0x1FF3D0), and the eight global strings 0x6CBDA8..
// 0x6CBDE8 set from 0x699788.. (RefSetString_1FE690) and added in the same way. Last +0x170 and +0x13C are cleared.
// Returns what the last call returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x192990, InitPadInput, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t input = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const int saves[10][2] = {{30, 0x10}, {16, 0x90}, {17, 0x80}, {18, 0x70}, {19, 0x60},
                              {20, 0x50}, {21, 0x40}, {22, 0x30}, {23, 0x20}, {31, 0x0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto args = [&](std::initializer_list<uint32_t> v) { // a0.. as the game sets them; the rest stay as they are
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    constexpr uint32_t kFirstTime = 0x338B4Cu;
    constexpr uint32_t kAddName = 0x1FF260u, kAssign = 0x1FF3D0u, kSetString = 0x1FE690u;
    const uint32_t names = input + 0x38u;

    g.st32(input + 0x68u, 0u);
    g.st32(input + 0x6Cu, 0u);
    g.stf(input + 0x70u, 0.25f);
    ctx->f[0] = 0.25f;
    args({input + 0x168u, 0u, 6u});
    callAt(0x3124F4u); // memset
    if (g.ld32(kFirstTime) != 0)
    {
        args({0u});
        callAt(0x293728u);
        args({0u, 0u, 0x6CBE40u});
        callAt(0x293AD8u); // PadPortOpen
        args({0u, 0u, 0x338B50u});
        callAt(0x2942E8u); // PadSetActDirect
        args({0u, 0u});
        callAt(0x1925E8u); // WaitPad_1925E8
        g.st32(kFirstTime, 0u);
    }
    args({input});
    callAt(0x194458u); // ReadPad_194458
    for (uint32_t text : {0x6F8880u, 0x6F8898u})
    {
        args({names, text, 0u, 0x8000u});
        callAt(kAddName);
    }
    const uint32_t refs[6][2] = {{0x84u, 0x699710u}, {0xD4u, 0x699730u}, {0x104u, 0x699740u},
                                 {0x10Cu, 0x699750u}, {0x11Cu, 0x699760u}, {0x8Cu, 0x699778u}};
    for (const auto &rf : refs)
    {
        args({names, input + rf[0], rf[1], 0x699720u});
        callAt(kAssign);
    }
    const uint32_t strings[7][3] = {{0x6CBDB8u, 0x699788u, 0x6997A0u}, {0x6CBDC0u, 0x6997B8u, 0x6997A0u},
                                    {0x6CBDC8u, 0x6997D0u, 0x6997A0u}, {0x6CBDD0u, 0x6997E8u, 0x6997A0u},
                                    {0x6CBDD8u, 0x699800u, 0x699818u}, {0x6CBDE0u, 0x699820u, 0x699818u},
                                    {0x6CBDE8u, 0x699838u, 0x699818u}};
    for (const auto &st : strings)
    {
        args({st[0], st[1], st[2]});
        callAt(kSetString);
    }
    for (const auto &st : strings)
    {
        args({names, st[0], 0u, 0x8000u});
        callAt(kAddName);
    }
    args({0x6CBDA8u, 0x699848u, 0x699860u});
    callAt(kSetString);
    args({names, 0x6CBDA8u, 0x699860u, 0x8000u});
    const uint32_t v0 = callAt(kAddName);
    g.st32(input + 0x170u, 0u);
    g.st32(input + 0x13Cu, 0u);
    return finish(v0);
}
