// 0x2D85E8 SetupInstanceParts2(obj): the twin of 0x2D7360 (gp-0x74C0 cleared instead of gp-0x74D0, the result
// kept at frame +0x64 and the second count at +0x68, and obj+0xC written after the second loop). It fills an instance from its description obj+4 (desc). Returns obj, or 0 when
// the pool at obj+0 is full (its +0xC count not below its +8 size) or the heap obj+0x24 has fewer free slots
// than desc+8 (0x2AD618) or desc+0xA (0x2AD620) asks for. Otherwise the pool count goes up, gp-0x74D0 = 0 and:
// - for each of desc+8 entries i of the table at obj+0x10 (12 bytes each): +4 = 0x2AE030(heap,
//   desc[0x14] + i * 0x4C, its +8); obj+0xC (halfword) = the count.
// - for each of desc+0xA pairs i of halfwords at desc+0x1C: the frame gets (obj, first) at +0 and (obj, second)
//   at +0x10, and obj+0x18 [i] = 0x3096C8(heap, desc[0x18] + i * 0xB4, frame, frame + 0x10); obj+0x14
//   (halfword) = the count.
// - when obj+8 has bit 0x10000: for each of desc+0x20 entries of the word list at desc+0x2C that is not -1:
//   0x24B9F0(frame + 0x20, obj[0x3C] + it * 0x40), the 64 bytes at obj[0x3C] + i * 0x40 copied to obj[0x38]
//   + i * 0x40, and 0x24BE90(that copy, frame + 0x20, 2).
// The first two loops are unrolled four times by the compiler (the remainder first); the registers each
// unrolled step leaves in a3..t2 are set as the game sets them, since they are compared at the calls.
// 0x110-byte frame: the two pairs +0 / +0x10, a 64-byte block +0x20, the counts +0x60 / +0x68, the result
// +0x64, ra +0x70, fp +0x80, s7..s0 +0x90..+0x100.
#include "mpeg_mmi.h"

