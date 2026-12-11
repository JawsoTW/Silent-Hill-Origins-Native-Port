// 0x274DF8 JoinPath(path, size, prefix, rest, separator): when both fit (strlen 0x312AE0 of each, their sum below
// size), copies prefix (RwEngineInstance strcpy +0xCC) and then rest with its 0, turning every '/' and '\\' of rest
// into separator (a signed char). Returns path, or 0 when they do not fit.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x274DF8, JoinPath, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x80); // the game's stack frame: callees see the same stack addresses
    const uint32_t path = arg(ctx, 0), size = arg(ctx, 1), prefix = arg(ctx, 2), rest = arg(ctx, 3);
    const uint8_t separator = static_cast<uint8_t>(arg(ctx, 4));
    const int32_t prefixLength = static_cast<int32_t>(call(rdram, ctx, runtime, 0x312AE0u, {prefix}));
    const int32_t restLength = static_cast<int32_t>(call(rdram, ctx, runtime, 0x312AE0u, {rest}));
    if (static_cast<int32_t>(size - 1u) < prefixLength + restLength)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, g.ld32(0x731094u), {path, prefix}); // RwEngineInstance +0xCC strcpy
    if (restLength < 0)
        return ret(ctx, path);
    const uint32_t to = path + static_cast<uint32_t>(prefixLength);
    for (uint32_t i = 0; i <= static_cast<uint32_t>(restLength); ++i)
    {
        const uint8_t c = g.ld8(rest + i);
        g.st8(to + i, (c == '/' || c == '\\') ? separator : c);
    }
    return ret(ctx, path);
}
