// 0x2EFF48 StreamReadLinkedRecords(stream, object): reads a word (RwStreamReadInt32 0x249EF8(stream, &w, 4)), then
// CreateNamePair 0x2EF3F0(stream) into object+0x14; then object+4 records of 0x20 bytes into the array object+0x10:
// for each its 0x1C bytes from +4 (RwStreamReadReal 0x249EA8(stream, record + 4, 0x1C)) and a word index, the
// record's word +0 = the array + index * 0x20. Any read or the pair failing gives 0; otherwise object (all of a1).
// 0x80-byte frame: the two words +0 / +4, ra +0x10, s5..s0 +0x20..+0x70. Reached only through a pointer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2EFF48, StreamReadLinkedRecords, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), object = reg64(ctx, 5);
    const uint32_t o = static_cast<uint32_t>(object);
    Frame f(ctx, 0x80);
    const uint32_t sp = f.at(0);
    uint64_t saved[12]; // s0-s5
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const int slotOf[6] = {0x70, 0x60, 0x50, 0x40, 0x30, 0x20};
    for (int i = 0; i < 6; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x10u, reg64(ctx, 31));
    setReg64(ctx, 20, stream);
    setReg64(ctx, 21, object);
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        for (int i = 0; i < 6; ++i)
        {
            saved[2 * i] = g.ld64(sp + slotOf[i]);
            saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
        }
        std::memcpy(&ctx->r[16], saved, sizeof saved);
        setReg64(ctx, 31, g.ld64(sp + 0x10u));
        retVoid(ctx);
    };
    const auto read = [&](uint32_t fn, uint64_t to, uint32_t size) {
        setReg64(ctx, 4, stream);
        setReg64(ctx, 5, to);
        setReg(ctx, 6, size);
        call(rdram, ctx, runtime, fn);
        return reg(ctx, 2) != 0;
    };
    if (!read(0x249EF8u, reg64(ctx, 29), 4))
        return finish(0);
    setReg64(ctx, 4, stream);
    call(rdram, ctx, runtime, 0x2EF3F0u);
    const uint32_t pair = reg(ctx, 2);
    if (pair == 0)
        return finish(0);
    const int32_t count = static_cast<int32_t>(g.ld32(o + 4u)); // (read before the stores, as the game does)
    g.st32(o + 0x14u, pair);
    const uint32_t records = g.ld32(o + 0x10u);
    if (count > 0)
    {
        int32_t i = 0;
        bool more;
        do
        {
            const uint32_t record = records + static_cast<uint32_t>(i) * 0x20u;
            if (!read(0x249EA8u, sext(record + 4u), 0x1C))
                return finish(0);
            if (!read(0x249EF8u, sext(sp + 4u), 4))
                return finish(0);
            ++i;
            more = i < static_cast<int32_t>(g.ld32(o + 4u));
            g.st32(record, records + (g.ld32(sp + 4u) << 5));
        } while (more);
    }
    finish(object);
}
