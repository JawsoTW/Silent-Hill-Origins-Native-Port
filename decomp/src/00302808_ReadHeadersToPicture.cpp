// 0x302808 ReadHeadersToPicture(dec): the MPEG video reader's header loop. Until the decoder stops (+0x878 set: -1),
// it goes to the next byte (0x302968), skips bytes (0x302800(dec, 8)) until the next 24 bits (0x300570(dec, 0x18))
// are the start code prefix 1 or the decoder stops, then reads the 32-bit start code (0x300488(dec, 0x20)):
// a sequence header 0x1B3 (0x301D10) or a GOP 0x1B8 (0x301FC0) is read and the loop goes on; the sequence end 0x1B7
// returns 0; a picture 0x100 is read (0x302060), its time stamp is asked for (0x2F99A8(+0x868, {5, -1, -1}) and the
// two 64-bit stamps stored at +0x840 / +0x838), and the picture type +0x160 is returned. Other codes are skipped.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x302808, ReadHeadersToPicture, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0); // the stamp request {kind, pts, dts} at +0 / +8 / +0x10
    const uint32_t dec = arg(ctx, 0);
    // the game keeps these constants in s1-s7 (put back on return)
    const uint64_t saved[7] = {reg64(ctx, 17), reg64(ctx, 18), reg64(ctx, 19), reg64(ctx, 20), reg64(ctx, 21),
                               reg64(ctx, 22), reg64(ctx, 23)};
    auto done = [&](uint32_t v0) {
        for (int i = 0; i < 7; ++i)
            setReg64(ctx, 17 + i, saved[i]);
        ret(ctx, v0);
    };
    setReg(ctx, 17, 1);
    setReg(ctx, 18, 0xFFFFFFFFu);
    setReg(ctx, 19, 0x1B8u);
    setReg(ctx, 20, 0x1B7u);
    setReg(ctx, 21, 0x100u);
    setReg(ctx, 22, 5);
    setReg(ctx, 23, 0x1B3u);
    for (;;)
    {
        if (g.ld32(dec + 0x878u) != 0)
            return done(0xFFFFFFFFu);
        call(rdram, ctx, runtime, 0x302968u, {dec}); // byte align
        while (call(rdram, ctx, runtime, 0x300570u, {dec, 0x18u}) != 1 && g.ld32(dec + 0x878u) == 0)
            call(rdram, ctx, runtime, 0x302800u, {dec, 8u}); // skip a byte
        const uint32_t code = call(rdram, ctx, runtime, 0x300488u, {dec, 0x20u});
        if (code == 0x1B3u)
            call(rdram, ctx, runtime, 0x301D10u, {dec}); // sequence header
        else if (code == 0x1B8u)
            call(rdram, ctx, runtime, 0x301FC0u, {dec}); // group of pictures
        else if (code == 0x1B7u)
            return done(0); // sequence end
        else if (code == 0x100u)
        {
            call(rdram, ctx, runtime, 0x302060u, {dec}); // picture header
            const uint32_t request = frame.at(0);
            g.st32(request, 5);
            g.st64(request + 0x10u, ~0ull);
            g.st64(request + 8u, ~0ull);
            call(rdram, ctx, runtime, 0x2F99A8u, {g.ld32(dec + 0x868u), request});
            const uint64_t dts = g.ld64(request + 0x10u), pts = g.ld64(request + 8u);
            g.st64(dec + 0x840u, dts);
            g.st64(dec + 0x838u, pts);
            return done(g.ld32(dec + 0x160u));
        }
    }
}
