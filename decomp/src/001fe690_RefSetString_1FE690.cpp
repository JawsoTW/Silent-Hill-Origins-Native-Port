// 0x1FE690 RefSetString(ref, name, value): points a ref {+0 target, +6 count (16 bits)} at the shared string entry
// for name / value. Entry (0x38 bytes): +0xC 1, +0x10 0xFFFF, +0x14 name, +0x18 value, +0x1C name hash,
// +0x20 value hash, +0x24 next, +0x28 back link, +0x2C use count. Entries live in 64 buckets (0x701A98, 0x38 each,
// head at +0x24) picked by the sum of the name's (signed) chars.
// - No name or an empty one: the ref goes to the empty target (0x701A70's, SetWord) and, unless it is that target,
//   the target's use count and the ref's count go up; returns the empty target or the new use count.
// - With a count, the current target is kept when its name matches (hash, then the bytes) and, when it has a value,
//   the value matches too; a target without a value takes a copy of the new one (no value hash) and the search goes
//   on. Keeping it counts the use and the ref; returns the new use count.
// - Otherwise the bucket is searched for the name (hash, then the bytes). A found entry without a value takes a
//   copy and the value hash; with a value it is taken as it is (the game compares the values but every outcome is
//   the same). Not found: a new entry (AllocTracked) goes on the front of the bucket with copies of the name and
//   value (0x2023C0, kind 2). The ref points at it, its use count and the ref's count go up; returns the entry.
// Strings are compared inline as the game does, so the registers it leaves feed the next calls.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FE690, RefSetString, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ref = arg(ctx, 0), name = arg(ctx, 1), value = arg(ctx, 2);
    constexpr uint32_t kEmpty = 0x701A70u, kBuckets = 0x701A98u;
    const Frame frame(ctx, 0x90);
    const int saves[8][2] = {{17, 0x70}, {18, 0x60}, {19, 0x50}, {16, 0x80}, {20, 0x40}, {21, 0x30}, {22, 0x20}, {23, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const auto sb = [&](uint32_t p) { return static_cast<int8_t>(g.ld8(p)); };
    // the game's inline strcmp: true when equal; leaves a0 / a1 / a2 where the game's loop leaves them
    const auto same = [&](uint32_t p, uint32_t q) {
        bool equal;
        uint32_t a2 = g.ld8(p);
        if (sb(p) != 0 && sb(q) != 0)
        {
            for (;;)
            {
                if (a2 != g.ld8(q))
                {
                    ++p;
                    setReg(ctx, 4, p);
                    setReg(ctx, 5, q);
                    setReg(ctx, 6, a2);
                    return false;
                }
                ++p;
                ++q;
                a2 = g.ld8(p);
                if (sb(p) == 0 || sb(q) == 0)
                    break;
            }
        }
        equal = sb(p) == sb(q);
        setReg(ctx, 4, p);
        setReg(ctx, 5, q);
        setReg(ctx, 6, a2);
        return equal;
    };
    const auto copyString = [&](uint32_t text) { // a block of strlen + 1 (kind 2) holding a copy
        setReg(ctx, 4, text);
        call(rdram, ctx, runtime, 0x312AE0u, {}); // strlen
        setReg(ctx, 4, static_cast<uint32_t>(reg64(ctx, 2)) + 1u);
        setReg(ctx, 5, 2u);
        call(rdram, ctx, runtime, 0x2023C0u, {});
        const uint32_t block = static_cast<uint32_t>(reg64(ctx, 2));
        setReg(ctx, 4, block);
        setReg(ctx, 5, text);
        call(rdram, ctx, runtime, 0x3129C8u, {}); // strcpy
        return block;
    };
    const auto countRef = [&]() { g.st16(ref + 6u, static_cast<uint16_t>(g.ld16(ref + 6u) + 1u)); };

    if (name == 0 || sb(name) == 0)
    {
        call(rdram, ctx, runtime, 0x1FEFE0u, {ref, g.ld32(kEmpty)}); // SetWord(ref, empty)
        const uint32_t target = g.ld32(ref), empty = g.ld32(kEmpty);
        if (target == empty)
            return ret(ctx, empty);
        const uint32_t uses = g.ld32(target + 0x2Cu) + 1u;
        g.st32(target + 0x2Cu, uses);
        countRef();
        return ret(ctx, uses);
    }

    setReg(ctx, 4, name);
    call(rdram, ctx, runtime, 0x203710u, {}); // StrHashShiftXor
    const uint32_t nameHash = static_cast<uint32_t>(reg64(ctx, 2));
    setReg(ctx, 4, value);
    call(rdram, ctx, runtime, 0x203710u, {});
    const uint32_t valueHash = static_cast<uint32_t>(reg64(ctx, 2));

    // keep the current target when it still matches
    if (static_cast<int16_t>(g.ld16(ref + 6u)) > 0)
    {
        const uint32_t cur = g.ld32(ref);
        setReg(ctx, 5, name);
        if (g.ld32(cur + 0x1Cu) == nameHash && same(g.ld32(cur + 0x14u), name))
        {
            const uint32_t curValue = g.ld32(cur + 0x18u);
            if (curValue == 0)
            {
                if (value != 0)
                    g.st32(cur + 0x18u, copyString(value)); // takes the value, then searches on
            }
            else if (value != 0 && g.ld32(cur + 0x20u) == valueHash && same(curValue, value))
            {
                const uint32_t uses = g.ld32(cur + 0x2Cu) + 1u;
                g.st32(cur + 0x2Cu, uses);
                countRef();
                return ret(ctx, uses);
            }
        }
    }

    // the name's bucket
    int32_t sum = 0;
    uint32_t p = name;
    for (; sb(p) != 0; ++p)
        sum += sb(p);
    setReg(ctx, 4, p);
    setReg(ctx, 5, static_cast<uint32_t>(sum));
    setReg(ctx, 6, g.ld8(name));
    const uint32_t bucketIndex = static_cast<uint32_t>(sum) & 0x3Fu;
    const uint32_t bucket = kBuckets + bucketIndex * 0x38u;
    ctx->lo = sext(bucketIndex * 0x38u); // mult
    ctx->hi = 0;
    uint32_t entry = g.ld32(bucket + 0x24u);
    if (entry != 0)
        setReg(ctx, 7, static_cast<uint32_t>(static_cast<int32_t>(sb(name))));
    for (; entry != 0; entry = g.ld32(entry + 0x24u))
    {
        const uint32_t entryName = g.ld32(entry + 0x14u);
        setReg(ctx, 4, entryName);
        if (entryName == 0)
            continue;
        setReg(ctx, 5, name);
        if (g.ld32(entry + 0x1Cu) != nameHash || !same(entryName, name))
            continue;
        if (g.ld32(entry + 0x18u) == 0)
        {
            if (value != 0)
            {
                g.st32(entry + 0x18u, copyString(value));
                g.st32(entry + 0x20u, valueHash);
            }
        }
        break; // found (an entry with a value is taken whatever its value is)
    }

    if (entry == 0) // a new entry on the front of the bucket
    {
        setReg(ctx, 4, 0x38u);
        call(rdram, ctx, runtime, 0x1FF6A0u, {}); // AllocTracked
        entry = static_cast<uint32_t>(reg64(ctx, 2));
        g.st32(entry + 0xCu, 1u);
        g.st32(entry + 0x24u, 0u);
        g.st16(entry + 0x10u, 0xFFFFu);
        for (uint32_t off : {0x0u, 0x4u, 0x8u, 0x14u, 0x18u, 0x28u, 0x2Cu, 0x30u, 0x34u})
            g.st32(entry + off, 0u);
        const uint32_t head = g.ld32(bucket + 0x24u);
        g.st32(entry + 0x24u, head);
        if (head != 0)
            g.st32(head + 0x28u, entry);
        g.st32(entry + 0x28u, bucket);
        g.st32(bucket + 0x24u, entry);
        ctx->lo = sext(bucketIndex * 0x38u); // mult
        ctx->hi = 0;
        setReg(ctx, 5, bucketIndex * 0x38u);
        setReg(ctx, 6, kBuckets);
        g.st32(entry + 0x14u, copyString(name));
        g.st32(entry + 0x18u, value != 0 ? copyString(value) : 0u);
        g.st32(entry + 0x20u, valueHash);
        g.st32(entry + 0x1Cu, nameHash);
    }

    if (g.ld32(ref) != entry)
        g.st32(ref, entry);
    const uint32_t target = g.ld32(ref);
    g.st32(target + 0x2Cu, g.ld32(target + 0x2Cu) + 1u);
    countRef();
    ret(ctx, g.ld32(ref));
}
