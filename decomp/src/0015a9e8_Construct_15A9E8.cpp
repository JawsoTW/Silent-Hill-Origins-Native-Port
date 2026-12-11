// 0x15A9E8 Construct_15A9E8(trail, desc, owner, word): sets up a ribbon trail from its description: +0xB4 = word,
// the point count (byte desc+0) and its halfword ids (desc+2...) copied, the material words +0x14 / +0x18, the step
// 1 / (count - 1) at +0x2C, widths (+0x48 = 1, +0x4C = 1/8), and two vertex pools (func_2023C0(0x1C, 2) headers
// {lists, count, 0, 0, buffer, 1, lists}: 4 lists over count * 0x90 bytes, then 0x80 lists over count * 0x180 * 12
// bytes; each list of 0x14 bytes points at three 12-byte vertex runs of `count` each in the buffer). Builds its
// clump (func_15CEB8(trail, count, +0x18, 0x80)) at +0x24, adds it to the owner's list (CallOnOwnerList_17BA40 on
// 0x33870C), and for the first part of +0x14 with id 0xA0B (FindNthMatch_196D70) makes a 0x14-byte target {part,
// 0, element array (FindSlotById275F30, CreateElementArray(1, ...), func_275570)} hooked by CallTargetHook_15CAE0
// at +0x28. Then its atomics' callback 0x15CB08 fills +0x3C, +0x94 = 1, StartSlotMode3 (+0x3C, trail). Returns
// trail.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x15A9E8, Construct_15A9E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t trail = arg(ctx, 0), desc = arg(ctx, 1), owner = arg(ctx, 2), word = arg(ctx, 3);
    const Frame frame(ctx, 0x70);
    const uint32_t newBlock = 0x2023C0u, newArray = 0x202490u;
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = int64_t(int32_t(a)) * int32_t(b);
        ctx->lo = sext(uint32_t(product));
        ctx->hi = sext(uint32_t(uint64_t(product) >> 32));
        return uint32_t(product);
    };

    g.st32(trail + 0xB4, word);
    g.stf(trail + 0x48, fbits(0x3F800000u));
    g.st32(trail + 0x28, 0);
    g.st32(trail + 0x34, 0);
    g.st32(trail + 0x38, 0);
    g.st8(trail, g.ld8(desc));
    for (uint32_t i = 0; i < g.ld8(trail); ++i)
        g.st16(trail + 2 + 2 * i, g.ld16(desc + 2 + 2 * i));
    g.st32(trail + 0x14, g.ld32(desc + 0x14));
    g.st32(trail + 0xA8, 0);
    g.st32(trail + 0xB0, 0);
    g.st32(trail + 0xAC, 0);
    g.st32(trail + 0x18, g.ld32(desc + 0x18));
    const uint32_t points = g.ld8(desc);
    g.st32(trail + 0x40, 0);
    g.st8(trail + 0x30, uint8_t(points));
    g.stf(trail + 0x4C, fbits(0x3E000000u)); // 1/8
    // PS2RECOMP-QUIRK: cvt.s.w / div.s go through the recompiler's FPU helpers.
    g.stf(trail + 0x2C, div_s(fbits(0x3F800000u), cvtsw(int32_t((points & 0xFF) - 1))));

    // a vertex pool: `lists` lists of three runs of `count` 12-byte vertices
    const auto makePool = [&](uint32_t lists, uint32_t bytes) {
        const uint32_t pool = call(rdram, ctx, runtime, newBlock, {0x1C, 2});
        const uint32_t count = g.ld8(trail + 0x30);
        const uint32_t size = bytes == 0x90 ? mult(count, 0x90) : mult(mult(count, 0x180), 0xC);
        g.st32(pool + 0x14, 1);
        g.st32(pool + 0x18, lists);
        g.st32(pool, 0);
        g.st32(pool + 4, count);
        g.st32(pool + 8, 0);
        g.st32(pool + 0xC, 0);
        g.st32(pool + 0x10, 0);
        g.st32(pool + 0x10, call(rdram, ctx, runtime, newArray, {size, 2}));
        const uint32_t listBytes = mult(g.ld32(pool + 0x18), 0x14);
        g.st32(pool, call(rdram, ctx, runtime, newArray, {listBytes, 2}));
        // each list's first run, then its second and third
        uint32_t run = 0;
        if (int32_t(g.ld32(pool + 0x18)) > 0)
        {
            for (int32_t i = 0; i < int32_t(g.ld32(pool + 0x18)); ++i)
            {
                const uint32_t offset = mult(run, 0xC);
                run += count;
                g.st32(g.ld32(pool) + 0x14 * uint32_t(i), g.ld32(pool + 0x10) + offset);
            }
            setReg(ctx, 8, 0xC);
        }
        if (int32_t(g.ld32(pool + 0x18)) > 0)
        {
            int32_t i = 0;
            for (; i < int32_t(g.ld32(pool + 0x18)); ++i)
            {
                const uint32_t second = mult(run, 0xC);
                run += count;
                const uint32_t third = mult(run, 0xC);
                run += count;
                g.st32(g.ld32(pool) + 0x14 * uint32_t(i) + 0xC, g.ld32(pool + 0x10) + second);
                g.st32(g.ld32(pool) + 0x14 * uint32_t(i) + 0x10, g.ld32(pool + 0x10) + third);
            }
            setReg(ctx, 8, 0x14 * uint32_t(i));
            setReg(ctx, 9, 0xC);
        }
        return pool;
    };
    g.st32(trail + 0x1C, makePool(4, 0x90));
    g.st32(trail + 0x20, makePool(0x80, 0x180));

    // the clump, the owner's list and the target part
    const uint32_t clump = call(rdram, ctx, runtime, 0x15CEB8u, {trail, g.ld8(trail + 0x30), g.ld32(trail + 0x18), 0x80});
    g.st32(trail + 0x24, clump);
    call(rdram, ctx, runtime, 0x17BA40u, {g.ld32(0x33870Cu), clump, owner}); // CallOnOwnerList_17BA40
    for (uint32_t n = 0;; ++n)
    {
        const uint32_t part = call(rdram, ctx, runtime, 0x196D70u, {g.ld32(trail + 0x14), n}); // FindNthMatch_196D70
        if (part == 0)
            break;
        if (g.ld32(g.ld32(part)) != 0xA0B)
            continue;
        const uint32_t target = call(rdram, ctx, runtime, newBlock, {0x14, 2});
        g.st32(target, part);
        const uint32_t slot = call(rdram, ctx, runtime, 0x275F30u, {g.ld32(g.ld32(part))}); // FindSlotById275F30
        const uint32_t elements = call(rdram, ctx, runtime, 0x276380u, {1, g.ld32(slot + 4)}); // CreateElementArray
        g.st32(target + 8, elements);
        call(rdram, ctx, runtime, 0x275570u, {elements, g.ld32(target)});
        g.st32(target + 4, 0);
        call(rdram, ctx, runtime, 0x15CAE0u, {target}); // CallTargetHook_15CAE0
        g.st32(trail + 0x28, target);
        break;
    }
    g.st32(trail + 0x3C, 0);
    g.st32(trail + 0x94, 1);
    call(rdram, ctx, runtime, 0x255168u, {g.ld32(trail + 0x24), 0x15CB08u, trail + 0x3C}); // RpClumpForAllAtomics
    g.st32(trail + 0x90, 0);
    call(rdram, ctx, runtime, 0x1DCEC0u, {g.ld32(trail + 0x3C), trail}); // StartSlotMode3
    g.st32(trail + 0xA4, 0);
    ret(ctx, trail);
}
