// 0x252300 RunSectorHook(object): calls the hook +0x28 of the world-sector block (the base word at 0x735618 + the
// offset at 0x73561C) with object and returns what it returns. When the block's counting flag (+0x14) is set, the
// call happens only when TestPluginBit 0x252B70(object) is set, and object's halfword +0x84 is added to the block's
// +0xC (and, after a call, to +0x10 too, read again for each); without the call 0 is returned.
// 0x40-byte frame: ra +0, s2..s0 +0x10..+0x30. Reached only through a pointer; its funcs2 entry 0x2522F8 starts with
// two dead instructions of the function before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x252300, RunSectorHook, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(object);
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    uint64_t saved[6]; // s0-s2
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const int slotOf[3] = {0x30, 0x20, 0x10};
    for (int i = 0; i < 3; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 18, object);
    setReg64(ctx, 17, object);
    const uint32_t base = g.ld32(0x735618u);
    setReg(ctx, 5, base);
    const uint32_t block = base + g.ld32(0x73561Cu);
    setReg(ctx, 16, block);
    const auto hook = [&]() {
        setReg64(ctx, 4, object);
        call(rdram, ctx, runtime, g.ld32(block + 0x28u));
        return reg64(ctx, 2);
    };
    uint64_t result;
    if (g.ld32(block + 0x14u) == 0)
        result = hook();
    else
    {
        setReg64(ctx, 4, object);
        call(rdram, ctx, runtime, 0x252B70u);
        if (reg(ctx, 2) == 0)
        {
            result = 0;
            g.st32(block + 0xCu, g.ld32(block + 0xCu) + g.ld16(o + 0x84u));
        }
        else
        {
            result = hook();
            g.st32(block + 0xCu, g.ld32(block + 0xCu) + g.ld16(o + 0x84u));
            g.st32(block + 0x10u, g.ld32(block + 0x10u) + g.ld16(o + 0x84u));
        }
    }
    setReg64(ctx, 2, result);
    for (int i = 0; i < 3; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
