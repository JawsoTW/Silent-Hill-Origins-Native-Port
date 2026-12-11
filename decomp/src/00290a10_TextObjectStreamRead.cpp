// 0x290A10 TextObjectStreamRead(object, stream): reads a text object's strings and settings (RwStreamRead 0x24D518):
// the text's length and a float (each 4 bytes; a short read gives 0), the text (length + 1 bytes into a buffer of
// length + 3 from RwMalloc, RwEngineInstance +0x108, hint 0x101A7; the two bytes after it set to 0), the font name's
// length and, when it is not 0, the name (length + 1 bytes, its own buffer). Then flag 1 of +8 is cleared, +0xBC =
// 1.0, +0xB4 = a new object (0x28EF68), the font is set from the name (0x290E20; failing reports error 0x190 with
// plugin 0, 0x24A120 / 0x24A068, and sets flag 0x1000000) and the text given (0x2906C8; failing releases +0xB4 with
// 0x28F030 and gives 0). Last the chunk 0x1A2 is found (0x249C28) and +0xB4 read from it (0x28F370), and +0xBC =
// the float. Both buffers are freed (RwEngineInstance +0x10C) on every way out after they were made. Returns the
// object, or 0.
// PS2RECOMP-QUIRK: none of its own (f0 = 1.0 / the float where the game loads them).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x290A10, TextObjectStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xC0); // the game's stack frame: the error record at +0, the read words at +0x10..+0x20
    constexpr uint32_t kMalloc = 0x7310D0u, kFree = 0x7310D4u; // RwEngineInstance (0x730FC8) +0x108 / +0x10C
    constexpr uint32_t kHint = 0x101A7u;
    const uint32_t object = arg(ctx, 0), stream = arg(ctx, 1);
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
    auto saveRegister = [&](uint32_t offset, int r, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[r], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int r, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[r], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[r], q, 16);
    };
    constexpr struct { uint32_t offset; int r; } kSaved[] = {{0xA0, 17}, {0x80, 19}, {0xB0, 16}, {0x60, 21},
                                                             {0x90, 18}, {0x70, 20}, {0x50, 22}, {0x40, 23}};
    for (const auto &s : kSaved)
        saveRegister(s.offset, s.r, true);
    saveRegister(0x30, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &s : kSaved)
            loadRegister(s.offset, s.r, true);
        loadRegister(0x30, 31, false);
        return ret(ctx, value);
    };
    const uint32_t lengthAt = stackFrame.at(0x10), realAt = stackFrame.at(0x14), fontLengthAt = stackFrame.at(0x18);
    auto read = [&](uint32_t to, uint32_t size) { return call(rdram, ctx, runtime, 0x24D518u, {stream, to, size}); };
    auto release = [&](uint32_t buffer) { call(rdram, ctx, runtime, g.ld32(kFree), {buffer}); };

    const uint32_t got = read(lengthAt, 4);
    if (got != 4)
        return finish(0);
    if (read(realAt, 4) != got)
        return finish(0);
    const uint32_t text = call(rdram, ctx, runtime, g.ld32(kMalloc), {g.ld32(lengthAt) + 3u, kHint});
    setReg(ctx, 6, g.ld32(lengthAt));
    if (text == 0)
    {
        release(text);
        return finish(0);
    }
    if (read(text, g.ld32(lengthAt) + 1u) != g.ld32(lengthAt) + 1u || read(fontLengthAt, 4) != got)
    {
        release(text);
        return finish(0);
    }
    g.st8(g.ld32(lengthAt) + text + 1u, 0);
    g.st8(g.ld32(lengthAt) + text + 2u, 0);

    // the font name (none when its length is 0)
    uint32_t font = 0;
    bool fontRead = true;
    setReg(ctx, 4, g.ld32(fontLengthAt));
    if (g.ld32(fontLengthAt) != 0)
    {
        font = call(rdram, ctx, runtime, g.ld32(kMalloc), {g.ld32(fontLengthAt) + 1u, kHint});
        setReg(ctx, 6, g.ld32(fontLengthAt));
        fontRead = font != 0 && read(font, g.ld32(fontLengthAt) + 1u) == g.ld32(fontLengthAt) + 1u;
    }
    auto releaseBoth = [&]() {
        release(font);
        release(text);
    };
    if (!fontRead)
    {
        releaseBoth();
        return finish(0);
    }

    g.st32(object + 8u, g.ld32(object + 8u) & ~1u);
    ctx->f[0] = 1.0f;
    g.st32(object + 0xBCu, std::bit_cast<uint32_t>(ctx->f[0]));
    const uint32_t made = call(rdram, ctx, runtime, 0x28EF68u);
    g.st32(object + 0xB4u, made);
    uint32_t result = 0;
    if (made != 0)
    {
        if (call(rdram, ctx, runtime, 0x290E20u, {object, font}) == 0)
        {
            g.st32(stackFrame.at(0), 0x190u);
            const uint32_t code = call(rdram, ctx, runtime, 0x24A120u, {0});
            g.st32(stackFrame.at(4), code);
            call(rdram, ctx, runtime, 0x24A068u, {stackFrame.at(0)});
            g.st32(object + 8u, g.ld32(object + 8u) | 0x1000000u);
        }
        setReg(ctx, 4, object + 0xB0u);
        if (text == 0) // (not reached: the text was made above)
        {
            g.st32(object + 0xB0u, 0);
            g.st32(object + 0xB8u, 0);
            result = object;
        }
        else if (call(rdram, ctx, runtime, 0x2906C8u, {object + 0xB0u, text}) != 0)
            result = object;
        else
            call(rdram, ctx, runtime, 0x28F030u, {g.ld32(object + 0xB4u)});
    }
    setReg(ctx, 4, stream);
    if (result == 0)
    {
        releaseBoth();
        return finish(0);
    }
    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 0x1A2u, stackFrame.at(0x1C), stackFrame.at(0x20)}) == 0)
    {
        releaseBoth();
        return finish(0);
    }
    const uint32_t ok = call(rdram, ctx, runtime, 0x28F370u, {g.ld32(object + 0xB4u), stream});
    ctx->f[0] = std::bit_cast<float>(g.ld32(realAt));
    if (ok == 0)
    {
        releaseBoth();
        return finish(0);
    }
    g.st32(object + 0xBCu, std::bit_cast<uint32_t>(ctx->f[0]));
    releaseBoth();
    return finish(object);
}
