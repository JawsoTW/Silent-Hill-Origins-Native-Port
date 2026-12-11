// 0x2276C0 FindImageFormatForPath2276C0(path): takes the extension of path (the last '.' after the last ':', '/'
// and '\\', found with the engine's strrchr at 0x730FC8+0xDC; the '\\' result is only used for the '.' search)
// and looks it up in the image format list ([[gp-0x71E0] + 0x730FC8 + 0x21C], next at +0x30), comparing it with
// the names at +0 and +0x14 (the engine's compare at +0xE8). For a match with a reader (+0x28),
// 0x2274B0(path, 5, 0x227668, {reader, 0}) runs and the second word of that pair is returned; else 0.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2276C0, FindImageFormatForPath2276C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t engine = 0x730FC8u;
    const uint32_t path = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);

    auto strrchr = [&](uint32_t s, uint32_t c) { return call(rdram, ctx, runtime, g.ld32(engine + 0xDCu), {s, c}); };
    uint32_t name = path;
    if (uint32_t p = strrchr(name, ':'))
        name = p;
    if (uint32_t p = strrchr(name, '/'))
        name = p;
    uint32_t last = name;
    if (uint32_t p = strrchr(name, '\\'))
        last = p;
    const uint32_t ext = strrchr(last, '.');
    if (ext == 0)
        return ret(ctx, 0);

    auto compare = [&](uint32_t a, uint32_t b) { return call(rdram, ctx, runtime, g.ld32(engine + 0xE8u), {a, b}); };
    for (uint32_t format = g.ld32(g.ld32(gp - 0x71E0u) + engine + 0x21Cu); format != 0; format = g.ld32(format + 0x30u))
    {
        if (compare(format, ext) != 0 && compare(format + 0x14u, ext) != 0)
            continue;
        const uint32_t reader = g.ld32(format + 0x28u);
        if (reader == 0)
            return ret(ctx, 0);
        const uint32_t pair = frame.at(0);
        g.st32(pair, reader);
        g.st32(pair + 4u, 0);
        call(rdram, ctx, runtime, 0x2274B0u, {path, 5u, 0x227668u, pair});
        return ret(ctx, g.ld32(pair + 4u));
    }
    return ret(ctx, 0);
}
