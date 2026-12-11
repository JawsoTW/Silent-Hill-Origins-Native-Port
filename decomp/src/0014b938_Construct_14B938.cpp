// 0x14B938 Construct_14B938(obj): a constructor: vtable +4 = 0x691E48, +0 = 1, the parts at +8, +0x20,
// +0x38 set up (func_14CD08 (0x14CD08)), an empty loop of 8 turns, +0x50, +0x54, +0x150, +0x154 = 0, the blocks
// +0x60 (0x80 bytes), +0xE0 and +0x100 (0x20 bytes each) and +0x15C (12 bytes) cleared (memset 0x3124F4), +0x158 = 0,
// the message 0x6F8908 registered on obj (func_1FF260 (0x1FF260)(.., 0, 0x8000)), +0x120 = func_257830 (0x257830)
// (0x80); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14B938, Construct_14B938, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 4, 0x691E48u);
    g.st32(o, 1);
    for (const uint32_t at : {8u, 0x20u, 0x38u})
        call(rdram, ctx, runtime, 0x14CD08u, {o + at});
    // the game's empty loop of 8 turns (an array of 8 members whose constructor does nothing), kept as it is;
    // volatile so the compiler keeps it
    for (volatile int32_t i = 6; i != -1; i = i - 1)
    {
    }
    setReg(ctx, 3, 0xFFFFFFFFu);
    g.st32(o + 0x50, 0);
    g.st32(o + 0x54, 0);
    g.st32(o + 0x150, 0);
    g.st32(o + 0x154, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {o + 0x60, 0, 0x80});
    call(rdram, ctx, runtime, 0x3124F4u, {o + 0xE0, 0, 0x20});
    call(rdram, ctx, runtime, 0x3124F4u, {o + 0x100, 0, 0x20});
    g.st32(o + 0x158, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {o + 0x15C, 0, 0xC});
    call(rdram, ctx, runtime, 0x1FF260u, {o, 0x6F8908u, 0, 0x8000});
    g.st32(o + 0x120, call(rdram, ctx, runtime, 0x257830u, {0x80}));
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
