// 0x262748 SetupDrawFlags262748(object, arg): with part = object +8 it runs 0x2624A8(part, object), 0x262528(part),
// 0x262530(object), 0x2625C8(arg) and 0x2625E0(part, &word), then sets the bytes +0x29 (a mode) and +0x28 (the byte
// at 0x6B3550 plus bits) from the flags word at *(object +0xC):
//   bit 0 set: 4, nothing added; low byte 0 or bit 1 set: 3, bit 2; bit 4: 4, nothing; bit 3: 2, bit 4; otherwise
//   6 (bit 5 set) or 1, bits 2 and 4.
// Unless the word 0x2625E0 left is 2, +0x28 also gets bit 1. Then 0x2626B8(object, word) and 0x2626D8(object).
// Returns 1. 0x50-byte frame: the word +0, ra +0x10, s2..s0 +0x20..+0x40. Reached only through a pointer; its funcs2
// entry 0x262740 starts with two dead instructions of the function before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x262748, SetupDrawFlags262748, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4), arg = reg64(ctx, 5);
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    uint64_t saved[6]; // s0-s2
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x30u, saved[2]);
    g.st64(sp + 0x38u, saved[3]);
    g.st64(sp + 0x20u, saved[4]);
    g.st64(sp + 0x28u, saved[5]);
    g.st64(sp + 0x10u, reg64(ctx, 31));
    g.st64(sp + 0x40u, saved[0]);
    g.st64(sp + 0x48u, saved[1]);
    const uint32_t o = static_cast<uint32_t>(object);
    const uint32_t part = g.ld32(o + 8u);
    setReg64(ctx, 17, arg);
    setReg64(ctx, 18, object);
    setReg(ctx, 16, part);
    setReg(ctx, 4, part);
    setReg64(ctx, 5, object);
    call(rdram, ctx, runtime, 0x2624A8u);
    setReg(ctx, 4, part);
    call(rdram, ctx, runtime, 0x262528u);
    setReg64(ctx, 4, object);
    call(rdram, ctx, runtime, 0x262530u);
    setReg64(ctx, 4, arg);
    call(rdram, ctx, runtime, 0x2625C8u);
    setReg(ctx, 4, part);
    setReg(ctx, 5, sp);
    call(rdram, ctx, runtime, 0x2625E0u);
    const uint32_t flags = g.ld32(g.ld32(o + 0xCu));
    const uint32_t word = g.ld32(sp);
    const uint32_t base = g.ld8(0x6B3550u);
    uint32_t mode, bits;
    if ((flags & 1u) != 0)
        mode = 4, bits = base;
    else if ((flags & 0xFFu) == 0 || (flags & 2u) != 0)
        mode = 3, bits = base | 4u;
    else if ((flags & 0x10u) != 0)
        mode = 4, bits = base;
    else if ((flags & 8u) != 0)
        mode = 2, bits = base | 0x10u;
    else
        mode = (flags & 0x20u) != 0 ? 6u : 1u, bits = base | 0x14u;
    g.st8(o + 0x29u, mode);
    g.st8(o + 0x28u, bits);
    if (word != 2u)
        g.st8(o + 0x28u, g.ld8(o + 0x28u) | 2u);
    setReg64(ctx, 4, object);
    setReg(ctx, 5, word);
    call(rdram, ctx, runtime, 0x2626B8u);
    setReg64(ctx, 4, object);
    call(rdram, ctx, runtime, 0x2626D8u);
    saved[0] = g.ld64(sp + 0x40u);
    saved[1] = g.ld64(sp + 0x48u);
    saved[2] = g.ld64(sp + 0x30u);
    saved[3] = g.ld64(sp + 0x38u);
    saved[4] = g.ld64(sp + 0x20u);
    saved[5] = g.ld64(sp + 0x28u);
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp + 0x10u));
    ret(ctx, 1);
}
