// 0x2C8238 PruneContacts(contacts, count; f12 tolerance): turns off contacts (0xE0 each; +0xAC active) that another
// contact covers. Contact fields: normal +0, point +0xC, depth +0x18, ids +0x2C / +0x30, the object +0xB4 with a
// part index +0xB8 (16 bits, 0xFFFF: the object itself; otherwise word 0 of entry index (0xC each) of the object's
// +0x10 table), kinds +0xCC / +0xCD (bytes), the link +0xDC.
//   The active contacts are linked (each in front of the ones before) into one list when there are fewer than 5
//   (nothing more is done with fewer than 2 active), otherwise into 16 lists by id +0x2C & 0xF (cleared first with
//   0x3124F4(lists, 0, 0x40)).
//   Pass 1 (kinds +0xCD, gp-0x7DF4) over every pair A, B (B after A in a list): both ids equal (the first counts as
//   equal when the part's type record (+0x5C) has +0x40 bit 2 set), then
//     A of kind 2 and B of kind 0 / 1 with A's depth below B's: B goes off when it is off already or when
//       |A.normal . (A.point - B.point)| < tolerance * k + max(|A.depth|, |B.depth|) * 0.5;
//     B of kind 2 and A of kind 0 / 1 with B's depth below A's: the same the other way round, and then A goes off
//       and A's turn ends.
//   Between the passes the single list drops the contacts gone off, or the 16 lists are rebuilt by id +0x30.
//   Pass 2 the same with kinds +0xCC and gp-0x7DF0.
// The differences are kept on the frame (+0x40 / +0x50 pass 1, +0x60 / +0x70 pass 2), as the game does, and f0 is
// left as the game leaves it.
// 0xD0-byte frame: the lists +0, ra +0x80, s2..s0 +0x90..+0xB0, f20 +0xC0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2C8238, PruneContacts, ps2x_decomp::Calls | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t contacts = reg(ctx, 4), count = reg(ctx, 5);
    const float tolerance = ctx->f[12];
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0xD0);
    const uint32_t sp = f.at(0);
    uint64_t saved[6]; // s0-s2
    std::memcpy(saved, &ctx->r[16], 6 * sizeof(uint64_t));
    const int slotOf[3] = {0xB0, 0xA0, 0x90}; // s0..s2
    for (int i = 0; i < 3; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x80u, ra);
    const float f20 = ctx->f[20];
    g.stf(sp + 0xC0u, f20);
    float f0 = ctx->f[0];
    const auto finish = [&]() {
        ctx->f[0] = f0;
        std::memcpy(&ctx->r[16], saved, 6 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        ctx->f[20] = g.ldf(sp + 0xC0u);
        retVoid(ctx);
    };
    const auto contact = [&](uint32_t i) { return contacts + i * 0xE0u; };
    const auto active = [&](uint32_t c) { return g.ld32(c + 0xACu) != 0; };
    const auto next = [&](uint32_t c) { return g.ld32(c + 0xDCu); };
    // count elements through the game's unrolled loop (exactly count for a count below 0x80000000)
    const auto unrolled = [&](const auto &body) {
        uint32_t k = 0;
        if (static_cast<int32_t>(count) <= 0)
            body(k++);
        else
        {
            for (uint32_t r = count & 3u; r != 0; --r)
                body(k++);
            if ((count & 3u) == 0)
                for (int q = 0; q < 4; ++q)
                    body(k++);
        }
        while (k < count)
            for (int q = 0; q < 4; ++q)
                body(k++);
    };
    const auto clearLists = [&]() {
        setReg(ctx, 4, sp);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0x40u);
        call(rdram, ctx, runtime, 0x3124F4u);
        f0 = ctx->f[0];
    };
    const auto bucketBy = [&](uint32_t idOffset) {
        if (count == 0)
            return;
        unrolled([&](uint32_t k) {
            const uint32_t c = contact(k);
            if (!active(c))
                return;
            const uint32_t list = sp + (g.ld32(c + idOffset) & 0xFu) * 4u;
            g.st32(c + 0xDCu, g.ld32(list));
            g.st32(list, c);
        });
    };
    // |n . (p - q)| < tolerance * k + max(|da|, |db|) * 0.5, with p - q stored at d; f0 as the game leaves it
    const auto covers = [&](uint32_t p, uint32_t q, uint32_t d, float k) {
        const float dx = sub_s(g.ldf(p + 0xCu), g.ldf(q + 0xCu));
        g.stf(d, dx);
        const float dy = sub_s(g.ldf(p + 0x10u), g.ldf(q + 0x10u));
        g.stf(d + 4u, dy);
        const float dz = sub_s(g.ldf(p + 0x14u), g.ldf(q + 0x14u));
        g.stf(d + 8u, dz);
        const float half = mul_s(max_s(abs_s(g.ldf(p + 0x18u)), abs_s(g.ldf(q + 0x18u))), 0.5f);
        f0 = mul_s(g.ldf(p + 8u), dz);
        const float dist = abs_s(add_s(add_s(mul_s(g.ldf(p), dx), mul_s(g.ldf(p + 4u), dy)), f0));
        return lt_s(dist, add_s(mul_s(tolerance, k), half));
    };
    // what the last pair compared left in t0-t2 (seen by the second 0x3124F4 call), t3 = 2 once there was one
    bool anyPair = false;
    uint32_t lastT0 = 0, lastT1 = 0, lastT2 = 0;
    const auto pass = [&](uint32_t lists, uint32_t kindOffset, uint32_t kOffset, uint32_t dA, uint32_t dB) {
        for (uint32_t l = 0; l < lists; ++l)
            for (uint32_t a = g.ld32(sp + l * 4u); a != 0; a = next(a))
            {
                uint32_t b = next(a);
                if (b == 0)
                    continue;
                const uint32_t part = g.ld16(a + 0xB8u);
                const float k = g.ldf(gp - kOffset);
                for (; b != 0; b = next(b))
                {
                    bool sameFirst = g.ld32(a + 0x2Cu) == g.ld32(b + 0x2Cu);
                    const bool sameSecond = g.ld32(a + 0x30u) == g.ld32(b + 0x30u);
                    const uint32_t object = part == 0xFFFFu
                                                ? g.ld32(a + 0xB4u)
                                                : g.ld32(g.ld16(a + 0xB8u) * 0xCu + g.ld32(g.ld32(a + 0xB4u) + 0x10u));
                    const uint32_t kindA = g.ld8(a + kindOffset), kindB = g.ld8(b + kindOffset);
                    if ((g.ld32(g.ld32(object + 0x5Cu) + 0x40u) & 4u) != 0)
                        sameFirst = true;
                    anyPair = true;
                    lastT0 = sameFirst;
                    lastT1 = kindA;
                    lastT2 = sameSecond;
                    if (kindA == 2u)
                    {
                        if (kindB >= 2u || !sameFirst || !sameSecond)
                            continue;
                        f0 = g.ldf(b + 0x18u);
                        if (!lt_s(g.ldf(a + 0x18u), f0))
                            continue;
                        if (!active(b) || covers(a, b, dA, k))
                            g.st32(b + 0xACu, 0);
                    }
                    else
                    {
                        if (kindB != 2u || kindA >= 2u || !sameFirst || !sameSecond)
                            continue;
                        f0 = g.ldf(b + 0x18u);
                        if (!lt_s(f0, g.ldf(a + 0x18u)))
                            continue;
                        if (!active(a) || covers(b, a, dB, k))
                        {
                            g.st32(a + 0xACu, 0);
                            break;
                        }
                    }
                }
            }
    };

    uint32_t lists;
    if (count < 5u)
    {
        lists = 1;
        g.st32(sp, 0);
        uint32_t live = 0, last = 0;
        if (count != 0)
        {
            unrolled([&](uint32_t k) {
                const uint32_t c = contact(k);
                if (!active(c))
                    return;
                g.st32(c + 0xDCu, last);
                ++live;
                last = c;
            });
            g.st32(sp, last);
        }
        if (live < 2u)
            return finish();
    }
    else
    {
        lists = 16;
        clearLists();
        bucketBy(0x2Cu);
    }
    pass(lists, 0xCDu, 0x7DF4u, sp + 0x40u, sp + 0x50u);
    if (lists == 1u)
    {
        if (g.ld32(sp) != 0) // drop the contacts gone off
        {
            uint32_t link = sp;
            do
            {
                const uint32_t c = g.ld32(link);
                if (active(c))
                    link = c + 0xDCu;
                else
                    g.st32(link, next(c));
            } while (g.ld32(link) != 0);
        }
    }
    else
    {
        setReg(ctx, 7, 16); // a3: the list loop's end
        if (anyPair)
        {
            setReg(ctx, 8, lastT0);
            setReg(ctx, 9, lastT1);
            setReg(ctx, 10, lastT2);
            setReg(ctx, 11, 2);
        }
        else // the first linking loop's (four contacts a time) pointers
        {
            setReg(ctx, 8, contact(count - 1u));
            setReg(ctx, 9, contact(count) + 0xDCu);
            setReg(ctx, 10, contact(count) + 0xDCu);
        }
        clearLists();
        bucketBy(0x30u);
    }
    pass(lists, 0xCCu, 0x7DF0u, sp + 0x60u, sp + 0x70u);
    finish();
}
