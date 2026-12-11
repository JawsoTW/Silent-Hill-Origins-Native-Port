// 0x2DBAA0 CreateSoundEntries(descs, count): makes a sound entry (CreateValuePair2DB590 0x2DB590(type, a, b, obj
// +0x18, buffers +0x1C)) for each 0x20-byte description: +0 / +0x10 the two keys it gets (SetField4 0x2DF538 /
// SetField0 0x2DF588), +4 the type, +8 / +0xC values, +0x14 the key of an entry it refers to (FindKey16InRing
// 0x2DC060 in the ring 0x707C98). Type 0x2000: a 0 and +8 (from the frame), the entry marked with 0x2000 or with
// the referred one's type | 0x4000 (and +0x18 = it). Type 0x4000: a copy of the referred entry (its type, and +0xC /
// +0x10 when the description gives no +0xC / sum with the size class (SizeClassCode 0x2DC348)); when the chain has
// none the game spins forever, as here), marked 0x4000. Type 0x1000: the referred entry's two values, or none.
// Others: +0xC and +8 + +0xC. When one fails, the entries made so far are destroyed (DestroySoundEntry 0x2DB7B8 of
// each found by its +0x10 key, last first) and 0 is returned; else the descriptions.
// 0xB0-byte frame: a / b for type 0x2000 +0 / +4, ra +0x10, fp +0x20, s7..s0 +0x30..+0xA0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DBAA0, CreateSoundEntries, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t descs64 = reg64(ctx, 4), count = reg64(ctx, 5);
    const uint32_t descs = static_cast<uint32_t>(descs64);
    Frame f(ctx, 0xB0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x10u, ra);
    constexpr uint32_t kRing = 0x707C98u;
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto find = [&](uint32_t key) {
        setReg(ctx, 4, kRing);
        setReg(ctx, 5, key);
        return fn(0x2DC060u);
    };
    const auto create = [&](uint32_t type, uint32_t a, uint32_t b, uint32_t obj, uint32_t buffers) {
        setReg(ctx, 4, type);
        setReg(ctx, 5, a);
        setReg(ctx, 6, b);
        setReg(ctx, 7, obj);
        setReg(ctx, 8, buffers);
        return fn(0x2DB590u);
    };
    uint64_t result = descs64;
    for (uint64_t i = 0; i < count; ++i)
    {
        const uint32_t d = descs + static_cast<uint32_t>(i) * 0x20u;
        const uint32_t type = g.ld32(d + 4u);
        uint64_t made; // s1
        if (type == 0x2000u)
        {
            const uint64_t ref = find(g.ld32(d + 0x14u));
            const uint32_t obj = g.ld32(d + 0x18u), buffers = g.ld32(d + 0x1Cu);
            g.st32(sp + 4u, g.ld32(d + 8u));
            g.st32(sp, 0);
            const uint64_t e = create(0x2000u, sp, sp + 4u, obj, buffers);
            setReg64(ctx, 7, e); // kept in a3
            made = 0;
            if (e != 0)
            {
                const uint32_t entry = static_cast<uint32_t>(e);
                uint32_t mark = 0x2000u;
                if (ref != 0)
                {
                    mark = g.ld32(static_cast<uint32_t>(ref) + 0x14u) | 0x4000u;
                    g.st32(entry + 0x18u, static_cast<uint32_t>(ref));
                }
                made = e;
                g.st32(entry + 0x14u, g.ld32(entry + 0x14u) | mark);
            }
        }
        else if (type == 0x4000u)
        {
            const uint32_t ref = static_cast<uint32_t>(find(g.ld32(d + 0x14u)));
            setReg(ctx, 4, g.ld32(ref + 0x14u));
            const uint64_t code = fn(0x2DC348u);
            uint32_t a = g.ld32(d + 0xCu);
            const uint32_t buffers = g.ld32(d + 0x1Cu);
            uint32_t b = static_cast<uint32_t>(a + code);
            const uint32_t refType = g.ld32(ref + 0x14u);
            uint32_t obj = g.ld32(d + 0x18u);
            if (a == 0 && obj != 0)
            {
                a = g.ld32(ref + 0xCu);
                obj = g.ld32(ref + 0x18u);
                volatile uint32_t spin = obj; // the game's loop never reloads: no value with a chain spins forever
                while (a == 0 && spin != 0)
                    ;
            }
            if (static_cast<uint32_t>(g.ld32(d + 0xCu) + code) == 0 && obj != 0)
            {
                b = g.ld32(ref + 0x10u);
                obj = g.ld32(ref + 0x18u);
                volatile uint32_t spin = obj;
                while (b == 0 && spin != 0)
                    ;
            }
            const uint64_t e = create(refType, a, b, obj, buffers);
            setReg64(ctx, 7, e); // kept in a3
            made = e;
            if (e != 0)
            {
                const uint32_t entry = static_cast<uint32_t>(e);
                g.st32(entry + 0x18u, ref);
                g.st32(entry + 0x14u, g.ld32(entry + 0x14u) | 0x4000u);
            }
        }
        else if (type == 0x1000u)
        {
            const uint32_t key = g.ld32(d + 0x14u);
            uint64_t ref = 0;
            if (key != 0)
                ref = find(key);
            const uint32_t obj = g.ld32(d + 0x18u), buffers = g.ld32(d + 0x1Cu);
            if (ref == 0)
                made = create(0x1000u, 0, 0, obj, buffers);
            else
            {
                const uint64_t e = create(0x1000u, g.ld32(static_cast<uint32_t>(ref) + 0xCu), g.ld32(static_cast<uint32_t>(ref) + 0x10u), obj, buffers);
                made = e;
                if (e != 0)
                    g.st32(static_cast<uint32_t>(e) + 0x18u, static_cast<uint32_t>(ref));
            }
        }
        else
        {
            const uint32_t a = g.ld32(d + 0xCu);
            made = create(type, a, a + g.ld32(d + 8u), g.ld32(d + 0x18u), g.ld32(d + 0x1Cu));
        }
        if (made == 0) // undo: the entries made so far, last first
        {
            for (uint64_t k = i; k-- > 0;)
            {
                const uint64_t e = find(g.ld32(descs + static_cast<uint32_t>(k) * 0x20u + 0x10u));
                setReg64(ctx, 4, e);
                setReg(ctx, 5, 1);
                fn(0x2DB7B8u);
            }
            result = 0;
            break;
        }
        setReg64(ctx, 4, made);
        setReg(ctx, 5, g.ld32(d + 0x10u));
        fn(0x2DF588u);
        setReg64(ctx, 4, made);
        setReg(ctx, 5, g.ld32(d));
        fn(0x2DF538u);
    }
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
