// 0x255558 AtomicClone(atomic) (RenderWare RpAtomicClone): new atomic from 0x2552E0 (NULL = return NULL), copies
// the object header bytes, clears +4, detaches the frame (0x255FC0(clone, 0)), shares the geometry
// (0x255408(clone, atomic+0x18, 0)), copies the bounding sphere (+0x1C..+0x2B), +0x48, +0x6C, +0x4C..+0x5C, sets
// +0x62 to 0x101 and copies the plugin data (0x24E658(0x5C11E0, clone, atomic)). Returns the clone.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x255558, AtomicClone255558, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t atomic = arg(ctx, 0);
    const uint32_t clone = call(rdram, ctx, runtime, 0x2552E0u);
    if (clone == 0)
        return ret(ctx, 0);
    const auto copyBytes = [&](uint32_t offset, uint32_t n) {
        uint8_t bytes[16];
        for (uint32_t i = 0; i < n; ++i)
            bytes[i] = g.ld8(atomic + offset + i);
        for (uint32_t i = 0; i < n; ++i)
            g.st8(clone + offset + i, bytes[i]);
    };
    g.st8(clone, g.ld8(atomic));
    g.st8(clone + 1u, g.ld8(atomic + 1u));
    g.st8(clone + 2u, g.ld8(atomic + 2u));
    const uint32_t b3 = g.ld8(atomic + 3u);
    g.st32(clone + 4u, 0);
    g.st8(clone + 3u, static_cast<uint8_t>(b3));
    g.st8(clone + 2u, g.ld8(atomic + 2u));
    setReg(ctx, 6, b3);
    call(rdram, ctx, runtime, 0x255FC0u, {clone, 0});
    call(rdram, ctx, runtime, 0x255408u, {clone, g.ld32(atomic + 0x18u), 0});
    copyBytes(0x1Cu, 16);
    g.st32(clone + 0x48u, g.ld32(atomic + 0x48u));
    g.st32(clone + 0x6Cu, g.ld32(atomic + 0x6Cu));
    uint8_t sphere[16];
    for (uint32_t i = 0; i < 16; ++i)
        sphere[i] = g.ld8(atomic + 0x4Cu + i);
    const uint32_t w5c = g.ld32(atomic + 0x5Cu);
    for (uint32_t i = 0; i < 16; ++i)
        g.st8(clone + 0x4Cu + i, sphere[i]);
    g.st32(clone + 0x5Cu, w5c);
    g.st16(clone + 0x62u, 0x101);
    call(rdram, ctx, runtime, 0x24E658u, {0x5C11E0u, clone, atomic, 0x101});
    return ret(ctx, clone);
}
