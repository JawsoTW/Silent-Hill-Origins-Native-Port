// 0x2FE6A0 SetupMacroblock (dec, address, motion, flags, kind): row and column of the macroblock (address / and % the width +0x13C);
// intra (flags & 1) waits for the IPU (bit 8 of 0x1000D400) and marks the current slot (+0x820, 0x140 bytes each from +0x6C8) not
// predicted; else kinds 1-3 form the prediction (0x2FDF98 with the column and row in pixels, the caller's t0-t3 passed on), wait,
// and finish it (0x300948), marking the slot predicted; another kind is an error (0x2FDDC8 with 0x6B0810, +0x12C = 1, returns 0); then
// the slot gets the motion type (when 1 and flags & 2), intra, and its output address in the current frame ([+0x1D0], or [+0x1F0] /
// [+0x1E0] by the picture structure +0x184) at (column * stride + row) * 0x180; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2FE6A0, SetupMacroblock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t dec = arg(ctx, 0), motion = arg(ctx, 2), flags = arg(ctx, 3), kind = arg(ctx, 4);
    const int32_t address = static_cast<int32_t>(arg(ctx, 1)), width = static_cast<int32_t>(g.ld32(dec + 0x13C));
    // div: PS2RECOMP-QUIRK: by 0 gives lo = dividend < 0 ? 1 : -1 and hi = dividend, and the game's break 7 goes to
    // handleBreak and the game keeps going; on the PS2 the break traps first.
    int32_t row, column;
    if (width == 0)
    {
        runtime->handleBreak(rdram, ctx);
        row = address < 0 ? 1 : -1;
        column = address;
    }
    else if (width == -1 && address == INT32_MIN)
        row = address, column = 0;
    else
        row = address / width, column = address % width;
    const uint32_t intra = flags & 1;
    const auto slot = [&](uint32_t field) { return dec + field + g.ld32(dec + 0x820) * 0x140; };
    const auto waitIpu = [&] {
        while ((g.ld32(0x1000D400u) >> 8) & 1)
        {
            pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
        }
    };
    if (intra)
    {
        const uint32_t current = slot(0x6D8);
        waitIpu();
        g.st32(current, 0);
    }
    else if (kind - 1 < 3)
    {
        jal(rdram, ctx, runtime, 0x2FDF98u, {dec, static_cast<uint32_t>(column) << 4, static_cast<uint32_t>(row) << 4, flags});
        waitIpu();
        jal(rdram, ctx, runtime, 0x300948u, {dec});
        g.st32(slot(0x6D8), 1);
    }
    else
    {
        jal(rdram, ctx, runtime, 0x2FDDC8u, {dec, 0x6B0810u, kind});
        g.st32(dec + 0x12C, 1);
        ret(ctx, 0);
        return;
    }
    g.st32(slot(0x6D4), motion == 1 && (flags & 2) ? motion : 0);
    g.st32(slot(0x6D0), intra);
    const uint32_t structure = g.ld32(dec + 0x184);
    const uint32_t picture = structure == 3 ? g.ld32(dec + 0x1D0) : structure == 2 ? g.ld32(dec + 0x1F0) : g.ld32(dec + 0x1E0);
    g.st32(slot(0x6C8), g.ld32(picture) + (static_cast<uint32_t>(column) * g.ld32(picture + 0x10) + static_cast<uint32_t>(row)) * 0x180);
    ret(ctx, 1);
}
