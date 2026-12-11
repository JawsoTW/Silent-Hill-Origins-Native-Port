// 0x12C100 CopyVerts_12C100(obj): for the mesh m = obj->+0x18 with a buffer at m + *0x6B3860 that is set (else
// returns obj) and locked by func_256620 (0x256620)(m, 0xFFF) (else returns 0): for each of the m->+0x18 parts p
// (0x1C
// bytes from m->+0x5C): *0x338374 = n = m->+0x14, two buffers of n * 12 bytes (func_202490 (0x202490)(size, 2)) go to
// *0x338378 and *0x33837C and get p->+0x14 and p->+0x18 copied in (func_1D7F70 (0x1D7F70)); then func_256670
// (0x256670)(m); returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12C100, CopyVerts_12C100, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t mesh = g.ld32(obj + 0x18);
    const uint32_t buffer = g.ld32(mesh + g.ld32(0x6B3860u));
    if (buffer == 0 || g.ld32(buffer) == 0)
    {
        ret(ctx, obj);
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
        if (part == 0)
            continue;
        const uint32_t n = g.ld32(mesh + 0x14);
        const uint32_t normals = g.ld32(part + 0x18), positions = g.ld32(part + 0x14);
        g.st32(0x338374u, n);
        g.st32(0x338378u, call(rdram, ctx, runtime, 0x202490u, {n * 12, 2}));
        const uint32_t second = call(rdram, ctx, runtime, 0x202490u, {n * 12, 2});
        g.st32(0x33837Cu, second);
        call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(0x338378u), positions, g.ld32(0x338374u) * 12});
        call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(0x33837Cu), normals, g.ld32(0x338374u) * 12});
    }
    call(rdram, ctx, runtime, 0x256670u, {mesh});
    ret(ctx, 0);
}
