// 0x2F91C8 MpegPickOutputPicture (dec, keep) (libmpeg, leaf): with picture structure s (+0x184) and type t (+0x160): a B picture (3) shows the
// current frames (+0x1D4 / +0x1E4 / +0x1F4 to +0x1D0 / +0x1E0 / +0x1F0), drops the skip flags (+0xFC, +0x1B8, +0x1B4)
// once +0xB4 + +0xB8 reaches 2 (frame) or 4, clears the three frames' ready words (+0x28) when no flag is left, and is
// done (1) when the needed fields are ready; other pictures swap the frame pairs (unless keep) and show the older ones;
// the chosen output (by s: +0x1E0, +0x1F0, +0x1D0; none: address 0) gets ready = 0 and the picture's times (+0x838,
// +0x840), type, structure and the 13 header words; returns 1 when a whole picture is ready, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2F91C8, MpegPickOutputPicture, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0), keep = arg(ctx, 1);
    uint32_t structure = g.ld32(dec + 0x184);
    const uint32_t type = g.ld32(dec + 0x160);
    const int32_t fields = structure == 3 ? 2 : 4;
    uint32_t done = 0;
    auto ready = [&](uint32_t frameAt) { return g.ld32(g.ld32(dec + frameAt) + 0x28); };
    if (type == 3)
    {
        const int32_t sum = static_cast<int32_t>(g.ld32(dec + 0xB4) + g.ld32(dec + 0xB8));
        g.st32(dec + 0x1D0, g.ld32(dec + 0x1D4));
        g.st32(dec + 0x1E0, g.ld32(dec + 0x1E4));
        g.st32(dec + 0x1F0, g.ld32(dec + 0x1F4));
        if (!(sum < fields))
        {
            g.st32(dec + 0xFC, 0);
            g.st32(dec + 0x1B8, 0);
            g.st32(dec + 0x1B4, 0);
        }
        if ((g.ld32(dec + 0xFC) == 0 && g.ld32(dec + 0x1B8) == 0) || g.ld32(dec + 0x1B4) != 0)
            g.st32(dec + 0xFC, 0);
        else
        {
            g.st32(g.ld32(dec + 0x1C8) + 0x28, 0);
            g.st32(g.ld32(dec + 0x1D8) + 0x28, 0);
            g.st32(g.ld32(dec + 0x1E8) + 0x28, 0);
            structure = g.ld32(dec + 0x184);
            g.st32(dec + 0xFC, 0);
        }
        g.st32(dec + 0x1B8, 0);
        uint32_t other = 0;
        bool check = true;
        if (structure == 3)
        {
            if (ready(0x1C8) != 1 && g.ld32(dec + 0x1B4) == 0)
                check = false;
            other = 0x1CC;
        }
        else
        {
            if (!(ready(0x1D8) == 1 && ready(0x1E8) == 1) && g.ld32(dec + 0x1B4) == 0)
                check = false;
            else if (ready(0x1DC) != 1)
                check = false;
            other = 0x1EC;
        }
        if (check)
            done = ready(other) == 1 ? 1u : 0u;
    }
    else
    {
        if (keep == 0)
        {
            const uint32_t y = g.ld32(dec + 0x1C8), yOld = g.ld32(dec + 0x1CC);
            g.st32(dec + 0x1CC, y);
            const uint32_t u = g.ld32(dec + 0x1D8), uOld = g.ld32(dec + 0x1DC);
            g.st32(dec + 0x1DC, u);
            const uint32_t v = g.ld32(dec + 0x1E8), vOld = g.ld32(dec + 0x1EC);
            g.st32(dec + 0x1C8, yOld);
            g.st32(dec + 0x1D8, uOld);
            g.st32(dec + 0x1E8, vOld);
            g.st32(dec + 0x1EC, v);
        }
        const uint32_t y = g.ld32(dec + 0x1CC), u = g.ld32(dec + 0x1DC), v = g.ld32(dec + 0x1EC);
        g.st32(dec + 0x1D0, y);
        g.st32(dec + 0x1E0, u);
        g.st32(dec + 0x1F0, v);
        if (structure == 3)
        {
            if (type != 2)
                done = 1;
            else if (g.ld32(g.ld32(dec + 0x1C8) + 0x28) == 1)
                done = 1;
        }
        else
        {
            const uint32_t field = structure != 1 ? u : v;
            if (type != 2)
                done = 1;
            else if (keep != 0 && g.ld32(field + 0x28) == 1)
                done = 1;
            else if (ready(0x1D8) == 1 && ready(0x1E8) == 1)
                done = 1;
        }
    }
    uint32_t out = 0;
    if (structure == 2)
        out = g.ld32(dec + 0x1F0);
    else if (static_cast<int32_t>(structure) < 3 ? structure == 1 : structure == 3)
        out = g.ld32(dec + (structure == 1 ? 0x1E0 : 0x1D0));
    g.st32(out + 0x28, 0); // no output frame for an odd structure: the game writes at address 0x28
    g.st64(out + 0x18, g.ld64(dec + 0x838));
    g.st32(out + 0x2C, g.ld32(dec + 0x160));
    g.st64(out + 0x20, g.ld64(dec + 0x840));
    g.st32(out + 0x30, g.ld32(dec + 0x184));
    g.st32(out + 0x34, g.ld32(dec + 0x14C));
    g.st32(out + 0x38, g.ld32(dec + 0x198));
    g.st32(out + 0x3C, g.ld32(dec + 0x188));
    g.st32(out + 0x40, g.ld32(dec + 0x194));
    g.st32(out + 0x44, g.ld32(dec + 0x19C));
    g.st32(out + 0x48, g.ld32(dec + 0x1A0));
    g.st32(out + 0x4C, g.ld32(dec + 0x1A4));
    g.st32(out + 0x50, g.ld32(dec + 0x1A8));
    g.st32(out + 0x54, g.ld32(dec + 0x1AC));
    g.st32(out + 0x58, g.ld32(dec + 0x1B0));
    g.st32(out + 0x5C, g.ld32(dec + 0x158));
    g.st32(out + 0x60, g.ld32(dec + 0x15C));
    ret(ctx, done);
}
