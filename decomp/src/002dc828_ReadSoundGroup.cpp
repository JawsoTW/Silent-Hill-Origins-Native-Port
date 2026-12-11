// 0x2DC828 ReadSoundGroup(group, stream, id, groupArg, voiceArg, flags): reads a sound group from a sound file
// stream: a 0x80A header (ReadSoundHeader 0x2E1798 into the frame; bit 4 of flags = byte-swapped file), then the
// group record, read into a new group (CallAllocHook 0x2DC1D8(size, 0x30808), StreamRead24D518 0x24D518, made by
// 0x2DD358, bit 3 of its +0x1B byte = swapped, which also sets bit 4 of the flags) or skipped when a group is given
// (StreamSkip 0x24D880). Then a 0x80C header with a voice count follows (made the current group gp-0x741C for the
// while; the old one in the frame +0x30), and each voice is read by ReadVoiceChunk 0x2DE7F0(stream, groupArg, id,
// voiceArg, flags) after its 0x802 header (FindSoundHeader 0x2E1850), into the shared read buffer gp-0x7430 (a 0x10000
// block of its own, AllocAligned64 0x2DC258, when there is none; freed at the end). A failed read removes the
// group's voices (0x2E0D08 / 0x2DF138) and, for a group it made, takes it down again: out of its list (+0x1C / +0x20),
// each voice destroyed unless a sound at gp-0x6FE0 holds it (0x2DD1B0), the list freed (0x2E0DC0), gp-0x741C
// moved on (gp-0x7420) when it was this group, and the group freed (0x2DD418). Returns the group, or 0.
// The game leaves gp-0x741C as this group on some failed paths (a given group, or before the count was read).
// 0xE0-byte frame: the header +0..+0xB, count +0x20, id +0x24, groupArg +0x28, voiceArg +0x2C, old current group
// +0x30, ra +0x40, fp +0x50, s7..s0 +0x60..+0xD0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DC828, ReadSoundGroup, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint64_t group64 = reg64(ctx, 4);
    const uint64_t stream64 = reg64(ctx, 5);
    uint64_t flags64 = reg64(ctx, 9);
    Frame f(ctx, 0xE0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x40u, ra);
    g.st32(sp + 0x24u, reg(ctx, 6));
    g.st32(sp + 0x28u, reg(ctx, 7));
    g.st32(sp + 0x2Cu, reg(ctx, 8));
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto fn1 = [&](uint32_t target, uint64_t a0) { setReg64(ctx, 4, a0); return fn(target); };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t current = gp - 0x741Cu, sounds = gp - 0x6FE0u;
    uint32_t swap = (static_cast<uint32_t>(flags64) >> 4) & 1u; // s2
    bool made = false;                                            // fp
    const auto readHeader = [&]() {
        setReg64(ctx, 4, stream64);
        setReg(ctx, 5, sp);
        setReg(ctx, 6, swap);
        return fn(0x2E1798u) != 0;
    };
    // takes a group this call made down again
    const auto takeDown = [&]() {
        const uint32_t group = static_cast<uint32_t>(group64);
        const uint32_t list = group + 0xCu;
        g.st32(g.ld32(group + 0x20u), g.ld32(group + 0x1Cu));
        g.st32(g.ld32(group + 0x1Cu) + 4u, g.ld32(group + 0x20u));
        for (uint32_t node = g.ld32(group + 0x10u); node != list; node = g.ld32(node + 4u))
        {
            const uint32_t voice = g.ld32(node + 8u);
            uint32_t sound = g.ld32(sounds);
            bool held = false;
            if (sound == sounds)
                fn1(0x2DF138u, voice); // (and again below: the game destroys it twice then)
            for (; sound != sounds; sound = g.ld32(sound))
            {
                setReg(ctx, 4, sound - 0x1Cu);
                setReg(ctx, 5, voice);
                if (fn(0x2DD1B0u) != 0)
                {
                    held = true;
                    break;
                }
            }
            if (!held)
                fn1(0x2DF138u, voice);
        }
        setReg(ctx, 4, list);
        fn(0x2E0DC0u);
        if (static_cast<uint32_t>(group64) == g.ld32(current))
            g.st32(current, g.ld32(gp - 0x7420u));
        fn1(0x2DD418u, group64);
    };

    if (!readHeader() || g.ld32(sp) != 0x80Au || g.ld32(sp + 8u) == 0)
        return finish(0);
    if (group64 != 0)
    {
        setReg64(ctx, 4, stream64);
        setReg(ctx, 5, g.ld32(sp + 4u));
        if (fn(0x24D880u) == 0)
            return finish(0);
    }
    else
    {
        setReg(ctx, 4, g.ld32(sp + 4u));
        setReg(ctx, 5, 0x30808u);
        group64 = fn(0x2DC1D8u);
        if (group64 == 0)
            return finish(0);
        setReg64(ctx, 4, stream64);
        setReg64(ctx, 5, group64);
        setReg(ctx, 6, g.ld32(sp + 4u));
        if (sext(g.ld32(sp + 4u)) != fn(0x24D518u))
        {
            fn1(0x2DC200u, group64);
            return finish(0);
        }
        swap = (g.ld8(static_cast<uint32_t>(group64) + 0x1Bu) >> 3) & 1u;
        if (swap)
            flags64 |= 0x10u;
        setReg64(ctx, 4, group64);
        setReg(ctx, 5, swap);
        made = true;
        if (fn(0x2DD358u) == 0)
        {
            fn1(0x2DC200u, group64);
            return finish(0);
        }
    }
    // the voices
    if (!readHeader() || g.ld32(sp) != 0x80Cu || g.ld32(sp + 8u) == 0)
    {
        if (made)
            takeDown();
        return finish(0);
    }
    g.st32(sp + 0x30u, g.ld32(current));
    g.st32(current, static_cast<uint32_t>(group64));
    const auto failRestoring = [&]() {
        if (made)
        {
            takeDown();
            g.st32(current, g.ld32(sp + 0x30u));
        }
        return finish(0);
    };
    setReg64(ctx, 4, stream64);
    setReg(ctx, 5, sp + 0x20u);
    setReg(ctx, 6, 4);
    if (fn(0x24D518u) != 4u)
        return failRestoring();
    setReg(ctx, 4, sp + 0x20u);
    if (swap)
    {
        setReg(ctx, 5, 4);
        fn(0x2E0F68u);
    }
    uint64_t buffer = 0; // s7, a block of its own
    if (g.ld32(gp - 0x7430u) == 0)
    {
        setReg(ctx, 4, 0x10000u);
        setReg(ctx, 5, 0x30808u);
        buffer = fn(0x2DC258u);
        if (buffer == 0)
            return failRestoring();
        g.st32(gp - 0x7430u, static_cast<uint32_t>(buffer));
        g.st32(gp - 0x742Cu, 0x10000u);
    }
    bool failed = false; // s1
    for (uint32_t i = 0; i < g.ld32(sp + 0x20u); ++i)
    {
        setReg64(ctx, 4, stream64);
        setReg(ctx, 5, 0x802u);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, 0);
        setReg(ctx, 8, swap);
        if (fn(0x2E1850u) == 0)
            failed = true;
        setReg64(ctx, 4, stream64);
        setReg(ctx, 5, g.ld32(sp + 0x28u));
        setReg(ctx, 6, g.ld32(sp + 0x24u));
        setReg(ctx, 7, g.ld32(sp + 0x2Cu));
        setReg64(ctx, 8, flags64);
        if (fn(0x2DE7F0u) == 0)
            failed = true;
        if (failed)
        {
            const uint32_t group = static_cast<uint32_t>(group64), list = group + 0xCu;
            for (uint32_t node = g.ld32(group + 0x10u); node != list; node = g.ld32(group + 0x10u))
            {
                const uint32_t voice = g.ld32(node + 8u);
                setReg(ctx, 4, list);
                setReg(ctx, 5, voice);
                fn(0x2E0D08u);
                fn1(0x2DF138u, voice);
            }
            if (made)
            {
                takeDown();
                g.st32(current, g.ld32(sp + 0x30u));
            }
            if (buffer != 0)
            {
                g.st32(gp - 0x7430u, 0);
                g.st32(gp - 0x742Cu, 0);
                fn1(0x2DC298u, buffer);
            }
            return finish(0);
        }
    }
    if (buffer != 0)
    {
        g.st32(gp - 0x7430u, 0);
        g.st32(gp - 0x742Cu, 0);
        fn1(0x2DC298u, buffer);
    }
    g.st32(current, g.ld32(sp + 0x30u));
    finish(group64);
}
