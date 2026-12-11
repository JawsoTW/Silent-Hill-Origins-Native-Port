// 0x2DE7F0 ReadVoiceChunk(stream, group, id, voiceArg, flags): reads a voice from a sound file stream. A 0x803
// header (ReadSoundHeader 0x2E1798 into the frame; bit 4 of flags = byte-swapped file) gives its description,
// read (StreamRead24D518 0x24D518) into the shared buffer gp-0x7430 or a block of its own (CallAllocHook
// 0x2DC1D8(size, 0x30806), freed after) and made into a voice by 0x2DED18(desc, group, id, voiceArg, flags). Then
// a 0x804 header with data must follow, else the voice is destroyed again (its type's +0x10 hook, ReleaseHandle
// 0x2DDDA0 of +0x10 / +0x2C, 0x2DD300, 0x2DF5D8, and back to its pool or freed, unless it was given: +0x54 bit 2).
// The data is read in pieces (all at once into its own AllocAligned64 0x2DC258 block when the two keys at
// +0x14 / +0x30 differ and one of them is 0x6AF0F0 or 0x6AF120, or when there is no shared buffer; else at most
// gp-0x742C bytes at a time into the shared buffer), byte-swapped (SwapByteOrder 0x2E0FB0, by the sample size
// +0x1C / 8 when above 8), and each piece goes to the type's +0x14 handler(voice, offset, data, size): directly when
// SameRecord2DDAC0 0x2DDAC0 says the two descriptions match, else converted first (a copy of the description with the
// piece's size, 0x2E7DA0 / 0x2E7DD0 for the offset and the converted size, AllocAligned64, 0x2E4AE8), waiting on
// 0x2DF1F8 and freeing the block (FreeAligned 0x2DC298). After each piece the type's +0x1C hook runs until it stops
// returning 1. Returns the voice, or 0.
// 0x100-byte frame: the header +0..+0xB, a description +0x20..+0x3B, the stream +0x40, owned buffer +0x44, swap
// +0x48, offset +0x4C, total +0x50, ra +0x60, fp +0x70, s7..s0 +0x80..+0xF0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DE7F0, ReadVoiceChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream64 = reg64(ctx, 4), group64 = reg64(ctx, 5), id64 = reg64(ctx, 6), arg64 = reg64(ctx, 7);
    const uint64_t flags64 = reg64(ctx, 8);
    Frame f(ctx, 0x100);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0xF0, 0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x60u, ra);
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
    const uint32_t swap = (static_cast<uint32_t>(flags64) >> 4) & 1u;
    g.st32(sp + 0x40u, static_cast<uint32_t>(stream64));
    g.st32(sp + 0x48u, swap);
    uint32_t buffer = g.ld32(gp - 0x7430u); // s7
    g.st32(sp + 0x44u, 0);
    // the description
    setReg(ctx, 5, sp);
    setReg(ctx, 6, swap);
    if (fn(0x2E1798u) == 0)
        return finish(0);
    if (g.ld32(sp) != 0x803u || g.ld32(sp + 8u) == 0)
        return finish(0);
    uint64_t desc = g.ld32(gp - 0x7430u); // s0
    if (desc == 0)
    {
        setReg(ctx, 4, g.ld32(sp + 4u));
        setReg(ctx, 5, 0x30806u);
        desc = fn(0x2DC1D8u);
        if (desc == 0)
            return finish(0);
    }
    setReg(ctx, 4, g.ld32(sp + 0x40u));
    setReg64(ctx, 5, desc);
    setReg(ctx, 6, g.ld32(sp + 4u));
    if (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(sp + 4u)))) != fn(0x24D518u))
        return finish(0);
    setReg64(ctx, 4, desc);
    setReg64(ctx, 5, group64);
    setReg64(ctx, 6, id64);
    setReg64(ctx, 7, arg64);
    setReg64(ctx, 8, flags64);
    const uint64_t voice64 = fn(0x2DED18u);
    if (g.ld32(gp - 0x7430u) == 0)
        fn1(0x2DC200u, desc);
    if (voice64 == 0)
        return finish(0);
    const uint32_t voice = static_cast<uint32_t>(voice64);
    // the data header
    const auto destroy = [&]() {
        if (const uint32_t hook = g.ld32(g.ld32(voice + 0xCu) + 0x10u); hook != 0)
            fn1(hook, voice64);
        fn1(0x2DDDA0u, voice + 0x10u);
        fn1(0x2DDDA0u, voice + 0x2Cu);
        fn1(0x2DD300u, voice64);
        fn1(0x2DF5D8u, voice64);
        const uint32_t kind = g.ld32(voice + 0x54u);
        if (kind & 1u)
        {
            const uint32_t pool = g.ld32(g.ld32(voice + 0xCu) + 0x3Cu);
            setReg(ctx, 4, pool != 0 ? pool : 0x708068u);
            setReg64(ctx, 5, voice64);
            fn(0x2E07A8u);
        }
        else if ((kind & 4u) == 0)
            fn1(0x2DC200u, voice64);
        return finish(0);
    };
    setReg(ctx, 4, g.ld32(sp + 0x40u));
    setReg(ctx, 5, sp);
    setReg(ctx, 6, g.ld32(sp + 0x48u));
    if (fn(0x2E1798u) == 0 || g.ld32(sp) != 0x804u || g.ld32(sp + 8u) == 0)
        return destroy();
    // a buffer of its own for converted data with a special key, or without a shared one
    const auto differ = [&](uint32_t a, uint32_t b) { setReg(ctx, 4, a); setReg(ctx, 5, b); return fn(0x2DF450u) != 0; };
    bool special = false; // s4
    const bool keysDiffer = differ(g.ld32(voice + 0x14u), g.ld32(voice + 0x30u)); // s3
    if (!differ(g.ld32(voice + 0x14u), 0x6AF0F0u) || !differ(g.ld32(voice + 0x14u), 0x6AF120u) ||
        !differ(g.ld32(voice + 0x30u), 0x6AF0F0u) || !differ(g.ld32(voice + 0x30u), 0x6AF120u))
        special = true;
    if ((keysDiffer && special) || buffer == 0)
    {
        g.st32(sp + 0x44u, 1);
        setReg(ctx, 4, g.ld32(sp + 4u));
        setReg(ctx, 5, 0x30806u);
        buffer = static_cast<uint32_t>(fn(0x2DC258u));
    }
    g.st32(sp + 0x4Cu, 0);
    g.st32(sp + 0x50u, g.ld32(sp + 4u));
    // the pieces
    for (;;)
    {
        const uint32_t owns = g.ld32(sp + 0x44u);
        setReg(ctx, 8, owns); // t0 as the game leaves it, also when the loop ends
        if (!(g.ld32(sp + 0x4Cu) < g.ld32(sp + 0x50u)))
            break;
        uint32_t size = g.ld32(sp + 4u); // s3
        if (owns == 0)
        {
            const uint32_t total = g.ld32(sp + 0x50u), done = g.ld32(sp + 0x4Cu);
            setReg(ctx, 9, total);
            size = g.ld32(gp - 0x742Cu);
            if (total < done + size)
                size = total - done;
        }
        setReg(ctx, 4, g.ld32(sp + 0x40u));
        setReg(ctx, 5, buffer);
        setReg(ctx, 6, size);
        const uint64_t got = fn(0x24D518u);
        setReg(ctx, 8, g.ld32(sp + 0x48u));
        if (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(size))) != got)
            break;
        if (g.ld32(sp + 0x48u) != 0)
        {
            const uint32_t bits = g.ld8(voice + 0x1Cu);
            setReg(ctx, 6, bits);
            if (bits >= 9u)
            {
                setReg(ctx, 4, buffer);
                setReg(ctx, 5, size);
                setReg(ctx, 6, bits >> 3);
                fn(0x2E0FB0u);
            }
        }
        const uint32_t handler = g.ld32(g.ld32(voice + 0xCu) + 0x14u); // fp
        uint64_t result = 0;
        if (handler != 0)
        {
            const uint32_t other = voice + 0x2Cu; // s1
            setReg(ctx, 4, voice + 0x10u);
            setReg(ctx, 5, other);
            const bool same = fn(0x2DDAC0u) != 0;
            uint64_t offset = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(sp + 0x4Cu)))); // s6
            uint64_t data = buffer, length = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(size)));
            uint64_t block = 0; // s4
            bool go = true;
            if (!same)
            {
                // a copy of the description (loads first, as the game's ldl / ldr) with this piece's size
                uint8_t bytes[0x1C];
                for (uint32_t k = 0; k < 0x1Cu; ++k)
                    bytes[k] = static_cast<uint8_t>(g.ld8(voice + 0x10u + k));
                uint64_t first = 0;
                for (uint32_t k = 0; k < 8; ++k)
                    first |= static_cast<uint64_t>(bytes[k]) << (8 * k);
                for (uint32_t k = 0; k < 0x1Cu; ++k)
                    g.st8(sp + 0x20u + k, bytes[k]);
                setReg(ctx, 4, sp + 0x20u);
                setReg(ctx, 5, buffer);
                setReg(ctx, 6, g.ld32(sp + 0x4Cu));
                setReg(ctx, 7, other);
                setReg(ctx, 8, g.ld32(voice + 0x28u));
                setReg64(ctx, 9, first);
                const uint64_t converted = fn(0x2E7DA0u);
                g.st32(sp + 0x28u, size);
                setReg(ctx, 4, sp + 0x20u);
                setReg(ctx, 5, buffer);
                setReg(ctx, 6, other);
                offset = converted;
                length = fn(0x2E7DD0u);
                setReg64(ctx, 4, length);
                setReg(ctx, 5, 0x30806u);
                block = fn(0x2DC258u);
                setReg(ctx, 7, other);
                go = false;
                if (block != 0)
                {
                    setReg(ctx, 4, sp + 0x20u);
                    setReg(ctx, 5, buffer);
                    setReg(ctx, 6, 0);
                    setReg(ctx, 7, other);
                    setReg64(ctx, 8, block);
                    data = block;
                    if (fn(0x2E4AE8u) != 0)
                        go = true;
                    else
                        fn1(0x2DC298u, block);
                }
            }
            if (go)
            {
                setReg64(ctx, 4, voice64);
                setReg64(ctx, 5, offset);
                setReg64(ctx, 6, data);
                setReg64(ctx, 7, length);
                result = fn(handler);
                if (block != 0)
                {
                    while (fn1(0x2DF1F8u, result) != 0)
                        ;
                    fn1(0x2DC298u, block);
                }
            }
        }
        setReg(ctx, 9, g.ld32(sp + 0x4Cu)); // t1 as the game leaves it
        if (result == 0)
            break;
        const uint32_t next = g.ld32(sp + 0x4Cu) + size;
        for (;;)
        {
            const uint32_t hook = g.ld32(g.ld32(voice + 0xCu) + 0x1Cu);
            if ((hook != 0 ? fn(hook) : 0u) != 1u)
                break;
        }
        g.st32(sp + 0x4Cu, next);
    }
    if (g.ld32(sp + 0x44u) != 0)
        fn1(0x2DC298u, buffer);
    finish(voice64);
}
