// 0x1C9010 ReleaseModel_1C9010(obj): when a model +0x2A0 is bound, detaches its three motions +0x2A4 .. +0x2AC
// (0x25E898(model, motion), 0x22B5A8(motion, 0)), its effect +0x2B0 (0x25E488, 0x22B5A8) and its five parts
// (0x28 bytes from +0x2C4, 0x25E668(model, part)), then ends it (0x25C730). Then frees the sound +0x2B4 (0x226348),
// the effect (0x225210), the motions (0x2577D0) and the parts (0x2557E0), clearing each, and clears +0x2B4, +0x2A0
// and +0x2B0. Returns 0. The function list runs this entry on into the next functions; only this first function is
// written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C9010, ReleaseModel_1C9010, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x50);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x40u, 0x30u, 0x20u, 0x10u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    const uint32_t motions = obj + 0x2A4u, parts = obj + 0x2C4u;
    if (g.ld32(obj + 0x2A0u) != 0)
    {
        for (uint32_t k = 0; k < 3; ++k)
        {
            call(rdram, ctx, runtime, 0x25E898u, {g.ld32(obj + 0x2A0u), g.ld32(motions + k * 4u)});
            call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(motions + k * 4u), 0});
        }
        call(rdram, ctx, runtime, 0x25E488u, {g.ld32(obj + 0x2A0u), g.ld32(obj + 0x2B0u)});
        call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x2B0u), 0});
        for (uint32_t k = 0; k < 5; ++k)
            call(rdram, ctx, runtime, 0x25E668u, {g.ld32(obj + 0x2A0u), g.ld32(parts + k * 0x28u)});
        call(rdram, ctx, runtime, 0x25C730u, {g.ld32(obj + 0x2A0u)});
    }
    if (g.ld32(obj + 0x2B4u) != 0)
        call(rdram, ctx, runtime, 0x226348u, {g.ld32(obj + 0x2B4u)});
    if (g.ld32(obj + 0x2B0u) != 0)
        call(rdram, ctx, runtime, 0x225210u, {g.ld32(obj + 0x2B0u)});
    for (uint32_t k = 0; k < 3; ++k)
    {
        if (g.ld32(motions + k * 4u) != 0)
        {
            call(rdram, ctx, runtime, 0x2577D0u, {g.ld32(motions + k * 4u)});
            g.st32(motions + k * 4u, 0);
        }
    }
    for (uint32_t k = 0; k < 5; ++k)
    {
        if (g.ld32(parts + k * 0x28u) != 0)
        {
            call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(parts + k * 0x28u)});
            g.st32(parts + k * 0x28u, 0);
        }
    }
    g.st32(obj + 0x2B4u, 0);
    g.st32(obj + 0x2A0u, 0);
    g.st32(obj + 0x2B0u, 0);
    ret(ctx, 0);
}
