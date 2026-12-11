// 0x1563D0 Reset_1563D0(obj): +0xA8 = 1; obj's list +0x38 joins 0x6F8880 (priority 0x8000) and 0x6F8918 (0) through
// Call1FECD8IfNot701A70 (0x1FF260)(obj + 0x38, list, 0, priority); ResetList48_1565D8 (0x1565D8)(obj); the three
// default floats at 0x6BF03C, 0x6BF040 and 0x6BF048 go to +0xD4, +0xD8 and +0xD0; the 12 bytes at +0xB4 and at +0xC0
// are zeroed (memset (0x3124F4)); +0xDC = +0xE0 = 1, byte +0xEB = 0xFF, +0xF0 = +0x108 = 0, bytes +0xE7 = +0xEF = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1563D0, Reset_1563D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x40);
    g.st32(obj + 0xA8, 1);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8918u, 0, 0});
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x1565D8u);
    g.st32(obj + 0xD4, g.ld32(0x6BF03Cu));
    g.st32(obj + 0xD0, g.ld32(0x6BF048u));
    g.st32(obj + 0xD8, g.ld32(0x6BF040u));
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xB4, 0, 0xC});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xC0, 0, 0xC});
    g.st32(obj + 0xE0, 1);
    g.st32(obj + 0xDC, 1);
    g.st8(obj + 0xEB, 0xFF);
    g.st32(obj + 0x108, 0);
    g.st32(obj + 0xF0, 0);
    g.st8(obj + 0xEF, 0);
    g.st8(obj + 0xE7, 0);
    retVoid(ctx);
}
