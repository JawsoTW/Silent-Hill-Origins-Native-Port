// 0x1B5448 ConstructLightObject(object, reader): constructor that reads an object's settings. After the base
// constructor (0x1AE5A0(object, reader)) the vtable +0x258 = 0x69C7F8, +0x264 = 1, the fields +0x268..+0x2CC are
// cleared (not +0x2BC) and +0x278 / +0x27C start as the object's +0 / +4. Then the quoted keys at 0x69C6A0.. are read
// from the reader: floats (ReadQuotedFloat_197BA0), values (ReadQuotedValue 0x197F00), flags (ReadQuotedFlag 0x197A90)
// and texts (ReadQuotedText 0x197CB0 into a cleared 0x80-byte buffer; a non-empty one is copied, DuplicateString, or
// hashed, IdHash with -1). The mode text sets +0x29C to 0, 1 or 2 when it equals the string at 0x69C6F8, 0x69C700 or
// 0x69C708. The keys from 0x69C780 are read only when the flag +0x2A0 is set. The colour number (default 0xFF) is
// stored as four bytes at +0x260..+0x263, highest first. Returns the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B5448, ConstructLightObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0), reader = arg(ctx, 1);
    const Frame frame(ctx, 0x260);
    const int saves[5][2] = {{16, 0x250}, {18, 0x230}, {19, 0x220}, {17, 0x240}, {31, 0x210}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    // ReadQuotedFloat / Value / Flag: (reader, key, field)
    const auto read = [&](uint32_t fn, uint32_t key, uint32_t field) {
        setReg(ctx, 4, reader);
        setReg(ctx, 5, key);
        setReg(ctx, 6, object + field);
        callAt(fn);
    };
    constexpr uint32_t kFloat = 0x197BA0u, kValue = 0x197F00u, kFlag = 0x197A90u;
    // a text into a cleared buffer; true when it is not empty (a0 = the buffer then)
    const auto readText = [&](uint32_t key, uint32_t buffer) {
        setReg(ctx, 4, buffer);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 0x80u);
        callAt(0x3124F4u); // memset(buffer, 0, 0x80)
        setReg(ctx, 4, reader);
        setReg(ctx, 5, key);
        setReg(ctx, 6, buffer);
        setReg(ctx, 7, 0x80u);
        callAt(0x197CB0u); // ReadQuotedText
        const int8_t first = static_cast<int8_t>(g.ld8(buffer));
        setReg(ctx, 3, static_cast<uint32_t>(static_cast<int32_t>(first)));
        setReg(ctx, 4, buffer);
        return first != 0;
    };
    const auto copyText = [&](uint32_t key, uint32_t buffer, uint32_t field) {
        if (!readText(key, buffer))
            return;
        setReg(ctx, 5, 0u);
        g.st32(object + field, callAt(0x206D58u)); // DuplicateString
    };
    const auto hashText = [&](uint32_t key, uint32_t buffer, uint32_t field) {
        if (!readText(key, buffer))
            return;
        setReg(ctx, 5, 0xFFFFFFFFu);
        g.st32(object + field, callAt(0x197100u)); // IdHash
    };
    setReg(ctx, 16, object);
    setReg(ctx, 18, reader);

    callAt(0x1AE5A0u); // base constructor (object, reader)
    setReg(ctx, 19, 1u);
    ctx->f[1] = g.ldf(object);
    ctx->f[0] = g.ldf(object + 4u);
    setReg(ctx, 2, 0x69C7F8u);
    g.st32(object + 0x264u, 1u);
    for (uint32_t off = 0x268u; off <= 0x2CCu; off += 4)
        if (off != 0x278u && off != 0x27Cu && off != 0x2BCu)
            g.st32(object + off, 0u);
    g.stf(object + 0x278u, ctx->f[1]);
    g.stf(object + 0x27Cu, ctx->f[0]);
    g.st32(object + 0x258u, 0x69C7F8u);
    const uint32_t sp = frame.at(0u);
    read(kFloat, 0x69C6A0u, 0x278u);
    read(kFloat, 0x69C6A8u, 0x27Cu);
    copyText(0x69C6B0u, sp, 0x270u);
    read(kFloat, 0x69C6B8u, 0x288u);
    read(kValue, 0x69C6C8u, 0x280u);
    read(kValue, 0x69C6D8u, 0x284u);
    const uint32_t modeText = sp + 0x80u;
    setReg(ctx, 17, modeText);
    if (readText(0x69C6E8u, modeText))
    {
        static const uint32_t kModes[3] = {0x69C6F8u, 0x69C700u, 0x69C708u};
        for (uint32_t mode = 0; mode < 3u; ++mode)
        {
            setReg(ctx, 5, modeText);
            setReg(ctx, 4, kModes[mode]);
            if (callAt(0x31287Cu) == 0) // strcmp
            {
                if (mode == 2u)
                    setReg(ctx, 2, 2u);
                g.st32(object + 0x29Cu, mode);
                break;
            }
            setReg(ctx, 4, 0x6A0000u);
        }
    }
    setReg(ctx, 5, 0x6A0000u);
    read(kFlag, 0x69C710u, 0x264u);
    setReg(ctx, 17, sp + 0x100u);
    copyText(0x69C720u, sp + 0x100u, 0x268u);
    read(kFloat, 0x69C730u, 0x28Cu);
    read(kFloat, 0x69C740u, 0x290u);
    read(kFloat, 0x69C750u, 0x294u);
    read(kFloat, 0x69C760u, 0x298u);
    read(kFlag, 0x69C770u, 0x2A0u);
    const uint32_t text = sp + 0x180u;
    setReg(ctx, 3, g.ld32(object + 0x2A0u));
    setReg(ctx, 17, text);
    if (g.ld32(object + 0x2A0u) != 0)
    {
        read(kFloat, 0x69C780u, 0x2A4u);
        copyText(0x69C790u, text, 0x26Cu);
    }
    const uint32_t colour = sp + 0x200u;
    setReg(ctx, 2, 0xFFu);
    g.st32(colour, 0xFFu);
    setReg(ctx, 5, 0x69C7A8u);
    setReg(ctx, 6, colour);
    setReg(ctx, 4, reader);
    callAt(0x197DC8u); // ReadQuotedNumber
    const uint32_t value = g.ld32(colour);
    setReg(ctx, 7, g.ld8(colour));
    setReg(ctx, 6, value >> 8);
    setReg(ctx, 2, value >> 24);
    setReg(ctx, 3, value >> 16);
    g.st8(object + 0x262u, static_cast<uint8_t>(value >> 8));
    g.st8(object + 0x261u, static_cast<uint8_t>(value >> 16));
    g.st8(object + 0x263u, g.ld8(colour));
    g.st8(object + 0x260u, static_cast<uint8_t>(value >> 24));
    setReg(ctx, 5, 0x69C7B8u);
    setReg(ctx, 4, reader);
    setReg(ctx, 6, object + 0x2B0u);
    callAt(kFlag);
    hashText(0x69C7C8u, text, 0x2C0u);
    hashText(0x69C7E0u, text, 0x2C4u);
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ret(ctx, object);
}
