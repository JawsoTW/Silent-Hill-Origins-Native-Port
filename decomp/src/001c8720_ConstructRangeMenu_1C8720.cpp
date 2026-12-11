// 0x1C8720 ConstructRangeMenu(obj, reader): constructor of a menu object with a value range. After the base
// constructor (0x1AE5A0) it sets the vtable +0x258 = 0x69F838, +0x278 = +0x418 = 1, +0x38C = 35, +0x3C8 = 6,
// +0x424 = 1.1111112, clears its fields and the 0xC8 bytes at +0x2C4 (memset 0x3124F4), and makes the range +0x264
// (a 0x1C-byte block from 0x2023C0, InitRange2_446 0x1B6D10). From the reader it takes the ids of the texts
// 0x69F7A0 / B0 / C0 / D0 into +0x280..+0x28C and 0x69F7E0 / E8 / F8 / 0x69F808 into +0x3E0..+0x3EC (IdHash 0x197100
// with -1, left as they are when empty) and copies of the six texts keyed by 0x339938.. into +0x400.. (DuplicateString
// 0x206D58), each read into a cleared 0x80-byte buffer (ReadQuotedText 0x197CB0). The range gets f13 = [0x69FA04] and
// f12 = that + [0x69FA0C] (SetFloatsC10 0x1B6E28); the four bytes +0x3DC.. are cleared. Returns obj.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1C8720, ConstructRangeMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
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
    // the text under key into the cleared buffer; true when it is not empty
    const auto read = [&](uint32_t key) {
        args({sp, 0u, 0x80u});
        callAt(kMemset);
        args({reader, key, sp, 0x80u});
        callAt(0x197CB0u); // ReadQuotedText
        setReg(ctx, 4, sp);
        return static_cast<int8_t>(g.ld8(sp)) != 0;
    };

    callAt(0x1AE5A0u); // the base constructor (obj, reader)
    g.st32(obj + 0x258u, 0x69F838u);
    g.st32(obj + 0x278u, 1u);
    g.stf(obj + 0x38Cu, 35.0f);
    g.st32(obj + 0x3C8u, 6u);
    for (uint32_t off : {0x264u, 0x268u, 0x26Cu, 0x270u, 0x274u})
        g.st32(obj + off, 0u);
    for (uint32_t off = 0x27Cu; off <= 0x2A0u; off += 4u)
        g.st32(obj + off, 0u);
    for (uint32_t off : {0x2B0u, 0x2B4u, 0x390u, 0x394u, 0x398u})
        g.st32(obj + off, 0u);
    for (uint32_t off = 0x3A8u; off <= 0x3C4u; off += 4u)
        g.st32(obj + off, 0u);
    for (uint32_t off = 0x3E0u; off <= 0x3FCu; off += 4u)
        g.st32(obj + off, 0u);
    g.st32(obj + 0x41Cu, 0u);
    g.st32(obj + 0x420u, 0u);
    g.st32(obj + 0x418u, 1u);
    g.stf(obj + 0x424u, std::bit_cast<float>(0x3F8E38E4u));
    ctx->f[0] = std::bit_cast<float>(0x3F8E38E4u);
    args({obj + 0x2C4u, 0u, 0xC8u, 1u});
    callAt(kMemset);
    args({0x1Cu, 2u});
    const uint32_t block = callAt(0x2023C0u);
    args({block});
    const uint32_t range = callAt(0x1B6D10u); // InitRange2_446
    g.st32(obj + 0x264u, range);
    const uint32_t ids[8][2] = {{0x69F7A0u, 0x280u}, {0x69F7B0u, 0x284u}, {0x69F7C0u, 0x288u}, {0x69F7D0u, 0x28Cu},
                                {0x69F7E0u, 0x3E0u}, {0x69F7E8u, 0x3E4u}, {0x69F7F8u, 0x3E8u}, {0x69F808u, 0x3ECu}};
    for (const auto &id : ids)
        if (read(id[0]))
        {
            args({sp, ~0u});
            g.st32(obj + id[1], callAt(0x197100u)); // IdHash
        }
    for (uint32_t i = 0; i < 6u; ++i)
        if (read(g.ld32(0x339938u + 4u * i)))
        {
            args({sp, 0u});
            g.st32(obj + 0x400u + 4u * i, callAt(0x206D58u)); // DuplicateString
        }
    args({g.ld32(obj + 0x264u)});
    // PS2RECOMP-QUIRK: add.s with host float rules
    ctx->f[13] = g.ldf(0x69FA04u);
    ctx->f[12] = add_s(ctx->f[13], g.ldf(0x69FA0Cu));
    callAt(0x1B6E28u); // SetFloatsC10
    for (uint32_t k = 0; k < 4u; ++k)
        g.st8(obj + 0x3DCu + k, 0u);
    return finish(obj);
}
