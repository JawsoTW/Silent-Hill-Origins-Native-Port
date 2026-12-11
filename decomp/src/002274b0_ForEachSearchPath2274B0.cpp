// 0x2274B0 ForEachSearchPath2274B0(name, extra, callback, data): when name is absolute (0x24F758), or the engine's
// search path ([[0x6B3E90] + 0x730FC8 + 4]) is NULL or empty, copies name into a new block of strlen(name) + extra
// bytes (0x226C40) and runs callback(block, data). Else, for each ';'-separated part of the search path, it makes
// part + name in a new block and runs callback(block, data) until the callback returns 0 or the parts run out
// (the game looks for each ';' twice and never frees the blocks). Returns name, or 0 when an allocation fails.
// String helpers are the engine's (0x730FC8 + 0xCC strcpy, +0xE0 strchr, +0xF4 strlen).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2274B0, ForEachSearchPath2274B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xB0);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[30], 16);
    const uint32_t name = arg(ctx, 0), extra = arg(ctx, 1), data = arg(ctx, 3);
    g.st32(frame.at(0), arg(ctx, 2));
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[22], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[19], 16);

    const uint32_t engine = 0x730FC8u;
    auto strcpy = [&](uint32_t d, uint32_t s) { call(rdram, ctx, runtime, g.ld32(engine + 0xCCu), {d, s}); };
    auto strchr = [&](uint32_t s, uint32_t c) { return call(rdram, ctx, runtime, g.ld32(engine + 0xE0u), {s, c}); };
    auto strlen = [&](uint32_t s) { return call(rdram, ctx, runtime, g.ld32(engine + 0xF4u), {s}); };
    auto callback = [&](uint32_t block)
    {
        const uint32_t fn = g.ld32(frame.at(0));
        setReg(ctx, 3, fn);
        return call(rdram, ctx, runtime, fn, {block, data});
    };

    uint32_t part = g.ld32(g.ld32(0x6B3E90u) + engine + 4u);
    const bool absolute = call(rdram, ctx, runtime, 0x24F758u) != 0;
    if (absolute || part == 0 || static_cast<int8_t>(g.ld8(part)) == 0)
    {
        const uint32_t block = call(rdram, ctx, runtime, 0x226C40u, {strlen(name) + extra});
        if (block == 0)
            return ret(ctx, 0);
        strcpy(block, name);
        callback(block);
        return ret(ctx, name);
    }
    for (;;)
    {
        strchr(part, ';');
        uint32_t next = strchr(part, ';');
        uint32_t length = next - part;
        if (next != 0)
            ++next;
        else
            length = strlen(part);
        const uint32_t block = call(rdram, ctx, runtime, 0x226C40u, {length + strlen(name) + extra});
        if (block == 0)
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x1D7F70u, {block, part, length});
        strcpy(block + length, name);
        if (callback(block) == 0 || next == 0)
            return ret(ctx, name);
        part = next;
        if (static_cast<int8_t>(g.ld8(part)) == 0)
            return ret(ctx, name);
    }
}
