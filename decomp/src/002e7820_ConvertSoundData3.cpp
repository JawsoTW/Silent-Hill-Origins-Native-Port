// 0x2E7820 ConvertSoundData3(from, data, start, to, out, sizeOut): the third sound converter, like 0x2E7150 but
// for blocks of 64 samples in 36 bytes. The formats: +4 the name, +8 the data size, +0xD the channel count.
// sizeOut (or a word in the frame when it is 0) gets where the converted part starts.
// - from is named 0x6AF100 and to 0x6AF130 or 0x6AF190 (0x2DF450 = 0): start = ((start / 2 + 63) / 64) * 36,
//   perChannel = ((size / channels / 2 + 63) / 64) * 36, and the result is perChannel * channels - start.
//   With an out buffer each channel (split out of the interleaved samples into a 0x2DC230(1, size, 0x10806)
//   buffer first when to has 2+ channels; 0 when that fails) is cleared (0x3124F4) and encoded by
//   0x2E83A8(samples + start, length - start, block, 1, 0, perChannel - start); with 2+ channels the
//   blocks are interleaved back in pieces of 0x2DD478(to) bytes (0x1D7F70 each), copied to out and the buffer
//   freed (0x2DC200).
// - otherwise, for 1 channel: start = start / 36 * 128 and the size size / 36 * 128; for 2: / 72 * 256;
//   for any other count both stay as they were (the size 0). The result is size - start, and with an out
//   buffer out + start is cleared for that length and 0x2E8418(from, data + start, out + start) decodes it.
// 0xC0-byte frame: +4 data, +8 start, +0xC out, +0x10 sizeOut, +0x14 the result, ra +0x20, fp +0x30,
// s7..s0 +0x40..+0xB0 (the size word at +0 when sizeOut is 0).
// PS2RECOMP-QUIRK: divu by 0 (a from with 0 channels) leaves lo all ones and the game's break 7 does not stop
// it, so perChannel is worked out from 0xFFFFFFFF; on the real EE the break traps (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E7820, ConvertSoundData3, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t from = reg(ctx, 4);
    const uint32_t to = reg(ctx, 7);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    const uint32_t sizeOutArg = reg(ctx, 9);
    const uint32_t sizeOut = sizeOutArg != 0 ? sizeOutArg : sp;
    setReg(ctx, 9, sizeOut);
    g.st32(sp + 4u, reg(ctx, 5));
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const uint32_t slotOf[9] = {0xB0u, 0xA0u, 0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x20u, reg64(ctx, 31));
    setReg(ctx, 20, from);
    setReg(ctx, 30, to);
    g.st32(sp + 8u, reg(ctx, 6));
    g.st32(sp + 0xCu, reg(ctx, 8));
    g.st32(sp + 0x10u, sizeOut);
    g.st32(sp + 0x14u, 0);

    setReg(ctx, 4, g.ld32(from + 4u));
    setReg(ctx, 5, 0x6AF100u);
    call(rdram, ctx, runtime, 0x2DF450u);
    bool encode = reg64(ctx, 2) == 0;
    if (encode)
    {
        setReg(ctx, 4, g.ld32(to + 4u));
        setReg(ctx, 5, 0x6AF130u);
        call(rdram, ctx, runtime, 0x2DF450u);
        if (reg64(ctx, 2) != 0)
        {
            setReg(ctx, 4, g.ld32(to + 4u));
            setReg(ctx, 5, 0x6AF190u);
            call(rdram, ctx, runtime, 0x2DF450u);
            encode = reg64(ctx, 2) == 0;
        }
    }

    uint32_t result;
    if (!encode)
    {
        const uint32_t channels = g.ld8(from + 0xDu);
        if (channels == 1u || channels == 2u)
        {
            const uint32_t group = channels == 1u ? 36u : 72u, shift = channels == 1u ? 7u : 8u;
            g.st32(g.ld32(sp + 0x10u), g.ld32(sp + 8u) / group << shift);
            g.st32(sp + 0x14u, g.ld32(from + 8u) / group << shift);
        }
        const uint32_t startOut = g.ld32(g.ld32(sp + 0x10u));
        result = g.ld32(sp + 0x14u) - startOut;
        g.st32(sp + 0x14u, result);
        const uint32_t out = g.ld32(sp + 0xCu);
        if (out != 0)
        {
            g.st32(sp + 0xCu, out + startOut);
            setReg(ctx, 4, g.ld32(sp + 0xCu));
            setReg(ctx, 5, 0);
            setReg(ctx, 6, g.ld32(sp + 0x14u));
            call(rdram, ctx, runtime, 0x3124F4u);
            const uint32_t at = g.ld32(sp + 4u) + g.ld32(sp + 8u);
            g.st32(sp + 4u, at);
            setReg(ctx, 4, from);
            setReg(ctx, 5, at);
            setReg(ctx, 6, g.ld32(sp + 0xCu));
            call(rdram, ctx, runtime, 0x2E8418u);
            result = g.ld32(sp + 0x14u);
        }
    }
    else
    {
        const uint32_t start = g.ld32(sp + 8u);
        const uint32_t channels = g.ld8(from + 0xDu);
        const uint32_t size = g.ld32(from + 8u);
        uint32_t perChannelIn = channels != 0 ? size / channels : 0xFFFFFFFFu;
        setReg(ctx, 18, perChannelIn);
        const uint32_t startOut = (((start >> 1) + 0x3Fu) >> 6) * 36u;
        g.st32(g.ld32(sp + 0x10u), startOut);
        const uint32_t channels2 = g.ld8(from + 0xDu);
        setReg(ctx, 8, channels2); // t0 keeps the channel count into the calls
        const uint32_t perChannel = (((perChannelIn >> 1) + 0x3Fu) >> 6) * 36u;
        setReg(ctx, 22, perChannel);
        result = perChannel * channels2 - startOut;
        g.st32(sp + 0x14u, result);
        if (g.ld32(sp + 0xCu) != 0)
        {
            bool ok = true;
            const uint32_t data = g.ld32(sp + 4u);
            uint32_t samples = data;
            uint32_t ch = channels2;
            setReg(ctx, 23, samples);
            if (g.ld8(to + 0xDu) >= 2u)
            {
                setReg(ctx, 4, 1);
                setReg(ctx, 5, g.ld32(from + 8u));
                setReg(ctx, 6, 0x10806u);
                call(rdram, ctx, runtime, 0x2DC230u);
                samples = reg(ctx, 2);
                setReg(ctx, 23, samples);
                if (samples == 0)
                {
                    ok = false;
                    result = 0;
                }
                else
                {
                    // Split the interleaved samples into one run per channel.
                    ch = g.ld8(from + 0xDu);
                    setReg(ctx, 8, ch);
                    perChannelIn &= 0xFFFFFFFEu;
                    setReg(ctx, 18, perChannelIn);
                    if (ch != 0)
                    {
                        uint32_t c = 0;
                        do
                        {
                            uint32_t src = g.ld32(sp + 4u) + c * 2u;
                            uint32_t dst = perChannelIn * c + samples;
                            for (uint32_t left = perChannelIn; left != 0; left -= 2u)
                            {
                                g.st16(dst, g.ld16(src));
                                dst += 2u;
                                src += g.ld8(from + 0xDu) * 2u;
                            }
                            ++c;
                            setReg(ctx, 19, c);
                            ch = g.ld8(from + 0xDu);
                            setReg(ctx, 8, ch);
                        } while (c < ch);
                    }
                }
            }
            if (ok)
            {
                // Encode each channel.
                if (ch != 0)
                {
                    uint32_t offset = 0;
                    uint32_t at = samples + g.ld32(sp + 8u);
                    uint32_t c = 0;
                    do
                    {
                        ++c;
                        setReg(ctx, 19, c);
                        setReg(ctx, 17, at);
                        const uint32_t block = g.ld32(sp + 0xCu) + g.ld32(g.ld32(sp + 0x10u)) + offset;
                        setReg(ctx, 16, block);
                        offset += perChannel;
                        setReg(ctx, 21, offset);
                        setReg(ctx, 4, block);
                        setReg(ctx, 5, 0);
                        setReg(ctx, 6, perChannel);
                        call(rdram, ctx, runtime, 0x3124F4u);
                        setReg(ctx, 4, at);
                        setReg(ctx, 5, perChannelIn - g.ld32(sp + 8u));
                        setReg(ctx, 6, block);
                        setReg(ctx, 7, 1);
                        setReg(ctx, 8, 0);
                        setReg(ctx, 9, perChannel - g.ld32(g.ld32(sp + 0x10u)));
                        call(rdram, ctx, runtime, 0x2E83A8u);
                        at += perChannelIn;
                    } while (c < g.ld8(from + 0xDu));
                }
                if (g.ld8(to + 0xDu) >= 2u)
                {
                    // Interleave the channels again, a piece of 0x2DD478(to) bytes at a time.
                    setReg(ctx, 4, to);
                    call(rdram, ctx, runtime, 0x2DD478u);
                    const uint32_t piece = reg(ctx, 2);
                    setReg(ctx, 20, piece);
                    for (uint32_t c = 0; c < g.ld8(to + 0xDu);)
                    {
                        uint32_t src = g.ld32(sp + 0xCu) + perChannel * c;
                        uint32_t dst = piece * c + samples;
                        uint32_t left = perChannel;
                        if (left != 0)
                        {
                            do
                            {
                                setReg(ctx, 4, dst);
                                setReg(ctx, 5, src);
                                setReg(ctx, 6, piece);
                                src += piece;
                                setReg(ctx, 17, src);
                                call(rdram, ctx, runtime, 0x1D7F70u);
                                left -= piece;
                                setReg(ctx, 18, left);
                                dst += piece * g.ld8(to + 0xDu);
                                setReg(ctx, 16, dst);
                            } while (left != 0);
                        }
                        ++c;
                        setReg(ctx, 19, c);
                    }
                    setReg(ctx, 4, g.ld32(sp + 0xCu));
                    setReg(ctx, 5, samples);
                    setReg(ctx, 6, perChannel * g.ld8(to + 0xDu));
                    call(rdram, ctx, runtime, 0x1D7F70u);
                    setReg(ctx, 4, samples);
                    call(rdram, ctx, runtime, 0x2DC200u);
                }
                result = g.ld32(sp + 0x14u);
            }
        }
    }
    setReg(ctx, 2, result);
    for (int i = 0; i < 9; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, g.ld64(sp + 0x20u));
    retVoid(ctx);
}
