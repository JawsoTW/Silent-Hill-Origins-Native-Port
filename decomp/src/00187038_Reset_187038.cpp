// 0x187038 Reset_187038(obj): when obj->+0x10 is set: stops the sound handle at the word 0x6CBDD8 (func_1FF460
// (0x1FF460)(&{handle, 0}); not the "none" handle 0x701A70 or when handle->+0 is 0), clears +0x24, +0x28, +0x2C,
// +0x30, +0x10, +0x1C and leaves the lists 0x6F8880, 0x6F8898 and 0x6F8918 (func_1FEC30 (0x1FEC30)(obj, list))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x187038, Reset_187038, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x30);
    if (g.ld32(obj + 0x10) == 0)
        return ret(ctx, 0x6D0000u);
    const uint32_t handle = g.ld32(0x6CBDD8u);
    setReg(ctx, 4, 0x700000u);
    setReg(ctx, 5, handle);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
    {
        g.st32(frame.at(0), handle);
        g.st32(frame.at(4), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    }
    for (const uint32_t off : {0x24u, 0x28u, 0x2Cu, 0x30u, 0x10u, 0x1Cu})
        g.st32(obj + off, 0);
    for (const uint32_t list : {0x6F8880u, 0x6F8898u, 0x6F8918u})
    {
        setReg64(ctx, 4, objWhole);
        setReg(ctx, 5, list);
        call(rdram, ctx, runtime, 0x1FEC30u);
    }
    retVoid(ctx);
}
