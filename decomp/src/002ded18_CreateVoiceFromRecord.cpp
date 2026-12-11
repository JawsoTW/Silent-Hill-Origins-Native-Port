// 0x2DED18 CreateVoiceFromRecord(record, group, id, voiceArg, flags): makes a voice from a voice record read out of a
// sound file. The record is a word of parts (byte-swapped by SwapWords 0x2E0F68 when bit 4 of flags says the file is),
// then two sound descriptions (StreamSoundDesc 0x2DD5A8 into the frame, each as long as SoundDescSize 0x2DDDF8 says),
// then a word for the voice's +0x58 flag (taken from bit 1 of flags instead when bit 0 is set; stored before the
// swap), and then the parts the first word names:
//   1: a 0x10-byte key (FixKey 0x2DF6E0), kept unless bit 3 of flags;
//   2: a name (strlen at 0x7310BC, padded to gp-0x6FE8), kept unless bit 2 of flags;
//   4: a 0x10-byte group key, used to find the group when none is given (FindGroup 0x2DE080, or the default group
//      0x6AFFA8 when the found one's key is not 0x6AF5C8 and it cannot take the sound: 0x2DE140 / 0x2DDC80); with
//      an id instead, the group is looked up by id (ForEachGroup 0x2E4018 with 0x2DE358);
//   8: a 0x10-byte bank key (0x2E3E90), used with the group's +0x30 to find the id when none is given (0x2DA8A0
//      with 0x2DA908).
// The voice-arg record (or the second description) takes the first description's +0 when its own is 0 or bit 5 of
// flags is set. The voice gets a block (CallAllocHook 0x2DC1D8(type size + key + name, 0x30806)) holding the key
// and name, is made by CreateVoice 0x2DE468 and is then started (0x2DF588 / 0x2DF538, its +0x54 bit 2 cleared).
// Returns the voice, or 0.
// 0x100-byte frame: the descriptions +0 / +0x20, a lookup record +0x40, the parts word +0x50, bank +0x54, flag
// +0x58, ra +0x60, fp +0x70, s7..s0 +0x80..+0xF0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DED18, CreateVoiceFromRecord, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t record = reg(ctx, 4);
    uint64_t group = reg64(ctx, 5), id = reg64(ctx, 6), voiceArg = reg64(ctx, 7);
    const uint32_t flags = reg(ctx, 8);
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
    const auto fixKey = [&](uint32_t key, uint32_t swap) {
        setReg(ctx, 4, key);
        setReg(ctx, 5, key);
        setReg(ctx, 6, swap);
        fn(0x2DF6E0u);
    };

    uint32_t at = record + 4u; // s1
    const uint32_t swap = (flags >> 4) & 1u; // s2
    uint32_t key = 0;  // fp
    uint32_t name = 0; // s6
    g.st32(sp + 0x50u, g.ld32(record));
    g.st32(sp + 0x54u, 0);
    if (swap)
    {
        setReg(ctx, 4, sp + 0x50u);
        setReg(ctx, 5, 4);
        fn(0x2E0F68u);
    }
    // the two descriptions
    for (const uint32_t desc : {sp, sp + 0x20u})
    {
        setReg(ctx, 4, desc);
        setReg(ctx, 5, at);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, swap);
        fn(0x2DD5A8u);
        setReg(ctx, 4, desc);
        at += static_cast<uint32_t>(fn(0x2DDDF8u));
    }
    if (flags & 1u)
        g.st32(sp + 0x58u, (flags >> 1) & 1u);
    else
    {
        g.st32(sp + 0x58u, g.ld32(at)); // as read, before the swap
        if (swap)
        {
            setReg(ctx, 4, at);
            setReg(ctx, 5, 4);
            fn(0x2E0F68u);
        }
    }
    at += 4u;
    // the parts
    if (g.ld32(sp + 0x50u) & 1u)
    {
        if ((flags & 8u) == 0)
        {
            key = at;
            fixKey(key, swap);
        }
        at += 0x10u;
    }
    if (g.ld32(sp + 0x50u) & 2u)
    {
        name = (flags & 4u) ? 0u : at;
        setReg(ctx, 4, at);
        const uint32_t length = static_cast<uint32_t>(fn(g.ld32(0x7310BCu)));
        const uint32_t align = g.ld32(reg(ctx, 28) - 0x6FE8u);
        at += (length + align) & (0u - align);
    }
    if (g.ld32(sp + 0x50u) & 4u)
    {
        if (group == 0)
        {
            if (id != 0)
            {
                g.st32(sp + 0x40u, static_cast<uint32_t>(id));
                g.st32(sp + 0x44u, 0);
                setReg(ctx, 4, 0);
                setReg(ctx, 5, 0);
                setReg(ctx, 6, 0x2DE358u);
                setReg(ctx, 7, sp + 0x40u);
                setReg(ctx, 8, 1);
                fn(0x2E4018u);
                group = sext(g.ld32(sp + 0x44u));
                if (group == 0)
                    return finish(0);
            }
            else
            {
                fixKey(at, swap);
                setReg(ctx, 4, at);
                group = fn(0x2DE080u);
                if (group == 0)
                    return finish(0);
                setReg(ctx, 4, g.ld32(static_cast<uint32_t>(group)));
                setReg(ctx, 5, 0x6AF5C8u);
                if (fn(0x2DF450u) == 0)
                {
                    setReg(ctx, 4, 0x6AFFA8u);
                    group = fn(0x2DE080u);
                    setReg64(ctx, 4, group);
                    setReg(ctx, 5, sp + 0x20u);
                    if (fn(0x2DE140u) == 0)
                    {
                        const uint32_t table = g.ld32(static_cast<uint32_t>(group) + 0x28u);
                        setReg(ctx, 4, table != 0 ? g.ld32(table + g.ld32(static_cast<uint32_t>(group) + 0x2Cu) * 4u) : 0u);
                        setReg(ctx, 5, sp + 0x20u);
                        setReg(ctx, 6, 0);
                        fn(0x2DDC80u);
                    }
                }
            }
        }
        at += 0x10u;
    }
    if (voiceArg == 0)
        voiceArg = sp + 0x20u;
    if (g.ld32(static_cast<uint32_t>(voiceArg)) == 0 || (flags & 0x20u) != 0)
        g.st32(static_cast<uint32_t>(voiceArg), g.ld32(sp + 0x20u));
    if (id == 0)
    {
        if (g.ld32(sp + 0x50u) & 8u)
        {
            if (group != 0)
                g.st32(sp + 0x54u, g.ld32(static_cast<uint32_t>(group) + 0x30u));
            else
            {
                fixKey(at, swap);
                setReg(ctx, 4, 0);
                setReg(ctx, 5, at);
                setReg(ctx, 6, 0);
                const uint64_t bank = fn(0x2E3E90u);
                g.st32(sp + 0x54u, static_cast<uint32_t>(bank));
                if (bank == 0)
                    return finish(0);
            }
        }
        g.st32(sp + 0x40u, 0);
        g.st32(sp + 0x44u, g.ld32(sp + 0x54u));
        setReg(ctx, 4, 0x2DA908u);
        setReg(ctx, 5, sp + 0x40u);
        setReg(ctx, 6, g.ld32(sp + 0x54u));
        fn(0x2DA8A0u);
        id = sext(g.ld32(sp + 0x40u));
    }
    // the voice's block: the type's size, then the key, then the name
    const uint32_t typeSize = g.ld32(static_cast<uint32_t>(group) + 0x34u);
    uint32_t keyAt = typeSize + 0x5Cu; // s2
    uint32_t size = key != 0 ? typeSize + 0x6Cu : typeSize + 0x5Cu; // s1
    if (name != 0)
    {
        setReg(ctx, 4, name);
        size = size + 1u + static_cast<uint32_t>(fn(g.ld32(0x7310BCu)));
    }
    setReg(ctx, 4, size);
    setReg(ctx, 5, 0x30806u);
    const uint64_t block = fn(0x2DC1D8u);
    if (block == 0)
        return finish(0);
    if (key != 0)
    {
        const uint32_t to = static_cast<uint32_t>(block) + keyAt;
        uint8_t bytes[0x10];
        for (uint32_t k = 0; k < 0x10u; ++k)
            bytes[k] = static_cast<uint8_t>(g.ld8(key + k));
        for (uint32_t k = 0; k < 0x10u; ++k)
            g.st8(to + k, bytes[k]);
        keyAt = typeSize + 0x6Cu;
        key = to;
    }
    if (name != 0)
    {
        const uint32_t to = static_cast<uint32_t>(block) + keyAt;
        setReg(ctx, 4, to);
        setReg(ctx, 5, name);
        setReg(ctx, 6, to);
        fn(g.ld32(0x731094u)); // strcpy
        name = to;
    }
    setReg64(ctx, 4, group);
    setReg64(ctx, 5, id);
    setReg(ctx, 6, sp);
    setReg64(ctx, 7, voiceArg);
    setReg(ctx, 8, g.ld32(sp + 0x58u));
    setReg64(ctx, 9, block);
    const uint64_t voice64 = fn(0x2DE468u);
    if (voice64 == 0 || size == 0)
        return finish(0);
    const uint32_t voice = static_cast<uint32_t>(voice64);
    g.st32(voice + 0x54u, g.ld32(voice + 0x54u) & ~4u);
    setReg64(ctx, 4, voice64);
    setReg(ctx, 5, key);
    if (fn(0x2DF588u) == 0)
        return finish(0);
    setReg64(ctx, 4, voice64);
    setReg(ctx, 5, name);
    finish(fn(0x2DF538u) != 0 ? voice64 : 0);
}
