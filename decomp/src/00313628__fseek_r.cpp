// 0x313628 _fseek_r (fp, offset, whence): newlib's fseek (ptr = fp->_data +0x54, set from _impure_ptr 0x686CCC when 0; __sinit
// 0x3133F8 when not done): flushes a written-to stream, -1 / errno 29 without a seek function (+0x28), -1 / errno 22 for a bad whence;
// SEEK_CUR works out the current position (the cached +0x50 offset with flag 0x1000, else seek(cookie, 0, 1)) less the unread +4 / +0x3C
// or plus the written bytes; then, for a read-only regular file (flag 0x400 after a _fstat_r 0x31F5B8 check of the file at +0xE) whose
// target lies in the buffer, just moves _p / _r there; else seeks to the block start and refills (0x313CB8) to the target; otherwise
// ("dumb") flushes and seeks(cookie, offset, whence), clears EOF (0x20) and empties the buffer; returns 0 or -1
#include "decomp_d.h"

PS2X_DECOMP(0x313628, _fseek_r, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x100);
    const uint32_t sp = reg(ctx, 29), fp = arg(ctx, 0);
    int64_t offset = static_cast<int64_t>(reg64(ctx, 5));
    int64_t whence = static_cast<int64_t>(reg64(ctx, 6));
    // the FILE fields
    const uint32_t pAt = fp, rAt = fp + 4, flagsAt = fp + 0xC, fileAt = fp + 0xE, baseAt = fp + 0x10, cookieAt = fp + 0x1C;
    const uint32_t seekAt = fp + 0x28, ubBaseAt = fp + 0x30, upAt = fp + 0x38, urAt = fp + 0x3C, blksizeAt = fp + 0x4C;
    const uint32_t offsetAt = fp + 0x50, dataAt = fp + 0x54;
    const auto fflush = [&] { return jal(rdram, ctx, runtime, 0x313228u, {fp}) != 0; };
    const auto zext = [](uint32_t v) { return static_cast<int64_t>(static_cast<uint64_t>(v)); };
    const auto sext = [](uint32_t v) { return static_cast<int64_t>(static_cast<int32_t>(v)); };

    if (g.ld32(dataAt) == 0)
        g.st32(dataAt, g.ld32(0x686CCCu));
    if (g.ld32(g.ld32(dataAt) + 0x38) == 0)
        jal(rdram, ctx, runtime, 0x3133F8u, {g.ld32(dataAt)});
    const uint32_t ptr = g.ld32(dataAt);
    if ((g.ld32(flagsAt) & 0x108) == 0x108)
        fflush();
    const uint32_t seekfn = g.ld32(seekAt);
    const auto seek = [&](int64_t at, uint32_t how) {
        setReg64(ctx, 5, static_cast<uint64_t>(at)); // a 64-bit position
        setReg(ctx, 6, how);
        jal(rdram, ctx, runtime, seekfn, {g.ld32(cookieAt)});
        return static_cast<int64_t>(reg64(ctx, 2));
    };
    if (seekfn == 0)
    {
        g.st32(ptr, 29); // ESPIPE
        ret(ctx, 0xFFFFFFFFu);
        return;
    }

    bool havePos = false;
    int64_t curoff = 0;
    if (whence == 1)
    {
        // SEEK_CUR: make it a SEEK_SET from the current position
        fflush();
        if ((g.ld16(flagsAt) & 0x1000) != 0)
            curoff = sext(g.ld32(offsetAt));
        else
        {
            curoff = seek(0, 1);
            if (curoff == -1)
            {
                ret(ctx, 0xFFFFFFFFu);
                return;
            }
        }
        const uint32_t flags = g.ld16(flagsAt);
        if ((flags & 4) != 0)
        {
            curoff -= sext(g.ld32(rAt));
            if (g.ld32(ubBaseAt) != 0)
                curoff -= sext(g.ld32(urAt));
        }
        else if ((flags & 8) != 0 && g.ld32(pAt) != 0)
            curoff += sext(g.ld32(pAt) - g.ld32(baseAt));
        offset += curoff;
        whence = 0;
        havePos = true;
    }
    else if (whence != 0 && whence != 2)
    {
        g.st32(ptr, 22); // EINVAL
        ret(ctx, 0xFFFFFFFFu);
        return;
    }

    // try to stay inside the buffer
    setReg(ctx, 6, g.ld32(baseAt));
    if (g.ld32(baseAt) == 0)
        jal(rdram, ctx, runtime, 0x313B58u, {fp});
    bool dumb = (g.ld16(flagsAt) & 0x81A) != 0;
    if (!dumb && (g.ld16(flagsAt) & 0x400) == 0)
    {
        // first time: only regular files through __sseek can be optimised
        bool regular = false;
        if (seekfn == 0x314118u && static_cast<int16_t>(g.ld16(fileAt)) >= 0)
        {
            setReg64(ctx, 5, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(g.ld16(fileAt)))));
            setReg(ctx, 6, sp);
            jal(rdram, ctx, runtime, 0x31F5B8u, {ptr});
            if (reg64(ctx, 2) == 0 && (g.ld32(sp + 4) & 0xF000) == 0x8000)
                regular = true;
        }
        if (regular)
        {
            g.st32(blksizeAt, 0x400);
            g.st16(flagsAt, g.ld16(flagsAt) | 0x400);
        }
        else
        {
            g.st16(flagsAt, g.ld16(flagsAt) | 0x800);
            dumb = true;
        }
    }

    int64_t target = 0;
    if (!dumb)
    {
        if (whence != 0)
        {
            setReg64(ctx, 5, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(g.ld16(fileAt)))));
            setReg(ctx, 6, sp);
            jal(rdram, ctx, runtime, 0x31F5B8u, {ptr});
            if (reg64(ctx, 2) != 0)
                dumb = true;
            else
                target = static_cast<int64_t>(g.ld64(sp + 0x10)) + offset;
        }
        else
            target = offset;
    }
    if (!dumb)
    {
        if (!havePos)
        {
            if ((g.ld16(flagsAt) & 0x1000) != 0)
                curoff = sext(g.ld32(offsetAt));
            else
            {
                curoff = seek(0, 1);
                if (curoff == -1)
                    dumb = true;
            }
            if (!dumb)
            {
                curoff -= sext(g.ld32(rAt));
                if (g.ld32(ubBaseAt) != 0)
                    curoff -= sext(g.ld32(urAt));
            }
        }
    }
    if (!dumb)
    {
        // n = the bytes the buffer holds, curoff = the file position of its start
        uint32_t n;
        if (g.ld32(ubBaseAt) != 0)
        {
            const uint32_t up = g.ld32(upAt) - g.ld32(baseAt);
            curoff += sext(g.ld32(rAt));
            n = up + g.ld32(urAt);
            curoff -= zext(up);
        }
        else
        {
            const uint32_t used = g.ld32(pAt) - g.ld32(baseAt);
            n = used + g.ld32(rAt);
            curoff -= zext(used);
        }
        const uint32_t base = g.ld32(baseAt);
        const uint32_t flags = g.ld16(flagsAt);
        if ((flags & 0x2000) == 0 && !(target < curoff) && target < curoff + zext(n))
        {
            const uint32_t o = static_cast<uint32_t>(target - curoff);
            g.st16(flagsAt, flags & 0xFFDF);
            g.st32(rAt, n - o);
            g.st32(pAt, base + o);
            ret(ctx, 0);
            return;
        }
        // seek to the block start and read up to the target
        const int64_t block = target & sext(0u - g.ld32(blksizeAt));
        if (seek(block, 0) != -1)
        {
            const uint32_t skip = static_cast<uint32_t>(target - block);
            g.st32(rAt, 0);
            g.st16(flagsAt, g.ld16(flagsAt) & 0xFFDF);
            if (skip == 0)
            {
                ret(ctx, 0);
                return;
            }
            if (jal(rdram, ctx, runtime, 0x313CB8u, {fp}) == 0 && !(g.ld32(rAt) < skip))
            {
                g.st32(rAt, g.ld32(rAt) - skip);
                g.st32(pAt, g.ld32(pAt) + skip);
                ret(ctx, 0);
                return;
            }
        }
    }

    // dumb: flush and seek
    if (fflush())
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    if (seek(offset, static_cast<uint32_t>(whence)) == -1)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    g.st16(flagsAt, g.ld16(flagsAt) & 0xFFDF);
    g.st32(rAt, 0);
    g.st32(pAt, g.ld32(baseAt));
    ret(ctx, 0);
}
