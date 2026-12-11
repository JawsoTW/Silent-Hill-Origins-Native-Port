// 0x31AA80 vfwprintf (fp, fmt, ap): the same front end for a 16-bit character format: a float conversion goes to 0x31AD58, the rest
// to 0x31BF58, both as (fp->_data at +0x54, fp, fmt, ap)
#include "decomp_d.h"

PS2X_DECOMP(0x31AA80, vfwprintf, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0), fmt = arg(ctx, 1), ap = arg(ctx, 2);
    // the game's jump table at 0x6B1D10 sends these conversions to the printer that knows floats
    auto isFloat = [](uint32_t c) { return c == 'E' || c == 'G' || c == 'L' || c == 'e' || c == 'f' || c == 'g'; };
    auto belowA = [](uint16_t c) { return c < 0x41; };
    uint32_t printer = 0x31BF58u; // no float conversion in fmt: the smaller integer-only printer
    for (uint32_t p = fmt; g.ld16(p) != 0; p += 2)
    {
        if (g.ld16(p) != '%')
            continue;
        p += 2;
        if (g.ld16(p) == 0)
            break;
        // skip flags, width and precision (anything below 'A') up to the conversion letter
        while (belowA(g.ld16(p)) && g.ld16(p + 2) != 0)
            p += 2;
        if (isFloat(g.ld16(p)))
        {
            printer = 0x31AD58u;
            break;
        }
    }
    setReg(ctx, 8, fmt); // t0 still holds fmt, as in the game
    jal(rdram, ctx, runtime, printer, {g.ld32(fp + 0x54), fp, fmt, ap});
    retVoid(ctx);
}
