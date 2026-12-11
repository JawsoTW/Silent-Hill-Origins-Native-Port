// 0x2DD5A8 StreamSoundDesc(desc, buffer, writing, swap): writes a 0x1C-byte sound description to a file buffer, or
// reads one back. The fields: +0, a pointer +4 (written as 1 / 0, followed by its 16-byte id), +8, two bytes
// +0xC / +0xD, +0x10 a data pointer and +0x14 its size (the data follows), two bytes +0x18 / +0x19, each group of
// bytes padded to 4. With swap the fields go one by one through WriteSwapped 0x2E1070 (big-endian, 0x3124F4 memset
// zeroes the padding), else the 0x1C bytes are copied as they are (unaligned). The id is copied by CopyGuid 0x2DF6E0;
// reading looks it up again (0x2DDE28) and fails (returns 0) when it is unknown. Written data sets bit 1 of +0x18; a
// read one is left in the buffer (+0x10 = where it is). Returns desc.
// 0x60-byte frame: the write cursor +0, the pointer flag +4, the read cursor +8, ra +0x10, s3..s0 +0x20..+0x50.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DD5A8, StreamSoundDesc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t desc64 = reg64(ctx, 4), buffer64 = reg64(ctx, 5), swap = reg64(ctx, 7);
    const uint32_t desc = static_cast<uint32_t>(desc64), writing = reg(ctx, 6);
    Frame f(ctx, 0x60);
    const uint32_t sp = f.at(0);
    uint64_t s[8]; // s0-s3
    std::memcpy(s, &ctx->r[16], sizeof s);
    const int slotOf[4] = {0x50, 0x40, 0x30, 0x20};
    for (int i = 0; i < 4; ++i)
    {
        g.st64(sp + slotOf[i], s[2 * i]);
        g.st64(sp + slotOf[i] + 8u, s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x10u, ra);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto swapped = [&](uint32_t cursor, uint32_t src, uint32_t size) {
        setReg(ctx, 4, cursor);
        setReg(ctx, 5, src);
        setReg(ctx, 6, size);
        call(rdram, ctx, runtime, 0x2E1070u);
    };
    const auto pad2 = [&](uint32_t cursor) { // memset(*cursor, 0, 2), *cursor += 2
        setReg(ctx, 4, g.ld32(cursor));
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 2);
        call(rdram, ctx, runtime, 0x3124F4u);
        g.st32(cursor, g.ld32(cursor) + 2u);
    };
    // the unaligned 0x1C-byte copy; the last word stays in a register (a3 writing, a1 reading)
    const auto copyRaw = [&](uint32_t to, uint32_t from, int lastReg) {
        uint8_t bytes[0x1C]; // all loaded before any store, as the game's ldl / ldr pairs
        for (uint32_t k = 0; k < 0x1Cu; ++k)
            bytes[k] = static_cast<uint8_t>(g.ld8(from + k));
        for (uint32_t k = 0; k < 0x1Cu; ++k)
            g.st8(to + k, bytes[k]);
        setReg(ctx, lastReg, bytes[0x18] | bytes[0x19] << 8 | bytes[0x1A] << 16 | static_cast<uint32_t>(bytes[0x1B]) << 24);
    };
    if (writing != 0)
    {
        const uint32_t cursor = sp;
        if (swap != 0)
        {
            g.st32(sp, static_cast<uint32_t>(buffer64));
            g.st32(sp + 4u, g.ld32(desc + 4u) != 0 ? 1u : 0u);
            swapped(cursor, desc, 4);
            swapped(cursor, sp + 4u, 4);
            swapped(cursor, desc + 8u, 4);
            swapped(cursor, desc + 0xCu, 1);
            swapped(cursor, desc + 0xDu, 1);
            pad2(cursor);
            swapped(cursor, desc + 0x10u, 4);
            swapped(cursor, desc + 0x14u, 4);
            swapped(cursor, desc + 0x18u, 1);
            swapped(cursor, desc + 0x19u, 1);
            pad2(cursor);
        }
        else
        {
            g.st32(sp, static_cast<uint32_t>(buffer64));
            copyRaw(static_cast<uint32_t>(buffer64), desc, 7);
            g.st32(sp, static_cast<uint32_t>(buffer64) + 0x1Cu);
        }
        if (const uint32_t id = g.ld32(desc + 4u); id != 0)
        {
            setReg(ctx, 4, id);
            setReg(ctx, 5, g.ld32(sp));
            setReg64(ctx, 6, swap);
            call(rdram, ctx, runtime, 0x2DF6E0u);
            g.st32(sp, g.ld32(sp) + 0x10u);
        }
        if (const uint32_t data = g.ld32(desc + 0x10u); data != 0)
        {
            setReg(ctx, 4, g.ld32(sp));
            setReg(ctx, 5, data);
            setReg(ctx, 6, g.ld32(desc + 0x14u));
            call(rdram, ctx, runtime, 0x1D7F70u); // memcpy
            g.st8(desc + 0x18u, static_cast<uint8_t>(g.ld8(desc + 0x18u) | 2u));
            g.st32(sp, g.ld32(sp) + g.ld32(desc + 0x14u));
        }
        return finish(desc64);
    }
    uint32_t at = static_cast<uint32_t>(buffer64); // s1
    if (swap != 0)
    {
        const uint32_t cursor = sp + 8u;
        g.st32(cursor, desc);
        const uint32_t sizes[9] = {4, 4, 4, 1, 1, 4, 4, 1, 1};
        for (uint32_t k = 0; k < 9; ++k)
        {
            swapped(cursor, at, sizes[k]);
            at += sizes[k];
            if (k == 4 || k == 8)
            {
                at += 2u;
                pad2(cursor);
            }
        }
    }
    else
    {
        copyRaw(desc, at, 5);
        at += 0x1Cu;
    }
    if (g.ld32(desc + 4u) != 0)
    {
        setReg(ctx, 4, at);
        setReg(ctx, 5, at);
        setReg64(ctx, 6, swap);
        call(rdram, ctx, runtime, 0x2DF6E0u);
        setReg(ctx, 4, at);
        call(rdram, ctx, runtime, 0x2DDE28u);
        g.st32(desc + 4u, reg(ctx, 2));
        if (reg64(ctx, 2) == 0)
            return finish(0);
        at += 0x10u;
    }
    if (g.ld32(desc + 0x10u) != 0)
        g.st32(desc + 0x10u, at);
    finish(desc64);
}
