// 0x2EF9B8 CopyTextureSlots(to, from): copies the eight slots at (the base at gp-0x6F58) + from + 8 into the same
// place of to. An empty slot is copied as 0; for one in use (its first word the texture t) the copy is
// 0x276380(0x276338(t), word +4 of t's first word), then 0x276460(copy, slot) and 0x2EF6E0(t).
// When a copy fails (0) it is stored as 0 and the copies made before it are undone (for each one in use:
// 0x2EF678(its first word), 0x276428(it)) and 0 is returned; otherwise to is returned.
// 0x90-byte frame: ra +0, s7..s0 +0x10..+0x80. Reached only through a pointer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2EF9B8, CopyTextureSlots, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t to = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x90);
    const uint32_t sp = f.at(0);
    uint64_t saved[16]; // s0-s7
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[8] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u, 0x10u}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp, reg64(ctx, 31));
    const uint32_t base = g.ld32(gp - 0x6F58u);
    const uint32_t toBase = static_cast<uint32_t>(to) + base;
    const uint32_t fromSlots = reg(ctx, 5) + base + 8u, toSlots = toBase + 8u;
    setReg(ctx, 5, reg(ctx, 5) + base); // a1 keeps from + base into the first call
    setReg64(ctx, 23, to);
    setReg(ctx, 20, toBase);
    uint32_t done = 0;
    bool ok = true;
    for (; done < 8u; ++done)
    {
        setReg(ctx, 18, toSlots + done * 4u);
        setReg(ctx, 19, fromSlots + done * 4u);
        setReg(ctx, 21, done);
        const uint32_t slot = g.ld32(fromSlots + done * 4u);
        setReg(ctx, 16, slot);
        if (slot == 0)
        {
            g.st32(toSlots + done * 4u, 0);
            continue;
        }
        const uint32_t texture = g.ld32(slot);
        setReg(ctx, 17, texture);
        setReg(ctx, 4, texture);
        call(rdram, ctx, runtime, 0x276338u);
        const uint64_t raster = reg64(ctx, 2);
        setReg64(ctx, 4, raster);
        setReg(ctx, 5, g.ld32(g.ld32(texture) + 4u));
        call(rdram, ctx, runtime, 0x276380u);
        const uint64_t copy = reg64(ctx, 2);
        g.st32(toSlots + done * 4u, static_cast<uint32_t>(copy));
        if (copy == 0)
        {
            ok = false;
            break;
        }
        setReg64(ctx, 4, copy);
        setReg(ctx, 5, slot);
        call(rdram, ctx, runtime, 0x276460u);
        setReg(ctx, 4, texture);
        call(rdram, ctx, runtime, 0x2EF6E0u);
    }
    uint64_t result = to;
    if (!ok)
    {
        result = 0;
        for (uint32_t j = 0; j < done; ++j)
        {
            const uint32_t at = toSlots + j * 4u;
            setReg(ctx, 16, at);
            setReg(ctx, 17, j);
            const uint32_t slot = g.ld32(at);
            if (slot == 0)
                continue;
            setReg(ctx, 4, g.ld32(slot));
            call(rdram, ctx, runtime, 0x2EF678u);
            setReg(ctx, 4, g.ld32(at));
            call(rdram, ctx, runtime, 0x276428u);
        }
    }
    setReg64(ctx, 2, result);
    for (int i = 0; i < 8; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
