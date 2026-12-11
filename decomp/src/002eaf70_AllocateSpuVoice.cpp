// 0x2EAF70 AllocateSpuVoice(voice): finds a free hardware voice for voice, with interrupts off (0x326E90 /
// 0x326EE0). Hardware voices 0-47 (two cores of 24) are owned through the table at 0x70E5C0 (0 = free); voice
// flags +0x54 bits 0-1 pick core 0 only (1), core 1 only (2) or either. The first free one gets voice as its owner;
// voice +0x30 = its block in the SPU state (gp-0x7350, 0x20 bytes each), the state's byte +0x600 + n = 1, +0x5A = its
// number on the core * 2 | core, +0x5C = its bit, and that bit is set in five of the state's per-core masks
// (+0x630, +0x638, +0x640, +0x648, +0x650; core 1 at +4). With flag 0x20 it also takes a second one (owner 1,
// voice +0x3C = its block), whose bit the game works out as 1 << (n - 24) even on core 0 (a shift of n + 8 there),
// and the flag becomes 0x10 when there is none. Returns voice, or 0 when no voice was free.
// 0x40-byte frame: ra +0, s2 +0x10, s1 +0x20, s0 +0x30.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2EAF70, AllocateSpuVoice, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t voice = reg(ctx, 4);
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    uint64_t saved[6]; // s0-s2
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const int slotOf[3] = {0x30, 0x20, 0x10}; // s0..s2
    for (int i = 0; i < 3; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    call(rdram, ctx, runtime, 0x326E90u);

    constexpr uint32_t kOwners = 0x70E5C0u;
    const uint32_t gp = reg(ctx, 28);
    const uint32_t fields = voice + 0x30u; // t2
    uint32_t flags = g.ld32(fields + 0x24u); // t3
    const int32_t first = (flags & 3u) == 2u ? 24 : 0;  // t4
    const int32_t end = (flags & 3u) == 1u ? 24 : 48;   // s1
    // the registers the game leaves for the last call (a0-a3, t0, t1)
    // (a1, a3, t0 and t1 keep what the first call left until the game sets them)
    uint32_t a0 = 0x18, a2 = static_cast<uint32_t>(first);
    uint64_t a1 = reg64(ctx, 5), a3 = reg64(ctx, 7), t0 = reg64(ctx, 8), t1 = reg64(ctx, 9);
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    uint32_t found = 0; // s2
    if (first < end)
    {
        a0 = static_cast<uint32_t>(first) * 2u - 0x30u;
        a1 = sx(kOwners + static_cast<uint32_t>(first) * 4u);
        t0 = 1;
        a3 = 1;
        for (int32_t n = first; n < end; ++n)
        {
            if (g.ld32(kOwners + static_cast<uint32_t>(n) * 4u) != 0)
            {
                a2 = static_cast<uint32_t>(n) + 1u;
                a0 += 2u;
                a1 += 4u;
                continue;
            }
            const uint32_t state = g.ld32(gp - 0x7350u);
            g.st32(kOwners + static_cast<uint32_t>(n) * 4u, voice);
            found = voice;
            g.st32(fields, state + static_cast<uint32_t>(n) * 0x20u);
            g.st8(state + static_cast<uint32_t>(n) + 0x600u, 1);
            if (n < 24)
            {
                g.st8(fields + 0x2Au, static_cast<uint32_t>(n) * 2u);
                g.st32(fields + 0x2Cu, 1u << n);
            }
            else
            {
                g.st8(fields + 0x2Au, (static_cast<uint32_t>(n) * 2u - 0x30u) | 1u);
                g.st32(fields + 0x2Cu, 1u << (n - 24));
            }
            const uint32_t base = g.ld32(gp - 0x7350u);
            const auto core = [&]() { return (g.ld8(fields + 0x2Au) & 1u) * 4u; };
            uint32_t at = base + 0x630u + core();
            t1 = sx(g.ld32(fields + 0x2Cu));
            g.st32(at, g.ld32(at) | static_cast<uint32_t>(t1));
            for (const uint32_t mask : {0x638u, 0x640u, 0x648u, 0x650u})
            {
                const uint32_t c = core();
                a0 = g.ld32(fields + 0x2Cu);
                at = base + mask + c;
                g.st32(at, g.ld32(at) | a0);
                if (mask == 0x638u) a2 = at;
                if (mask == 0x640u) a3 = sx(at);
                if (mask == 0x648u) t0 = sx(at);
                if (mask == 0x650u) a1 = sx(at);
            }
            break;
        }
    }
    if (found != 0 && (flags & 0x20u) != 0)
    {
        // a second voice
        bool second = false; // t3
        a2 = static_cast<uint32_t>(first);
        if (first < end)
        {
            a3 = 1;
            a0 = kOwners + static_cast<uint32_t>(first) * 4u;
            a1 = 4;
            for (int32_t n = first; n < end; ++n)
            {
                if (g.ld32(kOwners + static_cast<uint32_t>(n) * 4u) != 0)
                {
                    a2 = static_cast<uint32_t>(n) + 1u;
                    a0 += 4u;
                    continue;
                }
                g.st32(kOwners + static_cast<uint32_t>(n) * 4u, 1);
                second = true;
                const uint32_t state = g.ld32(gp - 0x7350u);
                g.st32(fields + 0xCu, state + static_cast<uint32_t>(n) * 0x20u);
                g.st8(state + static_cast<uint32_t>(n) + 0x600u, 1);
                const uint32_t base = g.ld32(gp - 0x7350u);
                const uint32_t c = n < 24 ? 0u : 4u; // the core's word
                a1 = c;
                a2 = 1u << ((static_cast<uint32_t>(n) - 24u) & 31u); // (the game's shift: n + 8 on core 0)
                a3 = sx(base + 0x638u + c);
                t1 = sx(base + 0x640u + c);
                t0 = sx(base + 0x648u + c);
                a0 = base + 0x650u + c;
                for (const uint32_t at : {base + 0x630u + c, base + 0x638u + c, base + 0x640u + c, base + 0x648u + c, a0})
                    g.st32(at, g.ld32(at) | a2);
                break;
            }
        }
        flags = second ? 1u : 0u;
        if (!second)
            g.st32(fields + 0x24u, (g.ld32(fields + 0x24u) & 0xFFFFFFDFu) | 0x10u);
    }
    else if (found != 0)
        a2 = static_cast<uint32_t>(first);
    setReg(ctx, 4, a0);
    setReg64(ctx, 5, a1);
    setReg(ctx, 6, a2);
    setReg64(ctx, 7, a3);
    setReg64(ctx, 8, t0);
    setReg64(ctx, 9, t1);
    setReg(ctx, 10, fields);
    setReg(ctx, 11, flags);
    call(rdram, ctx, runtime, 0x326EE0u);
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, ra);
    setReg(ctx, 2, found);
    retVoid(ctx);
}
