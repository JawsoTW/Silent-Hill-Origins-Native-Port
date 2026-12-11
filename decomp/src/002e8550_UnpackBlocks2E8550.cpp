// 0x2E8550 UnpackBlocks2E8550 (src, dst, n): n blocks of 9 words each to 64 16-bit values: the first word's low 16 bits (signed) and
// bits 16..22 make a 2-word state on the stack (bits 16..22 of 0x59 or more: returns 0); its low half is the first
// value, then the next 8 words give 8, 8, 8, 8, 8, 8, 8 and 7 nibbles (low first), each fed to 0x2E8490(nibble,
// &state[0], &state[1]) and followed by the state's low half. Returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2E8550, UnpackBlocks2E8550, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t src = arg(ctx, 0), dst = arg(ctx, 1);
    if (reg64(ctx, 6) == 0)
    {
        ret(ctx, 1);
        return;
    }
    uint32_t k = arg(ctx, 2) - 1;
    const Frame frame(ctx, 0xB0);
    const uint32_t sp = frame.at(0);
    for (;;)
    {
        uint32_t w = g.ld32(src);
        src += 4;
        const uint32_t sh = (w >> 16) & 0x7Fu;
        g.st32(sp, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(w))));
        g.st32(sp + 4, sh);
        if (sh >= 0x59)
        {
            ret(ctx, 0);
            return;
        }
        g.st16(dst, g.ld16(sp));
        dst += 2;
        for (uint32_t word = 0; word < 8; ++word)
        {
            w = g.ld32(src);
            src += 4;
            const uint32_t count = word == 7 ? 7u : 8u;
            for (uint32_t i = 0; i < count; ++i)
            {
                const uint32_t nib = w & 0xFu;
                w >>= 4;
                jal(rdram, ctx, runtime, 0x2E8490u, {nib, sp, sp + 4});
                g.st16(dst, g.ld16(sp));
                dst += 2;
            }
        }
        if (--k == 0xFFFFFFFFu)
            break;
    }
    ret(ctx, 1);
}
