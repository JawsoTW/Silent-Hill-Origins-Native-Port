// 0x12B960 GetPosition2C00_12B960(obj, out): a method (vtables 0x68BA1C, 0x68CDAC, 0x68D3BC; funcs2 starts it 4 words
// early, a dead tail): copies the vector +0x2C00 to out, through a 12-byte copy on the stack as the game does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12B960, GetPosition2C00_12B960, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    const Frame frame(ctx, 0x10);
    const uint32_t tmp = frame.at(0);
    g.stu64(tmp, g.ldu64(obj + 0x2C00));
    g.st32(tmp + 8, g.ld32(obj + 0x2C08));
    const uint64_t first = g.ldu64(tmp);
    const uint32_t last = g.ld32(tmp + 8);
    g.stu64(out, first);
    g.st32(out + 8, last);
    setReg64(ctx, 2, first);
    setReg(ctx, 3, last);
    retVoid(ctx);
}
