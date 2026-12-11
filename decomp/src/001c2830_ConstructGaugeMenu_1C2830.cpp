// 0x1C2830 ConstructGaugeMenu(obj, reader): constructor of a menu object with three coloured entries. After the base
// constructor (0x1AE5A0) it sets the vtable +0x258 = 0x69E0F8, +0x824 = 3.0303030, clears its fields, the 0x28 bytes
// at +0x828 and the 8 at +0x80C (memset 0x3124F4). From the reader it copies the texts 0x69DFC0 / D0 into +0x260 /
// +0x264 (DuplicateString 0x206D58) and takes the ids of 0x69DFE0 / F0 / 0x69E000 into +0x80C..+0x814 (IdHash 0x197100
// with -1), each left as it is when empty and read into a cleared 0x80-byte buffer (ReadQuotedText 0x197CB0); eight
// floats 0x69E010.. go into +0x26C..+0x288 (ReadQuotedFloat_197BA0). The three 12-byte entries at +0x850 are cleared,
// their +8 words set to 1, then each gets a copy of the text keyed by [0x339808 + 4i] and a colour keyed by
// [0x339818 + 4i] (ReadQuotedNumber 0x197DC8, -1 when missing) as four bytes at +8, high byte first. Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C2830, ConstructGaugeMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), reader = arg(ctx, 1);
    const Frame frame(ctx, 0x130);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{17, 0x110}, {18, 0x100}, {16, 0x120}, {19, 0xF0}, {20, 0xE0},
                              {21, 0xD0},  {22, 0xC0},  {23, 0xB0},  {30, 0xA0}, {31, 0x90}};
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
    // the text under key in the cleared buffer: true when it is not empty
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

    callAt(0x1AE5A0u); // the base constructor (obj, reader)
    for (uint32_t off = 0x260u; off <= 0x28Cu; off += 4u)
        g.st32(obj + off, 0u);
    for (uint32_t off : {0x814u, 0x818u, 0x81Cu, 0x820u, 0x874u, 0x878u})
        g.st32(obj + off, 0u);
    g.st32(obj + 0x258u, 0x69E0F8u);
    ctx->f[0] = std::bit_cast<float>(0x4041F07Cu);
    g.stf(obj + 0x824u, ctx->f[0]);
    args({obj + 0x828u, 0u, 0x28u});
    callAt(kMemset);
    args({obj + 0x80Cu, 0u, 8u});
    callAt(kMemset);
    copyText(0x69DFC0u, obj + 0x260u);
    copyText(0x69DFD0u, obj + 0x264u);
    readId(0x69DFE0u, obj + 0x80Cu);
    readId(0x69DFF0u, obj + 0x810u);
    readId(0x69E000u, obj + 0x814u);
    const uint32_t floats[8][2] = {{0x69E010u, 0x26Cu}, {0x69E020u, 0x284u}, {0x69E028u, 0x270u}, {0x69E038u, 0x274u},
                                   {0x69E048u, 0x278u}, {0x69E058u, 0x27Cu}, {0x69E068u, 0x280u}, {0x69E078u, 0x288u}};
    for (const auto &fl : floats)
    {
        args({reader, fl[0], obj + fl[1]});
        callAt(0x197BA0u); // ReadQuotedFloat_197BA0
    }
    args({obj + 0x850u, 0u, 0x24u});
    callAt(kMemset);
    g.st32(sp + 0x84u, sp + 0x80u);
    for (uint32_t off : {0x86Cu, 0x860u, 0x854u})
        g.st32(obj + off, 1u);
    for (uint32_t i = 0; i < 3u; ++i)
    {
        const uint32_t entry = obj + 0x850u + 0xCu * i;
        copyText(g.ld32(0x339808u + 4u * i), entry);
        g.st32(sp + 0x80u, ~0u);
        args({reader, g.ld32(0x339818u + 4u * i), sp + 0x80u});
        callAt(0x197DC8u); // ReadQuotedNumber
        const uint32_t colour = g.ld32(sp + 0x80u);
        g.st8(entry + 8u, static_cast<uint8_t>(colour >> 24));
        g.st8(entry + 9u, static_cast<uint8_t>(colour >> 16));
        g.st8(entry + 10u, static_cast<uint8_t>(colour >> 8));
        g.st8(entry + 11u, static_cast<uint8_t>(colour));
    }
    return finish(obj);
}
