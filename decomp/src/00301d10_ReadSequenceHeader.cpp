// 0x301D10 ReadSequenceHeader (dec): +0xE8 = 0; 32 bits (0x300488): horizontal / vertical size (+0x134 / +0x138, an error 0x2FDD70 from
// 2801 lines); 30 more: bit rate (+0x144) and vbv size (+0x148); the intra and non-intra matrix flags (+0x850 / +0x854):
// set, SETIQ reads the matrix from the stream, else the default one at 0x686800 / 0x686840 goes to the IPU by DMA
// around the input callback's 2 / 3 messages (0x2F99A8); then the extensions (0x3025F8) and 0x3019F8(+0x868)
#include "decomp_d.h"

PS2X_DECOMP(0x301D10, ReadSequenceHeader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t scratch = frame.at(0);
    auto loadDefault = [&](uint32_t table, uint32_t cmd) { // the default matrix: by DMA to the IPU, then SETIQ
        g.st32(scratch, 2);
        jal(rdram, ctx, runtime, 0x2F99A8u, {g.ld32(dec + 0x868), scratch});
        jal(rdram, ctx, runtime, 0x3027C8u, {dec});
        g.st32(0x10002000u, 0); // BCLR
        jal(rdram, ctx, runtime, 0x3027C8u, {dec});
        jal(rdram, ctx, runtime, 0x326E90u);
        const uint64_t wasOn = reg64(ctx, 2);
        g.st32(0x1000B410u, table & 0x0FFFFFFFu);
        g.st32(0x1000B420u, 4);
        g.st32(0x1000B400u, 0x101);
        setReg(ctx, 4, 0x101);
        setReg(ctx, 5, 0x1000B420u);
        if (wasOn != 0)
            jal(rdram, ctx, runtime, 0x326EE0u);
        g.st32(0x10002000u, cmd);
        g.st32(dec + 0x82C, 0x50000000u);
        g.st32(dec + 0x828, 1);
        jal(rdram, ctx, runtime, 0x3027C8u, {dec});
        g.st32(scratch, 3);
        jal(rdram, ctx, runtime, 0x2F99A8u, {g.ld32(dec + 0x868), scratch});
    };
    auto loadStream = [&](uint32_t cmd) { // the matrix follows in the stream: SETIQ reads it
        jal(rdram, ctx, runtime, 0x3027C8u, {dec});
        g.st32(0x10002000u, cmd);
        g.st32(dec + 0x82C, 0x50000000u);
        g.st32(dec + 0x828, 1);
        jal(rdram, ctx, runtime, 0x3027C8u, {dec, 1});
    };
    g.st32(dec + 0xE8, 0);
    const uint32_t size = jal(rdram, ctx, runtime, 0x300488u, {dec, 0x20});
    const uint32_t height = (size >> 8) & 0xFFF;
    g.st32(dec + 0x134, size >> 20);
    g.st32(dec + 0x138, height);
    if (static_cast<int32_t>(height) >= 0xAF1)
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0968u});
    const uint32_t rate = jal(rdram, ctx, runtime, 0x300488u, {dec, 0x1E});
    g.st32(dec + 0x144, rate >> 12);
    g.st32(dec + 0x148, (rate >> 1) & 0x3FF);
    jal(rdram, ctx, runtime, 0x300488u, {dec, 1});
    uint64_t flag = reg64(ctx, 2);
    g.st32(dec + 0x850, static_cast<uint32_t>(flag));
    if (flag != 0)
        loadStream(0x50000000u);
    else
        loadDefault(0x686800u, 0x50000000u);
    jal(rdram, ctx, runtime, 0x300488u, {dec, 1});
    flag = reg64(ctx, 2);
    g.st32(dec + 0x854, static_cast<uint32_t>(flag));
    if (flag != 0)
        loadStream(0x58000000u);
    else
        loadDefault(0x686840u, 0x58000000u);
    jal(rdram, ctx, runtime, 0x3025F8u, {dec});
    jal(rdram, ctx, runtime, 0x3019F8u, {g.ld32(dec + 0x868)});
    retVoid(ctx);
}
