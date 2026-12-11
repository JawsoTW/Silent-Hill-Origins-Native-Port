// 0x24F4F8 StreamReadUnicodeString24F4F8(dest, stream, size): reads size bytes of a 16-bit string from the stream,
// 128 bytes at a time through a stack buffer (0x24D518), keeping the low byte of each character in dest. NULL dest:
// mallocs size bytes (hint 0x30002) first, out of memory reporting error 0x80000013 with the size. A short read
// gives NULL (and RwFrees a dest it made). Otherwise dest.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x24F4F8, StreamReadUnicodeString24F4F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x120);
    // the game's own frame holds what its prologue saved (the reader gets a pointer into it)
    const int kSaved[][2] = {{17, 0x100}, {19, 0xE0}, {20, 0xD0}, {21, 0xC0}, {16, 0x110}, {18, 0xF0}, {22, 0xB0}, {23, 0xA0}};
    for (const auto& save : kSaved)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(save[1]))), &ctx->r[save[0]], 16);
    st<uint64_t>(rdram, frame.at(0x90), reg64(ctx, 31));
    uint32_t dest = arg(ctx, 0);
    const uint32_t stream = arg(ctx, 1);
    uint32_t left = arg(ctx, 2);
    const bool made = dest == 0;
    if (made)
    {
        dest = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {left, 0x30002u});
        if (dest == 0)
        {
            const uint32_t error = frame.at(0x80);
            g.st32(error, 1);
            setReg(ctx, 2, 1);
            g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, left}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
    }
    const uint32_t buffer = frame.at(0);
    for (uint32_t out = dest; left != 0;)
    {
        const uint32_t chunk = left < 0x81u ? left : 0x80u;
        const uint32_t got = call(rdram, ctx, runtime, 0x24D518u, {stream, buffer, chunk});
        const uint32_t chars = got >> 1;
        if (got != chunk)
        {
            setReg(ctx, 7, chars);
            if (made)
                call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {dest});
            return ret(ctx, 0);
        }
        left -= got;
        for (uint32_t i = 0; i < chars; ++i)
            g.st8(out + i, g.ld8(buffer + 2u * i));
        out += chars;
    }
    return ret(ctx, dest);
}
