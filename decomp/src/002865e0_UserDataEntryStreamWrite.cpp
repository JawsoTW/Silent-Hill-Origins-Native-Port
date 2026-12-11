// 0x2865E0 UserDataEntryStreamWrite(entry, stream): writes one user-data entry ({name +0, format +4, count +8,
// data +0xC}): the name's size with its 0 (strlen through RwEngineInstance +0xF4, 0 for no name; 0x249E08 from the
// stack) and the name itself when that is above 0 (RwStreamWrite 0x24D6A8), the format and the count (0x249E08),
// then the data: ints (format 1, 0x249E08) or reals (format 2, 0x249D70), count * 4 bytes, or strings (format 3:
// per string its size the same way, and the string when the size is above 0). Returns the stream, or 0 when a write
// fails or the format is none of those.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2865E0, UserDataEntryStreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: each size goes out from +0
    const uint32_t entry = arg(ctx, 0), stream = arg(ctx, 1);
    constexpr uint32_t kStrlen = 0x7310BCu; // RwEngineInstance (0x730FC8) +0xF4
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x50, 17}, {0x30, 19}, {0x60, 16}, {0x40, 18}, {0x20, 20}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x10, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x10, 31, false);
        return ret(ctx, value);
    };

    // a string: its size (with the 0; 0 when there is none), then the string when the size is above 0
    const uint32_t sizeAt = stackFrame.at(0);
    auto writeString = [&](uint32_t text) {
        g.st32(sizeAt, text != 0 ? call(rdram, ctx, runtime, g.ld32(kStrlen), {text}) + 1u : 0u);
        if (call(rdram, ctx, runtime, 0x249E08u, {stream, sizeAt, 4u}) == 0)
            return false;
        const uint32_t size = g.ld32(sizeAt);
        setReg(ctx, 6, size);
        if (static_cast<int32_t>(size) <= 0)
            return true;
        return call(rdram, ctx, runtime, 0x24D6A8u, {stream, text, size}) != 0;
    };
    if (!writeString(g.ld32(entry)))
        return finish(0);
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, entry + 4u, 4u}) == 0)
        return finish(0);
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, entry + 8u, 4u}) == 0)
        return finish(0);

    switch (g.ld32(entry + 4u))
    {
    case 1: // ints
        return finish(call(rdram, ctx, runtime, 0x249E08u, {stream, g.ld32(entry + 0xCu), g.ld32(entry + 8u) << 2}) != 0
                          ? stream : 0);
    case 2: // reals
        return finish(call(rdram, ctx, runtime, 0x249D70u, {stream, g.ld32(entry + 0xCu), g.ld32(entry + 8u) << 2}) != 0
                          ? stream : 0);
    case 3: // strings
    {
        const uint32_t strings = g.ld32(entry + 0xCu);
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(entry + 8u)); ++i)
            if (!writeString(g.ld32(strings + 4u * static_cast<uint32_t>(i))))
                return finish(0);
        return finish(stream);
    }
    default:
        return finish(0);
    }
}
