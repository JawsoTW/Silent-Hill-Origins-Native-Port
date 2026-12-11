// 0x185240 PumpStream_185240(stream, msg): for the update messages (msg->+0 is the word at 0x6F8880 or 0x6F8898)
// keeps the stream's record buffer (+8 base, +0xC bytes held) fed. With no size (+0x58) it just sets +0x48 (done).
// While not done and 0x8000 bytes fit under 0x40000 it reads a block (ReadAsync_182ED0 0x182ED0 into 0x6C3C40),
// adds it to +0x3C (marking done at +0x58) and appends it (MemCopy1D7F70 0x1D7F70). With data read: drops +0x5C
// consumed bytes from the front, skips used records (type 0xFFFF; records are a u16 type, u16 length + 4) up to the
// first 0xFF01 one, which is marked used (its float goes to the stack). With +0x4C set the second message starts
// the stream 0x6CBC40 (StartStream_1813C8, +0x64 = 1) and the first stops it (Start_181450, +0x64 = 0); with +0x60
// set it drains records (DrainRingRecords 0x185090), updates the stream (func_181130) and, when +0x4C is clear and
// IsField5CAtLeast48 agrees, starts the read (StartRead_1814C0) and sets +0x4C. Past 0x2000 at +0x38 it packs the
// unused records to the front and clears +0x38. Returns the last value the game leaves in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x185240, PumpStream_185240, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t streamer = 0x6CBC40u, block = 0x6C3C40u;
    const uint32_t memCopy = 0x1D7F70u;

    const uint32_t kind = g.ld32(msg);
    if (kind != g.ld32(0x6F8880u) && kind != g.ld32(0x6F8898u))
        return ret(ctx, 0x700000u);
    if (g.ld32(stream + 0x58) == 0)
    {
        g.st32(stream + 0x48, 1);
        return ret(ctx, 1);
    }

    // read the next block
    uint32_t left = g.ld32(stream + 0xC); // what v0 holds when nothing was read
    if (g.ld32(stream + 0x48) == 0)
    {
        if (int32_t(0x40000u - g.ld32(stream + 0xC)) > 0x7FFF)
        {
            int32_t got = int32_t(call(rdram, ctx, runtime, 0x182ED0u, {block, 0x8000}));
            const int32_t size = int32_t(g.ld32(stream + 0x58));
            const int32_t total = int32_t(g.ld32(stream + 0x3C)) + got;
            g.st32(stream + 0x3C, uint32_t(total));
            if (!(total < size))
            {
                g.st32(stream + 0x48, 1);
                got -= total - size;
            }
            left = call(rdram, ctx, runtime, memCopy, {g.ld32(stream + 8) + g.ld32(stream + 0xC), block, uint32_t(got)});
            g.st32(stream + 0xC, g.ld32(stream + 0xC) + uint32_t(got));
        }
        else
            left = 0x6C0000u;
    }
    // PS2RECOMP-QUIRK: blez tests the low 32 bits.
    const int32_t read = int32_t(g.ld32(stream + 0x3C));
    if (read <= 0)
        return ret(ctx, left);

    // drop the consumed bytes from the front (the copy moves the whole held length)
    const uint32_t consumed = g.ld32(stream + 0x5C);
    if (consumed != 0 && int32_t(consumed) < int32_t(g.ld32(stream + 0xC)))
    {
        g.st32(stream + 0x3C, uint32_t(read) - consumed);
        const uint32_t base = g.ld32(stream + 8);
        call(rdram, ctx, runtime, memCopy, {base, base + consumed, g.ld32(stream + 0xC)});
        const uint32_t held = g.ld32(stream + 0xC);
        const uint32_t drop = g.ld32(stream + 0x5C);
        g.st32(stream + 0x5C, 0);
        g.st32(stream + 0xC, held - drop);
    }

    // skip used records up to the first 0xFF01 one, which is taken
    int32_t remain = int32_t(g.ld32(stream + 0xC));
    uint32_t at = g.ld32(stream + 8);
    setReg(ctx, 8, frame.at(0)); // t0 = the float's slot, seen by the calls below
    if (remain >= 5)
    {
        setReg(ctx, 7, 0xFF01);
        setReg(ctx, 6, 0xFFFF);
        while (true)
        {
            const int32_t length = int32_t(g.ld16(at + 2)) + 4;
            if (remain < length)
                break;
            const uint32_t type = g.ld16(at);
            if (type == 0xFF01)
            {
                ctx->f[0] = g.ldf(at + 4);
                g.stf(frame.at(0), ctx->f[0]);
                g.st16(at, 0xFFFF);
                break;
            }
            if (type != 0xFFFF)
                break;
            remain -= length;
            at += uint32_t(length);
            if (remain < 5)
                break;
        }
    }
    setReg(ctx, 4, uint32_t(remain));
    setReg(ctx, 5, at);

    if (g.ld32(stream + 0x4C) != 0)
    {
        if (g.ld32(msg) == g.ld32(0x6F8898u))
        {
            if (g.ld32(stream + 0x64) == 0)
            {
                g.st32(stream + 0x64, 1);
                call(rdram, ctx, runtime, 0x1813C8u, {streamer});
            }
        }
        else if (g.ld32(stream + 0x64) != 0)
        {
            g.st32(stream + 0x64, 0);
            call(rdram, ctx, runtime, 0x181450u, {streamer});
        }
    }
    if (g.ld32(stream + 0x60) != 0)
    {
        call(rdram, ctx, runtime, 0x185090u, {stream});
        call(rdram, ctx, runtime, 0x181130u, {streamer});
        if (g.ld32(stream + 0x4C) == 0 && call(rdram, ctx, runtime, 0x181748u, {streamer}) != 0)
        {
            call(rdram, ctx, runtime, 0x1814C0u, {streamer});
            g.st32(stream + 0x4C, 1);
        }
    }
    if (int32_t(g.ld32(stream + 0x38)) < 0x2001)
        return ret(ctx, 1);

    // pack the records still in use to the front
    int32_t size = int32_t(g.ld32(stream + 0xC));
    uint32_t from = g.ld32(stream + 8), to = from;
    g.st32(stream + 0xC, 0);
    while (size >= 5)
    {
        const int32_t length = int32_t(g.ld16(from + 2)) + 4;
        if (size < length)
        {
            // a partial record: keep the rest as it is
            if (from != to)
                call(rdram, ctx, runtime, memCopy, {to, from, uint32_t(size)});
            g.st32(stream + 0xC, g.ld32(stream + 0xC) + uint32_t(size));
            size = 0;
            break;
        }
        if (g.ld16(from) != 0xFFFF)
        {
            if (from != to)
                call(rdram, ctx, runtime, memCopy, {to, from, uint32_t(length)});
            g.st32(stream + 0xC, g.ld32(stream + 0xC) + uint32_t(length));
            to += uint32_t(length);
        }
        size -= length;
        from += uint32_t(length);
    }
    // PS2RECOMP-QUIRK: blez tests the low 32 bits.
    if (size <= 0)
    {
        g.st32(stream + 0x38, 0);
        return ret(ctx, 1);
    }
    if (from != to)
        call(rdram, ctx, runtime, memCopy, {to, from, uint32_t(size)});
    const uint32_t held = g.ld32(stream + 0xC) + uint32_t(size);
    g.st32(stream + 0xC, held);
    g.st32(stream + 0x38, 0);
    ret(ctx, held);
}
