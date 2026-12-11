// 0x1AE9B0 UseSlot_1AE9B0(obj, slot, amount): slots 13 and 12 go straight to the object's methods +0x90 / +0x98
// (self, slot, amount). Other slots below 14 that 0x1AF4F0(obj, slot) accepts: with a linked id (+0x54 + slot*12)
// and a list (+0x44), walks 0x1B2650(list, id) to the first item whose +0x14 is clear, calls its method +0x58
// (item, slot, obj) and then the object's +0x60 (self, slot, 1); a missing item reports the current entry at
// 0x6B43B0 (0x1FF460) unless it is the one at 0x701A70 or empty, and reaching the object itself stops. Without an
// id or list, the holder at +0x40 gets method +0x50 (holder, slot, amount), or with no holder the object's +0x60
// (self, slot, 0).
// The function list runs this entry on into the next functions; only this first function is written here.
// Method `method` of `target`: self = target + the table's 16-bit offset; only the listed arguments are set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AE9B0, UseSlot_1AE9B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), slot = arg(ctx, 1);
    const float amount = ctx->f[12];
    Frame f(ctx, 0x70);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        g.st64(f.at(0x50u), q[0]);
        g.st64(f.at(0x58u), q[1]);
        g.st64(f.at(0x40u), q[2]);
        g.st64(f.at(0x48u), q[3]);
        g.st64(f.at(0x30u), q[4]);
        g.st64(f.at(0x38u), q[5]);
        g.st64(f.at(0x20u), q[6]);
        g.st64(f.at(0x28u), q[7]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
        g.stf(f.at(0x60u), ctx->f[20]);
    }
    auto methodOf = [&](uint32_t target, uint32_t method, uint32_t& fn)
    {
        const uint32_t table = g.ld32(target + 0x258u);
        fn = g.ld32(table + method + 4u);
        return target + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(table + method))));
    };
    uint32_t fn;
    if (slot == 13 || slot == 12)
    {
        const uint32_t self = methodOf(obj, slot == 13 ? 0x90u : 0x98u, fn);
        ctx->f[12] = amount;
        call(rdram, ctx, runtime, fn, {self, slot});
        retVoid(ctx);
        return;
    }
    if (slot >= 14 || call(rdram, ctx, runtime, 0x1AF4F0u, {obj, slot}) == 0)
    {
        if (slot >= 14)
            setReg(ctx, 2, 0); // v0 still holds the failed "slot < 14" test
        retVoid(ctx);
        return;
    }
    if (g.ld32(obj + slot * 12u + 0x54u) != 0 && g.ld32(obj + 0x44u) != 0)
    {
        uint32_t item = obj;
        for (;;)
        {
            const uint32_t id = slot < 16 ? g.ld32(item + slot * 12u + 0x54u) : 0;
            item = call(rdram, ctx, runtime, 0x1B2650u, {g.ld32(obj + 0x44u), id});
            if (item == 0)
            {
                const uint32_t entry = g.ld32(0x6B43B0u);
                setReg(ctx, 2, 0x6B0000u); // v0 keeps the address's upper half, or the empty entry's 0
                if (entry != g.ld32(0x701A70u))
                    setReg(ctx, 2, g.ld32(entry));
                if (entry != g.ld32(0x701A70u) && g.ld32(entry) != 0)
                {
                    g.st32(f.at(0), entry);
                    g.st32(f.at(4), 0);
                    call(rdram, ctx, runtime, 0x1FF460u, {f.at(0), entry});
                }
                break;
            }
            if (g.ld32(item + 0x14u) == 0)
            {
                uint32_t self = methodOf(item, 0x58u, fn);
                call(rdram, ctx, runtime, fn, {self, slot, obj});
                self = methodOf(obj, 0x60u, fn);
                call(rdram, ctx, runtime, fn, {self, slot, 1});
                break;
            }
            if (item == obj)
            {
                setReg(ctx, 2, g.ld32(item + 0x14u)); // v0 keeps the busy flag
                break;
            }
        }
        retVoid(ctx);
        return;
    }
    const uint32_t holder = g.ld32(obj + 0x40u);
    if (holder != 0)
    {
        const uint32_t self = methodOf(holder, 0x50u, fn);
        ctx->f[12] = amount;
        call(rdram, ctx, runtime, fn, {self, slot, holder});
    }
    else
    {
        const uint32_t self = methodOf(obj, 0x60u, fn);
        call(rdram, ctx, runtime, fn, {self, slot, 0});
    }
    retVoid(ctx);
}
