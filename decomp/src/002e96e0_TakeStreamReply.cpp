// 0x2E96E0 TakeStreamReply(stream): only when the reply's counter (stream +0x2048, read uncached) equals the one at
// stream +0xED8 (all offsets from stream; the reply area +0x1F40.. is read through the uncached mirror):
//   +0xF00 = the 8 bytes at +0x1F40 and +0xF08 = +0x1F48; the 0x100 reply bytes at +0x1F80 go to +0xF40;
//   when +0x1004 is 2 the 0xC00 bytes at +0x1318 go to +0x2D8 (doublewords) and +0x1048 = 0;
//   +0xED8 = 0x2DC640(), and when +0x2C0 has bit 2 set +0x1048 = it without that bit;
//   the 0xEC0 bytes at +0x40 are copied to +0x1080, +0x1300 gets +0x1048 or'ed in, 0x321B90(+0x1080, +0x1F3F) runs
//   and a 4-word request {+0x1080, +0x1040, 0xEC0, 0} on the frame goes to 0x3216E0(request, 1);
//   +0x2C0 = 0.
// Returns stream. 0x70-byte frame: the request +0, ra +0x10, s4..s0 +0x20..+0x60. Reached only through a pointer.
#include "mpeg_mmi.h" // lq / sq

PS2X_DECOMP(0x2E96E0, TakeStreamReply, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    Frame f(ctx, 0x70);
    const uint32_t sp = f.at(0);
    uint64_t saved[10]; // s0-s4
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[5] = {0x60u, 0x50u, 0x40u, 0x30u, 0x20u};
    for (int i = 0; i < 5; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x10u, reg64(ctx, 31));
    const uint32_t s = static_cast<uint32_t>(stream), base = s + 0x40u, uncached = 0x20000000u;
    const uint32_t reply = (s + 0x1F80u) | uncached;
    setReg64(ctx, 17, stream);
    setReg(ctx, 16, base);
    const auto copyQuads = [&](uint32_t from, uint32_t to, uint32_t end) {
        do
        {
            const mpeg_mmi::Quad q0 = mpeg_mmi::lq(g, from), q1 = mpeg_mmi::lq(g, from + 0x10u);
            mpeg_mmi::sq(g, to, q0);
            mpeg_mmi::sq(g, to + 0x10u, q1);
            from += 0x20u;
            to += 0x20u;
        } while (from != end);
    };
    if (g.ld32(reply + 0xC8u) == g.ld32(base + 0xE98u))
    {
        const uint32_t head = (s + 0x1F40u) | uncached, copy = s + 0x1080u;
        setReg(ctx, 18, copy);
        setReg(ctx, 19, s + 0xF00u);
        setReg(ctx, 20, s + 0x1F3Fu);
        g.st64(base + 0xEC0u, g.ld64(head));
        g.st32(base + 0xEC8u, g.ld32(head + 8u));
        copyQuads(reply, s + 0xF40u, reply + 0x100u);
        if (g.ld32(base + 0xFC4u) == 2u)
        {
            uint32_t from = base + 0x12D8u, to = base + 0x298u;
            uint64_t d[4];
            do
            {
                for (int i = 0; i < 4; ++i)
                    d[i] = g.ld64(from + i * 8u);
                for (int i = 0; i < 4; ++i)
                    g.st64(to + i * 8u, d[i]);
                from += 0x20u;
                to += 0x20u;
            } while (from != base + 0x1ED8u);
            setReg(ctx, 4, from);
            setReg64(ctx, 5, d[0]);
            setReg64(ctx, 6, d[1]);
            setReg64(ctx, 7, d[2]);
            setReg64(ctx, 8, d[3]);
            g.st32(base + 0x1008u, 0);
        }
        else
        {
            setReg(ctx, 4, reply + 0x100u);
            setReg(ctx, 5, s + 0x1040u);
            setReg(ctx, 6, reply + 0x100u);
        }
        call(rdram, ctx, runtime, 0x2DC640u);
        const uint32_t flags = g.ld32(base + 0x280u);
        g.st32(base + 0xE98u, reg(ctx, 2));
        if ((flags & 4u) != 0)
            g.st32(base + 0x1008u, flags & ~4u);
        copyQuads(base, copy, s + 0xF00u);
        g.st32(base + 0x12C0u, g.ld32(base + 0x12C0u) | g.ld32(base + 0x1008u));
        setReg(ctx, 4, copy);
        setReg(ctx, 5, s + 0x1F3Fu);
        call(rdram, ctx, runtime, 0x321B90u);
        g.st32(sp, copy);
        g.st32(sp + 8u, 0xEC0u);
        g.st32(sp + 4u, g.ld32(base + 0x1000u));
        g.st32(sp + 0xCu, 0);
        setReg64(ctx, 4, reg64(ctx, 29));
        setReg(ctx, 5, 1);
        call(rdram, ctx, runtime, 0x3216E0u);
        g.st32(base + 0x280u, 0);
    }
    setReg64(ctx, 2, stream);
    for (int i = 0; i < 5; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp + 0x10u));
    retVoid(ctx);
}
