// 0x29E670 IoGetlineInfo29E670(fp, buf, n, delim, extract, eof) (C library, _IO_getline_info): copies up to n
// characters into buf until delim. *eof (when given) = 0, and -1 when the stream runs out (0x29CAA0 uflow). Whole
// runs of the get area are searched with memchr (0x312278) and copied with memcpy (0x1D7F70); the delimiter is
// stored and counted when extract > 0, skipped when extract == 0, and left unread when extract < 0 (a delimiter that
// came from uflow is put back by 0x29D130). Returns the number of characters stored.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29E670, IoGetlineInfo29E670, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    const uint32_t fp = arg(ctx, 0), buf = arg(ctx, 1), delim = arg(ctx, 3), eof = arg(ctx, 5);
    const int32_t extract = static_cast<int32_t>(arg(ctx, 4));
    uint64_t left = reg64(ctx, 6); // the game's first test looks at the whole register
    uint32_t out = buf;
    if (eof != 0)
        g.st32(eof, 0);
    const auto done = [&](uint32_t count) { return ret(ctx, count); };
    while (left != 0)
    {
        const uint32_t ptr = g.ld32(fp + 4u);
        const int32_t len = static_cast<int32_t>(g.ld32(fp + 8u) - ptr);
        setReg(ctx, 4, ptr);
        setReg(ctx, 6, static_cast<uint32_t>(len));
        if (len <= 0)
        {
            const uint32_t c = call(rdram, ctx, runtime, 0x29CAA0u, {fp});
            setReg(ctx, 5, c);
            if (c == 0xFFFFFFFFu)
            {
                if (eof != 0)
                    g.st32(eof, c);
                return done(out - buf);
            }
            if (c != delim)
            {
                g.st8(out, static_cast<uint8_t>(c));
                left = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(left) - 1u)));
                ++out;
                continue;
            }
            if (extract > 0)
            {
                g.st8(out, static_cast<uint8_t>(c));
                ++out;
            }
            else if (extract < 0)
                call(rdram, ctx, runtime, 0x29D130u, {fp});
            return done(out - buf);
        }
        uint64_t take = static_cast<uint64_t>(static_cast<int64_t>(len));
        if (!(take < left))
            take = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(left))));
        const uint32_t n32 = static_cast<uint32_t>(take);
        const uint32_t hit = call(rdram, ctx, runtime, 0x312278u, {ptr, delim, n32});
        const uint32_t from = g.ld32(fp + 4u);
        setReg(ctx, 5, from);
        if (hit == 0)
        {
            call(rdram, ctx, runtime, 0x1D7F70u, {out, from, n32});
            left = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(left) - n32)));
            out += n32;
            g.st32(fp + 4u, g.ld32(fp + 4u) + n32);
            continue;
        }
        const uint32_t stored = out - buf;
        uint32_t count = hit - from, next = hit;
        if (extract >= 0)
        {
            if (extract >= 1)
                count += 1u;
            next += 1u;
        }
        call(rdram, ctx, runtime, 0x1D7F70u, {out, from, count});
        g.st32(fp + 4u, next);
        return done(stored + count);
    }
    return done(out - buf);
}
