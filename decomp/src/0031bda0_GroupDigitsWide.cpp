// 0x31BDA0 GroupDigitsWide (dst, start, end, &len): GroupDigits for 16-bit characters (copied with 0x320EA8)
#include "decomp_d.h"

PS2X_DECOMP(0x31BDA0, GroupDigitsWide, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t fp = reg(ctx, 29), dst = arg(ctx, 0), start = arg(ctx, 1), end = arg(ctx, 2), lenOut = arg(ctx, 3);
    const uint64_t dst64 = reg64(ctx, 4), start64 = reg64(ctx, 5), end64 = reg64(ctx, 6);
    // a buffer on the stack below the frame (alloca) for the text with the commas, built from its end
    const uint32_t len = static_cast<uint32_t>(static_cast<int32_t>(end - start) >> 1);
    const uint32_t sp = fp - (((((static_cast<uint32_t>(static_cast<int32_t>(end - start) >> 1) + 0xA) << 1) + 0xF) >> 4) << 4);
    setReg(ctx, 29, sp);
    uint32_t count = len + 0xA;
    uint32_t out = sp + (count << 1) - 2;
    if (dst64 == 0 || start64 == 0 || end64 == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(fp, 0);     // state: 0 digits, 1 after the point, 2 an exponent (then the text is left alone)
    g.st32(fp + 4, end); // where the point is
    if (!(end64 < start64))
    {
        uint32_t p = start;
        for (;;)
        {
            const uint32_t c = g.ld16(p);
            if (c == 'E' || c == 'e')
                g.st32(fp, 2);
            else if (c == '.')
            {
                const uint32_t state = g.ld32(fp);
                g.st32(fp + 4, p);
                if (state == 0)
                    g.st32(fp, 1);
            }
            p += 2;
            if (end64 < sext(p) || g.ld32(fp) == 2)
                break;
        }
    }
    if (g.ld32(fp) == 2)
    {
        setReg64(ctx, 2, start64);
        retVoid(ctx);
        return;
    }
    uint32_t q = end;
    const uint32_t point = g.ld32(fp + 4);
    if (start64 < end64)
    {
        int32_t digits = 0;
        do
        {
            g.st16(out, g.ld16(q));
            out -= 2;
            if (!(point < q)) // left of the point: a comma before every third digit
            {
                divLo(ctx, static_cast<uint32_t>(digits), 3);
                if (static_cast<int32_t>(ctx->hi) != 0 || digits == 0)
                    digits++;
                else
                {
                    digits++;
                    g.st16(out, ',');
                    count++;
                    out -= 2;
                }
            }
            q -= 2;
        } while (start < q);
    }
    g.st16(out, g.ld16(q));
    count -= 0xA;
    jal(rdram, ctx, runtime, 0x320EA8u, {dst, out, count});
    g.st32(lenOut, count);
    setReg64(ctx, 2, dst64);
    retVoid(ctx);
}
