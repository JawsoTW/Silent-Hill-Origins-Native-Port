// 0x2D12B0 QueryAtomsInBox(world, box, results): collects the atoms of a collision world that touch a box (two
// quadwords, min / max). world +0xC is the atom array (0x60 bytes each), +0x10 the atom count, +0x28 a bit set
// (one bit per atom, cleared first) so each atom is tested once; +0x30 a list of atoms kept outside the grid (u16
// count +0x36, pointer array +0x38); +0x0 / +4 / +8 the grid cell scales, +0x14 / +0x18 the bucket entry arrays
// and counts of a hashed grid (mask +0x1C, used when +0x2C is set; +0x50 what 0x2B41D8 needs for the box's cells).
// A grid cell entry is {s16 x, y, z, u16 count +6, atom pointers +8}, 0xC bytes, and its bucket is the
// Jenkins mix of (x, y, z) masked. An atom is tested by its box: when 0x683034 holds 0x3372F0 and the atom's
// shape (+0x5C -> u16) is 1..5, 0x2D4AF0 gives the box and the VU0 microprogram 0xDF0 the overlap; otherwise
// 0x2A9CC0 and 0x2B4250. A touching atom is appended to results (+0 records of 0x14 bytes, +4 count, +8
// capacity) as {+8 atom, +0xC its index, +0x10 atom}. Returns the number of records added.
// 0x160-byte frame: the cell bounds +0..+0x18, 0x2B41D8's output +0x20, the atom boxes +0x40 / +0x60, box +0x80,
// the first count +0x84, z >> 13 +0x88, the bit set +0x8C, the next x / y / z +0x90 / +0x94 / +0x98, t1 +0xA0,
// ra +0xB0, fp / s7..s0 +0xC0..+0x140, f20 +0x150.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
// \nPS2RECOMP-QUIRK: the vcallms runs the VU0 microprogram through the runtime (executeVU0Microprogram), as
// PS2Recomp's code does; on the PS2 the VU0 runs it in parallel with the EE (see RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include "mpeg_mmi.h"

