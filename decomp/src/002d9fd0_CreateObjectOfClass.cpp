// 0x2D9FD0 CreateObjectOfClass(cls, group, flags, data, allocFn, allocArg): makes an object of the class.
//   With tracking on (gp-0x74AC): no group means 0x2DAA58() (the default one), and 0x2E3F00(*group, cls) must agree
//   (else 0).
//   Without data, the class's defaults are made by its +0x3C(0, buffer) in a buffer (0x200 bytes on the stack, or
//   0x2DC1D8(cls +0x44, 0x1080B) for a bigger size; 0 when that fails); with no +0x3C the data is 0.
//   size = 0x2DA800(cls, flags & 7, &extra); when the class key (+0) matches the 16 bytes at 0x6AEFC0
//   (0x2DF450 = 0), the alignment 1 << (cls +0x40 >> 28) is added to it.
//   The memory comes from allocFn(cls, allocArg, data, size) (flags |= 0x20) or else 0x2DA6A0(cls, &flags, data,
//   size). With an alignment, a misaligned block is rounded up and the original pointer kept for freeing just
//   before it (flags |= 8) or, with less than four bytes of room there, just after the object (flags |= 0x10).
//   No memory: the buffer is freed (0x2DC200), 0. Else object +0x24 = group, 0x2DA2E0(object, cls, flags, extra),
//   with tracking the object goes on the group's list (+0xC; links at object +0x14 / +0x18), and the class's
//   +0x28(object, group, data, allocFn, allocArg) must succeed (else the buffer is freed, the object unlinked and
//   destroyed (0x2E4258(object, 0, 0)), 0). Then the buffer is freed and the object goes on the list at gp-0x7038
//   (links +4 / +8). Returns the object.
// Values the game copies whole from returned registers (daddu) are kept 64-bit for the next call's arguments.
// 0x2C0-byte frame: the default buffer +0, the key +0x200, extra +0x210, flags +0x214, ra +0x220, fp +0x230,
// s7..s0 +0x240..+0x2B0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2D9FD0, CreateObjectOfClass, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cls64 = reg64(ctx, 4), allocFn64 = reg64(ctx, 8), allocArg64 = reg64(ctx, 9);
    const uint32_t cls = static_cast<uint32_t>(cls64), allocFn = static_cast<uint32_t>(allocFn64);
    uint64_t group64 = reg64(ctx, 5), data64 = reg64(ctx, 7);
    Frame f(ctx, 0x2C0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[8] = {0x2B0, 0x2A0, 0x290, 0x280, 0x270, 0x260, 0x250, 0x240}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x230u, saved[16]);
    g.st64(sp + 0x238u, saved[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x220u, ra);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t flags = sp + 0x214u, extra = sp + 0x210u;
    setReg(ctx, 6, reg(ctx, 6) & 7u);
    g.st32(flags, reg(ctx, 6));

    if (g.ld32(gp - 0x74ACu) != 0)
    {
        if (static_cast<uint32_t>(group64) == 0)
            group64 = fn(0x2DAA58u);
        setReg(ctx, 4, g.ld32(static_cast<uint32_t>(group64)));
        setReg64(ctx, 5, cls64);
        if (fn(0x2E3F00u) == 0)
            return finish(0);
    }
    const uint32_t group = static_cast<uint32_t>(group64);
    uint64_t buffer64 = 0; // s6: an allocated defaults buffer
    if (static_cast<uint32_t>(data64) == 0)
    {
        data64 = sp;
        if (!(g.ld16(cls + 0x44u) < 0x201u))
        {
            setReg(ctx, 4, g.ld16(cls + 0x44u));
            setReg(ctx, 5, 0x1080Bu);
            buffer64 = fn(0x2DC1D8u);
            data64 = buffer64;
            if (static_cast<uint32_t>(buffer64) == 0)
                return finish(0);
        }
        if (const uint32_t defaults = g.ld32(cls + 0x3Cu); defaults == 0)
            data64 = 0;
        else
        {
            setReg(ctx, 4, 0);
            setReg64(ctx, 5, data64);
            fn(defaults);
        }
    }
    const uint32_t data = static_cast<uint32_t>(data64);
    const auto freeBuffer = [&]() {
        if (static_cast<uint32_t>(buffer64) != 0)
        {
            setReg64(ctx, 4, buffer64);
            fn(0x2DC200u);
        }
    };
    setReg64(ctx, 4, cls64);
    setReg(ctx, 5, g.ld32(flags));
    setReg(ctx, 6, extra);
    uint64_t size64 = fn(0x2DA800u);
    // the class key against the one at 0x6AEFC0
    const uint64_t key0 = g.ld64(0x6AEFC0u), key1 = g.ld64(0x6AEFC8u);
    g.st64(sp + 0x200u, key0);
    g.st64(sp + 0x208u, key1);
    setReg(ctx, 4, sp + 0x200u);
    setReg(ctx, 5, g.ld32(cls));
    setReg64(ctx, 6, key1);
    setReg(ctx, 8, 0x6AEFC0u);
    uint32_t align = 0;
    if (fn(0x2DF450u) == 0)
    {
        align = 1u << (g.ld32(cls + 0x40u) >> 28);
        size64 = sx(static_cast<uint32_t>(size64) + align);
    }
    uint64_t object64 = 0;
    if (allocFn != 0)
    {
        setReg64(ctx, 4, cls64);
        setReg64(ctx, 5, allocArg64);
        setReg64(ctx, 6, data64);
        setReg64(ctx, 7, size64);
        object64 = fn(allocFn);
        if (static_cast<uint32_t>(object64) != 0)
            g.st32(flags, g.ld32(flags) | 0x20u);
    }
    if (static_cast<uint32_t>(object64) == 0)
    {
        setReg64(ctx, 4, cls64);
        setReg(ctx, 5, flags);
        setReg64(ctx, 6, data64);
        setReg64(ctx, 7, size64);
        object64 = fn(0x2DA6A0u);
    }
    if (align != 0 && (static_cast<uint32_t>(object64) & (align - 1u)) != 0)
    {
        const uint32_t raw = static_cast<uint32_t>(object64);
        const uint32_t aligned = (raw - 1u + align) & ~(align - 1u);
        if (aligned - raw < 4u)
        {
            g.st32(aligned + static_cast<uint32_t>(size64), raw);
            g.st32(flags, g.ld32(flags) | 0x10u);
        }
        else
        {
            g.st32(aligned - 4u, raw);
            g.st32(flags, g.ld32(flags) | 8u);
        }
        object64 = sx(aligned);
    }
    const uint32_t object = static_cast<uint32_t>(object64);
    if (object == 0)
    {
        freeBuffer();
        return finish(0);
    }
    g.st32(object + 0x24u, group);
    setReg64(ctx, 4, object64);
    setReg64(ctx, 5, cls64);
    setReg(ctx, 6, g.ld32(flags));
    setReg(ctx, 7, g.ld32(extra));
    fn(0x2DA2E0u);
    if (g.ld32(gp - 0x74ACu) != 0)
    {
        const uint32_t first = g.ld32(group + 0xCu);
        g.st32(object + 0x18u, group + 0xCu);
        g.st32(object + 0x14u, first);
        g.st32(g.ld32(group + 0xCu) + 4u, object + 0x14u);
        g.st32(group + 0xCu, object + 0x14u);
    }
    setReg64(ctx, 5, group64);
    if (const uint32_t made = g.ld32(g.ld32(object) + 0x28u); made != 0)
    {
        setReg64(ctx, 6, data64);
        setReg64(ctx, 7, allocFn64);
        setReg64(ctx, 8, allocArg64);
        setReg64(ctx, 4, object64);
        if (static_cast<uint32_t>(fn(made)) == 0)
        {
            freeBuffer();
            if (g.ld32(gp - 0x74ACu) != 0)
            {
                g.st32(g.ld32(object + 0x18u), g.ld32(object + 0x14u));
                g.st32(g.ld32(object + 0x14u) + 4u, g.ld32(object + 0x18u));
            }
            setReg64(ctx, 4, object64);
            setReg(ctx, 5, 0);
            setReg(ctx, 6, 0);
            fn(0x2E4258u);
            return finish(0);
        }
    }
    freeBuffer();
    g.st32(object + 8u, gp - 0x7038u);
    g.st32(object + 4u, g.ld32(gp - 0x7038u));
    g.st32(g.ld32(gp - 0x7038u) + 4u, object + 4u);
    g.st32(gp - 0x7038u, object + 4u);
    finish(object64);
}
