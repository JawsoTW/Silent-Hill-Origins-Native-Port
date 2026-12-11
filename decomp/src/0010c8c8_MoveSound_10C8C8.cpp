// 0x10C8C8 MoveSound_10C8C8(obj, cue, owner, pos): with all three set, a request {cue, owner, .., 1.0f}
// is built (func_10E278 (0x10E278)) and each of the 64 slots is checked: a plain voice (0x1C bytes from +0xB20)
// playing
// cue for owner gets pos (12 bytes) at +8; a 3D voice (0x2C bytes from +0x20) playing them gets pos at its sound
// v->+0 + 0x70 while sounds are on (*0x3382F4), and its emitter v->+0->+0x48 gets func_2D9BE8 (0x2D9BE8)(emitter, 0,
// 1, pos); returns 1 when any slot matched, else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10C8C8, MoveSound_10C8C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cue = arg(ctx, 1), owner = arg(ctx, 2), pos = arg(ctx, 3);
    const Frame frame(ctx, 0xF0);
    const uint32_t req = frame.at(0), req3d = frame.at(0x20);
    if (cue == 0 || owner == 0 || pos == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x10E278u, {req});
    ctx->f[0] = 1.0f;
    g.st32(req + 0, cue);
    g.st32(req + 4, owner);
    g.st32(req3d + 4, cue);
    g.st32(req3d + 8, owner);
    g.stf(req + 0x14, ctx->f[0]);
    g.st32(req3d + 0, 0);
    g.st32(req3d + 0xC, 0);
    g.st32(req3d + 0x10, 0);
    g.stf(req3d + 0x14, ctx->f[0]);
    g.st32(req3d + 0x18, 0);
    g.stf(req3d + 0x1C, ctx->f[0]);
    g.st32(req3d + 0x20, 0);
    g.st32(req3d + 0x28, 0);
    g.st32(req3d + 0x24, 0);
    uint32_t moved = 0;
    for (uint32_t i = 0; i < 0x40; ++i)
    {
        const uint32_t plain = obj + 0xB20 + i * 0x1C;
        if (g.ld32(plain) == g.ld32(req) && g.ld32(plain + 4) == g.ld32(req + 4))
        {
            g.stu64(plain + 8, g.ldu64(pos));
            g.st32(plain + 0x10, g.ld32(pos + 8));
            moved = 1;
        }
        const uint32_t voice = obj + 0x20 + i * 0x2C;
        if (g.ld32(voice + 4) == g.ld32(req3d + 4) && g.ld32(voice + 8) == g.ld32(req3d + 8))
        {
            moved = 1;
            const uint32_t sound = g.ld32(voice);
            if (sound != 0 && g.ld32(0x3382F4u) != 0)
            {
                g.stu64(sound + 0x70, g.ldu64(pos));
                g.st32(sound + 0x78, g.ld32(pos + 8));
                const uint32_t emitter = g.ld32(g.ld32(voice) + 0x48);
                if (emitter != 0)
                    call(rdram, ctx, runtime, 0x2D9BE8u, {emitter, 0, 1, pos});
            }
        }
    }
    ret(ctx, moved);
}
