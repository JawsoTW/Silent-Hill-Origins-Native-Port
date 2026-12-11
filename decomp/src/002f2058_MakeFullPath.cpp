// 0x2F2058 MakeFullPath (i, path, out): 0 when path is 0x80 bytes or more (strlen 0x312AE0); out = channel i's current directory (+0x808 of the
// 0x71B748 table), or "/" for an absolute path; then each '/'-separated part (strtok 0x2F1EF0): "." is skipped, ".."
// drops the last directory (0 when there is none: strrchr 0x317420), others are appended with a '/' (strcat 0x3125AC);
// the trailing '/' is removed unless out is "/"; 1
#include "decomp_d.h"

PS2X_DECOMP(0x2F2058, MakeFullPath, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t i = arg(ctx, 0), path = arg(ctx, 1), out = arg(ctx, 2);
    const uint32_t slash = 0x6B0158u, dot = 0x6B0140u, dotdot = 0x6B0148u;
    jal(rdram, ctx, runtime, 0x312AE0u, {path});
    if (!(reg64(ctx, 2) < 0x80))
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x3129C8u, {out, i * 0x898u + 0x71BF50u});
    uint64_t part;
    if (static_cast<int8_t>(g.ld8(path)) == '/')
    {
        const uint8_t c0 = g.ld8(slash), c1 = g.ld8(slash + 1);
        g.st8(out, c0);
        g.st8(out + 1, c1);
        jal(rdram, ctx, runtime, 0x2F1EF0u, {path + 1, slash});
    }
    else
        jal(rdram, ctx, runtime, 0x2F1EF0u, {path, slash});
    part = reg64(ctx, 2);
    while (part != 0)
    {
        const uint32_t p = static_cast<uint32_t>(part);
        jal(rdram, ctx, runtime, 0x31287Cu, {p, dot});
        if (reg64(ctx, 2) != 0)
        {
            jal(rdram, ctx, runtime, 0x31287Cu, {p, dotdot});
            if (reg64(ctx, 2) == 0)
            {
                const uint32_t len = jal(rdram, ctx, runtime, 0x312AE0u, {out});
                g.st8(len + out - 1, 0);
                jal(rdram, ctx, runtime, 0x317420u, {out, '/'});
                if (reg64(ctx, 2) == 0)
                {
                    ret(ctx, 0);
                    return;
                }
                g.st8(reg(ctx, 2) + 1, 0);
            }
            else
            {
                jal(rdram, ctx, runtime, 0x3125ACu, {out, p});
                jal(rdram, ctx, runtime, 0x3125ACu, {out, slash});
            }
        }
        jal(rdram, ctx, runtime, 0x2F1EF0u, {0u, slash});
        part = reg64(ctx, 2);
    }
    jal(rdram, ctx, runtime, 0x31287Cu, {out, slash});
    if (reg64(ctx, 2) != 0)
    {
        const uint32_t last = jal(rdram, ctx, runtime, 0x317420u, {out, '/'});
        g.st8(last, 0);
    }
    ret(ctx, 1);
}
