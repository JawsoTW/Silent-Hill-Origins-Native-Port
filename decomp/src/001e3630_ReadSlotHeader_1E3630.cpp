// 0x1E3630 ReadSlotHeader_1E3630(stream, obj): reads the 0x34-byte header into obj+0x14's record (0x24D518
// RwStreamRead(stream, rec, 0x34)), looks up its slot by id (+0x20; 0x275F30 FindSlotById) and keeps it at rec+0x24,
// asks the slot's reader (+0x20) for the data block (reader(stream, obj)), then fills the block's table (+0x10):
// for each of rec+0x30 entries, the word = rec+0x2C + index, stepping by the slot's stride (+8). Returns the block.
// 0x50-byte frame: ra +0, s3 +0x10, s2 +0x20, s1 +0x30, s0 +0x40 (128-bit saves).
// Set aside before because a fake block / stride sent the table walk past the end of RAM; written by hand.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x1E3630, ReadSlotHeader_1E3630, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto lq = [&](int r, uint32_t a) {
        const uint64_t w[2] = {g.ld64(a), g.ld64(a + 8u)};
        std::memcpy(&ctx->r[r], w, 16);
    };
    const auto sq = [&](int r, uint32_t a) {
        uint64_t w[2];
        std::memcpy(w, &ctx->r[r], 16);
        g.st64(a, w[0]);
        g.st64(a + 8u, w[1]);
    };
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    sq(16, sp + 0x40u);
    sq(17, sp + 0x30u);
    sq(19, sp + 0x10u);
    g.st64(sp, reg64(ctx, 31));
    sq(18, sp + 0x20u);
    setReg64(ctx, 16, reg64(ctx, 4));
    setReg64(ctx, 17, reg64(ctx, 5));
    const uint32_t obj = arg(ctx, 1);
    const uint32_t rec = g.ld32(obj + 0x14u);
    setReg(ctx, 18, rec);
    setReg(ctx, 6, 0x34u);
    setReg(ctx, 5, rec);
    call(rdram, ctx, runtime, 0x24D518u); // RwStreamRead(stream, rec, 0x34)
    setReg(ctx, 4, g.ld32(rec + 0x20u));
    const uint32_t slot = call(rdram, ctx, runtime, 0x275F30u); // FindSlotById(id)
    setReg64(ctx, 19, reg64(ctx, 2));
    setReg64(ctx, 4, reg64(ctx, 16));
    g.st32(rec + 0x24u, slot);
    setReg64(ctx, 5, reg64(ctx, 17));
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(slot + 0x20u)); // reader(stream, obj)
    setReg64(ctx, 6, reg64(ctx, 2));
    setReg(ctx, 4, 0u);
    uint32_t p = g.ld32(block + 0x10u);
    setReg(ctx, 5, p);
    if (g.ld32(rec + 0x30u) != 0)
    {
        uint32_t i = 0;
        do
        {
            g.st32(p, i + g.ld32(rec + 0x2Cu));
            ++i;
            const uint32_t stride = g.ld32(slot + 8u);
            setReg(ctx, 3, stride);
            setReg(ctx, 4, i);
            p += stride;
            setReg(ctx, 5, p);
        } while (i < g.ld32(rec + 0x30u));
        setReg(ctx, 2, 0u);
    }
    lq(16, sp + 0x40u);
    setReg64(ctx, 2, reg64(ctx, 6));
    lq(17, sp + 0x30u);
    lq(18, sp + 0x20u);
    lq(19, sp + 0x10u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
