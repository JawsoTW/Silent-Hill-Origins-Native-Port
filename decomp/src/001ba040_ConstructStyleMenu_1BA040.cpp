// 0x1BA040 ConstructStyleMenu(obj, reader): constructor of a styled menu object. After the base constructor
// (0x1AE5A0) it sets the vtable +0x258 = 0x69D5D8, +0x2A4 = 20, +0x2EC = 0x699500, clears its fields and the blocks
// +0x2B0 (0x18), +0x33C (0x14), +0x308 (4), +0x368 (0x30) and +0x2A8 (4) (memset 0x3124F4). From the reader it takes
// the ids of the texts 0x69D4B8 / C8 / D8 / E8 / F8 into +0x260..+0x270 and 0x69D520 / 30 into +0x274 / +0x278
// (IdHash 0x197100 with -1), a copy of 0x69D508 into +0x338 and of the six texts keyed by 0x339410.. into +0x2B0..
// (DuplicateString 0x206D58), each left as it is when empty and read into a cleared 0x80-byte buffer (ReadQuotedText
// 0x197CB0). Then it makes its style +0x35C (0xFC bytes from 0x2023C0, InitStyle_1BE7F0), +0x360 (0x70 bytes,
// Construct_1BE4E0) and +0x364 (0x44 bytes, InitObject69D7E0 0x1BE9F0). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BA040, ConstructStyleMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), reader = arg(ctx, 1);
    const Frame frame(ctx, 0xE0);
    const uint32_t sp = frame.at(0);
    const int saves[6][2] = {{16, 0xD0}, {20, 0x90}, {17, 0xC0}, {18, 0xB0}, {19, 0xA0}, {31, 0x80}};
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
    const auto read = [&](uint32_t key) {
        args({sp, 0u, 0x80u});
        callAt(kMemset);
        args({reader, key, sp, 0x80u});
        callAt(0x197CB0u); // ReadQuotedText
        setReg(ctx, 4, sp);
        return static_cast<int8_t>(g.ld8(sp)) != 0;
    };
    const auto copyText = [&](uint32_t key, uint32_t to) {
        if (read(key))
        {
            args({sp, 0u});
            g.st32(to, callAt(0x206D58u)); // DuplicateString
        }
    };
    const auto readId = [&](uint32_t key, uint32_t to) {
        if (read(key))
        {
            args({sp, ~0u});
            g.st32(to, callAt(0x197100u)); // IdHash
        }
    };
    const auto make = [&](uint32_t size, uint32_t init, uint32_t to) {
        args({size, 2u});
        const uint32_t block = callAt(0x2023C0u);
        args({block});
        g.st32(obj + to, callAt(init));
    };

    callAt(0x1AE5A0u); // the base constructor (obj, reader)
    g.st32(obj + 0x258u, 0x69D5D8u);
    ctx->f[0] = 20.0f;
    g.stf(obj + 0x2A4u, 20.0f);
    for (uint32_t off = 0x260u; off <= 0x2A0u; off += 4u)
        g.st32(obj + off, 0u);
    for (uint32_t off : {0x2ACu, 0x2C8u, 0x2CCu, 0x2D0u, 0x2D4u, 0x2D8u})
        g.st32(obj + off, 0u);
    g.st32(obj + 0x2ECu, 0x699500u);
    for (uint32_t off : {0x2E0u, 0x2E8u, 0x2E4u})
        g.st32(obj + off, 0u);
    for (uint32_t off = 0x320u; off <= 0x338u; off += 4u)
        g.st32(obj + off, 0u);
    for (uint32_t off : {0x350u, 0x354u, 0x358u, 0x398u})
        g.st32(obj + off, 0u);
    args({obj + 0x2B0u, 0u, 0x18u, 0x699500u});
    callAt(kMemset);
    const uint32_t blocks[4][2] = {{0x33Cu, 0x14u}, {0x308u, 4u}, {0x368u, 0x30u}, {0x2A8u, 4u}};
    for (const auto &b : blocks)
    {
        args({obj + b[0], 0u, b[1]});
        callAt(kMemset);
    }
    for (uint32_t off = 0x300u; off >= 0x2F0u; off -= 4u)
        g.st32(obj + off, 0u);
    g.st32(obj + 0x304u, 0u);
    const uint32_t ids[5][2] = {{0x69D4B8u, 0x260u}, {0x69D4C8u, 0x264u}, {0x69D4D8u, 0x268u}, {0x69D4E8u, 0x26Cu}, {0x69D4F8u, 0x270u}};
    for (const auto &id : ids)
        readId(id[0], obj + id[1]);
    copyText(0x69D508u, obj + 0x338u);
    readId(0x69D520u, obj + 0x274u);
    readId(0x69D530u, obj + 0x278u);
    for (uint32_t i = 0; i < 6u; ++i)
        copyText(g.ld32(0x339410u + 4u * i), obj + 0x2B0u + 4u * i);
    make(0xFCu, 0x1BE7F0u, 0x35Cu); // InitStyle_1BE7F0
    make(0x70u, 0x1BE4E0u, 0x360u); // Construct_1BE4E0
    make(0x44u, 0x1BE9F0u, 0x364u); // InitObject69D7E0
    return finish(obj);
}
