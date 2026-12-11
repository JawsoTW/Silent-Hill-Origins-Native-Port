// 0x2A3780 StreamWriteBuffered (fp, buf, n): writes n bytes into the stream's buffer (+0x14 put pointer, +0x18 end, +0x1C base, +0x20 limit).
// For a line-buffered stream (flags 0xA00 both set) whose room (to +0x20) holds them, only up to the last newline goes in
// before a flush. What fits is copied (0x1D7F70 memcpy from 21 bytes, else byte by byte); anything left (or a newline)
// flushes (0x29C808 (fp, -1)), writes whole buffer-size blocks straight out (0x2A2E98; when the buffer is 128 bytes or more)
// and buffers the rest (0x29CCC8). Returns the bytes taken (less when a flush or write fails)
#include "decomp_d.h"

PS2X_DECOMP(0x2A3780, StreamWriteBuffered, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0), buf = arg(ctx, 1), n = arg(ctx, 2);
    if (n == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t from = buf, left = n;
    bool newline = false;
    uint32_t put = g.ld32(fp + 0x14);
    uint32_t room = g.ld32(fp + 0x18) - put;
    if ((g.ldu64(fp) & 0xA00) == 0xA00) // line buffered: room up to the limit, stopping after the last newline
    {
        room = g.ld32(fp + 0x20) - put;
        if (room >= n)
            for (uint32_t at = buf + n; buf < at;)
                if (g.ld8(--at) == '\n')
                {
                    room = at - buf + 1;
                    newline = true;
                    break;
                }
    }
    uint64_t a2 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(put)));
    if (room != 0)
    {
        const uint32_t take = n < room ? n : room;
        if (take >= 0x15)
        {
            jal(rdram, ctx, runtime, 0x1D7F70u, {put, buf, take}); // memcpy
            from = buf + take;
        }
        else
            for (uint32_t i = 0; i < take; ++i)
                g.st8(put + i, g.ld8(from++));
        a2 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(n - take)));
        g.st32(fp + 0x14, g.ld32(fp + 0x14) + take);
        left = n - take;
    }
    if (left == 0 && !newline)
    {
        ret(ctx, n - left);
        return;
    }
    setReg64(ctx, 6, a2);
    jal(rdram, ctx, runtime, 0x29C808u, {fp, 0xFFFFFFFFu}); // fflush
    if (reg64(ctx, 2) == ~0ull)
    {
        ret(ctx, n - left);
        return;
    }
    const uint32_t size = g.ld32(fp + 0x20) - g.ld32(fp + 0x1C);
    const uint32_t rest = size >= 0x80 ? left % size : 0;
    const uint32_t whole = left - rest;
    jal(rdram, ctx, runtime, 0x2A2E98u, {fp, from, whole}); // write the whole blocks straight out
    if (reg64(ctx, 2) == ~0ull)
    {
        ret(ctx, n - left);
        return;
    }
    left = rest;
    if (left != 0)
        left -= jal(rdram, ctx, runtime, 0x29CCC8u, {fp, from + whole, left}); // and buffer the rest
    ret(ctx, n - left);
}
