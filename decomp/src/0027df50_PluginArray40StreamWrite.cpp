// 0x27DF50 PluginArray40StreamWrite(stream, size, object): writes the plugin block at object + gp[-0x7810] ({count,
// entries of 0x40 bytes}): the count (0x249E08, 4 bytes), then per entry its name length + 1 (0 without a name;
// strlen at *(0x730FC8 + 0xF4)) and the name (0x24D6A8), the header {+8 flags, +0xC, +0x14 size, +0x18 n}
// (16 bytes), the +0x10 data (size bytes), then by flag the n-element arrays +0x20 (2: 12 bytes each), +0x24
// (0x10: 12), +0x28 (8: 4, written raw) and +0x2C (4: 8), and the 16 bytes at +0x30 (0x249D70 = converted writes).
// Returns the stream, or 0 when a write fails.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27DF50, PluginArray40StreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0); // the header at +0, the name length at +0x10
    constexpr uint32_t kRw = 0x730FC8u, kWriteInts = 0x249E08u, kWriteRaw = 0x24D6A8u, kWriteReals = 0x249D70u;
    const uint32_t stream = arg(ctx, 0);
    const uint32_t block = g.ld32(arg(ctx, 2) + g.ld32(reg(ctx, 28) - 0x7810u));
    const uint32_t header = stackFrame.at(0), lengthAt = stackFrame.at(0x10);

    if (call(rdram, ctx, runtime, kWriteInts, {stream, block, 4}) == 0) // a0 is still the stream
        return ret(ctx, 0);
    for (uint32_t i = 0; i < g.ld32(block); ++i)
    {
        const uint32_t entry = g.ld32(block + 4u) + i * 0x40u;
        if (const uint32_t name = g.ld32(entry + 4u); name != 0)
            g.st32(lengthAt, call(rdram, ctx, runtime, g.ld32(kRw + 0xF4u), {name}) + 1u);
        else
            g.st32(lengthAt, 0);
        if (call(rdram, ctx, runtime, kWriteInts, {stream, lengthAt, 4}) == 0)
            return ret(ctx, 0);
        if (const uint32_t name = g.ld32(entry + 4u); name != 0)
        {
            if (call(rdram, ctx, runtime, kWriteRaw, {stream, name, g.ld32(lengthAt)}) == 0)
                return ret(ctx, 0);
        }
        else
            setReg(ctx, 6, g.ld32(lengthAt)); // the game loads it either way
        g.st32(header + 0x0u, g.ld32(entry + 0x8u));
        g.st32(header + 0x4u, g.ld32(entry + 0xCu));
        g.st32(header + 0x8u, g.ld32(entry + 0x14u));
        g.st32(header + 0xCu, g.ld32(entry + 0x18u));
        if (call(rdram, ctx, runtime, kWriteInts, {stream, header, 0x10}) == 0)
            return ret(ctx, 0);
        if (call(rdram, ctx, runtime, kWriteRaw, {stream, g.ld32(entry + 0x10u), g.ld32(entry + 0x14u)}) == 0)
            return ret(ctx, 0);
        if (g.ld32(entry + 0x18u) != 0)
        {
            struct Part { uint32_t flag, at, elementSize, writer; };
            constexpr Part kParts[] = {{2, 0x20, 12, kWriteReals}, {0x10, 0x24, 12, kWriteReals},
                                       {8, 0x28, 4, kWriteRaw}, {4, 0x2C, 8, kWriteReals}};
            for (const Part &part : kParts)
            {
                if ((g.ld32(entry + 8u) & part.flag) == 0)
                    continue;
                const uint32_t size = g.ld32(entry + 0x18u) * part.elementSize;
                if (call(rdram, ctx, runtime, part.writer, {stream, g.ld32(entry + part.at), size}) == 0)
                    return ret(ctx, 0);
            }
        }
        if (call(rdram, ctx, runtime, kWriteReals, {stream, entry + 0x30u, 0x10}) == 0)
            return ret(ctx, 0);
    }
    return ret(ctx, stream);
}
