// 0x1F5DD0 Main_1F5DD0(argc, argv): the game's main(). Runs the static constructors (0x1F6960, __main), keeps argc / argv
// at 0x700040 / 0x700044 and sets the root path (0x205CE0): "cdrom0:\" (0x6A2B88), unless the game was started
// as "atfile...,<path>" (argv[0] starting with "atfile", 0x6A2B98; 0x317358 strncmp), when argv[0] is cut after its
// first ',' and used. Then 0x1F5BF0 and 0x1F3560(0), and the startup check 0x1D8A10(0, 0, 0x40000, {0x200, 0x1C0,
// 0x20, 0x203}, 0x10, 0); when that fails returns 0. Otherwise 0x2315C8(1), 0x2315D8(1), 0x1522A0() and then the
// main loop for ever: 0x1F5D00(), 0x1D7DD8().
// 0x50-byte frame: the 16-byte block at +0, ra +0x20, s1 +0x30, s0 +0x40 (128-bit saves).
// Tested in the kit in jump-out mode (JUMPOUT=1, decomp-0900/JUMPOUT.md) (JUMPOUT_NORET=0x1D7DD8 stops it in the main loop): 4,000 cases match up to the point
// where it jumps out or calls something that never returns, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x1F5DD0, Main_1F5DD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto lq = [&](int r, uint32_t a) {
        const uint64_t w[2] = {g.ld64(a), g.ld64(a + 8u)};
        std::memcpy(&ctx->r[r], w, 16);
    };
    const auto sq = [&](int r, uint32_t a) {
        uint64_t w[2];
        std::memcpy(w, &ctx->r[r], 16);
        g.st64(a, w[0]);
        g.st64(a + 8u, w[1]);
    };
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    sq(16, sp + 0x40u);
    sq(17, sp + 0x30u);
    g.st64(sp + 0x20u, reg64(ctx, 31));
    const uint32_t argc = arg(ctx, 0), argv = arg(ctx, 1);
    setReg64(ctx, 16, reg64(ctx, 4));
    setReg64(ctx, 17, reg64(ctx, 5));
    call(rdram, ctx, runtime, 0x1F6960u); // __main: static constructors
    g.st32(0x700040u, argc);
    g.st32(0x700044u, argv);
    bool own = false;
    if (argc != 0)
    {
        if (call(rdram, ctx, runtime, 0x317358u, {g.ld32(argv), 0x6A2B98u, 6u}) == 0) // strncmp(argv[0], "atfile", 6)
        {
            uint32_t p = g.ld32(argv);
            if (static_cast<int8_t>(g.ld8(p)) != ',')
            {
                ++p;
                while (static_cast<int8_t>(g.ld8(p)) != ',')
                    ++p;
            }
            g.st8(p + 1u, 0u); // keep "atfile...," up to and including the first ','
            call(rdram, ctx, runtime, 0x205CE0u, {g.ld32(argv)});
            own = true;
        }
    }
    if (!own)
        call(rdram, ctx, runtime, 0x205CE0u, {0x6A2B88u}); // "cdrom0:\"
    call(rdram, ctx, runtime, 0x1F5BF0u);
    call(rdram, ctx, runtime, 0x1F3560u, {0u});
    g.st32(sp + 8u, 0x20u);
    g.st32(sp + 0xCu, 0x203u);
    g.st32(sp + 0u, 0x200u);
    g.st32(sp + 4u, 0x1C0u);
    setReg(ctx, 2, 0x200u);
    setReg(ctx, 3, 0x1C0u);
    const uint32_t ok = call(rdram, ctx, runtime, 0x1D8A10u, {0u, 0u, 0x40000u, sp, 0x10u, 0u});
    lq(16, sp + 0x40u);
    if (ok == 0)
    {
        lq(17, sp + 0x30u);
        setReg64(ctx, 31, g.ld64(sp + 0x20u));
        return ret(ctx, 0u);
    }
    call(rdram, ctx, runtime, 0x2315C8u, {1u});
    call(rdram, ctx, runtime, 0x2315D8u, {1u});
    call(rdram, ctx, runtime, 0x1522A0u);
    for (;;)
    {
        call(rdram, ctx, runtime, 0x1F5D00u);
        call(rdram, ctx, runtime, 0x1D7DD8u);
    }
}
