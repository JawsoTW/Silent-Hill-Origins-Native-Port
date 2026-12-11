// 0x282660 PluginStreamWrite282660(stream, length, object) (plugin stream write callback; the extension is the
// pointer at object + *0x67E6E8): no extension = nothing to write. Objects with flag 0x1000000 (+8) go to 0x283610.
// Else writes a packed header word {count +0 low byte, +4 << 8, +0x10 << 16} (0x249E08 RwStreamWriteInt32), +4 bytes
// from +8 (0x24D6A8 RwStreamWrite), 4 * object's +0x14 bytes of ints from +0x14 (0x249E08), 16 times that of reals
// from +0x18 and 64 * count bytes of reals from +0xC (0x249D70), then 0x283C68(stream, extension). Returns stream,
// or NULL when any step fails.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x282660, PluginStreamWrite282660, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (the first callee is handed a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16); // s2
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint64_t stream64 = reg64(ctx, 4);
    const uint32_t stream = static_cast<uint32_t>(stream64), object = arg(ctx, 2);
    setReg(ctx, 7, object);
    const uint32_t ext = g.ld32(object + g.ld32(0x67E6E8u));
    if (ext == 0)
        return ret(ctx, stream);
    setReg(ctx, 5, object);
    if (g.ld32(object + 8u) & 0x1000000u)
        return ret(ctx, call(rdram, ctx, runtime, 0x283610u, {stream}) != 0 ? stream : 0u);
    const uint32_t header = ((g.ld32(ext + 0x10u) << 16) & 0xFF0000u) | ((g.ld32(ext + 4u) << 8) & 0xFF00u) | g.ld8(ext);
    const uint32_t ints = g.ld32(object + 0x14u);
    g.st32(frame.at(0), header);
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, frame.at(0), 4u}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, g.ld32(ext + 8u), g.ld32(ext + 4u)}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, g.ld32(ext + 0x14u), ints << 2}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x249D70u, {stream, g.ld32(ext + 0x18u), ints << 4}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x249D70u, {stream, g.ld32(ext + 0xCu), g.ld32(ext) << 6}) == 0)
        return ret(ctx, 0);
    return ret(ctx, call(rdram, ctx, runtime, 0x283C68u, {stream, ext}) != 0 ? stream : 0u);
}
