// 0x2312A8 SetRenderState2312A8(state, value): GS render states. 1 (blend; only when the flag at 0x6B3F20 is set),
// 2 (fog colour) and 3 (alpha test reference) wait for packet room (0x22EF58(0x80000000, 2)), put an A+D GIFtag
// (one register, EOP) at the packet pointer and then the register: ALPHA_1 (0x44) as off (0 -> the "add"
// equation, as the game picks 0x6071243571603524), 0x55555555 (0x1212303012123030) or anything else (the add one);
// FOGCOL (0x42) from value's bytes 0 and 3 (also kept at gp-0x7B70); TEST_1 (0x47) with value's low 16 bits
// merged into the copy at gp-0x7BA0. 4 copies the float at [value] to gp-0x6EEC and clears 0x6B4180; 5 keeps
// [value] at gp-0x7B50 when it is 1 ... 7. Returns 1, or 0 for an unknown state, a full packet or a bad 5.
// As in the game, state 1 reads the packet pointer at 0x6B412C but moves the one at gp-0x6F44; it sets 0x6B3F24 to 1
// for values other than 0 and 0x55555555, and keeps value at gp-0x714C for 0 and 0x55555555.
#include "ps2x_decomp.h"
#include <cstring>

namespace
{
void putQword(uint8_t *rdram, uint32_t addr, uint64_t lo, uint64_t hi)
{
    using namespace ps2x_decomp;
    st<uint64_t>(rdram, addr & ~15u, lo);
    st<uint64_t>(rdram, (addr & ~15u) + 8u, hi);
}
}

PS2X_DECOMP(0x2312A8, SetRenderState2312A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t state = arg(ctx, 0), value = arg(ctx, 1);
    const uint64_t value64 = reg64(ctx, 5); // state 1 tests the whole register
    const uint32_t gp = reg(ctx, 28);
    const uint64_t adTag = 0x1000000000008001ull; // NLOOP 1, EOP, NREG 1 (A+D)

    auto waitRoom = [&]() { return call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 2u}) != 0; };
    switch (state)
    {
    case 1:
    {
        if (g.ld32(0x6B3F20u) == 0 || !waitRoom())
            return ret(ctx, 0);
        uint32_t p = g.ld32(0x6B412Cu);
        putQword(rdram, p, adTag, 0xEu);
        p += 0x10u;
        g.st32(gp - 0x6F44u, p);
        uint64_t alpha;
        if (value64 == 0)
        {
            alpha = 0;
            g.st32(gp - 0x714Cu, 0);
        }
        else if (value64 == 0x55555555u)
        {
            alpha = 0x1212303012123030ull;
            g.st32(gp - 0x714Cu, value);
        }
        else
        {
            alpha = 0x6071243571603524ull;
            g.st32(0x6B3F24u, 1);
        }
        p = g.ld32(gp - 0x6F44u);
        putQword(rdram, p, alpha, 0x44u);
        g.st32(gp - 0x6F44u, p + 0x10u);
        return ret(ctx, 1);
    }
    case 2:
    {
        if (!waitRoom())
            return ret(ctx, 0);
        uint32_t p = g.ld32(0x6B412Cu);
        putQword(rdram, p, adTag, 0xEu);
        p += 0x10u;
        g.st32(0x6B412Cu, p);
        const uint64_t colour = (value & 0xFFu) | (static_cast<uint64_t>(value & 0xFF000000u) << 8);
        g.st64(gp - 0x7B70u, colour);
        putQword(rdram, p, colour, 0x42u);
        g.st32(gp - 0x6F44u, p + 0x10u);
        return ret(ctx, 1);
    }
    case 3:
    {
        if (!waitRoom())
            return ret(ctx, 0);
        uint32_t p = g.ld32(0x6B412Cu);
        putQword(rdram, p, adTag, 0xEu);
        p += 0x10u;
        g.st32(0x6B412Cu, p);
        const uint64_t test = (g.ld64(gp - 0x7BA0u) & 0xFFFFFFFFFFFF0000ull) | (value & 0xFFFFu);
        g.st64(gp - 0x7BA0u, test);
        putQword(rdram, p, test, 0x47u);
        g.st32(gp - 0x6F44u, p + 0x10u);
        return ret(ctx, 1);
    }
    case 4:
        g.st32(0x6B4180u, 0);
        ctx->f[0] = g.ldf(value);
        g.stf(gp - 0x6EECu, ctx->f[0]);
        return ret(ctx, 1);
    case 5:
    {
        const uint32_t v = g.ld32(value);
        if (v - 1u >= 7u)
            return ret(ctx, 0);
        g.st32(gp - 0x7B50u, v);
        return ret(ctx, 1);
    }
    default:
        return ret(ctx, 0);
    }
}
