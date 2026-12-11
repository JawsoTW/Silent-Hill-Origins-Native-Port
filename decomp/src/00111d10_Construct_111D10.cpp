// 0x111D10 Construct_111D10(cam): the camera's constructor: +0 = 1, the vtable +4 = 0x68AAF0, the block +0x158
// reset (ResetBlock3C_13BDE8 (0x13BDE8)), +8 = -1, the words +0xC .. +0x14, +0x9C, +0x1A8 and +0xD8 .. +0x154
// cleared,
// the transform reset (ResetTransform_113AB8 (0x113AB8)), +0xB8 .. +0xD7 cleared (memset_3124F4 (0x3124F4)) with
// +0xC4 =
// 1. The eight shared message ids at 0x6B44C8 .. 0x6B4510 are named (func_1FE690 (0x1FE690)(id, name, base)) and the
// camera listens to twelve ids (Call1FECD8IfNot701A70_1FF260 (0x1FF260)(cam, id, base, 0x8000)). Then +0x1A0 = 1 and
// +0x194 .. +0x19C, +0x1A4 = 0. Returns cam.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x111D10, Construct_111D10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    g.st32(cam + 0, 1);
    g.st32(cam + 4, 0x68AAF0u);
    call(rdram, ctx, runtime, 0x13BDE8u, {cam + 0x158});
    g.st32(cam + 0x1A8, 0);
    g.st32(cam + 8, 0xFFFFFFFFu);
    g.st32(cam + 0xC, 0);
    for (uint32_t i = 4; i-- > 0;)
        g.st8(cam + 0x10 + i, 0);
    g.st32(cam + 0x14, 0);
    for (uint32_t at = cam + 0x154; at >= cam + 0xD8; at -= 4)
        g.st32(at, 0);
    call(rdram, ctx, runtime, 0x113AB8u, {cam});
    g.st32(cam + 0x9C, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {cam + 0xB8, 0, 0x20});
    g.st32(cam + 0xC4, 1);
    struct Name { uint32_t id, name, base; };
    static const Name kNames[] = {{0x6B44C8u, 0x68A930u, 0x68A950u}, {0x6B44D0u, 0x68A968u, 0x68A978u},
                                  {0x6B44E8u, 0x68A988u, 0x68A9A0u}, {0x6B44F0u, 0x68A9B0u, 0x68A9A0u},
                                  {0x6B44F8u, 0x68A9C8u, 0x68A9A0u}, {0x6B4500u, 0x68A9E0u, 0x68A9F0u},
                                  {0x6B4508u, 0x68AA10u, 0x68AA20u}, {0x6B4510u, 0x68AA28u, 0x68AA40u}};
    for (const Name &n : kNames)
        call(rdram, ctx, runtime, 0x1FE690u, {n.id, n.name, n.base});
    struct Listen { uint32_t id, base; };
    static const Listen kListens[] = {{0x6BF880u, 0}, {0x6BF8D0u, 0}, {0x6F8988u, 0}, {0x6F8990u, 0},
                                      {0x6F8980u, 0x68AA58u}, {0x6F8978u, 0x68AA58u}, {0x6B44C8u, 0x68A950u},
                                      {0x6B44D0u, 0x68A978u}, {0x6B44D8u, 0}, {0x6B44E0u, 0}, {0x6B4510u, 0},
                                      {0x6F86C8u, 0}};
    for (const Listen &l : kListens)
        call(rdram, ctx, runtime, 0x1FF260u, {cam, l.id, l.base, 0x8000});
    g.st32(cam + 0x1A0, 1);
    g.st32(cam + 0x194, 0);
    g.st32(cam + 0x198, 0);
    g.st32(cam + 0x19C, 0);
    g.st32(cam + 0x1A4, 0);
    ret(ctx, cam);
}
