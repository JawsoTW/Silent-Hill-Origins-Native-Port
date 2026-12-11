// 0x2DE468 CreateVoice(group, id, sound, variant, flags, voice): makes a voice of a group for a sound description
// (0x1C bytes: data +0x10, size +0x14) and an optional variant description. A variant with a pointer (+4) must pass
// HasMatchingEntry 0x2DE140 when the group has +0x24; without a variant the group's table (+0x28, index +0x2C) can
// give one, filled into the frame by FillInfo2DDC80 0x2DDC80 (its +0 and data from the sound), else the sound stands
// in. When SameRecord2DDAC0 0x2DDAC0 says so the variant takes the sound's data; its +8 is 0x2E7DD0(sound, 0, it).
// The voice is the one given (+0x54 = 4) or one from the group's pool (+0x3C, made from +0x34's +0x5C by 0x2E09C0
// (8, 1, 1, 0, 0x30806) when missing) or from the shared pool 0x708068 (PoolAlloc2E0600 0x2E0600(pool, 0x30806);
// +0x54 = 1). After Clear12 0x2DF6C8 it gets the group (+0xC), the id (+0x58), copies of the sound (+0x10) and the
// variant (+0x2C) with their data duplicated (CallAllocHook 0x2DC1D8(size, 0x30806), memcpy), flag 2 (or flags & 2
// for a variant whose byte +0xD is 1, flags & 1 forcing it) and flags & 8, +0x50 = its +0x5C when the group has
// +0x34. The group's hook (+0xC) may refuse it (ReleaseBlock 0x2DF2B8); else it goes on the list 0x2DD2F0() by
// AddUniqueToList 0x2DD280. Returns the voice, or 0.
// 0x90-byte frame: the table's variant +0..+0x1B, ra +0x20, s5..s0 +0x30..+0x80.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DE468, CreateVoice, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t group64 = reg64(ctx, 4), id64 = reg64(ctx, 5), sound64 = reg64(ctx, 6), variant64 = reg64(ctx, 7);
    const uint64_t flags64 = reg64(ctx, 8), voice64 = reg64(ctx, 9);
    const uint32_t group = static_cast<uint32_t>(group64), sound = static_cast<uint32_t>(sound64);
    Frame f(ctx, 0x90);
    const uint32_t sp = f.at(0);
    uint64_t s[12]; // s0-s5
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 6; ++i)
    {
        g.st64(sp + 0x80u - 0x10u * i, s[2 * i]);
        g.st64(sp + 0x88u - 0x10u * i, s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x20u, ra);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    // the variant
    uint64_t variant = variant64; // s1
    bool checked = false;
    if (variant != 0 && g.ld32(static_cast<uint32_t>(variant) + 4u) != 0 && g.ld32(group + 0x24u) != 0)
    {
        setReg64(ctx, 5, variant);
        if (fn(0x2DE140u) == 0)
            return finish(0);
        checked = true;
    }
    if (!checked)
    {
        const uint32_t table = g.ld32(group + 0x28u);
        const uint32_t entry = table != 0 ? g.ld32(table + g.ld32(group + 0x2Cu) * 4u) : 0u;
        setReg(ctx, 5, sp);
        if (entry == 0)
        {
            if (variant == 0)
                variant = sound64;
        }
        else
        {
            setReg(ctx, 4, entry);
            setReg(ctx, 6, 1);
            fn(0x2DDC80u);
            variant = sp;
            g.st32(sp, g.ld32(sound));
            g.st32(sp + 0x10u, g.ld32(sound + 0x10u));
            g.st32(sp + 0x14u, g.ld32(sound + 0x14u));
        }
    }
    const uint32_t var = static_cast<uint32_t>(variant);
    setReg64(ctx, 4, sound64);
    setReg64(ctx, 5, variant);
    if (fn(0x2DDAC0u) != 0)
    {
        g.st32(var + 0x10u, g.ld32(sound + 0x10u));
        g.st32(var + 0x14u, g.ld32(sound + 0x14u));
    }
    setReg64(ctx, 4, sound64);
    setReg(ctx, 5, 0);
    setReg64(ctx, 6, variant);
    g.st32(var + 8u, static_cast<uint32_t>(fn(0x2E7DD0u)));
    // the voice
    uint64_t voice64r = voice64;
    if (voice64 != 0)
        g.st32(static_cast<uint32_t>(voice64) + 0x54u, 4);
    else
    {
        uint32_t pool;
        if (g.ld32(group + 0x34u) == 0)
            pool = 0x708068u;
        else
        {
            if (g.ld32(group + 0x3Cu) == 0)
            {
                setReg(ctx, 4, g.ld32(group + 0x34u) + 0x5Cu);
                setReg(ctx, 5, 8);
                setReg(ctx, 6, 1);
                setReg(ctx, 7, 1);
                setReg(ctx, 8, 0);
                setReg(ctx, 9, 0x30806u);
                const uint64_t made = fn(0x2E09C0u);
                g.st32(group + 0x3Cu, static_cast<uint32_t>(made));
                if (made == 0)
                    return finish(0);
            }
            pool = g.ld32(group + 0x3Cu);
        }
        setReg(ctx, 4, pool);
        setReg(ctx, 5, 0x30806u);
        voice64r = fn(0x2E0600u);
        if (voice64r == 0)
            return finish(0);
        g.st32(static_cast<uint32_t>(voice64r) + 0x54u, 1);
    }
    const uint32_t voice = static_cast<uint32_t>(voice64r);
    setReg64(ctx, 4, voice64r);
    fn(0x2DF6C8u);
    g.st32(voice + 0xCu, group);
    g.st32(voice + 0x4Cu, 0);
    g.st32(voice + 0x48u, 0);
    g.st32(voice + 0x58u, static_cast<uint32_t>(id64));
    for (uint32_t off : {0x10u, 0x14u, 0x18u})
        g.st32(voice + off, 0);
    for (uint32_t off : {0x1Cu, 0x1Du, 0x28u, 0x29u})
        g.st8(voice + off, 0);
    g.st32(voice + 0x20u, 0);
    g.st32(voice + 0x24u, 0);
    // a description copied in (loads first, as the game's ldl / ldr), its data duplicated
    const auto copyDesc = [&](uint32_t to, uint32_t from, uint32_t dataAt) {
        uint8_t bytes[0x1C];
        for (uint32_t k = 0; k < 0x1Cu; ++k)
            bytes[k] = static_cast<uint8_t>(g.ld8(from + k));
        for (uint32_t k = 0; k < 0x1Cu; ++k)
            g.st8(to + k, bytes[k]);
        if (g.ld32(from + 0x10u) != 0 && g.ld32(from + 0x14u) != 0)
        {
            setReg(ctx, 4, g.ld32(from + 0x14u));
            setReg(ctx, 5, 0x30806u);
            const uint64_t data = fn(0x2DC1D8u);
            g.st32(voice + dataAt, static_cast<uint32_t>(data));
            if (data == 0)
                return false;
            setReg64(ctx, 4, data);
            setReg(ctx, 5, g.ld32(from + 0x10u));
            setReg(ctx, 6, g.ld32(from + 0x14u));
            fn(0x1D7F70u); // memcpy
        }
        return true;
    };
    if (!copyDesc(voice + 0x10u, sound, 0x20u))
        return finish(0);
    g.st32(voice + 0x2Cu, 0);
    for (uint32_t off : {0x30u, 0x34u})
        g.st32(voice + off, 0);
    for (uint32_t off : {0x38u, 0x39u, 0x44u, 0x45u})
        g.st8(voice + off, 0);
    g.st32(voice + 0x3Cu, 0);
    g.st32(voice + 0x40u, 0);
    if (variant != 0 && !copyDesc(voice + 0x2Cu, var, 0x3Cu))
        return finish(0);
    const uint32_t flags = static_cast<uint32_t>(flags64);
    if (g.ld8(voice + 0x39u) == 1u)
        g.st32(voice + 0x54u, g.ld32(voice + 0x54u) | ((flags & 1u) ? 2u : (flags & 2u)));
    g.st32(voice + 0x54u, g.ld32(voice + 0x54u) | (flags & 8u));
    if (g.ld32(g.ld32(voice + 0xCu) + 0x34u) != 0)
        g.st32(voice + 0x50u, voice + 0x5Cu);
    const uint32_t hook = g.ld32(g.ld32(voice + 0xCu) + 0xCu);
    setReg(ctx, 4, g.ld32(voice + 0xCu));
    setReg64(ctx, 5, id64);
    if (hook != 0)
    {
        setReg64(ctx, 4, voice64r);
        if (fn(hook) == 0)
        {
            setReg64(ctx, 4, voice64r);
            fn(0x2DF2B8u);
            return finish(0);
        }
    }
    const uint64_t list = fn(0x2DD2F0u);
    setReg64(ctx, 4, list);
    setReg64(ctx, 5, voice64r);
    fn(0x2DD280u);
    finish(voice64r);
}
