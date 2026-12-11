// 0x222768 InflateFast222768(strm, start) (zlib 1.2.x inflate_fast: decodes literal / length / distance codes
// while at least 6 input bytes and 258 output bytes are left). z_stream here: +0 next_in, +4 avail_in, +0x10
// next_out, +0x14 avail_out, +0x20 msg, +0x24 state. The state: +0 mode, +0x30 wsize, +0x34 whave, +0x38 write,
// +0x3C window, +0x40 hold (64 bits: the EE's unsigned long), +0x48 bits, +0x58 / +0x5C lencode / distcode,
// +0x60 / +0x64 lenbits / distbits. A code entry is 4 bytes: op, bits, val (u16). Table lookups mask the low 32
// bits of hold; the shifts take the low 6 bits of the count, as the EE's dsllv / dsrlv do. An end-of-block sets mode
// TYPE (11); a bad code or a distance too far back sets the message (0x6AA728 literal/length, 0x6AA710 distance
// code, 0x6AA6F0 too far back) and mode BAD (27). On the way out whole unused bytes go back to the input.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x222768, InflateFast222768, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xB0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t strm = reg(ctx, 4), start = reg(ctx, 5);
    const uint32_t state = g.ld32(strm + 0x24u);

    uint32_t in = g.ld32(strm) - 1u; // pre-increment pointers, as zlib's PUP() with OFF = 1
    const uint32_t last = in + (g.ld32(strm + 4u) - 5u);
    uint32_t out = g.ld32(strm + 0x10u) - 1u;
    const uint32_t availOut = g.ld32(strm + 0x14u);
    const uint32_t beg = out - (start - availOut);
    const uint32_t end = out + (availOut - 257u);
    const uint32_t wsize = g.ld32(state + 0x30u), whave = g.ld32(state + 0x34u);
    const uint32_t write = g.ld32(state + 0x38u), window = g.ld32(state + 0x3Cu);
    uint64_t hold = ld<uint64_t>(rdram, state + 0x40u);
    uint32_t bits = g.ld32(state + 0x48u);
    const uint32_t lcode = g.ld32(state + 0x58u), dcode = g.ld32(state + 0x5Cu);
    const uint32_t lmask = (1u << (g.ld32(state + 0x60u) & 31u)) - 1u;
    const uint32_t dmask = (1u << (g.ld32(state + 0x64u) & 31u)) - 1u;

    struct Code
    {
        uint32_t op, bits, val;
    };
    auto entry = [&](uint32_t table, uint32_t index)
    {
        const uint32_t w = g.ld32(table + index * 4u);
        return Code{w & 0xFFu, (w >> 8) & 0xFFu, w >> 16};
    };
    auto pull = [&]() // one more input byte into hold
    {
        hold += static_cast<uint64_t>(g.ld8(++in)) << (bits & 63u);
        bits += 8u;
    };
    auto drop = [&](uint32_t n)
    {
        hold >>= (n & 63u);
        bits -= n;
    };
    auto low = [&](uint32_t n) { return static_cast<uint32_t>(hold) & ((1u << (n & 31u)) - 1u); };
    auto copy = [&](uint32_t &from, uint32_t n) // n >= 1 bytes, one at a time (they may overlap)
    {
        do
            g.st8(++out, g.ld8(++from));
        while (--n);
    };

    for (;;)
    {
        if (bits < 15u)
        {
            pull();
            pull();
        }
        Code here = entry(lcode, static_cast<uint32_t>(hold) & lmask);
        for (;;) // dolen
        {
            drop(here.bits);
            if (here.op == 0 || (here.op & 0x10u) != 0 || (here.op & 0x40u) != 0)
                break;
            here = entry(lcode, here.val + low(here.op)); // second-level length code
        }
        if (here.op == 0) // a literal
        {
            g.st8(++out, static_cast<uint8_t>(here.val));
        }
        else if ((here.op & 0x10u) != 0) // a length
        {
            uint32_t len = here.val;
            const uint32_t extra = here.op & 15u;
            if (extra != 0)
            {
                if (bits < extra)
                    pull();
                len += low(extra);
                drop(extra);
            }
            if (bits < 15u)
            {
                pull();
                pull();
            }
            here = entry(dcode, static_cast<uint32_t>(hold) & dmask);
            for (;;) // dodist
            {
                drop(here.bits);
                if ((here.op & 0x10u) != 0 || (here.op & 0x40u) != 0)
                    break;
                here = entry(dcode, here.val + low(here.op)); // second-level distance code
            }
            if ((here.op & 0x10u) == 0)
            {
                g.st32(strm + 0x20u, 0x6AA710u); // "invalid distance code"
                g.st32(state, 27);
                break;
            }
            uint32_t dist = here.val;
            const uint32_t dextra = here.op & 15u;
            if (bits < dextra)
            {
                pull();
                if (bits < dextra)
                    pull();
            }
            dist += low(dextra);
            drop(dextra);
            uint32_t op = out - beg; // the most the output reaches back
            uint32_t from;
            if (dist > op) // partly from the window
            {
                op = dist - op;
                if (op > whave)
                {
                    g.st32(strm + 0x20u, 0x6AA6F0u); // "invalid distance too far back"
                    g.st32(state, 27);
                    break;
                }
                from = window - 1u;
                if (write == 0)
                {
                    from += wsize - op;
                    if (op < len)
                    {
                        len -= op;
                        copy(from, op);
                        from = out - dist;
                    }
                }
                else if (write < op) // wraps around the window's end
                {
                    from += wsize + write - op;
                    op -= write;
                    if (op < len)
                    {
                        len -= op;
                        copy(from, op);
                        from = window - 1u;
                        if (write < len)
                        {
                            len -= write;
                            copy(from, write);
                            from = out - dist;
                        }
                    }
                }
                else
                {
                    from += write - op;
                    if (op < len)
                    {
                        len -= op;
                        copy(from, op);
                        from = out - dist;
                    }
                }
                while (len > 2u)
                {
                    copy(from, 3);
                    len -= 3u;
                }
            }
            else // straight from the output
            {
                from = out - dist;
                do
                {
                    copy(from, 3);
                    len -= 3u;
                } while (len > 2u);
            }
            if (len != 0)
            {
                g.st8(++out, g.ld8(++from));
                if (len > 1u)
                    g.st8(++out, g.ld8(++from));
            }
        }
        else if ((here.op & 0x20u) != 0) // end of block
        {
            g.st32(state, 11);
            break;
        }
        else
        {
            g.st32(strm + 0x20u, 0x6AA728u); // "invalid literal/length code"
            g.st32(state, 27);
            break;
        }
        if (!(in < last && out < end))
            break;
    }

    const uint32_t back = bits >> 3; // whole bytes not used go back
    in -= back;
    bits -= back << 3;
    hold &= static_cast<uint32_t>((1u << (bits & 31u)) - 1u);
    g.st32(strm, in + 1u);
    g.st32(strm + 0x10u, out + 1u);
    g.st32(strm + 4u, in < last ? 5u + (last - in) : 5u - (in - last));
    const uint32_t availLeft = out < end ? 257u + (end - out) : 257u - (out - end);
    g.st32(strm + 0x14u, availLeft);
    g.st32(state + 0x48u, bits);
    st<uint64_t>(rdram, state + 0x40u, hold);
    setReg64(ctx, 2, sext(availLeft));
    ctx->pc = reg(ctx, 31);
}
