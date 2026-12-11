// 0x20D7B0 H2V1Upsample(cinfo, comp, input, &output): libjpeg's h2v1_upsample: for each of the cinfo->max_v_samp
// rows (int at cinfo+0x138), every input byte is written twice into the output row until output_width bytes
// (cinfo+0x70) are filled (the last pair may go one byte past, as in the game).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20D7B0, H2V1Upsample, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t cinfo = arg(ctx, 0), input = arg(ctx, 2);
    const uint32_t output = g.ld32(arg(ctx, 3));
    const int32_t rows = static_cast<int32_t>(g.ld32(cinfo + 0x138u));
    if (rows <= 0)
    {
        ret(ctx, static_cast<uint32_t>(rows));
        return;
    }
    int32_t row = 0;
    do
    {
        uint32_t out = g.ld32(output + static_cast<uint32_t>(row) * 4u);
        uint32_t in = g.ld32(input + static_cast<uint32_t>(row) * 4u);
        const uint32_t end = out + g.ld32(cinfo + 0x70u);
        while (out < end)
        {
            const uint8_t value = g.ld8(in++);
            g.st8(out, value);
            g.st8(out + 1u, value);
            out += 2u;
        }
        ++row;
    } while (row < static_cast<int32_t>(g.ld32(cinfo + 0x138u))); // re-read each row, as the game does
    ret(ctx, static_cast<uint32_t>(row) << 2); // v0 as the game's loop leaves it
}
