// TESTED in the never-return (jump-out) mode of kit decomp-0900 (JUMPOUT=1, END_FIX 0x20DA68=0x20DA98,
// JUMPOUT_NORET 0x1F6980): 4000 cases, 0 differ, compared at the exit call (registers, memory, calls, live frame).
// The ordinary kit cannot run it: after exit(1) the recompiled code runs on into 0x20DA98 and loops.
// 0x20DA68 JpegErrorExit(cinfo): libjpeg's error_exit (method +0 of JpegStdError's manager): the manager's
// output_message (cinfo->err +0x8) shows the message, jpeg_destroy 0x21C0E0(cinfo), then exit 0x1F6980(1).
// exit never comes back; the game's code just runs on into JpegOutputMessage below it (0x20DA98) - see the note.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20DA68, JpegErrorExit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t cinfo = arg(ctx, 0);
    auto spill = [&](uint32_t at, int r) { // sq: the whole 128-bit register, as the game saves it
        std::memcpy(rdram + (ps2xRamOff9711(at)), &ctx->r[r], 16);
    };
    spill(frame.at(0x10), 16);
    g.st64(frame.at(0), reg64(ctx, 31)); // sd ra
    setReg64(ctx, 16, reg64(ctx, 4)); // s0 = cinfo (the game keeps it there; it is never given back)
    call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 8u), {cinfo});
    call(rdram, ctx, runtime, 0x21C0E0u, {cinfo});
    call(rdram, ctx, runtime, 0x1F6980u, {1u});
}
