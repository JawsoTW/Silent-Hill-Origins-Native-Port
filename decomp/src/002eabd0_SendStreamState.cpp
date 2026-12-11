// 0x2EABD0 SendStreamState(stream): runs 0x2DA9C0(stream, 1); then, only when the word at stream +0x13B0 (read
// uncached) equals the counter at gp-0x6F74:
//   the 0x680 bytes at stream +0x40 are copied (a quadword pair at a time) to stream +0x6C0, the counter goes up and is
//   kept at stream +0xD30, 0x321B90(copy, stream +0xD3F) runs (a2 / a3 still holding the last quadwords) and the copy
//   goes out (RwaRPCTransfer 0x2E8E00(stream +0x13E4, copy, 0x680, 0x14, 0, 0, counter, 0));
//   for each of the +0x13E0 entries (0x20 each) at stream +0x40, with its reply at +0xD40 (read uncached):
//     a reply +0 of 1 makes the state (+0) 3 unless it is 2; then state 4 takes the reply's +0x14 into +0x14, state
//     2 becomes 4 with +0x14 = +0x18 and +0x18 = 0, any other state has +0x14 = +0x18.
// Returns stream. 0x40-byte frame: ra +0, s2..s0 +0x10..+0x30.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2EABD0, SendStreamState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    uint64_t saved[6]; // s0-s2
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x20u, saved[2]);
    g.st64(sp + 0x28u, saved[3]);
    g.st64(sp + 0x30u, saved[0]);
    g.st64(sp + 0x38u, saved[1]);
    g.st64(sp + 0x10u, saved[4]);
    g.st64(sp + 0x18u, saved[5]);
    g.st64(sp, reg64(ctx, 31));
    const uint32_t s = static_cast<uint32_t>(stream), entries = s + 0x40u;
    setReg64(ctx, 17, stream);
    setReg(ctx, 16, entries);
    setReg(ctx, 5, 1);
    call(rdram, ctx, runtime, 0x2DA9C0u);
    const uint32_t uncached = 0x20000000u;
    if (g.ld32((s + 0x13B0u) | uncached) == g.ld32(gp - 0x6F74u))
    {
        const uint32_t copy = s + 0x6C0u;
        setReg(ctx, 18, copy);
        uint64_t q[4] = {};
        uint32_t from = entries, to = copy;
        do
        {
            for (int i = 0; i < 4; ++i)
                q[i] = g.ld64((from & ~0xFu) + (i >> 1) * 0x10u + (i & 1) * 8u);
            for (int i = 0; i < 4; ++i)
                g.st64((to & ~0xFu) + (i >> 1) * 0x10u + (i & 1) * 8u, q[i]);
            from += 0x20u;
            to += 0x20u;
        } while (from != copy);
        const uint32_t counter = g.ld32(gp - 0x6F74u) + 1u;
        g.st32(gp - 0x6F74u, counter);
        g.st32(entries + 0xCF0u, counter);
        setReg(ctx, 4, copy);
        setReg(ctx, 5, s + 0xD3Fu);
        std::memcpy(&ctx->r[6], &q[0], 16);
        std::memcpy(&ctx->r[7], &q[2], 16);
        call(rdram, ctx, runtime, 0x321B90u);
        setReg(ctx, 4, g.ld32(entries + 0x13A4u));
        setReg(ctx, 5, copy);
        setReg(ctx, 6, 0x680u);
        setReg(ctx, 7, 0x14u);
        setReg(ctx, 8, 0);
        setReg(ctx, 9, 0);
        setReg(ctx, 10, g.ld32(gp - 0x6F74u));
        setReg(ctx, 11, 0);
        call(rdram, ctx, runtime, 0x2E8E00u);
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(entries + 0x13A0u)); ++i)
        {
            const uint32_t e = entries + static_cast<uint32_t>(i) * 0x20u;
            const uint32_t reply = (e + 0xD00u) | uncached;
            if (g.ld32(reply) == 1u && g.ld32(e) != 2u)
                g.st32(e, 3);
            const uint32_t state = g.ld32(e);
            if (state == 4u)
                g.st32(e + 0x14u, g.ld32(reply + 0x14u));
            else if (state == 2u)
            {
                const uint32_t next = g.ld32(e + 0x18u);
                g.st32(e, 4);
                g.st32(e + 0x14u, next);
                g.st32(e + 0x18u, 0);
            }
            else
                g.st32(e + 0x14u, g.ld32(e + 0x18u));
        }
    }
    setReg64(ctx, 2, stream);
    saved[0] = g.ld64(sp + 0x30u);
    saved[1] = g.ld64(sp + 0x38u);
    saved[2] = g.ld64(sp + 0x20u);
    saved[3] = g.ld64(sp + 0x28u);
    saved[4] = g.ld64(sp + 0x10u);
    saved[5] = g.ld64(sp + 0x18u);
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
