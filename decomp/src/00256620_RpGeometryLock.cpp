// 0x256620 RpGeometryLock(geometry, lockMode) (RenderWare): geometry->lockedSinceLastInst (16 bits at +0xC) |=
// lockMode. Locking the polygons (bit 0) also throws away the geometry's mesh: 0x258990 _rpMeshHeaderDestroy(
// geometry->mesh at +0x54) and mesh = NULL, when there is one. Returns geometry (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x256620, RpGeometryLock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t geometry64 = reg64(ctx, 4);
    const uint32_t geometry = static_cast<uint32_t>(geometry64), lockMode = arg(ctx, 1);
    g.st16(geometry + 0xC, static_cast<uint16_t>(g.ld16(geometry + 0xC) | lockMode));
    if (lockMode & 1) // rpGEOMETRYLOCKPOLYGONS
        if (const uint32_t mesh = g.ld32(geometry + 0x54); mesh != 0)
        {
            call(rdram, ctx, runtime, 0x258990u, {mesh});
            g.st32(geometry + 0x54, 0);
        }
    setReg64(ctx, 2, geometry64);
    retVoid(ctx);
}
