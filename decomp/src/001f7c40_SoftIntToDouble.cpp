// 0x1F7C40 SoftIntToDouble(x): soft double of the int x, packed with 0x1F71F8 from a stack record {class, sign,
// exp, ?, mantissa (64-bit at +0x10)}: x == 0 (whole register) -> class 2 (zero); else class 3, exp 60, mantissa
// |x| (the whole register when positive) shifted left until above 0x0FFFFFFFFFFFFFFF (exp down by one each time);
// x = 0x80000000 gives -2^31 (0xC1E0000000000000) directly. (0x30-byte frame, return address +0x20.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F7C40, SoftIntToDouble, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 4);
    Frame f(ctx, 0x30);
    g.st64(f.at(0x20), reg64(ctx, 31));
    const uint32_t sign = static_cast<uint32_t>(x) >> 31;
    g.st32(f.at(0), 3);
    g.st32(f.at(4), sign);
    if (x == 0)
    {
        g.st32(f.at(0), 2);
    }
    else
    {
        g.st32(f.at(8), 0x3C);
        if (sign != 0)
        {
            if (x == 0xFFFFFFFF80000000ull)
            {
                setReg64(ctx, 2, 0xC1E0000000000000ull);
                return retVoid(ctx);
            }
            g.st64(f.at(0x10), sext(0u - static_cast<uint32_t>(x)));
        }
        else
        {
            g.st64(f.at(0x10), x);
        }
        uint64_t m = g.ld64(f.at(0x10));
        uint32_t e = g.ld32(f.at(8));
        if (!(0x0FFFFFFFFFFFFFFFull < m))
        {
            do
            {
                m <<= 1;
                --e;
            } while (!(0x0FFFFFFFFFFFFFFFull < m));
            g.st32(f.at(8), e);
            g.st64(f.at(0x10), m);
            setReg64(ctx, 6, 0x0FFFFFFFFFFFFFFFull);
        }
        setReg64(ctx, 5, m);
    }
    setReg(ctx, 4, f.at(0));
    call(rdram, ctx, runtime, 0x1F71F8u);
    retVoid(ctx);
}
