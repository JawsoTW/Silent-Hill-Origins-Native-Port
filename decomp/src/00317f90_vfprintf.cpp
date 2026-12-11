// 0x317F90 vfprintf (fp, fmt, ap) (newlib's vfprintf front end): scans fmt for a float conversion (%e %f %g %E %G or the L size)
// and prints with 0x318060 (_vfprintf_r with floats) when it finds one, else with 0x319360 (the integer-only one), both
// as (fp->_data at +0x54, fp, fmt, ap); returns what the printer returns
#include "decomp_d.h"

PS2X_DECOMP(0x317F90, vfprintf, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0), fmt = arg(ctx, 1), ap = arg(ctx, 2);
    // the game's jump table at 0x6B1880 sends these conversions to the printer that knows floats
    auto isFloat = [](uint32_t c) { return c == 'E' || c == 'G' || c == 'L' || c == 'e' || c == 'f' || c == 'g'; };
    auto belowA = [](uint8_t c) { return static_cast<int8_t>(c) < 0x41; };
    uint32_t printer = 0x319360u; // no float conversion in fmt: the smaller integer-only printer
    for (uint32_t p = fmt; g.ld8(p) != 0; p += 1)
    {
        if (g.ld8(p) != '%')
            continue;
        p += 1;
        if (g.ld8(p) == 0)
            break;
        // skip flags, width and precision (anything below 'A') up to the conversion letter
        while (belowA(g.ld8(p)) && g.ld8(p + 1) != 0)
            p += 1;
        if (isFloat(g.ld8(p)))
        {
            printer = 0x318060u;
            break;
        }
    }
    setReg(ctx, 8, fmt); // t0 still holds fmt, as in the game
    jal(rdram, ctx, runtime, printer, {g.ld32(fp + 0x54), fp, fmt, ap});
    retVoid(ctx);
}
