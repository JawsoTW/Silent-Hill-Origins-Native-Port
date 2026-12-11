// 0x2F6578 LoadChannelHeader (i): reads the channel header (0x2F7968(i, 0x720CC0, 0, 1, t0 = 0)); 0 when that fails, else its 0x184 bytes are copied
// to channel i's entry of the table at 0x686340 and 1 is returned
#include "decomp_d.h"

PS2X_DECOMP(0x2F6578, LoadChannelHeader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t i = arg(ctx, 0), from = 0x720CC0u;
    setReg(ctx, 8, 0);
    jal(rdram, ctx, runtime, 0x2F7968u, {i, from, 0u, 1u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t to = i * 0x184u + 0x686340u;
    // copied 32 bytes at a time (four doublewords loaded, then stored), then the last word
    for (uint32_t k = 0; k < 0x180; k += 0x20)
    {
        const uint64_t d0 = g.ldu64(from + k), d1 = g.ldu64(from + k + 8), d2 = g.ldu64(from + k + 0x10),
                       d3 = g.ldu64(from + k + 0x18);
        g.stu64(to + k, d0);
        g.stu64(to + k + 8, d1);
        g.stu64(to + k + 0x10, d2);
        g.stu64(to + k + 0x18, d3);
    }
    g.st32(to + 0x180, g.ld32(from + 0x180));
    ret(ctx, 1);
}
