// 0x2ED4C0 WriteSoundData(sound, offset, data, size): puts size bytes of data at offset of the sound's buffer, by
// the sound's mode (+0x50):
//   bit 0 (SPU ADPCM): the loop flags are patched in data first: with offset 0 or 1 and data ending past 0, the
//     byte at data + 1 - offset becomes 6 (when offset is 0 or 1 and byte data +1 was 0 a second patch is allowed);
//     with p = +0x34 - 0xF (and, when allowed, again with +0x34 - 0x1F) inside [offset, offset + size] the byte at
//     data + size - (offset + size - p) becomes 3. Then 0x321B90(data, data + size - 1) and the data goes out
//     (RwaRPCTransfer 0x2E8E00(0x2EDA08(+0x4C) + offset, data, size rounded up to 64, 7, 0, 0, 0, 0));
//   bit 1: copied with 0x1D7F70(+0x4C + offset, data, size);
//   bit 2: copied in 0x200-byte blocks to +0x4C + offset * 2, the destination moving 0x400 a block (every other
//     block of an interleaved buffer), doublewords or unaligned doublewords by the block's alignment.
// Returns sound, or 0 when no mode bit is set. 0x50-byte frame: ra +0, s3..s0 +0x10..+0x40. Reached only through a
// pointer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2ED4C0, WriteSoundData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t sound = reg64(ctx, 4);
    const uint32_t offset = reg(ctx, 5), data = reg(ctx, 6), size = reg(ctx, 7);
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    uint64_t saved[8]; // s0-s3
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[4] = {0x40u, 0x30u, 0x20u, 0x10u};
    for (int i = 0; i < 4; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 16, reg64(ctx, 6));
    setReg64(ctx, 17, reg64(ctx, 5));
    setReg64(ctx, 18, reg64(ctx, 7));
    setReg64(ctx, 19, sound);
    const uint32_t s = static_cast<uint32_t>(sound);
    const uint32_t mode = g.ld32(s + 0x50u);
    setReg(ctx, 8, s + 0x2Cu);
    uint64_t result = sound;
    if ((mode & 1u) != 0)
    {
        const uint32_t end = offset + size;
        uint32_t again = 0;
        if (offset < 2u && end != 0)
            again = g.ld8(data + 1u) == 0;
        if (offset <= 1u && end != 0)
            g.st8(data + size - (end - 1u), 6);
        const auto patch = [&](uint32_t back) {
            const uint32_t p = g.ld32(s + 0x34u) - back;
            if (p >= offset && end >= p)
                g.st8(data + size - (end - p), 3);
        };
        patch(0xFu);
        if (again != 0)
            patch(0x1Fu);
        setReg(ctx, 4, data);
        setReg(ctx, 5, data + size - 1u);
        setReg(ctx, 6, again);
        call(rdram, ctx, runtime, 0x321B90u);
        setReg(ctx, 4, g.ld32(s + 0x4Cu));
        call(rdram, ctx, runtime, 0x2EDA08u);
        setReg(ctx, 4, reg(ctx, 2) + offset);
        setReg(ctx, 5, data);
        setReg(ctx, 6, (size + 0x3Fu) & ~0x3Fu);
        setReg(ctx, 7, 7);
        setReg(ctx, 8, 0);
        setReg(ctx, 9, 0);
        setReg(ctx, 10, 0);
        setReg(ctx, 11, 0);
        call(rdram, ctx, runtime, 0x2E8E00u);
    }
    else if ((mode & 2u) != 0)
    {
        setReg(ctx, 4, g.ld32(s + 0x4Cu) + offset);
        setReg(ctx, 5, data);
        setReg(ctx, 6, size);
        call(rdram, ctx, runtime, 0x1D7F70u);
    }
    else if ((mode & 4u) != 0)
    {
        uint32_t from = data, to = g.ld32(s + 0x4Cu) + offset * 2u;
        if (size != 0)
        {
            uint32_t done = 0;
            do
            {
                for (uint32_t i = 0; i < 0x200u; i += 0x20u)
                {
                    uint8_t block[0x20];
                    for (uint32_t b = 0; b < 0x20u; ++b)
                        block[b] = g.ld8(from + i + b);
                    for (uint32_t b = 0; b < 0x20u; ++b)
                        g.st8(to + i + b, block[b]);
                }
                from += 0x200u;
                to += 0x400u;
                done += 0x200u;
            } while (done < size);
        }
    }
    else
        result = 0;
    setReg64(ctx, 2, result);
    for (int i = 0; i < 4; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
