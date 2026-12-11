// 0x24F3E8 StreamReadBytes24F3E8(buffer, stream, size) (RenderWare stream read): a NULL buffer is allocated first
// (RwMalloc, hint 0x30002; failure reports error 0x80000013 with the size and gives NULL). The bytes are read in
// pieces of up to 64 through a stack buffer (0x24D518) and copied over; a short read gives NULL. Returns the buffer.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x24F3E8, StreamReadBytes24F3E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    // the game's own frame holds what its prologue saved (the callees are handed pointers into it)
    for (int i = 0; i < 6; ++i) // s5 at +0x60 up to s0 at +0xB0, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x60u + 0x10u * i)), &ctx->r[21 - i], 16);
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));
    uint32_t buffer = arg(ctx, 0);
    const uint32_t stream = arg(ctx, 1), piece = frame.at(0);
    uint32_t left = arg(ctx, 2);
    if (buffer == 0)
    {
        buffer = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {left, 0x30002u});
        if (buffer == 0)
        {
            const uint32_t error = frame.at(0x40);
            g.st32(error, 1);
            setReg(ctx, 2, 1);
            g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, left}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
    }
    uint32_t out = buffer;
    while (left != 0)
    {
        const uint32_t n = left < 0x41u ? left : 0x40u;
        const uint32_t got = call(rdram, ctx, runtime, 0x24D518u, {stream, piece, n});
        left -= n;
        if (got != n)
            return ret(ctx, 0);
        for (uint32_t i = 0; i < n; ++i)
        {
            const uint8_t b = g.ld8(piece + i);
            setReg(ctx, 3, b);
            g.st8(out + i, b);
        }
        setReg(ctx, 5, n);
        setReg(ctx, 4, out + n - 1u);
        setReg(ctx, 6, out + n);
        out += n;
    }
    return ret(ctx, buffer);
}
