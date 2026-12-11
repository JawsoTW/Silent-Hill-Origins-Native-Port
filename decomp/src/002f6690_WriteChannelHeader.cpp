// 0x2F6690 WriteChannelHeader (i): fills the sector buffer 0x720CC0 with 0xFF (0x800 bytes, memset 0x3124F4), copies channel i's 0x184-byte entry of
// the table at 0x686340 into it and writes it (0x2F7B20(i, 0x720CC0, 0, 1)); returns whether that returned nonzero
#include "decomp_d.h"

PS2X_DECOMP(0x2F6690, WriteChannelHeader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t i = arg(ctx, 0), to = 0x720CC0u;
    jal(rdram, ctx, runtime, 0x3124F4u, {to, 0xFFu, 0x800u});
    const uint32_t from = i * 0x184u + 0x686340u;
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
    jal(rdram, ctx, runtime, 0x2F7B20u, {i, to, 0u, 1u});
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
