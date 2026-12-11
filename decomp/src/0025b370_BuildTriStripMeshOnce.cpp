// 0x25B370 BuildTriStripMeshOnce(mesh): BuildTriStripMesh 0x25AD00(mesh, 0, 1); returns what that returns.
// 0x10-byte frame: ra +0. Reached only through a pointer; its funcs2 entry 0x25B320 starts with twenty dead
// instructions of the functions before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25B370, BuildTriStripMeshOnce, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x25AD00u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
