// 0x2731A0 OpenWithModeString(file, mode): turns an fopen-style mode string into flags for 0x272ED8(file, flags,
// 0, 0), whose result it returns. Each letter is looked for with 0x317470 (strchr-like): "+" = plus, "b" = binary;
// "r" gives 1 (0xB with +), "w" adds 6 and "a" adds 0xA (each with 1 more with +), and "b" adds 4 to the "a" case.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2731A0, OpenWithModeString, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t file = arg(ctx, 0), mode = arg(ctx, 1);
    const uint32_t plus = call(rdram, ctx, runtime, 0x317470u, {mode, 0x6B37E8u}) != 0 ? 1u : 0u;  // "+"
    const bool binary = call(rdram, ctx, runtime, 0x317470u, {mode, 0x6B37F0u}) != 0;             // "b"
    uint32_t flags = 0;
    if (call(rdram, ctx, runtime, 0x317470u, {mode, 0x6B37F8u}) != 0)                              // "r"
        flags = plus ? 0xBu : 1u;
    if (call(rdram, ctx, runtime, 0x317470u, {mode, 0x6B3800u}) != 0)                              // "w"
        flags = (flags | 6u) | plus;
    if (call(rdram, ctx, runtime, 0x317470u, {mode, 0x6B3808u}) != 0)                              // "a"
    {
        flags = (flags | 0xAu) | plus;
        if (binary)
            flags |= 4u;
    }
    call(rdram, ctx, runtime, 0x272ED8u, {file, flags, 0, 0});
    ctx->pc = reg(ctx, 31);
}
