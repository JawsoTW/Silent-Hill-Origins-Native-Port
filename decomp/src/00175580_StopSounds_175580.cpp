// 0x175580 StopSounds_175580(obj): for each of the 9 ids at obj + 0x5C: builds {id, the 12 bytes at GetPart40
// (0x13C330)(obj)} on the stack and stops the sound handle at the word 0x6B42E0 with it (func_1FF460
// (0x1FF460)(&{handle, &that}); not the "none" handle 0x701A70 or when handle->+0 is 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x175580, StopSounds_175580, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x80);
    const uint32_t info = frame.at(0), request = frame.at(0x10);
    for (uint32_t i = 0; i < 9; ++i)
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x13C330u);
        const uint32_t part = reg(ctx, 2);
        const uint32_t handle = g.ld32(0x6B42E0u);
        g.st32(info, g.ld32(obj + 0x5C + 4 * i));
        g.stu64(info + 4, g.ldu64(part));
        const uint32_t third = g.ld32(part + 8);
        g.st32(info + 0xC, third);
        setReg(ctx, 6, third);
        setReg(ctx, 5, handle);
        g.st32(request, handle);
        g.st32(request + 4, info);
        setReg(ctx, 4, g.ld32(0x701A70u));
        if (handle == g.ld32(0x701A70u))
            continue;
        const uint32_t state = g.ld32(handle);
        setReg(ctx, 2, state);
        setReg(ctx, 4, request);
        if (state != 0)
            call(rdram, ctx, runtime, 0x1FF460u);
    }
    retVoid(ctx);
}
