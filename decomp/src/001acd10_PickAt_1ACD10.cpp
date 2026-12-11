// 0x1ACD10 PickAt_1ACD10(src, obj, pos): asks the global cursor 0x6F81B0 (0x1A8970 with a copy of pos) for the item
// there. Found: obj+0x50 = 1, the item's count +0x2E grows by src+4, the copy goes to obj and back to pos and
// obj+0x44 = the item's index (0x30-byte items from the cursor's +8, 0xFFFF when outside its +4 count or without
// a list). Not found: obj+0x50 is cleared.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ACD10, PickAt_1ACD10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0), obj = arg(ctx, 1), pos = arg(ctx, 2);
    const uint32_t kCursor = 0x6F81B0u;
    Frame f(ctx, 0x70);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        g.st64(f.at(0x60u), q[0]); // the prologue's saves, which 0x1A8970 sees next to the copy
        g.st64(f.at(0x68u), q[1]);
        g.st64(f.at(0x50u), q[2]);
        g.st64(f.at(0x58u), q[3]);
        g.st64(f.at(0x40u), q[4]);
        g.st64(f.at(0x48u), q[5]);
        std::memcpy(q, &ctx->r[19], 16);
        g.st64(f.at(0x30u), q[0]);
        g.st64(f.at(0x38u), q[1]);
        g.st64(f.at(0x20u), reg64(ctx, 31));
    }
    const uint32_t copy = f.at(0);
    for (uint32_t k = 0; k < 12; k += 4)
        g.st32(copy + k, g.ld32(pos + k));
    const uint32_t item = call(rdram, ctx, runtime, 0x1A8970u, {kCursor, copy});
    if (item == 0)
    {
        const uint32_t had = g.ld32(obj + 0x50u);
        setReg(ctx, 2, had);
        if (had != 0)
            g.st32(obj + 0x50u, 0);
        retVoid(ctx);
        return;
    }
    g.st32(obj + 0x50u, 1);
    g.st16(item + 0x2Eu, static_cast<uint16_t>(g.ld16(item + 0x2Eu) + g.ld16(src + 4u)));
    for (uint32_t k = 0; k < 12; k += 4)
        g.st32(obj + k, g.ld32(copy + k));
    const uint32_t base = g.ld32(kCursor + 8u);
    uint32_t index = 0xFFFFu;
    if (base != 0)
    {
        const uint32_t i = (item - base) / 0x30u;
        if (i < g.ld32(kCursor + 4u))
            index = i;
    }
    for (uint32_t k = 0; k < 12; k += 4)
        g.st32(copy + 0x10u + k, g.ld32(copy + k));
    g.st16(obj + 0x44u, static_cast<uint16_t>(index));
    for (uint32_t k = 0; k < 12; k += 4)
        g.st32(pos + k, g.ld32(copy + 0x10u + k));
    setReg(ctx, 2, g.ld32(copy + 0x18u));
    retVoid(ctx);
}
