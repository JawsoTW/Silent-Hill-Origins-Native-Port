// 0x3190A8 GroupDigits (dst, start, end, &len): printf's ' flag: copies the number text start .. end into dst with a comma before every third
// digit left of the point, built backwards in a stack buffer and copied with 0x1D7F70 (memcpy); *len = the new length;
// returns dst (0 for a missing pointer); text with an exponent (E / e) is left as it is and start returned
#include "decomp_d.h"

PS2X_DECOMP(0x3190A8, GroupDigits, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t fp = reg(ctx, 29), dst = arg(ctx, 0), start = arg(ctx, 1), end = arg(ctx, 2), lenOut = arg(ctx, 3);
    const uint64_t dst64 = reg64(ctx, 4), start64 = reg64(ctx, 5), end64 = reg64(ctx, 6);
    // a buffer on the stack below the frame (alloca) for the text with the commas, built from its end
    const uint32_t len = end - start;
    const uint32_t sp = fp - ((((end - start) + 0x19) >> 4) << 4);
    setReg(ctx, 29, sp);
    uint32_t count = len + 0xA;
    uint32_t out = sp + count - 1;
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
            const uint32_t c = g.ld8(p);
            if (c == 'E' || c == 'e')
                g.st32(fp, 2);
            else if (c == '.')
            {
                const uint32_t state = g.ld32(fp);
                g.st32(fp + 4, p);
                if (state == 0)
                    g.st32(fp, 1);
            }
            p += 1;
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
            g.st8(out, g.ld8(q));
            out -= 1;
            if (!(point < q)) // left of the point: a comma before every third digit
            {
                divLo(ctx, static_cast<uint32_t>(digits), 3);
                if (static_cast<int32_t>(ctx->hi) != 0 || digits == 0)
                    digits++;
                else
                {
                    digits++;
                    g.st8(out, ',');
                    count++;
                    out -= 1;
                }
            }
            q -= 1;
        } while (start < q);
    }
    g.st8(out, g.ld8(q));
    count -= 0xA;
    jal(rdram, ctx, runtime, 0x1D7F70u, {dst, out, count});
    g.st32(lenOut, count);
    setReg64(ctx, 2, dst64);
    retVoid(ctx);
}
