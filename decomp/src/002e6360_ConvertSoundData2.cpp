// 0x2E6360 ConvertSoundData2(from, data, start, to, out, sizeOut): the second sound converter, like 0x2E7150
// but for the format pair named at 0x6AF100 / 0x6AF120 (14-byte groups of samples to 8-byte blocks).
// The formats: +4 the name, +8 the data size, +0xD the channel count, +0x10 a header (+0x14 its kind).
// sizeOut (or a word in the frame when it is 0) gets where the converted part starts.
// - both names match (0x2DF450 = 0): start = ((start / 2 + 13) / 14) * 8, perChannel = ((size / channels / 2
//   + 13) / 14) * 8 and the result is perChannel * channels. With an out buffer each channel's run (split out of
//   the interleaved samples into a 0x2DC230(1, size, 0x10806) buffer first when to has 2+ channels) is cleared
//   (0x3124F4), set up by 0x2E6728(samples, length, from, to) (0 there returns 0) and encoded by
//   0x2E6990(samples, length, block, 1, 0, perChannel - start); with 2+ channels the 8-byte blocks are
//   interleaved back, copied to out (0x1D7F70) and the buffer freed (0x2DC200).
// - otherwise: start = start / 8 * 28 and the result is twice the header's big-endian first word when the
//   header is of kind 0x60, else size / 8 * 28 halved and doubled again (the low bit cleared). With an out buffer and a kind-0x60 header, out + start is
//   cleared for the result's length and 0x2E6F28(from, data + start, out + start) decodes it; without such a
//   header 0 is returned.
// 0xC0-byte frame: +0 the size word, +4 start, +8 out, +0xC sizeOut, +0x10 the result, ra +0x20, fp +0x30,
// s7..s0 +0x40..+0xB0.
// PS2RECOMP-QUIRK: divu by 0 (a from with 0 channels) leaves lo all ones and the game's break 7 does not stop
// it, so perChannel is worked out from 0xFFFFFFFF; on the real EE the break traps (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E6360, ConvertSoundData2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t from = reg(ctx, 4);
    uint32_t data = reg(ctx, 5);
    const uint32_t start = reg(ctx, 6);
    const uint32_t to = reg(ctx, 7);
    const uint32_t out = reg(ctx, 8);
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
    setReg(ctx, 19, from);
    setReg(ctx, 22, data);
    setReg(ctx, 30, to);
    g.st32(sp + 4u, start);
    g.st32(sp + 8u, out);
    g.st32(sp + 0xCu, sizeOut);

    uint32_t result;
    setReg(ctx, 4, g.ld32(from + 4u));
    setReg(ctx, 5, 0x6AF100u);
    call(rdram, ctx, runtime, 0x2DF450u);
    bool encode = reg64(ctx, 2) == 0;
    if (encode)
    {
        setReg(ctx, 4, g.ld32(to + 4u));
        setReg(ctx, 5, 0x6AF120u);
        call(rdram, ctx, runtime, 0x2DF450u);
        encode = reg64(ctx, 2) == 0;
    }
    if (!encode)
    {
        const uint32_t startOut = (g.ld32(sp + 4u) >> 3) * 28u;
        g.st32(g.ld32(sp + 0xCu), startOut);
        const uint32_t header = g.ld32(from + 0x10u);
        if (header != 0 && g.ld32(from + 0x14u) == 0x60u)
        {
            const uint32_t w = g.ld32(header);
            result = ((w >> 24) | ((w >> 8) & 0xFF00u) | ((w & 0xFF00u) << 8) | (w << 24)) << 1;
        }
        else
        {
            result = (((g.ld32(from + 8u) >> 3) * 28u) >> 1) << 1; // halved, then doubled as the other one
        }
        g.st32(sp + 0x10u, result);
        if (g.ld32(sp + 8u) != 0)
        {
            if (g.ld32(from + 0x10u) == 0 || g.ld32(from + 0x14u) != 0x60u)
            {
                result = 0;
            }
            else
            {
                const uint32_t at = g.ld32(sp + 8u) + g.ld32(g.ld32(sp + 0xCu));
                const uint32_t startNow = g.ld32(sp + 4u);
                data += startNow;
                setReg(ctx, 22, data);
                g.st32(sp + 8u, at);
                setReg(ctx, 4, at);
                setReg(ctx, 5, 0);
                setReg(ctx, 6, g.ld32(sp + 0x10u));
                setReg(ctx, 7, startNow);
                call(rdram, ctx, runtime, 0x3124F4u);
                setReg(ctx, 4, from);
                setReg(ctx, 5, data);
                setReg(ctx, 6, g.ld32(sp + 8u));
                call(rdram, ctx, runtime, 0x2E6F28u);
                result = g.ld32(sp + 0x10u);
            }
        }
    }
    else
    {
        const uint32_t start2 = g.ld32(sp + 4u);
        const uint32_t channels = g.ld8(from + 0xDu);
        const uint32_t size = g.ld32(from + 8u);
        uint32_t perChannelIn = channels != 0 ? size / channels : 0xFFFFFFFFu;
        setReg(ctx, 20, perChannelIn);
        g.st32(g.ld32(sp + 0xCu), ((start2 >> 1) + 13u) / 14u << 3);
        const uint32_t channels2 = g.ld8(from + 0xDu);
        const uint32_t perChannel = ((perChannelIn >> 1) + 13u) / 14u << 3;
        setReg(ctx, 21, perChannel);
        result = perChannel * channels2;
        g.st32(sp + 0x10u, result);
        if (g.ld32(sp + 8u) != 0)
        {
            bool ok = true;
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
                    perChannelIn &= 0xFFFFFFFEu;
                    setReg(ctx, 20, perChannelIn);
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
            if (ok && ch != 0)
            {
                // Encode each channel.
                const uint32_t startNow = g.ld32(sp + 4u);
                uint32_t at = samples + startNow;
                const uint32_t length = perChannelIn - startNow;
                setReg(ctx, 22, length);
                uint32_t block = g.ld32(sp + 8u);
                uint32_t c = 0;
                do
                {
                    setReg(ctx, 17, block);
                    setReg(ctx, 16, at);
                    setReg(ctx, 4, block);
                    setReg(ctx, 5, 0);
                    setReg(ctx, 6, perChannel);
                    call(rdram, ctx, runtime, 0x3124F4u);
                    setReg(ctx, 4, at);
                    setReg(ctx, 5, length);
                    setReg(ctx, 6, from);
                    setReg(ctx, 7, to);
                    call(rdram, ctx, runtime, 0x2E6728u);
                    if (reg64(ctx, 2) == 0)
                    {
                        ok = false;
                        result = 0;
                        break;
                    }
                    ++c;
                    setReg(ctx, 18, c);
                    setReg(ctx, 4, at);
                    setReg(ctx, 5, length);
                    setReg(ctx, 6, block);
                    setReg(ctx, 7, 1);
                    setReg(ctx, 8, 0);
                    setReg(ctx, 9, perChannel - g.ld32(g.ld32(sp + 0xCu)));
                    call(rdram, ctx, runtime, 0x2E6990u);
                    at += perChannelIn;
                    block += perChannel;
                } while (c < g.ld8(from + 0xDu));
            }
            if (ok)
            {
                if (g.ld8(to + 0xDu) >= 2u)
                {
                    // Interleave the 8-byte blocks of each channel again.
                    uint32_t toChannels = g.ld8(to + 0xDu);
                    if (toChannels != 0)
                    {
                        uint32_t c = 0;
                        do
                        {
                            uint32_t dst = samples + c * 8u;
                            uint32_t src = g.ld32(sp + 8u) + perChannel * c;
                            for (uint32_t left = perChannel; left != 0; left -= 8u)
                            {
                                uint8_t bytes[8];
                                for (uint32_t k = 0; k < 8u; ++k)
                                    bytes[k] = g.ld8(src + k);
                                for (uint32_t k = 0; k < 8u; ++k)
                                    g.st8(dst + k, bytes[k]);
                                src += 8u;
                                dst += g.ld8(to + 0xDu) * 8u;
                            }
                            ++c;
                            setReg(ctx, 18, c);
                            toChannels = g.ld8(to + 0xDu);
                        } while (c < toChannels);
                    }
                    setReg(ctx, 4, g.ld32(sp + 8u));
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
