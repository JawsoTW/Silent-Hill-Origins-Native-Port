// 0x251F68 WriteNamedEntries(table, stream): table = {.., count +4, .., entries +0x10 (0x24 bytes each: a pointer,
// then a 32-byte name)}. For each entry writes the name (0x249D70(stream, name, 0x20)) and then the entry's pointer
// as an offset from the first entry (0x249E08(stream, &word, 4), a stack word). Returns 1, or 0 when a write fails.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x251F68, WriteNamedEntries, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x80);
    const uint32_t table = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t base = g.ld32(table + 0x10);
    if (static_cast<int32_t>(g.ld32(table + 4)) <= 0)
        return ret(ctx, 1);
    const uint32_t word = stackFrame.at(0);
    int32_t i = 0;
    uint32_t entry = base;
    do
    {
        call(rdram, ctx, runtime, 0x249D70u, {stream, entry + 4, 0x20});
        if (reg64(ctx, 2) == 0)
            return ret(ctx, 0);
        const uint32_t offset = g.ld32(entry) - base;
        g.st32(word, offset);
        setReg(ctx, 2, offset);
        call(rdram, ctx, runtime, 0x249E08u, {stream, word, 4});
        if (reg64(ctx, 2) == 0)
            return ret(ctx, 0);
        ++i;
        entry += 0x24;
    } while (i < static_cast<int32_t>(g.ld32(table + 4)));
    ret(ctx, 1);
}
