// 0x196978 CallSetBothVectorsEx_196978(obj): obj->+0x20 (byte) = 0, then obj->+0x22 (byte) = 0, then obj->+0x21
// (byte) = 0xFF, then SetBothVectors (0x222E18)(obj + 4, buf, a2 as it came, a3 as it came, t0 as it came), then
// obj->+0x1C = 1, then returns obj (64-bit)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x196978, CallSetBothVectorsEx_196978, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    const Frame frame(ctx, 0x30); // its stack frame (buffers the callees fill)
    g.st8(obj + 0x20, 0);
    g.st8(obj + 0x22, 0);
    g.st8(obj + 0x21, 0xFFu);
    call(rdram, ctx, runtime, 0x222E18u, {obj + 4, frame.at(0)});
    g.st32(obj + 0x1C, 1);
    setReg64(ctx, 2, objWhole); // returns obj (the whole register)
    retVoid(ctx);
}