PS2X_DECOMP(0x2D12B0, QueryAtomsInBox, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t world = arg(ctx, 0), box = arg(ctx, 1), results = arg(ctx, 2);
    Frame f(ctx, 0x160);
    const uint32_t sp = f.at(0);
    const int savedRegs[9] = {16, 17, 18, 19, 20, 21, 22, 23, 30};
    const uint32_t savedAt[9] = {0x140u, 0x130u, 0x120u, 0x110u, 0x100u, 0xF0u, 0xE0u, 0xD0u, 0xC0u};
    for (int i = 0; i < 9; ++i)
    {
        mpeg_mmi::Quad q;
        std::memcpy(q.b, &ctx->r[savedRegs[i]], 16);
        mpeg_mmi::sq(g, sp + savedAt[i], q);
    }
    g.st64(sp + 0xB0u, reg64(ctx, 31));
    g.stf(sp + 0x150u, ctx->f[20]);
    setReg64(ctx, 23, reg64(ctx, 4));
    setReg64(ctx, 30, reg64(ctx, 6));
    g.st32(sp + 0x80u, box);

    // Clear the bit set.
    const uint32_t words = (g.ld32(world + 0x10u) + 0x1Fu) >> 5;
    g.st32(sp + 0x84u, words);
    g.st32(sp + 0x84u, words - 1u);
    if (words != 0)
    {
        const uint32_t bits = g.ld32(world + 0x28u);
        for (uint32_t i = words; i-- != 0;)
            g.st32(bits + i * 4u, 0);
    }
    g.st32(sp + 0x84u, g.ld32(results + 4u));

    const auto atomIndex = [&](uint32_t atom) {
        return static_cast<uint32_t>(static_cast<int32_t>((atom - g.ld32(world + 0xCu)) * 0xAAAAAAABu) >> 5);
    };
    // Tests one atom against the box (its own box goes to frame + boxAt); appends it when it touches.
    const auto testAtom = [&](uint32_t slot, uint32_t index, uint32_t boxAt, bool keepT1) {
        uint32_t touches;
        const uint32_t atom = g.ld32(slot);
        if (g.ld32(0x683034u) == 0x3372F0u && g.ld16(g.ld32(atom + 0x5Cu)) - 1u < 5u)
        {
            setReg(ctx, 4, atom);
            setReg(ctx, 5, 0);
            setReg(ctx, 6, 0);
            setReg(ctx, 7, sp + boxAt);
            mpeg_mmi::Quad t1;
            if (keepT1)
            {
                std::memcpy(t1.b, &ctx->r[9], 16);
                mpeg_mmi::sq(g, sp + 0xA0u, t1);
            }
            call(rdram, ctx, runtime, 0x2D4AF0u);
            const uint32_t mine = sp + boxAt, other = g.ld32(sp + 0x80u);
            setReg(ctx, 4, mine);
            setReg(ctx, 3, other);
            const auto quad = [&](uint32_t a) {
                const mpeg_mmi::Quad q = mpeg_mmi::lq(g, a);
                __m128 v;
                std::memcpy(&v, q.b, 16);
                return v;
            };
            ctx->vu0_vf[2] = quad(mine);
            ctx->vu0_vf[1] = quad(mine + 0x10u);
            ctx->vu0_vf[4] = quad(other);
            ctx->vu0_vf[3] = quad(other + 0x10u);
            setReg(ctx, 8, std::bit_cast<uint32_t>(ctx->f[20]));
            ctx->vu0_vf[5] = _mm_castsi128_ps(ctx->r[8]);
            ctx->vu0_tpc = 0xDF0;
            runtime->executeVU0Microprogram(rdram, ctx, 0xDF0);
            touches = ctx->vi[1];
            setReg(ctx, 2, touches);
            if (keepT1)
            {
                t1 = mpeg_mmi::lq(g, sp + 0xA0u);
                std::memcpy(&ctx->r[9], t1.b, 16);
            }
        }
        else
        {
            setReg(ctx, 4, g.ld32(slot));
            setReg(ctx, 5, 0);
            setReg(ctx, 6, 0);
            setReg(ctx, 7, sp + boxAt);
            mpeg_mmi::Quad t1;
            if (keepT1)
            {
                std::memcpy(t1.b, &ctx->r[9], 16);
                mpeg_mmi::sq(g, sp + 0xA0u, t1);
            }
            call(rdram, ctx, runtime, 0x2A9CC0u);
            setReg(ctx, 5, g.ld32(sp + 0x80u));
            setReg(ctx, 4, sp + boxAt);
            call(rdram, ctx, runtime, 0x2B4250u);
            touches = reg(ctx, 2);
            if (keepT1)
            {
                t1 = mpeg_mmi::lq(g, sp + 0xA0u);
                std::memcpy(&ctx->r[9], t1.b, 16);
            }
        }
        if (touches == 0)
            return;
        const uint32_t count = g.ld32(results + 4u);
        if (count < g.ld32(results + 8u))
        {
            g.st32(results + 4u, count + 1u);
            const uint32_t rec = g.ld32(results) + count * 0x14u;
            g.st32(rec + 8u, g.ld32(slot));
            g.st32(rec + 0xCu, index);
            g.st32(rec + 0x10u, g.ld32(slot));
        }
    };
    // Tests the atoms of a list (u16 count +6, pointers +8) not yet seen.
    const auto testList = [&](uint32_t list, uint32_t boxAt, bool fromGrid) {
        if (g.ld16(list + 6u) == 0)
            return;
        ctx->f[20] = 0.0f;
        uint32_t slot = g.ld32(list + 8u);
        const uint32_t bitsBase = g.ld32(world + 0x28u);
        if (fromGrid)
            setReg(ctx, 9, 1);
        for (uint32_t i = 0; i < g.ld16(list + 6u); ++i, slot += 4u)
        {
            const uint32_t index = atomIndex(g.ld32(slot));
            setReg(ctx, 17, index);
            const uint32_t word = (fromGrid ? g.ld32(sp + 0x8Cu) : bitsBase) + (index >> 5) * 4u;
            const uint32_t bit = 1u << (index & 0x1Fu);
            const uint32_t seen = g.ld32(word);
            if ((seen & bit) != 0)
                continue;
            g.st32(word, seen | bit);
            testAtom(slot, index, boxAt, fromGrid);
        }
    };

    testList(world + 0x30u, 0x40u, false);

    if (g.ld32(world + 0x2Cu) != 0)
    {
        // The box's grid cells, from 0x2B41D8 (max x / y / z at +0x20, min at +0x30), scaled.
        setReg(ctx, 4, sp + 0x20u);
        setReg(ctx, 5, g.ld32(sp + 0x80u));
        setReg(ctx, 6, world + 0x50u);
        call(rdram, ctx, runtime, 0x2B41D8u);
        const float sx = g.ldf(world), sy = g.ldf(world + 4u), sz = g.ldf(world + 8u);
        g.st32(sp + 0x14u, static_cast<uint32_t>(cvtws(mul_s(g.ldf(sp + 0x34u), sy))));
        const int32_t yTo = cvtws(mul_s(g.ldf(sp + 0x24u), sy));
        g.st32(sp + 0x0u, static_cast<uint32_t>(cvtws(mul_s(g.ldf(sp + 0x20u), sx))));
        g.st32(sp + 0x8u, static_cast<uint32_t>(cvtws(mul_s(g.ldf(sp + 0x28u), sz))));
        g.st32(sp + 0x4u, static_cast<uint32_t>(yTo));
        g.st32(sp + 0x10u, static_cast<uint32_t>(cvtws(mul_s(g.ldf(sp + 0x30u), sx))));
        ctx->f[0] = mul_s(g.ldf(sp + 0x38u), sz);
        g.st32(sp + 0x18u, static_cast<uint32_t>(cvtws(ctx->f[0])));
        const auto sint = [&](uint32_t o) { return static_cast<int32_t>(g.ld32(sp + o)); };
        int32_t y = sint(0x14u);
        if (!(sint(0x4u) < y))
        {
            do
            {
                g.st32(sp + 0x94u, static_cast<uint32_t>(y + 1));
                int32_t z = sint(0x18u);
                if (!(sint(0x8u) < z))
                {
                    do
                    {
                        int32_t x = sint(0x10u);
                        g.st32(sp + 0x98u, static_cast<uint32_t>(z + 1));
                        if (!(sint(0x0u) < x))
                        {
                            g.st32(sp + 0x88u, static_cast<uint32_t>(z >> 13));
                            do
                            {
                                // Jenkins mix of (x, y, z); the cell's bucket is c & mask.
                                int32_t a = static_cast<int32_t>((static_cast<uint32_t>(x) - y - z) ^ g.ld32(sp + 0x88u));
                                const uint32_t mask = g.ld32(world + 0x1Cu);
                                int32_t b = static_cast<int32_t>((static_cast<uint32_t>(y) - z - a) ^ (static_cast<uint32_t>(a) << 8));
                                int32_t c = static_cast<int32_t>((static_cast<uint32_t>(z) - a - b) ^ static_cast<uint32_t>(b >> 13));
                                a = static_cast<int32_t>((static_cast<uint32_t>(a) - b - c) ^ static_cast<uint32_t>(c >> 12));
                                b = static_cast<int32_t>((static_cast<uint32_t>(b) - c - a) ^ (static_cast<uint32_t>(a) << 16));
                                c = static_cast<int32_t>((static_cast<uint32_t>(c) - a - b) ^ static_cast<uint32_t>(b >> 5));
                                a = static_cast<int32_t>((static_cast<uint32_t>(a) - b - c) ^ static_cast<uint32_t>(c >> 3));
                                b = static_cast<int32_t>((static_cast<uint32_t>(b) - c - a) ^ (static_cast<uint32_t>(a) << 10));
                                c = static_cast<int32_t>((static_cast<uint32_t>(c) - a - b) ^ static_cast<uint32_t>(b >> 15));
                                const uint32_t bucket = static_cast<uint32_t>(c) & mask;
                                g.st32(sp + 0x90u, static_cast<uint32_t>(x + 1));
                                uint32_t left = g.ld32(g.ld32(world + 0x18u) + bucket * 4u);
                                uint32_t entry = g.ld32(g.ld32(world + 0x14u) + bucket * 4u);
                                uint32_t cell = 0;
                                for (; left != 0; --left, entry += 0xCu)
                                {
                                    if (static_cast<int32_t>(static_cast<int16_t>(g.ld16(entry))) == x &&
                                        static_cast<int32_t>(static_cast<int16_t>(g.ld16(entry + 2u))) == y &&
                                        static_cast<int32_t>(static_cast<int16_t>(g.ld16(entry + 4u))) == z)
                                    {
                                        cell = entry;
                                        break;
                                    }
                                }
                                setReg(ctx, 19, cell);
                                if (cell != 0)
                                {
                                    g.st32(sp + 0x8Cu, g.ld32(world + 0x28u));
                                    setReg(ctx, 8, static_cast<uint32_t>(x));
                                    testList(cell, 0x60u, true);
                                }
                                x = sint(0x90u);
                            } while (!(sint(0x0u) < x));
                        }
                        z = sint(0x98u);
                    } while (!(sint(0x8u) < z));
                }
                y = sint(0x94u);
            } while (!(sint(0x4u) < y));
        }
    }
    setReg(ctx, 2, g.ld32(results + 4u) - g.ld32(sp + 0x84u));
    for (int i = 0; i < 9; ++i)
    {
        const mpeg_mmi::Quad q = mpeg_mmi::lq(g, sp + savedAt[i]);
        std::memcpy(&ctx->r[savedRegs[i]], q.b, 16);
    }
    setReg64(ctx, 31, g.ld64(sp + 0xB0u));
    ctx->f[20] = g.ldf(sp + 0x150u);
    retVoid(ctx); // v0 set above
}