PS2X_DECOMP(0x2D85E8, SetupInstanceParts2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = reg(ctx, 4);
    const uint64_t objReg = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x110);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const uint32_t slotOf[9] = {0x100u, 0xF0u, 0xE0u, 0xD0u, 0xC0u, 0xB0u, 0xA0u, 0x90u, 0x80u}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x70u, reg64(ctx, 31));
    setReg64(ctx, 19, objReg);
    g.st32(sp + 0x64u, 0);

    const auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 9; ++i)
        {
            saved[2 * i] = g.ld64(sp + slotOf[i]);
            saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
        }
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, g.ld64(sp + 0x70u));
        retVoid(ctx);
    };

    {
        const uint32_t pool = g.ld32(obj);
        if (!(g.ld32(pool + 0xCu) < g.ld32(pool + 8u)))
            return finish(sext(g.ld32(sp + 0x64u)));
    }
    g.st32(sp + 0x64u, obj);
    const uint32_t desc = g.ld32(obj + 4u);
    const uint32_t heap = g.ld32(obj + 0x24u);
    setReg(ctx, 30, desc);
    setReg(ctx, 23, heap);
    g.st32(sp + 0x60u, g.ld16(desc + 8u));
    g.st32(sp + 0x68u, g.ld16(desc + 0xAu));
    setReg(ctx, 4, heap);
    call(rdram, ctx, runtime, 0x2AD618u);
    if (static_cast<uint64_t>(reg64(ctx, 2)) < static_cast<uint64_t>(sext(g.ld32(sp + 0x60u))))
        return finish(0);
    setReg(ctx, 4, heap);
    call(rdram, ctx, runtime, 0x2AD620u);
    if (static_cast<uint64_t>(reg64(ctx, 2)) < static_cast<uint64_t>(sext(g.ld32(sp + 0x68u))))
        return finish(0);
    {
        const uint32_t pool = g.ld32(g.ld32(sp + 0x64u));
        g.st32(pool + 0xCu, g.ld32(pool + 0xCu) + 1u);
    }
    g.st32(gp - 0x74C0u, 0);

    // The entries of the table at obj+0x10.
    const uint32_t count1 = g.ld32(sp + 0x60u);
    if (count1 != 0)
    {
        const uint32_t rest = count1 & 3u;
        uint32_t i = 0;
        // The remainder, one at a time (3: steps A, B, C; 2: B, C; 1: C).
        for (uint32_t step = 3u - rest; rest != 0 && step < 3u; ++step, ++i)
        {
            const uint32_t tableBase = step < 2u ? g.ld32(g.ld32(sp + 0x64u) + 0x10u) : g.ld32(obj + 0x10u);
            setReg(ctx, 4, heap);
            setReg(ctx, 5, g.ld32(desc + 0x14u) + i * 0x4Cu);
            setReg(ctx, 6, g.ld32(tableBase + i * 0xCu + 8u));
            call(rdram, ctx, runtime, 0x2AE030u);
            const uint32_t result = reg(ctx, 2);
            const uint32_t back = step < 2u ? g.ld32(g.ld32(sp + 0x64u) + 0x10u) : g.ld32(obj + 0x10u);
            g.st32(back + i * 0xCu + 4u, result);
        }
        setReg(ctx, 20, i);
        // Then four at a time.
        while (i < count1)
        {
            const uint32_t s5 = i * 0xCu, s6 = i * 0x4Cu;
            setReg(ctx, 4, heap);
            setReg(ctx, 5, g.ld32(desc + 0x14u) + s6);
            setReg(ctx, 6, g.ld32(g.ld32(obj + 0x10u) + s5 + 8u));
            call(rdram, ctx, runtime, 0x2AE030u);
            uint32_t result = reg(ctx, 2);
            for (uint32_t k = 1; k < 4u; ++k)
            {
                const uint32_t table = g.ld32(obj + 0x10u);
                setReg(ctx, 4, heap);
                setReg(ctx, 6, g.ld32(table + s5 + k * 0xCu + 8u));
                setReg(ctx, 5, g.ld32(desc + 0x14u) + s6 + k * 0x4Cu);
                if (k == 1u)
                {
                    setReg(ctx, 7, table + s5);
                    setReg(ctx, 8, s6 + 0x4Cu);
                }
                else
                {
                    setReg(ctx, 7, s6 + k * 0x4Cu);
                }
                g.st32(table + s5 + (k - 1u) * 0xCu + 4u, result);
                call(rdram, ctx, runtime, 0x2AE030u);
                result = reg(ctx, 2);
            }
            i += 4u;
            setReg(ctx, 20, i);
            g.st32(g.ld32(obj + 0x10u) + s5 + 3u * 0xCu + 4u, result);
        }
    }

    // The pairs at desc+0x1C.
    g.st32(sp, obj);
    const uint32_t count2 = g.ld32(sp + 0x68u);
    g.st32(sp + 0x10u, obj);
    if (count2 != 0)
    {
        const uint32_t rest = count2 & 3u;
        uint32_t i = 0;
        const auto setPair = [&](uint32_t pair) {
            g.st16(sp + 4u, g.ld16(pair));
            g.st16(sp + 0x14u, g.ld16(pair + 2u));
        };
        for (uint32_t step = 3u - rest; rest != 0 && step < 3u; ++step, ++i)
        {
            const uint32_t pairs = g.ld32(desc + 0x1Cu);
            const uint32_t self = g.ld32(obj + 4u);
            setReg(ctx, 8, step == 0u ? pairs : self);
            setReg(ctx, 4, heap);
            setReg(ctx, 6, sp);
            setReg(ctx, 7, sp + 0x10u);
            setReg(ctx, 5, g.ld32(self + 0x18u) + i * 0xB4u);
            setPair(pairs + i * 4u);
            call(rdram, ctx, runtime, 0x3096C8u);
            g.st32(g.ld32(obj + 0x18u) + i * 4u, reg(ctx, 2));
        }
        setReg(ctx, 20, i);
        while (i < count2)
        {
            const uint32_t s5 = i * 4u, s6 = i * 0xB4u;
            {
                const uint32_t pairs = g.ld32(desc + 0x1Cu);
                const uint32_t self = g.ld32(obj + 4u);
                setReg(ctx, 6, sp);
                setReg(ctx, 8, self);
                setReg(ctx, 7, sp + 0x10u);
                setReg(ctx, 4, heap);
                setReg(ctx, 5, g.ld32(self + 0x18u) + s6);
                setPair(pairs + s5);
                call(rdram, ctx, runtime, 0x3096C8u);
            }
            uint32_t result = reg(ctx, 2);
            for (uint32_t k = 1; k < 4u; ++k)
            {
                const uint32_t pair = g.ld32(desc + 0x1Cu) + s5 + k * 4u;
                const uint32_t self = g.ld32(obj + 4u);
                const uint32_t results = g.ld32(obj + 0x18u);
                const uint16_t first = g.ld16(pair);
                setReg(ctx, 9, self);
                setReg(ctx, 10, s6 + k * 0xB4u);
                setReg(ctx, 8, k == 1u ? pair : first);
                setReg(ctx, 6, sp);
                setReg(ctx, 7, sp + 0x10u);
                setReg(ctx, 5, g.ld32(self + 0x18u) + s6 + k * 0xB4u);
                g.st16(sp + 4u, first);
                g.st32(results + s5 + (k - 1u) * 4u, result);
                g.st16(sp + 0x14u, g.ld16(pair + 2u));
                setReg(ctx, 4, heap);
                call(rdram, ctx, runtime, 0x3096C8u);
                result = reg(ctx, 2);
            }
            i += 4u;
            setReg(ctx, 20, i);
            g.st32(g.ld32(obj + 0x18u) + s5 + 3u * 4u, result);
        }
    }

    // The 64-byte blocks.
    g.st16(obj + 0x14u, static_cast<uint16_t>(g.ld32(sp + 0x68u)));
    g.st16(obj + 0xCu, static_cast<uint16_t>(g.ld32(sp + 0x60u)));
    if ((g.ld32(obj + 8u) & 0x10000u) != 0 && g.ld32(g.ld32(obj + 4u) + 0x20u) != 0)
    {
        setReg64(ctx, 18, ~0ull);
        setReg(ctx, 17, sp + 0x20u);
        for (uint32_t i = 0; i < g.ld32(g.ld32(obj + 4u) + 0x20u);)
        {
            setReg(ctx, 16, i * 0x40u);
            setReg(ctx, 21, i * 4u);
            const int32_t index = static_cast<int32_t>(g.ld32(g.ld32(desc + 0x2Cu) + i * 4u));
            if (index != -1)
            {
                setReg(ctx, 4, sp + 0x20u);
                setReg(ctx, 5, g.ld32(obj + 0x3Cu) + static_cast<uint32_t>(index) * 0x40u);
                call(rdram, ctx, runtime, 0x24B9F0u);
                const uint32_t from = g.ld32(obj + 0x3Cu) + i * 0x40u;
                const uint32_t to = g.ld32(obj + 0x38u) + i * 0x40u;
                for (uint32_t q = 0; q < 0x40u; q += 0x10u)
                    mpeg_mmi::sq(g, to + q, mpeg_mmi::lq(g, from + q));
                setReg(ctx, 4, g.ld32(obj + 0x38u) + i * 0x40u);
                setReg(ctx, 5, sp + 0x20u);
                setReg(ctx, 6, 2);
                setReg(ctx, 7, from);
                call(rdram, ctx, runtime, 0x24BE90u);
            }
            ++i;
            setReg(ctx, 20, i);
        }
    }
    finish(sext(g.ld32(sp + 0x64u)));
}
