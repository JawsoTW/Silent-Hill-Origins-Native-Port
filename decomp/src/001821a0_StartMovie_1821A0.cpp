// 0x1821A0 StartMovie_1821A0(name, mode): opens the movie (func_182BB0 (0x182BB0)(name, 0)); when it opens, allocates
// the decoder buffers with memalign(0x40, size) (0x315168), adding each size to the total 0x338A14: the mpeg work
// area (0xFE800 -> 0x3389FC), 0xE0000 -> 0x6BFAA0, 0x30000 -> 0x6BFA80, 0xC000 -> 0x6BFA94, plus the small
// buffers Query324BB8Small (0x3266B0)(0x6000) -> 0x6BFA90 and (0x800) -> 0x6BFA9C with 0x800 -> 0x6BFA98 between.
// Clears 0x338A0C, runs func_2F97B8, sets up the stream (InitStream_181320 (0x181320) at 0x6BFAF8 with those
// buffers), clears 0x6BFAF0, creates the decoder at 0x6BFAA8 (sceMpegCreate 0x2F8D10), sets its packet handlers
// (SetTexturePacket 0x2FDAC8: kinds 0 / 2 -> 0x181EA8 / 0x182990) and callbacks (SetEntry2F9960: 1 / 4 / 0 ->
// 0x181FE0 / 0x182A68 / 0x182B70), points the frame ring (0x6BFA84 / 0x6BFA88 / 0x6BFA8C) at the 0x30000 block,
// stores mode in 0x338A04 and 5 in 0x338A08. Then feeds the decoder: reads 0x4000 bytes into 0x6BFB80 (ReadAsync
// 0x182ED0, until it answers) whenever the pending count 0x6C3B80 is empty and passes them on (Call2FD6C8Defaults
// 0x2FDAA8) until it takes none. Returns the work area 0x3389FC.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1821A0, StartMovie_1821A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mode = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    const uint32_t workArea = 0x3389FCu, total = 0x338A14u;
    const uint32_t mpeg = 0x6BFAA8u, readBuffer = 0x6BFB80u, pending = 0x6C3B80u;

    setReg(ctx, 5, 0); // a0 still holds the name
    if (call(rdram, ctx, runtime, 0x182BB0u) == 0)
        return ret(ctx, g.ld32(workArea));
    // memalign(0x40, size), counted in the total
    const auto alloc = [&](uint32_t size) {
        const uint32_t block = call(rdram, ctx, runtime, 0x315168u, {0x40, size});
        return block;
    };
    uint32_t block = alloc(0xFE800);
    g.st32(total, g.ld32(total) + 0xFE800);
    g.st32(workArea, block);
    block = alloc(0xE0000);
    g.st32(0x6BFAA0u, block);
    g.st32(total, g.ld32(total) + 0xE0000);
    block = alloc(0x30000);
    g.st32(0x6BFA80u, block);
    g.st32(total, g.ld32(total) + 0x30000);
    block = alloc(0xC000);
    g.st32(0x6BFA94u, block);
    g.st32(total, g.ld32(total) + 0xC000);
    g.st32(0x6BFA90u, call(rdram, ctx, runtime, 0x3266B0u, {0x6000}));
    block = alloc(0x800);
    g.st32(0x6BFA98u, block);
    g.st32(total, g.ld32(total) + 0x800);
    g.st32(0x6BFA9Cu, call(rdram, ctx, runtime, 0x3266B0u, {0x800}));
    g.st32(0x338A0Cu, 0);
    call(rdram, ctx, runtime, 0x2F97B8u);

    // InitStream_181320(stream, 0xC000 block, 0xC000, 0x6000 block, 0x6000, 0x800 block, 0x800 block, 0x800)
    setReg(ctx, 8, 0x6000);
    setReg(ctx, 9, g.ld32(0x6BFA98u));
    setReg(ctx, 10, g.ld32(0x6BFA9Cu));
    setReg(ctx, 11, 0x800);
    call(rdram, ctx, runtime, 0x181320u, {0x6BFAF8u, g.ld32(0x6BFA94u), 0xC000, g.ld32(0x6BFA90u)});
    g.st32(0x6BFAF0u, 0);
    call(rdram, ctx, runtime, 0x2F8D10u, {mpeg, g.ld32(workArea), 0xFE800}); // sceMpegCreate
    setReg(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x2FDAC8u, {mpeg, 0, 0, 0x181EA8u});
    setReg(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x2FDAC8u, {mpeg, 2, 0, 0x182990u});
    call(rdram, ctx, runtime, 0x2F9960u, {mpeg, 1, 0x181FE0u, 0});
    call(rdram, ctx, runtime, 0x2F9960u, {mpeg, 4, 0x182A68u, 0});
    call(rdram, ctx, runtime, 0x2F9960u, {mpeg, 0, 0x182B70u, 0});

    const uint32_t frames = g.ld32(0x6BFA80u);
    g.st32(0x6BFA88u, frames);
    g.st32(0x6BFA8Cu, frames + 0x10);
    g.st32(0x338A04u, mode);
    g.st32(0x338A08u, 5);
    g.st32(0x6BFA84u, frames + 0x10);
    g.st32(pending + 4, 0);
    g.st32(pending, 0);
    // the lui / address registers the stores above leave, as the first read sees them
    setReg(ctx, 6, 0x6C0000u);
    setReg(ctx, 7, 0x340000u);
    setReg(ctx, 8, 0x340000u);
    setReg(ctx, 9, frames + 0x10);
    setReg(ctx, 10, 0x6C0000u);
    setReg(ctx, 11, 0x6C0000u);

    uint32_t taken;
    do
    {
        uint32_t data;
        if (g.ld32(pending) == 0)
        {
            uint32_t got;
            do
            {
                got = call(rdram, ctx, runtime, 0x182ED0u, {readBuffer, 0x4000});
                g.st32(pending, got);
            } while (got == 0);
            data = readBuffer;
        }
        else
            data = pending - g.ld32(pending);
        taken = call(rdram, ctx, runtime, 0x2FDAA8u, {mpeg, data, g.ld32(pending)});
        g.st32(pending, g.ld32(pending) - taken);
    } while (taken != 0);
    ret(ctx, g.ld32(workArea));
}
