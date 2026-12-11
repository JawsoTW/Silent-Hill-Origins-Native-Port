// 0x2A30E8 StreamPutcFlush (fp, c): newlib's __swbuf: puts c into the stream fp's write buffer, setting the buffer up first (0x29CC08
// __smakebuf when there is none; +0x1C buffer, +0x10 base, +0x14 next, +0x18 room, +0x20 end, flags +0 | 0x800) and flushing
// through 0x2A2E98 (fp, base, length) when it is full, when the stream is unbuffered (flags & 2) or line buffered (0x200) at a
// newline, and when c is -1 (just a flush). A read-only stream (flags & 8) gets EBADF. Returns c & 0xFF, or -1 on an error
#include "decomp_d.h"

PS2X_DECOMP(0x2A30E8, StreamPutcFlush, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0);
    const int64_t c = static_cast<int64_t>(reg64(ctx, 5));
    uint32_t flags = g.ld32(fp);
    if ((flags & 8) != 0)
    {
        g.st32(fp, flags | 0x20); // error
        g.st32(jal(rdram, ctx, runtime, 0x312268u), 9); // errno = EBADF
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const auto flush = [&](uint32_t next) {
        const uint32_t base = g.ld32(fp + 0x10);
        return jal(rdram, ctx, runtime, 0x2A2E98u, {fp, base, next - base});
    };
    if ((flags & 0x800) == 0) // set the buffer up for writing
    {
        uint32_t next;
        if (g.ld32(fp + 0x10) == 0)
        {
            jal(rdram, ctx, runtime, 0x29CC08u, {fp, flags}); // __smakebuf
            const uint32_t buffer = g.ld32(fp + 0x1C);
            flags = g.ld32(fp);
            g.st32(fp + 8, buffer);
            g.st32(fp + 0xC, buffer);
            g.st32(fp + 4, buffer);
        }
        next = g.ld32(fp + 4);
        const uint32_t end = g.ld32(fp + 0x20);
        if (next == end)
        {
            next = g.ld32(fp + 0x1C);
            g.st32(fp + 4, next);
            g.st32(fp + 8, next);
        }
        const uint32_t size = g.ld32(fp + 8);
        g.st32(fp + 0x18, end);
        g.st32(fp + 0xC, size);
        g.st32(fp + 0x14, next);
        g.st32(fp + 0x10, next);
        g.st32(fp + 4, size);
        if ((flags & 0x202) != 0)
            g.st32(fp + 0x18, next);
        g.st32(fp, flags | 0x800);
    }
    uint32_t next = g.ld32(fp + 0x14);
    if (c == -1)
    {
        ret(ctx, flush(next));
        return;
    }
    if (next == g.ld32(fp + 0x20)) // full
    {
        if (flush(next) == 0xFFFFFFFFu)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        next = g.ld32(fp + 0x14);
    }
    g.st8(next, static_cast<uint32_t>(c));
    ++next;
    g.st32(fp + 0x14, next);
    const uint32_t now = g.ld32(fp);
    if ((now & 2) != 0 || ((now & 0x200) != 0 && c == 10))
    {
        if (flush(next) == 0xFFFFFFFFu)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
    }
    ret(ctx, static_cast<uint32_t>(c) & 0xFF);
}
