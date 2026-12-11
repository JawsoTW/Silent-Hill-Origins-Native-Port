// 0x1AD780 CreateNamedSet_1AD780(owner, name1, value1, name2, value2, name3, value3, name4, [stack] value4): only
// while 0x204530(0x69B880) and 0x1F3638() both say yes (else it returns 0). Allocates a 0xCC-byte set (0x2023C0),
// gives it 0x216EA0(0x69B870) at +0x8, pushes it on the front of the list at 0x6F8610 (count, head, tail; prev +4,
// next +0) and sets 0x3390DC to -1. It clears its fields (+0x30 .. +0x4B and the 0x70-byte entry array at +0x4C),
// sets +0x10 = 1 unless it is already 2, runs 0x1AE2A0, sets +0x30 = 0x1AE200(set, owner, set + 0x34) and
// 0x1AD5A0. Then for each name given it adds an entry (0x1C bytes from +0x4C, count +0xBC): the name's string
// (0x1F3648(name, 1)), or when there is none a loaded one kept at +0x50 (the old one freed by 0x2022E0, then
// 0x206EA8(name, 0, 0)), with the value at +0x54, followed by 0x1AD5A0. Returns the set.
// The function list runs this entry on into the next functions; only this first function is written here.
// The values go to the stack next to the caller's fourth one (its first stack argument).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AD780, CreateNamedSet_1AD780, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    const uint32_t names[4] = {arg(ctx, 1), arg(ctx, 3), static_cast<uint32_t>(reg64(ctx, 9)), static_cast<uint32_t>(reg64(ctx, 11))};
    Frame f(ctx, 0xB0);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        const uint32_t slots[8] = {0xA0u, 0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x20u), q[16]);
        g.st64(f.at(0x28u), q[17]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const uint32_t values = f.at(0x0u);
    g.st32(values + 0x0u, arg(ctx, 2));
    g.st32(values + 0x4u, static_cast<uint32_t>(reg64(ctx, 8)));
    g.st32(values + 0x8u, static_cast<uint32_t>(reg64(ctx, 10)));
    const uint32_t valueAt[4] = {values + 0x0u, values + 0x4u, values + 0x8u, f.at(0xB0u)};
    bool allowed = call(rdram, ctx, runtime, 0x204530u, {0x69B880u}) != 0;
    if (allowed)
        allowed = call(rdram, ctx, runtime, 0x1F3638u, {}) != 0;
    if (!allowed)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t set = call(rdram, ctx, runtime, 0x2023C0u, {0xCCu, 2});
    g.st32(set + 0x0u, 0);
    g.st32(set + 0x4u, 0);
    const uint32_t text = call(rdram, ctx, runtime, 0x216EA0u, {0x69B870u});
    g.st32(set + 0x4u, 0);
    g.st32(set + 0x8u, text);
    const uint32_t list = 0x6F8610u;
    const uint32_t head = g.ld32(list + 0x4u);
    g.st32(set + 0x0u, head);
    if (head != 0)
        g.st32(head + 0x4u, set);
    const uint32_t tail = g.ld32(list + 0x8u);
    g.st32(list + 0x4u, set);
    if (tail == 0)
        g.st32(list + 0x8u, set);
    const uint32_t count = g.ld32(list + 0x0u);
    g.st32(0x3390DCu, 0xFFFFFFFFu);
    g.st32(list + 0x0u, count + 1u);
    for (const uint32_t off : {0xCu, 0x18u, 0x28u, 0x1Cu})
        g.st32(set + off, 0);
    const uint32_t entries = set + 0x4Cu;
    call(rdram, ctx, runtime, 0x3124F4u, {set + 0x30u, 0, 0x1Cu});
    call(rdram, ctx, runtime, 0x3124F4u, {entries, 0, 0x70u});
    const uint32_t mode = g.ld32(set + 0x10u);
    g.st32(set + 0xBCu, 0);
    g.st32(set + 0xC4u, 0);
    if (mode != 2)
    {
        g.st32(set + 0x1Cu, 0);
        g.st32(set + 0x10u, 1);
    }
    call(rdram, ctx, runtime, 0x1AE2A0u, {set});
    g.st32(set + 0xC0u, 0);
    g.st32(set + 0x14u, 0);
    g.st32(set + 0xC8u, 0);
    g.st32(set + 0x30u, call(rdram, ctx, runtime, 0x1AE200u, {set, owner, set + 0x34u}));
    call(rdram, ctx, runtime, 0x1AD5A0u, {set});
    for (uint32_t k = 0; k < 4; ++k)
    {
        const uint32_t name = names[k];
        if (name == 0)
            continue;
        const uint32_t loaded = set + g.ld32(set + 0xBCu) * 0x1Cu + 0x50u;
        uint32_t item = call(rdram, ctx, runtime, 0x1F3648u, {name, 1});
        if (item == 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(loaded)});
            item = call(rdram, ctx, runtime, 0x206EA8u, {name, 0, 0});
            g.st32(loaded, item);
        }
        g.st32(entries + g.ld32(set + 0xBCu) * 0x1Cu, item);
        const uint32_t value = g.ld32(valueAt[k]);
        g.st32(set + g.ld32(set + 0xBCu) * 0x1Cu + 0x54u, value);
        g.st32(set + 0xBCu, g.ld32(set + 0xBCu) + 1u);
        setReg(ctx, 5, value); // a1 keeps the value
        call(rdram, ctx, runtime, 0x1AD5A0u, {set});
    }
    ret(ctx, set);
}
