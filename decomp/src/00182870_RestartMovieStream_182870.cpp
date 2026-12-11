// 0x182870 RestartMovieStream(): stops the movie's IOP stream (StopMcStream_181530 on 0x6BFAF8, [0x6BFAF0] = 0),
// resets the video decoder 0x6BFAA8 (ResetVideoDecoder) and starts the stream again (0x182F78). The ring pointers
// [0x6BFA84] / [0x6BFA88] / [0x6BFA8C] go back to the base [0x6BFA80] (+0x10), and the decoder is fed until it takes
// nothing more: whenever the buffered count [0x6C3B80] is 0 a 0x4000-byte block is read into 0x6BFB80
// (ReadAsync_182ED0, again until it answers bytes), and the decoder (Call2FD6C8Defaults 0x2FDAA8) takes what it can
// from the buffer (from 0x6BFB80 after a read, else 0x6C3B80 - count), which is subtracted from the count.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x182870, RestartMovieStream, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const int saves[6][2] = {{17, 0x40}, {18, 0x30}, {19, 0x20}, {20, 0x10}, {16, 0x50}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4], &t1 = r[5];
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    constexpr uint32_t kDecoder = 0x6BFAA8u, kBlock = 0x6BFB80u, kCount = 0x6C3B80u;
    reload();

    a0 = 0x6BFAF8u;
    g.st32(0x6BFAF0u, 0u);
    callAt(0x181530u); // StopMcStream_181530
    a0 = kDecoder;
    callAt(0x2F98C8u); // ResetVideoDecoder
    callAt(0x182F78u); // StartOrStepStream_182F78
    const uint32_t base = g.ld32(0x6BFA80u);
    t0 = t1 = a0 = a3 = 0x6C0000u;
    a1 = sext(base);
    a2 = sext(base + 0x10u);
    g.st32(0x6BFA88u, base);
    g.st32(0x6BFA8Cu, base + 0x10u);
    g.st32(0x6BFA84u, base + 0x10u);
    g.st32(0x6C3B84u, 0u);
    g.st32(kCount, 0u);
    for (;;)
    {
        const uint32_t count = g.ld32(kCount);
        a1 = sext(kCount - count);
        if (count == 0) // read a block
        {
            uint32_t got;
            do
            {
                a0 = kBlock;
                a1 = 0x4000u;
                got = callAt(0x182ED0u); // ReadAsync_182ED0
                g.st32(kCount, got);
            } while (got == 0);
            a1 = kBlock;
        }
        a2 = sext(g.ld32(kCount));
        a0 = kDecoder;
        const uint32_t taken = callAt(0x2FDAA8u); // Call2FD6C8Defaults
        g.st32(kCount, g.ld32(kCount) - taken);
        if (taken == 0)
            break;
    }

    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    retVoid(ctx);
}
