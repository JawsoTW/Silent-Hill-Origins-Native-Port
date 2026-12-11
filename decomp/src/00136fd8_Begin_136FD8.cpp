// 0x136FD8 Begin_136FD8(obj): func_126B48 (0x126B48)(obj), func_125D90 (0x125D90)(obj, two 16-byte
// buffers on the stack), func_13C3D0 (0x13C3D0)(obj, obj + 0x1880), copies the 12 bytes at +0x1880 to +0x1890 and
// then to +0x18A0, +0x186C and +0x18D0 = 1; returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x136FD8, Begin_136FD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x126B48u, {obj});
    call(rdram, ctx, runtime, 0x125D90u, {obj, frame.at(0), frame.at(0x10)});
    call(rdram, ctx, runtime, 0x13C3D0u, {obj, obj + 0x1880});
    g.stu64(obj + 0x1890, g.ldu64(obj + 0x1880));
    g.st32(obj + 0x1898, g.ld32(obj + 0x1888));
    g.stu64(obj + 0x18A0, g.ldu64(obj + 0x1890));
    g.st32(obj + 0x18A8, g.ld32(obj + 0x1898));
    g.st32(obj + 0x186C, 1);
    g.st32(obj + 0x18D0, 1);
    ret(ctx, 1);
}
