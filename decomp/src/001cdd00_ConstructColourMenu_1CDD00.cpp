// 0x1CDD00 ConstructColourMenu(obj, reader): constructor of a menu object with colour texts. After the base
// constructor (0x1AE5A0) it sets the vtable +0x258 = 0x6A0380, clears its fields, and makes the range +0x260 (a
// 0x1C-byte block from 0x2023C0, InitRange2_446 0x1B6D10). The 16 bytes at +0x2E8, the 20 at +0x2A0 and the 16 at
// +0x2C8 are cleared (memset 0x3124F4). From the reader it copies the texts 0x6A0350 / 60 / 70 into +0x290 / +0x298 /
// +0x2F8, the five keyed by 0x339988.. into +0x2A0.. and the four keyed by 0x3399B0.. into +0x2C8.. (DuplicateString
// 0x206D58, left as they are when empty), each read into a cleared 0x80-byte buffer (ReadQuotedText 0x197CB0). Then
// four colours keyed by 0x3399A0.. (ReadQuotedNumber 0x197DC8, -1 when missing) go into +0x2E8.. as bytes, high byte
// first. Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CDD00, ConstructColourMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), reader = arg(ctx, 1);
    const Frame frame(ctx, 0x130);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{17, 0x110}, {16, 0x120}, {18, 0x100}, {19, 0xF0}, {20, 0xE0},
                              {21, 0xD0},  {22, 0xC0},  {23, 0xB0},  {30, 0xA0}, {31, 0x90}};
    g.st32(sp + 0x84u, reader);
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
    constexpr uint32_t kMemset = 0x3124F4u;
    // a copy of the text under key into to, unless it is empty
    const auto copyText = [&](uint32_t key, uint32_t to) {
        args({sp, 0u, 0x80u});
        callAt(kMemset);
        args({reader, key, sp, 0x80u});
        callAt(0x197CB0u); // ReadQuotedText
        setReg(ctx, 4, sp);
        if (static_cast<int8_t>(g.ld8(sp)) != 0)
        {
            args({sp, 0u});
            g.st32(to, callAt(0x206D58u)); // DuplicateString
        }
    };

    callAt(0x1AE5A0u); // the base constructor (obj, reader)
    for (uint32_t off : {0x260u, 0x264u, 0x268u, 0x280u, 0x288u, 0x290u, 0x294u, 0x29Cu, 0x2F8u, 0x2FCu})
        g.st32(obj + off, 0u);
    g.st32(obj + 0x258u, 0x6A0380u);
    args({0x1Cu, 2u});
    const uint32_t block = callAt(0x2023C0u);
    args({block});
    g.st32(obj + 0x260u, callAt(0x1B6D10u)); // InitRange2_446
    args({obj + 0x2E8u, 0u, 0x10u});
    callAt(kMemset);
    args({obj + 0x2A0u, 0u, 0x14u});
    callAt(kMemset);
    args({obj + 0x2C8u, 0u, 0x10u});
    callAt(kMemset);
    copyText(0x6A0350u, obj + 0x290u);
    copyText(0x6A0360u, obj + 0x298u);
    copyText(0x6A0370u, obj + 0x2F8u);
    g.st32(sp + 0x8Cu, obj + 0x2E8u);
    g.st32(sp + 0x88u, sp + 0x80u);
    for (uint32_t i = 0; i < 5u; ++i)
        copyText(g.ld32(0x339988u + 4u * i), obj + 0x2A0u + 4u * i);
    for (uint32_t i = 0; i < 4u; ++i)
        copyText(g.ld32(0x3399B0u + 4u * i), obj + 0x2C8u + 4u * i);
    for (uint32_t i = 0; i < 4u; ++i)
    {
        g.st32(sp + 0x80u, ~0u);
        args({reader, g.ld32(0x3399A0u + 4u * i), sp + 0x80u});
        callAt(0x197DC8u); // ReadQuotedNumber
        const uint32_t colour = g.ld32(sp + 0x80u);
        g.st8(obj + 0x2E8u + 4u * i, static_cast<uint8_t>(colour >> 24));
        g.st8(obj + 0x2E9u + 4u * i, static_cast<uint8_t>(colour >> 16));
        g.st8(obj + 0x2EAu + 4u * i, static_cast<uint8_t>(colour >> 8));
        g.st8(obj + 0x2EBu + 4u * i, static_cast<uint8_t>(colour));
    }
    return finish(obj);
}
