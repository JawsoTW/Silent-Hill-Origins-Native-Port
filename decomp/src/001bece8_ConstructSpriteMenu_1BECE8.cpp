// 0x1BECE8 ConstructSpriteMenu(obj, reader): constructor of a menu object that keeps sprite quads. After the base
// constructor (0x1AE5A0) it sets the vtable +0x258 = 0x69DC10, +0x2E0 = 1.4285715, +0x2B0 = 4, +0x2C8 = +0x274 = 1,
// clears its fields, sets the sprite list +0x314 {count, head, tail, +0xC = 0x69DD20} empty, and clears the two
// 38-word name tables +0x324 / +0x3BC and the small blocks +0x2A0 +0x2A4 +0x2A8 (4) +0x458 (8) +0x2B4 (16) (memset
// 0x3124F4). From the reader it takes the text 0x69DB78 (copied with DuplicateString 0x206D58 into +0x278 when not
// empty), the floats 0x69DB88.. into +0x28C..+0x298 (ReadQuotedFloat_197BA0), the values 0x69DBC8 / D0 / D8 into
// +0x280..+0x288 (ReadQuotedValue 0x197F00) and the 38 names keyed by the table at 0x339440 into +0x324.. (each read
// into a cleared 0x80-byte buffer by ReadQuotedText 0x197CB0, empty ones left 0). Last it allocates the 0x50-byte
// quad +0x454 (0x2023C0, 2) and returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BECE8, ConstructSpriteMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), reader = arg(ctx, 1);
    const Frame frame(ctx, 0x180);
    const uint32_t sp = frame.at(0);
    const int saves[8][2] = {{16, 0x170}, {19, 0x140}, {17, 0x160}, {18, 0x150},
                             {20, 0x130}, {21, 0x120}, {22, 0x110}, {31, 0x100}};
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
    constexpr uint32_t kMemset = 0x3124F4u, kReadText = 0x197CB0u, kDuplicate = 0x206D58u;
    constexpr uint32_t kReadFloat = 0x197BA0u, kReadValue = 0x197F00u;
    const auto clear = [&](uint32_t at, uint32_t bytes) {
        args({at, 0u, bytes});
        callAt(kMemset);
    };
    // the text under key into buf; a copy of it when not empty, else nothing
    const auto readText = [&](uint32_t key, uint32_t buf, uint32_t to) {
        args({reader, key, buf, 0x80u});
        callAt(kReadText);
        if (static_cast<int8_t>(g.ld8(buf)) != 0)
        {
            args({buf, 0u});
            g.st32(to, callAt(kDuplicate));
        }
        else
            setReg(ctx, 4, buf);
    };

    callAt(0x1AE5A0u); // the base constructor (obj, reader)
    g.stf(obj + 0x2E0u, std::bit_cast<float>(0x3FB6DB6Eu));
    g.stf(obj + 0x2B0u, 4.0f);
    g.st32(obj + 0x258u, 0x69DC10u);
    g.st32(obj + 0x2C8u, 1u);
    g.st32(obj + 0x274u, 1u);
    for (uint32_t off = 0x260u; off <= 0x270u; off += 4u)
        g.st32(obj + off, 0u);
    for (uint32_t off = 0x278u; off <= 0x29Cu; off += 4u)
        g.st32(obj + off, 0u);
    for (uint32_t off : {0x2ACu, 0x2C4u, 0x2CCu, 0x2D0u, 0x2D4u, 0x2D8u, 0x2DCu})
        g.st32(obj + off, 0u);
    for (uint32_t off = 0x2F4u; off <= 0x310u; off += 4u)
        g.st32(obj + off, 0u);
    g.st32(obj + 0x320u, 0x69DD20u);
    g.st32(obj + 0x314u, 0u);
    g.st32(obj + 0x31Cu, 0u);
    g.st32(obj + 0x318u, 0u);
    g.st32(obj + 0x454u, 0u);
    setReg(ctx, 7, 0x69DD20u);
    clear(obj + 0x324u, 0x98u);
    clear(obj + 0x3BCu, 0x98u);
    clear(obj + 0x2A0u, 4u);
    clear(obj + 0x2A4u, 4u);
    clear(obj + 0x2A8u, 4u);
    clear(obj + 0x458u, 8u);
    clear(obj + 0x2B4u, 0x10u);
    ctx->f[0] = 0.0f;
    for (uint32_t off : {0x2ECu, 0x2E8u, 0x2E4u, 0x2F0u})
        g.stf(obj + off, 0.0f);
    clear(sp, 0x80u);
    readText(0x69DB78u, sp, obj + 0x278u);
    const uint32_t floats[4][2] = {{0x69DB88u, 0x28Cu}, {0x69DB98u, 0x290u}, {0x69DBA8u, 0x294u}, {0x69DBB8u, 0x298u}};
    for (const auto &fl : floats)
    {
        args({reader, fl[0], obj + fl[1]});
        callAt(kReadFloat);
    }
    const uint32_t values[3][2] = {{0x69DBC8u, 0x280u}, {0x69DBD0u, 0x284u}, {0x69DBD8u, 0x288u}};
    for (const auto &vl : values)
    {
        args({reader, vl[0], obj + vl[1]});
        callAt(kReadValue);
    }
    const uint32_t buf = sp + 0x80u;
    clear(buf, 0x80u);
    for (uint32_t i = 0; i < 38u; ++i)
    {
        clear(buf, 0x80u);
        readText(g.ld32(0x339440u + 4u * i), buf, obj + 0x324u + 4u * i);
    }
    args({0x50u, 2u});
    g.st32(obj + 0x454u, callAt(0x2023C0u));
    return finish(obj);
}
