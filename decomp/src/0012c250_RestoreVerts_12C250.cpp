// 0x12C250 RestoreVerts_12C250(obj): for the mesh m = obj->+0x18 with a buffer b at m + *0x6B3860 that is set and
// locked by func_256620 (0x256620)(m, 0xFFF): for each of the m->+0x18 parts p (0x1C bytes from m->+0x5C) the saved
// copies *0x338378 / *0x33837C (*0x338374 * 12 bytes each) go back to p->+0x14 / p->+0x18 (func_1D7F70 (0x1D7F70)),
// func_3124F4 (0x3124F4)(b->+8, 0, b->+0 * 4) clears b's flags and func_2560E0 (0x2560E0)(p, &box) gives p a new 16
// byte
// box at p + 4 when it can; then func_256670 (0x256670)(m); returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12C250, RestoreVerts_12C250, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const uint32_t box = frame.at(0);
    const uint32_t mesh = g.ld32(obj + 0x18);
    const uint32_t buffer = g.ld32(mesh + g.ld32(0x6B3860u));
    if (buffer == 0 || g.ld32(buffer) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x256620u, {mesh, 0xFFF}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t parts = g.ld32(mesh + 0x18);
    for (uint32_t i = 0; i < parts; ++i)
    {
        const uint32_t part = g.ld32(mesh + 0x5C) + i * 0x1C;
        setReg(ctx, 6, g.ld32(0x338374u));
        if (part == 0)
            continue;
        const uint32_t normals = g.ld32(part + 0x18);
        call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(part + 0x14), g.ld32(0x338378u), g.ld32(0x338374u) * 12});
        call(rdram, ctx, runtime, 0x1D7F70u, {normals, g.ld32(0x33837Cu), g.ld32(0x338374u) * 12});
        call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(buffer + 8), 0, g.ld32(buffer) * 4});
        if (call(rdram, ctx, runtime, 0x2560E0u, {part, box}) != 0)
        {
            g.stu64(part + 4, g.ldu64(box));
            g.stu64(part + 0xC, g.ldu64(box + 8));
        }
    }
    call(rdram, ctx, runtime, 0x256670u, {mesh});
    ret(ctx, 0);
}
