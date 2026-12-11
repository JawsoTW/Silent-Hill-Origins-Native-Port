// 0x2A3318 StreamSeek (stream, offset, whence, seek): moves a buffered stream (+0 flags, +4 read pointer, +8 end, +0xC/+0x10/+0x14/+0x18
// buffer marks, +0x1C buffer, +0x20 buffer end, +0x40 64-bit file position, +0x50 operations: +0x6C read, +0x7C seek, +0x8C
// stat). seek 0 means "where am I" (offset 0 from the current place). Pending writes are flushed (0x29C708), a missing
// buffer is made (0x29CC08); a target inside the buffer just moves the pointer, else (unless flag 4) the file is moved to
// the buffer-aligned spot and the rest read in; anything else drops the buffer (0x29D558) and seeks directly. Returns the
// new position or -1
#include "decomp_d.h"

PS2X_DECOMP(0x2A3318, StreamSeek, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xD0);
    const uint32_t s = arg(ctx, 0);
    int64_t offset = static_cast<int64_t>(reg64(ctx, 5)), whence = static_cast<int64_t>(reg64(ctx, 6));
    const uint32_t sp = frame.at(0);
    const bool unread = g.ld32(s + 0xC) == g.ld32(s + 8) && g.ld32(s + 0x10) == g.ld32(s + 0x14);
    const bool writing = g.ld32(s + 0x10) < g.ld32(s + 0x14);
    if (reg64(ctx, 7) == 0)
    {
        whence = 1;
        offset = 0;
    }
    const auto ret64 = [&](int64_t v) { setReg64(ctx, 2, static_cast<uint64_t>(v)); retVoid(ctx); };
    if (writing || (g.ld32(s) & 0x800) != 0)
    {
        jal(rdram, ctx, runtime, 0x29C708u, {s});
        if (reg64(ctx, 2) != 0)
        {
            ret64(-1);
            return;
        }
    }
    if (g.ld32(s + 0x1C) == 0)
    {
        jal(rdram, ctx, runtime, 0x29CC08u, {s});
        const uint32_t buf = g.ld32(s + 0x1C);
        for (uint32_t at : {8u, 0x14u, 0x10u, 0x18u, 0xCu, 4u})
            g.st32(s + at, buf);
    }
    // every mark back on the buffer start
    const auto resetMarks = [&](uint32_t buf) {
        for (uint32_t at : {0x18u, 0xCu, 4u, 8u, 0x14u, 0x10u})
            g.st32(s + at, buf);
    };
    bool direct = false;
    int64_t pos = 0;
    // what a1 / a2 / a3 still hold when the direct seek starts (the game passes them on to 0x29D558)
    bool keepA1 = false, keepA2 = false, keepA3 = false;
    uint64_t a1 = 0, a2 = 0, a3 = 0;
    if (whence == 1)
    {
        offset -= static_cast<int32_t>(g.ld32(s + 8) - g.ld32(s + 4));
        pos = static_cast<int64_t>(g.ldu64(s + 0x40));
        if (pos == -1)
        {
            direct = true;
            keepA1 = true;
            a1 = ~0ull;
        }
        else
        {
            offset += pos;
            whence = 0;
        }
    }
    else if (whence == 2)
    {
        jal(rdram, ctx, runtime, g.ld32(g.ld32(s + 0x50) + 0x8C), {s, sp});
        if (reg64(ctx, 2) != 0 || (g.ld32(sp + 4) & 0xF000) != 0x8000)
            direct = true;
        else
        {
            whence = 0;
            pos = static_cast<int64_t>(g.ldu64(s + 0x40));
            offset += static_cast<int64_t>(g.ldu64(sp + 0x10));
        }
    }
    else
        pos = static_cast<int64_t>(g.ldu64(s + 0x40));
    if (!direct)
    {
        const uint32_t flags = g.ld32(s);
        const uint32_t start = g.ld32(s + 0xC);
        if (pos != -1 && start != 0 && (flags & 0x100) == 0)
        {
            // inside what the buffer holds?
            const int64_t held = static_cast<int32_t>(g.ld32(s + 8) - start);
            const int64_t into = offset - pos + held;
            if (into >= 0 && !(held < into))
            {
                const uint32_t buf = g.ld32(s + 0x1C);
                g.st32(s + 0x18, buf);
                g.st32(s + 4, buf + static_cast<uint32_t>(into));
                g.st32(s + 0xC, buf);
                g.st32(s + 0x14, buf);
                g.st32(s + 0x10, buf);
                ret64(offset);
                return;
            }
        }
        if ((flags & 4) != 0)
        {
            direct = true;
            keepA1 = true;
            a1 = static_cast<uint64_t>(pos);
            if (pos != -1)
            {
                keepA2 = true;
                a2 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(start)));
            }
        }
        else
        {
            // seek to the buffer-aligned spot and read the rest in
            const uint32_t size = g.ld32(s + 0x20) - g.ld32(s + 0x1C);
            int64_t aligned = offset & static_cast<int64_t>(static_cast<int32_t>(g.ld32(s + 0x1C) - g.ld32(s + 0x20)));
            int64_t rest = offset - aligned;
            if (static_cast<int64_t>(static_cast<int32_t>(size)) < rest)
            {
                aligned = offset;
                rest = 0;
            }
            setReg(ctx, 4, s);
            setReg64(ctx, 5, static_cast<uint64_t>(aligned));
            setReg(ctx, 6, 0);
            jal(rdram, ctx, runtime, g.ld32(g.ld32(s + 0x50) + 0x7C));
            const int64_t at = static_cast<int64_t>(reg64(ctx, 2));
            if (at < 0)
            {
                ret64(-1);
                return;
            }
            int64_t got = 0;
            if (rest != 0)
            {
                const uint32_t ops = g.ld32(s + 0x50);
                setReg(ctx, 4, s);
                setReg(ctx, 5, g.ld32(s + 0x1C));
                setReg(ctx, 7, 0);
                if (unread)
                    setReg64(ctx, 6, static_cast<uint64_t>(rest));
                else
                    setReg(ctx, 6, g.ld32(s + 0x20) - g.ld32(s + 0x1C));
                jal(rdram, ctx, runtime, g.ld32(ops + 0x6C));
                got = static_cast<int64_t>(reg64(ctx, 2));
                if (got < rest)
                {
                    // short read: seek straight to the rest from where the read stopped
                    offset = got != -1 ? rest - got : rest;
                    whence = 1;
                    direct = true;
                    keepA3 = true;
                    a3 = static_cast<uint64_t>(got);
                }
            }
            if (!direct)
            {
                const uint32_t newFlags = g.ld32(s) & ~0x10u, buf = g.ld32(s + 0x1C);
                g.st32(s, newFlags);
                g.st32(s + 4, buf + static_cast<uint32_t>(rest));
                g.st32(s + 8, buf + static_cast<uint32_t>(got));
                g.st32(s + 0x18, buf);
                g.stu64(s + 0x40, static_cast<uint64_t>(at + got));
                g.st32(s + 0xC, buf);
                g.st32(s + 0x14, buf);
                g.st32(s + 0x10, buf);
                ret64(offset);
                return;
            }
        }
    }
    // drop the buffer and seek directly
    if (keepA1)
        setReg64(ctx, 5, a1);
    if (keepA2)
        setReg64(ctx, 6, a2);
    if (keepA3)
        setReg64(ctx, 7, a3);
    jal(rdram, ctx, runtime, 0x29D558u, {s});
    setReg(ctx, 4, s);
    setReg64(ctx, 5, static_cast<uint64_t>(offset));
    setReg64(ctx, 6, static_cast<uint64_t>(whence));
    jal(rdram, ctx, runtime, g.ld32(g.ld32(s + 0x50) + 0x7C));
    const int64_t at = static_cast<int64_t>(reg64(ctx, 2));
    if (at != -1)
        g.st32(s, g.ld32(s) & ~0x10u);
    const uint32_t buf = g.ld32(s + 0x1C);
    g.stu64(s + 0x40, static_cast<uint64_t>(at));
    resetMarks(buf);
    ret64(at);
}
