// 0x198DB8 FeedListeners_198DB8(mgr, f12 = dt): for each listener in the list at mgr+0x20 (node {object, handler,
// next}) whose object has flag 0x40 in +8, walks the object's record chain at +0x2C (record {+4 key, +8 index, +0xC
// source, +0x10 next}) until a record without a source. Each record fills a 0x2C-byte entry {position from source+0,
// direction from source+0xC, size source+0xD0, +0x1C, +0x20, +0x24, +0x28 next}: index 0xFFFF goes to the 16 entries at
// mgr+0x30 (+0x20 = the key word), other indices to the 16 at mgr+0x2F0 (+0x24 = the key word, +0x1C = the handler of
// the listener whose object it is); each set is linked through +0x28 and stops at 16. Then the handler's vtable (+4)
// gets both sets: entry +0x18 / +0x1C (handler, object, the 0x2F0 set or 0, handler) and entry +0x10 / +0x14 with the
// 0x30 set, f12 = dt.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x198DB8, FeedListeners_198DB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mgr = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x80);
    // EE mult: the low 32 bits of the product (sign-extended) in lo and the result register, the high ones in hi
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    // an entry's position, size and direction from the record's source
    const auto fill = [&](uint32_t entry, uint32_t src) {
        const uint64_t xy = g.ldu64(src);
        const uint32_t z = g.ld32(src + 8);
        g.stu64(entry, xy);
        g.st32(entry + 8, z);
        ctx->f[0] = g.ldf(src + 0xD0);
        g.stf(entry + 0x18, ctx->f[0]);
        const uint64_t dxy = g.ldu64(src + 0xC);
        const uint32_t dz = g.ld32(src + 0x14);
        g.stu64(entry + 0xC, dxy);
        g.st32(entry + 0x14, dz);
    };
    const uint32_t setA = mgr + 0x30, setB = mgr + 0x2F0;
    uint32_t node = g.ld32(mgr + 0x20);
    while (node != 0)
    {
        const uint32_t object = g.ld32(node);
        uint32_t record = (g.ld32(object + 8) & 0x40) != 0 ? g.ld32(object + 0x2C) : 0;
        uint32_t nextA = setA, nextB = setB, lastA = setA, lastB = setB, countA = 0, countB = 0;
        while (record != 0)
        {
            const uint32_t src = g.ld32(record + 0xC);
            const uint32_t key = record + 4;
            if (src == 0 || key == 0)
                break;
            if (g.ld16(key + 4) == 0xFFFF)
            {
                if (countA >= 16)
                    break;
                const uint32_t entry = nextA;
                g.st32(lastA + 0x28, entry);
                g.st32(entry + 0x28, 0);
                fill(entry, src);
                const uint32_t index = g.ld16(key + 4);
                const uint32_t value =
                    index == 0xFFFF ? g.ld32(key) : g.ld32(g.ld32(g.ld32(key) + 0x10) + mult(index, 0xC));
                g.st32(entry + 0x20, value);
                lastA = entry;
                g.st32(entry + 0x1C, 0);
                countA++;
                g.st32(entry + 0x24, 0);
                nextA = entry + 0x2C;
            }
            else
            {
                if (countB >= 16)
                    break;
                const uint32_t entry = nextB;
                g.st32(lastB + 0x28, entry);
                countB++;
                g.st32(entry + 0x28, 0);
                fill(entry, src);
                g.st32(entry + 0x1C, 0);
                g.st32(entry + 0x20, 0);
                const uint32_t target = g.ld32(key);
                g.st32(entry + 0x24, target);
                for (uint32_t l = g.ld32(mgr + 0x20); l != 0; l = g.ld32(l + 8))
                    if (g.ld32(l) == target)
                    {
                        g.st32(entry + 0x1C, g.ld32(l + 4));
                        break;
                    }
                lastB = entry;
                nextB = entry + 0x2C;
            }
            record = g.ld32(record + 0x10);
        }

        // t0-t3 as the first handler call sees them
        setReg(ctx, 8, record);
        setReg(ctx, 9, lastB);
        setReg(ctx, 10, countB);
        setReg(ctx, 11, lastA);
        const uint32_t next = g.ld32(node + 8);
        const auto send = [&](uint32_t adjustAt, uint32_t set) {
            const uint32_t handler = g.ld32(node + 4);
            const uint32_t vtable = g.ld32(handler + 4);
            ctx->f[12] = dt;
            const int16_t adjust = int16_t(g.ld16(vtable + adjustAt));
            call(rdram, ctx, runtime, g.ld32(vtable + adjustAt + 4),
                 {handler + uint32_t(int32_t(adjust)), g.ld32(node), set, handler});
        };
        send(0x18, countB != 0 ? setB : 0);
        send(0x10, countA != 0 ? setA : 0);
        node = next;
    }
    retVoid(ctx);
}
