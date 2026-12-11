// 0x2E7150 ConvertSoundData(from, data, start, to, out, sizeOut): converts the sound data between the formats
// described by from and to (each: +4 its format name, +8 the data size, +0xD the channel count).
// sizeOut (or a word in the frame when it is 0) gets where the converted part starts.
// - from is "0x6AF100" and to is "0x6AF0F0" (both names match, through 0x2DF450 = 0): PCM to ADPCM.
//   start = (start * 2 / 7 + 15) & ~15, perChannel = (size / channels * 2 / 7 + 15) & ~15, and the result is
//   perChannel * channels. With no out buffer only the result is worked out. With 2+ channels in to, the
//   samples are first split per channel into a 0x2DC230(1, size, 0x10806) buffer (0 when that fails).
//   Each channel is cleared (0x3124F4) and encoded by 0x2E7F28(samples + start, length - start, block, 1, 0,
//   perChannel - start); then with 2+ channels the 16-byte blocks are interleaved again into the
//   buffer, copied back to out (0x1D7F70) and the buffer is freed (0x2DC200).
// - otherwise ADPCM to PCM: start = start * 7 / 2, the result is size * 7 / 2, and with an out buffer the
//   rest of out is cleared and 0x2E80F0(data + start, out + start, size / 16) decodes it.
// 0xC0-byte frame: +0 the size word, +4 start, +8 to, +0xC sizeOut, +0x10 the result, ra +0x20,
// fp +0x30, s7..s0 +0x40..+0xB0.
// PS2RECOMP-QUIRK: divu by 0 (a from with 0 channels) leaves lo all ones and the game's break 7 does not stop
// it, so perChannel is worked out from 0xFFFFFFFF; on the real EE the break traps (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E7150, ConvertSoundData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t from = reg(ctx, 4);
    uint32_t data = reg(ctx, 5);
    const uint32_t start = reg(ctx, 6);
    const uint32_t to = reg(ctx, 7);
    uint32_t out = reg(ctx, 8);
    const uint32_t sizeOutArg = reg(ctx, 9);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    const uint32_t sizeOut = sizeOutArg != 0 ? sizeOutArg : sp;
    setReg(ctx, 9, sizeOut);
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
    setReg(ctx, 23, data);
    setReg(ctx, 30, out);
    g.st32(sp + 4u, start);
    g.st32(sp + 8u, to);
    g.st32(sp + 0xCu, sizeOut);

    uint32_t result;
    setReg(ctx, 4, g.ld32(from + 4u));
    setReg(ctx, 5, 0x6AF100u);
    call(rdram, ctx, runtime, 0x2DF450u);
    bool encode = reg64(ctx, 2) == 0;
    if (encode)
    {
        setReg(ctx, 4, g.ld32(g.ld32(sp + 8u) + 4u));
        setReg(ctx, 5, 0x6AF0F0u);
        call(rdram, ctx, runtime, 0x2DF450u);
        encode = reg64(ctx, 2) == 0;
    }
    if (!encode)
    {
        // ADPCM to PCM.
        const uint32_t startOut = g.ld32(sp + 4u) * 7u >> 1;
        g.st32(sizeOut, startOut);
        result = g.ld32(from + 8u) * 7u >> 1;
        g.st32(sp + 0x10u, result);
        if (out != 0)
        {
            out += startOut;
            setReg(ctx, 30, out);
            setReg(ctx, 4, out);
            setReg(ctx, 5, 0);
            setReg(ctx, 6, result - startOut);
            call(rdram, ctx, runtime, 0x3124F4u);
            data += g.ld32(sp + 4u);
            setReg(ctx, 23, data);
            setReg(ctx, 4, data);
            setReg(ctx, 5, out);
            setReg(ctx, 6, g.ld32(from + 8u) >> 4);
            call(rdram, ctx, runtime, 0x2E80F0u);
            result = g.ld32(sp + 0x10u);
        }
    }
    else
    {
        // PCM to ADPCM.
        const uint32_t start2 = g.ld32(sp + 4u);
        const uint32_t channels = g.ld8(from + 0xDu);
        const uint32_t size = g.ld32(from + 8u);
        const uint32_t startOut = (start2 * 2u / 7u + 0xFu) & 0xFFFFFFF0u;
        uint32_t perChannelIn = channels != 0 ? size / channels : 0xFFFFFFFFu;
        g.st32(sizeOut, startOut);
        const uint32_t channels2 = g.ld8(from + 0xDu);
        const uint32_t perChannel = (perChannelIn * 2u / 7u + 0xFu) & 0xFFFFFFF0u;
        result = perChannel * channels2;
        setReg(ctx, 19, perChannelIn);
        setReg(ctx, 21, perChannel);
        g.st32(sp + 0x10u, result);
        if (out != 0)
        {
            bool ok = true;
            uint32_t samples = data;
            uint32_t ch = channels2;
            if (g.ld8(g.ld32(sp + 8u) + 0xDu) >= 2u)
            {
                setReg(ctx, 22, data);
                setReg(ctx, 4, 1);
                setReg(ctx, 5, g.ld32(from + 8u));
                setReg(ctx, 6, 0x10806u);
                call(rdram, ctx, runtime, 0x2DC230u);
                samples = reg(ctx, 2);
                setReg(ctx, 22, samples);
                if (samples == 0)
                {
                    ok = false;
                    result = 0;
                }
                else
                {
                    // Split the interleaved samples into one run per channel.
                    ch = g.ld8(from + 0xDu);
                    perChannelIn &= 0xFFFFFFFEu;
                    setReg(ctx, 19, perChannelIn);
                    if (ch != 0)
                    {
                        uint32_t c = 0;
                        do
                        {
                            uint32_t src = data + c * 2u;
                            uint32_t dst = perChannelIn * c + samples;
                            for (uint32_t left = perChannelIn; left != 0; left -= 2u)
                            {
                                g.st16(dst, g.ld16(src));
                                dst += 2u;
                                src += g.ld8(from + 0xDu) * 2u;
                            }
                            ++c;
                            setReg(ctx, 18, c);
                            ch = g.ld8(from + 0xDu);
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
                    uint32_t at = samples + g.ld32(sp + 4u);
                    uint32_t c = 0;
                    do
                    {
                        ++c;
                        setReg(ctx, 18, c);
                        setReg(ctx, 17, at);
                        const uint32_t block = out + g.ld32(sizeOut) + offset;
                        setReg(ctx, 16, block);
                        offset += perChannel;
                        setReg(ctx, 23, offset);
                        setReg(ctx, 4, block);
                        setReg(ctx, 5, 0);
                        setReg(ctx, 6, perChannel);
                        call(rdram, ctx, runtime, 0x3124F4u);
                        setReg(ctx, 4, at);
                        setReg(ctx, 5, perChannelIn - g.ld32(sp + 4u));
                        setReg(ctx, 6, block);
                        setReg(ctx, 7, 1);
                        setReg(ctx, 8, 0);
                        setReg(ctx, 9, perChannel - g.ld32(sizeOut));
                        call(rdram, ctx, runtime, 0x2E7F28u);
                        at += perChannelIn;
                    } while (c < g.ld8(from + 0xDu));
                }
                const uint32_t toNow = g.ld32(sp + 8u);
                if (g.ld8(toNow + 0xDu) >= 2u)
                {
                    // Interleave the 16-byte blocks of each channel again.
                    uint32_t toChannels = g.ld8(toNow + 0xDu);
                    if (toChannels != 0)
                    {
                        uint32_t c = 0;
                        do
                        {
                            uint32_t dst = samples + c * 16u;
                            uint32_t src = perChannel * c + out;
                            for (uint32_t left = perChannel; left != 0; left -= 16u)
                            {
                                uint8_t bytes[16];
                                for (int k = 0; k < 16; ++k)
                                    bytes[k] = g.ld8(src + k);
                                for (int k = 0; k < 16; ++k)
                                    g.st8(dst + k, bytes[k]);
                                src += 16u;
                                dst += g.ld8(g.ld32(sp + 8u) + 0xDu) * 16u;
                            }
                            ++c;
                            setReg(ctx, 18, c);
                            toChannels = g.ld8(g.ld32(sp + 8u) + 0xDu);
                        } while (c < toChannels);
                    }
                    setReg(ctx, 4, out);
                    setReg(ctx, 5, samples);
                    setReg(ctx, 6, perChannel * toChannels);
                    call(rdram, ctx, runtime, 0x1D7F70u);
                    setReg(ctx, 4, samples);
                    call(rdram, ctx, runtime, 0x2DC200u);
                }
                result = g.ld32(sp + 0x10u);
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
