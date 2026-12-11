// 0x2EA8F0 InitStreaming(stream, unused, desc): resets the streaming globals (gp-0x6F68 / -0x6F64 / -0x6F74 = 0,
// gp-0x7350 = s = stream +0x40) and state (s +0x1380 / +0x1398 / +0x1384 / +0x1390 / +0x1394 = 0; +0x660 = 0xFFFF,
// +0x13A0 = desc +0, +0x664 = 1; +0x13D8 / +0x1370 / +0xCF0 / +0x670 and +0x630..+0x654 = 0), copies the 0x30 bytes at
// 0x6AFEE8 to the frame, sets gp-0x6F78 from desc +4 (bit 0) and desc +8 (bit 1) and clears the 48 words at 0x70E5C0
// and 48 bytes at stream +0x640. With either bit 0x2EAD20(stream, frame) runs. Then 0x2E8A50(0x2EA470, s, 0x16) and
// the IOP side is started: command 0x11 (t2 = s +0x13A0, t3 = gp-0x6F78) waiting (0x3215A0(0)) for gp-0x7368, command
// 0x13 after gp-0x7370 / -0x736C = -1 waiting for either to change, then s +0x13A4 = 0, 0x321B90(stream +0xD40,
// stream +0x13BF) and command 0x15 (t2 = stream +0xD40) waiting for s +0x13A4 (each RwaRPCTransfer 0x2E8E00).
// Last 0x2ED8B0(), 0x2ED850(0x1C0000 / 0x1E0000, 0x20000) for bits 0 / 1, the byte gp-0x7348 = 0 and s +0x1380 = 1.
// Returns stream. 0x90-byte frame: the copy +0, ra +0x30, s4..s0 +0x40..+0x80. Reached only through a pointer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2EA8F0, InitStreaming, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t streamReg = reg64(ctx, 4);
    const uint32_t desc = reg(ctx, 6), gp = reg(ctx, 28);
    Frame f(ctx, 0x90);
    const uint32_t sp = f.at(0);
    uint64_t saved[10]; // s0-s4
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[5] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u};
    const uint32_t stream = static_cast<uint32_t>(streamReg), s = stream + 0x40u;
    g.st32(gp - 0x6F68u, 0);
    g.st64(sp + 0x60u, saved[4]);
    g.st64(sp + 0x68u, saved[5]);
    g.st64(sp + 0x70u, saved[2]);
    g.st64(sp + 0x78u, saved[3]);
    g.st32(gp - 0x6F64u, 0);
    g.st64(sp + 0x80u, saved[0]);
    g.st64(sp + 0x88u, saved[1]);
    g.st64(sp + 0x50u, saved[6]);
    g.st64(sp + 0x58u, saved[7]);
    g.st64(sp + 0x40u, saved[8]);
    g.st64(sp + 0x48u, saved[9]);
    g.st64(sp + 0x30u, reg64(ctx, 31));
    setReg64(ctx, 18, streamReg);
    setReg(ctx, 17, s);
    g.st32(gp - 0x7350u, s);
    g.st32(gp - 0x6F74u, 0);
    for (uint32_t off : {0x1380u, 0x1398u, 0x1384u, 0x1390u, 0x1394u})
        g.st32(s + off, 0);
    const uint32_t from = 0x6AFEE8u;
    uint64_t last[3] = {};
    for (uint32_t half = 0; half < 0x30u; half += 0x18u)
    {
        uint8_t b[0x18];
        for (uint32_t i = 0; i < 0x18u; ++i)
            b[i] = g.ld8(from + half + i);
        for (uint32_t i = 0; i < 0x18u; ++i)
            g.st8(sp + half + i, b[i]);
        std::memcpy(last, b, sizeof b);
    }
    g.st32(s + 0x660u, 0xFFFFu);
    g.st32(s + 0x13A0u, g.ld32(desc));
    g.st32(s + 0x664u, 1);
    for (uint32_t off : {0x13D8u, 0x1370u, 0xCF0u, 0x670u, 0x634u, 0x630u, 0x63Cu, 0x638u, 0x644u, 0x640u, 0x64Cu,
                         0x648u, 0x654u, 0x650u})
        g.st32(s + off, 0);
    g.st32(gp - 0x6F78u, 0);
    if (g.ld32(desc + 4u) != 0)
        g.st32(gp - 0x6F78u, 1);
    if (g.ld32(desc + 8u) != 0)
        g.st32(gp - 0x6F78u, g.ld32(gp - 0x6F78u) | 2u);
    setReg(ctx, 19, stream + 0xD40u);
    setReg(ctx, 20, stream + 0x13BFu);
    for (uint32_t i = 0; i < 0x30u; ++i)
    {
        g.st32(0x70E5C0u + i * 4u, 0);
        g.st8(stream + 0x640u + i, 0);
    }
    setReg64(ctx, 7, last[1]);
    setReg64(ctx, 8, last[2]);
    setReg(ctx, 9, from);
    if (g.ld32(gp - 0x6F78u) != 0)
    {
        setReg64(ctx, 4, streamReg);
        setReg64(ctx, 5, reg64(ctx, 29));
        call(rdram, ctx, runtime, 0x2EAD20u);
    }
    setReg(ctx, 4, 0x2EA470u);
    setReg(ctx, 5, s);
    setReg(ctx, 6, 0x16u);
    call(rdram, ctx, runtime, 0x2E8A50u);
    const auto transfer = [&](uint32_t command, uint32_t t2, uint32_t t3) {
        setReg(ctx, 4, 0);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, command);
        setReg(ctx, 8, 0);
        setReg(ctx, 9, 0);
        setReg(ctx, 10, t2);
        setReg(ctx, 11, t3);
        call(rdram, ctx, runtime, 0x2E8E00u);
    };
    const auto wait = [&]() {
        setReg(ctx, 4, 0);
        call(rdram, ctx, runtime, 0x3215A0u);
    };
    {
        const uint32_t t2 = g.ld32(s + 0x13A0u), t3 = g.ld32(gp - 0x6F78u);
        g.st32(gp - 0x7368u, 0);
        transfer(0x11u, t2, t3);
    }
    while (g.ld32(gp - 0x7368u) == 0)
        wait();
    setReg(ctx, 16, 0xFFFFFFFFu);
    g.st32(gp - 0x7370u, 0xFFFFFFFFu);
    g.st32(gp - 0x736Cu, 0xFFFFFFFFu);
    transfer(0x13u, 0, 0);
    while (g.ld32(gp - 0x7370u) == 0xFFFFFFFFu && g.ld32(gp - 0x736Cu) == 0xFFFFFFFFu)
        wait();
    g.st32(s + 0x13A4u, 0);
    setReg(ctx, 4, stream + 0xD40u);
    setReg(ctx, 5, stream + 0x13BFu);
    call(rdram, ctx, runtime, 0x321B90u);
    transfer(0x15u, stream + 0xD40u, 0);
    while (g.ld32(s + 0x13A4u) == 0)
        wait();
    call(rdram, ctx, runtime, 0x2ED8B0u);
    setReg(ctx, 4, 0x1C0000u);
    if ((g.ld32(gp - 0x6F78u) & 1u) != 0)
    {
        setReg(ctx, 5, 0x20000u);
        call(rdram, ctx, runtime, 0x2ED850u);
    }
    setReg(ctx, 4, 0x1E0000u);
    if ((g.ld32(gp - 0x6F78u) & 2u) != 0)
    {
        setReg(ctx, 5, 0x20000u);
        call(rdram, ctx, runtime, 0x2ED850u);
    }
    g.st8(gp - 0x7348u, 0);
    g.st32(s + 0x1380u, 1);
    setReg64(ctx, 2, streamReg);
    for (int i = 0; i < 5; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp + 0x30u));
    retVoid(ctx);
}
