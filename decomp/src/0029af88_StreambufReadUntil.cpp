// 0x29AF88 StreambufReadUntil(streambuf, count, delimiter) (libio): reads up to the delimiter into a new buffer and
// returns it. Each call reads a chunk of up to 0x200 bytes into a stack buffer (0x29E670(sb, buffer, 0x200, delim,
// -1, &stop)); when 0x29E670 stopped on something (stop != -1) the next character is taken (0x29EEF8, sbumpc) into
// stop. The 64-bit *count grows by the chunk.
// If stop is -1 or the delimiter, the buffer is allocated (0x202220, *count + 1 bytes), ended with 0 at *count and
// the chunk copied to its end (0x1D7F70). Otherwise *count also counts stop, the rest is read by a recursive call,
// and the chunk plus stop's byte go in front of what it gave. Returns the buffer, or 0 when the allocation fails.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29AF88, StreambufReadUntil, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x280); // the game's stack frame: the chunk buffer at +0, stop at +0x200
    const uint32_t sb = arg(ctx, 0), count = arg(ctx, 1);
    const int32_t delimiter = static_cast<int8_t>(arg(ctx, 2));
    const uint32_t buffer = stackFrame.at(0), stopAt = stackFrame.at(0x200);
    // the game's prologue saves (sd into its frame, after the chunk buffer) and epilogue loads: a callee writing
    // past the buffer changes what the game restores
    const int savedRegs[7] = {16, 17, 18, 19, 20, 21, 31};
    for (int i = 0; i < 7; ++i)
        g.st64(stackFrame.at(0x210u + i * 0x10u), reg64(ctx, savedRegs[i]));
    auto finish = [&](uint32_t value) {
        for (int i = 0; i < 7; ++i)
            setReg64(ctx, savedRegs[i], g.ld64(stackFrame.at(0x210u + i * 0x10u)));
        return ret(ctx, value);
    };
    setReg(ctx, 19, static_cast<uint32_t>(delimiter)); // the callees save these
    setReg(ctx, 17, sb);
    setReg(ctx, 16, count);
    const uint32_t length = call(rdram, ctx, runtime, 0x29E670u,
                                 {sb, buffer, 0x200u, static_cast<uint32_t>(delimiter), 0xFFFFFFFFu, stopAt});
    const uint64_t lengthBits = reg64(ctx, 2);
    setReg(ctx, 21, 0xFFFFFFFFu);
    setReg64(ctx, 18, lengthBits);
    int32_t stop;
    if (static_cast<int32_t>(g.ld32(stopAt)) != -1)
    {
        stop = static_cast<int32_t>(call(rdram, ctx, runtime, 0x29EEF8u, {sb}));
        g.st32(stopAt, static_cast<uint32_t>(stop));
    }
    else
        stop = -1;
    const uint64_t before = g.ld64(count);
    setReg64(ctx, 20, before);
    const uint64_t total = before + length;
    g.st64(count, total);
    if (stop != -1 && stop != delimiter)
    {
        g.st64(count, total + 1u);
        const uint32_t rest = call(rdram, ctx, runtime, 0x29AF88u, {sb, count, static_cast<uint32_t>(delimiter)});
        if (rest == 0)
            return finish(0);
        const uint32_t at = static_cast<uint32_t>(before); // the chunk's place in the whole line
        call(rdram, ctx, runtime, 0x1D7F70u, {rest + at, buffer, length});
        g.st8(rest + at + length, g.ld8(stopAt));
        return finish(rest);
    }
    const uint32_t line = call(rdram, ctx, runtime, 0x202220u, {static_cast<uint32_t>(g.ld64(count) + 1u)});
    if (line == 0)
        return finish(0);
    g.st8(line + g.ld32(count), 0);
    call(rdram, ctx, runtime, 0x1D7F70u, {line + g.ld32(count) - length, buffer, length});
    return finish(line);
}
