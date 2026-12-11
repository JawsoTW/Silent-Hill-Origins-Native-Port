// 0x16FFF0 Construct_16FFF0(obj, x): base constructor func_170410 (0x170410)(obj), vtables +0x34 = 0x6951B0 and
// +0x3C = 0x695190, CallSetBothVectorsEx_196978 (0x196978)(obj + 0xF0), the refs at +0x114 and +0x11C cleared
// (ClearRef (0x1FEF98)), then func_1969E8 (0x1969E8)(obj + 0xF0, x); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16FFF0, Construct_16FFF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), x = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t member = obj + 0xF0;
    call(rdram, ctx, runtime, 0x170410u);
    g.st32(obj + 0x34, 0x6951B0u);
    g.st32(obj + 0x3C, 0x695190u);
    call(rdram, ctx, runtime, 0x196978u, {member});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x114});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x11C});
    setReg(ctx, 4, member);
    setReg64(ctx, 5, x);
    call(rdram, ctx, runtime, 0x1969E8u);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
