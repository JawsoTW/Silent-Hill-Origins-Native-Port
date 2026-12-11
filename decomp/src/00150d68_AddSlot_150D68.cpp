// 0x150D68 AddSlot_150D68(table, desc): finds a free slot (FindFreeSlotD8 (0x1515A8)(table, desc); v0 = -1 when
// none), copies the 0x4C-byte desc to the slot table+8+0xD8*i (0x40 bytes in 32-byte steps, then 12), clears its
// 0x80 bytes at +0x50 (memset (0x3124F4)) and its word +0xD0, marks it used (table+0x54+0xD8*i = 1) and, when the
// desc's +0x30 is set, gives it a helper in table+0xDC+0xD8*i (New18_1EECF8 (0x1EF340)(1); 0 when that fails)
// set up with Call226760Field4 (0x1EF3A0)(helper, desc), SetFloat10_1EF3C0 (0x1EF3C0)(helper, 4.0) and
// SetFloat14_1EF3C8 (0x1EF3C8)(helper, 2.0); else that word is 0. v0 = i.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x150D68, AddSlot_150D68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), desc = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const uint32_t index = call(rdram, ctx, runtime, 0x1515A8u);
    if (index == 0xFFFFFFFFu)
        return ret(ctx, index);
    // EE mult: the low 32 bits of the product (sign-extended) in lo, the high ones in hi
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    const uint32_t offset = mult(index, 0xD8);
    const uint32_t slot = table + offset + 8;
    const bool aligned = ((desc | slot) & 7) == 0;
    for (uint32_t k = 0; k < 0x40; k += 0x20)
    {
        const uint64_t w0 = g.ldu64(desc + k), w1 = g.ldu64(desc + k + 8);
        const uint64_t w2 = g.ldu64(desc + k + 0x10), w3 = g.ldu64(desc + k + 0x18);
        g.stu64(slot + k, w0);
        g.stu64(slot + k + 8, w1);
        g.stu64(slot + k + 0x10, w2);
        g.stu64(slot + k + 0x18, w3);
        if (aligned)
            setReg64(ctx, 9, w0); // t1: the aligned copy keeps the first dword of each step there
    }
    const uint64_t tail = g.ldu64(desc + 0x40);
    const uint32_t last = g.ld32(desc + 0x48);
    g.stu64(slot + 0x40, tail);
    g.st32(slot + 0x48, last);
    setReg64(ctx, 7, tail);
    setReg(ctx, 8, last);
    call(rdram, ctx, runtime, 0x3124F4u, {slot + 0x50, 0, 0x80});
    mult(index, 0xD8);
    g.st32(slot + 0xD0, 0);
    g.st32(table + 0x54 + offset, 1);
    const uint32_t helperAt = table + 0xDC + offset;
    if (g.ld32(desc + 0x30) == 0)
    {
        g.st32(helperAt, 0);
        return ret(ctx, index);
    }
    const uint32_t helper = call(rdram, ctx, runtime, 0x1EF340u, {1});
    g.st32(helperAt, helper);
    if (helper == 0)
        return ret(ctx, index);
    call(rdram, ctx, runtime, 0x1EF3A0u, {helper, desc});
    ctx->f[12] = 4.0f;
    call(rdram, ctx, runtime, 0x1EF3C0u, {g.ld32(helperAt)});
    ctx->f[12] = 2.0f;
    call(rdram, ctx, runtime, 0x1EF3C8u, {g.ld32(helperAt)});
    ret(ctx, index);
}
