// 0x31F798 __sfvwrite (fp, uio): newlib's gathered write into a FILE: nothing for uio->resid 0; sets the file up for writing
// (__swsetup 0x31FCF8) when needed (-1 when that fails); then copies the iov pieces (8 bytes each from uio->+0): unbuffered files
// (flag 2) write at most 1024 bytes per call through fp->_write (+0x24, cookie +0x1C); string files (0x200) only fill the buffer;
// fully buffered ones fill / flush (0x313228) / write whole buffers (_size +0x14); line-buffered ones (flag 1) also flush at each
// newline (memchr 0x312278); copies are memmove 0x3123F8; returns 0, or -1 with flag 0x40 (error) set when a write or flush fails
#include "decomp_d.h"

PS2X_DECOMP(0x31F798, __sfvwrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t fp = arg(ctx, 0), uio = arg(ctx, 1);
    // the FILE fields
    const uint32_t pAt = fp, wAt = fp + 8, flagsAt = fp + 0xC, baseAt = fp + 0x10, sizeAt = fp + 0x14, cookieAt = fp + 0x1C;
    const uint32_t writeAt = fp + 0x24, residAt = uio + 8;
    const auto fail = [&] {
        g.st16(flagsAt, g.ld16(flagsAt) | 0x40);
        ret(ctx, 0xFFFFFFFFu);
    };
    const auto memmove = [&](uint32_t to, uint32_t from, uint32_t n) { jal(rdram, ctx, runtime, 0x3123F8u, {to, from, n}); };
    const auto fflush = [&] { return jal(rdram, ctx, runtime, 0x313228u, {fp}) != 0; };

    uint32_t len = g.ld32(residAt);
    if (len == 0)
    {
        ret(ctx, 0);
        return;
    }
    if ((g.ld16(flagsAt) & 8) == 0 || g.ld32(baseAt) == 0)
    {
        if (jal(rdram, ctx, runtime, 0x31FCF8u, {fp}) != 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
    }
    const uint32_t flags = g.ld16(flagsAt);
    uint32_t iov = g.ld32(uio), p = 0;
    len = 0;
    // the next non-empty iov piece
    const auto nextPiece = [&] {
        do
        {
            p = g.ld32(iov);
            len = g.ld32(iov + 4);
            iov += 8;
        } while (len == 0);
    };
    // uio->resid -= w; true while some is left
    const auto consumed = [&](uint32_t w) {
        p += w;
        len -= w;
        g.st32(residAt, g.ld32(residAt) - w);
        return g.ld32(residAt) != 0;
    };

    if ((flags & 2) != 0)
    {
        // unbuffered: write straight through, 1024 bytes at most
        do
        {
            const uint32_t write = g.ld32(writeAt);
            if (len == 0)
                nextPiece();
            const int32_t w = static_cast<int32_t>(jal(rdram, ctx, runtime, write, {g.ld32(cookieAt), p, len < 0x401 ? len : 0x400u}));
            if (w <= 0)
                return fail();
        } while (consumed(static_cast<uint32_t>(reg(ctx, 2))));
        ret(ctx, 0);
        return;
    }

    if ((flags & 1) == 0)
    {
        // fully buffered (or a string)
        do
        {
            const uint32_t fl = g.ld16(flagsAt);
            uint32_t w = g.ld32(wAt);
            if (len == 0)
                nextPiece();
            if ((fl & 0x200) != 0)
            {
                // a string: copy what fits, but count all of it
                if (len < w)
                    w = len;
                memmove(g.ld32(pAt), p, w);
                g.st32(wAt, g.ld32(wAt) - w);
                g.st32(pAt, g.ld32(pAt) + w);
                w = len;
            }
            else if (g.ld32(baseAt) < g.ld32(pAt) && w < len)
            {
                // fill the buffer and flush it
                memmove(g.ld32(pAt), p, w);
                g.st32(pAt, g.ld32(pAt) + w);
                if (fflush())
                    return fail();
            }
            else if (len < g.ld32(sizeAt))
            {
                w = len;
                memmove(g.ld32(pAt), p, w);
                g.st32(wAt, g.ld32(wAt) - w);
                g.st32(pAt, g.ld32(pAt) + w);
            }
            else
            {
                // at least a whole buffer: write it directly
                const int32_t written = static_cast<int32_t>(jal(rdram, ctx, runtime, g.ld32(writeAt), {g.ld32(cookieAt), p, g.ld32(sizeAt)}));
                if (written <= 0)
                    return fail();
                w = static_cast<uint32_t>(written);
            }
            if (!consumed(w))
                break;
        } while (true);
        ret(ctx, 0);
        return;
    }

    // line buffered: also flush after each newline
    bool haveNewline = false;
    uint32_t nldist = 0, w = 0;
    do
    {
        if (len == 0)
        {
            haveNewline = false;
            nextPiece();
        }
        if (!haveNewline)
        {
            const uint32_t nl = jal(rdram, ctx, runtime, 0x312278u, {p, 0xA, len});
            nldist = nl != 0 ? nl - (p - 1) : len + 1;
            haveNewline = true;
        }
        const uint32_t size = g.ld32(sizeAt);
        const uint32_t s = len < nldist ? len : nldist;
        const uint32_t bufP = g.ld32(pAt);
        setReg(ctx, 7, s); // left in a3 / t0 / t1 for the calls below
        setReg(ctx, 8, bufP);
        setReg(ctx, 9, size);
        w = g.ld32(wAt) + size;
        if (g.ld32(baseAt) < bufP && static_cast<int32_t>(w) < static_cast<int32_t>(s))
        {
            memmove(bufP, p, w);
            g.st32(pAt, g.ld32(pAt) + w);
            nldist -= w;
            if (fflush())
                return fail();
        }
        else if (static_cast<int32_t>(s) < static_cast<int32_t>(size))
        {
            w = s;
            memmove(g.ld32(pAt), p, w);
            g.st32(wAt, g.ld32(wAt) - w);
            g.st32(pAt, g.ld32(pAt) + w);
            nldist -= w;
        }
        else
        {
            const int32_t written = static_cast<int32_t>(jal(rdram, ctx, runtime, g.ld32(writeAt), {g.ld32(cookieAt), p, size}));
            w = static_cast<uint32_t>(written);
            nldist -= w;
            if (written <= 0)
                return fail();
        }
        if (nldist == 0)
        {
            // the newline went in: flush
            if (fflush())
                return fail();
            haveNewline = false;
        }
    } while (consumed(w));
    ret(ctx, 0);
}
