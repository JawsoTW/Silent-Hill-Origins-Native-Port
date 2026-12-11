// 0x148398 Start_148398(obj): asks the sound obj->+0xE0 for a word ({handle, 0} on the stack given to
// func_1FF460 (0x1FF460) unless the handle is the "none" handle *0x701A70 or its word +0 is 0, the answer in the
// second word); a nonzero answer goes to +0x120 and +0x128, gives func_1484E8 (0x1484E8)(obj, 0, it), registers the
// message 0x6F8880 on obj + 0x38 (func_1FF260 (0x1FF260)(.., 0, 0x8000)) and sets +0xD8 = 1; then the same ask of the
// sound +0xF0 when set, a nonzero answer going to +0x12C
#include "ps2x_decomp.h"

PS2X_DECOMP(0x148398, Start_148398, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t handle = g.ld32(obj + 0xE0);
    g.st32(frame.at(0x4), 0);
    g.st32(frame.at(0x0), handle);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x0)});
    const uint32_t answer = g.ld32(frame.at(4));
    setReg(ctx, 2, answer);
    if (answer != 0)
    {
        g.st32(obj + 0x120, answer);
        g.st32(obj + 0x128, answer);
        call(rdram, ctx, runtime, 0x1484E8u, {obj, 0, answer});
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
        g.st32(obj + 0xD8, 1);
        setReg(ctx, 2, 1);
    }
    const uint32_t handle2 = g.ld32(obj + 0xF0);
    if (handle2 == 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(frame.at(0x4), 0);
    g.st32(frame.at(0x0), handle2);
    if (handle2 != g.ld32(0x701A70u) && g.ld32(handle2) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x0)});
    const uint32_t answer2 = g.ld32(frame.at(4));
    if (answer2 != 0)
        g.st32(obj + 0x12C, answer2);
    ret(ctx, answer2);
}
