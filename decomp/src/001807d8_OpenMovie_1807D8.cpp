// 0x1807D8 OpenMovie_1807D8(player, name, arg): unless 0x338A30 is set (returns 0), builds the movie path and opens
// it. The folder is "%c/" of name[0] (sprintf (0x313F10) into an 8-byte buffer that starts as the byte 0x697E08); it
// stores arg in player+0xC, clears +0x20, stops the sound (Clear_10E3B0 / StopAll_10C278 on the word 0x3382F0, once:
// +0x10, skipped while +0x24 is set) and opens the stream port (Run2E8E00Mode44 / OpenStreamPort (0x2EB9F8)(1), once:
// +0x14), and sets mode 1 (SetMode_339D94 (0x1D82C8), noted in 0x3389F8) unless Global339D94_1D82B8 says one is set.
// The name "%s%s%s%s" = (GetOrDefault_702D28 (0x205D68)(0), folder, name, "W" or "N" by the word 0x33830C's +0x198)
// with "pss" goes through func_1F3040 (0x1F3040)(name, buffer, "pss", 1); a found file is opened as
// "cdrom0:/" + it by func_1821A0 (0x1821A0)(path, arg) into player+8. Opened: SetGlobal339CEC (0x1D75F8),
// SetField2C (0x17BB88)(the word 0x33870C, 0), SetFlag339D90 (0x1D81A0)(0, 1), and player+0x1C takes (and clears)
// the word 0x33830C's +0x1A0. Not opened: undoes the port, the sound and the mode. Returns "player+8 set".
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1807D8, OpenMovie_1807D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0);
    const uint32_t name = arg(ctx, 1);
    const uint32_t extra = arg(ctx, 2);
    const Frame frame(ctx, 0x390);
    if (g.ld32(0x338A30u) != 0)
        return ret(ctx, 0);
    const uint32_t folder = frame.at(0), path = frame.at(0x10), found = frame.at(0x110), full = frame.at(0x210);
    const uint32_t sound = 0x3382F0u, settings = 0x33830Cu, modeSet = 0x3389F8u;
    g.st8(folder, g.ld8(0x697E08u));
    call(rdram, ctx, runtime, 0x3124F4u, {folder + 1, 0, 7});
    call(rdram, ctx, runtime, 0x313F10u, {folder, 0x697E20u, uint32_t(int32_t(int8_t(g.ld8(name))))}); // "%c/"
    const uint32_t busy = g.ld32(player + 0x24);
    g.st32(player + 0xC, extra);
    g.st32(player + 0x20, 0);
    if (busy == 0 && g.ld32(player + 0x10) == 0)
    {
        call(rdram, ctx, runtime, 0x10E3B0u, {g.ld32(sound)});
        call(rdram, ctx, runtime, 0x10C278u, {g.ld32(sound)});
        g.st32(player + 0x10, 1);
    }
    if (g.ld32(player + 0x14) == 0)
    {
        call(rdram, ctx, runtime, 0x2EB958u, {1});
        call(rdram, ctx, runtime, 0x2EB9F8u, {1});
        g.st32(player + 0x14, 1);
    }
    if (call(rdram, ctx, runtime, 0x1D82B8u) == 0)
    {
        g.st32(modeSet, 1);
        call(rdram, ctx, runtime, 0x1D82C8u, {1});
    }
    const uint32_t region = g.ld32(g.ld32(settings) + 0x198) == 0 ? 0x697E28u : 0x697E30u; // "N" / "W"
    const uint32_t root = call(rdram, ctx, runtime, 0x205D68u, {0});
    call(rdram, ctx, runtime, 0x313F10u, {path, 0x697E38u, root, folder, name, region}); // "%s%s%s%s"
    const uint32_t file = call(rdram, ctx, runtime, 0x1F3040u, {path, found, 0x697E48u, 1}); // "pss"
    if (file != 0)
    {
        call(rdram, ctx, runtime, 0x313F10u, {full, 0x697E50u, 0x697E10u, file}); // "%s%s", "cdrom0:/"
        const uint32_t stream = call(rdram, ctx, runtime, 0x1821A0u, {full, g.ld32(player + 0xC)});
        g.st32(player + 8, stream);
        if (stream != 0)
        {
            call(rdram, ctx, runtime, 0x1D75F8u);
            call(rdram, ctx, runtime, 0x17BB88u, {g.ld32(0x33870Cu), 0});
            call(rdram, ctx, runtime, 0x1D81A0u, {0, 1});
            g.st32(player + 0x1C, g.ld32(g.ld32(settings) + 0x1A0));
            g.st32(g.ld32(settings) + 0x1A0, 0);
        }
        else
        {
            if (g.ld32(player + 0x14) != 0)
            {
                call(rdram, ctx, runtime, 0x2EB9A8u, {1});
                call(rdram, ctx, runtime, 0x2EBA88u, {1});
                g.st32(player + 0x14, 0);
            }
            if (g.ld32(player + 0x10) != 0)
            {
                call(rdram, ctx, runtime, 0x10E398u, {g.ld32(sound)});
                call(rdram, ctx, runtime, 0x10E340u, {g.ld32(sound)});
                g.st32(player + 0x10, 0);
            }
            if (g.ld32(modeSet) != 0)
            {
                g.st32(modeSet, 0);
                call(rdram, ctx, runtime, 0x1D82C8u, {0});
            }
        }
    }
    ret(ctx, g.ld32(player + 8) != 0 ? 1 : 0);
}
