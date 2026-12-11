// 0x189D10 HandleMessage_189D10(obj, msg): for each of the two ids at obj->+0xC4 and +0xD0 that msg->+0 matches:
// obj->+0xDC = its index and func_18A170 (0x18A170)(the word 0x338ACC, obj)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x189D10, HandleMessage_189D10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole), msg = arg(ctx, 1);
    for (uint32_t index = 0; index < 2; ++index)
    {
        const uint32_t id = g.ld32(obj + 0xC4 + index * 0xC);
        setReg(ctx, 3, id);
        setReg(ctx, 2, g.ld32(msg));
        if (g.ld32(msg) == id)
        {
            g.st32(obj + 0xDC, index);
            setReg(ctx, 4, g.ld32(0x338ACCu));
            setReg64(ctx, 5, objWhole);
            call(rdram, ctx, runtime, 0x18A170u);
        }
    }
    setReg(ctx, 2, 0);
    retVoid(ctx);
}
